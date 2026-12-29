#include "ui.hpp"
#include "icone_legami.hpp"

// Tutti i pannelli usano la stessa cornice e congelano il tempo di gioco.
void UI::dialog(int w, int h, const string &title) {
    int x = (W - w) / 2, y = (H - h) / 2;
    rect(x + 5, y + 5, w, h, 0);
    bevel(x, y, w, h, 3, 10, 0);
    frame(x + 3, y + 3, w - 6, h - 6, 6);
    rect(x + 5, y + 5, w - 10, 32, 1);
    rect(x + 5, y + 36, w - 10, 1, 20);
    text(x + 17, y + 14, title, 22, 2);
    button(x + w - 97, y + 10, 58, 21, en ? "EN/IT" : "IT/EN", [this] { lang(!en, true); }, "lang", 1, 0);
    button(x + w - 35, y + 10, 24, 21, "X", [this] { openPage(Page::Map); }, "close");
}
void UI::orders() {
    dialog(760, 434, t("ORDINI   /   ", "ORDERS   /   ") + area().name);
    auto &ops = actions();
    auto &op = ops.at(action);
    auto &g = world.agents[agent];
    auto offer = world.offer(agent, action, dist);
    for (int i = 0; i < int(ops.size()); i++)
        button(
            117, 103 + i * 26, 214, 24, ops[i].name, [this, i] { action = i; }, "op" + to_string(i),
            i == action ? 1 : 0);
    rect(344, 103, 1, 365, 7);
    text(360, 108, op.name, ivory, 3);
    paragraph(360, 138, 468, op.description, 12);
    text(360, 183, t("Reparto indicato", "Preferred department"), muted);
    right(839, 183, world.agents[op.specialist].role, green);
    rect(360, 205, 478, 1, 7);
    copy(361, 218, 34, 38, portraits[agent % 3]);
    text(407, 220, g.name, ivory, 2);
    text(407, 241, g.role + "   /   " + g.status, g.busy ? red : cyan);
    button(
        703, 223, 136, 28, t("Cambia agente", "Change agent"),
        [this] {
            openPage(Page::Agents);
            offset = 1;
        },
        "switch");
    text(360, 274, t("Destinazione", "Destination"), muted);
    button(536, 266, 25, 24, "<", [this] { dist = (dist + 25) % 26; });
    center(700, 274, area().name);
    button(814, 266, 25, 24, ">", [this] { dist = (dist + 1) % 26; });
    rect(360, 303, 478, 60, 1);
    int i = 0;
    auto stat = [&](string label, string value, int c) {
        int x = 440 + i++ * 158;
        center(x, 313, label, muted, 0);
        center(x, 333, value, c, 2);
    };
    stat(t("COSTO / FONDI", "COST / FUNDS"), to_string(offer.cost) + " / " + to_string(world.budget), gold);
    stat(t("GIORNI", "DAYS"), to_string(offer.days), cyan);
    stat(t("RISCHIO", "RISK"), pc(offer.risk), red);
    paragraph(360, 379, 477,
              offer.allowed ? t("Ordine disponibile. Il tempo resterà in pausa dopo l'invio.",
                                "Order available. Time will stay paused after dispatch.")
                            : offer.reason,
              offer.allowed ? 12 : red);
    button(
        360, 428, 477, 36,
        offer.allowed ? t("Conferma ordine", "Confirm order")
                      : t("Ordine non disponibile", "Order unavailable"),
        [this] {
            if (world.order(agent, action, dist)) {
                openPage(Page::Map);
                soundPlay(1);
                tell(t("Ordine inviato. Avanza il tempo con +1 o Spazio.",
                       "Order sent. Advance time with +1 or Space."));
            } else {
                soundPlay(3);
                tell(world.offer(agent, action, dist).reason);
            }
        },
        "confirm", offer.allowed ? 2 : 0, 2);
}
void UI::agents() {
    dialog(760, 434, t("REPARTI   /   27 AGENTI", "DEPARTMENTS   /   27 AGENTS"));
    for (int j = 0; j < 3; j++) {
        int x = 117 + j * 244;
        copy(x, 104, 34, 38, portraits[j]);
        text(x + 46, 115, world.agents[j].role, 22, 2);
        for (int k = 0; k < 9; k++) {
            int i = k * 3 + j, y = 152 + k * 26;
            auto &a = world.agents[i];
            button(x, y, 232, 24, "", [this, i] { agent = i; }, "agent" + to_string(i), agent == i ? 1 : 0);
            text(x + 9, y + 7, a.name, ivory, 1, 135);
            right(x + 222, y + 8,
                  a.busy    ? to_string(a.busy) + t(" g", " d")
                  : a.grade ? t("Cl. ", "Gr. ") + to_string(a.grade)
                            : t("Specialista", "Specialist"),
                  a.busy ? red : green, 0);
        }
    }
    auto &a = world.agents[agent];
    rect(117, 394, 726, 75, 1);
    text(129, 405, a.name + "   /   " + a.status + "   /   " + name(a.district), ivory);
    text(129, 426,
         t("Abilità ", "Skill ") + pc(a.skill) + t("     Esposizione ", "     Exposure ") + pc(a.exposure),
         cyan);
    if (a.action >= 0)
        text(129, 447, actions()[a.action].name + "   >   " + name(a.target), gold);
    button(
        637, 405, 190, 24, t("Seleziona", "Select"), [this] { openPage(offset ? Page::Orders : Page::Map); },
        "choose", 1);
    button(637, 434, 190, 24, t("Ordini", "Orders"), [this] { openPage(Page::Orders); }, "give", 2);
}
void UI::people() {
    // Conserva l'intera selezione del profilo mentre si legge la tabella.
    if (showListening && showTies && canListen() && listening.available) {
        if (showTrace && showOrigins && world.config.provenance)
            tracePanel();
        else if (showOrigins && world.config.provenance)
            originsPanel();
        else
            listeningPanel();
        return;
    }
    if (showExchange && world.config.mutual) {
        exchangePanel();
        return;
    }
    if (showRoutine && routine.available) {
        routinePanel();
        return;
    }
    if (showForecast && forecast.available) {
        forecastPanel();
        return;
    }
    if (showHousehold && hasHousehold()) {
        household();
        return;
    }
    dialog(760, 434,
           t("PERSONE   /   ", "PEOPLE   /   ") +
               (showTies       ? t("LEGAMI   /   ", "TIES   /   ")
                : showJourneys ? t("PERCORSI   /   ", "JOURNEYS   /   ")
                               : "") +
               area().name);
    std::vector<int> present;
    for (int i = 0; i < int(world.people.size()); ++i)
        if (world.people[i].district == dist)
            present.push_back(i);
    if (present.empty()) {
        text(121, 113, t("Nessuna presenza", "No one here"));
        return;
    }
    if (subject < 0)
        subject = present[offset];
    for (int i = 0; i < 12 && offset + i < int(present.size()); i++) {
        int id = present[offset + i];
        int y = 105 + i * 26;
        auto &p = world.people[id];
        button(
            117, y, 297, 24, "", [this, id] { subject = id; }, "person" + to_string(i),
            subject == id ? 1 : 0);
        text(126, y + 7, p.name, ivory, 1, 153);
        right(405, y + 8, p.role, p.unit ? red : cyan, 0);
    }
    button(
        117, 433, 57, 28, "<",
        [this, prev = offset > 0 ? present[offset - 12] : -1] {
            if (prev >= 0) {
                offset -= 12;
                subject = prev;
            }
        },
        "prevPeople");
    center(265, 441, to_string(offset / 12 + 1) + " / " + to_string((present.size() + 11) / 12));
    button(
        357, 433, 57, 28, ">",
        [this, nextId = offset + 12 < int(present.size()) ? present[offset + 12] : -1] {
            if (nextId >= 0) {
                offset += 12;
                subject = nextId;
            }
        },
        "nextPeople");
    auto &p = world.people[subject];
    rect(430, 105, 413, 357, 2);
    if (world.config.contacts && showJourneys) {
        journeys();
        return;
    }
    if (world.config.contacts && showTies) {
        ties();
        return;
    }
    text(450, 125, p.name, ivory, 3);
    text(450, 154, p.role + "   /   " + p.activity, green);
    text(450, 185, t("Casa", "Home"), muted);
    right(819, 185, name(p.home));
    text(450, 208, t("Lavoro", "Work"), muted);
    right(819, 208, name(p.work));
    text(450, 231, t("Fonti", "Sources"), muted);
    right(819, 231, to_string(p.known) + "/5", gold);
    rect(450, 255, 370, 1, 7);
    if (world.config.sandbox || p.known >= 3) {
        meter(450, 274, 369, t("Opposizione", "Opposition"), p.loyalty, cyan);
        meter(450, 301, 369, t("Iniziale", "Initial"), p.initial, 11);
        meter(450, 328, 369, t("Timore", "Fear"), p.fear, red);
        meter(450, 355, 369, t("Bisogno", "Need"), p.need, gold);
        text(450, 384, t("Memoria ", "Memory ") + to_string(p.memory), muted);
    } else
        paragraph(450, 280, 357,
                  t("Profilo riservato. L'osservazione locale può procurare le tre fonti necessarie.",
                    "Restricted profile. Local observation can secure the three sources required."),
                  12);
    // Il calcolo avviene solo all'apertura. La simulazione resta in pausa
    // durante la lettura, anche passando da una lingua all'altra.
    if (world.config.sandbox && subject >= 2 && (p.unit || p.roleId == 3) && world.day < 1000000)
        button(682, 376, 137, 25, t("Previsione", "Forecast"), [this] {
            forecast = world.forecastUnit(subject);
            forecastPage = 0;
            showForecast = forecast.available;
        }, "forecast", 2);
    if (world.config.sandbox && subject >= 2 && !p.unit && p.roleId != 3 && world.day < 1000000) {
        if (world.config.mutual)
            button(570, 376, 130, 25, t("Mutuo aiuto", "Mutual aid"),
                   [this] { showExchange = true; }, "exchange", 1);
        button(world.config.mutual ? 706 : 682, 376, world.config.mutual ? 113 : 137, 25, t("Giornata", "Day plan"), [this] {
            routine = world.forecastCivil(subject);
            showRoutine = routine.available;
        }, "routine", 2);
    }
    button(
        450, 416,
        hasHousehold()          ? 81
        : world.config.contacts ? 139
                                : 369,
        27, world.config.contacts ? t("Ordini", "Orders") : t("Ordini per il distretto", "District orders"),
        [this] {
            action = 0;
            openPage(Page::Orders);
        },
        "observe", 1);
    if (hasHousehold()) {
        button(537, 416, 81, 27, t("Legami", "Ties"), [this] { showTies = true; }, "ties", 2);
        button(624, 416, 92, 27, t("Percorsi", "Journeys"), [this] { showJourneys = true; }, "journeys", 1);
        button(722, 416, 97, 27, t("Nucleo", "Household"), [this] { showHousehold = true; }, "household", 1);
    } else if (world.config.contacts) {
        button(597, 416, 107, 27, t("Legami", "Ties"), [this] { showTies = true; }, "ties", 2);
        button(712, 416, 107, 27, t("Percorsi", "Journeys"), [this] { showJourneys = true; }, "journeys", 1);
    }
}

// La coppia registrata è l'esito di oggi. Un donatore può avere assistito
// qualcuno che lo considera un contatto senza averlo fra i propri due nomi.
void UI::exchangePanel() {
    const auto &p = world.people.at(subject);
    const bool ready = world.day > 1, paired = p.aidPartner >= 0;
    dialog(900, 486, t("MUTUO AIUTO   /   ", "MUTUAL AID   /   ") + p.name +
                     t("      Giorno ", "      Day ") + to_string(world.day));
    copy(49, 80, 278, 70, views[p.district]);
    text(49, 160, name(p.district), gold, 2);
    right(327, 162, p.displacedDays ? t("In rifugio", "In shelter") : "", cyan, 0);
    rect(341, 80, 570, 92, 2);
    const string status =
        !ready ? t("Primo giorno. Nessuno scambio ancora.", "Day one. No exchanges yet.")
        : p.aidDelta < 0 ? t("Ha ricevuto aiuto", "Received aid")
        : p.aidDelta > 0 ? t("Ha dato aiuto", "Gave aid")
        : p.aidBefore > 68 ? t("Richiesta senza aiuto", "Request unmet")
        : p.aidBefore > 60 ? t("Fuori dalle soglie di scambio", "Outside the exchange thresholds")
                           : t("Nessuna donazione oggi", "No donation today");
    text(355, 93, status, paired ? green : gold, 2);
    text(355, 120, t("Scambi dalla prima giornata", "Exchanges since day one"), muted);
    text(355, 145, t("Aiuti dati   ", "Given   ") + to_string(p.aidGiven), ivory);
    text(624, 145, t("Aiuti ricevuti   ", "Received   ") + to_string(p.aidReceived), ivory);

    rect(49, 189, 862, 24, 1);
    text(62, 197, t("BISOGNO DOPO GLI SPOSTAMENTI", "NEED AFTER MOVEMENT"), muted, 0);
    right(596, 197, t("PRIMA", "BEFORE"), muted, 0);
    right(741, 197, t("VARIAZIONE", "CHANGE"), muted, 0);
    right(895, 197, t("DOPO", "AFTER"), muted, 0);
    auto entry = [&](int y, const ci::Person &q) {
        rect(49, y, 862, 30, 2);
        text(62, y + 10, q.name, ivory);
        text(253, y + 10, q.aidDelta < 0 ? t("Ricevente", "Recipient")
                           : q.aidDelta > 0 ? t("Donatore", "Donor") : "-", cyan);
        right(596, y + 10, ready ? to_string(q.aidBefore) : "-", ivory);
        right(741, y + 10, ready ? (q.aidDelta > 0 ? "+" : "") + to_string(q.aidDelta) : "-",
              q.aidDelta > 0 ? red : q.aidDelta < 0 ? green : muted);
        right(895, y + 10, ready ? to_string(q.need) : "-", gold);
    };
    entry(215, p);
    if (paired)
        entry(247, world.people.at(p.aidPartner));
    else
        text(62, 258, t("Nessun altro partecipante.", "No other participant."), muted);

    // Per ogni contatto rendiamo espliciti i requisiti osservabili. Non
    // ricostruiamo un ordine ipotetico in caso di più candidati validi.
    text(49, 293, t("CONTATTI PERSONALI   /   POSSIBILI DONATORI",
                    "PERSONAL CONTACTS   /   POTENTIAL DONORS"), cyan, 0);
    for (int k = 0; k < 2; ++k) {
        const int id = p.contacts[k].person;
        if (id < 0)
            continue;
        const auto &q = world.people.at(id);
        const auto y = 309 + 31 * k;
        rect(49, y, 862, 28, 2);
        text(62, y + 9, k ? t("Collega", "Co-worker") : t("Vicino", "Neighbour"), muted);
        text(172, y + 9, q.name);
        text(367, y + 9, name(q.district), cyan);
        const string note =
            !ready ? t("Nessuna rilevazione", "No data yet")
            : id <= 1 || q.unit || q.roleId == 3 ? t("Ruolo escluso", "Role excluded")
            : q.district != p.district ? t("Altro distretto", "Different district")
            : q.aidBefore > 60 ? t("Bisogno sopra 60", "Need above 60")
            : q.aidPartner == subject ? t("Ha dato aiuto qui", "Gave aid here")
            : q.aidDelta > 0 ? t("Ha aiutato un altro civile", "Helped another civilian")
                             : t("Idoneo, nessuno scambio", "Eligible, no exchange");
        right(895, y + 9, note, q.aidPartner == subject && q.aidDelta > 0 ? green : ivory);
    }
    text(49, 385, t("Bisogno sopra 68 per ricevere. Fino a 60 per donare, nello stesso distretto.",
                     "Need above 68 to receive. Donors need 60 or less and must be in the same district."));
    text(49, 407, t("Chi dona aumenta il proprio bisogno di 4 punti. Chi riceve lo riduce di 4.",
                     "Giving increases need by 4 points. Receiving reduces it by 4."), cyan);
    button(49, 455, 220, 30, t("Profilo", "Profile"), [this] { showExchange = false; }, "profile", 1);
    right(911, 465, t("Precedenza al bisogno maggiore. Uno scambio al giorno per persona.",
                      "Highest need first. One exchange per person per day."), muted);
}

// I valori si riferiscono all'istante della decisione nella copia di domani.
// La motivazione usa il primo ramo effettivo, anche se due sedi coincidono.
void UI::routinePanel() {
    const auto &p = world.people.at(subject);
    const auto &f = routine;
    dialog(900, 486, t("GIORNATA   /   ", "DAY PLAN   /   ") + p.name + "   /   " + p.role);
    text(49, 80, t("Oggi   G", "Today   D") + to_string(world.day) +
                     t("      Previsione   G", "      Forecast   D") + to_string(f.day), gold, 2);
    right(911, 81, t("Simulazione su copia con gli ordini in corso",
                     "Simulated on a copy with pending orders"), cyan);
    // Il panorama è quello di arrivo. La partenza è indicata anche per chi resta.
    copy(49, 105, 278, 70, views[f.destination]);
    text(49, 185, t("DESTINAZIONE", "DESTINATION"), muted, 0);
    text(49, 205, name(f.destination), gold, 2);
    text(49, 238, t("ATTIVITÀ", "ACTIVITY"), muted, 0);
    text(49, 258, ci::activityName(f.activity, en), green, 2);
    text(49, 291, t("PARTENZA", "ORIGIN"), muted, 0);
    text(49, 311, name(f.origin), ivory, 2);

    auto row = [&](int x, int y, const string &label, const string &value) {
        text(x, y, label, muted);
        right(x + 240, y, value);
    };
    auto yn = [&](bool b) { return b ? t("Sì", "Yes") : string("No"); };
    rect(341, 105, 268, 230, 2);
    text(355, 119, t("Alla decisione", "At decision time"), cyan, 2);
    row(355, 151, t("Bisogno", "Need"), to_string(f.need));
    row(355, 180, t("Timore", "Fear"), to_string(f.fear));
    row(355, 209, t("Tiro", "Roll"), to_string(f.roll));
    row(355, 238, t("Iniziativa", "Drive"), to_string(f.drive));
    row(355, 267, t("Danni locali", "Local damage"), to_string(f.damage));
    row(355, 296, t("Coprifuoco", "Curfew"), yn(f.curfew));
    rect(622, 105, 289, 230, 2);
    text(636, 119, t("Casa   ", "Home   ") + name(p.home), cyan, 1);
    row(636, 151, t("Tensione", "Tension"), to_string(f.homeTension));
    row(636, 180, t("Scorte", "Supplies"), to_string(f.homeSupply));
    row(636, 209, t("Servizi", "Services"), to_string(f.homeServices));
    row(636, 238, t("Giorni in rifugio", "Days in shelter"), to_string(f.displacedDays));
    row(636, 267, t("Aiuto al rientro", "Return aid eligible"), yn(f.returnAid));
    row(636, 296, t("Correzione rientro", "Return adjustment"),
        f.displacedDays ? (f.bias >= 0 ? "+" : "") + to_string(f.bias) + " pp" : "-");

    const string reason[] = {
        t("Rientro ordinario. Condizioni di casa favorevoli e tiro sotto soglia.",
          "Regular return. Home conditions allow it and the roll is below the threshold."),
        t("Rientro assistito. Gli aiuti consentono il rientro con questo tiro.",
          "Assisted return. Aid allows a return with this roll."),
        t("Resta in rifugio. Mancano i requisiti sia per il rientro ordinario sia per quello assistito.",
          "Stays in shelter. Neither regular nor assisted return is available."),
        t("Resta in rifugio. Il tiro non è inferiore alla soglia di rientro disponibile.",
          "Stays in shelter. The roll is at or above the available return threshold."),
        t("Cerca riparo. Un distretto vicino offre un rifugio idoneo.",
          "Seeks shelter. A neighbouring district offers a suitable refuge."),
        t("Cerca riparo. Nessuna meta idonea, cerca viveri sul posto.",
          "Seeks shelter. No suitable destination, so looks for food locally."),
        t("Incarico di ruolo. Il tiro seleziona il domicilio o una visita a un vicino.",
          "Role assignment. The roll selects the home district or a visit to a neighbour."),
        t("Coprifuoco alla partenza. Il ruolo impone di stare a casa.",
          "Curfew at origin. This role must stay home."),
        t("Sciopero alla partenza. Il ruolo partecipa alla protesta.",
          "Strike at origin. This role joins the protest."),
        t("Cerca viveri. Bisogno sopra 68 e tiro sotto 55.",
          "Seeks food. Need above 68 and roll below 55."),
        t("Riposo settimanale. Ogni settimo giorno la routine prevede di stare a casa.",
          "Weekly rest. Every seventh day the routine calls for staying home."),
        t("Routine domestica. Con un tiro sotto 16 la destinazione è casa.",
          "Home routine. A roll below 16 selects home."),
        t("Giornata lavorativa. Il luogo di lavoro può coincidere con il domicilio.",
          "Work day. The workplace may be in the home district."),
        t("Turno di assistenza. Per un giorno presta servizio in un centro vicino al lavoro.",
          "Relief shift. Works for one day in a district next to the regular workplace.")};
    rect(49, 348, 862, 83, 1);
    text(63, 360, t("PRIMA CONDIZIONE DECISIVA", "FIRST DECISIVE CONDITION"), gold, 0);
    right(895, 360, t("Sciopero alla partenza   ", "Strike at origin   ") + yn(f.strike), muted, 0);
    text(63, 381, reason[f.reason], ivory);
    // La soglia numerica si applica solo se il tipo di rientro è accessibile.
    const bool ordinary = f.homeTension < 55 && f.homeSupply > 30 && f.homeServices > 35;
    const string detail = f.reason == 13
        ? t("Due giorni senza nuovi turni dopo il servizio.", "Two days without further shifts after service.")
        : f.displacedDays
        ? t("Rientro ordinario   ", "Regular return   ") +
          (ordinary ? t("tiro < ", "roll < ") + to_string(25 + f.bias) : t("non disponibile", "unavailable")) +
          t("      Assistito   ", "      Assisted   ") +
          (f.returnAid ? t("tiro < ", "roll < ") + to_string(38 + f.bias) : t("non disponibile", "unavailable"))
        : t("Soglia di fuga   tiro < ", "Shelter threshold   roll < ") + to_string(f.drive / 5) +
          t("      Bisogno + timore > 110 oppure danni > 55", "      Need + fear > 110 or damage > 55");
    text(63, 406, detail, cyan);
    button(49, 455, 220, 30, t("Profilo", "Profile"), [this] { showRoutine = false; }, "profile", 1);
    right(911, 465, t("Nuovi ordini possono cambiare la previsione.",
                      "New orders may change the forecast."), muted);
}

