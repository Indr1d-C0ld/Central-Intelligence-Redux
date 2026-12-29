// CI-47A. Misura mediante la previsione del laboratorio.
// Eseguire dalla radice con una sola cartella di uscita. Piano in docs/OSPITI.md.
#include "sim.hpp"
#include <algorithm>
#include <array>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <tuple>

namespace {
namespace fs = std::filesystem;
constexpr unsigned first = 38001, last = 38032;
constexpr int today = 31, days = 7;

void check(bool valid, const char *why) {
    if (!valid)
        throw std::runtime_error(why);
}

ci::Config scenario() {
    ci::Config c;
    std::string error;
    if (!ci::readConfig("scenari/ospitalita.cfg", c, error))
        throw std::runtime_error(error);
    check(c.sandbox && c.contacts && c.households == 2 && c.hosting && !c.provenance && !c.shifts &&
          !c.mutual && !c.coordination && !c.hasLocal() && c.difficulty == 2 && c.crisis == 72 &&
          c.rumors == 80 && c.repression == 78 && c.budget == 165 && c.deadline == 120 &&
          c.density == 52, "Scenario diverso dal protocollo");
    return c;
}

void island(const ci::World &w, std::ostream &out) {
    const auto s = w.stats();
    check(s.displaced == w.history.back().displaced && w.history.back().day == w.day,
          "Serie nazionale incoerente");
    out << w.config.seed << ',' << w.day << ',' << s.displaced << ',' << w.trust << ','
        << w.transitions << '\n';
}

void measure(const ci::Config &c, std::ostream &data, std::ostream &totals) {
    ci::World w(c);
    check(w.day == 1 && w.districts.size() == 26 && w.people.size() == 1360,
          "Stato iniziale inatteso");
    w.advance(today - 1);
    check(w.day == today && w.pending.empty(), "Data o ordini iniziali incoerenti");
    island(w, totals);

    // Si sceglie in base agli ospiti del giorno 31. Il denominatore include
    // anche gli sfollati presenti nello stesso centro ma privi di ospitante.
    std::array<int, 26> guests{};
    for (const auto &p : w.people)
        if (p.hostDelta < 0) {
            check(p.displacedDays > 0 && p.hostPartner >= 0, "Ospite non valido");
            ++guests.at(p.district);
        }
    const auto max = std::max_element(guests.begin(), guests.end());
    const int place = *max ? int(max - guests.begin()) : -1;
    ci::HostingOutlook forecast;
    if (place >= 0) {
        auto state = [&] {
            return std::make_tuple(w.day, w.rng, w.budget, w.history.size(), w.pending.size(),
                                   w.transitions, w.trust);
        };
        const auto before = state();
        forecast = w.hostingOutlook(place);
        check(forecast.available && forecast.days == days && before == state(),
              "Previsione o stato della partita incoerente");
        check(forecast.members == w.districts.at(place).displaced && forecast.members >= 0,
              "Numero di sfollati non coerente");
        if (forecast.members) {
            const auto o = w.offer(2, 3, place);
            check(forecast.branches[0].available && forecast.branches[0].cost == 0 &&
                  forecast.branches[1].available == o.allowed && forecast.branches[1].cost == o.cost,
                  "Disponibilità o preventivo non coerente");
        }
    }
    const int n = forecast.members, personDays = n * days;
    for (int branch = 0; branch < 2; ++branch) {
        const auto &r = forecast.branches[branch];
        data << c.seed << ',' << place << ',' << *max << ',' << n << ',' << days << ',' << branch << ',';
        if (!r.available) {
            data << "0,-1,-1,-1,-1,-1,-1\n";
            continue;
        }
        // Un rientro e un nuovo episodio nella stessa finestra contano in
        // entrambe le letture. Ogni membro mai rientrato è ancora sfollato.
        check(n > 0 && r.cost >= 0 && r.cost <= w.budget &&
              r.highNeedDays >= 0 && r.highNeedDays <= personDays &&
              r.needSum >= 69 * r.highNeedDays &&
              r.needSum <= 68 * personDays + 32 * r.highNeedDays &&
              r.hostedDays >= 0 && r.hostedDays <= personDays &&
              r.returned >= 0 && r.returned <= n &&
              r.finalDisplaced >= n - r.returned && r.finalDisplaced <= n,
              "Misura fuori intervallo");
        data << "1," << r.cost << ',' << r.needSum << ',' << r.highNeedDays << ',' << r.hostedDays
             << ',' << r.returned << ',' << r.finalDisplaced << '\n';
    }
    // Proseguire la partita di riferimento separatamente dall'anteprima.
    w.advance(days);
    check(w.day == today + days, "Calendario non valido");
    island(w, totals);
}

void write(const fs::path &path, const std::string &text) {
    std::ofstream out(path, std::ios::binary);
    out << text;
    out.close();
    check(bool(out), "Scrittura non riuscita");
}
} // namespace

int main(int argc, char **argv) {
    try {
        check(argc == 2 && *argv[1], "Uso: sim_ospiti CARTELLA");
        const fs::path dir(argv[1]);
        fs::create_directories(dir);
        auto c = scenario();
        std::ostringstream data, totals;
        data << "seme,centro,ospiti,membri,giorni,ramo,disponibile,costo,bisogno_somma,"
                "oltre_68,ospitalita,rientrati,sfollati_finali\n";
        totals << "seme,giorno,sfollati,fiducia,transizioni\n";
        for (unsigned seed = first; seed <= last; ++seed) {
            c.seed = seed;
            measure(c, data, totals);
        }
        write(dir / "soccorsi.csv", data.str());
        write(dir / "isola.csv", totals.str());
        std::cout << "32 mondi esaminati. Scritte 64 alternative e 64 chiusure nazionali.\n";
    } catch (const std::exception &error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
