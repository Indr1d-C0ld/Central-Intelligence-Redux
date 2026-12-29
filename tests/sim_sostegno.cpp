// CI-52A. Contatore dalla previsione Sostegno. Piano e limiti in docs/SOSTEGNO.md.
// Eseguire dalla radice con una sola cartella di uscita.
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
constexpr int today = 31, evenings = 7;

void check(bool valid, const char *why) {
    if (!valid)
        throw std::runtime_error(why);
}

ci::Config scenario() {
    ci::Config c;
    std::string error;
    if (!ci::readConfig("scenari/carico.cfg", c, error))
        throw std::runtime_error(error);
    check(c.sandbox && c.contacts && c.households == 2 && c.hosting && c.hostLoad &&
              !c.provenance && !c.shifts && !c.mutual && !c.coordination && !c.hasLocal() &&
              c.difficulty == 2 && c.crisis == 72 && c.rumors == 80 && c.repression == 78 &&
              c.budget == 165 && c.deadline == 120 && c.density == 52,
          "Scenario diverso dal protocollo");
    return c;
}

void island(const ci::World &w, std::ostream &out) {
    const auto &s = w.history.back();
    check(s.day == w.day && s.displaced == w.stats().displaced && s.trust == w.trust &&
              s.transitions == w.transitions, "Serie nazionale incoerente");
    out << w.config.seed << ',' << s.day << ',' << s.displaced << ',' << s.trust << ','
        << s.transitions << '\n';
}

void accumulate(ci::LoadDay &sum, const ci::LoadDay &x) {
    check(x.households >= 0 && x.load >= 0 && x.load <= 9 * x.households &&
              x.active >= 0 && x.blocked >= 0 && x.free >= 0 &&
              x.active + x.blocked + x.free <= x.households &&
              x.unmet >= 0 && x.active + x.unmet == x.displaced &&
              x.need >= 0 && x.need <= 100 * x.displaced,
          "Chiusura locale incoerente");
    sum.households += x.households;
    sum.load += x.load;
    sum.active += x.active;
    sum.blocked += x.blocked;
    sum.free += x.free;
    sum.displaced += x.displaced;
    sum.unmet += x.unmet;
    sum.need += x.need;
}

void measure(const ci::Config &c, std::ostream &data, std::ostream &totals) {
    ci::World w(c);
    check(w.day == 1 && w.districts.size() == 26 && w.people.size() == 1360,
          "Stato iniziale inatteso");
    w.advance(today - 1);
    check(w.day == today && w.pending.empty(), "Data o ordini iniziali incoerenti");
    island(w, totals);

    // L'esito sul capofila ricorda il blocco prima del recupero serale.
    // max_element sceglie il primo massimo, incluso il caso di 26 zeri.
    std::array<int, 26> blocked{};
    for (int id = 0; id < int(w.people.size()); ++id) {
        const auto &p = w.people[id];
        if (p.household == id && p.hostChoice == 2)
            ++blocked.at(p.home);
    }
    const auto it = std::max_element(blocked.begin(), blocked.end());
    const int place = int(it - blocked.begin());
    const auto quote = w.offer(2, 3, place);
    auto state = [&] {
        return std::make_tuple(w.day, w.rng, w.budget, w.history.size(), w.pending.size(),
                               w.transitions, w.trust);
    };
    const auto before = state();
    const auto f = w.loadOutlook(place);
    check(f.available && f.days == evenings && before == state(), "Previsione non valida");
    check(f.branches[0].available && f.branches[0].cost == 0 &&
              f.branches[1].available == quote.allowed && f.branches[1].cost == quote.cost,
          "Disponibilità o preventivo non coerente");
    const auto &start = f.branches[0].days[0];
    check(start.blocked == *it && start.displaced == w.districts.at(place).displaced,
          "Centro iniziale incoerente");
    for (int b = 0; b < 2; ++b) {
        const auto &r = f.branches[b];
        data << c.seed << ',' << place << ',' << *it << ',' << b << ',';
        if (!r.available) {
            data << "0,-1,-1,-1,-1,-1,-1,-1,-1,-1\n";
            continue;
        }
        check(r.days[0] == start, "Origine diversa nei due rami");
        // Il primo elemento è oggi. I sette campioni successivi ricontano
        // gli sfollati sul posto, mantenendo i nuclei al loro domicilio.
        ci::LoadDay s;
        for (int i = 1; i <= evenings; ++i) {
            check(r.days[i].households == start.households, "Domicili incoerenti");
            accumulate(s, r.days[i]);
        }
        data << "1," << r.cost << ',' << s.households << ',' << s.load << ',' << s.active
             << ',' << s.blocked << ',' << s.free << ',' << s.displaced << ',' << s.unmet
             << ',' << s.need << '\n';
    }
    // Solo la partita senza ordini produce la serie di controllo nazionale.
    w.advance(evenings);
    check(w.day == today + evenings, "Calendario non valido");
    island(w, totals);
}

void write(const fs::path &path, const std::string &text) {
    std::ofstream out;
    out.exceptions(std::ios::badbit | std::ios::failbit);
    out.open(path, std::ios::binary);
    out << text;
    out.close();
}
} // namespace

int main(int argc, char **argv) {
    try {
        check(argc == 2, "Uso: sim_sostegno CARTELLA");
        const fs::path dest(argv[1]);
        auto c = scenario();
        std::ostringstream data, totals;
        data << "seme,centro,blocchi_31,ramo,disponibile,costo,nuclei,carico,attivi,blocchi,"
                "liberi,sfollati,scoperti,bisogno\n";
        totals << "seme,giorno,sfollati,fiducia,transizioni\n";
        for (unsigned seed = 39001; seed <= 39032; ++seed) {
            c.seed = seed;
            measure(c, data, totals);
        }
        fs::create_directories(dest);
        write(dest / "sostegno.csv", data.str());
        write(dest / "isola.csv", totals.str());
        return 0;
    } catch (const std::exception &e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