// I punteggi sono quelli letti durante la decisione sulla copia.
// Ordine, preferenza e destinazione sono forniti direttamente dal modello.
void UI::forecastPanel() {
    const auto &p = world.people.at(subject);
    const auto &f = forecast;
    // Le colonne aggiuntive usano il conteggio grezzo prima degli spostamenti.
    // Il netto e la scelta provengono sempre dalla simulazione.
    const bool active = f.coordinated;
    const int left = active ? 49 : 117, scoreX = active ? 533 : 458;
    const int tableWidth = active ? 496 : 354, shift = active ? 67 : 0;
    dialog(active ? 900 : 760, active ? 454 : 434, t("PREVISIONE   /   ", "FORECAST   /   ") + p.name + "   /   " + p.role);
    text(left + 3, 108, t("Proiezione del giorno ", "Projection for day ") + to_string(f.day), gold, 2);
    right(837 + shift, 109,
          (active ? t("Presidi   /   ", "Deployment   /   ") : "") +
              t("Ordini in corso inclusi", "Pending orders included"), cyan);
    rect(left, 134, tableWidth, 28, 1);
    if (active) {
        text(60, 144, t("CENTRO", "DISTRICT"), muted, 0);
        center(225, 144, t("ALTRI", "PEERS"), muted, 0);
        center(280, 144, t("RITORNO", "RETURN"), muted, 0);
        center(360, 144, t("EMERGENZA", "EMERGENCY"), muted, 0);
        center(447, 144, t("PENALITÀ", "PENALTY"), muted, 0);
        right(scoreX, 144, t("NETTO", "NET"), muted, 0);
    } else {
        text(128, 144, t("ORDINE DI ESAME", "EVALUATION ORDER"), muted, 0);
        right(458, 144, t("PUNTI", "SCORE"), muted, 0);
    }
    constexpr int rows = 7;
    const int count = int(f.places.size());
    const int pages = (count + rows - 1) / rows;
    for (int i = 0; i < rows && forecastPage * rows + i < count; ++i) {
        const int j = forecastPage * rows + i, y = 164 + i * 27;
        const bool picked = f.places[j] == f.preferred;
        rect(left, y, tableWidth, 25, picked ? 24 : 2);
        if (picked)
            rect(left, y, 3, 25, gold);
        if (active) {
            const int penalty = f.emergency[j] ? 0 : 4 * std::min(f.peers[j], 3) + 8 * f.backtrack[j];
            const auto yes = t("Sì", "Yes");
            text(59, y + 9, name(f.places[j]), picked ? gold : ivory, 0, 144);
            center(225, y + 8, to_string(f.peers[j]), ivory);
            center(280, y + 8, f.backtrack[j] ? yes : "No", f.backtrack[j] ? gold : muted);
            center(360, y + 8, f.emergency[j] ? yes : "No", f.emergency[j] ? cyan : muted);
            center(447, y + 8, to_string(-penalty), penalty ? red : muted);
        } else {
            right(149, y + 8, to_string(j + 1), muted);
            text(165, y + 8, name(f.places[j]), picked ? gold : ivory);
        }
        right(scoreX, y + 8, to_string(f.scores[j]), picked ? gold : ivory);
    }
    if (pages > 1) {
        if (forecastPage)
            button(left, 356, 68, 23, "<", [this] { --forecastPage; }, "fprev");
        center(left + tableWidth / 2, 363, to_string(forecastPage + 1) + " / " + to_string(pages));
        if (forecastPage + 1 < pages)
            button(left + tableWidth - 68, 356, 68, 23, ">", [this] { ++forecastPage; }, "fnext");
    }
    rect(485 + shift, 134, 358, 245, 2);
    auto place = [&](int y, const string &label, int id, int color) {
        text(498 + shift, y, label, muted);
        right(830 + shift, y, name(id), color);
    };
    place(148, t("Partenza", "Origin"), f.origin, ivory);
    place(177, "Base", p.home, ivory);
    place(206, t("Preferenza", "Preference"), f.preferred, gold);
    rect(498 + shift, 231, 332, 1, 7);
    text(498 + shift, 249, t("Tiro   ", "Roll   ") + to_string(f.roll), cyan, 2);
    right(830 + shift, 249, t("Soglia   ", "Threshold   ") + to_string(f.drive), cyan, 2);
    text(498 + shift, 278, f.reason == 0 ? t("Tiro sotto soglia", "Roll below threshold")
                    : f.reason == 1 ? t("Soglia raggiunta e tiro > 90", "Threshold met and roll > 90")
                                    : t("Soglia raggiunta e tiro <= 90", "Threshold met and roll <= 90"), muted);
    text(498 + shift, 299, f.reason == 0 ? t("Segue la preferenza", "Follows preference")
                    : f.reason == 1 ? t("Ritorno alla base", "Return to base")
                                    : t("Resta sul posto", "Stays in place"), ivory);
    rect(498 + shift, 325, 332, 1, 7);
    place(345, t("Destinazione", "Destination"), f.destination, green);
    text(left + 2, 391, t("La preferenza cambia solo se il nuovo punteggio supera di oltre 5 punti quello scelto.",
                     "Preference changes only if the next score beats the current choice by more than 5 points."), ivory);
    text(left + 2, 412, t("Simulazione su una copia. Nuovi ordini possono cambiare la destinazione.",
                     "Simulated on a copy. New orders may change the destination."), cyan);
    button(left, 435, 225, 29, t("Profilo", "Profile"), [this] { showForecast = false; }, "profile", 1);
    right(833 + shift, 446, active ? t("Stesso ruolo -4 ciascuno, fino a -12. Ritorno -8. Emergenza 0.",
                                     "Same role -4 each, up to -12. Return -8. Emergency 0.")
                                   : t("Dati del laboratorio", "Sandbox data"), muted, 0);
}

// Lettura dello stato già simulato. Come nel controllo di coerenza di
// householdSignals, chi è appena rientrato (attività 10) ieri era sfollato.
// Uno spostamento tra due distretti da solo non prova lo sfollamento.
void UI::household() {
    const auto &p = world.people.at(subject);
    const int mode = world.config.households;
    const bool history = world.day > 1;
    auto yesterday = [](const ci::Person &q) { return q.displacedDays > 1 || q.activityId == 10; };
    auto sign = [](int n) { return (n >= 0 ? "+" : "") + to_string(n); };
    dialog(760, 434, t("NUCLEO   /   ", "HOUSEHOLD   /   ") + p.name);
    text(126, 110, householdMode(mode), gold, 2);
    right(830, 110, t("Distretto di casa   /   ", "Home district   /   ") + name(p.home), green);
    rect(117, 134, 726, 29, 1);
    text(128, 144, t("CONVIVENTI", "MEMBERS"), muted, 0);
    text(317, 144,
         history ? t("IERI   G", "YESTERDAY   D") + to_string(world.day - 1) : t("IERI   -", "YESTERDAY   -"),
         muted, 0);
    text(515, 144, t("OGGI   G", "TODAY   D") + to_string(world.day), muted, 0);
    right(830, 144, t("CONTRIBUTO", "CONTRIBUTION"), muted, 0);
    int y = 166, total = 0;
    for (int id = 0; id < int(world.people.size()); ++id) {
        const auto &q = world.people[id];
        if (q.household != p.household)
            continue;
        const bool self = id == subject;
        int contribution = 0;
        if (!self && history && yesterday(p)) {
            if (!yesterday(q) && q.previous == p.home)
                contribution = 4;
            if (yesterday(q) && q.previous == p.previous)
                contribution = -3;
        }
        total += contribution;
        rect(117, y, 726, 41, self ? 24 : 2);
        if (self)
            rect(117, y, 3, 41, gold);
        text(128, y + 7, q.name, self ? gold : ivory, 1, 181);
        text(128, y + 24, self ? t("SOGGETTO", "SUBJECT") : q.role, self ? gold : muted, 0, 180);
        auto location = [&](int x, int district, bool displaced) {
            text(x, y + 7, name(district), ivory);
            text(x, y + 24, displaced ? t("Sfollato", "Displaced") : t("Non sfollato", "Not displaced"),
                 displaced ? red : green, 0);
        };
        if (history)
            location(317, q.previous, yesterday(q));
        else
            text(317, y + 15, t("Nessun dato", "No history"), muted);
        location(515, q.district, q.displacedDays > 0);
        right(830, y + 14, self || !history ? "-" : sign(contribution),
              self || !history   ? muted
              : contribution < 0 ? red
              : contribution > 0 ? green
                                 : ivory,
              2);
        y += 43;
    }
    // Il totale a destra è quello effettivamente registrato nel modello.
    // La somma dei singoli segnali può superare il limite in entrambe le direzioni.
    rect(117, 346, 726, 36, 1);
    text(128, 359, t("Somma  ", "Sum  ") + (history ? sign(total) : "-"), ivory);
    center(406, 359, t("Limite da -8 a +8", "Limit -8 to +8"), muted);
    right(830, 358, t("Segnale  ", "Signal  ") + (history ? sign(p.householdBias) : "-"), gold, 2);
    text(118, 392,
         t("Contributi di ieri in punti percentuali. La posizione da sola non indica una fuga.",
           "Yesterday's contributions in percentage points. Location alone does not indicate displacement."),
         ivory, 0);
    const auto detail =
        !history ? t("Primo giorno. Nessuna osservazione precedente.", "Day one. No previous observations.")
        : !yesterday(p) ? t("Il soggetto ieri non era sfollato. Segnale nullo.",
                            "The subject was not displaced yesterday. Zero signal.")
        : mode == 1     ? t("Solo osservazione. Il segnale non modifica il rientro.",
                            "Observation only. The signal does not affect the return.")
                        : t("Il segnale modifica la probabilità di rientro solo se il rientro è ammissibile.",
                            "The signal changes the chance of returning only when return is possible.");
    text(118, 411, detail, cyan);
    button(117, 435, 225, 29, t("Profilo", "Profile"), [this] { showHousehold = false; }, "profile", 1);
    right(833, 446,
          t("Gruppo simulato. Nessuna parentela dedotta.", "Simulated group. No family links inferred."),
          muted, 0);
}

// Il registro è una vista in sola lettura. Non si può desumere il luogo
// di partenza dalla residenza, soprattutto dopo un'importazione da SAO_4.
void UI::journeys() {
    const auto &p = world.people.at(subject);
    const auto &records = p.evacuations;
    text(448, 119, p.name, ivory, 3, 242);
    right(826, 122, t("Giorno ", "Day ") + to_string(world.day), gold);
    rect(446, 143, 381, 1, 7);
    if (p.unit) {
        text(448, 163, p.role, cyan, 2);
        paragraph(448, 195, 367,
                  t("Il registro degli sfollamenti riguarda i civili. Gli spostamenti di questa unità non "
                    "vengono registrati.",
                    "Displacement records cover civilians. This unit's movements are not recorded."),
                  ivory);
    } else {
        const bool partial = world.journalStart > 1;
        text(448, 153, t("Registro dal giorno ", "Records from day ") + to_string(world.journalStart),
             partial ? gold : cyan);
        right(826, 154, partial ? t("DATI PARZIALI", "PARTIAL DATA") : t("SFOLLAMENTI", "DISPLACEMENT"),
              partial ? gold : muted, 0);
        if (p.earlierEvacuations)
            text(448, 174,
                 t("Solo gli ultimi 4 episodi. I precedenti sono stati rimossi.",
                   "Only the last 4 episodes. Earlier records were removed."),
                 gold, 0);
        else if (partial)
            text(448, 174,
                 t("SAO_4 conserva solo l'episodio in corso al caricamento.",
                   "SAO_4 keeps only the episode active when loaded."),
                 muted, 0);
        else
            text(448, 174,
                 t("Ultimi quattro episodi, dal più vecchio al più recente.",
                   "Last four episodes, from oldest to newest."),
                 muted, 0);
        if (records.empty()) {
            paragraph(448, 218, 360,
                      t("Nessuno sfollamento registrato per questa persona.",
                        "No displacement recorded for this person."),
                      ivory);
        } else {
            text(448, 194, t("PARTENZA", "DEPARTURE"), muted, 0);
            right(826, 194, t("RIFUGIO", "SHELTER"), muted, 0);
            int y = 207;
            for (const auto &e : records) {
                // Il giorno del rientro è escluso, la giornata ancora in
                // rifugio è inclusa anche se è il primo giorno in fuga.
                const int duration = (e.returned ? e.returned : world.day + 1) - e.departed;
                rect(446, y, 381, 1, 7);
                text(448, y + 8, e.origin < 0 ? t("Luogo ignoto", "Unknown origin") : name(e.origin), ivory);
                center(635, y + 8, ">", muted);
                right(826, y + 8, name(e.shelter), ivory);
                text(448, y + 27, t("Partenza G", "Left D") + to_string(e.departed), cyan, 0);
                center(635, y + 27,
                       e.returned ? t("Rientro G", "Back D") + to_string(e.returned)
                                  : t("In corso", "Ongoing"),
                       e.returned ? green : gold, 0);
                right(826, y + 27,
                      to_string(duration) + (duration == 1 ? t(" giorno", " day") : t(" giorni", " days")),
                      gold, 0);
                y += 49;
            }
        }
        if (records.size() <= 2) {
            rect(446, 314, 381, 1, 7);
            text(448, 327, t("Casa", "Home"), muted);
            right(826, 327, name(p.home), green);
            paragraph(448, 351, 376,
                      t("La durata include il giorno della partenza ed esclude quello del rientro. Se lo "
                        "sfollamento è in corso, conta anche oggi.",
                        "Duration includes the day of departure and excludes the day of return. Ongoing "
                        "episodes include today."),
                      12, 1, 16);
        }
    }
    button(446, 420, 187, 27, t("Profilo", "Profile"), [this] { showJourneys = false; }, "profile", 1);
    center(734, 430, t("Esc   /   Torna al profilo", "Esc   /   Back to profile"), muted, 0);
}

// L'elenco usa l'ordine stabile di world.people filtrato per distretto.
// Ricaviamo la pagina effettiva anche se la fonte si è trasferita.
void UI::visitSource(int id) {
    visits.push_back({dist, offset, subject});
    subject = id;
    dist = world.people[id].district;
    int position = std::count_if(world.people.begin(), world.people.begin() + id,
                                 [this](const auto &p) { return p.district == dist; });
    offset = position / 12 * 12;
}

void UI::backToPerson() {
    const auto previous = visits.back();
    visits.pop_back();
    dist = previous.district;
    offset = previous.offset;
    subject = previous.subject;
    showTies = true;
}

void UI::ties() {
    const auto &p = world.people[subject];
    text(448, 119, p.name, ivory, 3, 259);
    right(826, 122, t("Giorno ", "Day ") + to_string(world.day), gold);
    rect(446, 143, 381, 1, 7);
    for (int k = 0; k < 2; ++k) {
        const auto &link = p.contacts[k];
        const auto &source = world.people.at(link.person);
        const int y = 151 + k * 98;
        for (int i = 0; i < 24 * 24; ++i)
            if (const auto ink = ci::legameIcona[k][i])
                dot(447 + i % 24, y + i / 24, ink);
        text(478, y + 8, k ? t("COLLEGA", "CO-WORKER") : t("VICINO", "NEIGHBOUR"), k ? gold : cyan, 0);
        button(
            569, y, 258, 25, source.name + "  >", [this, id = link.person] { visitSource(id); },
            "contact" + to_string(k), 1);
        text(448, y + 34, t("Ora a ", "Now in ") + name(source.district), ivory);
        right(826, y + 34, t("Fiducia ", "Trust ") + to_string(link.trust) + "/100", ivory);
        // Il rapporto descrive la sera precedente alla ricezione. Il valore
        // zero è una stima valida, l'assenza di notizie dipende da lastDay.
        if (link.lastDay) {
            bool expired = world.day - link.lastDay >= 3;
            text(448, y + 52,
                 t("Consenso civile stimato  ", "Estimated civilian support  ") + pc(link.report), cyan);
            right(826, y + 52,
                  expired ? t("Rapporto scaduto", "Report expired") : t("Rapporto attivo", "Active report"),
                  expired ? red : green);
            text(448, y + 70, t("Percezione  G", "Perception  D") + to_string(link.lastDay - 1), muted);
            right(826, y + 70, t("Ricezione  G", "Received  D") + to_string(link.lastDay), muted);
        } else {
            text(448, y + 58, t("Nessuna notizia ricevuta", "No report received"), muted);
        }
        rect(446, y + 89, 381, 1, 7);
    }
    auto signedValue = [](int value) { return (value >= 0 ? "+" : "") + to_string(value); };
    text(448, 353, t("Correzione del segnale di opinione", "Opinion signal adjustment"), ivory);
    right(826, 353, signedValue(p.influence), gold, 2);
    const int mode = world.config.households;
    text(448, 375,
         mode ? t("Rientro, contatti", "Return, contacts") : t("Correzione rientro", "Return adjustment"),
         ivory);
    right(826, 375, signedValue(p.returnBias) + t(" punti percentuali", " percentage points"), gold);
    // Il valore salvato riguarda l'ultima decisione, anche quando il soggetto
    // è appena rientrato. Non lo ricalcoliamo dalle posizioni correnti.
    if (mode) {
        if (p.household < 0)
            text(448, 396,
                 t("Nuclei non applicabili a questa persona", "Households do not apply to this person"),
                 muted, 0);
        else if (world.day == 1)
            text(448, 396,
                 t("Nuclei, in attesa del primo aggiornamento", "Households, awaiting the first update"),
                 muted, 0);
        else {
            text(448, 396,
                 mode == 1 ? t("Nuclei, solo osservazione", "Households, observed only")
                           : t("Nuclei, incluso nel calcolo", "Households, included in calculation"),
                 cyan, 0);
            right(826, 396, signedValue(p.householdBias) + t(" punti percentuali", " percentage points"),
                  cyan, 0);
        }
    } else
        text(448, 396,
             t("Il rientro dipende anche dalle condizioni locali.",
               "Return also depends on local conditions."),
             muted, 0);
    const bool three = !visits.empty() && canListen();
    button(446, 420, three ? 122 : 187, 27, t("Profilo", "Profile"),
           [this] { showTies = false; }, "profile", 1);
    if (canListen())
        button(three ? 575 : 640, 420, three ? 124 : 187, 27, t("Ascolto", "Listening"), [this] {
            // Si calcola solo all'apertura. La traduzione non richiede una nuova copia.
            listening = world.forecastListening(subject);
            showListening = listening.available;
        }, "listening", 2);
    if (!visits.empty())
        button(three ? 706 : 640, 420, three ? 121 : 187, 27, t("Indietro", "Back"),
               [this] { backToPerson(); }, "back", 2);
}

// Anche una fonte il cui rapporto è scaduto mantiene memoria del contatto.
// Senza alcun rapporto manca la base per mostrare la fiducia corretta.
static string effectiveTrust(const ci::Contact &contact) {
    return contact.lastDay ? to_string(clamp(contact.trust + 3 * contact.familiarity, 5, 95)) : "-";
}

