// Esperimento Legami / Provenienza. Eseguire dalla radice con una cartella di uscita.
// La misura usa soltanto dati osservabili nel modello. Protocollo in docs/NOTIZIE.md.
#include "sim.hpp"
#include <array>
#include <chrono>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <tuple>
#include <vector>

namespace {
namespace fs = std::filesystem;
constexpr unsigned first = 34001, last = 34032;
constexpr int days = 90, civilians = 1300, districts = 26;

void check(bool ok, const char *why) {
    if (!ok)
        throw std::runtime_error(why);
}

ci::Config scenario(const std::string &name) {
    ci::Config c;
    std::string error;
    if (!ci::readConfig("scenari/" + name + ".cfg", c, error))
        throw std::runtime_error(error);
    check(c.sandbox && c.contacts && c.provenance == (name == "provenienza") &&
          !c.households && !c.coordination && !c.hasLocal() && c.difficulty == 2 &&
          c.crisis == 72 && c.rumors == 80 && c.repression == 78 && c.budget == 165 &&
          c.deadline == 120 && c.density == 52, "Scenario diverso dal protocollo");
    return c;
}

void checkPair(const ci::World &a, const ci::World &b) {
    check(a.day == 1 && b.day == 1 && a.config.seed == b.config.seed && a.rng == b.rng &&
          a.people.size() == 1360 && a.people.size() == b.people.size() &&
          a.districts.size() == districts && a.districts.size() == b.districts.size(),
          "Condizioni iniziali incompatibili");
    auto district = [](const ci::District &d) {
        return std::tie(d.name, d.population, d.support, d.tension, d.services, d.supply,
                        d.rumors, d.curfew, d.displaced, d.damage, d.links);
    };
    for (int i = 0; i < districts; ++i)
        check(district(a.districts[i]) == district(b.districts[i]), "Distretti iniziali diversi");
    auto person = [](const ci::Person &p) {
        return std::tie(p.name, p.home, p.district, p.work, p.roleId, p.unit, p.faction,
                        p.displacedDays, p.loyalty, p.opinion, p.fear, p.need, p.memory, p.contacts);
    };
    for (size_t i = 0; i < a.people.size(); ++i)
        check(person(a.people[i]) == person(b.people[i]), "Popolazione o contatti iniziali diversi");
}

struct Totals {
    long long count = 0, opinionGap = 0, fresh = 0, reportGap = 0, reused = 0, moved = 0;
    int personDays = 0, finalDisplaced = 0;
    bool operator==(const Totals &) const = default;
    void print(std::ostream &out, unsigned seed, const char *name) const {
        out << seed << ',' << name << ',' << count << ',' << opinionGap << ',' << fresh << ','
            << reportGap << ',' << reused << ',' << moved << ',' << personDays << ',' << finalDisplaced << '\n';
    }
};

// Indice d = giorno di ricezione. Si annotano le posizioni PRIMA di ascolto
// e spostamenti per tutti, comprese le fonti escluse come riceventi civili.
Totals measure(ci::World &w, const fs::path &resume = {}) {
    Totals out;
    std::array<std::vector<int>, days + 2> positions;
    for (int d = 2; d <= days + 1; ++d) {
        if (d == 47 && !resume.empty()) {
            check(w.save(resume.string()), "Salvataggio non riuscito");
            ci::World loaded;
            loaded.setEnglish(true);
            check(loaded.load(resume.string()) && loaded.english && loaded.config.provenance &&
                  loaded.day == 46, "Ripresa in inglese non riuscita");
            w = std::move(loaded);
        }
        auto &before = positions[d];
        before.reserve(w.people.size());
        for (const auto &p : w.people)
            before.push_back(p.district);
        std::array<int, districts> support{};
        for (int j = 0; j < districts; ++j)
            support[j] = w.districts[j].support;

        w.advance();
        check(w.day == d && w.people.size() == before.size(), "Calendario o popolazione inattesi");
        int displaced = 0;
        for (size_t i = 0; i < w.people.size(); ++i) {
            const auto &p = w.people[i];
            displaced += p.displacedDays > 0;
            if (i <= 1 || p.unit || p.roleId == 3)
                continue;
            ++out.count;
            out.opinionGap += std::abs(p.opinion - w.districts.at(p.district).support);
            for (const auto &link : p.contacts) {
                if (!link.lastDay)
                    continue;
                check(link.lastDay >= 2 && link.lastDay <= d, "Data di ricezione incoerente");
                const auto &atReceipt = positions[link.lastDay];
                const int source = atReceipt.at(link.person);
                const int listener = atReceipt[i];
                if (w.config.provenance)
                    check(link.origin == source && link.recipient == listener,
                          "Luoghi di scambio incoerenti con le posizioni osservate");
                const int age = d - link.lastDay;
                if (!age) {
                    ++out.fresh;
                    out.reportGap += std::abs(link.report - support.at(source));
                } else if (age <= 2) {
                    ++out.reused;
                    out.moved += (before.at(link.person) != source || before[i] != listener);
                }
            }
        }
        check(out.count == (d - 1) * civilians, "Numero di civili inatteso");
        check(w.history.back().day == d && displaced == w.history.back().displaced,
              "Sfollati diversi dalla serie giornaliera");
        out.personDays += displaced;
        out.finalDisplaced = displaced;
    }
    const auto history = ci::displacement(w, 1);
    check(history.days == days && history.personDays == out.personDays, "Giorni-persona incoerenti");
    return out;
}

void verifyResume(const ci::Config &c, const Totals &expected, const fs::path &dir) {
    ci::World english(c), resumed(c);
    english.setEnglish(true);
    check(measure(english) == expected, "Replica in inglese discordante");
    const auto stamp = std::chrono::steady_clock::now().time_since_epoch().count();
    const auto tmp = dir / ("ripresa-" + std::to_string(stamp));
    check(fs::create_directory(tmp), "Cartella temporanea non disponibile");
    const auto save = tmp / "giorno46.sav";
    check(measure(resumed, save) == expected, "Replica dopo la ripresa discordante");
    fs::remove(save);
    fs::remove(tmp);
}
} // namespace

int main(int argc, char **argv) {
    try {
        check(argc == 2 && *argv[1], "Uso: sim_notizie CARTELLA");
        fs::path out(argv[1]);
        fs::create_directories(out);
        auto a = scenario("legami"), b = scenario("provenienza");
        std::ostringstream data;
        data << "seme,scenario,giornate_civili,scarto_opinione,nuovi,scarto_rapporti,riusi,"
                "riusi_spostati,sfollati90,sfollati_finali\n";
        Totals reference;
        for (unsigned s = first; s <= last; ++s) {
            a.seed = b.seed = s;
            ci::World control(a), variant(b);
            checkPair(control, variant);
            measure(control).print(data, s, "legami");
            const auto values = measure(variant);
            values.print(data, s, "provenienza");
            if (s == first)
                reference = values;
        }
        b.seed = first;
        verifyResume(b, reference, out);
        std::ofstream file(out / "notizie.csv", std::ios::binary);
        file << data.str();
        file.close();
        check(bool(file), "Errore di scrittura del CSV");
        std::cout << "32 coppie verificate. Ripresa e seconda lingua confermate.\n";
    } catch (const std::exception &e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
