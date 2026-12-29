#include "ui.hpp"
#include "simboli_carta.hpp"

// Il colore dei comandi indica selezione (1) o azione principale (2).
void UI::button(int x, int y, int w, int h, const string &label, Fn fn, string id, int style, int f) {
    Box b{x, y, w, h};
    bool hot = b.has(mx, my);
    if (f > 0 && width(label, f) > w - 6)
        --f;
    if (style == 2)
        bevel(x, y, w, h, hot ? 22 : 21, 23, 18);
    else if (style == 1)
        bevel(x, y, w, h, hot ? 26 : 25, 28, 24);
    else
        bevel(x, y, w, h, hot ? 6 : 4, hot ? 10 : 7, 0);
    int heights[] = {7, 9, 10, 14, 17};
    int c = style == 2 ? 1 : style == 1 ? 30 : hot ? 15 : 12;
    center(x + w / 2, y + (h - heights[f]) / 2, label, c, f);
    if (fn)
        hit(b, fn, id);
}
void UI::lang(bool e, bool save) {
    en = e;
    world.setEnglish(en);
    until = 0;
    if (save) {
        std::ofstream out(data / "lingua.txt");
        out << (e ? "en" : "it");
        if (!out)
            tell(t("Preferenza non salvata", "Preference not saved"));
    }
}
void UI::days(int n) {
    bool pending = world.outcome.empty();
    world.advance(n);
    lastDay = SDL_GetTicks();
    if (!world.log.empty() && world.log.back().day == world.day)
        soundPlay(world.log.back().severity == 2 ? 5 : 4);
    if (pending && !world.outcome.empty())
        openPage(Page::Result);
}
// I bottoni sono registrati nel medesimo ordine di disegno. La finestra
// modale ricrea da sola la sua lista, impedendo clic sulla carta sottostante.
void UI::click(int x, int y) {
    focus = -1;
    for (auto it = buttons.rbegin(); it != buttons.rend(); it++)
        if (it->box.has(x, y)) {
            auto fn = it->fire;
            fn();
            return;
        }
}
void UI::key(SDL_Keycode k) {
    if (k == SDLK_TAB && !buttons.empty()) {
        int n = int(buttons.size());
        if (SDL_GetModState() & SDL_KMOD_SHIFT)
            focus = focus < 0 ? n - 1 : (focus + n - 1) % n;
        else
            focus = (focus + 1) % n;
        return;
    }
    if (k == SDLK_RETURN && focus >= 0 && focus < int(buttons.size())) {
        auto fn = buttons[focus].fire;
        focus = -1;
        fn();
        return;
    }
    focus = -1;
    if (k == SDLK_S) {
        toggleAudio();
        return;
    }
    if (k == SDLK_L) {
        lang(!en, true);
        return;
    }
    // B cambia solo la configurazione provvisoria. La partita attiva
    // conserva i bollettini fino alla conferma di una nuova sessione.
    if (page == Page::Setup && setup.sandbox && k == SDLK_B) {
        setup.bulletin = !setup.bulletin;
        focus = -1;
        return;
    }
    if (k == SDLK_ESCAPE) {
        // Il registro appartiene al profilo. Chiuderlo non consuma la
        // cronologia delle visite alle fonti personali.
        if (page == Page::Orders && orderFromSupport) {
            // Esc restituisce il confronto esatto. L'ordine non è stato
            // confermato e il tempo è rimasto fermo.
            dist = supportOrigin;
            agent = supportAgent;
            action = supportAction;
            openPage(Page::Brief);
            showHosting = showLoad = showSupport = true;
        } else if (page == Page::Brief && showSupport)
            showSupport = false;
        else if (page == Page::Brief && showLoad)
            showLoad = false;
        else if (page == Page::Brief && showReturns) {
            showReturns = false;
            until = 0;
        } else if (page == Page::Brief && showHostRelief)
            showHostRelief = false;
        else if (page == Page::Brief && showHosting)
            showHosting = false;
        else if (page == Page::Brief && showFlows)
            showFlows = false;
        else if (page == Page::Brief && showResponse)
            showResponse = false;
        else if (page == Page::Brief && showHandovers)
            showHandovers = false;
        else if (page == Page::Brief && showDuration)
            showDuration = false;
        else if (page == Page::Brief && showReview)
            showReview = false;
        else if (page == Page::Brief && showCouncils)
            showCouncils = false;
        else if (page == Page::Brief && showGovernment)
            showGovernment = false;
        else if (page == Page::Local && showBulletin)
            showBulletin = false;
        else if (page == Page::Local && showIntel)
            showIntel = false;
        else if (page == Page::Local && showRelief)
            showRelief = false;
        else if (page == Page::Local && showShifts)
            showShifts = false;
        else if (page == Page::Local && showWorkforce)
            showWorkforce = false;
        else if (page == Page::Local && showRequests)
            showRequests = false;
        else if (page == Page::Local && showContinuity)
            closeContinuity();
        else if (page == Page::People && showTrace)
            showTrace = false;
        else if (page == Page::People && showOrigins)
            showOrigins = false;
        else if (page == Page::People && showListening)
            showListening = false;
        else if (page == Page::People && showExchange)
            showExchange = false;
        else if (page == Page::People && showRoutine)
            showRoutine = false;
        else if (page == Page::People && showForecast)
            showForecast = false;
        else if (page == Page::People && showHousehold)
            showHousehold = false;
        else if (page == Page::People && showJourneys)
            showJourneys = false;
        else if (page == Page::People && !visits.empty())
            backToPerson();
        else if (page == Page::People && showTies)
            showTies = false;
        else if (page == Page::People && workOrigin >= 0) {
            dist = workOrigin;
            openPage(Page::Local);
            readWork(workDist);
        } else
            openPage(page == Page::Map ? Page::File : Page::Map);
        return;
    }
    if (k == SDLK_F1) {
        openPage(Page::Help);
        return;
    }
    if (showSupport && (k == SDLK_LEFT || k == SDLK_RIGHT || k == SDLK_UP || k == SDLK_DOWN)) {
        if (k == SDLK_LEFT || k == SDLK_RIGHT)
            browseSupport(k == SDLK_LEFT ? -1 : 1);
        else
            supportDay = 0;
        return;
    }
    if (showLoad && (k == SDLK_LEFT || k == SDLK_RIGHT || k == SDLK_UP || k == SDLK_DOWN)) {
        browseLoad((k == SDLK_RIGHT) - (k == SDLK_LEFT), (k == SDLK_DOWN) - (k == SDLK_UP));
        return;
    }
    if (showReturns && (k == SDLK_LEFT || k == SDLK_RIGHT || k == SDLK_UP || k == SDLK_DOWN)) {
        browseReturns(k == SDLK_LEFT ? -1 : 1, k == SDLK_UP ? 1 : k == SDLK_DOWN ? 2 : 0);
        return;
    }
    if (showHosting && !showHostRelief && (k == SDLK_LEFT || k == SDLK_RIGHT || k == SDLK_UP || k == SDLK_DOWN)) {
        if (k == SDLK_LEFT || k == SDLK_RIGHT)
            browseHosting(k == SDLK_LEFT ? -1 : 1);
        else
            hostPage = clamp(hostPage + (k == SDLK_UP ? -1 : 1), 0, std::max(0, (int(hosts[hostDist].size()) - 1) / 6));
        return;
    }
    if (showReview && !showDuration && (k == SDLK_LEFT || k == SDLK_RIGHT)) {
        reviewPage = clamp(reviewPage + (k == SDLK_LEFT ? -1 : 1), 0, std::max(0, (int(reviews.size()) - 1) / 5));
        return;
    }
    if (showHandovers && (k == SDLK_LEFT || k == SDLK_RIGHT)) {
        stepHandover(k == SDLK_LEFT ? 1 : -1);
        return;
    }
    if (page == Page::People && showTrace && (k == SDLK_LEFT || k == SDLK_RIGHT)) {
        traceContact = 1 - traceContact;
        return;
    }
    if (page == Page::Local && showWorkforce && (k == SDLK_LEFT || k == SDLK_RIGHT)) {
        // Finché la tabella è aperta il turno di riferimento resta fisso.
        if (showRelief)
            return;
        if (showShifts)
            browseShifts(k == SDLK_LEFT ? -1 : 1);
        else
            readWork(workDist + (k == SDLK_LEFT ? -1 : 1));
        return;
    }
    const bool requests = page == Page::Local && showRequests;
    if (requests && (k == SDLK_LEFT || k == SDLK_RIGHT)) {
        readRequests(requestDist + (k == SDLK_LEFT ? -1 : 1));
        return;
    }
    const bool timeline = page == Page::Local && showContinuity;
    if (timeline && k == SDLK_N) {
        continuityDay = -1;
        return;
    }
    if (timeline && (k == SDLK_UP || k == SDLK_DOWN)) {
        // Si può passare a un'altra data solo se la colonna esiste.
        const int last = int(continuity[continuityDist].days.size()) - 1;
        if (last >= 0)
            continuityDay = clamp(continuityDay + (k == SDLK_UP ? 1 : -1), 0, last);
        return;
    }
    if (timeline && (k == SDLK_LEFT || k == SDLK_RIGHT)) {
        browseContinuity(k == SDLK_LEFT ? -1 : 1);
        return;
    }
    const bool files = page == Page::File || showHosting || showResponse || showHandovers || showGovernment || showWorkforce || requests || timeline ||
                       (page == Page::People && (showListening || showHousehold || showForecast || showRoutine || showExchange));
    if (files && (k == SDLK_F5 || k == SDLK_F9)) {
        useFile(k == SDLK_F5);
        return;
    }
    if (page != Page::Map)
        return;
    switch (k) {
    case SDLK_I:
        openPage(Page::Local);
        break;
    case SDLK_D:
        openPage(Page::Brief);
        break;
    case SDLK_A:
        openPage(Page::Agents);
        break;
    case SDLK_P:
        openPage(Page::People);
        break;
    case SDLK_R:
        openPage(Page::Log);
        break;
    case SDLK_O:
        openPage(Page::Orders);
        break;
    case SDLK_F:
        openPage(Page::File);
        break;
    case SDLK_T:
        openPage(Page::Trends);
        break;
    case SDLK_N:
        setup = world.config;
        openPage(Page::Setup);
        break;
    case SDLK_B:
        if (world.config.sandbox)
            compute();
        break;
    case SDLK_M:
        layer = (layer + 1) % 4;
        break;
    case SDLK_F5:
        useFile(true);
        break;
    case SDLK_F9:
        useFile(false);
        break;
    case SDLK_C:
        exportCSV();
        break;
    case SDLK_RIGHT:
        dist = (dist + 1) % 26;
        break;
    case SDLK_LEFT:
        dist = (dist + 25) % 26;
        break;
    case SDLK_RETURN:
        time(0);
        days(1);
        break;
    case SDLK_SPACE:
        time(speed ? 0 : 1);
        break;
    case SDLK_1:
    case SDLK_2:
    case SDLK_3:
        time(int(k - SDLK_0));
        break;
    }
}
void UI::draw() {
    tick = SDL_GetTicks();
    buttons.clear();
    buf.fill(1);
    header();
    map();
    district();
    dispatches();
    if (page != Page::Map) {
        // Retino a scacchiera, nessun canale alfa nel framebuffer.
        for (int y = 0; y < H; y++)
            for (int x = y & 1; x < W; x += 2)
                dot(x, y, 0);
        buttons.clear();
        switch (page) {
        case Page::Map:
            break;
        case Page::Local:
            local();
            break;
        case Page::Brief:
        case Page::Result:
            brief();
            break;
        case Page::Help:
            help();
            break;
        case Page::File:
            files();
            break;
        case Page::Orders:
            orders();
            break;
        case Page::Agents:
            agents();
            break;
        case Page::People:
            people();
            break;
        case Page::Log:
            log();
            break;
        case Page::Setup:
            setupForm();
            break;
        case Page::Trends:
            trends();
            break;
        case Page::Compare:
            compare();
            break;
        }
    }
    if (focus >= 0 && focus < int(buttons.size())) {
        auto b = buttons[focus].box;
        frame(b.x, b.y, b.w, b.h, 15);
    }
    if (tick < until) {
        int w = std::min(946, width(toast) + 36);
        bevel((W - w) / 2, 501, w, 29, 25, 29, 1);
        center(480, 510, toast, 31);
    }
}
void UI::header() {
    bevel(0, 0, 960, 49, 3, 7, 0);
    rect(0, 47, 960, 1, 7);
    // Stemma in ottone, meridiani e paralleli.
    int u = 32, v = 23;
    for (int s : {-1, 1})
        for (int i = 0; i < 4; i++) {
            line(u + 13 * s, v - 3 + 3 * i, u + s * (28 - 3 * i), v - 8 + 4 * i, 21);
            line(u + 13 * s, v - 2 + 3 * i, u + s * (28 - 3 * i), v - 7 + 4 * i, 18);
        }
    ring(u, v, 15, 19);
    ring(u, v, 14, 22);
    ring(u, v, 11, 21);
    for (int i = -10; i <= 10; i++)
        for (int s : {-1, 1})
            dot(u + s * int(std::sqrt(121 - i * i) * .5), v + i, 20);
    for (int i : {-5, 0, 5})
        line(u - 10, v + i, u + 10, v + i, 21);
    line(u, v - 11, u, v + 11, 21);
    string title = "CENTRAL INTELLIGENCE";
    text(67, 9, title, 0, 3, 300, -1);
    text(66, 8, title, ivory, 3, 300, -1);
    const int mode = world.config.households;
    const bool deployment = world.config.coordination;
    const bool compact = mode || deployment;
    text(compact ? 65 : 68, 30, deployment ? "Sao Madrigal" : "SAO MADRIGAL", gold, 0, 140, compact ? 0 : 1);
    rect(deployment ? 153 : mode ? 167 : 186, 30, 1, 7, 9);
    if (world.config.hostLoad)
        text(deployment ? 158 : 173, 30, t("Ospitalità / Carico", "Hosting / Load"), green, 0, 140);
    else if (world.config.coordination) {
        const auto model = mode == 2 ? t("Influenza", "Influence")
                           : mode == 1 ? t("Osserva", "Observe")
                           : world.config.contacts ? t("Legami", "Ties")
                                                   : world.config.bulletin ? t("Bollettino", "Bulletin") : t("Classico", "Classic");
        text(158, 30, t("Presidi / ", "Deployment / ") + model, green, 0, 155);
    } else if (mode)
        text(173, 30, householdMode(mode), green, 0, 140);
    else if (world.config.sandbox) {
        const string model =
            world.config.bulletin ? t("BOLLETTINO", "BULLETIN") :
            world.config.review ? t("LAB / RINVIO", "LAB / REVIEW") : world.config.hosting ? t("OSPITALITÀ", "HOSTING") : world.config.shifts ? t("LAB / TURNI", "LAB / SHIFTS") : world.config.mutual ? t("MUTUO AIUTO", "MUTUAL AID") : world.config.contacts ? t("LAB / LEGAMI", "LAB / TIES") : t("LAB / CLASSICO", "LAB / CLASSIC");
        text(198, 30, model, green, 0, 114);
    } else {
        text(198, 30, t("CAMPAGNA", "CAMPAIGN"), green, 0, 114, 1);
    }
    button(317, 10, 75, 28, t("Dossier", "Briefing"), [this] { openPage(Page::Brief); }, "brief");
    button(395, 10, 78, 28, t("Archivio", "Files"), [this] { openPage(Page::File); }, "file");
    button(
        476, 10, 59, 28, t("Nuova", "New"),
        [this] {
            setup = world.config;
            openPage(Page::Setup);
        },
        "setup");
    button(538, 10, 53, 28, en ? "EN/IT" : "IT/EN", [this] { lang(!en, true); }, "lang", 1, 0);
    button(594, 10, 24, 28, "?", [this] { openPage(Page::Help); }, "help", 0, 2);
    rect(630, 6, 1, 36, 7);
    text(644, 9, t("FONDI", "FUNDS"), muted, 0, 78, 1);
    text(644, 23, to_string(world.budget) + (world.budget > 9999 ? "" : " cr"), gold,
         world.budget > 999 ? 1 : 2);
    text(725, 9, t("GIORNO", "DAY"), muted, 0, 72, 1);
    text(725, 23, num(world.day), ivory, world.day > 99999 ? 1 : 2);
    for (int i = 0; i <= 3; i++) {
        int x = 796 + i * 31;
        button(x, 10, 29, 28, "", [this, i] { time(i); }, "speed" + to_string(i), speed == i ? 2 : 0);
        int c = speed == i ? 2 : ivory;
        if (!i) {
            rect(x + 10, 18, 3, 12, c);
            rect(x + 16, 18, 3, 12, c);
        } else
            for (int j = 0; j < i; j++)
                for (int k = 0; k < 6; k++)
                    rect(x + 15 - 3 * i + j * 6 + k, 18 + k, 1, 11 - k * 2, c);
    }
    button(
        920, 10, 32, 28, "+1",
        [this] {
            time(0);
            days(1);
        },
        "step");
}
void UI::map() {
    constexpr int ox = 9, oy = 58;
    bevel(6, 55, CW + 6, CH + 6, 2, 7, 0);
    copy(ox, oy, CW, CH, atlas);
    auto point = [&](int i) {
        auto &d = world.districts[i];
        return std::pair{ox + d.x * CW / 1000, oy + d.y * CH / 1000};
    };
    // Tracciati e contorno delle vie di comunicazione.
    for (int pass = 0; pass < 2; pass++)
        for (int i = 0; i < 26; i++) {
            auto [x, y] = point(i);
            for (int j : world.districts[i].links)
                if (j > i) {
                    auto [u, v] = point(j);
                    int n = std::max(std::abs(x - u), std::abs(y - v));
                    for (int k = 0; k < n; k++) {
                        double f = double(k) / n;
                        double drift = std::sin(f * 3.14159) * std::sin(f * 7 + i + j) * 4;
                        int a = x + int((u - x) * f + (v - y) * drift / n),
                            b = y + int((v - y) * f - (u - x) * drift / n);
                        bool water = atlas[(b - oy) * CW + (a - ox)] < 72;
                        if (water) {
                            if (k % 5 < 2)
                                dot(a, b, 68);
                        } else if (pass == 0)
                            rect(a - 1, b - 1, 3, 3, 78);
                        else
                            dot(a, b, k % 5 == 1 ? 130 : 106);
                    }
                }
        }
    // Piccoli blocchi costruiti. Il numero di case riflette il rango urbano.
    for (int i = 0; i < 26; i++) {
        auto [x, y] = point(i);
        for (int k = 0; k < (i < 2 ? 27 : i < 10 ? 11 : 3); k++) {
            int w = i < 2 ? 15 : i < 10 ? 10 : 7;
            int a = x + (k * 37 + i * 7) % (w * 2) - w, b = y + (k * 57 + i * 13) % (w + 2) - w / 2;
            rect(a, b, 4, 4, 1);
            rect(a, b, 3, 3, 130);
            rect(a, b, 3, 1, k % 3 ? 19 : 13);
        }
    }
    // La posizione precedente resta nel salvataggio, l'interpolazione è solo visiva.
    for (auto &p : world.people)
        if (p.previous != p.district) {
            auto [x, y] = point(p.previous);
            auto [u, v] = point(p.district);
            int lag = speed == 1 ? 2100 : speed == 2 ? 850 : 240;
            double f = speed ? std::min(1.0, double(tick - lastDay) / lag) : .7;
            int a = int(x + (u - x) * f), b = int(y + (v - y) * f);
            int size = p.unit ? 3 : 2;
            rect(a - 1, b - 1, size + 2, size + 2, 1);
            rect(a, b, size, size, p.unit ? red : ivory);
        }
    for (auto &a : world.agents)
        if (a.action >= 0 && a.target >= 0) {
            auto [x, y] = point(a.target);
            ring(x, y, 10 + int(tick / 130 % 4), 29);
        }
    // Un'unica tabella governa classi, colori e intervalli della legenda.
    // Nella tensione il valore cresce come negli altri strati, ma aumenta
    // il pericolo. Per questo la tavolozza procede dal verde al rosso.
    struct Scale {
        int middle, high, colors[3];
    };
    constexpr Scale scales[] = {
        {40, 55, {red, 11, cyan}}, {41, 61, {green, gold, red}}, {40, 60, {red, gold, green}}};
    const auto &scale = scales[layer ? layer - 1 : 0];
    auto thematic = [&](int x, int y, int group) {
        const int inks[] = {0, 0, scale.colors[group], ivory};
        for (int k = 0; k < 11 * 11; ++k)
            if (const auto ink = ci::simboliCarta[group][k])
                dot(x + k % 11 - 5, y + k / 11 - 5, inks[ink]);
    };
    auto landmark = [&](int x, int y, bool palace) {
        rect(x - 7, y - 7, 15, 15, 0);
        rect(x - 6, y - 6, 13, 13, palace ? red : cyan);
        center(x, y - 3, palace ? "P" : "Q", 0, 0);
    };
    int hover = -1;
    for (int i = 0; i < 26; i++) {
        auto [x, y] = point(i);
        Box region{x - 10, y - 10, 21, 21};
        if (region.has(mx, my))
            hover = i;
        hit(
            region,
            [this, i] {
                dist = i;
                soundPlay(0);
            },
            "place" + to_string(i));
    }
    // Ogni targhetta cerca una posizione libera, tenendo conto anche dei
    // simboli dei villaggi senza nome. La selezione non copre gli altri bersagli.
    std::vector<Box> occupied{{377, 62, 271, 70}, {384, 406, 266, 28}, {20, 354, 49, 61}};
    for (int i = 0; i < 26; i++) {
        auto [a, b] = point(i);
        const int radius = i == dist || i == hover ? 11 : 7;
        occupied.push_back({a - radius, b - radius, radius * 2 + 1, radius * 2 + 1});
    }
    for (int i = 0; i < 26; i++)
        if (i < 10 || i == 24 || i == dist || i == hover) {
            auto [x, y] = point(i);
            auto d = world.report(i);
            string s = d.name;
            if (layer)
                s += " " + pc(layer == 1 ? d.support : layer == 2 ? d.tension : d.services);
            int w = width(s, 0) + 8;
            int a = x - w / 2, b = y + 10;
            if (i == dist || i == hover) {
                int c = i == dist ? gold : 15;
                for (int dx : {1, -1})
                    for (int dy : {1, -1}) {
                        line(x + dx * 11, y + dy * 10, x + dx * 6, y + dy * 10, c);
                        line(x + dx * 11, y + dy * 10, x + dx * 11, y + dy * 5, c);
                    }
            }
            bool up = i == 0 || i == 1 || i == 4 || i == 7;
            int pad = i == dist || i == hover ? 13 : 10;
            int best = 100000;
            for (int side : {-1, 1}) {
                for (int extra = 0; extra < 78; extra += 5) {
                    int top = side > 0 ? y + pad + extra : y - 13 - pad - extra;
                    if (top < oy + 2 || top > oy + CH - 16)
                        continue;
                    for (int dx = -(w / 2 - 6); dx <= w / 2 - 6; dx += 3) {
                        int left = clamp(x - w / 2 + dx, ox + 2, ox + CW - w - 2);
                        int cost = std::abs(dx) + extra * 3 + (up != (side < 0) ? 9 : 0);
                        if (cost >= best)
                            continue;
                        bool ok = true;
                        for (auto &q : occupied)
                            if (left + w + 3 > q.x && left < q.x + q.w + 3 && top + 16 > q.y &&
                                top < q.y + q.h + 3) {
                                ok = false;
                                break;
                            }
                        if (ok) {
                            best = cost;
                            a = left;
                            b = top;
                        }
                    }
                }
            }
            if (best == 100000)
                continue;
            if (std::abs(b + 6 - y) > 23) {
                int start = y + (b > y ? 8 : -8);
                // Una linea di richiamo può incontrare una targhetta già
                // disegnata in una zona affollata. Ne preserviamo il testo.
                for (int yy = std::min(start, b + 6); yy <= std::max(start, b + 6); ++yy) {
                    if (std::any_of(occupied.begin(), occupied.end(),
                                    [&](const Box &q) { return q.has(x, yy) || q.has(x + 1, yy); }))
                        continue;
                    dot(x, yy, 1);
                    dot(x + 1, yy, i == dist ? gold : 11);
                }
            }
            occupied.push_back({a, b, w, 13});
            rect(a - 1, b - 1, w + 2, 15, 0);
            rect(a, b, w, 13, i == dist ? gold : i == hover ? ivory : 2);
            text(a + 4, b + 3, s, i == dist || i == hover ? 1 : ivory, 0);
            hit({a, b, w, 13}, [this, i] {
                dist = i;
                soundPlay(0);
            });
        }
    // Ultimo passaggio, sempre sopra vie, puntatori, movimenti e cornici
    // di selezione. Tutti i centri, anche i villaggi, hanno lo stesso peso.
    for (int i = 0; i < 26; ++i) {
        auto [x, y] = point(i);
        if (layer) {
            const auto d = world.report(i);
            const int value = layer == 1 ? d.support : layer == 2 ? d.tension : d.services;
            thematic(x, y, value < scale.middle ? 0 : value < scale.high ? 1 : 2);
        } else if (i == 6 || i == 24) {
            landmark(x, y, i == 24);
        } else {
            const int r = i < 2 ? 6 : i < 10 ? 5 : 3;
            for (int k = -r; k <= r; ++k)
                rect(x - r + std::abs(k), y + k, 2 * (r - std::abs(k)) + 1, 1, i < 10 ? 22 : 13);
            ring(x, y, r + 1, i < 10 ? 0 : 1);
            if (i < 10)
                rect(x - 1, y - 1, 3, 3, 1);
        }
    }
    // Rosa dei venti, riferimento grafico senza scala numerica fittizia.
    int x = 44, y = 391;
    ring(x, y, 17, 62);
    ring(x, y, 16, 66);
    for (int i : {-1, 1})
        for (int j : {-1, 1})
            line(x, y, x + i * 11, y + j * 11, 66);
    for (int i = -21; i <= 21; i++) {
        int w = (21 - std::abs(i)) / 5;
        line(x - w, y + i, x, y + i, i < 0 ? 22 : 67);
        line(x, y + i, x + w, y + i, i < 0 ? 20 : 61);
        line(x + i, y - w, x + i, y, 67);
        line(x + i, y, x + i, y + w, 61);
    }
    center(x, y - 32, "N", 22, 0);
    ring(x, y, 3, 0);
    // Selettore dei livelli, in mare aperto.
    string labels[] = {t("Carta", "Map"), t("Consenso", "Support"), t("Tensione", "Tension"),
                       t("Servizi", "Services")};
    int left = 379;
    for (int i = 0; i < 4; i++) {
        int w = i == 0 ? 50 : i == 1 ? 76 : 67;
        button(
            left, 64, w, 20, labels[i], [this, i] { layer = i; }, "layer" + to_string(i), layer == i ? 2 : 0,
            0);
        left += w + 2;
    }
    // La legenda riserva uno spazio in mare aperto. I numeri sono
    // inclusivi e derivano dalle stesse soglie usate nei 26 distretti.
    if (layer) {
        rect(379, 87, 266, 40, 1);
        frame(379, 87, 266, 40, 6);
        const int bounds[] = {0, scale.middle, scale.high, 101};
        for (int group = 0; group < 3; ++group) {
            const int x = 391 + 87 * group;
            thematic(x, 99, group);
            text(x + 12, 96, to_string(bounds[group]) + "-" + pc(bounds[group + 1] - 1), ivory, 0);
        }
        const auto metric = layer == 1   ? t("CONSENSO CIVILE", "CIVILIAN SUPPORT")
                            : layer == 2 ? t("TENSIONE", "TENSION")
                                         : t("SERVIZI", "SERVICES");
        const auto quality =
            world.config.sandbox ? t("DATI ESATTI", "EXACT DATA") : t("STIME LOCALI", "LOCAL ESTIMATES");
        center(512, 112, metric + "   /   " + quality, cyan, 0);
    } else {
        rect(379, 87, 266, 24, 1);
        frame(379, 87, 266, 24, 6);
        landmark(394, 99, true);
        text(408, 96, t("PALAZZO", "PALACE"), ivory, 0);
        landmark(491, 99, false);
        text(505, 96, t("QUARTIER GENERALE", "HEADQUARTERS"), ivory, 0);
    }
    left = 387;
    button(left, 409, 119, 22, t("Andamento", "Trends"), [this] { openPage(Page::Trends); }, "trends", 0, 0);
    if (world.config.sandbox)
        button(
            509, 409, 138, 22, t("Confronta politiche", "Compare policies"), [this] { compute(); }, "compare",
            1, 0);
    else
        button(
            509, 409, 138, 22,
            (!world.outcome.empty()  ? t("Esito", "Outcome")
             : world.oppositionRules ? t("Governo civile", "Civilian government")
                                     : t("Patti", "Pacts") + "  " + num(world.stats().pacts) + "/06"),
            [this] { openPage(Page::Brief); }, "objective", 1, 0);
}
void UI::meter(int x, int y, int w, const string &label, int val, int c) {
    text(x, y, label, 12);
    right(x + w, y, pc(val), c);
    int begin = x + 112, end = x + w - 45;
    rect(begin, y + 1, end - begin, 7, 1);
    rect(begin, y + 1, (end - begin) * clamp(val, 0, 100) / 100, 7, c);
    for (int a = begin + 5; a < end; a += 6)
        rect(a, y + 1, 1, 7, 2);
}
void UI::district() {
    auto d = world.report(dist);
    bevel(662, 55, 292, 385, 3, 7, 0);
    copy(669, 62, 278, 70, views[dist]);
    frame(668, 61, 280, 72, 0);
    button(669, 139, 22, 25, "<", [this] { dist = (dist + 25) % 26; }, "prev");
    button(925, 139, 22, 25, ">", [this] { dist = (dist + 1) % 26; }, "next");
    center(808, 144, d.name, ivory, 3);
    string kind = dist == 0    ? t("PARLAMENTO", "PARLIAMENT")
                  : dist == 24 ? t("PALAZZO PRESIDENZIALE", "PRESIDENTIAL PALACE")
                  : dist == 6  ? t("SEDE DEL RIVALE", "RIVAL HEADQUARTERS")
                  : dist == 1  ? t("CONSIGLIO REGIONALE", "REGIONAL COUNCIL")
                  : dist < 10  ? t("CENTRO", "TOWN")
                               : t("VILLAGGIO", "HAMLET");
    center(808, 169,
           kind + "  /  " +
               (world.config.sandbox ? t("DATI ESATTI", "EXACT DATA") : t("FONTI ", "INTEL ") + pc(d.intel)),
           gold, 0);
    rect(672, 183, 272, 1, 6);
    meter(674, 191, 268, t("Opposizione", "Opposition"), d.support, cyan);
    meter(674, 210, 268, t("Tensione", "Tension"), d.tension, red);
    meter(674, 229, 268, t("Servizi", "Services"), d.services, green);
    meter(674, 248, 268, t("Voci", "Rumours"), d.rumors, gold);
    button(
        672, 267, 102, 24, t("Persone", "People") + " " + to_string(d.population),
        [this] { openPage(Page::People); }, "people");
    button(777, 267, 77, 24, t("Stato", "Local"), [this] { openPage(Page::Local); }, "local", 1);
    button(857, 267, 86, 24, t("Agenti", "Agents"), [this] { openPage(Page::Agents); }, "agents");
    auto &g = world.agents[agent];
    text(674, 302, t("REPARTO", "DEPARTMENT"), muted, 0, 115, 1);
    right(940, 301, g.name, ivory);
    for (int i = 0; i < 3; i++) {
        int a = 672 + i * 92;
        bool sel = agent % 3 == i;
        button(a, 317, 87, 58, "", [this, i] { agent = i; }, "dept" + to_string(i), sel ? 1 : 0);
        copy(a + 26, 320, 34, 38, portraits[i]);
        frame(a + 25, 319, 36, 40, sel ? green : 1);
        center(a + 44, 362, world.agents[i].role, sel ? 30 : ivory, 0);
        if (world.agents[i].busy)
            rect(a + 69, 324, 5, 5, red);
    }
    text(674, 383, g.status + (g.busy ? "  " + to_string(g.busy) + t(" g", " d") : ""), g.busy ? red : green,
         0, 150);
    right(942, 383, t("Esposizione ", "Exposure ") + pc(g.exposure), muted, 0);
    button(
        671, 399, 273, 31, t("Assegna missione", "Assign mission"), [this] { openPage(Page::Orders); },
        "orders", 2, 2);
}
void UI::dispatches() {
    bevel(6, 444, 948, 90, 3, 7, 0);
    rect(13, 451, 934, 76, 1);
    text(25, 462, t("DISPACCI", "DISPATCHES"), gold, 1, 120, 1);
    for (int i = 0; i < 20; i++)
        rect(25 + i * 5, 478, 3, 2, i < 16 ? 7 : 5);
    button(
        23, 489, 104, 28, t("Registro", "Log") + "  " + to_string(world.log.size()),
        [this] { openPage(Page::Log); }, "log", 0, 0);
    rect(137, 456, 1, 66, 5);
    for (int i = 0; i < std::min(3, int(world.log.size())); i++) {
        auto &e = world.log[world.log.size() - 1 - i];
        int y = 456 + i * 22;
        Box b{143, y, 796, 22};
        if (b.has(mx, my))
            rect(b.x, b.y, b.w, b.h, 4);
        int c = e.severity == 2 ? red : e.severity == 1 ? green : cyan;
        rect(152, y + 7, 5, 5, c);
        text(166, y + 5, t("G ", "D ") + num(e.day), c);
        text(220, y + 5, e.text, i ? 11 : ivory, 1, 710);
        hit(b, [this, d = e.district] {
            if (d >= 0)
                select(d);
            else
                openPage(Page::Log);
        });
    }
}
void UI::toggleAudio() {
    soundToggle();
    std::ofstream out(data / "audio.txt");
    out << (soundEnabled() ? "on" : "off");
    tell(t("Audio ", "Sound ") + (soundEnabled() ? "ON" : "OFF"));
    soundPlay(2);
}