// La data di ricezione appartiene al rapporto. Il luogo mostrato è quello
// della fonte nel mondo di oggi, anche se il rapporto è più vecchio.
void UI::listeningPanel() {
    const auto &p = world.people.at(subject);
    const auto &f = listening;
    const auto sign = [](int v) { return (v >= 0 ? "+" : "") + to_string(v); };
    const auto date = [&](int n) { return t("G", "D") + to_string(n); };
    const auto report = [&](const ci::Contact &c) {
        return c.lastDay ? pc(c.report) + "   /   " + date(c.lastDay) : t("Nessuno", "None");
    };
    dialog(900, 460, t("ASCOLTO   /   ", "LISTENING   /   ") + p.name);
    text(50, 93, t("Previsione   ", "Forecast   ") + date(f.day), gold, 2);
    right(910, 93, t("Stima personale del consenso civile oggi   ", "Personal estimate of civilian support today   ") +
                       pc(p.opinion), ivory, 2);
    for (int k = 0; k < 2; ++k) {
        const auto &old = p.contacts[k];
        const auto &next = f.contacts[k];
        const auto &source = world.people.at(old.person);
        const bool fresh = next.lastDay == f.day;
        const bool expired = next.lastDay && f.day - next.lastDay >= 3;
        const int x = 50 + k * 435, edge = x + 413;
        rect(x, 120, 425, 191, 2);
        rect(x, 120, 425, 34, 1);
        for (int i = 0; i < 24 * 24; ++i)
            if (const auto ink = ci::legameIcona[k][i])
                dot(x + 8 + i % 24, 125 + i / 24, ink);
        text(x + 42, 133, k ? t("COLLEGA", "CO-WORKER") : t("VICINO", "NEIGHBOUR"),
             k ? gold : cyan, 0);
        right(edge, 132, source.name, ivory, 2);
        auto item = [&](int y, const string &key, const string &value, int color) {
            text(x + 12, y, key, muted);
            right(edge, y, value, color);
        };
        item(166, t("Posizione oggi   ", "Location today   ") + date(world.day), name(source.district), ivory);
        item(190, t("Ultima ricezione", "Last report received"), report(old), ivory);
        const string status = fresh ? t("Nuovo rapporto", "New report")
                            : !next.lastDay ? t("Nessun rapporto", "No report")
                            : expired ? t("Scaduto", "Expired") : t("Riutilizzato", "Reused");
        item(214, t("Domani   ", "Tomorrow   ") + date(f.day), status,
             fresh ? green : expired ? red : next.lastDay ? cyan : muted);
        item(238, t("Stima in uso / ricezione", "Active estimate / received"),
             expired || !next.lastDay ? "-" : report(next), ivory);
        if (world.config.provenance)
            item(262, t("Fiducia effettiva oggi > domani", "Effective trust today > tomorrow"),
                 effectiveTrust(old) + "  >  " + effectiveTrust(next), cyan);
        else
            item(262, t("Fiducia oggi > domani", "Trust today > tomorrow"),
                 to_string(old.trust) + "  >  " + to_string(next.trust), cyan);
        text(x + 12, 286, t("Peso grezzo", "Raw weight"), ivory);
        right(edge, 286, sign(f.weights[k]), gold, 2);
    }
    rect(50, 321, 860, 42, 1);
    text(62, 337, t("Somma", "Sum"), muted);
    right(245, 336, sign(f.weights[0] + f.weights[1]), ivory, 2);
    text(276, 337, t("Segnale di opinione", "Opinion signal"), muted);
    right(505, 336, sign(f.influence), gold, 2);
    text(536, 337, t("Rientro, contatti", "Return, contacts"), muted);
    right(898, 336, sign(f.returnBias) + t(" punti percentuali", " percentage points"), gold, 2);
    text(51, 378, t("Il segnale è la somma dei pesi divisa per 700, troncata verso zero e limitata da -8 a +8.",
                    "Divide the sum of weights by 700, truncate towards zero and limit the signal to -8 through +8."), ivory);
    text(51, 400, t("I rapporti esprimono percezioni personali. La fiducia nella fonte non ne misura la precisione.",
                    "Reports express personal perceptions. Trust in a source does not measure accuracy."), cyan);
    text(51, 421, t("I luoghi sono quelli di oggi. Le date dei rapporti indicano quando il destinatario li riceve.",
                    "Locations refer to today. Report dates show when the recipient receives each message."), muted);
    button(50, 450, 218, 29, t("Legami", "Ties"), [this] { showListening = false; }, "ties", 1);
    if (world.config.provenance)
        button(280, 450, 218, 29, t("Provenienza", "Origins"),
               [this] { showOrigins = true; }, "origins", 2);
    right(905, 461, t("Laboratorio   /   Proiezione su una copia", "Sandbox   /   Simulated on a copy"), muted, 0);
}
// A differenza della previsione di Ascolto, questa è una lettura delle
// memorie già salvate. Non si ricostruiscono luoghi a partire dalla residenza.
void UI::originsPanel() {
    const auto &p = world.people.at(subject);
    const auto date = [&](int n) { return t("G", "D") + to_string(n); };
    dialog(900, 460, t("PROVENIENZA   /   ", "ORIGINS   /   ") + p.name);
    text(50, 93, t("Rapporti ricevuti fino a oggi   ", "Reports received through today   ") +
                     date(world.day), gold, 2);
    right(910, 93, t("Destinatario oggi   ", "Recipient today   ") + name(p.district), ivory);
    for (int k = 0; k < 2; ++k) {
        const auto &c = p.contacts[k];
        const auto &source = world.people.at(c.person);
        const int x = 50 + k * 435, edge = x + 413;
        const bool known = c.lastDay > 0;
        const bool expired = known && world.day - c.lastDay >= 3;
        const string none = "-";
        rect(x, 120, 425, 258, 2);
        rect(x, 120, 425, 34, 1);
        for (int i = 0; i < 24 * 24; ++i)
            if (const auto ink = ci::legameIcona[k][i])
                dot(x + 8 + i % 24, 125 + i / 24, ink);
        text(x + 42, 133, k ? t("COLLEGA", "CO-WORKER") : t("VICINO", "NEIGHBOUR"),
             k ? gold : cyan, 0);
        right(edge, 132, source.name, ivory, 2);
        auto item = [&](int y, const string &key, const string &value, int color = ivory) {
            text(x + 12, y, key, muted);
            right(edge, y, value, color);
        };
        item(163, t("Fonte oggi", "Source today"), name(source.district));
        rect(x + 12, 182, 401, 1, 7);
        item(191, t("Ultima ricezione", "Last report received"),
             known ? date(c.lastDay) + "   /   " + pc(c.report) : t("Nessun rapporto", "No report"), cyan);
        item(210, t("Stato del rapporto", "Report status"),
             !known ? none : expired ? t("Scaduto", "Expired") : t("Attivo", "Active"),
             !known ? muted : expired ? red : green);
        item(229, t("Fonte all'invio", "Source at dispatch"), known ? name(c.origin) : none);
        item(248, t("Destinatario all'ascolto", "Recipient at reception"), known ? name(c.recipient) : none);
        item(267, t("Stesso distretto allora", "Same district then"),
             !known ? none : c.origin == c.recipient ? t("Sì", "Yes") : "No");
        rect(x + 12, 288, 401, 1, 7);
        item(308, t("Familiarità", "Familiarity"),
             known ? (c.familiarity >= 0 ? "+" : "") + to_string(c.familiarity) : none, cyan);
        item(332, t("Fiducia", "Trust"), to_string(c.trust));
        text(x + 12, 356, t("Fiducia effettiva", "Effective trust"), ivory);
        right(edge, 356, effectiveTrust(c), gold, 2);
    }
    text(51, 389, t("All'arrivo di un rapporto la familiarità cambia di +1 se vicini o -1 se lontani, da -4 a +4.",
                    "Each report changes familiarity by +1 in the same district or -1 elsewhere, from -4 to +4."), ivory);
    text(51, 409, t("Fiducia effettiva = fiducia + 3 x familiarità, limitata da 5 a 95. Vale solo per l'opinione.",
                    "Effective trust = trust + 3 x familiarity, limited to 5 through 95. Only the opinion signal uses it."), cyan);
    text(51, 429, t("Un rapporto scaduto perde il suo peso. La vicinanza non garantisce l'esattezza della stima.",
                    "An expired report has zero weight. Proximity does not guarantee an accurate estimate."), muted);
    button(50, 450, 218, 29, t("Ascolto", "Listening"),
           [this] { showOrigins = false; }, "listening", 1);
    button(280, 450, 218, 29, t("Traccia", "Trace"), [this] {
        traceContact = 0;
        showTrace = true;
    }, "trace", 2);
    right(905, 461, t("Torna alla previsione   ", "Back to the forecast for   ") + date(listening.day),
          muted, 0);
}

// Una sola posizione per distretto. Il numero collega i dati alla carta,
// senza inferire gli spostamenti intermedi né il luogo descritto dalla stima.
void UI::tracePanel() {
    const auto &p = world.people.at(subject);
    const auto trace = world.traceReport(subject, traceContact);
    const auto date = [&](int n) { return n ? t("G", "D") + to_string(n) : "-"; };
    dialog(930, 488, t("TRACCIA   /   ", "TRACE   /   ") + p.name +
                        t("      Oggi   ", "      Today   ") + date(world.day));
    button(35, 457, 218, 34, t("Provenienza", "Origins"), [this] { showTrace = false; }, "origins", 1);
    if (!trace.available) {
        text(51, 132, t("Dati non disponibili", "No data available"), muted);
        return;
    }
    for (int k = 0; k < 2; ++k) {
        const auto &source = world.people.at(p.contacts[k].person);
        const auto role = k ? t("Collega", "Co-worker") : t("Vicino", "Neighbour");
        button(35 + k * 449, 74, 441, 33, role + "   /   " + source.name,
               [this, k] { traceContact = k; }, "trace" + to_string(k), traceContact == k ? 2 : 0, 2);
    }
    constexpr int ox = 36, oy = 119, w = 480, h = 282;
    frame(ox - 1, oy - 1, w + 2, h + 2, 7);
    for (int y = 0; y < h; ++y)
        for (int x = 0; x < w; ++x)
            dot(ox + x, oy + y, atlas[(y * CH / h) * CW + x * CW / w]);
    const int places[] = {trace.origin, trace.recipient, trace.sourceNow, trace.recipientNow};
    struct Site {
        int id, x, y;
    };
    std::vector<Site> sites;
    std::array<int, 26> index{};
    for (int d : places) {
        if (d < 0 || index[d])
            continue;
        const auto &area = world.districts[d];
        sites.push_back({d, ox + area.x * w / 1000, oy + area.y * h / 1000});
        index[d] = int(sites.size());
    }
    const int ink[] = {0, gold, cyan, green, ivory};
    auto badge = [&](int x, int y, int id, int radius) {
        const int n = index[id];
        rect(x - radius, y - radius, 2 * radius + 1, 2 * radius + 1, 0);
        --radius;
        rect(x - radius, y - radius, 2 * radius + 1, 2 * radius + 1, ink[n]);
        center(x, y - (radius < 6 ? 3 : 4), to_string(n), 1, radius < 6 ? 0 : 1);
    };
    // I due centri più vicini distano undici pixel nella miniatura. I
    // simboli si restringono attorno al centro esatto, mai traslati.
    std::vector<Box> boxes;
    for (const auto &site : sites) {
        int radius = 9;
        for (const auto &other : sites)
            if (other.id != site.id)
                radius = std::min(radius, (std::max(std::abs(site.x - other.x),
                                                     std::abs(site.y - other.y)) - 1) / 2);
        badge(site.x, site.y, site.id, radius);
        boxes.push_back({site.x - radius, site.y - radius, 2 * radius + 1, 2 * radius + 1});
    }
    // Se i nomi non trovano spazio, la legenda conserva tutti i riferimenti.
    for (const auto &site : sites) {
        const string label = name(site.id);
        int size = width(label, 0) + 10;
        for (auto [dx, dy] : {std::pair{12, -7}, {-size - 12, -7}, {-size / 2, 12}, {-size / 2, -27}}) {
            const int x = site.x + dx, y = site.y + dy;
            if (x < ox || x + size > ox + w || y < oy || y + 15 > oy + h)
                continue;
            if (std::any_of(boxes.begin(), boxes.end(), [&](const Box &b) {
                    return x < b.x + b.w + 1 && x + size + 1 > b.x && y < b.y + b.h + 1 && y + 16 > b.y;
                }))
                continue;
            boxes.push_back({x, y, size, 15});
            rect(x, y, size, 15, 1);
            text(x + 5, y + 4, label, ink[index[site.id]], 0);
            break;
        }
    }
    const bool known = trace.received > 0;
    const auto &link = p.contacts[traceContact];
    rect(528, 119, 397, 111, 2);
    text(541, 132, t("Stima del consenso civile", "Estimated civilian support"), ivory, 2);
    right(910, 130, known ? pc(link.report) : "-", gold, 3);
    text(541, 158, t("Percezione", "Perceived"), muted);
    right(712, 158, date(trace.observed), ivory);
    text(735, 158, t("Ricezione", "Received"), muted);
    right(910, 158, date(trace.received), ivory);
    text(541, 181, t("Età in giorni", "Age in days"), muted);
    right(712, 181, known ? to_string(trace.age) : "-", ivory);
    text(735, 181, t("Giorni residui", "Days left"), muted);
    right(910, 181, known ? to_string(trace.remaining) : "-", ivory);
    const string status = !known ? t("Nessun rapporto   /   Peso nullo", "No report   /   Zero weight")
                          : !trace.remaining ? t("Scaduto   /   Peso nullo", "Expired   /   Zero weight")
                          : trace.age ? t("Attivo   /   Riutilizzato", "Active   /   Reused")
                                      : t("Attivo   /   Nuovo rapporto", "Active   /   New report");
    text(541, 206, status, trace.remaining ? green : gold, 2);
    const string labels[] = {t("Fonte all'invio", "Source at dispatch"),
                             t("Destinatario all'ascolto", "Recipient at reception"),
                             t("Fonte oggi", "Source today"), t("Destinatario oggi", "Recipient today")};
    for (int i = 0; i < 4; ++i) {
        const int y = 237 + 41 * i, d = places[i];
        rect(528, y, 397, 39, i < 2 ? 1 : 2);
        if (d >= 0)
            badge(546, y + 19, d, 9);
        else
            center(546, y + 15, "?", muted);
        text(565, y + 15, labels[i], muted);
        right(910, y + 15, d < 0 ? t("Ignoto", "Unknown") : name(d), ivory);
    }
    text(36, 414, t("Lo stesso numero indica lo stesso distretto. I tragitti intermedi sono ignoti.",
                    "Matching numbers mark the same district. Routes between recorded locations are unknown."), ivory);
    text(36, 435, t("La stima è una percezione della fonte. La carta mostra solo le posizioni registrate.",
                    "The estimate reflects the source's perception. The map shows recorded locations only."), cyan);
    right(920, 469, t("Sinistra / Destra   Cambia fonte", "Left / Right   Switch source"), muted);
}

