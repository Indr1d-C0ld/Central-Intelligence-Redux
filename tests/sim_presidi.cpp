// Esperimento appaiato. Compilazione e definizioni in docs/SIMULAZIONE.md.
// Eseguire dalla radice. I controlli restano attivi anche con NDEBUG.
#include "sim.hpp"
#include <algorithm>
#include <array>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {
namespace fs = std::filesystem;
constexpr int places = 26, days = 90, shortDays = 30;
using Series = std::array<ci::ServiceDay, days>;

void require(bool ok, const std::string &message) {
    if (!ok)
        throw std::runtime_error(message);
}

ci::Config scenario(const std::string &name) {
    ci::Config c;
    std::string error;
    if (!ci::readConfig("scenari/" + name + ".cfg", c, error))
        throw std::runtime_error(error);
    // Fissiamo entrambi gli scenari, compresi i parametri impliciti.
    require(c.seed == 1994 && c.sandbox && c.contacts && c.households == 2 &&
            c.coordination == (name == "presidi") && !c.hasLocal() &&
            c.density == 52 && c.crisis == 72 && c.rumors == 80 && c.repression == 78 &&
            c.difficulty == 2 && c.deadline == 120 && c.budget == 165,
            "Configurazione diversa dal protocollo in " + name);
    return c;
}

struct Counts {
    int absent = 0, low = 0, both = 0, longest = 0;

    void include(const Counts &one) {
        absent += one.absent;
        low += one.low;
        both += one.both;
        longest = std::max(longest, one.longest);
    }
    void write(std::ostream &out) const {
        out << ',' << absent << ',' << low << ',' << both << ',' << longest;
    }
};

Counts measure(const Series &series, int duration) {
    Counts result;
    int start = 0;
    for (int j = 0; j < duration; ++j) {
        const auto &d = series[j];
        const bool absent = d.police + d.garrison == 0;
        result.absent += absent;
        if (d.services >= 40) {
            start = j + 1;
        } else {
            ++result.low;
            result.both += absent;
            result.longest = std::max(result.longest, j + 1 - start);
        }
    }
    return result;
}

void run(ci::Config c, unsigned seed, std::ostream &worlds, std::ostream &centres) {
    c.seed = seed;
    ci::World w(c);
    const std::string key = std::to_string(seed) + (c.coordination ? ",presidi" : ",nuclei");
    require(w.day == 1 && w.districts.size() == places, key + " avvio inatteso");
    const auto projection = w.serviceOutlook();

    // Tracciamento tramite posizioni osservate. Il giorno 1 fornisce
    // solo l'origine dei primi movimenti. La prima inversione è al giorno 3.
    std::vector<int> last, prior(w.people.size(), -1);
    for (const auto &p : w.people)
        last.push_back(p.district);
    std::array<Series, places> series{};
    int moves[2]{}, reversals[2]{}, concentrated[2]{}, any = 0, personDays = 0;
    for (int j = 0; j < days; ++j) {
        w.advance();
        require(w.day == j + 2 && last.size() == w.people.size(), key + " calendario o popolazione");
        int displaced = 0;
        for (size_t id = 0; id < last.size(); ++id) {
            const auto &p = w.people[id];
            displaced += p.displacedDays > 0;
            if (p.roleId != 8 && p.roleId != 9)
                continue;
            const int r = p.roleId - 8;
            auto &row = series.at(p.district)[j];
            if (r == 0)
                ++row.police;
            else
                ++row.garrison;
            if (p.district != last[id]) {
                ++moves[r];
                reversals[r] += p.district == prior[id];
            }
            prior[id] = last[id];
            last[id] = p.district;
        }
        require(displaced == w.history.back().displaced, key + " sfollati giornalieri");
        personDays += displaced;
        int n8 = 0, n9 = 0;
        bool mass8 = false, mass9 = false;
        for (int i = 0; i < places; ++i) {
            auto &row = series[i][j];
            row.services = w.districts[i].services;
            n8 += row.police;
            n9 += row.garrison;
            mass8 |= row.police >= 13;
            mass9 |= row.garrison >= 13;
        }
        require(n8 == 26 && n9 == 26, key + " consistenza dei due ruoli");
        concentrated[0] += mass8;
        concentrated[1] += mass9;
        any += mass8 || mass9;
    }
    const auto checked = ci::displacement(w, 1);
    require(checked.days == days && checked.personDays == personDays, key + " giorni-persona");
    Counts total30, total90;
    for (int i = 0; i < places; ++i) {
        const auto a = measure(series[i], shortDays);
        const auto b = measure(series[i], days);
        const auto &preview = projection[i];
        require(preview.days.size() == shortDays &&
                std::equal(preview.days.begin(), preview.days.end(), series[i].begin()) &&
                preview.uncovered == a.absent && preview.lowDays == a.low && preview.longest == a.longest,
                key + " proiezione diversa a " + std::to_string(i));
        total30.include(a);
        total90.include(b);
        centres << key << ',' << i;
        a.write(centres);
        b.write(centres);
        centres << '\n';
    }
    worlds << key;
    total30.write(worlds);
    total90.write(worlds);
    worlds << ',' << personDays << ',' << moves[0] << ',' << reversals[0] << ',' << moves[1]
           << ',' << reversals[1] << ',' << concentrated[0] << ',' << concentrated[1] << ',' << any << '\n';
}

void write(const fs::path &path, const std::ostringstream &data) {
    std::ofstream out(path, std::ios::binary);
    out << data.str();
    out.close();
    require(bool(out), "Scrittura non riuscita per " + path.string());
}
} // namespace

int main(int argc, char **argv) {
    try {
        require(argc == 2 && *argv[1], "Uso da radice progetto: sim_presidi CARTELLA");
        const auto control = scenario("nuclei"), variant = scenario("presidi");
        std::ostringstream centres, worlds;
        const char *fields = ",assenze30,sotto30,insieme30,massimo30,assenze90,sotto90,insieme90,massimo90";
        centres << "seme,scenario,distretto" << fields << '\n';
        worlds << "seme,scenario" << fields
               << ",sfollati90,mov8,inv8,mov9,inv9,incroci8,incroci9,incroci\n";
        for (unsigned seed = 33001; seed <= 33032; ++seed) {
            run(control, seed, worlds, centres);
            run(variant, seed, worlds, centres);
        }
        const fs::path dir(argv[1]);
        fs::create_directories(dir);
        write(dir / "mondi.csv", worlds);
        write(dir / "centri.csv", centres);
        std::cout << "32 coppie, 64 partite, 1664 serie locali verificate.\n";
    } catch (const std::exception &e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
