#include "ui.hpp"
#include <charconv>
#include <iostream>
#include <memory>
#include <optional>

// Le prove invocano le stesse aree sensibili del mouse. Le partite di prova
// sono separate da quelle del giocatore anche senza specificare --data.
void UI::testRun(const fs::path &gallery) {
    auto check = [](bool c, string s) {
        if (!c)
            throw std::runtime_error(s);
    };
    data /= "test-ui";
    fs::create_directories(data);
    if (!gallery.empty())
        fs::create_directories(gallery);
    auto press = [&](string id) {
        draw();
        for (auto &b : buttons)
            if (b.id == id) {
                auto r = b.box;
                click(r.x + r.w / 2, r.y + r.h / 2);
                return;
            }
        throw std::runtime_error(id);
    };
    auto shot = [&](string id) {
        draw();
        if (!gallery.empty())
            check(capture(gallery / (id + ".bmp")), id);
    };
    // Ogni bersaglio deve rispondere anche con il livello più affollato.
    for (layer = 0; layer < 4; layer++)
        for (int i = 0; i < 26; i++) {
            press("place" + to_string(i));
            check(dist == i, "place" + to_string(i));
        }
    dist = layer = 0;
    shot("01-carta");
    press("brief");
    shot("02-dossier");
    check(std::any_of(buttons.begin(), buttons.end(), [](const auto &b){return b.id == "hostingList";}) ==
          world.config.hosting, "hosting access");
    check(std::any_of(buttons.begin(), buttons.end(), [](const auto &b) { return b.id == "government"; }) ==
              world.config.sandbox, "government access");
    check(std::any_of(buttons.begin(), buttons.end(), [](const auto &b) { return b.id == "response"; }) ==
              world.config.sandbox, "response access");
    check(std::any_of(buttons.begin(), buttons.end(), [](const auto &b) { return b.id == "handovers"; }) ==
              world.config.sandbox, "handovers access");
    if (world.config.sandbox) {
        press("handovers");
        draw();
        check(showHandovers && handovers.empty(), "empty history");
        key(SDLK_ESCAPE);
    }
    press("continue");
    press("place6");
    check(dist == 6, "place6");
    press("layer1");
    shot("03-consenso");
    press("local");
    shot("14-stato");
    check(std::any_of(buttons.begin(), buttons.end(), [](const auto &b) { return b.id == "bulletin"; }) ==
              world.config.bulletin, "bulletin access");
    if (world.config.bulletin) {
        // La visita al G3 non aggiunge ordini e non modifica il resto della galleria.
        const auto initial = world;
        key(SDLK_ESCAPE);
        days(2);
        key(SDLK_I);
        draw();
        const auto rng = world.rng;
        for (size_t i = 0; i < buttons.size(); ++i) {
            key(SDLK_TAB);
            if (buttons.at(focus).id == "bulletin")
                break;
        }
        check(focus >= 0 && buttons.at(focus).id == "bulletin", "bulletin keyboard");
        key(SDLK_RETURN);
        shot("37-bollettino");
        check(showBulletin && world.day == 3 && dist == 6 && world.bulletins[dist].day == 1 &&
              world.bulletins == initial.bulletins, "bulletin on day three");
        key(SDLK_L);
        draw();
        key(SDLK_L);
        key(SDLK_ESCAPE);
        check(page == Page::Local && !showBulletin, "bulletin escape");
        press("bulletin");
        press("bulletinBack");
        check(page == Page::Local && !showBulletin && world.rng == rng && world.day == 3 &&
              world.pending.empty() && world.bulletins == initial.bulletins, "bulletin read only");
        world = initial;
        draw();
    }
    check(std::any_of(buttons.begin(), buttons.end(), [](const auto &b) { return b.id == "intel"; }) ==
              !world.config.sandbox, "intel access");
    if (!world.config.sandbox) {
        const auto rng = world.rng;
        const auto funds = world.budget;
        const auto pendingCount = world.pending.size();
        const auto report = world.report(dist);
        const int shown[] = {report.support, report.tension, report.services,
                             report.supply, report.damage, report.rumors};
        for (size_t i = 0; i < buttons.size(); ++i) {
            key(SDLK_TAB);
            if (buttons.at(focus).id == "intel")
                break;
        }
        check(focus >= 0 && buttons.at(focus).id == "intel", "intel keyboard");
        key(SDLK_RETURN);
        shot("36-fonti");
        check(showIntel && intelReport.available && !intelReport.exact &&
              intelReport.intel == report.intel, "campaign intel");
        const auto bounds = intelReport;
        for (int i = 0; i < 6; ++i) {
            const auto &band = bounds.bands[i];
            check(shown[i] == band.estimate && 0 <= band.low && band.low <= band.estimate &&
                  band.estimate <= band.high && band.high <= 100, "reported interval");
        }
        key(SDLK_L);
        draw();
        key(SDLK_L);
        key(SDLK_ESCAPE);
        check(page == Page::Local && !showIntel && intelReport == bounds && dist == 6, "intel escape");
        press("intel");
        press("intelBack");
        check(page == Page::Local && !showIntel && intelReport == bounds && world.rng == rng &&
              dist == 6 && world.day == 1 && world.pending.size() == pendingCount &&
              world.budget == funds, "intel read only");
        draw();
    }
    check(std::any_of(buttons.begin(), buttons.end(), [](auto &b) { return b.id == "requests"; }) ==
              world.config.mutual, "requests access");
    if (world.config.mutual) {
        const auto rng = world.rng;
        for (size_t n = 0; n < buttons.size(); ++n) {
            key(SDLK_TAB);
            if (buttons.at(focus).id == "requests")
                break;
        }
        check(focus >= 0 && buttons.at(focus).id == "requests", "requests keyboard");
        key(SDLK_RETURN);
        draw();
        check(showRequests && !summary.available && outlook.available && world.rng == rng,
              "requests on day one");
        key(SDLK_ESCAPE);
        draw();
    }
    check(std::any_of(buttons.begin(), buttons.end(), [](const auto &b) { return b.id == "continuity"; }) ==
              world.config.sandbox, "continuity access");
    if (world.config.sandbox) {
        const auto rng = world.rng;
        press("continuity");
        check(showContinuity && continuityDist == 6 && continuity[6].days.size() == 30, "local series");
        if (world.config.coordination && world.config.households)
            shot("20-continuita");
        const auto series = continuity;
        check(continuityDay == -1, "initial notes");
        key(SDLK_UP);
        check(continuityDay == 0, "day one");
        key(SDLK_DOWN);
        check(continuityDay == 0, "first day limit");
        press("cday29");
        key(SDLK_UP);
        check(continuityDay == 29, "last day limit");
        press("cday9");
        if (world.config.coordination && world.config.households)
            shot("21-lettura");
        check(continuityDay == 9, "day ten");
        press("cprev");
        check(continuityDist == 5 && dist == 6, "previous district");
        press("cnext");
        key(SDLK_RIGHT);
        check(continuityDist == 7, "next district");
        key(SDLK_LEFT);
        press("lang");
        press("lang");
        check(continuityDay == 9 && continuityDist == 6, "retain selected day");
        key(SDLK_N);
        check(continuityDay == -1, "notes shortcut");
        key(SDLK_DOWN);
        check(continuityDay == 0, "backward entry");
        press("cnotes");
        check(continuityDay == -1, "notes button");
        key(SDLK_UP);
        key(SDLK_ESCAPE);
        check(continuityDay == -1 && !showContinuity && dist == 6 && page == Page::Local && world.day == 1 && world.rng == rng &&
                  continuity == series, "continuity read only");
        press("continuity");
        press("cback");
        check(!showContinuity && dist == 6 && page == Page::Local, "continuity back");
    }
    press("close");
    press("people");
    shot("04-persone");
    check(std::any_of(buttons.begin(), buttons.end(), [](auto &b) { return b.id == "ties"; }) ==
              world.config.contacts,
          "ties visibility");
    check(std::any_of(buttons.begin(), buttons.end(), [](auto &b) { return b.id == "journeys"; }) ==
              world.config.contacts,
          "journeys visibility");
    check(std::any_of(buttons.begin(), buttons.end(), [](auto &b) { return b.id == "household"; }) ==
              hasHousehold(),
          "household visibility");
    if (world.config.contacts) {
        press("journeys");
        draw();
        check(showJourneys && world.people[subject].evacuations.empty(), "empty journeys");
        key(SDLK_ESCAPE);
        press("ties");
        draw();
        check(showTies && !world.people[subject].contacts[0].lastDay, "no report");
        press("profile");
    }
    press("close");
    press("agents");
    press("agent3");
    shot("05-agenti");
    press("give");
    press("op0");
    shot("06-ordini");
    int cost = world.budget;
    press("confirm");
    check(world.budget < cost, "order");
    auto pending = world.agents[3].busy;
    check(pending > 0, "mission");
    focus = -1;
    key(SDLK_F5);
    const auto issued = world.bulletins;
    int day = world.day;
    press("step");
    check(world.day == day + 1, "step");
    key(SDLK_L);
    key(SDLK_F9);
    check(world.bulletins == issued && world.day == day && world.english == en && world.agents[3].busy == pending &&
              world.agents[3].action == 0 && world.log.back().text.find(actions()[0].name) != string::npos,
          "load");
    key(SDLK_L);
    days(15);
    until = 0;
    check(world.agents[3].action < 0 && world.log.size() > 3, "dispatch");
    check(world.english == en, "language");
    if (world.config.hasLocal()) {
        press("setup");
        check(setup.hasLocal(), "local scenario");
        press("defaults");
        check(!setup.hasLocal(), "defaults");
        press("close");
    }
    press("log");
    shot("07-registro");
    press("close");
    press("trends");
    shot("08-andamento");
    press("close");
    press("file");
    shot("09-archivio");
    if (soundEnabled()) {
        press("sound");
        check(!soundEnabled(), "audio off");
        key(SDLK_S);
        check(soundEnabled(), "audio on");
    }
    press("close");
    press("help");
    shot("10-guida");
    press("close");
    press("setup");
    press("sandbox");
    shot("11-laboratorio");
    press("start");
    press("continue");
    press("compare");
    check(comparisons.size() == 4 && world.day == 1, "compare");
    shot("12-confronto");
    // Una nuova durata e il cambio della lingua non devono consumare
    // il generatore casuale della partita né spostarne il calendario.
    const auto initialRng = world.rng;
    const auto initialConfig = world.config;
    check(std::any_of(buttons.begin(), buttons.end(), [](auto &b) { return b.id == "separations"; }) ==
              bool(initialConfig.households),
          "separations visibility");
    if (initialConfig.households) {
        for (size_t n = 0; n < buttons.size(); ++n) {
            key(SDLK_TAB);
            if (buttons.at(focus).id == "separations")
                break;
        }
        check(focus >= 0 && buttons.at(focus).id == "separations", "separations keyboard");
        key(SDLK_RETURN);
        check(showSeparations && period == 30 && world.day == 1, "separations overview");
        shot("18-separazioni");
        press("lang");
        draw();
        press("lang");
    }
    for (int horizon : {7, 90, 30}) {
        press("period" + to_string(horizon));
        check(world.day == 1 && world.rng == initialRng && comparisons.size() == 4, "branch isolation");
        for (const auto &branch : comparisons) {
            const auto &s = branch.separation;
            if (initialConfig.households)
                check(showSeparations && s.days == horizon && s.groups > 0 &&
                          s.groupDays == s.days * s.groups &&
                          s.final == s.initial + s.starts - s.home - s.shelter &&
                          s.separatedDays <= s.groupDays,
                      "separations window");
            else
                check(s == ci::Separation{}, "no households");
            const auto &d = branch.displacement;
            check(d.days == horizon && branch.final.day == world.day + horizon &&
                      d.peak >= branch.final.displaced && d.personDays >= d.peak &&
                      (d.peak ? d.peakDay > world.day && d.peakDay <= branch.final.day : d.peakDay == 0),
                  "displacement window");
        }
    }
    if (initialConfig.households) {
        auto result = comparisons.front().separation;
        press("separations");
        check(!showSeparations && comparisons.front().separation == result, "return to displacement");
    }
    press("lang");
    draw();
    press("lang");
    press("close");
    // Il quinto profilo a Santa Helena è l'unità 9 al giorno iniziale.
    // Verifica anche un laboratorio senza contatti o nuclei.
    const int oldDistrict = dist;
    press("place0");
    press("people");
    press("person4");
    check(subject == 9 && world.day == 1, "forecast subject");
    draw();
    for (int i = 0; i < int(buttons.size()); ++i) {
        key(SDLK_TAB);
        if (buttons.at(focus).id == "forecast")
            break;
    }
    check(focus >= 0 && buttons.at(focus).id == "forecast", "forecast keyboard");
    key(SDLK_RETURN);
    check(showForecast && forecast.available && forecast.day == 2 && forecast.origin == 0 &&
              forecast.coordinated == initialConfig.coordination,
          "unit forecast");
    const auto projection = forecast;
    if (initialConfig.households)
        shot("19-previsione");
    press("lang");
    draw();
    press("lang");
    key(SDLK_ESCAPE);
    check(!showForecast && subject == 9 && dist == 0 && forecast == projection, "forecast return");
    press("forecast");
    press("profile");
    check(!showForecast && subject == 9 && offset == 0 && forecast == projection &&
              world.day == 1 && world.rng == initialRng,
          "forecast read only");
    press("close");
    press("place" + to_string(oldDistrict));
    // I legami appartengono alla nuova partita, senza mutare il laboratorio
    // attivo se il giocatore chiude il pannello o ripristina i valori di base.
    const bool previousContacts = world.config.contacts;
    press("setup");
    press("defaults");
    check(!setup.bulletin, "bulletin defaults");
    key(SDLK_B);
    check(setup.bulletin, "bulletin toggle");
    press("bulletinToggle");
    check(!setup.bulletin, "bulletin off");
    check(setup.sandbox && !setup.review && !setup.contacts && !setup.coordination && !setup.provenance && !setup.mutual && !setup.shifts && !setup.hosting && !setup.hostLoad, "sandbox defaults");
    press("review");
    check(setup.review && !setup.contacts, "independent review");
    press("coordination");
    check(setup.coordination && !setup.contacts && !setup.households, "independent deployment");
    draw();
    const auto offPixel = buf[339 * W + 124];
    press("contacts");
    draw();
    check(setup.contacts && buf[339 * W + 124] != offPixel, "contacts button");
    press("provenance");
    press("mutual");
    press("shifts");
    check(setup.shifts && setup.provenance && setup.coordination && setup.mutual, "independent origins");
    // Una scelta nel selettore ciclico è provvisoria finché non si avvia
    // il laboratorio. Ogni uscita dalla variante deve azzerare i nuclei.
    for (int expected : {1, 2, 0, 1}) {
        press("households");
        check(setup.households == expected, "households cycle");
        if (expected == 1) {
            press("hosting");
            press("hostLoad");
        }
        check(setup.hosting == bool(expected) && setup.hostLoad == bool(expected), "hosting selection");
    }
    press("contacts");
    draw();
    check(!setup.hostLoad && !setup.hosting && !setup.households && !setup.provenance && !setup.mutual && !setup.shifts &&
              std::none_of(buttons.begin(), buttons.end(), [](auto &b) { return b.id == "households"; }),
          "households hidden");
    press("contacts");
    press("households");
    press("provenance");
    press("mutual");
    press("shifts");
    press("hosting");
    press("hostLoad");
    press("hosting");
    check(!setup.hostLoad, "load reset");
    press("hosting");
    press("hostLoad");
    press("campaign");
    check(!setup.bulletin && !setup.review && !setup.contacts && !setup.households && !setup.coordination && !setup.provenance && !setup.mutual && !setup.shifts && !setup.hosting && !setup.hostLoad, "campaign defaults");
    press("sandbox");
    press("contacts");
    press("households");
    press("defaults");
    check(!setup.contacts && !setup.households, "contacts reset");
    press("contacts");
    draw();
    for (size_t i = 0; i < buttons.size(); ++i) {
        key(SDLK_TAB);
        if (buttons.at(focus).id == "households")
            break;
    }
    check(focus >= 0 && buttons.at(focus).id == "households", "households keyboard");
    key(SDLK_RETURN);
    check(setup.households == 1, "observe households");
    key(SDLK_ESCAPE);
    check(page == Page::Map && world.config.contacts == previousContacts &&
              world.config.households == initialConfig.households && world.rng == initialRng,
          "cancel contacts");
    press("setup");
    check(setup.contacts == previousContacts && setup.households == initialConfig.households,
          "restore model selection");
    press("defaults");
    draw();
    for (size_t i = 0; i < buttons.size(); ++i) {
        key(SDLK_TAB);
        if (buttons.at(focus).id == "contacts")
            break;
    }
    check(focus >= 0 && buttons.at(focus).id == "contacts", "keyboard contacts");
    key(SDLK_RETURN);
    check(setup.contacts, "confirm contacts");
    if (initialConfig.bulletin)
        key(SDLK_B);
    if (initialConfig.review)
        press("review");
    if (initialConfig.shifts)
        press("shifts");
    if (initialConfig.mutual)
        press("mutual");
    if (initialConfig.coordination)
        press("coordination");
    if (initialConfig.provenance)
        press("provenance");
    for (int i = 0; i < initialConfig.households; ++i)
        press("households");
    if (initialConfig.hosting)
        press("hosting");
    if (initialConfig.hostLoad)
        press("hostLoad");
    press("start");
    press("continue");
    check(world.config.sandbox && world.config.contacts &&
              world.config.coordination == initialConfig.coordination, "personal ties active");
    days(35);
    const auto saved = world;
    slot = 2;
    key(SDLK_F5);
    string version;
    std::ifstream(data / "partita2.sav") >> version;
    check(version == (initialConfig.bulletin ? "SAO_14" : initialConfig.review ? "SAO_13" : initialConfig.hostLoad ? "SAO_12" : initialConfig.hosting ? "SAO_11" : initialConfig.shifts ? "SAO_10" : initialConfig.mutual ? "SAO_9" : initialConfig.provenance ? "SAO_8" : initialConfig.coordination ? "SAO_7" : initialConfig.households ? "SAO_6" : "SAO_5"),
          "contacts save");
    press("setup");
    press("campaign");
    draw();
    check(!setup.bulletin && !setup.review && !setup.contacts && !setup.sandbox &&
              std::none_of(buttons.begin(), buttons.end(), [](const auto &b) { return b.id == "contacts"; }),
          "campaign selection");
    press("start");
    press("continue");
    check(!world.config.bulletin && !world.config.contacts && !world.config.sandbox, "campaign reset");
    key(SDLK_D);
    draw();
    check(std::none_of(buttons.begin(), buttons.end(), [](const auto &b) {
        return b.id == "government" || b.id == "councils" || b.id == "reviewList";
    }), "no council forecast during campaign");
    key(SDLK_ESCAPE);
    key(SDLK_L);
    key(SDLK_F9);
    check(world.day == saved.day && world.config.contacts && world.english != saved.english &&
              world.config.coordination == initialConfig.coordination &&
              world.config.bulletin == initialConfig.bulletin && world.bulletins == saved.bulletins &&
              world.config.review == initialConfig.review && world.config.hosting == initialConfig.hosting && world.config.hostLoad == initialConfig.hostLoad &&
              world.config.shifts == initialConfig.shifts &&
              world.config.mutual == initialConfig.mutual &&
              world.config.provenance == initialConfig.provenance &&
              world.english == en && world.people.size() == saved.people.size(),
          "restore contacts");
    for (size_t i = 0; i < world.people.size(); ++i) {
        const auto &p = world.people[i];
        const auto &q = saved.people[i];
        check(p.evacuations == q.evacuations && p.earlierEvacuations == q.earlierEvacuations &&
                  world.journalStart == saved.journalStart,
              "restored journeys");
        check(p.household == q.household && p.householdBias == q.householdBias &&
                  world.config.households == initialConfig.households,
              "restored households");
        check(p.aidPartner == q.aidPartner && p.aidBefore == q.aidBefore && p.aidDelta == q.aidDelta &&
                  p.aidReceived == q.aidReceived && p.aidGiven == q.aidGiven, "restored aid");
        check(p.hostPartner == q.hostPartner && p.hostDays == q.hostDays && p.hostRest == q.hostRest &&
              p.hostTotal == q.hostTotal && p.hostDelta == q.hostDelta && p.hostLoad == q.hostLoad &&
              p.hostChoice == q.hostChoice, "restored hosting");
        check(p.shiftFrom == q.shiftFrom && p.shiftDay == q.shiftDay && p.shiftCount == q.shiftCount,
              "restored shifts");
        check(p.contacts == q.contacts && p.influence == q.influence && p.returnBias == q.returnBias,
              "restored relationships");
    }
    key(SDLK_L);
    slot = 1;
    if (initialConfig.review) {
        // Il primo rinvio di Sierra Compos è osservabile nello scenario
        // Rinvio al G63 con seme 2001. I due archivi precedenti rimangono
        // legati al seme richiesto dall'utente, anche con varianti combinate.
        const auto prior = world;
        auto sample = initialConfig;
        sample.seed = 2001;
        world = World(sample);
        world.advance(62);
        const auto held = world.districts;
        const auto rng = world.rng;
        const auto ordinati = world.pending.size();
        dist = 0;
        key(SDLK_D);
        press("government");
        press("councils");
        const auto meeting = councils;
        draw();
        for (size_t i = 0; i < buttons.size(); ++i) {
            key(SDLK_TAB);
            if (buttons.at(focus).id == "reviewList")
                break;
        }
        check(focus >= 0 && buttons.at(focus).id == "reviewList", "review keyboard");
        key(SDLK_RETURN);
        shot("34-rinvio");
        check(showReview && meeting.day == 70, "review meeting");
        auto durationOffered = [&]() {
            draw();
            return std::any_of(buttons.begin(), buttons.end(), [](const auto &b) { return b.id == "duration"; });
        };
        check(durationOffered() == reviews.empty(), "duration eligibility");
        key(SDLK_L);
        draw();
        key(SDLK_L);
        key(SDLK_ESCAPE);
        check(!showReview && showCouncils && councils == meeting, "review escape");
        press("reviewList");
        press("reviewBack");
        check(!showReview && showCouncils && world.day == 63 && world.rng == rng &&
              world.pending.size() == ordinati, "review isolation");
        press("reviewList");
        slot = 3;
        key(SDLK_F5);
        std::ifstream(data / "partita3.sav") >> version;
        check(version == (initialConfig.bulletin ? "SAO_14" : "SAO_13"), "review archive");
        key(SDLK_L);
        key(SDLK_F9);
        check(!showReview && page == Page::Map && world.config.review && world.day == 63 &&
              world.rng == rng && world.councilOutlook() == meeting, "review resume");
        for (size_t i = 0; i < held.size(); ++i)
            check(held[i].reviewDays == world.districts[i].reviewDays, "review deadlines");
        key(SDLK_L);
        slot = 1;
        // La simulazione riparte dalla terza posizione appena caricata.
        // Il file conserva il G63 mentre a video si arriva al G86.
        world.advance(23);
        const auto rng86 = world.rng;
        const auto total86 = world.budget;
        const auto orders86 = world.pending.size();
        key(SDLK_D);
        press("government");
        press("councils");
        const auto meeting90 = councils;
        press("reviewList");
        check(durationOffered() == reviews.empty(), "duration gate");
        if (reviews.empty()) {
            for (size_t i = 0; i < buttons.size(); ++i) {
                key(SDLK_TAB);
                if (buttons.at(focus).id == "duration")
                    break;
            }
            check(focus >= 0 && buttons.at(focus).id == "duration", "duration keyboard");
            key(SDLK_RETURN);
            shot("35-durata");
            check(showDuration && duration.available && duration.days == 10, "duration forecast");
            const auto outlook86 = duration;
            key(SDLK_L);
            draw();
            key(SDLK_L);
            key(SDLK_ESCAPE);
            check(!showDuration && showReview && duration == outlook86, "duration escape");
            press("duration");
            press("durationBack");
            check(!showDuration && showReview && duration == outlook86, "duration return");
        } else {
            // Le combinazioni personalizzate possono avere patti in esame al G86.
            shot("35-durata");
        }
        check(world.day == 86 && world.config.review && world.rng == rng86 && councils == meeting90 &&
              world.budget == total86 && world.pending.size() == orders86, "duration isolation");
        press("reviewBack");
        press("councilsBack");
        press("gback");
        press("continue");
        world = prior;
    }
    // Si riparte dallo scenario senza impartire ordini. Con legami.cfg
    // il secondo nome di Los Verado al giorno 61 è Fabio Cruz.
    if (initialConfig.contacts) {
        world = World(initialConfig);
        if (initialConfig.shifts) {
            // Cerca il primo turno senza ordini. Se lo scenario non ne produce,
            // la stessa scheda deve rendere leggibile il consuntivo vuoto.
            const int origin = dist;
            int destination = 0;
            for (int day = 0; day < 90; ++day) {
                world.advance(1);
                const auto it = std::find_if(world.people.begin(), world.people.end(),
                                             [](const auto &p) { return p.shiftFrom >= 0; });
                if (it != world.people.end()) {
                    destination = it->district;
                    break;
                }
            }
            const auto before = world.rng;
            press("place" + to_string(destination));
            press("local");
            press("workforce");
            draw();
            for (size_t i = 0; i < buttons.size(); ++i) {
                key(SDLK_TAB);
                if (buttons.at(focus).id == "shiftslist")
                    break;
            }
            check(focus >= 0 && buttons.at(focus).id == "shiftslist", "shifts keyboard");
            key(SDLK_RETURN);
            shot("22-turni");
            check(showShifts && shiftIndex == 0, "shifts list");
            const auto visible = std::any_of(buttons.begin(), buttons.end(),
                                             [](const auto &b) { return b.id == "compare"; });
            check(visible == !shiftIds.empty(), "relief visibility");
            if (visible) {
                const int today = world.day, funds = world.budget;
                const auto pendingCount = world.pending.size();
                for (size_t i = 0; i < buttons.size(); ++i) {
                    key(SDLK_TAB);
                    if (buttons.at(focus).id == "compare")
                        break;
                }
                check(focus >= 0 && buttons.at(focus).id == "compare", "relief keyboard");
                key(SDLK_RETURN);
                shot("23-confronto");
                check(showRelief && relief.available && relief.days == 7 &&
                      relief.branches[0].available, "relief horizon");
                const auto initial = relief;
                key(SDLK_L);
                key(SDLK_RIGHT);
                draw();
                key(SDLK_L);
                check(showRelief && initial == relief && shiftIndex == 0, "relief translation");
                key(SDLK_ESCAPE);
                check(!showRelief && showShifts, "relief escape");
                press("compare");
                check(showRelief && initial == relief, "relief mouse");
                press("cback");
                check(!showRelief && showShifts && shiftIndex == 0 && world.rng == before &&
                          world.day == today && world.budget == funds && world.pending.size() == pendingCount,
                      "relief return");
            }
            key(SDLK_L);
            draw();
            key(SDLK_L);
            key(SDLK_RIGHT);
            if (shiftIds.size() > 1)
                press("sprev");
            key(SDLK_ESCAPE);
            check(showWorkforce && !showShifts && workDist == destination, "shifts escape");
            press("shiftslist");
            press("sback");
            press("wback");
            key(SDLK_ESCAPE);
            check(page == Page::Map && world.rng == before, "shifts read only");
            world = World(initialConfig);
            world.advance(38);
            dist = 0;
            const auto rng39 = world.rng;
            key(SDLK_D);
            press("government");
            press("councils");
            shot("33-consigli");
            check(showCouncils && councils.day == 40, "council meeting");
            check(std::any_of(buttons.begin(), buttons.end(), [](const auto &b) { return b.id == "reviewList"; }) ==
                  initialConfig.review, "review access");
            const auto meeting = councils;
            key(SDLK_L);
            draw();
            key(SDLK_L);
            check(councils == meeting && world.rng == rng39 && world.day == 39, "council translation");
            key(SDLK_ESCAPE);
            check(!showCouncils && showGovernment && government.day == 40, "council escape");
            press("gback");
            press("continue");
            // Dal giorno stesso della seduta si attende quella successiva.
            world.advance(1);
            key(SDLK_D);
            press("government");
            press("councils");
            check(showCouncils && councils.day == 50 && government.day == 41, "council calendar");
            press("councilsBack");
            press("gback");
            press("continue");
            world.advance(3);
            const auto prior = world.rng;
            const int funds = world.budget, oldLayer = layer;
            const auto orders = world.pending.size();
            dist = 0;
            key(SDLK_D);
            draw();
            for (size_t i = 0; i < buttons.size(); ++i) {
                key(SDLK_TAB);
                if (buttons.at(focus).id == "government")
                    break;
            }
            check(focus >= 0 && buttons.at(focus).id == "government", "government keyboard");
            key(SDLK_RETURN);
            shot("24-governo");
            check(showGovernment && government.day == 44, "government forecast");
            const auto forecast44 = government;
            press("councils");
            check(showCouncils && councils.day == 50, "next council");
            press("councilsBack");
            check(!showCouncils && showGovernment && government == forecast44, "council back");
            key(SDLK_L);
            draw();
            check(forecast44 == government, "government translation");
            key(SDLK_ESCAPE);
            check(page == Page::Brief && !showGovernment, "government escape");
            press("government");
            key(SDLK_F5);
            key(SDLK_L);
            key(SDLK_F9);
            check(page == Page::Map && world.day == 43 && world.budget == funds &&
                  world.pending.size() == orders && world.rng == prior, "government load");
            key(SDLK_D);
            press("government");
            check(showGovernment && government == forecast44, "government restored");
            press("gback");
            check(!showGovernment && page == Page::Brief, "government back");
            press("continue");
            // G82, due passaggi nello scenario di riferimento. Altri scenari
            // possono avere anche un solo passaggio o nessuno.
            world.advance(39);
            const int changes = world.transitions, credits = world.budget;
            const auto priorHistory = world.rng;
            key(SDLK_D);
            draw();
            for (size_t i = 0; i < buttons.size(); ++i) {
                key(SDLK_TAB);
                if (buttons.at(focus).id == "handovers")
                    break;
            }
            check(focus >= 0 && buttons.at(focus).id == "handovers", "handovers keyboard");
            key(SDLK_RETURN);
            check(showHandovers && handoverIndex == 0, "handovers recent");
            const int selected = handovers.size() > 1 ? 1 : 0;
            if (selected)
                press("previousH");
            shot("25-passaggi");
            key(SDLK_L);
            draw();
            key(SDLK_L);
            check(handoverIndex == selected, "handovers translation");
            if (selected)
                press("nextH");
            key(SDLK_LEFT);
            check(handoverIndex == selected, "handovers older");
            key(SDLK_RIGHT);
            check(handoverIndex == 0, "handovers newer");
            key(SDLK_ESCAPE);
            check(page == Page::Brief && !showHandovers, "handovers escape");
            press("handovers");
            key(SDLK_F5);
            key(SDLK_F9);
            key(SDLK_D);
            press("handovers");
            check(world.day == 82 && world.budget == credits && world.transitions == changes &&
                  world.rng == priorHistory && showHandovers, "handovers restored");
            press("hback");
            check(page == Page::Brief && !showHandovers, "handovers back");
            press("continue");
            world = World(initialConfig);
            world.advance(43);
            const auto start44 = world;
            const int oldAction = action, oldAgent = agent;
            dist = 0;
            key(SDLK_D);
            draw();
            for (size_t i = 0; i < buttons.size(); ++i) {
                key(SDLK_TAB);
                if (buttons.at(focus).id == "response")
                    break;
            }
            check(focus >= 0 && buttons.at(focus).id == "response", "response keyboard");
            key(SDLK_RETURN);
            check(showResponse && responseDist == 0, "response start");
            press("hottest");
            shot("26-risposta");
            const auto choices = response;
            const int place = responseDist;
            key(SDLK_L);
            draw();
            key(SDLK_L);
            check(response == choices && dist == 0 && world.rng == start44.rng, "response language");
            key(SDLK_ESCAPE);
            check(!showResponse && page == Page::Brief, "response escape");
            press("response");
            press("rback");
            check(!showResponse && page == Page::Brief, "response back");
            press("continue");
            for (int i : {1, 2}) {
                const auto &b = choices.branches[i];
                if (!b.available)
                    continue;
                world = start44;
                const string id = i == 1 ? "mediate" : "reliefOrder";
                key(SDLK_D);
                press("response");
                press("hottest");
                press(id);
                check(page == Page::Orders && agent == (i == 1 ? 0 : 2) &&
                      action == (i == 1 ? 5 : 3) && dist == place, "response selection");
                key(SDLK_ESCAPE);
                check(page == Page::Map && world.budget == start44.budget && world.rng == start44.rng,
                      "response cancel");
                key(SDLK_D);
                press("response");
                press(id);
                press("confirm");
                check(page == Page::Map && world.budget == start44.budget - b.cost &&
                      world.day == 44 && world.agents[agent].busy > 0, "response confirmation");
                int sum = 0;
                for (int n = 0; n < choices.days; ++n) {
                    world.advance();
                    sum += area().tension;
                }
                check(sum == b.tensionSum && area().services == b.services && area().displaced == b.displaced &&
                      world.trust == b.trust && world.transitions - start44.transitions == b.transitions,
                      "response actual history");
            }
            // Il caso Morelos usa un mondo separato. Non sovrascrive lo
            // slot di G82 né cambia il seme delle prove successive.
            openPage(Page::Map);
            auto morelos = initialConfig;
            morelos.seed = 37030;
            world = World(morelos);
            world.advance(38);
            const auto prior39 = world.rng;
            dist = 0;
            key(SDLK_D);
            press("response");
            press("hottest");
            const auto current = response;
            const int selected39 = responseDist;
            press("flows");
            shot("27-movimenti");
            check(showFlows && current.available, "flows start");
            key(SDLK_L);
            draw();
            key(SDLK_L);
            key(SDLK_ESCAPE);
            check(!showFlows && showResponse && responseDist == selected39, "flows escape");
            draw();
            for (size_t i = 0; i < buttons.size(); ++i) {
                key(SDLK_TAB);
                if (buttons.at(focus).id == "flows")
                    break;
            }
            check(focus >= 0 && buttons.at(focus).id == "flows", "flows keyboard");
            key(SDLK_RETURN);
            check(showFlows, "flows return");
            press("flowBack");
            check(!showFlows && showResponse && responseDist == selected39 && dist == 0 &&
                  response == current && world.rng == prior39 && world.day == 39, "flows back");
            for (int i = 0; i < 3; ++i) {
                const auto &f = current.flows[i];
                const auto &b = current.branches[i];
                check(b.available ? f.initial + f.arrivals + f.transfersIn - f.returns - f.transfersOut ==
                                        b.displaced && f.unique >= std::max(f.initial, b.displaced)
                                  : f == ci::DisplacementFlow{}, "flows totals");
            }
            action = oldAction;
            agent = oldAgent;
            openPage(Page::Map);
            layer = oldLayer;
            dist = origin;
            world = World(initialConfig);
        }
        world.advance(60);
        if (initialConfig.provenance && !initialConfig.households) {
            const int origin = dist;
            const auto beforeWork = world.rng;
            press("place9");
            press("local");
            draw();
            for (size_t n = 0; n < buttons.size(); ++n) {
                key(SDLK_TAB);
                if (buttons.at(focus).id == "workforce")
                    break;
            }
            check(focus >= 0 && buttons.at(focus).id == "workforce", "work keyboard");
            key(SDLK_RETURN);
            shot("21-lavoro");
            check(showWorkforce && workDist == 9, "open work");
            key(SDLK_LEFT);
            press("wnext");
            key(SDLK_L);
            draw();
            key(SDLK_L);
            for (int i = 0; i < 5; ++i) {
                const int id = work.firstActive[i];
                if (id < 0)
                    continue;
                press("worker" + to_string(i));
                check(page == Page::People && subject == id, "work profile");
                const auto &person = world.people[id];
                const bool unit = person.unit || person.roleId == 3;
                press(unit ? "forecast" : "routine");
                check(unit ? showForecast : showRoutine, "work prediction");
                key(SDLK_ESCAPE);
                check(page == Page::People && subject == id, "work prediction return");
                key(SDLK_ESCAPE);
                check(showWorkforce && workDist == 9, "work return");
            }
            press("wprev");
            press("wback");
            check(!showWorkforce && page == Page::Local && dist == 9 &&
                  world.day == 61 && world.rng == beforeWork, "work back");
            press("workforce");
            key(SDLK_RIGHT);
            key(SDLK_ESCAPE);
            check(!showWorkforce && page == Page::Local && dist == 9, "work escape");
            key(SDLK_ESCAPE);
            dist = origin;
        }
        // Con i nuclei il medesimo soggetto può essere già rientrato.
        // Seguiamo la persona, non una riga fissa della lista di Los Verado.
        // Se non ci sono rapporti, scegliamo una fonte attiva nello scenario.
        auto target = world.people.begin();
        int best = -1;
        for (auto it = world.people.begin(); it != world.people.end(); ++it) {
            if (initialConfig.households && it->household < 0)
                continue;
            const auto &links = it->contacts;
            const int score =
                (links[0].lastDay > 0) + (links[1].lastDay > 0) +
                (it - world.people.begin() == 21 && (links[0].lastDay || links[1].lastDay) ? 2 : 0);
            if (score > best) {
                best = score;
                target = it;
            }
        }
        // Il caso Provenienza segue sempre Fabio (id 21), anche senza rapporti.
        if (initialConfig.provenance && !initialConfig.households)
            target = world.people.begin() + 21;
        press("place" + to_string(target->district));
        press("people");
        const int row =
            std::count_if(world.people.begin(), target, [this](const auto &p) { return p.district == dist; });
        for (int i = 0; i < row / 12; ++i)
            press("nextPeople");
        press("person" + to_string(row % 12));
        // Fabio al giorno 61. La scheda non deve avanzare il mondo né
        // modificare la selezione. Il cambio di lingua rilegge gli stessi dati.
        if (initialConfig.provenance && !initialConfig.households) {
            const int id = subject, start = offset, place = dist;
            const auto before = world.rng;
            draw();
            for (size_t n = 0; n < buttons.size(); ++n) {
                key(SDLK_TAB);
                if (buttons.at(focus).id == "routine")
                    break;
            }
            check(focus >= 0 && buttons.at(focus).id == "routine", "routine focus");
            key(SDLK_RETURN);
            check(showRoutine && routine.available && routine.day == 62, "routine forecast");
            shot("20-giornata");
            auto prediction = routine;
            key(SDLK_L);
            draw();
            press("lang");
            key(SDLK_ESCAPE);
            check(!showRoutine && prediction == routine && subject == id, "routine back");
            press("routine");
            press("profile");
            check(!showRoutine && prediction == routine && world.rng == before && world.day == 61 &&
                      subject == id && dist == place && offset == start, "routine read only");
            auto copy = world;
            copy.advance();
            check(copy.people[id].district == prediction.destination &&
                      copy.people[id].activityId == prediction.activity, "routine next day");
        }
        press("ties");
        shot("15-legami");
        const auto subjectBefore = subject, offsetBefore = offset, districtBefore = dist;
        const auto rngBefore = world.rng;
        press("listening");
        check(showListening && listening.available && listening.day == 62, "listening tomorrow");
        if (!initialConfig.households)
            shot("17-ascolto");
        const auto predicted = listening;
        draw();
        check(std::any_of(buttons.begin(), buttons.end(), [](const auto &b) { return b.id == "origins"; }) ==
                  initialConfig.provenance, "origins visibility");
        if (initialConfig.provenance) {
            press("origins");
            check(showOrigins && showListening, "origins open");
            if (!initialConfig.households)
                shot("18-provenienza");
            key(SDLK_L);
            draw();
            key(SDLK_L);
            key(SDLK_ESCAPE);
            check(!showOrigins && showListening && listening == predicted, "origins escape");
            press("origins");
            press("listening");
            check(!showOrigins && showListening && listening == predicted, "origins back");
        }
        press("lang");
        draw();
        key(SDLK_L);
        check(listening == predicted && showListening, "translate listening");
        press("ties");
        check(!showListening && showTies && world.day == 61 && world.rng == rngBefore &&
                  subject == subjectBefore && offset == offsetBefore && dist == districtBefore,
              "listening read only");
        press("profile");
        press("journeys");
        shot("16-percorsi");
        press("profile");
        if (initialConfig.households) {
            const auto selected = subject, start = offset, currentDist = dist;
            const auto rng = world.rng;
            draw();
            for (size_t n = 0; n < buttons.size(); ++n) {
                key(SDLK_TAB);
                if (buttons.at(focus).id == "household")
                    break;
            }
            check(focus >= 0 && buttons.at(focus).id == "household", "household focus");
            key(SDLK_RETURN);
            shot("17-nucleo");
            check(showHousehold && hasHousehold(), "household open");
            press("lang");
            draw();
            key(SDLK_L);
            key(SDLK_ESCAPE);
            check(!showHousehold && page == Page::People && subject == selected && offset == start &&
                      dist == currentDist,
                  "household return");
            press("household");
            press("profile");
            check(!showHousehold && world.rng == rng && subject == selected, "household read only");
            press("household");
            const auto members = world.people[selected].household;
            const auto bias = world.people[selected].householdBias;
            slot = 3;
            key(SDLK_F5);
            check(showHousehold && world.rng == rng, "household save");
            key(SDLK_F9);
            check(!showHousehold && page == Page::Map && world.day == 61 && world.rng == rng &&
                      world.people[selected].household == members &&
                      world.people[selected].householdBias == bias,
                  "reopen households");
            slot = 1;
            press("place" + to_string(currentDist));
            press("people");
            for (int i = 0; i < row / 12; ++i)
                press("nextPeople");
            press("person" + to_string(row % 12));
            press("household");
            draw();
            check(subject == selected && offset == start && showHousehold, "household after load");
        }
        press("close");
        if (initialConfig.provenance && !initialConfig.households) {
            // Le prime righe variano con la densità e i trasferimenti. Ritrova
            // il soggetto per id nel centro effettivo, anche con semi diversi.
            world = World(initialConfig);
            world.advance(2);
            const auto before = world.rng;
            const int chosen = 100;
            const int district = world.people.at(chosen).district;
            const auto rank = std::count_if(world.people.begin(), world.people.begin() + chosen,
                                             [district](const auto &q) { return q.district == district; });
            const int originalLayer = layer;
            layer = 0;
            press("place" + to_string(district));
            key(SDLK_P);
            for (int i = 0; i < rank / 12; ++i)
                press("nextPeople");
            press("person" + to_string(rank % 12));
            press("ties");
            press("listening");
            press("origins");
            press("trace");
            check(subject == chosen && showTrace && traceContact == 0, "trace subject");
            shot("19-traccia");
            key(SDLK_RIGHT);
            check(traceContact == 1, "trace colleague");
            press("lang");
            draw();
            key(SDLK_L);
            key(SDLK_LEFT);
            check(traceContact == 0, "trace neighbour");
            press("trace1");
            press("trace0");
            press("origins");
            check(!showTrace && showOrigins && subject == chosen, "trace back");
            press("trace");
            press("trace1");
            key(SDLK_ESCAPE);
            check(!showTrace && showOrigins && world.rng == before && world.day == 3, "trace escape");
            press("trace");
            check(traceContact == 0, "trace reset");
            press("close");
            layer = originalLayer;
        }
        if (initialConfig.mutual) {
            // Los Verado al giorno 2, prima di riavviare la ricerca del ricevente.
            world = World(initialConfig);
            world.advance();
            press("place9");
            key(SDLK_I);
            press("requests");
            shot("19-richieste");
            const auto aid = summary;
            const auto estimate = outlook;
            const auto randomState = world.rng;
            check(showRequests && requestDist == 9 && aid.available && estimate.days == 7 &&
                  aid.requests == aid.served + aid.noDonor + aid.contested, "requests day 2");
            key(SDLK_LEFT);
            check(requestDist == 8 && dist == 9, "requests left");
            press("rnext");
            press("lang");
            draw();
            key(SDLK_L);
            check(summary == aid && outlook == estimate, "requests restore");
            press("rprev");
            key(SDLK_RIGHT);
            press("rback");
            check(!showRequests && page == Page::Local && dist == 9, "requests back");
            press("requests");
            key(SDLK_RIGHT);
            key(SDLK_ESCAPE);
            check(!showRequests && page == Page::Local && world.day == 2 && dist == 9 &&
                  world.rng == randomState, "requests escape");
            press("close");
            // Trova il primo ricevente in ordine di elenco del primo giorno
            // con scambi. In assenza di scambi mostra un civile senza aiuto.
            world = World(initialConfig);
            int receiver = -1;
            for (int step = 0; step < 90 && receiver < 0; ++step) {
                world.advance();
                for (int id = 2; id < int(world.people.size()); ++id)
                    if (world.people[id].aidDelta < 0) {
                        receiver = id;
                        break;
                    }
            }
            if (receiver < 0)
                for (int id = 2; id < int(world.people.size()); ++id)
                    if (!world.people[id].unit && world.people[id].roleId != 3) {
                        receiver = id;
                        break;
                    }
            const auto person = world.people.at(receiver);
            const int position = person.district, day = world.day, oldLayer = layer;
            const auto before = world.rng;
            const auto rank = std::count_if(world.people.begin(), world.people.begin() + receiver,
                                             [position](const auto &q) { return q.district == position; });
            layer = 0;
            press("place" + to_string(position));
            key(SDLK_P);
            for (int i = 0; i < rank / 12; ++i)
                press("nextPeople");
            press("person" + to_string(rank % 12));
            draw();
            for (size_t n = 0; n < buttons.size(); ++n) {
                key(SDLK_TAB);
                if (buttons.at(focus).id == "exchange")
                    break;
            }
            check(focus >= 0 && buttons.at(focus).id == "exchange", "exchange focus");
            key(SDLK_RETURN);
            shot("18-mutuo");
            check(showExchange && subject == receiver, "exchange open");
            key(SDLK_ESCAPE);
            check(!showExchange && subject == receiver && dist == position && offset == rank / 12 * 12,
                  "exchange escape");
            press("exchange");
            press("profile");
            check(!showExchange && world.day == day && world.rng == before, "exchange back");
            press("exchange");
            slot = 3;
            key(SDLK_F5);
            key(SDLK_L);
            draw();
            check(showExchange && world.rng == before, "exchange language");
            key(SDLK_F9);
            const auto &loaded = world.people.at(receiver);
            check(!showExchange && page == Page::Map && world.config.mutual && world.day == day &&
                  world.rng == before && loaded.aidPartner == person.aidPartner &&
                  loaded.aidBefore == person.aidBefore && loaded.aidDelta == person.aidDelta &&
                  loaded.aidReceived == person.aidReceived && loaded.aidGiven == person.aidGiven,
                  "exchange save");
            key(SDLK_L);
            slot = 1;
            layer = oldLayer;
        }
        if (initialConfig.hosting) {
            // Lettura su una partita pulita, indipendente dalle prove degli altri sistemi.
            world = World(initialConfig);
            world.advance(30);
            const auto prior = world.rng;
            dist = 0;
            key(SDLK_D);
            draw();
            for (size_t i = 0; i < buttons.size(); ++i) {
                key(SDLK_TAB);
                if (buttons.at(focus).id == "hostingList")
                    break;
            }
            key(SDLK_RETURN);
            check(showHosting && hostDist == 0, "hosting keyboard");
            draw();
            check(std::any_of(buttons.begin(), buttons.end(), [](const auto &b) { return b.id == "hostLoadList"; })
                      == initialConfig.hostLoad, "household load access");
            if (initialConfig.hostLoad) {
                // Il massimo si calcola sulla decisione di oggi, non sul valore di domani.
                press("hostLoadList");
                press("hostLoadMax");
                shot("31-carico");
                const int peak = loadDist;
                // La previsione resta fissa tra le due lingue e tutte le sere.
                draw();
                for (size_t i = 0; i < buttons.size(); ++i) {
                    key(SDLK_TAB);
                    if (buttons.at(focus).id == "support")
                        break;
                }
                check(focus >= 0 && buttons.at(focus).id == "support", "support keyboard");
                key(SDLK_RETURN);
                shot("32-sostegno");
                check(showSupport && !supportDay && support.available && support.days == 7, "support totals");
                const auto forecastLoad = support;
                const int funds = world.budget;
                key(SDLK_LEFT);
                check(supportDay == 7, "support last");
                key(SDLK_L);
                press("supportNext");
                check(supportDay == 1, "support first");
                press("supportPrev");
                press("supportTotals");
                key(SDLK_L);
                key(SDLK_RIGHT);
                check(supportDay == 1 && support == forecastLoad && world.rng == prior, "support unchanged");
                if (support.branches[1].available) {
                    press("supportOrder");
                    check(page == Page::Orders && action == 3 && agent == 2 && dist == peak &&
                          world.budget == funds && world.rng == prior, "support prepare");
                    key(SDLK_ESCAPE);
                    check(page == Page::Brief && showSupport && supportDay == 1 && dist == 0 &&
                          world.budget == funds && world.rng == prior, "support cancel");
                }
                key(SDLK_ESCAPE);
                check(!showSupport && showLoad && loadDist == peak && !loadPage, "support back");
                std::array<int, 26> blocked{};
                for (const auto &p : world.people)
                    if (p.hostChoice == 2)
                        ++blocked[p.home];
                check(showLoad && peak == int(std::max_element(blocked.begin(), blocked.end()) - blocked.begin()),
                      "household load maximum");
                if (families[peak].size() > 7) {
                    key(SDLK_DOWN);
                    check(loadPage == 1, "household load page");
                    press("support");
                    press("supportBack");
                    check(showLoad && !showSupport && loadPage == 1 && loadDist == peak, "support restore page");
                    press("hostLoadUp");
                }
                key(SDLK_L);
                key(SDLK_LEFT);
                check(loadDist == (peak + 25) % 26 && loadPage == 0, "household load previous");
                press("hostLoadNext");
                key(SDLK_L);
                check(loadDist == peak, "household load next");
                key(SDLK_ESCAPE);
                check(!showLoad && showHosting && !hostDist && !hostPage && world.rng == prior, "household load back");
                press("hostLoadList");
                press("hostLoadBack");
            }
            if (islandGuests)
                press("hostingMax");
            shot("28-ospitalita");
            const int d = hostDist;
            const auto previous = hosts;
            // Tastiera e mouse aprono la stessa proiezione. La lingua
            // e le frecce non devono cambiare il gruppo o il centro.
            draw();
            for (size_t i = 0; i < buttons.size(); ++i) {
                key(SDLK_TAB);
                if (buttons.at(focus).id == "hostRelief")
                    break;
            }
            check(focus >= 0 && buttons.at(focus).id == "hostRelief", "hosting relief keyboard");
            key(SDLK_RETURN);
            shot("29-soccorsi");
            check(showHostRelief && hostRelief.available, "hosting relief open");
            const auto projection = hostRelief;
            key(SDLK_L);
            key(SDLK_RIGHT);
            key(SDLK_DOWN);
            draw();
            key(SDLK_L);
            key(SDLK_ESCAPE);
            check(!showHostRelief && showHosting && hostDist == d && hostPage == 0 &&
                  hostRelief == projection && world.rng == prior, "hosting relief escape");
            press("hostRelief");
            press("hostReliefBack");
            check(!showHostRelief && hostDist == d && hostPage == 0, "hosting relief back");
            key(SDLK_L);
            draw();
            if (hosts[d].size() > 6) {
                key(SDLK_DOWN);
                check(hostPage == 1, "hosting page");
                press("hostUp");
            }
            if (islandGuests) {
                key(SDLK_RIGHT);
                check(!hosts[hostDist].empty(), "active district");
                press("hostPrev");
                check(hostDist == d, "hosting previous");
            }
            key(SDLK_ESCAPE);
            check(!showHosting && page == Page::Brief, "hosting escape");
            press("hostingList");
            key(SDLK_F5);
            key(SDLK_L);
            key(SDLK_F9);
            check(page == Page::Map && world.day == 31 && world.rng == prior, "hosting load");
            key(SDLK_D);
            press("hostingList");
            check(hosts == previous, "hosting pairs restored");
            if (initialConfig.hostLoad) {
                press("hostLoadList");
                const auto recorded = choices;
                key(SDLK_F5);
                key(SDLK_L);
                key(SDLK_F9);
                key(SDLK_D);
                press("hostingList");
                press("hostLoadList");
                check(choices == recorded && world.rng == prior && world.day == 31, "load saved choices");
                key(SDLK_L);
                press("hostLoadBack");
            }
            press("hostingBack");
            press("continue");
            // Verifica l'invio su una copia senza sovrascrivere i salvataggi.
            const auto oldWorld = world;
            const int oldAction = action, oldAgent = agent, oldDist = dist;
            for (bool send : {false, true}) {
                dist = (d + 1) % 26;
                key(SDLK_D);
                press("hostingList");
                if (islandGuests)
                    press("hostingMax");
                else
                    hostDist = d;
                press("hostRelief");
                check(hostRelief == projection && hostDist == d, "hosting relief selected");
                if (!projection.branches[1].available) {
                    draw();
                    check(std::none_of(buttons.begin(), buttons.end(), [](const auto &b) { return b.id == "hostOrder"; }),
                          "hosting relief denied");
                    openPage(Page::Map);
                    break;
                }
                press("hostOrder");
                check(page == Page::Orders && agent == 2 && action == 3 && dist == d &&
                      world.budget == oldWorld.budget && world.rng == prior, "hosting relief prepared");
                if (!send) {
                    key(SDLK_ESCAPE);
                    check(page == Page::Map && world.budget == oldWorld.budget && world.rng == prior,
                          "hosting relief cancel");
                } else {
                    press("confirm");
                    check(page == Page::Map && world.budget == oldWorld.budget - projection.branches[1].cost &&
                          world.agents[2].busy > 0 && world.day == 31, "hosting relief confirmed");
                }
            }
            if (initialConfig.hostLoad) {
                // Il confronto resta accessibile anche con agente occupato e
                // senza sfollati. Non scrivere le prove d'invio negli archivi.
                world = oldWorld;
                dist = oldDist;
                key(SDLK_D);
                press("hostingList");
                press("hostLoadList");
                press("hostLoadMax");
                const int peak = loadDist;
                press("support");
                if (support.branches[1].available) {
                    const int cost = support.branches[1].cost;
                    press("supportOrder");
                    press("confirm");
                    check(page == Page::Map && world.budget == oldWorld.budget - cost &&
                          world.agents[2].busy > 0 && world.agents[2].target == peak && world.day == 31,
                          "support confirmed");
                } else
                    openPage(Page::Map);
                key(SDLK_D);
                press("hostingList");
                press("hostLoadList");
                press("hostLoadMax");
                press("support");
                draw();
                check(!support.branches[1].available && support.branches[0].available &&
                      std::none_of(buttons.begin(), buttons.end(), [](const auto &b) { return b.id == "supportOrder"; }),
                      "support unavailable");
                openPage(Page::Map);
                world = World(initialConfig);
                dist = 0;
                key(SDLK_D);
                press("hostingList");
                press("hostLoadList");
                press("support");
                check(showSupport && support.branches[0].days[0].displaced == 0, "support before displacement");
                openPage(Page::Map);
            }
            // Partita illustrativa separata, senza scritture negli slot del collaudo.
            Config demo;
            demo.seed = 38007;
            demo.sandbox = demo.contacts = demo.hosting = true;
            demo.households = 2;
            demo.crisis = 72;
            demo.rumors = 80;
            demo.repression = 78;
            demo.budget = 165;
            world = World(demo);
            world.advance(30);
            const auto prior31 = world.rng;
            dist = 0;
            key(SDLK_D);
            press("hostingList");
            press("hostingMax");
            press("hostRelief");
            press("returns");
            check(showReturns && returnIndex == 0 && hostDist == 9 && hostRelief.members == 17 &&
                  hostRelief.branches[0].paths[0].person == 434, "returns first");
            const auto routes = hostRelief;
            shot("30-rientri");
            key(SDLK_DOWN);
            check(returnIndex == 0 && until, "returns repeat");
            press("returnNext");
            check(returnIndex == 1, "returns next");
            key(SDLK_LEFT);
            key(SDLK_UP);
            check(routes.branches[0].paths[returnIndex].person == 447, "returns find");
            key(SDLK_L);
            press("findDeparture");
            key(SDLK_L);
            check(returnIndex == 0 && showReturns, "returns departure");
            key(SDLK_ESCAPE);
            check(!showReturns && showHostRelief && hostDist == 9 && hostRelief == routes &&
                  prior31 == world.rng && world.day == 31, "returns escape");
            press("returns");
            press("returnsBack");
            openPage(Page::Map);
            // Senza fondi rimangono consultabili tutti i percorsi senza ordine.
            world.budget = 0;
            key(SDLK_D);
            press("hostingList");
            press("hostingMax");
            press("hostRelief");
            press("returns");
            key(SDLK_RIGHT);
            press("findReturn");
            check(showReturns && hostRelief.branches[1].paths.empty() && prior31 == world.rng,
                  "returns unavailable");
            openPage(Page::Map);
            world = oldWorld;
            dist = oldDist;
            agent = oldAgent;
            action = oldAction;
        }
        world = saved;
    }
    press("place0");
    key(SDLK_P);
    press("nextPeople");
    draw();
    const int origin = subject;
    const auto originRng = world.rng;
    check(offset == 12 && origin >= 12, "page selection");
    press("ties");
    for (int k = 0; k < 2; k++) {
        int source = world.people[origin].contacts[k].person;
        press("contact" + to_string(k));
        check(showTies && subject == source && dist == world.people[source].district, "visit source");
        draw();
        for (size_t i = 0; i < buttons.size(); ++i) {
            key(SDLK_TAB);
            if (buttons.at(focus).id == "listening")
                break;
        }
        check(focus >= 0 && buttons.at(focus).id == "listening", "listening keyboard");
        key(SDLK_RETURN);
        check(showListening && listening.available && listening.day == world.day + 1,
              "listening on visit");
        key(SDLK_ESCAPE);
        check(!showListening && showTies && visits.size() == 1 && subject == source,
              "restore visited source");
        key(SDLK_L);
        press("profile");
        check(!showTies && subject == source, "source profile");
        const int row = offset;
        draw();
        for (size_t i = 0; i < buttons.size(); ++i) {
            key(SDLK_TAB);
            if (buttons.at(focus).id == "journeys")
                break;
        }
        check(focus >= 0 && buttons.at(focus).id == "journeys", "journeys focus");
        key(SDLK_RETURN);
        key(SDLK_L);
        draw();
        check(showJourneys && visits.size() == 1 && subject == source && offset == row, "source journeys");
        if (k)
            key(SDLK_ESCAPE);
        else
            press("profile");
        check(!showJourneys && visits.size() == 1 && subject == source && offset == row, "journeys return");
        press("ties");
        if (k)
            key(SDLK_ESCAPE);
        else
            press("back");
        check(dist == 0 && offset == 12 && subject == origin && showTies && visits.empty(),
              "return to subject");
    }
    check(world.rng == originRng, "ties isolation");
    key(SDLK_ESCAPE);
    check(page == Page::People && !showTies, "close ties");
    press("close");
    press("setup");
    press("campaign");
    setup.deadline = 10;
    press("start");
    press("continue");
    days(10);
    check(page == Page::Result, "outcome");
    shot("13-esito");
    press("lang");
    check(!world.outcome.empty() && world.english == en, "result translation");
    press("lang");
    press("continue");
    press("setup");
    auto before = setup.crisis;
    press(before == 100 ? "minus2" : "plus2");
    check(setup.crisis != before, "config");
    press("close");
    draw();
    key(SDLK_TAB);
    key(SDLK_RETURN);
    check(page == Page::Brief, "keyboard");
    std::cout << t("Interfaccia verificata", "UI tests passed") << "  " << (en ? "EN" : "IT") << "\n";
}