void UI::log() {
    dialog(840, 434, t("REGISTRO DEI DISPACCI", "DISPATCH LOG"));
    int n = int(world.log.size());
    for (int i = 0; i < 10 && offset + i < n; i++) {
        auto &e = world.log[n - 1 - offset - i];
        int y = 101 + i * 32;
        Box b{78, y, 804, 30};
        rect(78, y, 804, 30, b.has(mx, my) ? 6 : 2);
        text(88, y + 10, t("G ", "D ") + num(e.day), e.severity == 1 ? green : e.severity == 2 ? red : cyan);
        paragraph(154, y + 3, 719, e.text, ivory, 1, 14);
        hit(b, [this, d = e.district] { select(d); });
    }
    button(78, 436, 155, 27, t("< Più recenti", "< Newer"), [this] { offset = std::max(0, offset - 10); });
    center(480, 444, to_string(offset / 10 + 1) + " / " + to_string((n + 9) / 10), muted);
    button(727, 436, 155, 27, t("Precedenti >", "Older >"), [this, n] {
        if (offset + 10 < n)
            offset += 10;
    });
}
void UI::setupForm() {
    dialog(760, 434, t("NUOVA PARTITA", "NEW GAME"));
    button(
        117, 104, 360, 29, t("Campagna", "Campaign"),
        [this] {
            setup.sandbox = false;
            setup.coordination = setup.review = setup.bulletin = false;
            setup.contacts = setup.provenance = setup.mutual = setup.hostLoad = setup.hosting = setup.shifts = false;
            setup.households = 0;
        },
        "campaign", setup.sandbox ? 0 : 1);
    button(
        482, 104, 360, 29, t("Laboratorio sandbox", "Sandbox laboratory"), [this] { setup.sandbox = true; },
        "sandbox", setup.sandbox ? 1 : 0);
    paragraph(
        117, 148, 705,
        setup.bulletin
            ? t("Bollettino attivo. Dal giorno 1, ogni tre giorni, conserva le stime dei 26 centri.\n"
                "Confrontale con i dati odierni in Stato locale. Premi B per disattivare.",
                "Bulletin on. From day 1, estimates for all 26 settlements are recorded every three days.\n"
                "Compare them with today's figures in Local status. Press B to disable.")
        : setup.review
            ? t("Rinvio. Un patto in crisi resta in vigore per altre tre chiusure.\n"
                "Il consiglio lo revoca se la tensione supera 82 o il consenso scende sotto il 24%.",
                "Review. A pact in crisis stays in force for three more days.\n"
                "The council revokes it if tension exceeds 82 or support falls below 24%.")
        : setup.hostLoad
            ? t("Carico del nucleo. Ogni giorno con ospite +2, senza ospite -1. Limiti da 0 a 10.\n"
                "Da 4 si bloccano le nuove offerte. I soggiorni idonei continuano.",
                "Household load. Each day with a guest adds 2, each day without one removes 1. Range 0 to 10.\n"
                "From 4, new offers are blocked. Eligible stays continue.")
        : setup.hosting
            ? t("Ospitalità. Un nucleo accoglie uno sfollato fino a tre giorni.\n"
                "Bisogno giornaliero +2 per chi ospita e -2 per l'ospite. Poi due giorni di riposo.",
                "Hosting. A household shelters one displaced person for up to three days.\n"
                "Daily need +2 for the host and -2 for the guest. Two days of rest follow.")
        : setup.sandbox && setup.contacts && setup.shifts
            ? t("Turni di assistenza. Medici e ingegneri aiutano un centro vicino per un giorno.\n"
                "Il centro di partenza rinuncia al loro contributo. Seguono due giorni senza turni.",
                "Relief shifts. Doctors and engineers assist a neighbouring district for one day.\n"
                "Their sending district loses their contribution. Two days off shifts follow.")
        : setup.sandbox && setup.contacts && setup.mutual
            ? t("Mutuo aiuto tra contatti civili nello stesso distretto. Dopo gli spostamenti,\n"
                "chi dona aumenta il proprio bisogno di 4 punti e chi riceve lo riduce di 4.",
                "Civilian contacts in the same district can help each other after moving.\n"
                "Giving increases need by 4 points. Receiving reduces it by 4.")
        : setup.sandbox && setup.contacts
            ? t("Nuclei di conviventi simulati. Osserva mostra il segnale di ieri.\n"
                "Influenza lo applica al calcolo della probabilità di rientro degli sfollati.",
                "Simulated households. Observe displays yesterday's signal.\n"
                "Influence applies it to the chance of returning home after displacement.")
        : setup.sandbox
            ? t("Dati esatti, quattro politiche a confronto, nessuna scadenza.\n"
                "Con i legami, vicini e colleghi influenzano opinioni e rientri degli sfollati.",
                "Exact data, four policies to compare, no time limit.\n"
                "When enabled, neighbours and co-workers influence opinions and decisions to return home.")
            : t("Conquista il mandato per il Palazzo o vinci le elezioni. Mantieni il potere per 10 giorni.",
                "Secure the mandate for the Palace or win elections. Stay in power for 10 days."),
        12);
    // I valori restano separati dalla partita fino alla conferma.
    auto row = [&](int i, string label, int &v, int lo, int hi, int step, string value = "") {
        int x = 118 + (i % 2) * 372, y = 186 + (i / 2) * 49;
        text(x, y + 9, label, ivory, 1, 177);
        button(x + 179, y, 32, 27, "-", [=, &v] { v = std::max(lo, v - step); }, "minus" + to_string(i));
        center(x + 259, y + 9, value.empty() ? to_string(v) : value, green, 0);
        button(x + 310, y, 32, 27, "+", [=, &v] { v = std::min(hi, v + step); }, "plus" + to_string(i));
    };
    row(0, t("Classe", "Class"), setup.difficulty, 1, 3, 1,
        setup.difficulty == 1   ? t("1 Difficile", "1 Hard")
        : setup.difficulty == 2 ? t("2 Media", "2 Medium")
                                : t("3 Facile", "3 Easy"));
    row(1, t("Fondi", "Funds"), setup.budget, 0, 10000, 10);
    row(2, t("Crisi", "Crisis"), setup.crisis, 0, 100, 5);
    row(3, t("Repressione", "Repression"), setup.repression, 0, 100, 5);
    row(4, t("Voci", "Rumours"), setup.rumors, 0, 100, 5);
    row(5, t("Abitanti per zona", "Residents per area"), setup.density, 8, 128, 4);
    if (setup.sandbox) {
        // La variante resta provvisoria finché il giocatore non conferma.
        // La dicitura distingue gli stati anche senza il colore di selezione.
        const string label = t("Legami personali", "Personal ties");
        const string state = setup.contacts ? t("ATTIVI", "ON") : t("DISATTIVATI", "OFF");
        button(
            118, 333, setup.contacts ? 173 : 342, 27, label + (setup.contacts ? " " : "     ") + state,
            [this] {
                setup.contacts = !setup.contacts;
                if (!setup.contacts) {
                    setup.households = 0;
                    setup.provenance = setup.mutual = setup.hostLoad = setup.hosting = setup.shifts = false;
                }
            },
            "contacts", setup.contacts ? 1 : 0, setup.contacts ? 0 : 1);
        if (setup.contacts) {
            button(
                297, 333, 163, 27, householdMode(setup.households),
                [this] {
                    setup.households = (setup.households + 1) % 3;
                    if (!setup.households)
                        setup.hostLoad = setup.hosting = false;
                }, "households",
                setup.households ? 1 : 0, 0);
        }
    } else {
        row(6, t("Scadenza", "Deadline"), setup.deadline, 10, 3650, 10);
    }
    if (setup.households) {
        button(466, 333, 144, 27, t("Ospitalità  ", "Hosting  ") + (setup.hosting ? t("Sì", "Yes") : "No"),
               [this] {
                   setup.hosting = !setup.hosting;
                   if (!setup.hosting)
                       setup.hostLoad = false;
               }, "hosting", setup.hosting ? 1 : 0);
        text(619, 342, t("Seme", "Seed"), ivory, 0);
    } else
        text(490, 342, t("Seme", "Seed"));
    button(669, 333, 32, 27, "-", [this] { --setup.seed; });
    center(749, 342, to_string(setup.seed), green, 0);
    button(800, 333, 32, 27, "+", [this] { ++setup.seed; });
    if (setup.hasLocal())
        text(117, 368,
             t("Scenario locale attivo. Valori iniziali lo rimuove.",
               "Local scenario active. Defaults clears it."),
             gold, 0);
    rect(117, 383, 725, 1, 6);
    if (setup.sandbox && setup.contacts) {
        if (setup.hosting)
            button(117, 390, 105, 27, t("Carico  ", "Load  ") + (setup.hostLoad ? t("Sì", "Yes") : "No"),
                   [this] { setup.hostLoad = !setup.hostLoad; }, "hostLoad", setup.hostLoad ? 1 : 0);
        button(setup.hosting ? 228 : 117, 390, setup.hosting ? 97 : 208, 27, t("Turni   ", "Shifts   ") + (setup.shifts ? t("Sì", "Yes") : "No"),
               [this] { setup.shifts = !setup.shifts; }, "shifts", setup.shifts ? 1 : 0);
        right(832, 368, t("Perderai i dati non salvati.", "Unsaved progress will be lost."), red, 0);
        button(331, 390, 163, 27,
               t("Mutuo aiuto   ", "Mutual aid   ") + (setup.mutual ? t("Sì", "Yes") : "No"),
               [this] { setup.mutual = !setup.mutual; }, "mutual", setup.mutual ? 1 : 0);
        button(500, 390, 163, 27,
               t("Provenienza   ", "Origins   ") + (setup.provenance ? t("Sì", "Yes") : "No"),
               [this] { setup.provenance = !setup.provenance; }, "provenance", setup.provenance ? 1 : 0);
    } else
        text(117, 396,
             t("Attenzione. La partita non salvata verrà sostituita.", "Warning. Unsaved progress will be lost."),
             red);
    if (setup.sandbox)
        button(setup.contacts ? 669 : 610, 390, setup.contacts ? 164 : 223, 27,
               t("Presidi   ", "Deployment   ") + (setup.coordination ? t("Sì", "Yes") : "No"),
               [this] { setup.coordination = !setup.coordination; }, "coordination",
               setup.coordination ? 1 : 0);
    button(
        117, 428, 240, 32, t("Valori iniziali", "Defaults"),
        [this] {
            bool lab = setup.sandbox;
            setup = Config{};
            setup.sandbox = lab;
        },
        "defaults");
    if (setup.sandbox)
        button(369, 428, 175, 32, t("Rinvio   ", "Review   ") + (setup.review ? t("Sì", "Yes") : "No"),
               [this] { setup.review = !setup.review; }, "review", setup.review ? 1 : 0);
    if (setup.sandbox && setup.bulletin)
        button(556, 428, 135, 32, t("B Bollettino Sì", "B Bulletin On"),
               [this] { setup.bulletin = false; }, "bulletinToggle", 1, 0);
    button(
        setup.bulletin ? 699 : setup.sandbox ? 556 : 369, 428, setup.bulletin ? 143 : setup.sandbox ? 286 : 473, 32, t("Inizia partita", "Start game"),
        [this] {
            if (!setup.sandbox) {
                setup.coordination = setup.review = setup.bulletin = false;
                setup.contacts = false;
            }
            if (!setup.contacts) {
                setup.households = 0;
                setup.provenance = setup.mutual = setup.hostLoad = setup.hosting = setup.shifts = false;
            }
            if (!setup.households)
                setup.hostLoad = setup.hosting = false;
            world = World(setup);
            agent = dist = action = layer = 0;
            openPage(Page::Brief);
            soundPlay(2);
        },
        "start", 2);
}
void UI::useFile(bool write) {
    auto path = (data / ("partita" + to_string(slot) + ".sav")).string();
    bool ok = write ? world.save(path) : world.load(path);
    if (ok && !write) {
        dist = agent = action = layer = 0;
        openPage(Page::Map);
    }
    tell(ok ? (write ? t("Partita salvata", "Game saved") : t("Partita ripristinata", "Game restored"))
            : t("Errore di archivio", "File error"));
    soundPlay(ok ? 6 : 3);
}
void UI::exportCSV() {
    bool ok = world.csv((data / "cronologia.csv").string());
    tell(ok ? t("Cronologia esportata in cronologia.csv", "History exported to cronologia.csv")
            : t("Esportazione fallita", "Export failed"));
    soundPlay(ok ? 6 : 3);
}
void UI::files() {
    dialog(660, 408, t("ARCHIVIO", "FILES"));
    text(172, 121,
         t("Seleziona una posizione. Salvando sostituisci i dati precedenti.",
           "Select a slot. Saving replaces any previous data."),
         12);
    for (int i = 1; i <= 3; i++) {
        auto file = "partita" + to_string(i) + ".sav";
        string info = fs::exists(data / file) ? file : t("vuota", "empty");
        button(
            172, 113 + 37 * i, 616, 32, num(i) + "   /   " + info, [this, i] { slot = i; },
            "slot" + to_string(i), slot == i ? 1 : 0);
    }
    button(172, 269, 304, 33, t("Salva  F5", "Save  F5"), [this] { useFile(true); }, "save", 2);
    button(484, 269, 304, 33, t("Carica  F9", "Load  F9"), [this] { useFile(false); }, "load", 1);
    button(172, 313, 304, 31, t("Esporta CSV", "Export CSV"), [this] { exportCSV(); }, "csv");
    button(
        484, 313, 304, 31, t("Audio  S    ", "Sound  S    ") + (soundEnabled() ? "ON" : "OFF"),
        [this] { toggleAudio(); }, "sound");
    paragraph(172, 357, 616, data.string(), muted, 0, 13);
    button(172, 409, 304, 36, t("Torna alla carta", "Back to map"), [this] { openPage(Page::Map); });
    button(484, 409, 304, 36, t("Esci senza salvare", "Quit without saving"), [this] { running = false; });
}
// I valori di decisione precedono i reset. Il risultato viene calcolato
// una sola volta all'apertura, anche se la lingua cambia durante la lettura.
void UI::governmentPanel() {
    const auto &g = government;
    dialog(900, 486, t("GOVERNO   /   G", "GOVERNMENT   /   D") + to_string(world.day) +
                     t("  >  G", "  >  D") + to_string(g.day));
    auto branch = [&](int x, bool after, bool civil, int legitimacy) {
        rect(x, 78, 424, 74, 2);
        text(x + 13, 87, after ? t("A FINE GIORNATA", "END OF DAY") : t("PRIMA DELLA DECISIONE", "BEFORE DECISION"), muted, 0);
        text(x + 13, 104, civil ? t("Governo civile", "Civilian government") : t("Giunta militare", "Military junta"),
             civil ? cyan : gold, 2);
        text(x + 13, 128, t("Legittimità", "Legitimacy"), ivory);
        right(x + 411, 128, to_string(legitimacy), legitimacy < 33 ? gold : ivory);
    };
    branch(49, false, g.civilian, g.legitimacy);
    branch(485, true, g.afterCivilian, g.afterLegitimacy);
    auto item = [&](int x, const string &label, string value) {
        text(x - 180, 177, label, muted);
        right(x, 177, value, ivory);
    };
    rect(49, 162, 860, 42, 2);
    item(242, t("Consenso civile", "Civil support"), pc(g.support));
    item(458, t("Al potere", "Incumbent"), pc(g.incumbent));
    item(674, t("Patti", "Pacts"), to_string(g.pacts));
    item(896, t("Fiducia", "Trust"), to_string(g.trust));
    auto rule = [&](int y, const string &label, bool met, const string &details) {
        rect(49, y, 860, 42, 2);
        text(62, y + 7, label, ivory);
        right(896, y + 7, met ? t("Sì", "Yes") : "No", met ? green : muted);
        text(62, y + 24, details, muted, 0);
    };
    rule(215, t("Palazzo", "Palace"), g.palace,
         t("Missione riuscita con giunta, almeno 6 patti, consenso civile 50% e fiducia 55 alla risoluzione.",
           "Successful mission under the junta with at least 6 pacts, 50% civil support and 55 trust at resolution."));
    rule(262, t("Voto anticipato", "Early election"), g.election,
         t("Giorno multiplo di 30, consenso a chi governa <45%, almeno 8 patti e fiducia da 60.",
           "Day divisible by 30, incumbent support <45%, at least 8 pacts and trust of 60 or more."));
    // Il conteggio può superare otto se manca un altro requisito.
    const string threshold = g.crisisDays > 8 ? t(" (minimo 8)", " (minimum 8)") : t(" di 8", " of 8");
    const string unit = g.cooldown == 1 ? t(" giorno", " day") : t(" giorni", " days");
    rule(309, t("Crisi     /     Giorni di crisi ", "Crisis     /     Crisis days ") + to_string(g.crisisDays) +
              threshold + t("      Attesa ", "      Wait ") + to_string(g.cooldown) + unit, g.revolt,
         t("8 giorni con legittimità <33 o consenso al potere <36%. Attesa esaurita dopo 31 giorni dal mandato.",
           "8 days with legitimacy <33 or incumbent support <36%. The wait ends 31 days after the mandate."));
    text(62, 361, t("Serve anche governo civile, consenso civile da 57% oppure almeno 3 patti e fiducia da 45.",
                    "Also requires civilian rule, civil support of 57% or more, or at least 3 pacts and 45 trust."), ivory, 0);
    const string reason[] = {t("Continuità", "Continuity"), t("Palazzo", "Palace"),
                             t("Voto anticipato", "Early election"), t("Crisi", "Crisis")};
    text(49, 393, t("Esito   /   ", "Outcome   /   ") + reason[g.reason], gold, 2);
    text(49, 419, t("Priorità   /   Palazzo, voto, crisi. La decisione precede gli eventuali azzeramenti.",
                    "Priority   /   Palace, election, crisis. The decision comes before any resets."), muted);
    button(49, 455, 220, 30, t("Dossier", "Briefing"), [this] { showGovernment = false; }, "gback", 1);
    if (world.config.sandbox && world.day < 1000000)
        button(281, 455, 178, 30, t("Consigli", "Councils"), [this] {
            councils = world.councilOutlook();
            showCouncils = councils.available;
        }, "councils", 2);
    right(911, 464, t("Copia con missioni in corso, senza nuovi ordini.", "Copy with pending missions and no new orders."), cyan);
}

// L'elenco usa solo le chiusure salvate. Le date non disponibili non vengono
// interpolate e il cambio lingua non comporta una seconda scansione.
void UI::stepHandover(int delta) {
    const int next = handoverIndex + delta;
    if (next >= 0 && next < int(handovers.size()))
        handoverIndex = next;
}

void UI::handoversPanel() {
    dialog(900, 486, t("PASSAGGI   /   Giorno ", "HANDOVERS   /   Day ") + to_string(world.day));
    const auto count = int(handovers.size());
    text(49, 82, t("Consultabili   ", "On record   ") + to_string(count) +
                  t("      Totale   ", "      Total   ") + to_string(world.transitions), gold, 2);
    if (!world.history.empty())
        right(911, 84, t("Cronologia dal giorno ", "History from day ") + to_string(world.history.front().day), muted);
    if (handovers.empty()) {
        rect(49, 117, 862, 221, 2);
        center(480, 210, t("Nessun passaggio verificabile nella cronologia.",
                           "No verifiable handover in the recorded history."), ivory, 2);
    } else {
        const auto &rows = handovers[handoverIndex].rows;
        const auto &change = rows[1];
        text(49, 115, t("Cambio al giorno ", "Handover on day ") + to_string(change.day), cyan, 2);
        right(911, 117, t("Valori di fine giornata", "End-of-day values"), muted);
        text(62, 148, t("Scarto", "Offset"), muted);
        right(216, 148, t("Giorno", "Day"), muted);
        text(246, 148, t("Governo", "Government"), muted);
        right(504, 148, t("Servizi", "Services"), muted);
        right(637, 148, t("Tensione", "Tension"), muted);
        right(764, 148, t("Sfollati", "Displaced"), muted);
        right(895, 148, t("Legittimità", "Legitimacy"), muted);
        constexpr int offsets[] = {-1, 0, 7, 30};
        for (int i = 0; i < 4; ++i) {
            const int y = 177 + 42 * i, day = change.day + offsets[i];
            const auto &r = rows[i];
            rect(49, y - 11, 862, 37, i == 1 ? 3 : 2);
            text(62, y, (i > 1 ? "+" : "") + to_string(offsets[i]), i == 1 ? gold : muted);
            right(216, y, to_string(day), r.day ? ivory : muted);
            if (!r.day) {
                text(246, y, day > world.day ? t("Giorno futuro", "Future day")
                                            : t("Dato assente", "Missing record"), muted);
                continue;
            }
            text(246, y, r.civilian ? t("Civile", "Civilian") : t("Giunta", "Junta"), r.civilian ? cyan : gold);
            right(504, y, to_string(r.services), green);
            right(637, y, to_string(r.tension), ivory);
            right(764, y, to_string(r.displaced), ivory);
            right(895, y, to_string(r.legitimacy), ivory);
            // Il totale cumulato rileva anche due inversioni di governo.
            if (i > 1 && r.transitions > change.transitions)
                text(348, y, "+" + to_string(r.transitions - change.transitions), gold);
        }
        text(49, 348, t("Un + accanto al governo indica quanti altri passaggi sono avvenuti dal cambio scelto.",
                        "A + beside the government counts further handovers since the selected change."), muted);
        if (handoverIndex + 1 < count)
            button(369, 455, 171, 30, t("<  Precedente", "<  Older"), [this] { stepHandover(1); }, "previousH");
        center(640, 464, to_string(handoverIndex + 1) + " / " + to_string(count), ivory);
        if (handoverIndex > 0)
            button(740, 455, 171, 30, t("Successivo  >", "Newer  >"), [this] { stepHandover(-1); }, "nextH");
    }
    text(49, 382, t("Servono due giorni consecutivi registrati. I passaggi più vecchi possono mancare.",
                    "Two consecutive days on record are required. Older handovers may be missing."), ivory);
    text(49, 412, t("Solo dati osservati. La cronologia non indica la causa delle variazioni.",
                    "Recorded data only. The history does not identify the cause of changes."), muted);
    button(49, 455, 220, 30, t("Dossier", "Briefing"), [this] { showHandovers = false; }, "hback", 1);
}

// I tre rami partono dallo stesso giorno. La lingua cambia solo le etichette
// e le motivazioni dell'offerta. La simulazione avviene soltanto alla scelta.
void UI::readResponse(int district) {
    showFlows = false;
    responseDist = district;
    response = world.responseOutlook(responseDist);
    showResponse = response.available;
}

void UI::prepareResponse(int branch) {
    if (!response.branches[branch].available)
        return;
    dist = responseDist;
    agent = branch == 1 ? 0 : 2;
    action = branch == 1 ? 5 : 3;
    // Unicamente la conferma nella schermata Ordini impegna agente e crediti.
    openPage(Page::Orders);
}

void UI::responsePanel() {
    const auto &d = world.districts[responseDist];
    dialog(900, 486, t("RISPOSTA   /   ", "RESPONSE   /   ") + d.name +
                     t("      Oggi G", "      Today D") + to_string(world.day));
    copy(49, 77, 278, 70, views[responseDist]);
    text(344, 83, t("Tensione oggi   ", "Tension today   ") + to_string(d.tension), gold, 2);
    text(344, 111, t("Previsione   G", "Forecast   D") + to_string(world.day + 1) +
                  t(" - G", " - D") + to_string(world.day + response.days), cyan);
    button(688, 81, 223, 30, t("Centro più teso", "Highest tension"), [this] {
        int maximum = 0;
        for (int i = 1; i < int(world.districts.size()); ++i)
            if (world.districts[i].tension > world.districts[maximum].tension)
                maximum = i;
        if (maximum != responseDist)
            readResponse(maximum);
    }, "hottest", 2);
    button(688, 408, 223, 28, t("Movimenti", "Movements"), [this] { showFlows = true; }, "flows", 1);
    text(344, 137, t("DISTRETTO", "DISTRICT"), muted, 0, 170, 1);
    text(706, 137, t("ISOLA", "ISLAND"), muted, 0, 170, 1);
    text(62, 162, t("Piano", "Plan"), muted);
    right(313, 162, t("Costo", "Cost"), muted);
    right(430, 162, t("Tensione", "Tension"), muted);
    right(545, 162, t("Servizi", "Services"), muted);
    right(662, 162, t("Sfollati", "Displaced"), muted);
    right(786, 162, t("Fiducia", "Trust"), muted);
    right(895, 162, t("Cambi", "Changes"), muted);
    for (int i = 0; i < 3; ++i) {
        const auto &b = response.branches[i];
        const int y = 195 + 46 * i, op = i == 1 ? 5 : 3;
        rect(49, y - 10, 862, 43, 2);
        text(62, y, i ? actions()[op].name : t("Nessun nuovo ordine", "No new order"), ivory);
        right(313, y, to_string(b.cost), gold);
        if (i) {
            const auto o = world.offer(i == 1 ? 0 : 2, op, responseDist);
            if (!b.available) {
                text(344, y, o.reason, red, 1, 551);
                continue;
            }
            text(62, y + 17, to_string(o.days) + t(" giorni    Rischio ", " days    Risk ") + pc(o.risk), muted, 0);
        }
        rect(684, y - 5, 1, 33, 6);
        right(430, y, to_string(b.tensionSum), gold);
        right(545, y, to_string(b.services), green);
        right(662, y, to_string(b.displaced), ivory);
        right(786, y, to_string(b.trust), cyan);
        right(895, y, to_string(b.transitions), ivory);
    }
    text(49, 331, t("Tensione   /   somma dei punti giornalieri. Cambi   /   passaggi di governo nel periodo.",
                    "Tension   /   sum of daily scores. Changes   /   government handovers in this period."), ivory);
    text(49, 357, t("Servizi, sfollati e fiducia sono valori finali. Le copie includono le missioni in corso.",
                    "Services, displaced and trust are final values. Copies include pending missions."), muted);
    text(49, 383, t("Le missioni possono fallire o terminare dopo la previsione.",
                    "Missions may fail or finish after the forecast."), muted);
    text(49, 417, t("Solo la conferma in Ordini impegna crediti e agente.",
                    "Only confirmation in Orders commits credits and the agent."), gold);
    button(49, 455, 220, 30, t("Dossier", "Briefing"), [this] { showResponse = false; }, "rback", 1);
    if (response.branches[1].available)
        button(307, 455, 290, 30, t("Prepara mediazione", "Prepare mediation"),
               [this] { prepareResponse(1); }, "mediate", 1);
    if (response.branches[2].available)
        button(611, 455, 300, 30, t("Prepara soccorsi", "Prepare relief"),
               [this] { prepareResponse(2); }, "reliefOrder", 1);
}

// Il dettaglio legge lo stesso confronto di Risposta. Cambiare lingua o
// aprire e chiudere la scheda non genera altre traiettorie.
void UI::flowsPanel() {
    const auto &d = world.districts[responseDist];
    dialog(900, 486, t("MOVIMENTI   /   ", "MOVEMENTS   /   ") + d.name +
                    t("      Oggi G", "      Today D") + to_string(world.day));
    copy(49, 77, 278, 70, views[responseDist]);
    text(344, 82, t("Sfollati nel distretto", "Displaced in the district"), gold, 2);
    text(344, 109, t("Previsione   G", "Forecast   D") + to_string(world.day + 1) +
                     t(" - G", " - D") + to_string(world.day + response.days), cyan);
    const string labels[] = {t("Oggi", "Today"), t("+  Nuovi episodi", "+  New episodes"),
        t("+  Trasferimenti in entrata", "+  Transfers in"), t("-  Rientri", "-  Returns"),
        t("-  Trasferimenti in uscita", "-  Transfers out"),
        t("=  Totale finale", "=  Final count"), t("Persone distinte", "Distinct people")};
    for (int j = 0; j < 7; ++j) {
        const int y = 177 + j * 31;
        rect(49, y - 7, 862, 28, j == 5 ? 6 : 2);
        text(63, y, labels[j], j == 5 ? gold : j == 6 ? cyan : ivory);
    }
    for (int i = 0; i < 3; ++i) {
        const auto &b = response.branches[i];
        const auto &f = response.flows[i];
        const int x = 482 + 200 * i;
        right(x, 144, i ? actions()[i == 1 ? 5 : 3].name : t("Nessun nuovo ordine", "No new order"), ivory);
        const int values[] = {f.initial, f.arrivals, f.transfersIn, f.returns, f.transfersOut,
                              b.displaced, f.unique};
        for (int j = 0; j < 7; ++j)
            right(x, 177 + j * 31, b.available ? to_string(values[j]) : "-",
                  !b.available ? muted : j == 5 ? gold : j == 6 ? cyan : ivory);
        if (!b.available)
            right(x, 120, t("Non disponibile", "Unavailable"), red, 0);
    }
    text(49, 398, t("Tra due chiusure contiamo i movimenti. Un trasferimento continua lo stesso episodio.",
                    "Each move is counted between daily closes. A transfer continues the same episode."), ivory);
    text(49, 422, t("Persone distinte   /   ogni sfollato presente qui conta una volta, compreso oggi.",
                    "Distinct people   /   each person displaced here counts once, including today."), muted);
    button(49, 455, 220, 30, t("Risposta", "Response"), [this] { showFlows = false; }, "flowBack", 1);
}

