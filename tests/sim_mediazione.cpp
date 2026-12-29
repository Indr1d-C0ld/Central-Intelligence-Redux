// Decisioni nel laboratorio. Per il protocollo completo vedere docs/MEDIAZIONE.md.
// Eseguire dalla radice con una sola cartella di uscita.
#include "sim.hpp"
#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <tuple>

namespace {
namespace fs = std::filesystem;
constexpr unsigned first = 37001, last = 37032;
constexpr int limit = 121, duration = 7;

void check(bool ok, const char *why) {
    if (!ok)
        throw std::runtime_error(why);
}

ci::Config scenario() {
    ci::Config c;
    std::string error;
    if (!ci::readConfig("scenari/turni.cfg", c, error))
        throw std::runtime_error(error);
    check(c.sandbox && c.contacts && c.shifts && c.provenance && !c.mutual &&
          !c.households && !c.coordination && !c.hasLocal() && c.difficulty == 2 &&
          c.crisis == 72 && c.rumors == 80 && c.repression == 78 && c.budget == 165 &&
          c.deadline == 120 && c.density == 52 && c.seed == 1994, "Scenario diverso dal protocollo");
    return c;
}

void measure(const ci::Config &cfg, std::ostream &out) {
    ci::World w(cfg);
    check(w.day == 1 && !w.transitions && w.districts.size() == 26 && w.people.size() == 1360 &&
          w.pending.empty(), "Stato di partenza incoerente");
    // T è la prima chiusura che incrementa il contatore. Il limite di 121
    // giorni si applica solo alla ricerca, mai alle sette misure successive.
    while (w.day < limit && !w.transitions) {
        const int today = w.day;
        w.advance();
        check(w.day == today + 1 && w.history.back().day == w.day &&
              w.history.back().transitions == w.transitions, "Cronologia incoerente");
    }
    int date = -1, district = -1, tension = -1;
    ci::ResponseOutlook report;
    if (w.transitions) {
        check(w.transitions == 1 && w.day >= 2 && w.day <= limit, "Prima successione non valida");
        date = w.day;
        // max_element conserva il primo massimo, quindi l'indice minore.
        const auto place = std::max_element(w.districts.begin(), w.districts.end(),
            [](const ci::District &a, const ci::District &b) { return a.tension < b.tension; });
        district = int(place - w.districts.begin());
        tension = place->tension;
        auto state = [&] {
            return std::make_tuple(w.day, w.rng, w.transitions, w.budget, w.trust, w.pending.size(),
                                   w.history.size(), w.districts[district].tension);
        };
        auto before = state();
        report = w.responseOutlook(district);
        check(report.available && report.days == duration && state() == before &&
              report.branches[0].available && !report.branches[0].cost, "Anteprima incoerente");
        for (int i = 1; i <= 2; ++i) {
            const auto o = w.offer(i == 1 ? 0 : 2, i == 1 ? 5 : 3, district);
            check(o.allowed == report.branches[i].available && o.cost == report.branches[i].cost,
                  "Preventivo incoerente");
        }
    }
    // Senza successione rimangono tre righe prive di misure. Un insuccesso
    // su un ordine ammesso conserva invece il costo e tutte le osservazioni.
    for (int i = 0; i < 3; ++i) {
        const auto &r = report.branches[i];
        out << cfg.seed << ',' << date << ',' << district << ',' << tension << ',' << i << ',';
        if (!r.available) {
            out << "0,-1,-1,-1,-1,-1,-1\n";
            continue;
        }
        check(r.cost >= 0 && r.cost <= w.budget && r.tensionSum >= 0 && r.tensionSum <= 100 * duration &&
              r.services >= 0 && r.services <= 100 && r.displaced >= 0 && r.displaced <= 1360 &&
              r.trust >= 0 && r.trust <= 100 && r.transitions >= 0 && r.transitions <= duration,
              "Indicatore fuori intervallo");
        out << "1," << r.cost << ',' << r.tensionSum << ',' << r.services << ',' << r.displaced
            << ',' << r.trust << ',' << r.transitions << '\n';
    }
}
} // namespace

int main(int argc, char **argv) {
    try {
        check(argc == 2 && *argv[1], "Uso: sim_mediazione CARTELLA");
        const fs::path dir(argv[1]);
        fs::create_directories(dir);
        auto cfg = scenario();
        std::ostringstream data;
        data << "seme,giorno,centro,tensione_iniziale,ramo,disponibile,costo,tensione_somma,"
                "servizi,sfollati,fiducia,cambi\n";
        for (unsigned seed = first; seed <= last; ++seed) {
            cfg.seed = seed;
            measure(cfg, data);
        }
        std::ofstream file(dir / "risposta.csv", std::ios::binary);
        file << data.str();
        file.close();
        check(bool(file), "Scrittura non riuscita");
        std::cout << "32 mondi esaminati. Scritte 96 righe in risposta.csv.\n";
    } catch (const std::exception &error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
