#include "sim.hpp"
#include <algorithm>
#include <cassert>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <numeric>
#include <queue>
#include <sstream>
#include <stdexcept>

namespace fs = std::filesystem;
using namespace ci;
std::string read(const fs::path &path) {
    std::ifstream in(path, std::ios::binary);
    return {(std::istreambuf_iterator<char>(in)), {}};
}
void checkBudget(const World &w, const fs::path &dir, int expected) {
    assert(w.budget == expected && w.history.back().budget == expected);
    auto path = dir / "saldo.csv";
    assert(w.csv(path.string()));
    std::ifstream in(path);
    std::string line, cell;
    std::getline(in, line);
    size_t i = 0;
    while (std::getline(in, line)) {
        std::istringstream row(line);
        assert(i < w.history.size());
        assert(std::getline(row, cell, ',') && std::stoi(cell) == w.history[i].day);
        for (int field = 1; field <= 7; ++field)
            assert(std::getline(row, cell, ','));
        assert(std::stoi(cell) == w.history[i++].budget);
    }
    assert(i == w.history.size());
}
void checkDisplacement(const fs::path &dir) {
    auto verify = [](Displacement value, int peak, int peakDay, int personDays, int days) {
        assert(value.peak == peak && value.peakDay == peakDay);
        assert(value.personDays == personDays && value.days == days);
    };
    World sample;
    sample.history.clear();
    verify(displacement(sample, 0), 0, 0, 0, 0);
    for (int count : {22, 0, 3, 5, 5, 1, 0}) {
        Stats row{};
        row.day = 20 + int(sample.history.size());
        row.displaced = count;
        sample.history.push_back(row);
    }
    verify(displacement(sample, 20), 5, 23, 14, 6);
    verify(displacement(sample, 23), 5, 24, 6, 3);
    verify(displacement(sample, 25), 0, 0, 0, 1);
    verify(displacement(sample, 26), 0, 0, 0, 0);
    sample = World{};
    verify(displacement(sample, 1), 0, 0, 0, 0);

    Config c;
    std::string error;
    assert(readConfig("scenari/crisi.cfg", c, error));
    World start(c);
    start.advance(19);
    const int first = start.day;
    assert(first == 20 && start.stats().displaced > 0);
    World branch = start;
    simulate(branch, 12, Policy::Relief);
    assert(branch.save((dir / "impatto.sav").string()));
    World resumed;
    assert(resumed.load((dir / "impatto.sav").string()));
    simulate(resumed, 18, Policy::Relief);
    simulate(branch, 18, Policy::Relief);
    const auto exact = displacement(branch, first);
    verify(displacement(resumed, first), exact.peak, exact.peakDay, exact.personDays, 30);
    assert(exact.peak > 0 && exact.peakDay > first);
    assert(displacement(start, first).days == 0);

    // Per ogni lingua e politica, ricalcolo indipendente dal CSV giornaliero.
    auto cells = [](const std::string &line) {
        std::istringstream input(line);
        std::vector<std::string> result;
        for (std::string value; std::getline(input, value, ',');)
            result.push_back(value);
        return result;
    };
    for (bool english : {false, true}) {
        setEnglish(english);
        for (int days : {0, 30}) {
            assert(compare(c, days, 1, (dir / "impatto.csv").string()));
            std::ifstream comparison(dir / "impatto.csv");
            std::string line;
            assert(std::getline(comparison, line));
            assert(cells(line).size() == 20);
            assert(line.ends_with(english ? ",displaced_peak,peak_day,person_days,observed_days"
                                          : ",picco_sfollati,giorno_picco,giorni_persona,giorni_osservati"));
            for (int policy = 0; policy < 4; ++policy) {
                assert(std::getline(comparison, line));
                const auto row = cells(line);
                assert(row.size() == 20);
                World independent(c);
                simulate(independent, days, Policy(policy));
                assert(independent.csv((dir / "serie.csv").string()));
                std::ifstream series(dir / "serie.csv");
                assert(std::getline(series, line) && cells(line).size() == 14);
                std::vector<int> counts, dates;
                std::vector<std::string> last;
                while (std::getline(series, line)) {
                    last = cells(line);
                    assert(last.size() == 14);
                    if (std::stoi(last[0]) > 1) {
                        counts.push_back(std::stoi(last[5]));
                        dates.push_back(std::stoi(last[0]));
                    }
                }
                assert(std::equal(last.begin(), last.end(), row.begin() + 2));
                const auto maximum = std::max_element(counts.begin(), counts.end());
                int peak = counts.empty() ? 0 : *maximum;
                int peakDay = peak ? dates[maximum - counts.begin()] : 0;
                assert(std::stoi(row[16]) == peak && std::stoi(row[17]) == peakDay);
                assert(std::stoi(row[18]) == std::accumulate(counts.begin(), counts.end(), 0));
                assert(std::stoi(row[19]) == days && int(counts.size()) == days);
            }
            assert(!std::getline(comparison, line));
        }
    }
    setEnglish(false);
}
void checkContacts(const fs::path &dir) {
    std::string error;
    Config plain, network;
    assert(readConfig("scenari/crisi.cfg", plain, error) && !plain.contacts);
    assert(readConfig("scenari/legami.cfg", network, error) && network.sandbox && network.contacts);
    for (auto line : {"contacts=1", "sandbox=0\ncontacts=1", "sandbox=1\ncontacts=2",
                      "sandbox=1\ncontacts=1\ncontacts=0"}) {
        Config test;
        std::ofstream(dir / "contacts.cfg") << line;
        assert(!readConfig((dir / "contacts.cfg").string(), test, error) && !test.contacts);
    }
    std::ofstream(dir / "contacts.cfg") << "contacts=1\nsandbox=1\n";
    Config ordered;
    assert(readConfig((dir / "contacts.cfg").string(), ordered, error) && ordered.contacts);
    ordered.sandbox = false;
    bool refused = false;
    try {
        World impossible(ordered);
    } catch (const std::invalid_argument &) {
        refused = true;
    }
    assert(refused);
    auto inspect = [](const World &w) {
        for (int i = 0; i < int(w.people.size()); ++i) {
            const auto &p = w.people[i];
            assert(p.contacts[0].person != p.contacts[1].person);
            for (int k = 0; k < 2; ++k) {
                const auto &link = p.contacts[k];
                assert(link.person >= 0 && link.person < int(w.people.size()) && link.person != i);
                auto &q = w.people[link.person];
                assert(k == 0 ? p.home == q.home : p.work == q.work);
                assert(link.trust >= 5 && link.trust <= 95 && link.lastDay <= w.day);
                assert(link.report >= 0 && link.report <= 100);
            }
            assert(std::abs(p.influence) <= 8 && std::abs(p.returnBias) <= 10);
        }
    };
    for (int density : {8, 52, 128})
        for (unsigned seed : {0u, 1994u, 4294967295u}) {
            Config c = network;
            c.density = density;
            c.seed = seed;
            World with(c);
            inspect(with);
            c.contacts = false;
            World without(c);
            assert(with.rng == without.rng && with.stats().support == without.stats().support);
            for (unsigned i = 0; i < with.people.size(); ++i) {
                assert(with.people[i].loyalty == without.people[i].loyalty);
                assert(without.people[i].contacts[0].person == -1);
            }
            with.advance(12);
            inspect(with);
        }
    World baseline(plain), active(network), original(active);
    assert(baseline.save((dir / "plain").string()) && read(dir / "plain").starts_with("SAO_3 "));
    active.advance(25);
    assert(active.save((dir / "network").string()));
    const auto archive = read(dir / "network");
    assert(archive.starts_with("SAO_4 "));
    World resumed;
    resumed.setEnglish(true);
    assert(resumed.load((dir / "network").string()) && resumed.config.contacts);
    resumed.advance(65);
    resumed.setEnglish(false);
    baseline.advance(90);
    active.advance(65);
    inspect(active);
    assert(active.save((dir / "final").string()) && resumed.save((dir / "resume").string()));
    assert(read(dir / "final") == read(dir / "resume"));
    int changed = 0, moved = 0, reports = 0;
    for (unsigned i = 0; i < active.people.size(); ++i) {
        auto &p = active.people[i];
        auto &q = baseline.people[i];
        changed += p.opinion != q.opinion;
        moved += p.district != q.district;
        for (int k = 0; k < 2; ++k) {
            assert(p.contacts[k].person == original.people[i].contacts[k].person);
            reports += p.contacts[k].lastDay > 0;
        }
    }
    assert(changed && moved && reports && baseline.rng == active.rng);
    std::cout << "Legami G91. Opinioni diverse " << changed << ", posizioni diverse " << moved
              << ", rapporti " << reports << '\n';
    assert(displacement(active, 1).personDays != displacement(baseline, 1).personDays);
    // Dati errati con controllo di integrità coerente per verificare la validazione semantica.
    auto data = archive.substr(archive.find('\n') + 1);
    auto table = data.rfind("\n1360 2 \n");
    assert(table != std::string::npos);
    auto first = data.find('\n', table + 9) + 1;
    auto second = data.find('\n', first) + 1;
    auto reject = [&](std::string bad) {
        unsigned sum = 2166136261u;
        for (unsigned char c : bad)
            sum = (sum ^ c) * 16777619u;
        std::ofstream(dir / "bad-network") << "SAO_4 " << sum << '\n' << bad;
        assert(!resumed.load((dir / "bad-network").string()));
        assert(resumed.save((dir / "check").string()) && read(dir / "check") == read(dir / "final"));
    };
    reject(data.substr(0, table));
    reject(std::string(data).replace(table + 1, 4, "99999999"));
    reject(std::string(data).replace(table + 6, 1, "3"));
    for (auto invalid : {"-1", "1360", "0"})
        reject(std::string(data).replace(first, data.find(' ', first) - first, invalid));
    reject(std::string(data).replace(second, data.find(' ', second) - second,
                                     data.substr(first, data.find(' ', first) - first)));
    assert(resumed.load((dir / "plain").string()) && !resumed.config.contacts);
    assert(resumed.people[0].contacts[0].person == -1);
}
void check(const World &w) {
    auto pct = [](int v) { return v >= 0 && v <= 100; };
    int headcount = 0, displaced = 0;
    for (auto &d : w.districts) {
        assert(pct(d.support) && pct(d.tension) && pct(d.services) && pct(d.supply));
        assert(pct(d.rumors) && pct(d.intel) && pct(d.damage));
        assert(d.displaced >= 0 && d.displaced <= d.population);
        headcount += d.population;
        displaced += d.displaced;
    }
    assert(headcount == int(w.people.size()));
    assert(displaced ==
           std::count_if(w.people.begin(), w.people.end(), [](auto &p) { return p.displacedDays > 0; }));
    for (auto &p : w.people) {
        assert(p.district >= 0 && p.district < 26 && pct(p.loyalty) && pct(p.need) && pct(p.fear));
        assert(p.known >= 0 && p.known <= 5);
    }
    auto s = w.stats();
    assert(s.day == w.day && pct(s.bySite) && pct(s.legitimacy) && pct(s.support) && s.pacts <= 26 &&
           s.pacts >= 0);
    for (auto &e : w.pending)
        assert(e.due > w.day);
}
int main(int argc, char **argv) {
    auto dir = fs::temp_directory_path() /
               ("ci_sim_" + std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    fs::create_directory(dir);
    checkDisplacement(dir);
    checkContacts(dir);
    World w;
    check(w);
    assert(w.people.size() == 1360 && w.districts.size() == 26 && w.agents.size() == 27);
    std::queue<int> explore;
    explore.push(0);
    bool seen[26] = {true};
    while (!explore.empty()) {
        int i = explore.front();
        explore.pop();
        for (int j : w.districts[i].links)
            if (!seen[j]) {
                explore.push(j);
                seen[j] = true;
            }
    }
    assert(std::count(std::begin(seen), std::end(seen), true) == 26);
    World tutorial;
    auto first = tutorial.offer(0, 0, 0);
    assert(tutorial.agents[0].name == "Irene Alba" && first.days == 2 && first.cost == 3 && first.risk == 9);
    assert(tutorial.order(0, 0, 0));
    checkBudget(tutorial, dir, 117);
    assert(tutorial.save((dir / "pausa.sav").string()));
    World resumed;
    assert(resumed.load((dir / "pausa.sav").string()));
    checkBudget(resumed, dir, 117);
    assert(!resumed.order(0, 0, 1) && !resumed.order(1, 0, 0));
    checkBudget(resumed, dir, 117);
    assert(resumed.order(1, 4, 1));
    checkBudget(resumed, dir, 112);
    resumed.advance();
    assert(resumed.history.front().budget == 112);
    checkBudget(resumed, dir, 114);
    // Ricrea le righe precedenti alla correzione. Solo quella odierna è recuperabile.
    resumed.history.front().budget = 120;
    assert(resumed.order(2, 3, 14));
    resumed.history.back().budget = 114;
    assert(resumed.save((dir / "precedente.sav").string()));
    assert(resumed.load((dir / "precedente.sav").string()));
    assert(resumed.history.front().budget == 120);
    checkBudget(resumed, dir, 105);
    tutorial.advance(2);
    assert(tutorial.day == 3 && tutorial.districts[0].intel == 99);
    assert(!w.order(0, 10, 24) && !w.order(3, 9, 0) && !w.order(-1, 0, 0) && !w.order(0, 14, 0));
    assert(w.order(0, 0, 0) && !w.order(0, 1, 1) && w.order(1, 7, 3) && w.order(2, 3, 14));
    int due = w.offer(0, 0, 0).days;
    for (auto &e : w.log)
        std::cout << e.text << '\n';
    w.advance(due);
    std::cout << "Giorno " << w.day << ", fonti " << w.districts[0].intel << "%, fondi " << w.budget << '\n';
    for (auto &e : w.log)
        if (e.day > 1)
            std::cout << e.text << '\n';
    assert(w.order(4, 4, 0));
    assert(w.save((dir / "a").string()));
    World copy;
    copy.setEnglish(true);
    assert(copy.load((dir / "a").string()));
    assert(copy.log[0].text.find("Junta") != std::string::npos);
    assert(copy.people[0].role == "President" && actions().front().name == "Observation");
    copy.setEnglish(false);
    assert(copy.log[0].text == w.log[0].text);
    assert(copy.save((dir / "b").string()) && read(dir / "b") == read(dir / "a"));
    copy.setEnglish(true);
    simulate(w, 140, Policy::Opposition);
    simulate(copy, 140, Policy::Opposition);
    assert(!w.outcome.empty() && w.outcome != copy.outcome);
    copy.setEnglish(false);
    assert(w.save((dir / "a").string()) && copy.save((dir / "b").string()) &&
           read(dir / "a") == read(dir / "b"));
    std::ofstream(dir / "bad") << read(dir / "b").substr(0, 100);
    assert(!w.load((dir / "bad").string()));
    assert(w.save((dir / "c").string()) && read(dir / "c") == read(dir / "a"));
    Config c;
    std::string error;
    assert(readConfig("scenari/crisi.cfg", c, error) && c.sandbox);
    std::ofstream(dir / "bad") << "seed=9\ndensity=7\n";
    assert(!readConfig((dir / "bad").string(), c, error) && c.seed == 1994);
    World lab(c);
    auto still = lab;
    for (int i = 0; i < 200; ++i) {
        lab.advance();
        check(lab);
    }
    assert(lab.outcome.empty() && lab.log.size() > 2 && lab.stats().tension != still.stats().tension);
    assert(lab.report(0).support == lab.districts[0].support);
    assert(
        std::any_of(lab.people.begin(), lab.people.end(), [](auto &p) { return p.previous != p.district; }));
    assert(lab.csv((dir / "laboratorio.csv").string()));
    assert(compare(c, 30, 3, (dir / "confronto.csv").string()));
    auto csv = read(dir / "confronto.csv");
    assert(std::count(csv.begin(), csv.end(), '\n') == 13);
    for (int d : {8, 52, 128}) {
        c.density = d;
        c.seed = 0;
        c.crisis = 100;
        c.repression = 100;
        World stress(c);
        for (int i = 0; i < 60; ++i) {
            simulate(stress, 1, Policy::Pressure);
            check(stress);
        }
        assert(stress.save((dir / "stress").string()) && copy.load((dir / "stress").string()));
    }
    Config a, b;
    assert(readConfig("scenari/controllo.cfg", a, error) && readConfig("scenari/ospedale.cfg", b, error));
    World control(a), hospital(b);
    assert(control.districts[1].services == 75 && hospital.districts[1].services == 15);
    assert(control.stats().services != hospital.stats().services && control.rng == hospital.rng);
    int delta = 0;
    for (unsigned i = 0; i < hospital.people.size(); ++i) {
        auto &p = hospital.people[i];
        auto &q = control.people[i];
        if (p.home == 1)
            delta += p.need - q.need;
        else
            assert(p.need == q.need);
        assert(p.name == q.name);
    }
    assert(delta > 0);
    for (int t = 0; t <= 30; t++) {
        if (t == 7) {
            assert(control.districts[1].services == 69 && hospital.districts[1].services == 29);
            assert(control.districts[1].tension == 33 && hospital.districts[1].tension == 51);
        }
        if (t == 30) {
            assert(control.districts[1].services == 71 && hospital.districts[1].services == 66);
            assert(control.districts[1].tension == 37 && hospital.districts[1].tension == 36);
        }
        if (t == 0 || t == 7 || t == 30)
            for (auto x : {&control, &hospital}) {
                std::cout << "Giorno " << x->day << ", servizi a Carrillos " << x->districts[1].services
                          << ", tensione " << x->districts[1].tension << ", consenso "
                          << x->districts[1].support << ", servizi nazionali " << x->stats().services << '\n';
            }
        control.advance();
        hospital.advance();
    }
    for (std::string bad :
         {"district.1.supply=101", "district.26.support=2", "district.01.services=5", "district.1.tension=-2",
          "district.1.foo=2", "district.1.rumors=55\ndistrict.1.rumors=55"}) {
        std::ofstream(dir / "district.cfg") << bad << '\n';
        assert(!readConfig((dir / "district.cfg").string(), b, error) && b.local[1].services == 15);
    }
    std::ofstream(dir / "district.cfg")
        << "district.1.support=100\ndistrict.24.support=0\n"
           "district.1.rumors=90\ndistrict.1.supply=2\ndistrict.1.tension=90\n";
    assert(readConfig((dir / "district.cfg").string(), b, error));
    World local(b);
    check(local);
    assert(local.stats().bySite != World(a).stats().bySite);
    assert(local.districts[1].support == 100 && local.districts[24].support == 0 &&
           local.districts[1].rumors == 90);
    for (auto &p : local.people)
        if (p.home == 1)
            assert(p.initial == 100 && p.loyalty == 100 && p.need >= 95 && p.fear == 45);
    assert(local.save((dir / "district.sav").string()));
    fs::remove(dir / "district.cfg");
    assert(copy.load((dir / "district.sav").string()) && copy.config.hasLocal() &&
           copy.config.local[1].supply == 2);
    assert(copy.stats().bySite == local.stats().bySite);
    if (argc > 1) {
        assert(copy.load(argv[1]) && !copy.config.hasLocal());
        checkBudget(copy, dir, copy.budget);
    }
    fs::remove_all(dir);
    std::cout << "Verifiche della simulazione superate.\n";
}