void UI::brief() {
    if (showHosting) {
        if (showSupport)
            supportPanel();
        else if (showLoad)
            loadPanel();
        else if (showReturns)
            returnsPanel();
        else if (showHostRelief)
            hostReliefPanel();
        else
            hostingPanel();
        return;
    }
    if (showResponse && showFlows) {
        flowsPanel();
        return;
    }
    if (showResponse) {
        responsePanel();
        return;
    }
    if (showHandovers) {
        handoversPanel();
        return;
    }
    if (showDuration) {
        durationPanel();
        return;
    }
    if (showReview) {
        reviewPanel();
        return;
    }
    if (showCouncils) {
        councilsPanel();
        return;
    }
    if (showGovernment) {
        governmentPanel();
        return;
    }
    dialog(760, 434,
           page == Page::Result ? t("ESITO DELLA CAMPAGNA", "CAMPAIGN OUTCOME")
                                : t("DOSSIER   /   SAO MADRIGAL", "BRIEFING   /   SAO MADRIGAL"));
    copy(117, 104, 278, 70, sky[0]);
    text(416, 109, t("Presidente", "President"), muted);
    right(831, 109, world.president);
    text(416, 134, t("Rivale", "Rival"), muted);
    right(831, 134, world.rival);
    if (world.config.sandbox) {
        text(416, 159, t("Modello", "Model"), muted);
        right(831, 159,
              (world.config.households ? householdMode(world.config.households)
              : world.config.contacts ? t("Legami personali", "Personal ties")
              : world.config.bulletin ? t("Bollettino", "Bulletin")
                                      : t("Classico", "Classic")) +
                  (world.config.coordination ? t(" + Presidi", " + Deployment") : ""),
              gold);
    } else {
        text(416, 159, t("Scadenza", "Deadline"), muted);
        right(831, 159, to_string(world.config.deadline), gold);
    }
    paragraph(117, 189, 720,
              t("Dopo il golpe il rivale ha riunito l'opposizione a Nueva Laguana. Le concessioni "
                "petrolifere si decidono al Parlamento di Santa Helena. Il Palazzo è a Estanchias Goucho.",
                "Following the coup, the rival rallied the opposition in Nueva Laguana. Parliament in Santa "
                "Helena decides on oil concessions. The Palace is in Estanchias Goucho."),
              12);
    rect(116, 249, 725, 66, 2);
    text(131, 261, t("MANDATO", "MANDATE"), gold, 0, 180, 1);
    paragraph(131, 282, 691, world.objective(), ivory);
    paragraph(
        117, 330, 718,
        world.config.sandbox
            ? t("Lascia trascorrere il tempo senza interventi oppure assegna missioni. Confronta quattro "
                "politiche sul medesimo stato iniziale. Le ipotesi sono ludiche, senza validazione empirica.",
                "Let time pass or issue orders. Compare four policies from the same starting state. This is "
                "a game model without empirical validation.")
            : t("Stringi patti e incontra il rivale. Per vincere, mantieni il governo civile per dieci "
                "giorni consecutivi con almeno 3 patti, fiducia 45, servizi 35 e legittimità 35.",
                "Secure pacts and meet the rival. To win, sustain civilian rule for ten consecutive days "
                "with at least 3 pacts, 45 trust, 35 services and 35 legitimacy."),
        12);
    if (page == Page::Brief && world.config.sandbox && world.day < 1000000) {
        text(117, 384, t("Dipendenza petrolifera ", "Oil dependency ") +
                       (world.trade < 0 ? t("Occidente ", "West ") : world.trade > 0 ? t("Cina ", "China ") : "") +
                       pc(std::abs(world.trade)), muted);
        text(117, 404, t("Giorni di contratto ", "Contract days ") + to_string(world.treaty), muted);
        button(474, 388, 121, 29, t("Risposta", "Response"), [this] { readResponse(dist); }, "response", 2);
    } else {
    text(117, 397,
         t("Dipendenza petrolifera ", "Oil dependency ") +
             (world.trade < 0   ? t("Occidente ", "West ")
              : world.trade > 0 ? t("Cina ", "China ")
                                : "") +
             pc(std::abs(world.trade)) + t("     Giorni di contratto ", "     Contract days ") +
             to_string(world.treaty),
         muted);
    }
    if (page == Page::Brief && world.config.sandbox && world.day < 1000000)
        button(600, 388, 115, 29, t("Governo", "Government"), [this] {
            government = world.governmentOutlook();
            showGovernment = government.available;
        }, "government", 1);
    if (page == Page::Brief && world.config.sandbox)
        button(720, 388, 121, 29, t("Passaggi", "Handovers"), [this] {
            handovers = world.handovers();
            handoverIndex = 0;
            showHandovers = true;
        }, "handovers", 1);
    const bool hosting = world.config.sandbox && world.config.hosting;
    button(117, 428, hosting ? 103 : 236, 33, t("Guida", "Help"), [this] { openPage(Page::Help); });
    if (hosting)
        button(226, 428, 127, 33, t("Ospitalità", "Hosting"), [this] { readHosting(); }, "hostingList", 1);
    button(361, 428, 236, 33, t("Palazzo", "Palace"), [this] { select(24); });
    button(605, 428, 236, 33, t("Prosegui", "Continue"), [this] { openPage(Page::Map); }, "continue", 2);
}
void UI::help() {
    dialog(760, 434, t("GUIDA   /   COMANDI", "HELP   /   CONTROLS"));
    int y = 110;
    auto row = [&](string k, string label) {
        rect(118, y - 5, 724, 24, ((y - 110) / 26) % 2 ? 3 : 2);
        text(131, y + 2, k, gold);
        text(310, y + 2, label, ivory);
        y += 26;
    };
    row(t("Clic  /  Frecce", "Click  /  Arrows"),
        t("Seleziona un distretto. Indica un villaggio per leggerne il nome.",
          "Select a district. Point at a hamlet to see its name."));
    row(t("Spazio  /  1  2  3", "Space  /  1  2  3"),
        t("Pausa, ripresa e velocità della simulazione.", "Pause, resume and set simulation speed."));
    row(t("Invio  /  +1", "Enter  /  +1"),
        t("Avanza di un giorno. Le missioni richiedono tempo.", "Advance one day. Missions take time."));
    row("D   M   T   I", t("Dossier, livelli della carta, andamento e stato locale.",
                           "Briefing, map layers, trends and local status."));
    row("A   P   O", t("Agenti, persone e ordini per il distretto selezionato.",
                       "Agents, people and orders for the selected district."));
    row("R   C", t("Registro dei dispacci, esportazione CSV della cronologia.",
                   "Dispatch log and CSV history export."));
    row("N   B", t("Nuova partita e confronto delle politiche nel laboratorio.",
                   "New game and policy comparison in sandbox."));
    row("F   F5   F9", t("Archivio, salva, carica. F5 sostituisce la posizione attiva.",
                         "Files, save, load. F5 overwrites the active slot."));
    row("L   S   F11", t("Lingua, audio, schermo intero.", "Language, sound and fullscreen."));
    row(t("Tab  /  Maiusc+Tab", "Tab  /  Shift+Tab"),
        t("Scorri i comandi e premi Invio per attivarli.", "Cycle controls and press Enter to activate."));
    row("Esc   F1", t("Torna alla mappa o apri l'archivio. F1 per la guida.",
                      "Return to map or open files. F1 opens help."));
    paragraph(118, 409, 715,
              t("Sulla carta il rombo rosso indica il Palazzo, quello blu il rivale. I valori locali sono "
                "stime che migliorano con l'osservazione. Nel laboratorio sono esatti.",
                "On the map, the red diamond marks the Palace, the blue one the rival. Local estimates "
                "improve with observation. In the sandbox they are exact."),
              green);
}
void UI::trends() {
    dialog(760, 434, t("ANDAMENTO   /   SAO MADRIGAL", "TRENDS   /   SAO MADRIGAL"));
    auto s = world.stats();
    auto &v = world.history;
    int n = std::min(120, int(v.size()));
    text(119, 109, t("Giorni registrati ", "Days recorded ") + to_string(n), muted);
    right(834, 109, t("Seme ", "Seed ") + to_string(world.config.seed), gold);
    rect(117, 131, 724, 166, 1);
    for (int j = 0; j <= 4; j++) {
        int y = 146 + j * 34;
        text(128, y - 4, pc(100 - j * 25), muted, 0);
        line(169, y, 828, y, 5);
    }
    auto plot = [&](auto field, int c) {
        for (int i = 0; i < n; i++) {
            int x = 169 + 657 * i / std::max(1, n - 1);
            int y = 282 - (v[v.size() - n + i].*field) * 136 / 100;
            if (i)
                line(169 + 657 * (i - 1) / (n - 1), 282 - (v[v.size() - n + i - 1].*field) * 136 / 100, x, y,
                     c);
            if (i == n - 1)
                rect(x - 2, y - 2, 5, 5, c);
        }
    };
    plot(&ci::Stats::support, cyan);
    plot(&ci::Stats::services, green);
    plot(&ci::Stats::tension, red);
    plot(&ci::Stats::legitimacy, gold);
    text(117, 312, t("Opposizione ", "Opposition ") + pc(s.support), cyan);
    text(307, 312, t("Servizi ", "Services ") + pc(s.services), green);
    text(477, 312, t("Tensione ", "Tension ") + pc(s.tension), red);
    text(656, 312, t("Legittimità ", "Legitimacy ") + pc(s.legitimacy), gold);
    text(117, 343, t("Sfollati ", "Displaced ") + to_string(s.displaced), ivory);
    text(307, 343, t("Patti ", "Pacts ") + to_string(s.pacts));
    text(477, 343, t("Fiducia ", "Trust ") + pc(world.trust));
    text(656, 343, t("Transizioni ", "Transitions ") + to_string(s.transitions));
    text(117, 374, t("Consenso per sito ", "Support by site ") + pc(s.bySite), muted);
    text(396, 374,
         world.oppositionRules ? t("Governo civile", "Civilian government")
                               : t("Giunta militare", "Military junta"),
         gold);
    text(117, 399,
         t("Dipendenza petrolifera ", "Oil dependency ") +
             (world.trade < 0   ? t("Occidente ", "West ")
              : world.trade > 0 ? t("Cina ", "China ")
                                : "") +
             pc(std::abs(world.trade)) + t("     Giorni di contratto ", "     Contract days ") +
             to_string(world.treaty),
         12);
    button(
        117, 430, 354, 31, t("Esporta cronologia CSV", "Export history CSV"), [this] { exportCSV(); },
        "exptrend");
    if (world.config.sandbox)
        button(
            479, 430, 362, 31, t("Confronta politiche", "Compare policies"), [this] { compute(); }, "compare",
            1);
    else
        button(479, 430, 362, 31, t("Dossier", "Briefing"), [this] { openPage(Page::Brief); }, "brief", 1);
}
// Ogni politica eredita anche le missioni pendenti e il generatore casuale.
// Si mostrano le statistiche delle copie senza alterare la sessione attiva.
void UI::compute() {
    openPage(Page::Compare);
    comparisons.clear();
    for (auto p : {ci::Policy::Observe, ci::Policy::Relief, ci::Policy::Opposition, ci::Policy::Pressure}) {
        World copy = world;
        // Le viste condividono la stessa esecuzione per ciascuna politica.
        ci::Separation separation;
        ci::simulate(copy, period, p, world.config.households ? &separation : nullptr);
        // Il giorno di partenza non appartiene alla finestra di confronto.
        comparisons.push_back({copy.stats(), ci::displacement(copy, world.day), separation});
    }
}
void UI::compare() {
    dialog(900, 454,
           t("LABORATORIO   /   CONFRONTO   /   ", "SANDBOX   /   COMPARISON   /   ") +
               (world.config.households ? householdMode(world.config.households)
                : world.config.contacts ? t("LEGAMI PERSONALI", "PERSONAL TIES")
                : world.config.bulletin ? t("BOLLETTINO", "BULLETIN")
                                        : t("CLASSICO", "CLASSIC")) +
               (world.config.coordination ? t(" + Presidi", " + Deployment") : ""));
    if (world.config.households) {
        text(49, 99,
             t("Stesse quattro copie. Il cambio di vista non fa avanzare il tempo.",
               "Same four copies. Switching views does not advance time."),
             12);
        button(
            731, 90, 181, 25,
            showSeparations ? t("Sfollamenti", "Displacement") : t("Separazioni", "Separations"),
            [this] { showSeparations = !showSeparations; }, "separations", 1);
    } else
        text(49, 99,
             t("Quattro copie della partita, stesso seme e stessi ordini pendenti. La partita resta "
               "invariata.",
               "Four copies share the same seed and pending orders. Your game stays unchanged."),
             12);
    int x = 48;
    for (int i : {7, 30, 90}) {
        button(
            x, 124, 282, 27, to_string(i) + t(" giorni", " days"),
            [this, i] {
                period = i;
                compute();
            },
            "period" + to_string(i), i == period ? 1 : 0);
        x += 291;
    }
    const int days = comparisons.front().displacement.days;
    const auto horizon =
        days ? t("Giorni ", "Days ") + to_string(world.day + 1) + " - " + to_string(world.day + days)
             : t("Nessun giorno osservato", "No days observed");
    text(50, 169, horizon, gold);
    const string names[] = {t("Attuale", "Current"), t("Osservazione", "Observe"), t("Soccorsi", "Relief"),
                            t("Opposizione", "Opposition"), t("Pressione", "Pressure")};
    if (showSeparations && world.config.households) {
        const auto &window = comparisons.front().separation;
        center(476, 169,
               to_string(window.groups) + t(" nuclei  x  ", " households  x  ") + to_string(window.days) +
                   t(" giorni", " days"),
               ivory);
        right(911, 169, t("SEPARAZIONI", "SEPARATIONS"), green, 0);
        rect(48, 185, 864, 1, 27);
        text(57, 198, t("Politica", "Policy"), muted, 0);
        constexpr int columns[] = {221, 305, 389, 473, 558, 764};
        const string labels[] = {t("Iniziali", "Initial"),
                                 t("Finali", "Final"),
                                 t("Inizi", "Starts"),
                                 t("A casa", "At home"),
                                 t("Rifugio", "Shelter"),
                                 t("Giorni separati / Giorni-nucleo", "Separated days / Household-days")};
        for (int j = 0; j < 6; ++j)
            center(columns[j], 198, labels[j], j < 3 ? muted : green, 0);
        for (int i = 0; i < 4; ++i) {
            const auto &s = comparisons[i].separation;
            const int y = 217 + i * 36;
            rect(48, y, 864, 34, i % 2 ? 2 : 4);
            rect(611, y, 1, 34, 7);
            text(57, y + 12, names[i + 1], ivory);
            const int values[] = {s.initial, s.final, s.starts, s.home, s.shelter};
            for (int j = 0; j < 5; ++j)
                center(columns[j], y + 12, to_string(values[j]), j == 1 ? gold : ivory);
            center(columns[5], y + 12,
                   s.groupDays ? to_string(s.separatedDays) + " / " + to_string(s.groupDays)
                               : t("Non disponibile", "Unavailable"),
                   green);
        }
        paragraph(50, 373, 856,
                  t("Iniziali e finali contano i nuclei separati. Inizi conta le nuove separazioni. A casa e "
                    "Rifugio contano i ricongiungimenti nel distretto di residenza o in un rifugio comune.",
                    "Initial and final count separated households. Starts counts new separations. At home "
                    "and Shelter count reunions in the home district or in a shared shelter."),
                  12);
        paragraph(
            50, 424, 856,
            t("Ogni sera conta una volta per nucleo. Il gruppo è separato se i membri vivono in distretti "
              "diversi. Chi lavora altrove senza essere sfollato conta a casa. Il giorno iniziale è escluso.",
              "Each evening counts once per household. A group is separated when members live in different "
              "districts. Commuters count at home unless displaced. The starting day is excluded."),
            muted);
        return;
    }
    right(911, 169, t("SFOLLAMENTI", "DISPLACEMENT"), green, 0);
    rect(48, 185, 512, 1, 7);
    rect(568, 185, 344, 1, 27);
    const string labels[] = {
        t("Consenso", "Support"), t("Tensione", "Tension"), t("Servizi", "Services"),
        t("Patti", "Pacts"),      t("Cambi", "Changes"),    t("Sfollati", "Displaced"),
        t("Picco", "Peak"),       t("Giorno", "Day"),       t("Giorni-persona", "Person-days")};
    constexpr int columns[] = {215, 298, 383, 454, 519, 608, 680, 747, 852};
    text(57, 198, t("Politica", "Policy"), muted, 0);
    for (int j = 0; j < 9; j++)
        center(columns[j], 198, labels[j], j < 5 ? muted : green, 0);
    for (int i = 0; i < 5; i++) {
        const auto s = i ? comparisons[i - 1].final : world.stats();
        const auto d = i ? comparisons[i - 1].displacement : ci::Displacement{};
        int y = 217 + i * 31;
        rect(48, y, 864, 29, i ? 2 : 5);
        rect(564, y, 1, 29, 6);
        text(57, y + 10, names[i], i ? ivory : gold);
        const string values[] = {pc(s.support),
                                 pc(s.tension),
                                 pc(s.services),
                                 to_string(s.pacts),
                                 to_string(s.transitions),
                                 to_string(s.displaced),
                                 d.days ? to_string(d.peak) : "-",
                                 d.peakDay ? to_string(d.peakDay) : "-",
                                 d.days ? to_string(d.personDays) : "-"};
        for (int j = 0; j < 9; j++)
            center(columns[j], y + 10, values[j], j < 6 || !i ? ivory : j == 6 ? gold : green);
    }
    paragraph(
        50, 389, 860,
        t("Sfollati indica il valore finale. Picco indica il massimo simultaneo e Giorno la prima data in "
          "cui si verifica. "
          "Una persona sfollata per tre giorni genera tre giorni-persona. Il giorno di partenza è escluso.",
          "Displaced is the final count. Peak is the largest simultaneous count and Day is its first "
          "occurrence. "
          "One person displaced for three days adds three person-days. The starting day is excluded."),
        12);
    paragraph(50, 448, 860,
              t("I cambi di governo sono cumulativi. Ripeti il confronto su più semi dalla riga di comando "
                "per misurare la variabilità.",
                "Government changes are cumulative. Repeat over several seeds from the command line to "
                "measure variability."),
              muted);
}
// I due riepiloghi vengono calcolati solo all'apertura e al cambio di centro.
// Il centro consultato non modifica la selezione sulla carta.
void UI::readRequests(int district) {
    requestDist = (district + 26) % 26;
    summary = world.aidSummary(requestDist);
    outlook = world.aidOutlook(requestDist);
    showRequests = true;
}

void UI::requestsPanel() {
    const auto &s = summary;
    const auto &f = outlook;
    dialog(900, 486, t("RICHIESTE   /   ", "REQUESTS   /   ") + name(requestDist) +
                     t("      Giorno ", "      Day ") + to_string(world.day));
    copy(49, 80, 278, 70, views[requestDist]);
    text(49, 164, s.available ? t("Civili presenti", "Civilians present")
                              : t("Primo giorno", "Day one"), gold, 2);
    text(49, 187, s.available ? t("Dopo gli spostamenti", "After movement")
                              : t("Nessun consuntivo", "No daily totals yet"), muted);
    auto item = [&](int x, int w, int y, const string &label, int n, int color) {
        text(x, y, label, muted);
        right(x + w, y, s.available ? to_string(n) : "-", color);
    };
    rect(341, 80, 570, 126, 2);
    item(354, 245, 94, t("Richieste", "Requests"), s.requests, ivory);
    item(354, 245, 121, t("Soddisfatte", "Served"), s.served, green);
    item(354, 245, 148, t("Scoperte", "Unmet"), s.noDonor + s.contested, gold);
    item(354, 245, 175, t("Richieste di sfollati", "From displaced civilians"), s.displacedRequests, ivory);
    rect(616, 92, 1, 101, 6);
    item(631, 265, 94, t("Senza donatori", "No eligible donor"), s.noDonor, gold);
    item(631, 265, 121, t("Donatori già impegnati", "Donors already taken"), s.contested, gold);
    rect(631, 145, 265, 1, 6);
    item(631, 265, 175, t("Bisogno finale > 68", "Final need > 68"), s.highNeed, cyan);
    text(49, 220, t("Scoperte = senza donatori + donatori già impegnati. Gli sfollati sono inclusi nelle richieste.",
                     "Unmet = no eligible donor + donors already taken. Requests include displaced civilians."));
    if (f.available) {
        text(49, 253, t("Confronto   G", "Comparison   D") + to_string(world.day + 1) + " - " +
                         to_string(world.day + f.days), gold, 2);
        right(911, 254, t("Totali in giorni-persona", "Totals in person-days"), cyan);
        rect(49, 277, 862, 24, 1);
        text(63, 285, t("SCELTA SIMULATA", "SIMULATED CHOICE"), muted, 0);
        right(505, 285, t("COSTO", "COST"), muted, 0);
        right(699, 285, t("SCOPERTE", "UNMET"), muted, 0);
        right(895, 285, t("BISOGNO FINALE > 68", "FINAL NEED > 68"), muted, 0);
        for (int i = 0; i < 2; ++i) {
            const int y = 303 + i * 33;
            rect(49, y, 862, 31, 2);
            text(63, y + 10, i ? t("Un ordine di Soccorsi", "One Relief order")
                               : t("Nessun nuovo ordine", "No new orders"), ivory);
            right(505, y + 10, to_string(i ? f.cost : 0), gold);
            const bool valid = !i || f.canOrder;
            right(699, y + 10, valid ? to_string(i ? f.reliefUnmet : f.baseUnmet) : "-", ivory);
            right(895, y + 10, valid ? to_string(i ? f.reliefHigh : f.baseHigh) : "-", cyan);
        }
        text(49, 385, f.canOrder ? t("Le copie includono gli ordini in corso. Il confronto non impegna fondi né agenti.",
                                     "Both copies include pending orders. The comparison commits no funds or agents.")
                                 : t("Soccorsi non disponibili. Solo la prima scelta è stata simulata.",
                                     "Relief unavailable. Only the first option was simulated."), f.canOrder ? muted : gold);
        text(49, 410, t("Ogni civile conta una volta per giorno nel distretto in cui si trova.",
                         "Each civilian counts once per day in their current district."), muted);
    } else {
        text(49, 282, t("Fine del calendario. Nessun giorno da simulare.",
                         "End of calendar. No days left to simulate."), muted);
    }
    button(49, 455, 220, 30, t("Stato locale", "Local status"), [this] { showRequests = false; }, "rback", 1);
    button(517, 455, 72, 30, "<", [this] { readRequests(requestDist - 1); }, "rprev");
    center(714, 465, t("Distretto ", "District ") + to_string(requestDist + 1) + " / 26");
    button(839, 455, 72, 30, ">", [this] { readRequests(requestDist + 1); }, "rnext");
}