namespace {
struct Options {
    string lang, scenario, csv, policy = "observe";
    fs::path data, shot, gallery;
    int days = -1, compare = 0, separations = 0, place = 0;
    std::optional<unsigned> seed;
    bool sandbox = false, test = false, help = false;
};
Options parse(int argc, char **argv) {
    Options o;
    bool separateConflict = false;
    for (int i = 1; i < argc; ++i) {
        string a = argv[i];
        if (a == "--policy" || a == "--place" || a == "--self-test" || a == "--gallery" ||
            a == "--snapshot" || a == "--compare")
            separateConflict = true;
        auto fail = [&]() { throw std::runtime_error("Parametro non valido / Invalid argument " + a); };
        auto value = [&]() {
            if (i + 1 >= argc)
                fail();
            return string(argv[++i]);
        };
        auto number = [&](unsigned max) {
            string v = value();
            unsigned n = 0;
            auto [e, c] = std::from_chars(v.data(), v.data() + v.size(), n);
            if (c != std::errc{} || e != v.data() + v.size() || n > max)
                fail();
            return n;
        };
        if (a == "--lang") {
            o.lang = value();
            if (o.lang != "it" && o.lang != "en")
                fail();
        } else if (a == "--scenario") {
            if (!o.scenario.empty())
                fail();
            o.scenario = value();
            if (o.scenario.empty())
                fail();
        } else if (a == "--policy")
            o.policy = value();
        else if (a == "--csv") {
            o.csv = value();
            if (o.csv.empty() || o.csv.starts_with("--"))
                fail();
        } else if (a == "--data")
            o.data = value();
        else if (a == "--seed")
            o.seed = number(UINT32_MAX);
        else if (a == "--place")
            o.place = int(number(25));
        else if (a == "--days")
            o.days = int(number(3650));
        else if (a == "--compare") {
            o.compare = int(number(10000));
            if (!o.compare)
                fail();
        } else if (a == "--separations") {
            if (o.separations)
                fail();
            o.separations = int(number(10000));
            if (!o.separations)
                fail();
        } else if (a == "--sandbox")
            o.sandbox = true;
        else if (a == "--self-test")
            o.test = true;
        else if (a == "--snapshot")
            o.shot = value();
        else if (a == "--gallery")
            o.gallery = value();
        else if (a == "--help" || a == "-h")
            o.help = true;
        else
            fail();
    }
    if (o.separations && separateConflict)
        throw std::runtime_error("--separations incompatibile con / incompatible with --compare, --policy, "
                                 "--place, --self-test, --gallery, --snapshot");
    return o;
}
void require(bool ok) {
    if (!ok)
        throw std::runtime_error(SDL_GetError());
}
int run(Options o) {
    if (o.help) {
        std::cout << "Central Intelligence / Sao Madrigal\n"
                     "  --lang it|en   --scenario FILE   --sandbox   --seed N   --place N   --data DIR\n"
                     "  --days N   --policy observe|relief|opposition|pressure   --csv FILE\n"
                     "  --compare N | --separations N (households=1,2)\n"
                     "  --self-test   --snapshot FILE.bmp   --gallery DIR\n";
        return 0;
    }
    if (o.data.empty()) {
        char *path = SDL_GetPrefPath("Melchior", "Cintel");
        require(path);
        o.data = path;
        SDL_free(path);
    }
    fs::create_directories(o.data);
    if (o.lang.empty())
        std::ifstream(o.data / "lingua.txt") >> o.lang;
    bool en = o.lang == "en";
    ci::setEnglish(en);
    Config cfg;
    string err;
    // Si valida prima l'intero scenario. --sandbox non può trasformare un
    // file incoerente con contacts=1 e sandbox=0 in una configurazione valida.
    if (!o.scenario.empty() && !ci::readConfig(o.scenario, cfg, err))
        throw std::runtime_error(err);
    if (o.seed)
        cfg.seed = *o.seed;
    if (o.sandbox)
        cfg.sandbox = true;
    auto policy = ci::Policy::Observe;
    if (o.policy == "relief")
        policy = ci::Policy::Relief;
    else if (o.policy == "opposition")
        policy = ci::Policy::Opposition;
    else if (o.policy == "pressure")
        policy = ci::Policy::Pressure;
    else if (o.policy != "observe")
        throw std::runtime_error("--policy " + o.policy);
    if (o.separations) {
        if (!cfg.households)
            throw std::runtime_error(en ? "--separations requires households=1 or 2"
                                        : "--separations richiede households=1 o 2");
        if (o.csv.empty())
            o.csv = "separazioni.csv";
        if (!ci::compareSeparations(cfg, o.days < 0 ? 30 : o.days, o.separations, o.csv))
            throw std::runtime_error("--separations " + o.csv);
        std::cout << o.csv << "\n";
        return 0;
    }
    if (o.compare) {
        if (o.csv.empty())
            o.csv = "confronto.csv";
        if (!ci::compare(cfg, o.days < 0 ? 30 : o.days, o.compare, o.csv))
            throw std::runtime_error(o.csv);
        std::cout << o.csv << "\n";
        return 0;
    }
    auto app = std::make_unique<UI>();
    auto &ui = *app;
    ui.world = World(cfg);
    ui.dist = o.place;
    ui.data = o.data;
    ui.lang(en);
    if (o.days >= 0)
        ci::simulate(ui.world, o.days, policy);
    if (!o.csv.empty() && !ui.world.csv(o.csv))
        throw std::runtime_error(o.csv);
    bool testing = o.test || !o.gallery.empty();
    bool single = !o.shot.empty();
    if (!testing && !single && (o.days >= 0 || !o.csv.empty())) {
        auto s = ui.world.stats();
        std::cout << (en ? "Day " : "Giorno ") << s.day << "  " << ui.world.objective() << "\n";
        return 0;
    }
    if (testing || single)
        SDL_SetHint(SDL_HINT_VIDEO_DRIVER, "dummy");
    if (testing)
        SDL_SetHint(SDL_HINT_AUDIO_DRIVER, "dummy");
    require(SDL_Init(SDL_INIT_VIDEO));
    ui.open(fs::path(SDL_GetBasePath()) / "arte");
    if (single) {
        ui.draw();
        require(ui.capture(o.shot));
        if (!testing)
            return 0;
    }
    // Presentazione. La conversione indicizzata -> ARGB avviene soltanto qui.
    auto flags = testing ? SDL_WINDOW_HIDDEN : SDL_WINDOW_RESIZABLE;
    auto win = SDL_CreateWindow("Central Intelligence  /  Sao Madrigal", W, H, flags);
    require(win);
    SDL_SetWindowMinimumSize(win, 640, 360);
    auto renderer = SDL_CreateRenderer(win, nullptr);
    require(renderer);
    require(SDL_SetRenderLogicalPresentation(renderer, W, H, SDL_LOGICAL_PRESENTATION_LETTERBOX));
    auto texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, W, H);
    require(texture);
    require(SDL_SetTextureScaleMode(texture, SDL_SCALEMODE_NEAREST));
    auto present = [&]() {
        void *pixels = nullptr;
        int pitch = 0;
        require(SDL_LockTexture(texture, nullptr, &pixels, &pitch));
        for (int y = 0; y < H; y++) {
            auto row = reinterpret_cast<Uint32 *>(static_cast<Byte *>(pixels) + y * pitch);
            for (int x = 0; x < W; x++)
                row[x] = ui.rgba[ui.buf[y * W + x]];
        }
        SDL_UnlockTexture(texture);
        SDL_RenderClear(renderer);
        require(SDL_RenderTexture(renderer, texture, nullptr, nullptr));
        require(SDL_RenderPresent(renderer));
    };
    soundInit();
    string audio;
    if (!testing && std::ifstream(o.data / "audio.txt") >> audio && audio == "off" && soundEnabled())
        soundToggle();
    ui.draw();
    present();
    if (testing)
        ui.testRun(o.gallery);
    while (!testing && ui.running) {
        Uint64 start = SDL_GetTicks();
        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_EVENT_QUIT)
                ui.running = false;
            if (e.type == SDL_EVENT_KEY_DOWN && !e.key.repeat) {
                if (e.key.key == SDLK_F11)
                    SDL_SetWindowFullscreen(win, !(SDL_GetWindowFlags(win) & SDL_WINDOW_FULLSCREEN));
                else
                    ui.key(e.key.key);
                ui.draw();
            }
            if (e.type == SDL_EVENT_MOUSE_MOTION || e.type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
                SDL_ConvertEventToRenderCoordinates(renderer, &e);
                if (e.type == SDL_EVENT_MOUSE_MOTION) {
                    ui.mx = int(e.motion.x);
                    ui.my = int(e.motion.y);
                } else {
                    if (e.button.button == SDL_BUTTON_LEFT)
                        ui.click(int(e.button.x), int(e.button.y));
                    if (e.button.button == SDL_BUTTON_RIGHT)
                        ui.key(SDLK_ESCAPE);
                    ui.draw();
                }
            }
        }
        constexpr Uint64 interval[] = {0, 2100, 850, 240};
        if (ui.speed && SDL_GetTicks() - ui.lastDay >= interval[ui.speed])
            ui.days(1);
        ui.draw();
        present();
        auto elapsed = SDL_GetTicks() - start;
        if (elapsed < 33)
            SDL_Delay(Uint32(33 - elapsed));
    }
    soundClose();
    SDL_DestroyTexture(texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(win);
    return 0;
}
} // namespace
int main(int argc, char **argv) {
    int result = 1;
    try {
        result = run(parse(argc, argv));
    } catch (const std::exception &e) {
        std::cerr << "Cintel: " << e.what() << "\n";
    }
    SDL_Quit();
    return result;
}