void UI::readWork(int index) {
    workDist = (index + 26) % 26;
    work = world.workSummary(workDist);
    showWorkforce = work.available;
}

void UI::showWorker(int id) {
    const int original = dist;
    openPage(Page::People);
    workOrigin = original;
    dist = workDist;
    subject = id;
    // La lista dei profili è ordinata per indice globale, a gruppi di dodici.
    offset = std::count_if(world.people.begin(), world.people.begin() + id,
                           [this](const auto &p) { return p.district == dist; }) / 12 * 12;
}

void UI::openShifts() {
    shiftIds.clear();
    shiftIndex = 0;
    for (int i = 0; i < int(world.people.size()); ++i) {
        const auto &p = world.people[i];
        if (p.shiftFrom < 0)
            continue;
        // La scheda apre il turno locale se presente, altrimenti il primo dell'isola.
        if (workDist == p.shiftFrom || workDist == p.district)
            shiftIndex = int(shiftIds.size());
        shiftIds.push_back(i);
    }
    showShifts = true;
}

void UI::browseShifts(int delta) {
    const int count = int(shiftIds.size());
    if (count)
        shiftIndex = (shiftIndex + delta + count) % count;
}

// Tre traiettorie comuni alle due tabelle. Cambio lingua e ridisegno
// consultano la copia dei risultati calcolata all'apertura.
void UI::reliefPanel() {
    const auto &p = world.people[shiftIds[shiftIndex]];
    dialog(900, 486, t("CONFRONTO SOCCORSI   /   ", "COMPARE RELIEF   /   ") + p.name +
                     t("      G", "      D") + to_string(world.day + 1) + t(" - G", " - D") +
                     to_string(world.day + relief.days));
    const string labels[] = {t("Nessun nuovo ordine", "No new order"),
                             t("Soccorsi all'origine", "Relief at origin"),
                             t("Soccorsi a destinazione", "Relief at destination")};
    for (int site = 0; site < 2; ++site) {
        const int top = 79 + site * 137;
        const string place = site ? name(p.district) : name(p.shiftFrom);
        const string role = site ? t("Destinazione", "Destination") : t("Origine", "Origin");
        // Riduco la spaziatura per Estanchias Goucho, preservando il nome intero.
        const string gap = width(role + "   /   " + place) > 246 ? " / " : "   /   ";
        text(49, top, role + gap + place, gold);
        right(350, top, t("Costo", "Cost"), muted);
        right(525, top, t("Servizi finali", "Final services"), muted);
        right(660, top, t("Giorni <45", "Days <45"), muted);
        right(795, top, t("Sfollati", "Displaced"), muted);
        right(896, top, t("Altri", "Others"), muted);
        for (int i = 0; i < 3; ++i) {
            const int y = top + 37 + i * 31;
            const auto &b = relief.branches[i];
            rect(49, y - 9, 862, 29, 2);
            text(61, y, labels[i], b.available ? ivory : muted);
            right(350, y, to_string(b.cost), gold);
            if (!b.available) {
                right(896, y, t("Ordine non disponibile", "Order unavailable"), red);
                continue;
            }
            const auto &r = b.sites[site];
            right(525, y, to_string(r.services), green);
            right(660, y, to_string(r.lowDays), ivory);
            right(795, y, to_string(r.displacedLow), cyan);
            right(896, y, to_string(r.othersLow), ivory);
        }
    }
    text(49, 351, t("Sfollati e altri   /   giorni-persona con servizi sotto 45. Gli altri includono le unità.",
                    "Displaced and others   /   person-days with services below 45. Others include units."), cyan);
    text(49, 380, t("Ogni riga segue un solo piano per entrambi i centri. Il costo in crediti si conta una volta.",
                    "Each row follows one plan for both districts. Count the cost in credits only once."), ivory);
    text(49, 409, t("Tre copie della partita conservano gli ordini e i crediti già impegnati.",
                    "Three copies of the game retain existing orders and committed funds."), muted);
    button(49, 455, 220, 30, t("Turni", "Shifts"), [this] { showRelief = false; }, "cback", 1);
    right(911, 464, t("Sola lettura   /   Nessun ordine inviato", "Read only   /   No orders issued"), gold);
}

void UI::shiftsPanel() {
    if (showRelief) {
        reliefPanel();
        return;
    }
    dialog(900, 486, t("TURNI DI ASSISTENZA    /    Giorno ", "RELIEF SHIFTS    /    Day ") + to_string(world.day));
    text(49, 86, t("Turni oggi sull'isola   ", "Shifts today on the island   ") + to_string(shiftIds.size()), gold, 2);
    right(911, 87, t("Da Lavoro locale   /   ", "From Local work   /   ") + name(workDist), muted);
    if (!shiftIds.empty()) {
        const auto &p = world.people[shiftIds[shiftIndex]];
        auto place = [&](int x, int d, bool arrival) {
            const auto stats = world.workSummary(d);
            rect(x, 121, 302, 209, 2);
            text(x + 12, 134, arrival ? t("DESTINAZIONE", "DESTINATION") : t("PROVENIENZA", "SENDING DISTRICT"), muted);
            copy(x + 12, 160, 278, 70, views[d]);
            text(x + 12, 243, name(d), ivory, 2);
            text(x + 12, 278, t("Attivi nella salute", "Active in health"), muted);
            right(x + 289, 278, to_string(stats.active[1]), ivory);
            text(x + 12, 303, t("Personale in turno", "Staff transfer"), muted);
            right(x + 289, 303, arrival ? "+1" : "-1", arrival ? green : gold);
        };
        place(49, p.shiftFrom, false);
        place(609, p.district, true);
        center(480, 151, p.name, ivory, 2);
        center(480, 178, p.role, cyan);
        center(480, 205, "------->", green, 2);
        center(480, 243, ci::activityName(p.activityId, en), gold);
        center(480, 278, t("Turni personali", "Lifetime shifts"), muted);
        center(480, 302, to_string(p.shiftCount), ivory, 2);
    } else {
        rect(49, 121, 862, 209, 2);
        center(480, 212, t("Nessun turno di assistenza oggi.", "No relief shifts today."), ivory, 2);
    }
    text(49, 349, t("Un turno dura un giorno. Seguono due giorni senza altri turni di assistenza.",
                    "Each shift lasts one day. The next two days are free of relief shifts."), gold);
    text(49, 377, t("Gli attivi sono contati dopo gli spostamenti. Chi parte contribuisce solo a destinazione.",
                    "Counts follow all movements. Workers contribute only at their destination."), ivory);
    text(49, 405, t("Il contributo ai servizi è limitato a quattro punti per centro.",
                    "The services contribution is capped at four points per district."), muted);
    button(49, 455, 220, 30, t("Lavoro locale", "Local work"), [this] { showShifts = false; }, "sback", 1);
    if (!shiftIds.empty()) {
        if (world.day < 1000000)
            button(282, 455, 220, 30, t("Confronto soccorsi", "Compare relief"), [this] {
                relief = world.shiftOutlook(shiftIds[shiftIndex]);
                showRelief = relief.available;
            }, "compare", 2);
        else
            center(392, 464, t("Fine calendario", "Calendar ended"), muted);
    }
    if (shiftIds.size() > 1) {
        button(517, 455, 72, 30, "<", [this] { browseShifts(-1); }, "sprev");
        center(714, 464, t("Turno ", "Shift ") + to_string(shiftIndex + 1) + " / " + to_string(shiftIds.size()), ivory);
        button(839, 455, 72, 30, ">", [this] { browseShifts(1); }, "snext");
    }
}

void UI::workforcePanel() {
    if (showShifts) {
        shiftsPanel();
        return;
    }
    dialog(900, 486, t("LAVORO LOCALE   /   ", "LOCAL WORK   /   ") + name(workDist) +
                     t("      Giorno ", "      Day ") + to_string(world.day));
    copy(49, 80, 278, 70, views[workDist]);
    rect(341, 80, 570, 70, 2);
    text(354, 92, t("Popolazione", "Population"), muted);
    right(590, 92, to_string(work.population), ivory, 2);
    text(628, 92, t("Sfollati", "Displaced"), muted);
    right(896, 92, to_string(work.displaced), gold, 2);
    text(354, 121, t("Il conteggio segue gli spostamenti di oggi.", "Counts reflect today's movements."), ivory);
    text(62, 166, t("SETTORE", "SECTOR"), muted);
    right(405, 166, t("PRESENTI", "PRESENT"), muted);
    right(534, 166, t("ATTIVI", "ACTIVE"), muted);
    center(737, 166, t("PRIMO ATTIVO   /   PROFILO", "FIRST ACTIVE   /   PROFILE"), muted);
    const string labels[] = {t("Alimentazione", "Food"), t("Salute", "Health"), t("Informazione", "News"),
                             t("Pattuglie", "Patrols"), t("Ribelli", "Rebels")};
    for (int i = 0; i < 5; ++i) {
        const int y = 188 + 32 * i, id = work.firstActive[i];
        rect(49, y, 862, 30, 2);
        text(62, y + 8, labels[i], ivory);
        right(405, y + 8, to_string(work.present[i]), ivory);
        right(534, y + 8, to_string(work.active[i]), work.active[i] ? green : muted);
        if (id >= 0)
            button(578, y + 1, 318, 28, world.people[id].name + "  >", [this, id] { showWorker(id); },
                   "worker" + to_string(i), 1);
        else
            center(737, y + 8, "-", muted);
    }
    text(49, 354, t("Tra gli attivi sono esclusi gli sfollati, chi resta a casa e chi sciopera.",
                    "Active counts exclude displaced people, those at home and strikers."), muted);
    auto term = [&](int x, const string &label, int value) {
        rect(x, 378, 211, 33, 2);
        text(x + 10, 388, label, ivory);
        right(x + 199, 387, (value > 0 ? "+" : "") + to_string(value), value ? gold : muted, 2);
    };
    term(49, t("Scorte", "Supplies"), work.foodTerm);
    term(266, t("Servizi", "Services"), work.healthTerm);
    term(483, t("Voci", "Rumours"), work.rumorTerm);
    term(700, t("Tensione", "Tension"), work.tensionTerm);
    text(49, 421, t("Termini di calcolo. La variazione finale dipende anche da altri fattori.",
                    "Formula terms. Other factors also affect the final change."), gold);
    button(49, 455, 220, 30, t("Stato locale", "Local status"), [this] { showWorkforce = false; }, "wback", 1);
    if (world.config.shifts)
        button(282, 455, 220, 30, t("Turni", "Shifts"), [this] { openShifts(); }, "shiftslist", 2);
    button(517, 455, 72, 30, "<", [this] { readWork(workDist - 1); }, "wprev");
    center(714, 464, t("Distretto ", "District ") + to_string(workDist + 1) + " / 26", ivory);
    button(839, 455, 72, 30, ">", [this] { readWork(workDist + 1); }, "wnext");
}

void UI::local() {
    if (showBulletin && world.config.bulletin && world.config.sandbox) {
        bulletinPanel();
        return;
    }
    if (showIntel && !world.config.sandbox) {
        intelPanel();
        return;
    }
    if (showWorkforce && work.available) {
        workforcePanel();
        return;
    }
    if (showRequests && world.config.mutual) {
        requestsPanel();
        return;
    }
    if (showContinuity && world.config.sandbox) {
        continuityPanel();
        return;
    }
    dialog(760, 434, t("STATO LOCALE   /   ", "LOCAL STATUS   /   ") + area().name);
    auto d = world.report(dist);
    int units = 0;
    for (auto &p : world.people)
        if (p.district == dist && p.unit)
            units++;
    copy(116, 104, 278, 70, views[dist]);
    int lineN = 0;
    auto item = [&](string label, string value, int c = ivory) {
        int y = 110 + lineN++ * 23;
        text(490, y, label, muted);
        right(834, y, value, c);
    };
    item(t("Abitanti presenti", "Residents present"), to_string(d.population));
    item(t("Unità", "Units"), to_string(units), red);
    item(t("Sfollati", "Displaced"), to_string(d.displaced));
    item(t("Patto civico", "Civic pact"), d.pact ? t("Attivo", "Active") : t("Assente", "None"),
         d.pact ? green : muted);
    auto duration = [&](int n) { return to_string(n) + t(" g", " d"); };
    item(t("Coprifuoco", "Curfew"), duration(d.curfew), d.curfew ? red : muted);
    item(t("Sciopero", "Strike"), duration(d.strike), d.strike ? red : muted);
    item(t("Presidio", "Protection"), duration(d.guard), d.guard ? gold : muted);
    item(t("Soccorsi", "Relief"), duration(d.aid), d.aid ? green : muted);
    item(t("Fonti", "Intel"), pc(d.intel), cyan);
    meter(116, 193, 328, t("Opposizione", "Opposition"), d.support, cyan);
    meter(116, 216, 328, t("Tensione", "Tension"), d.tension, red);
    meter(116, 239, 328, t("Servizi", "Services"), d.services, green);
    meter(116, 262, 328, t("Scorte", "Supplies"), d.supply, gold);
    meter(116, 285, 328, t("Danni", "Damage"), d.damage, red);
    meter(116, 308, 328, t("Voci", "Rumours"), d.rumors, gold);
    text(116, 346, t("COLLEGAMENTI", "LINKS"), muted, 0, 200, 1);
    string links;
    for (int j : d.links)
        links += (links.empty() ? "" : "   /   ") + name(j);
    paragraph(116, 367, 720, links, ivory);
    if (world.config.sandbox && world.day > 1)
        button(302, 334, 171, 27, t("Lavoro locale", "Local work"), [this] { readWork(dist); }, "workforce", 1);
    if (world.config.bulletin && world.config.sandbox)
        button(490, 324, 169, 31, t("Bollettino", "Bulletin"), [this] { showBulletin = true; }, "bulletin", 1);
    // Con entrambe le opzioni, quattro pulsanti sotto i collegamenti.
    const bool four = world.config.bulletin && world.config.mutual;
    if (world.config.mutual)
        button(four ? 117 : 490, four ? 427 : 324, 169, 31, t("Richieste", "Requests"), [this] { readRequests(dist); }, "requests", 2);
    if (!world.config.sandbox)
        button(598, 324, 236, 31, t("Fonti", "Intel"), [this] {
            intelReport = world.reportBounds(dist);
            showIntel = intelReport.available && !intelReport.exact;
        }, "intel", 1);
    if (world.config.sandbox && world.day < 1000000)
        button((world.config.mutual || world.config.bulletin) ? 665 : 598, 324, (world.config.mutual || world.config.bulletin) ? 169 : 236, 31, t("Continuità", "Continuity"), [this] {
            // Un unico esperimento per i 26 centri, senza altri ordini.
            continuity = world.serviceOutlook();
            continuityDist = dist;
            continuityDay = -1;
            showContinuity = !continuity[dist].days.empty();
        }, "continuity", 1);
    button(four ? 298 : 117, 427, four ? 170 : 236, 31, t("Persone", "People"), [this] { openPage(Page::People); }, "localpeople");
    button(four ? 480 : 361, 427, four ? 170 : 236, 31, t("Carta", "Map"), [this] { openPage(Page::Map); });
    button(four ? 662 : 605, 427, four ? 179 : 236, 31, t("Ordini", "Orders"), [this] { openPage(Page::Orders); }, "give", 2);
}

// Una colonna per ogni chiusura futura, senza interpolazioni né estrapolazioni.
// Le cifre sotto il grafico restano leggibili anche senza distinguere i colori.
void UI::continuityPanel() {
    const auto &series = continuity.at(continuityDist);
    const int count = int(series.days.size());
    const auto day = to_string(world.day);
    dialog(930, 488, t("CONTINUITÀ   /   ", "CONTINUITY   /   ") + name(continuityDist));
    int police = 0, garrison = 0;
    for (const auto &p : world.people)
        if (p.district == continuityDist) {
            police += p.roleId == 8;
            garrison += p.roleId == 9;
        }
    text(36, 81, t("Oggi   G", "Today   D") + day, gold, 2);
    text(235, 82, t("Servizi   ", "Services   ") + to_string(world.districts[continuityDist].services), ivory);
    text(428, 82, t("Polizia   ", "Police   ") + to_string(police), ivory);
    text(598, 82, t("Guarnigioni   ", "Garrisons   ") + to_string(garrison), ivory);
    right(920, 82, world.config.coordination ? t("Presidi", "Deployment") : t("Laboratorio", "Sandbox"), cyan);
    rect(34, 104, 892, 26, 1);
    text(44, 112, t("Proiezione   /   Giorni ", "Projection   /   Days ") + to_string(world.day + 1) +
                     " - " + to_string(world.day + count), gold);
    right(914, 112, t("Valori di fine giornata dopo gli spostamenti",
                      "End-of-day values after movement"), ivory);
    rect(34, 136, 892, 197, 2);
    text(44, 146, t("SERVIZI", "SERVICES"), muted, 0);
    for (int n : {100, 80, 60, 40, 20, 0}) {
        right(152, 240 - n, to_string(n), n == 40 ? gold : muted, 0);
        rect(164, 244 - n, 750, 1, n == 40 ? 18 : 5);
    }
    text(44, 200, t("Soglia", "Threshold"), gold, 0);
    text(44, 256, t("Servizi", "Services"), ivory, 0);
    text(44, 276, t("Polizia", "Police"), cyan, 0);
    text(44, 296, t("Guarnigioni", "Garrisons"), green, 0);
    text(44, 316, t("Giorno +", "Day +"), muted, 0);
    for (int i = 0; i < count; ++i) {
        const auto &d = series.days[i];
        const int x = 176 + i * 25;
        if ((i / 5) % 2)
            rect(x - 12, 251, 25, 78, 3);
        if (d.services > 0)
            rect(x - 7, 244 - d.services, 15, d.services, d.services < 40 ? red : cyan);
        rect(x - 7, 244 - d.services, 15, 1, ivory);
        if (d.services < 40)
            frame(x - 11, 252, 23, 15, gold);
        if (!d.police && !d.garrison)
            frame(x - 10, 271, 21, 37, muted);
        center(x, 256, to_string(d.services), ivory, 0);
        center(x, 276, to_string(d.police), cyan, 0);
        center(x, 296, to_string(d.garrison), green, 0);
        center(x, 316, to_string(i + 1), muted, 0);
    }
    for (int x = 164; x < 914; x += 6)
        rect(x, 204, 3, 1, gold);
    auto summary = [&](int x, const string &label, int value) {
        rect(x, 340, 292, 39, 1);
        text(x + 10, 355, label, ivory);
        right(x + 272, 354, to_string(value), gold, 2);
    };
    summary(34, t("Sotto 40", "Below 40"), series.lowDays);
    summary(334, t("Serie più lunga", "Longest run"), series.longest);
    summary(634, t("Entrambi assenti", "Both absent"), series.uncovered);
    if (continuityDay < 0 || continuityDay >= count) {
        text(37, 391, t("Totali in giorni. I riquadri indicano servizi sotto 40 o assenza di polizia e guarnigioni.",
                        "Totals in days. Boxes mark services below 40 or the absence of both police and garrisons."), ivory);
        text(37, 412, t("Osservazione su una copia con gli ordini in corso. Nessun nuovo ordine.",
                        "Observation on a copy with pending orders included. No new orders."), muted);
        text(37, 433, t("Per ingrandire un giorno fai clic sulla colonna o usa le frecce Su e Giù.",
                        "Click a column or use the Up and Down arrows for a large-print view of one day."), cyan, 2);
    } else {
        const auto &d = series.days[continuityDay];
        const int x = 176 + continuityDay * 25;
        // Cornice a contrasto e indicatore triangolare, senza coprire i valori.
        frame(x - 12, 136, 25, 197, ivory);
        for (int i = 0; i < 6; ++i)
            rect(x - 5 + i, 137 + i, 11 - 2 * i, 1, ivory);
        rect(34, 386, 892, 64, 1);
        rect(34, 386, 3, 64, gold);
        const auto delta = continuityDay + 1;
        text(44, 394, t("Giorno ", "Day ") + to_string(world.day + delta), ivory, 3);
        text(44, 425, t("Oggi +", "Today +") + to_string(delta), cyan, 2);
        text(285, 394, t("Servizi", "Services"), ivory, 2);
        right(472, 392, to_string(d.services), gold, 4);
        text(506, 394, t("Polizia", "Police"), ivory, 2);
        right(655, 392, to_string(d.police), gold, 4);
        text(684, 394, t("Guarnigioni", "Garrisons"), ivory, 2);
        right(912, 392, to_string(d.garrison), gold, 4);
        text(285, 425, d.services < 40 ? t("Sotto 40", "Below 40")
                     : d.services > 40 ? t("Sopra 40", "Above 40")
                                       : t("Sulla soglia 40", "At threshold 40"), ivory, 2);
        text(506, 425, d.police && d.garrison ? t("Entrambi presenti", "Both present")
                     : d.police              ? t("Solo polizia", "Police only")
                     : d.garrison            ? t("Solo guarnigioni", "Garrisons only")
                                             : t("Entrambi assenti", "Both absent"), ivory, 2);
        button(265, 457, 190, 34, t("Note   N", "Notes   N"), [this] { continuityDay = -1; }, "cnotes", 1);
    }
    button(35, 457, 218, 34, t("Stato locale", "Local status"), [this] { closeContinuity(); },
           "cback", 1);
    button(480, 457, 99, 34, "<", [this] { browseContinuity(-1); }, "cprev");
    center(702, 470, t("Distretto ", "District ") + to_string(continuityDist + 1) + " / 26");
    button(825, 457, 99, 34, ">", [this] { browseContinuity(1); }, "cnext");
    // I comandi esistenti precedono la tabella nella navigazione con Tab.
    for (int i = 0; i < count; ++i)
        hit({164 + i * 25, 136, 25, 197}, [this, i] { continuityDay = i; }, "cday" + to_string(i));
}

// Il registro è una fotografia della chiusura. Una riga per ospitante,
// senza ricontare l'ospite né cambiare la selezione della carta.
void UI::readHosting() {
    showSupport = showLoad = showHostRelief = false;
    showHosting = world.config.hosting && world.config.sandbox;
    hostDist = dist;
    hostPage = islandGuests = islandRest = 0;
    resting.fill(0);
    for (auto &row : hosts)
        row.clear();
    for (int i = 0; i < int(world.people.size()); ++i) {
        const auto &p = world.people[i];
        if (p.hostPartner >= 0 && p.hostDelta > 0) {
            hosts[p.district].push_back(i);
            ++islandGuests;
        } else if (p.hostRest > 0) {
            ++resting[p.district];
            ++islandRest;
        }
    }
}

void UI::browseHosting(int step) {
    for (int i = 1; i <= 26; ++i) {
        int d = (hostDist + 26 + step * i) % 26;
        if (!hosts[d].empty()) {
            hostDist = d;
            hostPage = 0;
            break;
        }
    }
}

void UI::hostingPanel() {
    const auto &rows = hosts[hostDist];
    int pages = std::max(1, (int(rows.size()) + 5) / 6);
    dialog(900, 486, t("OSPITALITÀ   /   ", "HOSTING   /   ") + name(hostDist) +
                     t("     G", "     D") + to_string(world.day));
    copy(49, 77, 278, 70, views[hostDist]);
    text(344, 82, t("Ospiti qui  ", "Guests here  ") + to_string(rows.size()) +
                  t("     A riposo  ", "     Resting  ") + to_string(resting[hostDist]), gold, 2);
    text(344, 110, t("Ospiti sull'isola  ", "Island guests  ") + to_string(islandGuests) +
                   t("     A riposo  ", "     Resting  ") + to_string(islandRest), cyan);
    text(344, 134, t("Riposo in persone, dopo la fine del soggiorno.", "Rest counts people after a stay."), muted, 0);
    if (islandGuests)
        button(733, 81, 178, 30, t("Più ospiti", "Most guests"), [this] {
            hostDist = 0;
            for (int d = 1; d < 26; ++d)
                if (hosts[d].size() > hosts[hostDist].size())
                    hostDist = d;
            hostPage = 0;
        }, "hostingMax", 2);
    // Le due copie evolvono solo all'apertura. La selezione resta locale
    // al registro fino a quando il giocatore prepara l'ordine.
    if (world.day > 0 && world.day < 1000000)
        button(733, 117, 178, 30, t("Soccorsi", "Relief"), [this] {
            hostRelief = world.hostingOutlook(hostDist);
            showHostRelief = hostRelief.available;
        }, "hostRelief", 1);
    text(62, 165, t("Ospitante", "Host"), muted);
    right(344, 165, t("Bisogno", "Need"), muted);
    text(394, 165, t("Ospite", "Guest"), muted);
    right(678, 165, t("Bisogno", "Need"), muted);
    right(896, 165, t("Giorno del soggiorno", "Day of stay"), muted);
    for (int i = 0; i < 6 && hostPage * 6 + i < int(rows.size()); ++i) {
        const auto &h = world.people[rows[hostPage * 6 + i]];
        const auto &g = world.people[h.hostPartner];
        int y = 194 + i * 31;
        rect(49, y - 7, 862, 28, 2);
        text(62, y, h.name, ivory, 1, 237);
        right(344, y, "+" + to_string(h.hostDelta), gold);
        text(394, y, g.name, ivory, 1, 237);
        right(678, y, to_string(g.hostDelta), green);
        right(896, y, to_string(h.hostDays) + " / 3", cyan);
    }
    if (rows.empty())
        center(480, 268, t("Nessuna coppia attiva qui oggi.", "No active pairs here today."), ivory, 2);
    text(49, 389, t("Una persona per nucleo. Il bisogno cambia ogni giorno prima del mutuo aiuto.",
                    "One guest per household. Need changes daily before mutual aid."), ivory);
    text(49, 416, t("Fino a tre giorni insieme. Poi due giorni di riposo per entrambi.",
                    "Up to three days together. Both rest for two days afterwards."), muted);
    button(49, 455, 157, 30, t("Dossier", "Briefing"), [this] { showHosting = false; }, "hostingBack", 1);
    const bool load = world.config.hostLoad;
    if (load)
        button(218, 455, 112, 30, t("Carico", "Load"), [this] { readLoad(); }, "hostLoadList", 1);
    if (islandGuests) {
        button(load ? 336 : 218, 455, load ? 137 : 196, 30, t("< Centro attivo", "< Active district"), [this] { browseHosting(-1); }, "hostPrev");
        button(load ? 479 : 420, 455, load ? 137 : 196, 30, t("Centro attivo >", "Active district >"), [this] { browseHosting(1); }, "hostNext");
    }
    if (hostPage)
        button(638, 455, 52, 30, "<", [this] { --hostPage; }, "hostUp");
    center(768, 465, t("Pagina ", "Page ") + to_string(hostPage + 1) + " / " + to_string(pages));
    if (hostPage + 1 < pages)
        button(852, 455, 59, 30, ">", [this] { ++hostPage; }, "hostDown");
}

// Persone inizialmente sfollate nel centro. Il denominatore resta fisso
// durante l'intera finestra, anche dopo un rientro o un trasferimento.
void UI::hostReliefPanel() {
    const auto &r = hostRelief;
    dialog(900, 486, t("SOCCORSI   /   ", "RELIEF   /   ") + name(hostDist) +
                     t("     G", "     D") + to_string(world.day));
    copy(49, 77, 278, 70, views[hostDist]);
    text(344, 82, t("Sfollati qui oggi   ", "Displaced here today   ") + to_string(r.members), gold, 2);
    text(344, 109, t("Previsione   G", "Forecast   D") + to_string(world.day + 1) +
                  t(" - G", " - D") + to_string(world.day + r.days), cyan);
    button(49, 455, 193, 30, t("Ospitalità", "Hosting"),
           [this] { showHostRelief = false; }, "hostReliefBack", 1);
    if (!r.members) {
        center(480, 236, t("Nessuno sfollato oggi in questo distretto.", "No displaced people here today."), ivory, 2);
        center(480, 274, t("Torna a Ospitalità e scegli un altro centro.",
                           "Return to Hosting and choose another district."), muted);
        return;
    }
    button(252, 455, 193, 30, t("Rientri", "Returns"), [this] {
        returnIndex = 0;
        showReturns = true;
    }, "returns", 1);
    const int total = r.members * r.days;
    right(893, 109, to_string(total) + t(" giornate-persona", " person-days"), cyan);
    text(344, 134, t("Il gruppo comprende anche chi non ha un ospitante.",
                     "The group includes people without hosts."), muted, 0);
    text(63, 165, t("Indicatore", "Measure"), muted);
    right(454, 165, t("Unità", "Unit"), muted);
    right(684, 165, t("Nessun nuovo ordine", "No new order"), ivory);
    right(890, 165, t("Soccorsi", "Relief"), ivory);
    const string labels[] = {t("Bisogno medio", "Mean need"), t("Bisogno oltre 68", "Need above 68"),
        t("Ospitalità", "Hosted"), t("Rientri", "Returned"), t("Sfollati alla fine", "Displaced at end"),
        t("Costo", "Cost")};
    const string units[] = {t("punti", "points"), t("giornate-persona", "person-days"),
        t("giornate-persona", "person-days"), t("persone", "people"), t("persone", "people"),
        t("crediti", "credits")};
    for (int i = 0; i < 6; ++i) {
        const int y = 193 + 29 * i;
        rect(49, y - 6, 862, 26, 2);
        text(63, y, labels[i], ivory);
        right(454, y, units[i], muted);
    }
    for (int i = 0; i < 2; ++i) {
        const auto &b = r.branches[i];
        // Arrotondamento al decimo, senza conversioni dipendenti dal locale.
        const int mean = (10 * b.needSum + total / 2) / total;
        string values[] = {to_string(mean / 10) + t(",", ".") + to_string(mean % 10),
            to_string(b.highNeedDays), to_string(b.hostedDays), to_string(b.returned),
            to_string(b.finalDisplaced), to_string(b.cost)};
        for (int j = 0; j < 6; ++j)
            right(i ? 890 : 684, 193 + 29 * j, b.available || j == 5 ? values[j] : "-",
                  j == 5 ? gold : i ? cyan : ivory);
    }
    text(49, 364, t("Seguiamo le stesse persone ovunque. Ogni rientro conta una volta per persona, anche se riparte.",
                    "We track the same people everywhere. A return counts once per person, even if they leave again."),
         muted, 1, 862);
    const auto offer = world.offer(2, 3, hostDist);
    if (!r.branches[1].available) {
        text(49, 400, t("Soccorsi non disponibili   /   ", "Relief unavailable   /   ") + offer.reason, red, 1, 862);
        return;
    }
    text(49, 394, world.agents[2].name + "    /    " + to_string(offer.days) +
                  t(" giorni     Rischio di insuccesso   ", " days     Risk of failure   ") + pc(offer.risk), gold);
    text(49, 420, t("Le missioni in corso proseguono. Solo la conferma in Ordini impegna agente e crediti.",
                    "Pending missions continue. Only confirmation in Orders commits the agent and credits."), muted);
    button(610, 455, 301, 30, t("Prepara soccorsi", "Prepare relief"), [this] {
        agent = 2;
        action = 3;
        dist = hostDist;
        openPage(Page::Orders);
    }, "hostOrder", 2);
}

// Un cambio di distretto durante lo stesso episodio non è un nuovo sfollamento.
// Gli eventi sono confronti fra chiusure, anche al limite del calendario.
static int changeOfStatus(const ci::HostingPath &p, int day) {
    if (!day)
        return 0;
    const auto &a = p.days[day - 1], &b = p.days[day];
    if (a.displaced != b.displaced)
        return b.displaced ? 2 : 1;
    return b.displaced && a.district != b.district ? 3 : 0;
}

void UI::browseReturns(int step, int event) {
    // Solo una lettura dei dati già proiettati. Includiamo anche il membro
    // iniziale alla fine del giro, se è l'unico a soddisfare la ricerca.
    const int count = hostRelief.members;
    for (int i = 1; i <= count; ++i) {
        const int next = (returnIndex + i * step + count) % count;
        if (!event) {
            until = 0;
            returnIndex = next;
            return;
        }
        for (const auto &b : hostRelief.branches)
            if (b.available)
                for (int day = 1; day <= hostRelief.days; ++day)
                    if (changeOfStatus(b.paths[next], day) == event) {
                        if (next == returnIndex)
                            tell(event == 1 ? t("Solo questa persona rientra.", "Only this person returns.")
                                            : t("Solo questa persona riparte.", "Only this person leaves again."));
                        else
                            until = 0;
                        returnIndex = next;
                        return;
                    }
    }
    tell(event == 1 ? t("Nessun rientro previsto.", "No returns forecast.")
                    : t("Nessun nuovo sfollamento previsto.", "No new displacement forecast."));
}

void UI::returnsPanel() {
    const auto &r = hostRelief;
    const int id = r.branches[0].paths[returnIndex].person;
    dialog(900, 486, t("RIENTRI   /   ", "RETURNS   /   ") + name(hostDist) +
                     t("     G", "     D") + to_string(world.day));
    text(50, 80, world.people[id].name + "    /    ID " + to_string(id), gold, 2);
    right(910, 80, t("Persona   ", "Person   ") + to_string(returnIndex + 1) +
          " / " + to_string(r.members), ivory, 2);
    text(53, 134, t("Giorno", "Day"), muted);
    for (int day = 0; day <= r.days; ++day) {
        const int y = 161 + day * 26;
        rect(49, y - 6, 862, 24, 2);
        text(54, y, to_string(world.day + day), day == 0 ? gold : day == r.days ? cyan : ivory);
    }
    for (int i = 0; i < 2; ++i) {
        const auto &branch = r.branches[i];
        const int x = 132 + 394 * i;
        rect(x - 7, 103, 388, 24, i ? 25 : 4);
        center(x + 187, 109, i ? t("Soccorsi", "Relief") : t("Nessun nuovo ordine", "No new order"),
               i ? 30 : ivory, 2);
        if (!branch.available) {
            center(x + 186, 249, t("Soccorsi non disponibili", "Relief unavailable"), red);
            continue;
        }
        const auto &p = branch.paths[returnIndex];
        text(x, 134, t("Centro", "District"), muted);
        right(x + 204, 134, t("Bisogno", "Need"), muted);
        text(x + 223, 134, t("Stato o evento", "Status or event"), muted);
        bool returned = false;
        for (int day = 0; day <= r.days; ++day) {
            const auto &d = p.days[day];
            const int y = 161 + day * 26, event = changeOfStatus(p, day);
            string state = d.displaced ? t("Sfollato", "Displaced") : t("Non sfollato", "Not displaced");
            if (event == 1) {
                state = returned ? t("Rientro", "Return") : t("Primo rientro", "First return");
                returned = true;
            } else if (event == 2)
                state = t("Nuovo sfollamento", "Displaced again");
            else if (event == 3)
                state = t("Trasferimento", "Transfer");
            text(x, y, name(d.district), ivory, 1, 150);
            right(x + 204, y, to_string(d.need), d.need > 68 ? gold : ivory);
            text(x + 223, y, state, event == 1 ? green : event == 2 ? red : event == 3 ? gold : muted);
            if (d.hosted)
                right(x + 375, y, "*", cyan);
        }
        const auto &end = p.days[r.days];
        text(x, 378, end.displaced ? t("Alla fine sfollato", "Displaced at end")
                                   : t("Alla fine non sfollato", "Not displaced at end"), end.displaced ? gold : green);
    }
    text(50, 403, t("Prima riga oggi. Poi una chiusura al giorno.   * Ospite   /   Trasferimento tra rifugi.",
                    "First row today, then one daily close.   * Hosted   /   Transfer between shelters."), ivory);
    text(50, 425, t("Su e Giù cercano nei due scenari. Le differenze non provano un rapporto di causa.",
                    "Up and Down search both scenarios. Differences do not establish cause."), muted);
    button(49, 455, 156, 30, t("Soccorsi", "Relief"), [this] { showReturns = false; until = 0; }, "returnsBack", 1);
    button(215, 455, 128, 30, t("< Persona", "< Person"), [this] { browseReturns(-1); }, "returnPrev");
    button(349, 455, 128, 30, t("Persona >", "Person >"), [this] { browseReturns(1); }, "returnNext");
    button(487, 455, 192, 30, t("Cerca rientro", "Find return"), [this] { browseReturns(1, 1); }, "findReturn", 1);
    button(685, 455, 226, 30, t("Cerca sfollamento", "Find displacement"),
           [this] { browseReturns(1, 2); }, "findDeparture", 1);
}

// Un record per nucleo. Il capofila dà solo l'identità della famiglia.
// La disponibilità dipende da tutti i membri e la sede è il domicilio.
void UI::readLoad() {
    showLoad = world.config.hostLoad && showHosting;
    loadDist = hostDist;
    loadPage = 0;
    choices = {};
    for (auto &row : families)
        row.clear();
    for (int id = 0; id < int(world.people.size()); ++id) {
        const auto &p = world.people[id];
        if (p.household == id) {
            families[p.home].push_back(id);
            ++choices[p.home][p.hostChoice];
        }
    }
}

static constexpr int familiesPerPage = 7;

void UI::browseLoad(int districtStep, int pageStep) {
    // Si possono ispezionare anche i centri senza coppie attive.
    if (districtStep) {
        loadDist = (loadDist + 26 + districtStep) % 26;
        loadPage = 0;
    }
    const int last = std::max(0, (int(families[loadDist].size()) - 1) / familiesPerPage);
    loadPage = clamp(loadPage + pageStep, 0, last);
}

void UI::loadPanel() {
    const auto &rows = families[loadDist];
    const auto &n = choices[loadDist];
    const int pages = std::max(1, (int(rows.size()) + familiesPerPage - 1) / familiesPerPage);
    dialog(900, 486, t("CARICO   /   ", "LOAD   /   ") + name(loadDist) +
                     t("     G", "     D") + to_string(world.day));
    copy(49, 77, 278, 70, views[loadDist]);
    text(344, 81, t("Nuclei   ", "Households   ") + to_string(rows.size()) +
                  t("     Blocchi   ", "     Blocked   ") + to_string(n[2]), gold, 2);
    text(344, 108, t("Ospitano  ", "Hosting  ") + to_string(n[1]) +
                   t("     Idonei senza ospite  ", "     Eligible without guest  ") + to_string(n[3]), ivory);
    text(344, 131, t("Nessun idoneo  ", "None eligible  ") + to_string(n[4]) +
                   t("     Da valutare  ", "     Pending  ") + to_string(n[0]), muted);
    button(735, 81, 176, 30, t("Più blocchi", "Most blocked"), [this] {
        // Il primo indice vince anche in caso di parità a zero.
        loadDist = 0;
        for (int d = 1; d < 26; ++d)
            if (choices[d][2] > choices[loadDist][2])
                loadDist = d;
        loadPage = 0;
    }, "hostLoadMax", 2);
    if (world.day > 0 && world.day < 1000000)
        button(735, 117, 176, 30, t("Sostegno", "Support"), [this] {
            support = world.loadOutlook(loadDist);
            supportDay = 0;
            showSupport = support.available;
        }, "support", 1);
    text(62, 163, "ID", muted);
    text(126, 163, t("Capofila", "Household lead"), muted);
    text(341, 163, t("Esito di oggi", "Today's outcome"), muted);
    text(660, 163, t("Carico per domani", "Load for tomorrow"), muted);
    const string labels[] = {t("Da valutare", "Pending"), t("Ospita", "Hosting"),
        t("Offerta bloccata dal carico", "Offer blocked by load"),
        t("Idoneo senza ospite", "Eligible without guest"), t("Nessun membro idoneo", "No eligible member")};
    const int colors[] = {muted, green, gold, cyan, ivory};
    for (int i = 0; i < familiesPerPage && i + loadPage * familiesPerPage < int(rows.size()); ++i) {
        const int id = rows[i + loadPage * familiesPerPage], y = 188 + 26 * i;
        const auto &p = world.people[id];
        rect(49, y - 6, 862, 24, 2);
        text(62, y, to_string(id), muted);
        text(126, y, p.name, ivory, 1, 202);
        text(341, y, labels[p.hostChoice], colors[p.hostChoice]);
        for (int j = 0; j < 10; ++j)
            rect(660 + j * 16, y + 1, 14, 9, j >= p.hostLoad ? 5 : j < 3 ? 29 : gold);
        right(897, y, to_string(p.hostLoad) + " / 10", p.hostLoad >= 4 ? gold : ivory);
    }
    if (rows.empty())
        center(480, 267, t("Nessun nucleo con domicilio qui.", "No household lives here."), ivory, 2);
    text(49, 380, t("Il carico di ieri decide le nuove offerte di oggi. Da 4 sono bloccate. I rinnovi restano possibili.",
                    "Yesterday's load governs today's new offers. At 4 or more they are blocked. Stays can continue."), ivory);
    text(49, 402, t("Ipotesi di gioco. Ogni giorno con ospite +2, senza ospite -1. Il riposo personale è separato.",
                    "Game assumption. Each day with a guest adds 2, without a guest removes 1. Personal rest is separate."), muted);
    text(49, 424, t("Conta ogni membro idoneo del nucleo. Senza richieste residue il posto resta libero.",
                    "Any eligible member can host. When no requests remain, the place stays free."), muted);
    button(49, 455, 157, 30, t("Ospitalità", "Hosting"), [this] { showLoad = false; }, "hostLoadBack", 1);
    button(218, 455, 196, 30, t("< Centro", "< District"), [this] { browseLoad(-1, 0); }, "hostLoadPrev");
    button(420, 455, 196, 30, t("Centro >", "District >"), [this] { browseLoad(1, 0); }, "hostLoadNext");
    if (loadPage)
        button(638, 455, 52, 30, "<", [this] { browseLoad(0, -1); }, "hostLoadUp");
    center(768, 465, t("Pagina ", "Page ") + to_string(loadPage + 1) + " / " + to_string(pages));
    if (loadPage + 1 < pages)
        button(852, 455, 59, 30, ">", [this] { browseLoad(0, 1); }, "hostLoadDown");
}

// Le frecce scorrono solo le chiusure. Da Totali si raggiungono
// direttamente la prima sera (destra) e l'ultima (sinistra).
void UI::browseSupport(int step) {
    if (support.days <= 0)
        return;
    if (!supportDay)
        supportDay = step > 0 ? 1 : support.days;
    else
        supportDay = 1 + (supportDay - 1 + step + support.days) % support.days;
}

void UI::prepareSupport() {
    if (!support.branches[1].available)
        return;
    supportOrigin = dist;
    supportAgent = agent;
    supportAction = action;
    dist = loadDist;
    agent = 2;
    action = 3;
    openPage(Page::Orders);
    orderFromSupport = true;
}

// Oggi resta una colonna a parte. Le somme contano nuclei e persone
// a ogni chiusura, anche quando si spostano, e non individui distinti.
void UI::supportPanel() {
    const auto &r = support;
    const auto &plan = r.branches[1];
    const auto quote = world.offer(2, 3, loadDist);
    const auto date = [&](int offset) { return t("G", "D") + to_string(world.day + offset); };
    dialog(900, 486, t("SOSTEGNO   /   ", "SUPPORT   /   ") + name(loadDist) + "     " + date(0));
    copy(49, 77, 278, 70, views[loadDist]);
    text(345, 81, supportDay ? t("Sera   ", "Evening   ") + date(supportDay)
                             : t("Totali   ", "Totals   ") + date(1) + " - " + date(r.days), gold, 2);
    text(345, 107, t("Le missioni in corso proseguono in entrambe le alternative.",
                     "Ongoing missions continue under both plans."), ivory);
    text(345, 130, t("Ogni sera si contano gli sfollati presenti nel centro.",
                     "The displaced population is counted afresh each evening."), muted);
    text(61, 161, t("Indicatore", "Measure"), muted);
    right(444, 161, t("Oggi", "Today"), muted);
    right(695, 161, t("Nessun nuovo ordine", "No new order"), ivory);
    right(897, 161, t("Soccorsi", "Relief"), cyan);
    const string labels[] = {t("Nuclei residenti", "Resident households"), t("Carico totale", "Total load"),
        t("Nuclei che ospitano", "Households hosting"), t("Offerte bloccate", "Blocked offers"),
        t("Nuclei idonei liberi", "Eligible households free"),
        t("Sfollati presenti", "Displaced people present"), t("Sfollati senza ospitante", "Displaced without host"),
        t("Bisogno di tutti gli sfollati", "Need of all displaced people")};
    // Le stesse otto grandezze nelle viste giornaliera e cumulativa.
    using D = ci::LoadDay;
    const int D::*fields[] = {&D::households, &D::load, &D::active, &D::blocked, &D::free,
                              &D::displaced, &D::unmet, &D::need};
    for (int i = 0; i < 8; ++i) {
        const int y = 184 + 23 * i + (i >= 5 ? 5 : 0);
        rect(49, y - 5, 862, 21, i >= 5 ? 4 : 2);
        text(61, y, labels[i], i == 3 || i == 6 ? gold : ivory);
        right(444, y, to_string(r.branches[0].days[0].*fields[i]), muted);
        for (int branch = 0; branch < 2; ++branch) {
            const auto &b = r.branches[branch];
            int value = 0;
            if (b.available)
                for (int j = 1; j <= r.days; ++j)
                    if (!supportDay || supportDay == j)
                        value += b.days[j].*fields[i];
            right(branch ? 897 : 695, y, b.available ? to_string(value) : "-", branch ? cyan : ivory);
        }
    }
    text(49, 378, supportDay
         ? t("I blocchi riguardano i nuclei. Gli sfollati senza ospitante si contano a parte.",
             "Blocked offers count households. People without hosts are counted separately.")
         : t("Solo sere future. Due sere di blocco contano 2. Ogni sfollato presente conta una volta per sera.",
             "Future evenings only. Blocks count household-days. People without hosts count person-days."), muted);
    const string cost = to_string(plan.cost) + t(" crediti", " credits");
    if (plan.available) {
        text(49, 402, world.agents[2].name + "    /    " + cost + "    /    " + to_string(quote.days) +
             t(" giorni    /    Rischio di insuccesso  ", " days    /    Risk of failure  ") + pc(quote.risk), gold);
        text(49, 425, t("Solo la conferma in Ordini impegna agente e crediti.",
                        "Only confirmation in Orders commits the agent and credits."), ivory);
        button(630, 455, 281, 30, t("Prepara soccorsi", "Prepare relief"),
               [this] { prepareSupport(); }, "supportOrder", 2);
    } else {
        text(49, 402, t("Soccorsi non disponibili   /   ", "Relief unavailable   /   ") + cost, red);
        text(49, 425, quote.reason, ivory, 1, 862);
    }
    button(49, 455, 149, 30, t("Carico", "Load"), [this] { showSupport = false; }, "supportBack", 1);
    button(210, 455, 126, 30, t("< Sera", "< Evening"), [this] { browseSupport(-1); }, "supportPrev");
    button(342, 455, 132, 30, t("Totali", "Totals"), [this] { supportDay = 0; }, "supportTotals", !supportDay);
    button(480, 455, 126, 30, t("Sera >", "Evening >"), [this] { browseSupport(1); }, "supportNext");
}

// Il conteggio dei patti precede la seduta. Entrambe le previsioni restano
// disponibili senza eseguire di nuovo le missioni a ogni ridisegno.
void UI::councilsPanel() {
    const auto &c = councils;
    dialog(900, 486, t("CONSIGLI   /   G", "COUNCILS   /   D") + to_string(world.day) +
           t("  >  G", "  >  D") + to_string(c.day));
    copy(49, 80, 278, 70, views[c.district]);
    text(348, 83, name(c.district), gold, 2);
    text(348, 109, c.joined ? t("Adesione spontanea", "Voluntary accession") :
         t("Nessuna adesione", "No accession"), c.joined ? green : ivory, 2);
    text(348, 136, t("Fiducia prima e dopo la seduta   ", "Trust before and after the meeting   ") +
         to_string(c.trustBefore) + "  >  " + to_string(c.trustAfter), cyan);
    text(49, 177, t("REQUISITI ALLA SEDUTA", "MEETING REQUIREMENTS"), gold);
    text(485, 177, t("PATTI NELL'INTERVALLO", "PACTS OVER THE PERIOD"), gold);
    auto rule = [&](int y, const string &label, string value, bool ok) {
        rect(49, y, 424, 42, 2);
        text(62, y + 14, label, ivory);
        right(390, y + 14, value, cyan);
        right(460, y + 14, ok ? t("Sì", "Yes") : "No", ok ? green : red);
    };
    rule(200, t("Patto assente", "No existing pact"), "", !c.pact);
    rule(248, t("Consenso civile >=62%", "Civil support >=62%"), pc(c.support), c.support >= 62);
    rule(296, t("Servizi >28", "Services >28"), to_string(c.services), c.services > 28);
    rule(344, t("Tensione <72", "Tension <72"), to_string(c.tension), c.tension < 72);
    auto count = [&](int i, const string &label, int n) {
        int y = 200 + 27 * i;
        rect(485, y, 424, 24, 2);
        text(498, y + 6, label, ivory);
        right(896, y + 6, to_string(n), i < 4 ? muted : cyan);
    };
    count(0, t("Oggi", "Today"), c.initialPacts);
    count(1, t("Missioni   /   acquisiti", "Missions   /   gained"), c.missionGains);
    count(2, t("Missioni   /   persi", "Missions   /   lost"), c.missionLosses);
    count(3, t("Revoche locali", "Local revocations"), c.revoked);
    count(4, t("Alla verifica nazionale", "At national decision"), c.decisionPacts);
    count(5, t("Adesione alla seduta", "Accession at meeting"), c.joined);
    count(6, t("A fine giornata", "End of day"), c.finalPacts);
    text(49, 405, t("Servono tutti e quattro i requisiti. Il governo conta i patti prima della seduta.",
                    "All four conditions are required. The government counts pacts before the meeting."), ivory);
    text(49, 427, t("Copia con missioni in corso, senza nuovi ordini.", "Copy with pending missions and no new orders."), muted);
    button(49, 455, 180, 30, t("Governo", "Government"), [this] { showCouncils = false; }, "councilsBack", 1);
    if (world.config.review)
        button(241, 455, 172, 30, t("Rinvio", "Review"), [this] {
            reviews.clear();
            // Ordine di scadenza, poi ordine dei centri. A parità di data
            // il cambio di lingua non modifica la pagina selezionata.
            for (int n = 1; n <= 3; ++n)
                for (int i = 0; i < int(world.districts.size()); ++i)
                    if (world.districts[i].reviewDays == n)
                        reviews.push_back(i);
            reviewPage = 0;
            showReview = true;
        }, "reviewList", 2);
    right(909, 464, t("Governo mostra domani, Consigli la prossima seduta.",
                      "Government shows tomorrow, Councils the next meeting."), cyan);
}

// Il registro superiore è lo stato di oggi. I contatori in basso
// appartengono alla copia che raggiunge la prossima seduta.
void UI::reviewPanel() {
    const auto &c = councils;
    dialog(900, 486, t("RINVIO   /   G", "REVIEW   /   D") + to_string(world.day));
    text(49, 80, t("PATTI IN ESAME OGGI   /   ", "PACTS UNDER REVIEW TODAY   /   ") +
         to_string(reviews.size()), gold, 2);
    right(909, 82, t("Il patto resta valido durante il rinvio.", "A pact remains in force during review."), ivory);
    text(62, 111, t("Centro", "District"), muted);
    text(274, 111, t("Riesame", "Due"), muted);
    right(472, 111, t("Tensione", "Tension"), muted);
    right(595, 111, t("Consenso", "Support"), muted);
    text(630, 111, t("Cause attuali", "Current causes"), muted);
    if (reviews.empty())
        text(62, 151, t("Nessun patto in esame.", "No pact is under review."), ivory);
    for (int j = 0; j < 5; ++j) {
        int n = reviewPage * 5 + j;
        if (n >= int(reviews.size()))
            break;
        const int i = reviews[n], y = 131 + 28 * j;
        const auto &d = world.districts[i];
        const bool tense = d.tension > 82, low = d.support < 24;
        rect(49, y, 860, 25, 2);
        text(62, y + 7, name(i), ivory);
        text(274, y + 7, t("G", "D") + to_string(world.day + d.reviewDays), cyan);
        right(472, y + 7, to_string(d.tension), tense ? gold : ivory);
        right(595, y + 7, pc(d.support), low ? gold : ivory);
        text(630, y + 7, tense && low ? t("Entrambe", "Both") : tense ? t("Tensione alta", "High tension") :
             low ? t("Consenso basso", "Low support") : t("Nessuna", "None"), tense || low ? gold : green);
    }
    text(49, 279, t("Al terzo giorno basta tensione >82 o consenso <24% per la revoca.",
                    "On the third day, tension >82 or support <24% is enough for revocation."), ivory);
    text(49, 300, t("Una missione può sciogliere subito il patto. Senza cause al riesame, il patto è confermato.",
                    "A mission can end a pact immediately. If neither cause remains at review, the pact stands."), muted);
    text(49, 334, t("PREVISIONE FINO ALLA SEDUTA   /   G", "FORECAST THROUGH MEETING   /   D") +
         to_string(c.day) + "   /   " + name(c.district), gold);
    auto count = [&](int i, const string &label, int n) {
        int x = 49 + i * 217;
        rect(x, 355, 209, 46, 2);
        text(x + 10, 362, label, muted);
        text(x + 10, 381, to_string(n), cyan, 2);
    };
    count(0, t("Nuovi rinvii", "New reviews"), c.opened);
    count(1, t("Conferme", "Pacts upheld"), c.upheld);
    count(2, t("Revoche locali", "Local revocations"), c.revoked);
    count(3, t("In esame alla fine", "Pending at end"), c.pending);
    text(49, 418, t("Le prime tre colonne coprono tutto il periodo. La quarta mostra la chiusura della seduta.",
                    "The first three columns cover the whole period. The last shows the end of the meeting day."), muted);
    button(49, 455, 180, 30, t("Consigli", "Councils"), [this] { showReview = false; }, "reviewBack", 1);
    // Un rinvio già aperto non consente di ricostruire la regola
    // alternativa partendo da oggi. Restano consultabili tutte le scadenze.
    if (!reviews.empty()) {
        text(247, 456, t("Durata non disponibile", "Duration unavailable"), gold, 0);
        text(247, 471, t("Attendi la fine dei riesami.", "Wait for all reviews to end."), ivory, 0);
    } else if (world.day < 1000000 && world.config.review && world.config.sandbox) {
        button(241, 455, 172, 30, t("Durata", "Duration"), [this] {
            duration = world.reviewOutlook();
            showDuration = duration.available;
        }, "duration", 2);
    }
    if (reviews.size() > 5) {
        if (reviewPage)
            button(495, 455, 149, 30, t("< Precedente", "< Previous"), [this] { --reviewPage; }, "reviewPrev");
        center(700, 466, to_string(reviewPage + 1) + " / " + to_string((reviews.size() + 4) / 5), ivory);
        if ((reviewPage + 1) * 5 < int(reviews.size()))
            button(757, 455, 152, 30, t("Successiva >", "Next >"), [this] { ++reviewPage; }, "reviewNext");
    }
}

// Solo lettura. Le due copie partono dalla stessa chiusura. I valori
// memorizzati non vengono ricalcolati al cambio di lingua.
void UI::durationPanel() {
    const auto &a = duration.branches[0], &b = duration.branches[1];
    const auto day = [&](int n) { return t("G", "D") + to_string(n); };
    dialog(900, 486, t("DURATA   /   ", "DURATION   /   ") + day(world.day + 1) + "  >  " +
           day(world.day + duration.days));
    text(49, 80, t("Due copie da ", "Two copies from ") + day(world.day) +
         t(" con le stesse missioni in corso, senza nuovi ordini.", " with the same pending missions and no new orders."), ivory);
    rect(49, 107, 860, 28, 1);
    text(62, 116, t("INTERO PERIODO", "WHOLE PERIOD"), gold);
    right(547, 116, t("Revoca immediata", "Immediate revocation"), ivory);
    right(710, 116, t("Rinvio", "Review"), cyan);
    right(896, 116, t("Differenza", "Difference"), gold);
    auto row = [&](int y, const string &label, int x, int z) {
        rect(49, y, 860, 21, 2);
        text(62, y + 6, label, ivory);
        right(547, y + 6, to_string(x), ivory);
        right(710, y + 6, to_string(z), cyan);
        right(896, y + 6, (z > x ? "+" : "") + to_string(z - x), x == z ? muted : gold);
    };
    row(138, t("Giornate di patto", "Pact-days"), a.pactDays, b.pactDays);
    row(162, t("   di cui in attesa", "   of which under review"), a.waitingDays, b.waitingDays);
    row(186, t("Rinvii aperti", "Reviews opened"), a.opened, b.opened);
    row(210, t("Patti confermati", "Pacts upheld"), a.upheld, b.upheld);
    row(234, t("Revoche locali", "Local revocations"), a.revoked, b.revoked);
    row(258, t("Passaggi di governo", "Changes of government"), a.transitions, b.transitions);
    row(282, t("Sere con governo civile", "Evenings under civilian rule"), a.civilianDays, b.civilianDays);
    text(62, 314, t("ULTIMA CHIUSURA   /   ", "FINAL EVENING   /   ") + day(world.day + duration.days), gold);
    row(333, t("Patti attivi", "Active pacts"), a.pacts, b.pacts);
    row(357, t("   di cui in esame", "   of which under review"), a.pending, b.pending);
    row(381, t("Fiducia", "Trust"), a.trust, b.trust);
    text(49, 420, t("Ogni sera conta una giornata per patto attivo, anche in attesa. Le revoche escludono le missioni.",
                    "Each active pact counts once per evening, including those under review. Revocations exclude missions."), ivory);
    button(49, 455, 180, 30, t("Rinvio", "Review"), [this] { showDuration = false; }, "durationBack", 1);
    right(909, 464, t("Differenza   /   Rinvio meno revoca immediata",
                      "Difference   /   Review minus immediate revocation"), cyan);
}

// Il disegno dipende solo dal rapporto pubblico. A parità di stime e di
// qualità delle fonti non deve cambiare nemmeno un pixel dei sei grafici.
void UI::intelPanel() {
    dialog(900, 486, t("FONTI   /   ", "INTEL   /   ") + name(dist) +
           t("      Giorno ", "      Day ") + to_string(world.day));
    copy(49, 78, 278, 70, views[dist]);
    text(348, 81, t("Qualità delle fonti   ", "Intel quality   ") + pc(intelReport.intel), gold, 2);
    text(348, 108, t("La tacca segna la stima del rapporto.",
                     "The marker shows the reported estimate."), ivory);
    text(348, 131, t("Il tratteggio indica la fascia, estremi inclusi.",
                     "Hatching marks the range, including both endpoints."), cyan);
    rect(49, 164, 860, 26, 1);
    text(61, 172, t("Indicatore", "Indicator"), muted);
    right(263, 172, t("Stima", "Estimate"), gold);
    center(361, 172, t("Fascia", "Range"), cyan);
    constexpr int start = 471, step = 4;
    for (int n = 0; n <= 100; n += 25)
        center(start + n * step, 172, to_string(n), muted);
    const string labels[] = {t("Opposizione", "Opposition"), t("Tensione", "Tension"),
                             t("Servizi", "Services"), t("Scorte", "Supplies"),
                             t("Danni", "Damage"), t("Voci", "Rumours")};
    for (int j = 0; j < 6; ++j) {
        const auto &band = intelReport.bands[j];
        const int y = 193 + j * 35, lo = start + step * band.low;
        const int hi = start + step * band.high, value = start + step * band.estimate;
        rect(49, y, 860, 32, 2);
        text(61, y + 11, labels[j], ivory);
        right(263, y + 11, pc(band.estimate), gold);
        center(361, y + 11, pc(band.low) + "  -  " + pc(band.high), cyan);
        rect(start, y + 15, 401, 2, 8);
        for (int n = 0; n <= 100; n += 5) {
            const int h = n % 25 ? 3 : 6;
            rect(start + n * step, y + 16 - h, 1, 2 * h, n % 25 ? 7 : muted);
        }
        // Estremi e stima possono coincidere, specialmente a 0 e 100.
        rect(lo, y + 10, hi - lo + 1, 12, 25);
        for (int x = lo; x <= hi; ++x)
            for (int k = 0; k < 12; ++k)
                if ((x + k) % 4 == 0)
                    dot(x, y + 10 + k, cyan);
        for (int edge : {lo, hi})
            rect(edge, y + 8, 1, 16, ivory);
        rect(value - 1, y + 5, 3, 22, gold);
        for (int k = 0; k < 4; ++k)
            rect(value - 4 + k, y + 4 + k, 9 - 2 * k, 1, gold);
    }
    text(49, 420, t("I limiti dipendono dalla qualità delle fonti e dalle voci stimate. Non indicano probabilità.",
                    "Bounds depend on intel quality and estimated rumours. They do not indicate probabilities."), ivory);
    button(49, 455, 220, 30, t("Stato locale", "Local status"), [this] { showIntel = false; }, "intelBack", 1);
    right(909, 464, t("Campagna   /   Valori stimati", "Campaign   /   Estimated values"), muted);
}

// Il bollettino conserva le stime alla data di emissione. Solo la colonna
// odierna viene letta dal rapporto esatto del laboratorio.
void UI::bulletinPanel() {
    const auto &old = world.bulletins[dist];
    const auto today = world.report(dist);
    const int now[] = {today.support, today.tension, today.services, today.supply, today.damage, today.rumors};
    const int age = world.day - old.day;
    dialog(900, 486, t("BOLLETTINO   /   ", "BULLETIN   /   ") + name(dist) +
           t("      Giorno ", "      Day ") + to_string(world.day));
    copy(49, 78, 278, 70, views[dist]);
    text(348, 81, t("Emesso il giorno ", "Issued on day ") + to_string(old.day), gold, 2);
    right(902, 82, t("Età   ", "Age   ") + to_string(age) +
          (age == 1 ? t(" giorno", " day") : t(" giorni", " days")), ivory);
    text(348, 109, t("Qualità delle fonti all'uscita   ", "Intel quality at issue   ") + pc(old.intel), ivory);
    text(348, 132, old.day + 3 <= 1000000
         ? t("Prossima uscita   Giorno ", "Next issue   Day ") + to_string(old.day + 3)
         : t("Ultima uscita del calendario", "Final scheduled issue"), cyan);
    rect(49, 164, 860, 26, 1);
    text(61, 172, t("Indicatore", "Indicator"), muted);
    right(309, 172, t("Stima", "Estimate"), gold);
    right(438, 172, t("Oggi", "Today"), cyan);
    right(572, 172, t("Scarto", "Gap"), ivory);
    center(749, 172, t("Oggi meno stima, in punti", "Today minus estimate, points"), muted);
    const string labels[] = {t("Opposizione", "Opposition"), t("Tensione", "Tension"),
                             t("Servizi", "Services"), t("Scorte", "Supplies"),
                             t("Danni", "Damage"), t("Voci", "Rumours")};
    // La linea dello zero resta visibile anche quando i due dati coincidono.
    for (int j = 0; j < 6; ++j) {
        const int y = 193 + j * 35, delta = now[j] - old.estimates[j];
        rect(49, y, 860, 32, 2);
        text(61, y + 11, labels[j], ivory);
        right(309, y + 11, pc(old.estimates[j]), gold);
        right(438, y + 11, pc(now[j]), cyan);
        right(572, y + 11, (delta > 0 ? "+" : "") + to_string(delta), ivory);
        rect(609, y + 15, 281, 2, 8);
        for (int n = -2; n <= 2; ++n)
            rect(749 + n * 70, y + 11, 1, 10, muted);
        const int x = 749 + (delta * 14 + (delta < 0 ? -5 : 5)) / 10;
        if (delta)
            rect(std::min(749, x), y + 10, std::abs(x - 749) + 1, 12, delta < 0 ? gold : cyan);
        rect(749, y + 6, 1, 20, ivory);
    }
    text(49, 413, t("Lo scarto può dipendere sia dall'errore di stima sia dai cambiamenti dopo l'uscita.",
                    "The gap may reflect both estimation error and changes since the bulletin."), ivory);
    text(49, 433, t("I dati odierni sono esatti. Il bollettino si aggiorna ogni tre giorni.",
                    "Today's figures are exact. The bulletin updates every three days."), muted);
    button(49, 458, 220, 30, t("Stato locale", "Local status"), [this] { showBulletin = false; }, "bulletinBack", 1);
    right(909, 467, t("Laboratorio    /    Da -100 a +100 punti", "Sandbox    /    -100 to +100 points"), muted);
}
