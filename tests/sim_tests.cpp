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
void checkSeparation(const fs::path &dir) {
    auto verify = [](const Separation &s) {
        assert(s.groups > 0 && s.days >= 0);
        assert(s.initial >= 0 && s.initial <= s.groups);
        assert(s.final >= 0 && s.final <= s.groups);
        assert(s.starts >= 0 && s.home >= 0 && s.shelter >= 0);
        assert(s.final == s.initial + s.starts - s.home - s.shelter);
        assert(s.groupDays == s.groups * s.days);
        assert(s.separatedDays >= 0 && s.separatedDays <= s.groupDays);
    };
    Config c;
    std::string error;
    assert(readConfig("scenari/nuclei.cfg", c, error));
    World start(c), off;
    Separation s{1,2,3,4,5,6,7,8,9};
    simulate(off, 1, Policy::Observe, &s);
    assert(s == Separation{} && off.day == 2);
    auto path = (dir / "separation.csv").string();
    assert(!compareSeparations(off.config, 0, 1, path));
    assert(!compareSeparations(c, 3651, 1, path) && !compareSeparations(c, -1, 1, path));
    assert(!compareSeparations(c, 1, 0, path) && !compareSeparations(c, 1, 10001, path));
    assert(!fs::exists(path));

    // Un pendolare resta domiciliato a casa. Spostare due membri nello stesso
    // rifugio, o in due rifugi diversi, cambia invece lo stato del gruppo.
    World fixed = start;
    std::vector<int> members;
    for (size_t i = 0; i < fixed.people.size(); ++i)
        if (fixed.people[i].household == fixed.people.at(21).household)
            members.push_back(int(i));
    assert(members.size() == 3);
    auto snapshot = [&](int expected) {
        simulate(fixed, 0, Policy::Observe, &s);
        verify(s);
        assert(s.groups == 441 && !s.days && !s.separatedDays && !s.starts && !s.home && !s.shelter);
        assert(s.initial == expected && s.final == expected);
    };
    fixed.people[members[0]].district = 9;
    snapshot(0);
    fixed.people[members[0]].displacedDays = 1;
    snapshot(1);
    for (int id : members) {
        fixed.people[id].district = 9;
        fixed.people[id].displacedDays = 1;
    }
    snapshot(0);
    fixed.people[members[2]].district = 8;
    snapshot(1);

    // L'osservatore non cambia ordini, estrazioni, eventi o dati persistenti.
    for (auto policy : {Policy::Observe, Policy::Relief, Policy::Opposition, Policy::Pressure}) {
        World whole = start, plain = start, left = start, right;
        Separation a, b;
        simulate(whole, 90, policy, &s);
        simulate(plain, 90, policy);
        simulate(left, 30, policy, &a);
        assert(left.save((dir / "branch").string()));
        assert(right.load((dir / "branch").string()));
        simulate(right, 60, policy, &b);
        verify(s);
        verify(a);
        verify(b);
        assert(a.final > 0 && a.final == b.initial);
        assert(s.initial == a.initial && s.final == b.final && s.days == a.days + b.days);
        assert(s.starts == a.starts + b.starts && s.home == a.home + b.home);
        assert(s.shelter == a.shelter + b.shelter && s.separatedDays == a.separatedDays + b.separatedDays);
        if (policy == Policy::Observe) {
            assert((a == Separation{441,30,0,202,205,0,3,2751,13230}));
            assert((s == Separation{441,90,0,265,315,40,10,18185,39690}));
        }
        assert(whole.rng == plain.rng && whole.rng == right.rng);
        assert(whole.save((dir / "whole").string()) && plain.save((dir / "plain90").string()));
        assert(right.save((dir / "joined").string()));
        assert(read(dir / "whole") == read(dir / "plain90"));
        assert(read(dir / "whole") == read(dir / "joined"));
    }
    for (bool en : {false,true}) {
        setEnglish(en);
        assert(compareSeparations(c, 0, 1, path));
        std::istringstream input(read(path));
        std::string line;
        std::getline(input, line);
        assert(line == (en ? "seed,policy,households,days,initial,final,starts,reunited_home,reunited_shelter,separated_days,household_days"
                           : "seme,politica,nuclei,giorni,iniziali,finali,inizi,riuniti_casa,riuniti_rifugio,giorni_separati,giorni_nucleo"));
        int rows = 0;
        while (std::getline(input,line)) {
            ++rows;
            assert(line.ends_with(",441,0,0,0,0,0,0,0,0"));
        }
        assert(rows == 4);
    }
    setEnglish(false);
    c.density = 8;
    assert(compareSeparations(c, 3650, 1, path));
    World longRun(c);
    simulate(longRun, 3650, Policy::Observe, &s);
    verify(s);
    assert(s.days == 3650 && longRun.day == 3651);
}
void checkHostingOutlook(const fs::path &dir) {
    Config cfg;
    std::string err;
    assert(readConfig("scenari/ospitalita.cfg", cfg, err));
    World w(cfg);
    assert(World().hostingOutlook(0) == HostingOutlook{});
    auto disabled = cfg;
    disabled.hosting = false;
    assert(World(disabled).hostingOutlook(0) == HostingOutlook{});
    assert(w.hostingOutlook(-1) == HostingOutlook{} && w.hostingOutlook(26) == HostingOutlook{});
    assert((w.hostingOutlook(0) == HostingOutlook{true, 7, 0, {}}));
    w.advance(30);
    const auto path = (dir / "hosting-outlook").string();
    assert(w.save(path));
    const auto before = read(path);
    auto result = w.hostingOutlook(0);
    assert(result.available && result.days == 7 && result.members == 16);
    auto totals = [](HostingBranch branch) {
        branch.paths.clear();
        return branch;
    };
    assert((totals(result.branches[0]) == HostingBranch{true, 0, 9291, 112, 1, 0, 16}));
    assert((totals(result.branches[1]) == HostingBranch{true, 9, 7669, 64, 44, 0, 16}));
    assert(w.save(path) && read(path) == before);
    World other;
    other.setEnglish(!w.english);
    assert(other.load(path) && other.hostingOutlook(0) == result);

    // L'ordine pendente sullo stesso centro deve essere già nel ramo base.
    assert(other.order(2, 3, 0));
    auto pending = other.hostingOutlook(0);
    auto expected = result.branches[1];
    expected.cost = 0;
    assert(pending.branches[0] == expected);
    assert((pending.branches[1] == HostingBranch{false, 9}));
    other = w;
    other.budget = 8;
    assert((other.hostingOutlook(0).branches[1] == HostingBranch{false, 9}));
    other = w;
    other.day = 999999;
    auto last = other.hostingOutlook(0);
    assert(last.days == 1 && last.members == 16 && last.branches[1].available);
    last.branches[1].cost = 0;
    assert(last.branches[1] == last.branches[0]);
    for (const auto &person : last.branches[0].paths) {
        assert(person.days[0].district == 0 && person.days[1].district >= 0);
        for (int j = 2; j < 8; ++j)
            assert(person.days[j] == HostingDay{});
    }
    other.day = 1000000;
    assert(other.hostingOutlook(0) == HostingOutlook{});
    other.day = 0;
    assert(other.hostingOutlook(0) == HostingOutlook{});

    // Verifica da partite reali. Il gruppo si sceglie una volta, poi si
    // ritrova ogni persona ovunque si trovi, anche se ha terminato l'episodio.
    bool atThreshold = false, returned = false, departedAgain = false;
    for (int day : {31, 56, 60, 74}) {
        w.advance(day - w.day);
        for (int d = 0; d < 26; ++d) {
            auto forecast = w.hostingOutlook(d);
            std::vector<int> ids;
            for (int i = 0; i < int(w.people.size()); ++i)
                if (w.people[i].district == d && w.people[i].displacedDays)
                    ids.push_back(i);
            assert(forecast.members == int(ids.size()));
            if (ids.empty()) {
                assert(!forecast.branches[0].available && !forecast.branches[1].available);
                continue;
            }
            World copy = w;
            HostingBranch actual{true};
            std::vector<bool> home(w.people.size());
            for (int j = 0; j < 7; ++j) {
                copy.advance();
                for (int i : ids) {
                    const auto &p = copy.people[i];
                    actual.needSum += p.need;
                    actual.highNeedDays += p.need >= 69;
                    atThreshold |= p.need == 68;
                    actual.hostedDays += p.hostPartner >= 0 && p.displacedDays > 0;
                    if (!p.displacedDays)
                        home[i] = true;
                }
            }
            for (int i : ids) {
                const auto &p = copy.people[i];
                actual.returned += home[i];
                actual.finalDisplaced += p.displacedDays > 0;
                returned |= home[i];
                departedAgain |= home[i] && p.displacedDays > 0;
            }
            assert(actual == totals(forecast.branches[0]));
        }
    }
    assert(atThreshold && returned && departedAgain);
}
void checkLoadOutlook(const fs::path &dir) {
    Config cfg;
    std::string err;
    assert(readConfig("scenari/carico.cfg", cfg, err));
    World w(cfg);
    assert(World().loadOutlook(0) == LoadOutlook{});
    cfg.hostLoad = false;
    assert(World(cfg).loadOutlook(0) == LoadOutlook{});
    assert(w.loadOutlook(-1) == LoadOutlook{} && w.loadOutlook(26) == LoadOutlook{});

    // Anche senza sfollati oggi la popolazione del centro può cambiare.
    auto first = w.loadOutlook(2);
    assert(first.available && first.days == 7);
    for (const auto &b : first.branches) {
        assert(b.available && b.days[0].households > 0);
        assert(!b.days[0].displaced && !b.days[0].active && !b.days[0].blocked && !b.days[0].free);
    }
    w.advance(30);
    auto path = (dir / "load-outlook").string();
    assert(w.save(path));
    const auto before = read(path);
    auto result = w.loadOutlook(2);
    assert(result.available && result.days == 7);
    const auto &base = result.branches[0], &relief = result.branches[1];
    assert(base.available && !base.cost && relief.available && relief.cost == 9);
    assert((base.days[0] == LoadDay{15, 64, 2, 12, 0, 12, 10, 788}));
    assert(relief.days[0] == base.days[0]);
    assert((base.days[7] == LoadDay{15, 80, 0, 0, 0, 18, 18, 1430}));
    assert((relief.days[7] == LoadDay{15, 85, 4, 10, 0, 18, 14, 982}));
    assert((relief.days[5] == LoadDay{15, 85, 3, 8, 1, 18, 15, 794}));
    assert(w.save(path) && read(path) == before);
    World other;
    other.setEnglish(!w.english);
    assert(other.load(path) && other.loadOutlook(2) == result);

    // L'ordine confermato diventa un impegno anche nella prima copia.
    assert(other.order(2, 3, 2));
    auto pending = other.loadOutlook(2);
    auto expected = relief;
    expected.cost = 0;
    assert(pending.branches[0] == expected);
    assert((pending.branches[1] == LoadBranch{false, 9}));
    other = w;
    other.budget = 8;
    assert((other.loadOutlook(2).branches[1] == LoadBranch{false, 9}));
    other = w;
    other.day = 999999;
    auto last = other.loadOutlook(2);
    assert(last.days == 1 && last.branches[1].available);
    for (const auto &b : last.branches) {
        assert(b.days[0] == base.days[0] && b.days[1].households == 15);
        for (int j = 2; j < 8; ++j)
            assert(b.days[j] == LoadDay{});
    }
    other.day = 1000000;
    assert(other.loadOutlook(2) == LoadOutlook{});
    other.day = 0;
    assert(other.loadOutlook(2) == LoadOutlook{});

    // Verifica da partite reali per tutti i centri. Qui gli attivi si
    // contano dalle coppie e gli scoperti dai legami, senza usare hostDelta.
    for (int d = 0; d < 26; ++d) {
        auto f = w.loadOutlook(d);
        for (int b = 0; b < 2; ++b) {
            World trial = w;
            if (b)
                assert(trial.order(2, 3, d));
            assert(f.branches[b].available);
            for (int day = 0; day <= 7; ++day) {
                if (day)
                    trial.advance();
                LoadDay actual;
                int resting = 0, low = 0;
                for (const auto &p : trial.people) {
                    if (p.home == d && p.household >= 0 && &p == &trial.people[p.household]) {
                        ++actual.households;
                        actual.load += p.hostLoad;
                        actual.blocked += p.hostChoice == 2;
                        actual.free += p.hostChoice == 3;
                    }
                    if (p.district != d)
                        continue;
                    if (!p.displacedDays) {
                        actual.active += p.hostPartner >= 0;
                        continue;
                    }
                    ++actual.displaced;
                    actual.need += p.need;
                    if (p.hostPartner < 0) {
                        ++actual.unmet;
                        resting += p.hostRest > 0;
                        low += !p.hostRest && p.need < 45;
                    }
                }
                assert(actual == f.branches[b].days[day]);
                assert(actual.displaced == actual.active + actual.unmet);
                if (d == 2 && b == 1 && day == 5)
                    assert(resting == 10 && low == 5);
            }
        }
    }
}

void checkHostLoad(const fs::path &dir) {
    Config cfg;
    std::string err;
    assert(readConfig("scenari/carico.cfg", cfg, err) && cfg.hostLoad && cfg.hosting);
    for (auto line : {"hosting=0", "host_load=2", "host_load=1\nhost_load=1", "households=0"}) {
        const auto invalid = (dir / "load.cfg").string();
        std::ofstream(invalid) << line << '\n';
        assert(!readConfig(invalid, cfg, err) && cfg.hosting && cfg.hostLoad);
    }
    const auto path = (dir / "host-load").string(), copy = (dir / "host-copy").string();
    auto control = cfg;
    control.hostLoad = false;
    World legacy(control);
    legacy.advance(30);
    assert(legacy.save(path) && read(path).starts_with("SAO_11 "));
    World w(cfg);
    assert(w.load(path) && !w.config.hostLoad && w.save(copy) && read(path) == read(copy));
    bool renewal = false, crossing = false, maxLoad = false;
    for (bool combined : {false, true}) {
        cfg.households = combined ? 1 : 2;
        cfg.coordination = cfg.provenance = cfg.mutual = cfg.shifts = combined;
        w = World(cfg);
        assert(w.save(path) && read(path).starts_with("SAO_12 "));
        World restored;
        assert(restored.load(path) && restored.config.hostLoad);
        for (int day = 2; day <= 31; ++day) {
            const auto prior = w.people;
            w.advance();
            std::vector<int> active(w.people.size());
            std::vector<bool> free(w.people.size());
            for (const auto &p : w.people) {
                if (p.household < 0)
                    continue;
                if (p.hostDelta == 2)
                    active[p.household] = p.hostDays;
                if (p.home == p.district && !p.hostRest && !p.hostDays && !p.displacedDays &&
                    (combined ? p.aidBefore : p.need) <= 55)
                    free[p.household] = true;
            }
            std::array<int, 5> choices{}, local{};
            for (int id = 0; id < int(w.people.size()); ++id) {
                const auto &p = w.people[id];
                if (p.household != id) {
                    assert(!p.hostLoad && !p.hostChoice);
                    continue;
                }
                const int old = prior[id].hostLoad;
                const int choice = active[id] ? 1 : !free[id] ? 4 : old >= 4 ? 2 : 3;
                assert(p.hostChoice == choice && p.hostLoad == std::max(0, old + (active[id] ? 2 : -1)));
                assert(active[id] != 1 || old < 4);
                renewal |= old >= 4 && active[id] > 1;
                crossing |= choice == 2 && p.hostLoad == 3;
                maxLoad |= p.hostLoad == 9;
                ++choices[choice];
                if (p.home == 2)
                    ++local[choice];
            }
            if (!combined && day == 31) {
                assert((choices == std::array<int, 5>{0, 185, 107, 44, 105}));
                assert((local == std::array<int, 5>{0, 2, 12, 0, 1}));
                assert(w.people[134].hostChoice == 2 && w.people[134].hostLoad == 3);
            }
        }
        assert(w.save(path));
        restored.setEnglish(!w.english);
        assert(restored.load(path) && restored.english != w.english && restored.config.hostLoad);
        restored.setEnglish(w.english);
        assert(restored.save(copy) && read(path) == read(copy));
        if (!combined) {
            auto bad = w;
            bad.people[0].hostLoad = 1;
            assert(!bad.save(path));
            for (int value : {-1, 2, 9, 10, 11}) {
                bad = w;
                bad.people[134].hostLoad = value;
                assert(!bad.save(path));
            }
            bad = w;
            bad.people[134].hostChoice = 3;
            assert(!bad.save(path));
            const auto archive = read(path);
            auto body = archive.substr(archive.find('\n') + 1);
            body.resize(body.size() - 10);
            unsigned hash = 2166136261u;
            for (unsigned char ch : body)
                hash = (hash ^ ch) * 16777619u;
            std::ofstream(copy, std::ios::binary) << "SAO_12 " << hash << '\n' << body;
            assert(!restored.load(copy) && restored.save(copy) && read(copy) == archive);
        }
        w.advance(60);
        restored.advance(60);
        assert(w.save(path) && restored.save(copy) && read(path) == read(copy));
    }
    assert(renewal && crossing && maxLoad);
}
void checkHostingPaths(const fs::path &dir) {
    Config cfg;
    std::string err;
    assert(readConfig("scenari/ospitalita.cfg", cfg, err));
    const auto path = (dir / "hosting-paths").string();
    for (unsigned seed : {38007u, 38019u}) {
        cfg.seed = seed;
        World w(cfg);
        w.advance(30);
        const int d = seed == 38007 ? 9 : 1;
        assert(w.save(path));
        const auto bytes = read(path);
        auto result = w.hostingOutlook(d);
        assert(w.save(path) && bytes == read(path));
        World restored;
        restored.setEnglish(!w.english);
        assert(restored.load(path) && restored.hostingOutlook(d) == result);
        assert(result.members == (d == 9 ? 17 : 18));
        for (int order = 0; order <= 1; ++order) {
            World trial = w;
            const auto &branch = result.branches[order];
            assert(branch.available && int(branch.paths.size()) == result.members);
            if (order)
                assert(trial.order(2, 3, d));
            // Ricostruire tutte le chiusure giocando i due rami dal salvataggio.
            int need = 0, high = 0, hosted = 0, final = 0;
            std::vector<int> returned;
            for (int day = 0; day <= result.days; ++day) {
                if (day)
                    trial.advance();
                int previous = -1;
                for (const auto &route : branch.paths) {
                    const int id = route.person;
                    assert(id > previous && w.people.at(id).displacedDays && w.people.at(id).district == d);
                    previous = id;
                    const auto &p = trial.people[id];
                    const auto &s = route.days[day];
                    assert((s == HostingDay{p.district, p.need, p.displacedDays > 0,
                                            p.hostPartner >= 0 && p.displacedDays > 0}));
                    if (!day)
                        continue;
                    need += s.need;
                    high += s.need >= 69;
                    hosted += s.hosted;
                    if (!s.displaced && route.days[day - 1].displaced &&
                        std::find(returned.begin(), returned.end(), id) == returned.end())
                        returned.push_back(id);
                    final += day == result.days && s.displaced;
                }
            }
            assert(need == branch.needSum && high == branch.highNeedDays && hosted == branch.hostedDays);
            assert(int(returned.size()) == branch.returned && final == branch.finalDisplaced);
            if (d == 9) {
                assert((returned == std::vector<int>{434, 447, 449}));
                const auto &miguel = branch.paths.front();
                assert(miguel.person == 434 && miguel.days[2].displaced && !miguel.days[3].displaced);
                assert((miguel.days[3] == HostingDay{8, 69, false, false}));
                assert((miguel.days[5] == HostingDay{order ? 24 : 0, 67, true, true}));
                assert((miguel.days[7] == HostingDay{order ? 24 : 0, order ? 74 : 75, true, false}));
            } else if (order) {
                assert(returned.empty() && branch.finalDisplaced == 18);
            } else {
                assert((returned == std::vector<int>{690, 708, 718}));
                assert(branch.finalDisplaced == 15);
            }
        }
        w.budget = 0;
        const auto unavailable = w.hostingOutlook(d);
        assert(unavailable.branches[0].paths == result.branches[0].paths);
        assert(unavailable.branches[1].paths.empty());
    }
}
void checkHosting(const fs::path &dir) {
    Config c;
    std::string err;
    assert(readConfig("scenari/ospitalita.cfg", c, err) && c.hosting && c.households == 2);
    for (auto key : {"sandbox", "contacts", "households", "hosting"}) {
        const auto bad = (dir / "hosting.cfg").string();
        std::ofstream(bad) << key << "=" << (std::string(key) == "hosting" ? 2 : 0)
                           << (std::string(key) == "hosting" ? "\n" : "\nhosting=1\n");
        assert(!readConfig(bad, c, err) && c.hosting);
    }
    const auto a = (dir / "host-a").string(), b = (dir / "host-b").string();
    for (bool combined : {false, true}) {
        c.mutual = c.shifts = c.provenance = c.coordination = combined;
        c.households = combined ? 1 : 2;
        World w(c);
        assert(w.save(a) && read(a).starts_with("SAO_11 "));
        for (int day = 2; day <= 31; ++day) {
            World before = w;
            w.advance();
            int balance = 0;
            std::vector<bool> used(w.people.size());
            for (int i = 0; i < int(w.people.size()); ++i) {
                const auto &p = w.people[i], &old = before.people[i];
                assert(p.hostTotal == old.hostTotal + (p.hostPartner >= 0));
                if (old.hostRest > 1)
                    assert(p.hostRest == old.hostRest - 1 && p.hostDays == 0);
                if (old.hostDays == 3 || (old.hostDays && !p.hostDays))
                    assert(p.hostRest == 2 && p.hostPartner == -1);
                if (p.hostPartner < 0)
                    continue;
                assert(p.hostDays == old.hostDays + 1 && p.hostDays <= 3);
                assert(!old.hostDays || p.hostPartner == old.hostPartner);
                const auto &q = w.people.at(p.hostPartner);
                assert(q.hostPartner == i && q.hostDelta == -p.hostDelta && p.district == q.district);
                int need = (combined ? p.aidBefore : p.need) - p.hostDelta;
                if (p.hostDelta == 2) {
                    assert(p.home == p.district && !p.displacedDays && need <= 55);
                    assert(!used.at(p.household));
                    used[p.household] = true;
                } else
                    assert(p.hostDelta == -2 && p.displacedDays && need >= 45);
                balance += p.hostDelta;
            }
            assert(balance == 0);
        }
        assert(w.save(a));
        int id = -1, active = 0, rest = 0, total = 0, local = 0;
        for (int i = 0; i < int(w.people.size()); ++i) {
            const auto &p = w.people[i];
            rest += p.hostRest > 0;
            total += p.hostTotal;
            if (p.hostDelta == 2) {
                ++active;
                local += p.district == 0;
                id = i;
            }
        }
        if (!combined)
            assert(active == 219 && local == 15 && total == 4996 && rest == 162);
        assert(id >= 0);
        World bad = w;
        bad.people[id].hostPartner = id;
        assert(!bad.save(a));
        bad = w;
        bad.people[id].hostRest = 1;
        assert(!bad.save(a));
        bad = w;
        ++bad.people[id].hostTotal;
        assert(!bad.save(a));
        World resumed;
        resumed.setEnglish(!w.english);
        assert(resumed.load(a) && resumed.config.hosting);
        resumed.setEnglish(w.english);
        assert(resumed.save(b) && read(a) == read(b));
        w.advance(60);
        resumed.advance(60);
        assert(w.save(a) && resumed.save(b) && read(a) == read(b));
    }
}
void checkFlows() {
    Config cfg;
    std::string err;
    assert(readConfig("scenari/turni.cfg", cfg, err));
    cfg.seed = 37030;
    World start(cfg);
    start.advance(38);
    constexpr int d = 3;
    assert(start.day == 39 && start.districts[d].name == "Morelos");
    auto report = start.responseOutlook(d);
    assert((report.flows[0] == DisplacementFlow{8, 0, 0, 0, 0, 8}));
    assert((report.flows[1] == DisplacementFlow{8, 16, 0, 0, 0, 24}));
    assert(report.flows[1] == report.flows[2]);
    std::vector<int> mediated;
    for (int i = 0; i < 3; ++i) {
        World trial = start;
        if (i)
            assert(trial.order(i == 1 ? 0 : 2, i == 1 ? 5 : 3, d));
        trial.advance(7);
        std::array<int, 26> origins{};
        // Controllo indipendente tramite gli episodi registrati nel diario.
        std::vector<int> ids;
        for (int id = 0; id < int(trial.people.size()); ++id) {
            const auto &p = trial.people[id];
            for (const auto &e : p.evacuations)
                if (e.shelter == d && e.departed > start.day) {
                    assert(e.departed == 41 && !e.returned);
                    ++origins.at(e.origin);
                    ids.push_back(id);
                }
        }
        if (i == 1)
            mediated = ids;
        if (i == 2)
            assert(ids == mediated);
        assert(origins[10] == (i ? 8 : 0) && origins[22] == (i ? 4 : 0));
        assert(origins[7] == (i ? 3 : 0) && origins[20] == (i ? 1 : 0));
        assert(std::accumulate(origins.begin(), origins.end(), 0) == report.flows[i].arrivals);
        assert(report.branches[i].displaced == (i ? 24 : 8));
    }
    start.budget = 0;
    for (int i : {1, 2})
        assert(start.responseOutlook(d).flows[i] == DisplacementFlow{});

    // Stesso riferimento senza ordini in tutti i centri. Gli spostamenti
    // tra rifugi si compensano e non modificano il totale dell'isola.
    cfg.seed = 1994;
    World w(cfg);
    w.advance(56);
    auto final = w;
    final.advance(7);
    int in = 0, out = 0, arrivals = 0, returns = 0;
    for (int district = 0; district < 26; ++district) {
        auto fore = w.responseOutlook(district);
        for (int i = 0; i < 3; ++i) {
            const auto &f = fore.flows[i];
            assert(fore.branches[i].available && f.initial == w.districts[district].displaced);
            const int end = fore.branches[i].displaced;
            assert(f.initial + f.arrivals + f.transfersIn - f.returns - f.transfersOut == end);
            assert(f.unique >= std::max(f.initial, end) && f.unique <= f.initial + f.arrivals + f.transfersIn);
        }
        auto f = fore.flows[0];
        arrivals += f.arrivals;
        returns += f.returns;
        in += f.transfersIn;
        out += f.transfersOut;
        int distinct = 0;
        for (const auto &p : final.people)
            distinct += std::any_of(p.evacuations.begin(), p.evacuations.end(), [&](const Evacuation &e) {
                return e.shelter == district && (!e.returned || e.returned > w.day);
            });
        assert(f.unique == distinct);
    }
    assert(in == out && w.stats().displaced + arrivals - returns == final.stats().displaced);
    // Los Verado, due persone già contate ricominciano un episodio.
    World repeat(cfg);
    repeat.advance(55);
    auto again = repeat.responseOutlook(9);
    assert((again.flows[0] == DisplacementFlow{19, 6, 0, 11, 0, 23}));
    assert(again.branches[0].displaced == 14);
    repeat.day = 999999;
    assert(repeat.responseOutlook(9).days == 1);
}
void checkResponse(const fs::path &dir) {
    Config cfg;
    std::string err;
    assert(readConfig("scenari/turni.cfg", cfg, err));
    World w(cfg);
    assert(World().responseOutlook(0) == ResponseOutlook{});
    assert(w.responseOutlook(-1) == ResponseOutlook{});
    assert(w.responseOutlook(26) == ResponseOutlook{});
    assert(w.responseOutlook(25).available);
    w.advance(42);
    assert(w.responseOutlook(0).branches[0].transitions == 1);
    w.advance();
    const int d = 12;
    assert(w.day == 44 && w.transitions == 1 && w.districts[d].tension == 87);
    for (int i = 0; i < 26; ++i)
        assert(w.districts[i].tension <= 87 && (i >= d || w.districts[i].tension < 87));
    auto path = (dir / "response").string();
    assert(w.save(path));
    const auto bytes = read(path);
    auto report = w.responseOutlook(d);
    assert(report.available && report.days == 7);
    assert((report.branches[0] == ResponseBranch{true, 0, 588, 44, 17, 36, 0}));
    assert((report.branches[1] == ResponseBranch{true, 7, 504, 49, 17, 35, 0}));
    assert((report.branches[2] == ResponseBranch{true, 9, 546, 52, 17, 36, 0}));
    assert(w.save(path) && read(path) == bytes);
    World other;
    other.setEnglish(!w.english);
    assert(other.load(path) && other.responseOutlook(d) == report);

    // Impartire davvero l'ordine su una copia deve riprodurre le chiusure.
    // Verificare anche la risoluzione di missioni precedentemente impegnate.
    World pending = w;
    assert(pending.order(0, 5, d));
    auto busy = pending.responseOutlook(d);
    assert((busy.branches[1] == ResponseBranch{false, 7}));
    assert(busy.branches[2].available);
    auto baseline = report.branches[1];
    baseline.cost = 0;
    assert(busy.branches[0] == baseline);
    pending.budget = 0;
    assert((pending.responseOutlook(d).branches[2] == ResponseBranch{false, 9}));

    int failed = 0;
    for (int district = 0; district < 26; ++district) {
        const auto forecast = w.responseOutlook(district);
        for (int branch = 1; branch <= 2; ++branch) {
            World trial = w;
            const int agent = branch == 1 ? 0 : 2;
            assert(trial.order(agent, branch == 1 ? 5 : 3, district));
            ResponseBranch expected{true, w.budget - trial.budget};
            const int due = trial.agents[agent].busy;
            for (int j = 1; j <= 7; ++j) {
                trial.advance();
                expected.tensionSum += trial.districts[district].tension;
                if (due == j && trial.agents[agent].busy)
                    ++failed;
            }
            expected.services = trial.districts[district].services;
            expected.displaced = trial.districts[district].displaced;
            expected.trust = trial.trust;
            expected.transitions = trial.transitions - w.transitions;
            assert(forecast.branches[branch] == expected);
        }
    }
    // Le copie con lo stesso stato casuale e la stessa durata possono
    // riuscire tutte. Cercare una missione fallita sui semi di sviluppo.
    for (unsigned seed = 1994; seed <= 2001 && !failed; ++seed) {
        cfg.seed = seed;
        World start(cfg);
        for (int day = 1; day <= 91 && !failed; ++day, start.advance()) {
            if (day > 1 && day % 10 && day != 43 && day != 44 && day != 74 && day != 91)
                continue;
            auto place = std::max_element(start.districts.begin(), start.districts.end(),
                [](const District &a, const District &b) { return a.tension < b.tension; });
            const int district = int(place - start.districts.begin());
            World trial = start;
            assert(trial.order(0, 5, district));
            int sum = 0;
            const int due = trial.agents[0].busy;
            for (int j = 1; j <= 7; ++j) {
                trial.advance();
                sum += trial.districts[district].tension;
                if (due == j && trial.agents[0].statusId >= 2)
                    ++failed;
            }
            if (failed)
                assert(start.responseOutlook(district).branches[1].tensionSum == sum);
        }
    }
    assert(failed > 0);
    // Con un solo giorno residuo i due incarichi restano pendenti.
    w.day = 999999;
    auto last = w.responseOutlook(d);
    assert(last.available && last.days == 1);
    for (auto line : last.branches) {
        line.cost = 0;
        assert(line == last.branches[0]);
    }
    w.day = 1000000;
    assert(w.responseOutlook(d) == ResponseOutlook{});
    w.day = 0;
    assert(w.responseOutlook(d) == ResponseOutlook{});
}
void checkHandovers(const fs::path &dir) {
    auto snapshot = [](const Stats &s) {
        return std::array{s.day, s.support, s.tension, s.services, s.rumors, s.displaced, s.legitimacy,
                          s.budget, s.pacts, s.transitions, s.bySite, s.trade, s.trust, s.civilian};
    };
    auto details = [](const Stats &s) {
        return std::array{s.day, s.civilian, s.services, s.tension, s.displaced, s.legitimacy};
    };
    Config cfg;
    std::string err;
    assert(readConfig("scenari/turni.cfg", cfg, err));
    World w(cfg);
    assert(w.handovers().empty());
    w.advance(42);
    assert(w.day == 43 && w.handovers().empty());
    w.advance();
    auto first = w.handovers();
    assert(first.size() == 1 && first[0].rows[1].day == 44);
    assert(snapshot(first[0].rows[2]) == snapshot(Stats{}));
    assert(snapshot(first[0].rows[3]) == snapshot(Stats{}));
    w.advance(6);
    assert(!w.handovers()[0].rows[2].day);
    w.advance();
    assert(w.handovers()[0].rows[2].day == 51);
    w.advance(31);
    assert(w.day == 82 && w.transitions == 2);
    const auto path = (dir / "handovers").string();
    assert(w.save(path));
    const auto before = read(path);
    const auto reports = w.handovers();
    assert(reports.size() == 2);
    const auto &old = reports[1].rows;
    assert((details(old[0]) == std::array{43, 0, 47, 71, 477, 29}));
    assert((details(old[1]) == std::array{44, 1, 47, 71, 478, 58}));
    assert((details(old[2]) == std::array{51, 1, 44, 76, 484, 44}));
    assert((details(old[3]) == std::array{74, 1, 41, 80, 496, 18}));
    const auto &recent = reports[0].rows;
    assert(snapshot(recent[0]) == snapshot(old[3]));
    assert((details(recent[1]) == std::array{75, 0, 40, 81, 497, 58}));
    assert((details(recent[2]) == std::array{82, 0, 40, 79, 501, 44}));
    assert(snapshot(recent[3]) == snapshot(Stats{}));
    assert(w.save(path) && read(path) == before);
    World other;
    other.setEnglish(!w.english);
    assert(other.load(path));
    const auto restored = other.handovers();
    assert(restored.size() == reports.size());
    for (size_t i = 0; i < reports.size(); ++i)
        for (size_t j = 0; j < 4; ++j)
            assert(snapshot(restored[i].rows[j]) == snapshot(reports[i].rows[j]));
    other.setEnglish(w.english);
    assert(other.save(path) && read(path) == before);
    other.config.sandbox = false;
    assert(other.handovers().empty());

    // Il giorno del cambio deve essere preceduto da una chiusura esatta.
    // Una lacuna nella finestra successiva lascia assente solo quella data.
    World gap = w;
    std::erase_if(gap.history, [](const Stats &s) { return s.day == 51; });
    auto incomplete = gap.handovers();
    assert(incomplete.size() == 2 && !incomplete[1].rows[2].day && incomplete[1].rows[3].day == 74);
    std::erase_if(gap.history, [](const Stats &s) { return s.day == 74; });
    incomplete = gap.handovers();
    assert(incomplete.size() == 1 && incomplete[0].rows[1].day == 44 && !incomplete[0].rows[3].day);
    gap = w;
    gap.history.erase(gap.history.begin(), gap.history.begin() + 43);
    assert(gap.transitions == 2 && gap.handovers().size() == 1 && gap.handovers()[0].rows[1].day == 75);
    // Nessuna lettura oltre il giorno corrente, anche con una serie incoerente.
    gap = w;
    gap.day = 50;
    incomplete = gap.handovers();
    assert(incomplete.size() == 1 && !incomplete[0].rows[2].day && !incomplete[0].rows[3].day);
    gap.history.clear();
    assert(gap.handovers().empty());
    auto row = [](int date, int transitions, int civilian) {
        Stats value{};
        value.day = date;
        value.transitions = transitions;
        value.civilian = civilian;
        return value;
    };
    // Le chiusure successive includono anche altri passaggi di potere.
    gap.day = 40;
    gap.history = {row(9, 3, 1), row(10, 4, 0), row(16, 4, 0), row(17, 5, 1), row(40, 6, 0)};
    const auto extra = gap.handovers();
    assert(extra.size() == 2 && extra[0].rows[1].day == 17 && extra[1].rows[1].day == 10);
    assert(extra[1].rows[2].transitions == 5 && extra[1].rows[3].transitions == 6);
    // Sola inversione, solo incremento, salto e data ambigua non bastano.
    gap.history = {row(1, 0, 0), row(2, 0, 1), row(3, 1, 1), row(4, 3, 0), row(5, 4, 1), row(5, 4, 1)};
    assert(gap.handovers().empty());
    // Estremo sintetico di 7.300 giorni, un cambio per giorno, calendario esaurito.
    gap.history.clear();
    gap.day = 1000000;
    for (int i = 0; i < 7300; ++i)
        gap.history.push_back(row(1000000 - 7299 + i, 100 + i, i % 2));
    const auto full = gap.handovers();
    assert(full.size() == 7299 && full.front().rows[1].day == gap.day);
    for (size_t i = 0; i < full.size(); ++i) {
        int date = gap.day - int(i);
        const auto &r = full[i].rows;
        assert(r[0].day == date - 1 && r[1].day == date);
        assert(r[2].day == (i >= 7 ? date + 7 : 0));
        assert(r[3].day == (i >= 30 ? date + 30 : 0));
    }
}
void checkBulletin(const fs::path &dir) {
    Config cfg;
    std::string err;
    assert(readConfig("scenari/bollettino.cfg", cfg, err) && cfg.bulletin && cfg.sandbox);
    const auto path = (dir / "bulletin").string(), copy = (dir / "bulletin-copy").string();
    for (auto line : {"sandbox=0\nbulletin=1", "bulletin=2", "bulletin=1\nbulletin=1"}) {
        std::ofstream(path) << line << '\n';
        assert(!readConfig(path, cfg, err) && cfg.bulletin && cfg.sandbox);
    }
    Config invalid;
    invalid.bulletin = true;
    bool refused = false;
    try { World unexpected(invalid); } catch (const std::invalid_argument &) {refused = true;}
    assert(refused);
    World w(cfg);
    const auto initial = w.bulletins;
    assert((initial[6] == Bulletin{1,92,{69,58,37,34,0,88}}));
    auto bad=w;
    bad.bulletins[6].estimates[0]++;
    assert(!bad.save(path));
    w.advance(2);
    assert(initial==w.bulletins && w.report(6).services==40 && w.reportBounds(6).exact);
    assert(w.save(path) && read(path).starts_with("SAO_14 "));
    const auto original=read(path);
    World restored;
    restored.setEnglish(!w.english);
    assert(restored.load(path) && restored.config.bulletin && restored.bulletins==initial && restored.english!=w.english);
    restored.setEnglish(w.english);
    assert(restored.save(copy)&&read(copy)==original);
    // Data incoerente con controllo d'integrità ricalcolato.
    auto body=original.substr(original.find('\n')+1);
    auto last=body.rfind('\n',body.size()-2)+1;
    body[last]='2';
    unsigned hash=2166136261u;
    for(unsigned char ch:body)hash=(hash^ch)*16777619u;
    std::ofstream(copy,std::ios::binary)<<"SAO_14 "<<hash<<'\n'<<body;
    assert(!restored.load(copy)&&restored.save(copy)&&read(copy)==original);
    bad=w;bad.bulletins[2].day=3;assert(!bad.save(path));
    bad=w;bad.bulletins[2].intel=101;assert(!bad.save(path));
    bad=w;bad.bulletins[2].estimates[5]=-1;assert(!bad.save(path));
    w.advance();restored.advance();
    assert(w.bulletins[6].day==4 && w.save(path)&&restored.save(copy)&&read(path)==read(copy));
    for(bool full:{false,true}){
        Config c=cfg;
        c.coordination=c.contacts=c.provenance=c.mutual=c.shifts=c.hosting=c.hostLoad=c.review=full;
        c.households=full?2:0;
        World lab(c);c.bulletin=false; World legacy(c);
        assert(lab.order(0,0,3)&&legacy.order(0,0,3));
        for(int day=1;day<=30;++day){
            auto previous=lab.bulletins;
            if(day>1){lab.advance();legacy.advance();}
            assert(lab.rng==legacy.rng&&lab.budget==legacy.budget);
            if((day-1)%3==0){
                auto view=legacy;
                view.config.sandbox=false;
                for(int d=0;d<26;++d){
                    auto x=view.report(d);
                    assert((lab.bulletins[d]==Bulletin{day,x.intel,{x.support,x.tension,x.services,x.supply,x.damage,x.rumors}}));
                }
            } else assert(previous==lab.bulletins);
        }
        assert(lab.save(path)&&restored.load(path)&&restored.config.bulletin&&restored.config.review==full);
        assert(legacy.save(path)&&read(path).starts_with(full?"SAO_13 ":"SAO_3 "));
        assert(restored.load(path)&&!restored.config.bulletin&&restored.save(copy)&&read(copy)==read(path));
        // Al netto dei soli dati del bollettino, identità dell'intero archivio.
        lab.config.bulletin=false;lab.bulletins={};
        assert(lab.save(copy)&&read(copy)==read(path));
    }
}

void checkReportBounds(const fs::path &dir) {
    Config cfg;
    std::string err;
    assert(readConfig("scenari/sao.cfg", cfg, err));
    World w(cfg);
    assert(w.reportBounds(-1) == ReportBounds{} && w.reportBounds(26) == ReportBounds{});
    const auto path = (dir / "report-bands").string();
    assert(w.save(path));
    const auto before = read(path);
    auto sample = w.reportBounds(6);
    assert(sample.available && !sample.exact && sample.intel == 92);
    const std::array<ReportBand, 6> expected{{{69, 68, 70}, {41, 40, 42}, {54, 53, 55},
                                                {53, 52, 54}, {1, 0, 2}, {51, 50, 52}}};
    assert(sample.bands == expected);
    auto values = [](const District &d) {
        return std::array<int, 6>{d.support, d.tension, d.services, d.supply, d.damage, d.rumors};
    };
    // Nessuna traccia nella partita, anche dopo più letture o con ordini attivi.
    for (int i = 0; i < 26; ++i)
        assert(w.reportBounds(i) == w.reportBounds(i));
    assert(w.save(path) && read(path) == before);
    assert(w.order(0, 0, 3) && w.save(path));
    const auto ordered = read(path);
    World clean;
    assert(clean.load(path));
    for (int i = 0; i < 26; ++i)
        assert(w.reportBounds(i).available);
    assert(w.save(path) && read(path) == ordered);
    w.advance(10);
    clean.advance(10);
    assert(w.save(path) && clean.save((dir / "report-clean").string()));
    assert(read(path) == read(dir / "report-clean"));

    // Tutte le coppie di qualità e voci reali. Ricostruire il limite
    // dai soli valori pubblici, provando gli estremi di ogni ipotesi.
    for (bool exact : {false, true}) {
        cfg.sandbox = exact;
        World lab(cfg);
        auto &d = lab.districts[6];
        d.support = d.supply = 0;
        d.services = d.tension = 100;
        bool lower = false, upper = false, wider = false;
        for (int quality = 0; quality <= 100; ++quality)
            for (int rumors = 0; rumors <= 100; ++rumors) {
                d.intel = quality;
                d.rumors = rumors;
                d.damage = 100 - rumors;
                const auto actual = values(d), shown = values(lab.report(6));
                auto r = lab.reportBounds(6);
                assert(r.available && r.exact == exact && r.intel == quality);
                int maxError = 0;
                for (int h = 100; h >= 0; --h) {
                    const int e = (100 - quality) * (80 + h) / 650;
                    if (h - e <= shown[5] && shown[5] <= h + e) {
                        maxError = e;
                        break;
                    }
                }
                const int damageError = (100 - quality) * (80 + shown[5]) / 650;
                for (int j = 0; j < 6; ++j) {
                    int e = exact ? 0 : j == 4 ? damageError : maxError;
                    const auto &b = r.bands[j];
                    assert(b.estimate == shown[j] && b.low == std::max(0, shown[j] - e) &&
                           b.high == std::min(100, shown[j] + e));
                    assert(b.low <= actual[j] && actual[j] <= b.high);
                    lower |= b.low == 0;
                    upper |= b.high == 100;
                    wider |= e > damageError;
                    if (exact || quality == 100)
                        assert(b.low == b.high && b.low == actual[j]);
                }
            }
        assert(lower && upper && wider == !exact);
    }
}

void checkReviewOutlook(const fs::path &dir) {
    Config cfg;
    std::string err;
    assert(World().reviewOutlook() == ReviewOutlook{});
    assert(readConfig("scenari/turni.cfg", cfg, err));
    assert(World(cfg).reviewOutlook() == ReviewOutlook{});
    assert(readConfig("scenari/rinvio.cfg", cfg, err));
    cfg.seed = 2001;
    World start(cfg);
    start.advance(61);
    const auto path = (dir / "review-outlook").string();
    assert(start.save(path));
    const auto before = read(path);
    auto q = start.reviewOutlook();
    assert(q.available && q.days == 10);
    assert((q.branches[0] == ReviewBranch{10, 0, 0, 0, 1, 0, 1, 25, 1, 3}));
    assert((q.branches[1] == ReviewBranch{13, 3, 1, 0, 1, 0, 1, 25, 1, 3}));
    assert(start.save(path) && read(path) == before);
    World other;
    other.setEnglish(!start.english);
    assert(other.load(path) && other.reviewOutlook() == q);
    other.setEnglish(start.english);
    assert(other.save(path) && read(path) == before);
    for (int k = 3; k > 0; --k) {
        other.advance();
        assert(other.districts[16].reviewDays == k && other.reviewOutlook() == ReviewOutlook{});
    }
    other.advance();
    assert(other.day == 66 && other.reviewOutlook().available);
    other.advance(20);
    q = other.reviewOutlook();
    assert((q.branches[0] == ReviewBranch{0, 0, 0, 0, 1, 0, 0, 21, 0, 0}));
    assert((q.branches[1] == ReviewBranch{10, 3, 1, 1, 0, 0, 1, 25, 0, 0}));
    for (int day : {0, 1000000}) {
        other.day = day;
        assert(other.reviewOutlook() == ReviewOutlook{});
    }
    for (int n : {1, 9, 10, 11}) {
        other.day = 1000000 - n;
        auto last = other.reviewOutlook();
        assert(last.available && last.days == std::min(n, 10));
        auto direct = other;
        direct.advance(last.days);
        assert(direct.stats().pacts == last.branches[1].pacts && direct.trust == last.branches[1].trust);
    }

    // Al giorno 64 una smentita interrompe l'attesa dopo una sola sera.
    // La perdita è causata dalla missione, non è una revoca del consiglio.
    auto interrupted = start;
    interrupted.pending.push_back({64, 16, -1, 1});
    interrupted.districts[16].rumors = 100;
    q = interrupted.reviewOutlook();
    assert(q.branches[0].revoked == 1 && q.branches[0].trust == 18);
    const auto &review = q.branches[1];
    assert(review.opened == 1 && review.waitingDays == 1 && !review.upheld &&
           !review.revoked && !review.pending && review.trust == 20);
    assert(interrupted.pending.size() == 1);
    // Soglia sul consenso alla prima sera. A 23 il rinvio si apre,
    // a 24 la causa è già assente. Le prove 82/83 sono anche in checkReview.
    for (int step : {0, 1}) {
        auto x = start;
        x.districts[16].tension = 20;
        for (auto &p : x.people) {
            p.loyalty = 22 + step;
            p.initial = 95;
        }
        auto f = x.reviewOutlook();
        x.advance();
        assert(x.districts[16].support == 23 + step && x.districts[16].tension <= 82);
        assert(f.branches[1].opened == 1 - step && f.branches[1].upheld == 1 - step);
        assert(f.branches[0].revoked == 1 - step);
    }

    // Ricostruire i contatori da stati consecutivi, avanzando due partite
    // con l'interfaccia ordinaria. Senza missioni, una perdita è locale.
    int valid = 0, excluded = 0;
    for (unsigned seed = 1994; seed <= 2001; ++seed) {
        cfg.seed = seed;
        World w(cfg);
        for (int day : {1, 11, 21, 31, 41, 51, 61, 62, 71, 81, 86, 91, 101, 111}) {
            w.advance(day - w.day);
            const auto outlook = w.reviewOutlook();
            if (std::any_of(w.districts.begin(), w.districts.end(), [](const auto &d) { return d.reviewDays; })) {
                assert(outlook == ReviewOutlook{});
                ++excluded;
                continue;
            }
            ++valid;
            assert(outlook.available && outlook.days == 10);
            for (int i = 0; i < 2; ++i) {
                World trial = w;
                trial.config.review = i;
                ReviewBranch expected;
                for (int j = 0; j < 10; ++j) {
                    const auto prior = trial.districts;
                    trial.advance();
                    expected.pending = expected.pacts = 0;
                    for (int d = 0; d < 26; ++d) {
                        const auto &now = trial.districts[d];
                        expected.opened += now.reviewDays == 3;
                        expected.upheld += prior[d].reviewDays == 1 && now.pact;
                        expected.revoked += prior[d].pact && !now.pact;
                        expected.pending += now.reviewDays != 0;
                        expected.pacts += now.pact;
                    }
                    expected.pactDays += expected.pacts;
                    expected.waitingDays += expected.pending;
                    expected.civilianDays += trial.oppositionRules;
                }
                expected.trust = trial.trust;
                expected.transitions = trial.transitions - w.transitions;
                assert(outlook.branches[i] == expected);
            }
        }
    }
    assert(valid == 110 && excluded == 2);
}

void checkReview(const fs::path &dir) {
    Config cfg;
    std::string err;
    assert(readConfig("scenari/rinvio.cfg", cfg, err) && cfg.review && cfg.sandbox && cfg.seed == 1994);
    const auto path = (dir / "review").string(), copy = (dir / "review-copy").string();
    for (auto line : {"sandbox=0\nreview=1", "review=2", "review=1\nreview=1"}) {
        std::ofstream(path) << line << '\n';
        assert(!readConfig(path, cfg, err) && cfg.review && cfg.sandbox);
    }
    Config invalid;
    invalid.review = true;
    bool refused = false;
    try {
        World unexpected(invalid);
    } catch (const std::invalid_argument &) {
        refused = true;
    }
    assert(refused);
    // Nessuna dipendenza dai legami. Provare anche tutte le opzioni insieme.
    for (bool full : {false, true}) {
        Config c;
        c.sandbox = c.review = true;
        c.coordination = c.contacts = c.provenance = c.mutual = c.shifts = c.hosting = c.hostLoad = full;
        c.households = full ? 2 : 0;
        World trial(c), restored;
        trial.advance(30);
        assert(trial.save(path) && read(path).starts_with("SAO_13 "));
        assert(restored.load(path) && restored.config.review && restored.config.hostLoad == full);
        assert(restored.save(copy) && read(copy) == read(path));
        c.review = false;
        World legacy(c);
        legacy.advance(30);
        assert(legacy.save(path) && read(path).starts_with(full ? "SAO_12 " : "SAO_3 "));
        assert(restored.load(path) && !restored.config.review && restored.save(copy) && read(copy) == read(path));
    }
    cfg.seed = 2001;
    World w(cfg);
    w.advance(61);
    const auto upcoming = w.councilOutlook();
    assert(upcoming.day == 70 && upcoming.opened == 1 && upcoming.revoked == 1 &&
           !upcoming.upheld && !upcoming.pending);
    w.advance();
    assert(w.day == 63 && w.districts[16].reviewDays == 3 && w.districts[16].pact && w.trust == 41);
    assert(!w.councilOutlook().opened && w.councilOutlook().revoked == 1);
    assert(w.save(path));
    const auto before = read(path);
    World other;
    other.setEnglish(!w.english);
    assert(other.load(path) && other.config.review && other.districts[16].reviewDays == 3);
    other.setEnglish(w.english);
    assert(other.save(copy) && read(copy) == before);
    // Un valore corrotto in coda, anche con controllo del file ricalcolato,
    // non deve sostituire la partita corrente.
    auto body = before.substr(before.find('\n') + 1);
    body.replace(body.size() - 3, 1, "4");
    unsigned hash = 2166136261u;
    for (unsigned char ch : body)
        hash = (hash ^ ch) * 16777619u;
    std::ofstream(copy, std::ios::binary) << "SAO_13 " << hash << '\n' << body;
    assert(!other.load(copy) && other.save(copy) && read(copy) == before);
    for (int n : {-1, 4}) {
        auto bad = w;
        bad.districts[16].reviewDays = n;
        assert(!bad.save(path));
    }
    auto bad = w;
    bad.districts[16].pact = 0;
    assert(!bad.save(path));
    bad = w;
    bad.config.review = false;
    assert(!bad.save(path));
    bad = w;
    bad.districts[16].tension = 82;
    assert(!bad.save(path));

    // Una smentita in scadenza termina il patto senza attendere il riesame.
    auto interrupted = w;
    interrupted.pending.push_back({64, 16, -1, 1});
    interrupted.districts[16].rumors = 100;
    const auto cancel = interrupted.councilOutlook();
    assert(cancel.missionLosses == 1 && !cancel.revoked && !cancel.upheld && !cancel.pending);
    interrupted.advance();
    assert(!interrupted.districts[16].pact && !interrupted.districts[16].reviewDays);

    w.advance();
    assert(w.districts[16].reviewDays == 2 && w.districts[16].pact);
    w.advance();
    assert(w.districts[16].reviewDays == 1 && w.districts[16].pact);
    // Isolare i valori di confine dopo la fase sociale. Anche una causa
    // diversa da quella di apertura può far revocare il patto.
    for (int i = 0; i <= 1; ++i) {
        auto x = w;
        x.districts[16].tension = 79 + i;
        x.advance();
        assert(x.districts[16].tension == 82 + i && x.districts[16].pact == 1 - i);
        x = w;
        x.districts[16].tension = 25;
        for (auto &p : x.people) {
            p.loyalty = 22 + i;
            p.initial = 95;
        }
        x.advance();
        assert(x.districts[16].support == 23 + i && x.districts[16].pact == i);
    }
    w.advance();
    assert(w.day == 66 && !w.districts[16].reviewDays && !w.districts[16].pact);
    w.advance(21);
    auto q = w.councilOutlook();
    assert(w.districts[6].reviewDays == 3 && q.day == 90 && q.upheld == 1 && !q.revoked && !q.pending);
    const int trust = w.trust;
    w.advance(3);
    assert(w.day == 90 && !w.districts[6].reviewDays && w.districts[6].pact && w.trust == trust);
    other.advance(27);
    assert(w.save(path) && other.save(copy) && read(path) == read(copy));

    // Il conteggio finale può includere una decisione ancora aperta.
    cfg.seed = 1995;
    World carry(cfg);
    carry.advance(87);
    q = carry.councilOutlook();
    assert(q.day == 90 && q.opened == 1 && q.pending == 1 && !q.revoked && !q.upheld);
    carry.advance(2);
    assert(carry.districts[24].reviewDays == 2 && carry.districts[24].pact);
}

void checkCouncil(const fs::path &dir) {
    Config cfg;
    std::string err;
    assert(readConfig("scenari/turni.cfg", cfg, err));
    assert(World().councilOutlook() == CouncilOutlook{});
    World w(cfg);
    assert(w.councilOutlook().day == 10);
    w.advance(9);
    assert(w.day == 10 && w.councilOutlook().day == 20);
    w.advance(29);
    const auto path = (dir / "council").string();
    assert(w.save(path));
    const auto before = read(path);
    const auto g = w.governmentOutlook();
    const auto r = w.councilOutlook();
    assert((r == CouncilOutlook{true, false, true, 40, 13, 69, 61, 69, 0, 0, 0, 0, 0, 1, 35, 36}));
    assert(g.pacts == r.decisionPacts && g.trust == r.trustAfter);
    assert(w.councilOutlook() == r && w.save(path) && read(path) == before);
    World other;
    other.setEnglish(!w.english);
    assert(other.load(path) && other.councilOutlook() == r);
    other.setEnglish(w.english);
    assert(other.save(path) && read(path) == before);

    // Stati mirati sulla stessa seduta per isolare le soglie del modello.
    for (int step : {0, 1}) {
        auto x = w;
        for (auto &p : x.people) {
            p.loyalty = 59 + step;
            p.initial = 95;
        }
        auto q = x.councilOutlook();
        assert(q.support == 61 + step && q.joined == bool(step));
        x = w;
        x.districts[13].services = 13 + step;
        q = x.councilOutlook();
        assert(q.services == 28 + step && q.joined == bool(step));
        x = w;
        x.districts[13].tension = 69 + step;
        q = x.councilOutlook();
        assert(q.tension == 71 + step && q.joined == !step);
    }
    other = w;
    other.districts[13].pact = 1;
    auto q = other.councilOutlook();
    assert(q.pact && !q.joined && q.support >= 62 && q.services > 28 && q.tension < 72);
    other = w;
    other.trust = 100;
    q = other.councilOutlook();
    assert(q.joined && q.trustBefore == 100 && q.trustAfter == 100);
    other = w;
    other.treaty = 1;
    other.trade = 60;
    q = other.councilOutlook();
    other.advance();
    assert(q.services == 53 && q.services == other.districts[13].services);

    // Una smentita in scadenza fa cadere il patto. La nuova adesione
    // nello stesso giorno ripristina il totale in un centro differente.
    other = w;
    other.districts[3].pact = 1;
    other.districts[3].rumors = 100;
    other.pending.push_back({40, 3, -1, 1});
    q = other.councilOutlook();
    assert(q.missionLosses == 1 && !q.revoked && q.joined && q.initialPacts == q.finalPacts);
    other = World(cfg);
    other.advance(30);
    assert(other.order(0, 1, 1));
    other.pending.back().strength = 0;
    q = other.councilOutlook();
    assert(q.missionGains == 1 && q.decisionPacts == 1 && q.joined && q.finalPacts == 2);
    other.advance(9);
    assert(other.stats().pacts == q.finalPacts);
    for (int day : {0, 1000000}) {
        other.day = day;
        assert(other.councilOutlook() == CouncilOutlook{});
    }
    other.day = 999999;
    assert(other.councilOutlook().day == 1000000);

    // Confrontare 96 previsioni con le chiusure e la verifica nazionale
    // consultata alla vigilia. Le cause di esclusione possono coesistere.
    int joins = 0, revoked = 0, concurrent = 0;
    for (unsigned seed = 1994; seed <= 2001; ++seed) {
        cfg.seed = seed;
        World trial(cfg);
        for (int start = 1; start <= 111; start += 10) {
            trial.advance(start - trial.day);
            const auto outlook = trial.councilOutlook();
            assert(outlook.available && outlook.day == start + 9 && outlook.initialPacts == trial.stats().pacts);
            assert(!outlook.missionGains && !outlook.missionLosses);
            assert(outlook.decisionPacts == outlook.initialPacts - outlook.revoked);
            trial.advance(8);
            assert(outlook.decisionPacts == trial.governmentOutlook().pacts);
            trial.advance();
            const auto &d = trial.districts.at(outlook.district);
            assert(d.support == outlook.support && d.services == outlook.services && d.tension == outlook.tension);
            const int reasons = outlook.pact + (d.support < 62) + (d.services <= 28) + (d.tension >= 72);
            assert(outlook.joined == !reasons && d.pact == (outlook.pact || outlook.joined));
            assert(outlook.trustAfter == std::min(100, outlook.trustBefore + outlook.joined));
            assert(outlook.finalPacts == trial.stats().pacts && outlook.finalPacts == outlook.decisionPacts + outlook.joined);
            joins += outlook.joined;
            revoked += outlook.revoked;
            concurrent += reasons >= 2;
        }
    }
    assert(joins == 11 && revoked == 6 && concurrent == 47);
}

void checkGovernment(const fs::path &dir) {
    World campaign;
    assert(campaign.governmentOutlook() == GovernmentOutlook{});
    Config cfg;
    std::string err;
    assert(readConfig("scenari/turni.cfg", cfg, err));
    World w(cfg);
    assert(w.governmentOutlook().cooldown == 28); // Giorno 2, mandato iniziale -1
    w.advance(38);
    const auto joining = w.governmentOutlook();
    assert(joining.day == 40 && !joining.pacts && joining.trust == 36 && w.trust == 35);
    w.advance();
    assert(w.stats().pacts == 1 && w.trust == 36);
    assert(w.governmentOutlook().pacts == 1);
    w.advance(3);
    const auto path = (dir / "government").string();
    assert(w.day == 43 && w.crisisDays == 7 && w.legitimacy == 29 && w.save(path));
    const auto before = read(path);
    const auto expected = w.governmentOutlook();
    assert(expected.available && expected.day == 44 && !expected.civilian);
    assert(expected.support == 66 && expected.incumbent == 34 && expected.legitimacy == 28);
    assert(expected.crisisDays == 8 && expected.pacts == 1 && expected.trust == 36 && !expected.cooldown);
    assert(!expected.palace && !expected.election && expected.revolt && expected.reason == 3);
    assert(expected.afterCivilian && expected.afterLegitimacy == 58);
    assert(w.governmentOutlook() == expected && w.save(path) && read(path) == before);
    World other;
    other.setEnglish(!w.english);
    assert(other.load(path) && other.governmentOutlook() == expected);
    other.setEnglish(w.english);
    assert(other.save(path) && read(path) == before);
    w.advance();
    assert(w.oppositionRules && w.legitimacy == 58 && !w.crisisDays && w.mandate == 44);
    assert(w.stats().services == 47 && w.stats().tension == 71 && w.stats().displaced == 478);
    assert(w.governmentOutlook().cooldown == 30);
    w.advance(29);
    const auto wait = w.governmentOutlook();
    assert(wait.day == 74 && wait.crisisDays >= 8 && wait.cooldown == 1 && !wait.reason);
    w.advance();
    const auto back = w.governmentOutlook();
    assert(back.civilian && !back.afterCivilian && back.day == 75 && back.revolt);
    assert(back.trust == 36 && back.legitimacy == 17 && !back.cooldown && back.afterLegitimacy == 58);
    w.advance();
    assert(!w.oppositionRules && w.trust == 22 && w.mandate == 75);

    // Stato mirato per isolare il calendario del voto, le soglie inclusive
    // e la precedenza quando il Palazzo e il voto coincidono.
    Config simple;
    simple.sandbox = true;
    World election(simple);
    auto prepare = [](World &lab) {
        for (auto &p : lab.people)
            p.loyalty = 80;
        for (auto &d : lab.districts) {
            d.pact = 1;
            d.support = 80;
            d.tension = 10;
            d.services = d.supply = 90;
        }
        lab.trust = 60;
        lab.crisisDays = 7;
        lab.legitimacy = 20;
    };
    prepare(election);
    election.day = 29;
    auto vote = election.governmentOutlook();
    assert(vote.available && vote.day == 30 && vote.trust == 60 && vote.pacts == 26);
    assert(vote.election && vote.revolt && !vote.palace && vote.reason == 2);
    election.trust = 59;
    assert(!election.governmentOutlook().election && election.governmentOutlook().reason == 3);
    election.trust = 60;
    election.day = 28;
    assert(!election.governmentOutlook().reason && election.governmentOutlook().cooldown == 1);
    election.day = 29;
    election.mandate = 20;
    assert(election.governmentOutlook().election && !election.governmentOutlook().revolt);
    election.mandate = -1;
    const auto offer = election.offer(2, 10, 24);
    assert(offer.allowed);
    election.day = 30 - offer.days;
    assert(election.order(2, 10, 24));
    election.pending.back().strength = 0; // missione certa nel solo caso di prova
    election.advance(offer.days - 1);
    prepare(election);
    const auto rng = election.rng;
    const auto budget = election.budget;
    const auto palace = election.governmentOutlook();
    assert(palace.day == 30 && palace.palace && palace.election && !palace.revolt && palace.reason == 1);
    assert(palace.cooldown == 31 && palace.afterCivilian && palace.afterLegitimacy == 58);
    assert(election.rng == rng && election.budget == budget && election.agents[2].busy == 1);
    election.advance();
    assert(election.mandate == 30 && election.oppositionRules && election.transitions == 1);
    election.day = 999999;
    assert(election.governmentOutlook().day == 1000000);
    election.advance();
    assert(election.governmentOutlook() == GovernmentOutlook{});

    // Verifica contro le chiusure reali, anche con adesioni e crisi inverse.
    for (unsigned seed = 1994; seed <= 2001; ++seed) {
        cfg.seed = seed;
        World lab(cfg);
        for (int d = 2; d <= 91; ++d) {
            const auto o = lab.governmentOutlook();
            assert(o.available && o.day == d && o.civilian == lab.oppositionRules);
            assert(o.incumbent == (o.civilian ? o.support : 100 - o.support));
            assert(o.crisisDays == (o.legitimacy < 33 || o.incumbent < 36 ? lab.crisisDays + 1 : 0));
            assert(o.cooldown == std::max(0, 31 - (d - lab.mandate)));
            const int transitions = lab.transitions;
            lab.advance();
            const auto &s = lab.history.back();
            assert(o.support == s.support && o.afterLegitimacy == s.legitimacy && o.afterCivilian == s.civilian);
            assert(lab.transitions == transitions + (o.reason != 0));
            assert(lab.crisisDays == (o.reason ? 0 : o.crisisDays));
            assert(s.pacts == o.pacts || (d % 10 == 0 && s.pacts == o.pacts + 1));
        }
    }
}
void checkShiftOutlook(const fs::path &dir) {
    Config cfg;
    std::string err;
    assert(readConfig("scenari/turni.cfg", cfg, err));
    World w(cfg);
    constexpr int juan = 905;
    assert(w.shiftOutlook(juan) == ShiftOutlook{});
    w.advance(36);
    assert(w.day == 37 && w.people[juan].shiftFrom == 17 && w.people[juan].district == 18);
    assert(w.districts[17].services == 51 && w.districts[18].services == 39);
    for (int id : {-1, 0, 1, 899, int(w.people.size())})
        assert(w.shiftOutlook(id) == ShiftOutlook{});
    for (int bad : {-1, 18, 26}) {
        World invalid = w;
        invalid.people[juan].shiftFrom = bad;
        assert(invalid.shiftOutlook(juan) == ShiftOutlook{});
    }
    World off = w;
    off.config.shifts = false;
    assert(!off.shiftOutlook(juan).available);
    off.config.shifts = true;
    off.config.sandbox = false;
    assert(!off.shiftOutlook(juan).available);
    const auto path = (dir / "shift-outlook").string();
    assert(w.save(path));
    const auto before = read(path);
    const auto initial = w.rng;
    const auto outlook = w.shiftOutlook(juan);
    assert(outlook.available && outlook.days == 7);
    assert((outlook.branches[0] == ShiftBranch{true, 0, {{{53, 0, 0, 0}, {46, 2, 26, 33}}}}));
    assert((outlook.branches[1] == ShiftBranch{true, 9, {{{63, 0, 0, 0}, {47, 2, 26, 33}}}}));
    assert((outlook.branches[2] == ShiftBranch{true, 9, {{{54, 0, 0, 0}, {53, 2, 28, 45}}}}));
    // Simulare separatamente gli ordini e contare sulle singole persone,
    // incluse tutte le unità. Le sedi restano quelle del turno iniziale.
    auto verify = [](const World &start, int id) {
        const auto result = start.shiftOutlook(id);
        const auto &p = start.people.at(id);
        const std::array<int, 2> places{p.shiftFrom, p.district};
        assert(result.available && result.days == std::min(7, 1000000 - start.day));
        for (size_t option = 0; option < 3; ++option) {
            World trial = start;
            const auto &branch = result.branches[option];
            if (option) {
                int target = places[option - 1];
                assert(branch.cost == trial.offer(2, 3, target).cost);
                assert(branch.available == trial.order(2, 3, target));
            } else {
                assert(branch.available && branch.cost == 0);
            }
            if (!branch.available) {
                assert((branch.sites == std::array<ShiftImpact, 2>{}));
                continue;
            }
            assert(trial.budget == start.budget - branch.cost);
            std::array<ShiftImpact, 2> expected{};
            for (int k = 0; k < result.days; ++k) {
                trial.advance();
                for (int j = 0; j < 2; ++j) {
                    const int d = places[j];
                    auto &s = expected[j];
                    s.services = trial.districts[d].services;
                    if (s.services >= 45)
                        continue;
                    ++s.lowDays;
                    for (const auto &person : trial.people)
                        if (person.district == d) {
                            if (person.displacedDays)
                                ++s.displacedLow;
                            else
                                ++s.othersLow;
                        }
                }
            }
            assert(branch.sites == expected);
        }
    };
    verify(w, juan);
    assert(w.rng == initial && w.budget == 287 && w.save(path) && read(path) == before);
    World other;
    other.setEnglish(!w.english);
    assert(other.load(path) && other.shiftOutlook(juan) == outlook);
    other.setEnglish(w.english);
    assert(other.save(path) && read(path) == before);
    // Ordine già impegnato su una sola sede, oppure agente occupato.
    for (int target : {17, 18}) {
        World pending = w;
        assert(pending.order(5, 3, target));
        const auto branches = pending.shiftOutlook(juan).branches;
        assert(branches[1].available == (target != 17));
        assert(branches[2].available == (target != 18));
        assert(pending.save(path));
        const auto committed = read(path);
        verify(pending, juan);
        assert(pending.save(path) && read(path) == committed);
    }
    World busy = w;
    assert(busy.order(2, 3, 17));
    verify(busy, juan);
    assert(busy.shiftOutlook(juan).branches[0].sites == outlook.branches[1].sites);
    World poor = w;
    poor.history.back().budget = poor.budget = 8;
    verify(poor, juan);
    assert((poor.shiftOutlook(juan).branches[1] == ShiftBranch{false, 9, {}}));
    assert((poor.shiftOutlook(juan).branches[2] == ShiftBranch{false, 9, {}}));
    // Solo due giornate residue e poi calendario esaurito.
    World end = w;
    end.day = end.people[juan].shiftDay = 999998;
    verify(end, juan);
    end.day = end.people[juan].shiftDay = 1000000;
    assert(end.shiftOutlook(juan) == ShiftOutlook{});
    w.advance();
    assert(!w.shiftOutlook(juan).available);
    w.advance();
    verify(w, 211);
    verify(w, 914);
}
void checkShifts(const fs::path &dir) {
    Config cfg;
    std::string err;
    for (auto bad : {"shifts=1", "sandbox=1\nshifts=1", "contacts=1\nshifts=1",
                     "contacts=1\nsandbox=1\nshifts=2", "shifts=1\nshifts=0"}) {
        std::ofstream(dir / "shifts.cfg") << bad << '\n';
        assert(!readConfig((dir / "shifts.cfg").string(), cfg, err) && !cfg.shifts);
    }
    assert(readConfig("scenari/turni.cfg", cfg, err) && cfg.shifts && cfg.provenance && cfg.contacts);
    const auto path = (dir / "shifts").string();
    const auto copy = (dir / "copy-shifts").string();
    World w(cfg), resumed;
    assert(w.save(path) && resumed.load(path) && resumed.config.shifts);
    assert(read(path).starts_with("SAO_10 "));
    auto off = cfg;
    off.shifts = false;
    World control(off);
    for (int day = 2; day <= 36; ++day) {
        w.advance();
        control.advance();
        assert(w.rng == control.rng);
        for (auto &p : w.people)
            assert(!p.shiftCount && !p.shiftDay && p.shiftFrom == -1);
    }
    assert(w.save(path));
    const auto untouched = read(path);
    auto next = w.forecastCivil(905);
    assert(next.available && next.day == 37 && next.reason == 13 && next.activity == 4 &&
           next.destination == 18 && next.need == 52);
    assert(w.save(path) && read(path) == untouched);
    assert(control.forecastCivil(905).reason == 12);
    assert(w.districts[17].services == 52 && w.districts[18].services == 37);
    w.advance();
    control.advance();
    assert(w.rng == control.rng && w.districts[18].displaced == 13);
    const auto &juan = w.people.at(905);
    assert(juan.name == "Juan Lira" && juan.shiftFrom == 17 && juan.district == 18);
    assert(juan.shiftDay == 37 && juan.shiftCount == 1 && juan.activityId == 4);
    assert(w.workSummary(17).active[1] == 6 && w.workSummary(18).active[1] == 2);
    assert(control.workSummary(17).active[1] == 7 && control.workSummary(18).active[1] == 1);
    assert(w.save(path) && resumed.load(path));
    const auto archive = read(path);
    const auto body = archive.substr(archive.find('\n') + 1);
    auto reject = [&](std::string bad) {
        unsigned sum = 2166136261u;
        for (unsigned char ch : bad)
            sum = (sum ^ ch) * 16777619u;
        std::ofstream(copy, std::ios::binary) << "SAO_10 " << sum << '\n' << bad;
        assert(!resumed.load(copy) && resumed.save(copy) && read(copy) == archive);
    };
    auto pos = body.rfind("17 37 1 ");
    assert(pos != std::string::npos);
    for (auto row : {"18 37 1 ", "-1 37 1 ", "26 37 1 ", "17 38 1 ", "17 36 1 ",
                     "17 37 0 ", "17 37 -1 ", "17 37 2147483647 "})
        reject(std::string(body).replace(pos, 8, row));
    reject(body.substr(0, body.size() - 6));
    resumed.setEnglish(!w.english);
    int total = 1;
    for (int day = 38; day <= 91; ++day) {
        auto prior = w.people;
        w.advance();
        resumed.advance();
        assert(resumed.english != w.english);
        if (day == 38) {
            assert(w.people[899].name == "Isabel Costa" && w.people[899].shiftFrom == 17);
            assert(w.people[905].shiftFrom == -1 && w.people[905].shiftCount == 1 &&
                   w.people[905].shiftDay == 37);
        }
        std::array<bool, 26> used{};
        for (size_t id = 0; id < prior.size(); ++id) {
            const auto &p = w.people[id];
            if (p.shiftFrom == -1) {
                assert(p.shiftCount == prior[id].shiftCount && p.shiftDay == prior[id].shiftDay);
                continue;
            }
            ++total;
            assert(p.shiftDay == day && p.shiftCount == prior[id].shiftCount + 1);
            assert(prior[id].shiftDay <= day - 3 && !prior[id].displacedDays && prior[id].need <= 68);
            assert(!used.at(p.shiftFrom) && !used.at(p.district) && p.district != p.shiftFrom);
            assert(p.work == p.shiftFrom && day % 7 != 0 && p.activityId == 4);
            used[p.shiftFrom] = used[p.district] = true;
        }
    }
    resumed.setEnglish(w.english);
    assert(total == 48 && resumed.save(copy) && w.save(path) && read(copy) == read(path));
    for (int options = 0; options < 8; ++options)
        for (int households : {0, 1, 2}) {
            cfg.provenance = options & 1;
            cfg.coordination = options & 2;
            cfg.mutual = options & 4;
            cfg.households = households;
            World example(cfg);
            example.advance(50);
            assert(example.save(path) && resumed.load(path) && resumed.config.shifts);
            example.advance(2);
            resumed.advance(2);
            assert(example.save(path) && resumed.save(copy) && read(copy) == read(path));
        }
}
void checkWork(const fs::path &dir) {
    World campaign;
    campaign.advance();
    assert(campaign.workSummary(0) == WorkSummary{});
    Config config;
    std::string err;
    assert(readConfig("scenari/provenienza.cfg", config, err));
    World w(config);
    assert(w.workSummary(9) == WorkSummary{});
    w.advance();
    for (int bad : {-1, 26, 1000000})
        assert(w.workSummary(bad) == WorkSummary{});
    auto caps = w.workSummary(1);
    assert(caps.available && caps.population == 52 && !caps.displaced);
    assert(caps.active[0] == 21 && caps.foodTerm == 5 && caps.active[1] == 7 && caps.healthTerm == 4);
    assert(caps.active[2] == 6 && caps.rumorTerm == -10 && !caps.tensionTerm);
    w.advance();
    auto verde = w.workSummary(21);
    assert(verde.active[3] == 10 && verde.active[4] == 1 && verde.tensionTerm == 8);
    w.advance(57);
    assert(w.day == 60 && w.districts[9].services == 48);
    w.advance();
    const auto path = (dir / "work").string();
    assert(w.save(path));
    const auto before = read(path);
    const WorkSummary verado{true, 40, 10, {13, 7, 3, 1, 0}, {0, 3, 0, 1, 0},
                             {-1, 487, -1, 478, -1}, 0, 3, 0, 0};
    assert(w.workSummary(9) == verado && w.districts[9].services == 45);
    const int luisa = verado.firstActive[1], teresa = verado.firstActive[3];
    assert(w.people[luisa].name == "Luisa Prado" && w.people[luisa].roleId == 17);
    assert(w.people[teresa].name == "Teresa Bravo" && w.people[teresa].roleId == 9);
    auto plan = w.forecastCivil(luisa);
    auto unit = w.forecastUnit(teresa);
    assert(plan.available && plan.activity == 17 && plan.destination == 9 && plan.day == 62);
    assert(unit.available && unit.destination == 8 && unit.day == 62);
    assert(w.save(path) && read(path) == before);
    World loaded;
    loaded.setEnglish(true);
    assert(loaded.load(path) && loaded.english && loaded.workSummary(9) == verado);
    w.advance();
    loaded.advance();
    auto next = loaded.workSummary(9);
    assert(w.workSummary(9) == next && next.active[1] == 5 && next.healthTerm == 4);
    assert(!next.active[3] && next.firstActive[3] == -1 && next.rumorTerm == -4);
    assert(w.people[luisa].activityId == plan.activity && w.people[luisa].district == plan.destination);
    assert(w.people[teresa].district == unit.destination && w.districts[9].services == 46);

    // Nessun ruolo fuori dai cinque gruppi deve gonfiare le presenze di settore.
    // Imporre anche rientro, ricerca di viveri, sciopero, riposo e sfollamento.
    World sample = w;
    const int roles[] = {14, 19, 16, 17, 13, 12, 8, 9, 10, 11, 0, 1, 3, 15, 17, 14, 12};
    for (auto &p : sample.people)
        p.district = 0;
    for (int i = 0; i < int(std::size(roles)); ++i) {
        auto &p = sample.people[i + 2];
        p.roleId = roles[i];
        p.district = 1;
        p.displacedDays = 0;
        p.activityId = 2;
    }
    sample.people[2].activityId = 3;
    sample.people[5].activityId = 10;
    sample.people[16].displacedDays = 1;
    sample.people[17].activityId = 8;
    sample.people[18].activityId = 0;
    assert((sample.workSummary(1) == WorkSummary{true, 17, 1, {4, 3, 2, 2, 1}, {3, 2, 1, 2, 1},
                                                 {2, 5, 7, 8, 10}, 3, 2, -2, 2}));
    WorkSummary empty;
    empty.available = true;
    assert(sample.workSummary(2) == empty);
    sample.day = 1000000;
    assert(sample.workSummary(1).available);

    // Con e senza legami e con le altre fasi della chiusura attive,
    // confrontare i totali già iscritti nel distretto con la scheda.
    for (bool contacts : {false, true}) {
        config.mutual = config.provenance = config.contacts = contacts;
        config.coordination = true;
        config.households = contacts ? 2 : 0;
        World lab(config);
        for (int day = 2; day <= 91; ++day) {
            lab.advance();
            int population = 0, displaced = 0;
            for (int d = 0; d < 26; ++d) {
                auto s = lab.workSummary(d);
                assert(s.available && s.population == lab.districts[d].population);
                assert(s.displaced == lab.districts[d].displaced);
                population += s.population;
                displaced += s.displaced;
                for (int i = 0; i < 5; ++i) {
                    assert(s.active[i] <= s.present[i] && (s.firstActive[i] == -1) == !s.active[i]);
                    if (s.active[i]) {
                        const auto &p = lab.people.at(s.firstActive[i]);
                        assert(p.district == d && p.activityId != 8 && p.activityId != 0 && !p.displacedDays);
                    }
                }
            }
            assert(population == int(lab.people.size()) && displaced == lab.history.back().displaced);
        }
    }
}
void checkRequests(const fs::path &dir) {
    Config cfg;
    std::string err;
    World campaign;
    campaign.advance();
    assert(!campaign.aidSummary(0).available && !campaign.aidOutlook(0).available);
    assert(readConfig("scenari/legami.cfg", cfg, err));
    World ties(cfg);
    ties.advance();
    assert(!ties.aidSummary(9).available && !ties.aidOutlook(9).available);
    assert(readConfig("scenari/mutuo.cfg", cfg, err));
    World w(cfg);
    assert(!w.aidSummary(9).available);
    assert((w.aidOutlook(9) == AidOutlook{true, true, 7, 9, 5, 0, 5, 0}));
    w.advance();
    const auto path = (dir / "requests").string();
    assert(w.save(path));
    const auto before = read(path);
    for (int bad : {-1, 26, 1000000}) {
        assert(w.aidSummary(bad) == AidSummary{});
        assert(w.aidOutlook(bad) == AidOutlook{});
    }
    assert((w.aidSummary(9) == AidSummary{true, 1, 1, 0, 0, 0, 0}));
    assert((w.aidSummary(4) == AidSummary{true, 50, 5, 43, 2, 0, 50}));
    assert((w.aidOutlook(9) == AidOutlook{true, true, 7, 9, 10, 0, 10, 0}));
    assert((w.aidOutlook(4) == AidOutlook{true, true, 7, 9, 44, 44, 48, 48}));
    assert(w.save(path) && read(path) == before);
    World resumed;
    resumed.setEnglish(true);
    assert(resumed.load(path));
    assert(w.aidSummary(9) == resumed.aidSummary(9));
    assert(w.aidOutlook(9) == resumed.aidOutlook(9));
    // Il costo resta visibile anche se l'ordine non è disponibile.
    World broke = w;
    broke.budget = 8;
    assert((broke.aidOutlook(9) == AidOutlook{true, false, 7, 9, 10, 0, 10, 0}));
    World busy = w;
    assert(busy.order(2, 3, 9));
    assert((busy.aidOutlook(9) == AidOutlook{true, false, 7, 9, 0, 0, 0, 0}));
    World duplicate = w;
    assert(duplicate.order(5, 3, 9));
    assert(!duplicate.aidOutlook(9).canOrder && duplicate.aidOutlook(4).canOrder);
    // Misura diretta dalla popolazione, in presenza anche di ordini già avviati.
    auto checkBranch = [](World branch, int district, bool intervene) {
        const auto forecast = branch.aidOutlook(district);
        assert(forecast.available && forecast.canOrder && forecast.days == 7);
        if (intervene)
            assert(branch.order(2, 3, district));
        int unmet = 0, high = 0;
        for (int day = 0; day < 7; ++day) {
            branch.advance();
            int requested = 0, inShelter = 0, served = 0;
            for (int id = 2; id < int(branch.people.size()); ++id) {
                const auto &p = branch.people[id];
                if (p.unit || p.roleId == 3 || p.district != district)
                    continue;
                requested += p.aidBefore > 68;
                inShelter += p.aidBefore > 68 && p.displacedDays > 0;
                served += p.aidDelta == -4;
                unmet += p.aidBefore > 68 && p.aidDelta != -4;
                high += p.need > 68;
            }
            const auto today = branch.aidSummary(district);
            assert(today.requests == requested && today.displacedRequests == inShelter && today.served == served);
            assert(today.noDonor + today.contested == requested - served);
        }
        assert(unmet == (intervene ? forecast.reliefUnmet : forecast.baseUnmet));
        assert(high == (intervene ? forecast.reliefHigh : forecast.baseHigh));
    };
    for (bool intervene : {false, true}) {
        checkBranch(w, 9, intervene);
        checkBranch(duplicate, 4, intervene);
    }
    w.advance(6);
    assert((w.aidSummary(9) == AidSummary{true, 6, 1, 5, 0, 6, 5}));
    w.advance(35);
    assert((w.aidSummary(25) == AidSummary{true, 16, 2, 13, 1, 16, 14}));
    checkBranch(w, 25, true);
    checkBranch(w, 25, false);
    w.day = 999998;
    assert(w.aidOutlook(25).days == 2);
    w.advance();
    assert(w.aidOutlook(25).days == 1);
    w.advance();
    assert(w.aidSummary(25).available && w.aidOutlook(25) == AidOutlook{});
}
void checkMutual(const fs::path &dir) {
    Config cfg;
    std::string err;
    for (auto bad : {"mutual=1", "sandbox=1\nmutual=1", "contacts=1\nmutual=1",
                     "contacts=1\nsandbox=1\nmutual=2", "mutual=1\nmutual=0"}) {
        std::ofstream(dir / "aid.cfg") << bad << '\n';
        assert(!readConfig((dir / "aid.cfg").string(), cfg, err) && !cfg.mutual);
    }
    assert(readConfig("scenari/mutuo.cfg", cfg, err) && cfg.mutual && cfg.contacts && cfg.sandbox);
    const auto path = (dir / "aid").string();
    const auto copy = (dir / "copy-aid").string();
    World w(cfg), resumed;
    assert(w.save(path) && resumed.load(path) && resumed.config.mutual);
    auto off = cfg;
    off.mutual = false;
    World other(off);
    other.advance();
    w.advance();
    assert(w.rng == other.rng);
    int transfers = 0;
    for (int i = 0; i < int(w.people.size()); ++i) {
        const auto &p = w.people[i];
        assert(other.people[i].need == p.aidBefore && !other.people[i].aidBefore);
        assert(p.need == p.aidBefore + p.aidDelta);
        if (p.aidPartner < 0) {
            assert(!p.aidDelta && !p.aidGiven && !p.aidReceived);
            continue;
        }
        const auto &q = w.people.at(p.aidPartner);
        assert(i > 1 && !p.unit && p.roleId != 3 && q.district == p.district);
        assert(q.aidPartner == i && q.aidDelta == -p.aidDelta);
        if (p.aidDelta == -4) {
            assert(p.aidBefore > 68 && q.aidBefore <= 60 && p.aidReceived == 1 && q.aidGiven == 1);
            assert(p.contacts[0].person == p.aidPartner || p.contacts[1].person == p.aidPartner);
            ++transfers;
        }
    }
    assert(transfers == 17 && w.people[18].aidPartner == 525 && w.people[18].need == 67);
    assert(w.people[525].need == 54 && w.save(path));
    const auto archive = read(path);
    assert(archive.starts_with("SAO_9 ") && resumed.load(path));
    const auto body = archive.substr(archive.find('\n') + 1);
    auto reject = [&](std::string bad) {
        unsigned sum = 2166136261u;
        for (unsigned char ch : bad)
            sum = (sum ^ ch) * 16777619u;
        std::ofstream(copy, std::ios::binary) << "SAO_9 " << sum << '\n' << bad;
        assert(!resumed.load(copy) && resumed.save(copy) && read(copy) == archive);
    };
    auto pos = body.rfind("525 -4 71 0 1 ");
    assert(pos != std::string::npos);
    for (auto row : {"524 -4 71 0 1 ", "525 4 71 0 1 ", "525 -4 69 0 1 ",
                     "525 -4 71 1 1 ", "525 -4 71 0 0 ", "525 -4 71 0 2147483647 "})
        reject(std::string(body).replace(pos, std::string("525 -4 71 0 1 ").size(), row));
    resumed.setEnglish(true);
    resumed.advance(89);
    w.advance(89);
    resumed.setEnglish(false);
    assert(resumed.save(copy) && w.save(path) && read(copy) == read(path));
    for (bool origins : {false, true})
        for (bool deployment : {false, true})
            for (int households : {0, 1, 2}) {
                cfg.provenance = origins;
                cfg.coordination = deployment;
                cfg.households = households;
                World example(cfg);
                example.advance(7);
                assert(example.save(path) && resumed.load(path));
                assert(resumed.save(copy) && read(copy) == read(path));
            }
}
void checkCivil(const fs::path &dir) {
    Config cfg;
    std::string err;
    const CivilForecast empty{};
    assert(World{}.forecastCivil(21) == empty);
    assert(activityName(-1, false).empty() && activityName(20, true).empty());
    assert(readConfig("scenari/provenienza.cfg", cfg, err));
    World w(cfg);
    for (int id : {-1, 0, 1, 9, int(w.people.size())})
        assert(w.forecastCivil(id) == empty);
    w.advance(60);
    auto f = w.forecastCivil(21);
    assert(f.available && f.day == 62 && f.origin == 9 && f.destination == 9 && f.reason == 3);
    assert(f.activity == 15 && f.displacedDays == 41 && f.roll == 87 && f.bias == -6);
    assert(f.returnAid && f.homeTension == 75 && f.homeSupply == 54 && f.homeServices == 38);
    assert(f.need == 79 && f.fear == 67 && !f.damage && !f.curfew && !f.strike);
    w.advance();
    f = w.forecastCivil(21);
    assert(f.day == 63 && f.destination == 0 && f.reason == 1 && f.activity == 10);
    assert(f.roll == 5 && f.bias == -8 && f.displacedDays == 42);
    w.advance();
    f = w.forecastCivil(21);
    assert(f.reason == 9 && f.activity == 3 && f.need == 73 && f.roll == 45);
    w.day = 999999;
    assert(w.forecastCivil(21).day == 1000000);
    w.day = 1000000;
    assert(w.forecastCivil(21) == empty);

    // Giornate sintetiche sulla soglia, senza missioni né legami.
    Config simple;
    simple.sandbox = true;
    World test(simple);
    auto &p = test.people[21];
    auto &h = test.districts[p.home];
    p.district = 9;
    auto &d = test.districts[9];
    auto at = [&](int roll, int weekly = -1) {
        for (int day = 1; day < 12000; ++day) {
            if (weekly != -1 && int((day+1)%7 == 0) != weekly)
                continue;
            test.day = day;
            if (test.forecastCivil(21).roll == roll)
                return;
        }
        assert(false);
    };
    auto reason = [&]() { return test.forecastCivil(21).reason; };
    p.displacedDays = 7;
    h.aid = 1;
    h.supply = 31;
    h.tension = 54;
    h.services = 36;
    at(24);
    assert(reason() == 0);
    at(25);
    assert(reason() == 1);
    h.aid = 0;
    assert(reason() == 3);
    h.services = 35;
    assert(reason() == 2);
    h.services = 25;
    h.aid = 1;
    assert(reason() == 1);
    p.displacedDays = 6;
    assert(reason() == 2);
    p.displacedDays = 7;
    at(38);
    assert(reason() == 3);
    p.displacedDays = 0;
    p.need = 69;
    p.fear = 41;
    p.drive = 100;
    d.damage = 55;
    d.curfew = d.strike = 1;
    p.roleId = 2;
    assert(reason() == 6);
    p.roleId = 15;
    assert(reason() == 7);
    p.roleId = 17;
    assert(reason() == 9);
    p.roleId = 15;
    d.curfew = 0;
    assert(reason() == 8);
    d.strike = 0;
    assert(reason() == 9);
    p.need = 68;
    at(15, 0);
    assert(reason() == 11);
    at(16, 0);
    assert(reason() == 12);
    at(15, 1);
    assert(reason() == 10);
    d.damage = 56;
    d.services = d.supply = 0;
    for (int j : d.links)
        test.districts[j].displaced = 100;
    assert(reason() == 5);
    int target = *std::find_if(d.links.begin(), d.links.end(), [&](int j) { return j != p.home; });
    auto &shelter = test.districts[target];
    shelter.displaced = 0;
    shelter.services = shelter.supply = 100;
    assert(reason() == 4 && test.forecastCivil(21).destination == target);

    // Un ordine in scadenza, ripresa in inglese e confronto con la giornata reale.
    for (auto file : {"crisi", "legami", "nuclei", "presidi", "provenienza"}) {
        Config c;
        assert(readConfig(std::string("scenari/") + file + ".cfg", c, err));
        World active(c), loaded;
        auto offer = active.offer(0, 5, 0);
        assert(offer.allowed && active.order(0, 5, 0));
        active.advance(offer.days - 1);
        assert(active.agents[0].busy == 1);
        const auto src = (dir / "civil").string();
        const auto dst = (dir / "civil-copy").string();
        assert(active.save(src));
        loaded.setEnglish(true);
        assert(loaded.load(src));
        World next = active;
        next.advance();
        const int stride = c.provenance ? 1 : 61;
        for (int id = 0; id < int(active.people.size()); id += stride) {
            const auto &before = active.people[id], &after = next.people[id];
            const auto plan = active.forecastCivil(id);
            if (id <= 1 || before.unit || before.roleId == 3) {
                assert(plan == empty);
                continue;
            }
            assert(plan.available && plan.day == next.day && plan.origin == before.district);
            assert(plan.destination == after.district && plan.activity == after.activityId);
            assert(activityName(plan.activity, false) == after.activity);
            assert(plan.reason >= 0 && plan.reason <= 12 && plan == loaded.forecastCivil(id));
        }
        assert(active.save(dst) && read(src) == read(dst));
        loaded.advance();
        loaded.setEnglish(false);
        assert(next.save(src) && loaded.save(dst) && read(src) == read(dst));
    }
}
void checkTrace(const fs::path &dir) {
    constexpr int ariel = 100, andres = 95, jorge = 174, carrillos = 1, tapajos = 11;
    const ReportTrace empty{};
    const auto src = (dir / "ariel.sav").string();
    const auto dst = (dir / "ariel-copy.sav").string();
    assert(World{}.traceReport(ariel, 0) == empty);
    Config c;
    std::string err;
    assert(readConfig("scenari/legami.cfg", c, err));
    World noRecord(c);
    noRecord.advance(2);
    assert(noRecord.traceReport(ariel, 0) == empty);
    assert(readConfig("scenari/provenienza.cfg", c, err));
    World w(c);
    assert(w.traceReport(-1, 0) == empty && w.traceReport(int(w.people.size()), 0) == empty);
    assert(w.traceReport(ariel, -1) == empty && w.traceReport(ariel, 2) == empty);
    assert(w.districts[carrillos].support == 48);
    assert((w.traceReport(ariel, 0) == ReportTrace{true, 0, 0, -1, 0, -1, -1, 1, 1}));
    w.advance();
    assert((w.traceReport(ariel, 0) == ReportTrace{true, 1, 2, 0, 3, 1, 1, 11, 1}));
    assert(w.traceReport(ariel, 1).received == 0);
    w.advance();
    assert(w.day == 3 && w.people[ariel].name == "Ariel Dominguez");
    const auto &p = w.people[ariel];
    assert(p.district == carrillos && p.contacts[0].person == andres && p.contacts[1].person == jorge);
    assert(std::count_if(w.people.begin(), w.people.begin() + ariel,
                         [](const auto &q) { return q.district == carrillos; }) == 32);
    assert(w.people[andres].name == "Andres Serra" && w.people[andres].district == tapajos);
    assert(w.people[jorge].name == "Jorge Lima" && w.people[jorge].district == carrillos);
    assert(p.contacts[0].report == 65 && p.contacts[1].report == 51);
    assert(w.save(src));
    const auto rng = w.rng;
    const auto neighbour = w.traceReport(ariel, 0), colleague = w.traceReport(ariel, 1);
    assert((neighbour == ReportTrace{true, 1, 2, 1, 2, 1, 1, 11, 1}));
    assert((colleague == ReportTrace{true, 2, 3, 0, 3, 1, 1, 1, 1}));
    assert(w.save(dst) && read(src) == read(dst) && w.rng == rng);
    World resumed;
    resumed.setEnglish(true);
    assert(resumed.load(src) && resumed.english);
    assert(resumed.traceReport(ariel, 0) == neighbour && resumed.traceReport(ariel, 1) == colleague);
    resumed.advance();
    assert((resumed.traceReport(ariel, 0) == ReportTrace{true, 3, 4, 0, 3, 11, 1, 1, 1}));
    assert(resumed.people[ariel].contacts[0].report == 68);
    resumed.setEnglish(false);
    w.advance();
    assert(w.save(src) && resumed.save(dst) && read(src) == read(dst));

    // Confronto indipendente con le posizioni alla vigilia di ogni ricezione.
    // Due giornate di riuso e la scadenza conservano gli stessi luoghi.
    std::vector<std::vector<int>> locations;
    bool expired = false, lastActive = false, changed = false, changedListener = false;
    World actual(c);
    for (int day = 1; day <= 12; ++day) {
        if (day > 1)
            actual.advance();
        auto &positions = locations.emplace_back();
        for (const auto &person : actual.people)
            positions.push_back(person.district);
        for (int id = 0; id < int(actual.people.size()); ++id) {
            for (int k : {0, 1}) {
                const auto t = actual.traceReport(id, k);
                const auto &link = actual.people[id].contacts[k];
                assert(t.available && t.received == link.lastDay);
                assert(t.recipientNow == positions[id] && t.sourceNow == positions[link.person]);
                if (!link.lastDay) {
                    assert(t.observed == 0 && t.origin == -1 && t.recipient == -1);
                    assert(t.remaining == 0 && t.age == -1);
                    continue;
                }
                assert(t.observed + 1 == t.received && t.age == day - t.received);
                const auto &then = locations.at(t.observed - 1);
                assert(t.origin == then[link.person] && t.recipient == then[id]);
                assert(t.remaining == (t.age < 3 ? 3 - t.age : 0));
                lastActive |= t.age == 2;
                expired |= t.age == 3;
                changed |= t.age >= 3 && t.sourceNow != t.origin;
                changedListener |= t.age >= 3 && t.recipientNow != t.recipient;
            }
        }
    }
    assert(expired && lastActive && changed && changedListener);

    // Nessun avanzamento richiesto, anche alla chiusura del calendario.
    World edge = w;
    edge.day = 1000000;
    auto &contact = edge.people[ariel].contacts[0];
    assert(edge.traceReport(ariel, 0).available && edge.traceReport(ariel, 0).remaining == 0);
    contact.lastDay = edge.day;
    contact.report = 0;
    assert(edge.traceReport(ariel, 0).remaining == 3);
    contact.lastDay++;
    assert(edge.traceReport(ariel, 0) == empty);
    contact.lastDay = 1;
    assert(edge.traceReport(ariel, 0) == empty);
    contact.lastDay = 2;
    contact.person = -1;
    assert(edge.traceReport(ariel, 0) == empty);
    contact.person = int(edge.people.size());
    assert(edge.traceReport(ariel, 0) == empty);
    contact.person = ariel;
    assert(edge.traceReport(ariel, 0) == empty);
}
void checkProvenance(const fs::path &dir) {
    Config cfg;
    std::string err;
    auto parse = [&](const char *txt, Config &out) {
        std::ofstream(dir / "origins.cfg") << txt;
        return readConfig((dir / "origins.cfg").string(), out, err);
    };
    for (auto bad : {"provenance=1", "sandbox=1\nprovenance=1", "contacts=1\nprovenance=1",
                     "provenance=2", "provenance=-1", "provenance=1\nprovenance=0"})
        assert(!parse(bad, cfg) && !cfg.provenance && !cfg.contacts && !cfg.sandbox);
    assert(parse("provenance=0", cfg) && !cfg.provenance);
    assert(parse("provenance=1\ncontacts=1\nsandbox=1", cfg) && cfg.provenance);
    cfg.contacts = false;
    try {
        World invalid(cfg);
        assert(false);
    } catch (const std::invalid_argument &) {
    }
    assert(readConfig("scenari/provenienza.cfg", cfg, err) && cfg.provenance);
    World w(cfg);
    const auto path = (dir / "origins.sav").string();
    assert(w.save(path) && read(path).starts_with("SAO_8 "));
    World fresh;
    assert(fresh.load(path) && fresh.config.provenance);
    for (const auto &p : fresh.people)
        for (auto &link : p.contacts)
            assert(!link.lastDay && link.origin == -1 && link.recipient == -1 && !link.familiarity);

    // Per ogni rapporto, la posizione iniziale equivale a previous dopo il passo.
    // Una notizia riutilizzata conserva entrambi i luoghi anche dopo la scadenza.
    bool low = false, high = false, expired = false, reused = false, moved = false;
    for (int step = 0; step < 60; ++step) {
        const auto before = w.people;
        w.advance();
        for (size_t id = 0; id < before.size(); ++id) {
            const auto &p = w.people[id];
            int raw = 0;
            for (int k : {0, 1}) {
                const auto &prior = before[id].contacts[k], &now = p.contacts[k];
                const int age = w.day - now.lastDay;
                if (now.lastDay == w.day) {
                    assert(now.origin == before[now.person].district && now.recipient == before[id].district);
                    const int increment = now.origin == now.recipient ? 1 : -1;
                    assert(now.familiarity == std::clamp(prior.familiarity + increment, -4, 4));
                    low |= now.familiarity == -4;
                    high |= now.familiarity == 4;
                } else {
                    assert(now.origin == prior.origin && now.recipient == prior.recipient &&
                           now.familiarity == prior.familiarity);
                    expired |= now.lastDay && age >= 3;
                    reused |= now.lastDay && age < 3;
                    moved |= now.lastDay && now.origin != w.people[now.person].district;
                }
                if (now.lastDay && age < 3) {
                    int trust = std::clamp(now.trust + 3 * now.familiarity, 5, 95);
                    raw += (now.report - before[id].opinion) * trust * (3 - age);
                }
            }
            assert(p.influence == std::clamp(raw / 700, -8, 8));
        }
    }
    assert(low && high && expired && reused && moved);
    const auto &fabio = w.people.at(21);
    assert(fabio.district == 9 && fabio.opinion == 24);
    assert((fabio.contacts[0] == Contact{17,72,34,61,0,9,-4}));
    assert((fabio.contacts[1] == Contact{55,63,36,61,0,9,-4}));
    const auto f = w.forecastListening(21);
    assert(f.day == 62 && f.weights[0] == 1830 && f.weights[1] == 1224);
    assert(f.influence == 4 && f.returnBias == -6);
    assert(w.save(path));
    const auto bytes = read(path);
    auto body = bytes.substr(bytes.find('\n') + 1);
    auto reject = [&](std::string bad) {
        unsigned sum = 2166136261u;
        for (unsigned char ch : bad)
            sum = (sum ^ ch) * 16777619u;
        std::ofstream(dir / "bad-origins", std::ios::binary) << "SAO_8 " << sum << '\n' << bad;
        assert(!w.load((dir / "bad-origins").string()));
        assert(w.save(path) && read(path) == bytes);
    };
    size_t mode = 0;
    for (int i = 0; i < 27; ++i)
        mode = body.find('\n', mode) + 1;
    assert(body.substr(mode, 7) == "1 0 1 0");
    for (const auto *row : {"0 0 1 0", "1 0 0 0", "1 2 1 0", "1 0 1 3", "1 0 1 2"})
        reject(std::string(body).replace(mode, 7, row));
    const std::string contact = "17 72 34 61 0 9 -4 ";
    const auto at = body.find(contact);
    assert(at != std::string::npos);
    for (const auto *row : {"17 72 34 61 -1 9 -4 ", "17 72 34 61 0 26 -4 ", "17 72 34 61 0 9 -5 ",
                            "17 72 34 61 0 9 5 ", "17 72 34 61 1 9 -4 ", "17 72 34 61 0 8 -4 ",
                            "17 72 0 0 0 9 0 ", "17 72 0 0 -1 -1 1 ", "17 72 34 61 0 9 4 "})
        reject(std::string(body).replace(at, contact.size(), row));
    reject(body.substr(0, at + 12));

    // Tutte e sei le combinazioni di Presidi e Nuclei, con ripresa bilingue.
    for (bool deployed : {false, true}) {
        cfg.coordination = deployed;
        for (int mode : {0, 1, 2}) {
            cfg.households = mode;
            World active(cfg), copy;
            active.advance(30);
            assert(active.save(path) && read(path).starts_with("SAO_8 "));
            copy.setEnglish(true);
            assert(copy.load(path) && copy.english && copy.config.provenance);
            assert(copy.config.coordination == deployed && copy.config.households == mode);
            assert(copy.forecastListening(21) == active.forecastListening(21));
            copy.advance(60);
            active.advance(60);
            copy.setEnglish(false);
            assert(active.save(path) && copy.save((dir / "origins-resume").string()));
            assert(read(path) == read(dir / "origins-resume"));
        }
    }
    w.advance();
    assert(w.people[21].contacts == f.contacts && w.people[21].influence == f.influence);
}
void checkListening(const fs::path &dir) {
    const ListeningForecast empty{};
    assert(World{}.forecastListening(0) == empty);
    Config c;
    c.sandbox = true;
    World isolated(c);
    assert(isolated.forecastListening(21) == empty);
    isolated.config.contacts = true;
    assert(isolated.forecastListening(21) == empty); // nessun legame inizializzato
    std::string err;
    assert(readConfig("scenari/legami.cfg", c, err));
    World sample(c);
    assert(sample.forecastListening(-1) == empty);
    assert(sample.forecastListening(int(sample.people.size())) == empty);
    sample.day = 0;
    assert(sample.forecastListening(21) == empty);
    sample.day = 999999;
    assert(sample.forecastListening(21).day == 1000000);
    sample.advance();
    assert(sample.forecastListening(21) == empty);

    // Nessuna notizia, nuova ricezione, due giorni di riuso e scadenza.
    bool absent = false, expired = false, ageSeen[3]{}, weekly = false;
    auto verify = [&](const World &today, int stride) {
        World tomorrow = today;
        tomorrow.advance();
        for (int id = 0; id < int(today.people.size()); id += stride) {
            const auto f = today.forecastListening(id);
            const auto &p = today.people[id], &q = tomorrow.people[id];
            assert(f.available && f.day == tomorrow.day && f.contacts == q.contacts);
            assert(f.influence == q.influence && f.returnBias == q.returnBias);
            int raw = 0;
            for (int k : {0, 1}) {
                const auto &before = p.contacts[k], &after = f.contacts[k];
                const int age = f.day - after.lastDay;
                assert(after.person == before.person && age >= 0);
                if (age) {
                    assert(after.lastDay == before.lastDay && after.report == before.report);
                    if (before.trust != after.trust) {
                        assert(f.day % 7 == 0);
                        weekly = true;
                    }
                }
                if (!after.lastDay || age >= 3) {
                    assert(f.weights[k] == 0);
                    absent |= !after.lastDay;
                    expired |= after.lastDay > 0 && age == 3;
                } else {
                    ageSeen[age] = true;
                    int expected = (after.report - p.opinion) * after.trust * (3 - age);
                    assert(f.weights[k] == expected);
                    raw += expected;
                }
            }
            assert(std::clamp(raw / 700, -8, 8) == f.influence);
        }
    };
    World first(c);
    verify(first, 9);
    first.advance(5);
    verify(first, 7);
    assert(absent && expired && ageSeen[0] && ageSeen[1] && ageSeen[2] && weekly);

    // SAO_5, SAO_6 e SAO_7. Dopo la consultazione resta identico anche
    // il contenuto dell'archivio. La lingua della ripresa è indipendente.
    for (auto file : {"legami", "nuclei", "presidi"}) {
        Config cfg;
        assert(readConfig(std::string("scenari/") + file + ".cfg", cfg, err));
        World w(cfg);
        w.advance(60);
        const auto path = (dir / "listening").string();
        assert(w.save(path));
        const auto bytes = read(path);
        const auto rng = w.rng;
        auto f = w.forecastListening(21);
        if (!cfg.households) {
            assert(w.people[21].opinion == 24 && w.districts[0].support == 23);
            assert((f.contacts[0] == Contact{17, 74, 34, 62}));
            assert((f.contacts[1] == Contact{55, 63, 36, 61}));
            assert(f.weights[0] == 2220 && f.weights[1] == 1512);
            assert(f.influence == 5 && f.returnBias == -6);
        }
        verify(w, cfg.households ? 17 : 1);
        assert(w.day == 61 && w.rng == rng && f == w.forecastListening(21));
        assert(w.save(path) && bytes == read(path));
        World resumed;
        resumed.setEnglish(true);
        assert(resumed.load(path) && resumed.english && resumed.forecastListening(21) == f);
        resumed.advance();
        assert(resumed.people[21].contacts == f.contacts);
        if (!cfg.households)
            assert(resumed.people[21].opinion == 23);
        resumed.setEnglish(false);
        w.advance();
        assert(w.save(path) && resumed.save((dir / "listening-en").string()));
        assert(read(path) == read(dir / "listening-en"));
    }
}
void checkContinuity(const fs::path &dir) {
    using Outlook = std::array<ServiceWindow, 26>;
    const Outlook empty{};
    assert(World{}.serviceOutlook() == empty);

    // Confronto indipendente con singole giornate effettive. La serie più
    // lunga è ricavata dagli intervalli fra giorni con servizi almeno a 40.
    auto verify = [](World actual, const Outlook &result, int duration) {
        for (const auto &window : result)
            assert(int(window.days.size()) == duration);
        for (int step = 0; step < duration; ++step) {
            actual.advance();
            for (int i = 0; i < 26; ++i) {
                auto count = [&](int role) {
                    return std::count_if(actual.people.begin(), actual.people.end(),
                                         [&](const Person &p) { return p.roleId == role && p.district == i; });
                };
                const auto &row = result[i].days[step];
                assert(row.services == actual.districts[i].services);
                assert(row.police == count(8) && row.garrison == count(9));
            }
        }
        for (const auto &window : result) {
            int ok = 0, present = 0, longest = 0, begin = 0;
            for (int j = 0; j < duration; ++j) {
                const auto &row = window.days[j];
                present += row.police + row.garrison > 0;
                if (row.services >= 40) {
                    ++ok;
                    longest = std::max(longest, j - begin);
                    begin = j + 1;
                }
            }
            assert(window.longest == std::max(longest, duration - begin));
            assert(window.lowDays == duration - ok && window.uncovered == duration - present);
        }
    };
    Config c;
    std::string err;
    assert(readConfig("scenari/presidi.cfg", c, err));
    World w(c);
    auto outlook = w.serviceOutlook();
    verify(w, outlook, 30);
    const auto &hq = outlook[6];
    assert(w.day == 1 && w.districts[6].services == 35);
    assert(hq.lowDays == 2 && hq.longest == 1 && hq.uncovered == 3);
    assert((hq.days.front() == ServiceDay{37, 3, 3}));
    assert((hq.days[1] == ServiceDay{40, 3, 3}));
    assert((hq.days.back() == ServiceDay{38, 13, 3}));
    for (int day : {11, 12, 24})
        assert(!hq.days[day - 2].police && !hq.days[day - 2].garrison);
    // Le chiusure 39 e 40 si trovano ai lati opposti della soglia.
    assert(outlook[20].days[22].services == 39 && outlook[20].days[23].services == 40);
    assert(outlook[20].lowDays == 2 && outlook[20].longest == 2);
    assert(outlook[5].days.front().services == 40 && !outlook[5].lowDays && !outlook[5].longest);

    // Varianti SAO_3, 5, 6 e 7. Un ordine già avviato scade sulla copia,
    // ma rimane in corso nella partita, anche dopo più consultazioni.
    for (auto file : {"crisi", "legami", "nuclei", "presidi"}) {
        Config cfg;
        assert(readConfig(std::string("scenari/") + file + ".cfg", cfg, err));
        World active(cfg);
        const auto plain = active.serviceOutlook();
        if (cfg.households && !cfg.coordination)
            assert(plain[6].lowDays == 1 && plain[6].longest == 1 && plain[6].uncovered == 6);
        assert(active.order(0, 5, 6));
        const auto path = (dir / "continuity").string();
        assert(active.save(path));
        const auto state = read(path);
        auto withOrder = active.serviceOutlook();
        if (cfg.coordination)
            assert(withOrder != plain);
        verify(active, withOrder, 30);
        assert(active.serviceOutlook() == withOrder);
        assert(active.day == 1 && active.agents[0].busy > 0);
        assert(active.save(path) && read(path) == state);
        World loaded;
        loaded.setEnglish(true);
        assert(loaded.load(path) && loaded.english && loaded.serviceOutlook() == withOrder);
        loaded.advance();
        auto shifted = loaded.serviceOutlook();
        for (size_t i = 0; i < shifted.size(); ++i)
            assert(std::equal(withOrder[i].days.begin() + 1, withOrder[i].days.end(), shifted[i].days.begin()));
        loaded.advance(29);
        loaded.setEnglish(false);
        active.advance(30);
        assert(active.save(path) && loaded.save((dir / "continuity-en").string()));
        assert(read(path) == read(dir / "continuity-en"));
    }
    for (int remaining : {31, 30, 29, 1, 0}) {
        w.day = 1000000 - remaining;
        const auto final = w.serviceOutlook();
        verify(w, final, std::min(remaining, 30));
        if (!remaining)
            assert(final == empty);
    }
}
void checkDeployment(const fs::path &dir) {
    Config c;
    std::string err;
    auto input = [&](const char *text) {
        std::ofstream(dir / "deployment.cfg") << text;
        return readConfig((dir / "deployment.cfg").string(), c, err);
    };
    assert(input("coordination=0") && !c.coordination);
    assert(input("coordination=1\nsandbox=1") && c.coordination);
    c.sandbox = false;
    for (auto bad : {"coordination=1", "sandbox=0\ncoordination=1", "sandbox=1\ncoordination=2",
                     "coordination=-1", "coordination=0\ncoordination=0"})
        assert(!input(bad) && c.coordination);
    c.sandbox = false;
    try {
        World invalid(c);
        assert(false);
    } catch (const std::invalid_argument &) {
    }
    assert(readConfig("scenari/presidi.cfg", c, err));
    World w(c);
    auto f = w.forecastUnit(9);
    assert(f.coordinated && f.destination == 0 && f.preferred == 0 && f.reason == 0);
    assert(f.roll == 64 && f.drive == 93);
    assert((f.places == std::vector<int>{0, 2, 9, 8}));
    assert((f.scores == std::vector<int>{46, 36, 38, 51}));
    assert((f.peers == std::vector<int>{0, 1, 1, 1}));
    assert(f.backtrack == std::vector<int>(4) && f.emergency == std::vector<int>(4));
    w.advance();
    assert(w.people[9].district == f.destination);

    Config plain;
    plain.sandbox = plain.coordination = true;
    World sample(plain);
    auto &subject = sample.people[9];
    subject.previous = 2;
    int count = 0;
    for (auto &p : sample.people)
        if (&p != &subject && p.roleId == 8)
            p.district = (++count <= 5) ? 2 : 1;
    auto &d = sample.districts[2];
    d.strike = d.curfew = d.damage = d.guard = 0;
    d.tension = 84;
    d.services = 26;
    auto check = [&](bool emergency, int score) {
        auto x = sample.forecastUnit(9);
        assert(x.peers[0] == 0 && x.peers[1] == 5 && x.backtrack[1]);
        assert(x.emergency[1] == emergency && x.scores[1] == score);
    };
    check(false, 64);
    d.tension = 85;
    check(true, 85);
    d.tension = 84;
    d.services = 25;
    check(true, 84);
    subject.previous = 0;
    assert(!sample.forecastUnit(9).backtrack[0]);
    subject.district = 2;
    subject.drive = 0;
    bool direct = false;
    for (int i = 1; i < 300 && !direct; ++i) {
        sample.day = i;
        auto x = sample.forecastUnit(9);
        if (x.roll > 90) {
            assert(x.reason == 1 && x.destination == subject.home);
            direct = true;
        }
    }
    assert(direct);

    const auto path = (dir / "deployment.sav").string();
    for (int mode = -1; mode <= 2; ++mode) {
        c.contacts = mode >= 0;
        c.households = std::max(mode, 0);
        World active(c);
        active.advance(40);
        assert(active.save(path) && read(path).starts_with("SAO_7 "));
        World loaded;
        loaded.setEnglish(true);
        assert(loaded.load(path) && loaded.english && loaded.config.coordination);
        assert(loaded.config.contacts == c.contacts && loaded.config.households == c.households);
        assert(loaded.forecastUnit(9) == active.forecastUnit(9));
        loaded.advance(50);
        loaded.setEnglish(false);
        active.advance(50);
        assert(active.save(path) && loaded.save((dir / "resume-deployment").string()));
        assert(read(path) == read(dir / "resume-deployment"));
    }
    const auto intact = read(path);
    auto body = intact.substr(intact.find('\n') + 1);
    size_t mode = 0;
    for (int i = 0; i < 27; ++i)
        mode = body.find('\n', mode) + 1;
    assert(body.substr(mode, 7) == "1 1 2 \n");
    World restored;
    assert(restored.load(path));
    for (auto fields : {"0 1 2", "1 0 2", "1 1 3", "2 1 2", "1 2 2"}) {
        auto bad = std::string(body).replace(mode, 5, fields);
        unsigned sum = 2166136261u;
        for (unsigned char ch : bad)
            sum = (sum ^ ch) * 16777619u;
        std::ofstream(dir / "bad-deployment") << "SAO_7 " << sum << '\n' << bad;
        assert(!restored.load((dir / "bad-deployment").string()));
        assert(restored.save(path) && read(path) == intact);
    }
}
void checkForecast(const fs::path &dir) {
    Config cfg;
    std::string err;
    assert(readConfig("scenari/nuclei.cfg", cfg, err));
    World w(cfg);
    const auto unavailable = UnitForecast{};
    assert(World{}.forecastUnit(9) == unavailable);
    for (int id : {-1, 0, 1, 2, 8, 21, int(w.people.size())})
        assert(w.forecastUnit(id) == unavailable);

    // Esempio della guida. Nessuna consultazione fa scorrere il calendario.
    assert(w.save((dir / "unit-before").string()));
    const auto first = w.forecastUnit(9);
    assert(first.available && first.day == 2 && first.origin == 0 && first.preferred == 8);
    assert(first.destination == 8 && first.reason == 0 && first.roll == 64 && first.drive == 93);
    assert((first.places == std::vector<int>{0, 2, 9, 8}));
    assert((first.scores == std::vector<int>{46, 40, 42, 55}));
    assert(w.forecastUnit(9) == first && w.day == 1 && w.people[9].name == "Juan Ferro");
    assert(w.save((dir / "unit-after").string()));
    assert(read(dir / "unit-before") == read(dir / "unit-after"));
    w.advance();
    assert(w.people[9].district == first.destination);
    w.day = 999999;
    assert(w.forecastUnit(9).day == 1000000);
    w.day = 1000000;
    assert(w.forecastUnit(9) == unavailable);

    // I punteggi 10,15,16,21 escludono un salto di 5 sia sul punto
    // iniziale sia sulla nuova preferenza. Il massimo semplice sarebbe 21.
    Config simple;
    simple.sandbox = true;
    World synthetic(simple);
    auto &subject = synthetic.people[9];
    const int scores[] = {10,15,16,21};
    for (int i = 0; i < 4; ++i) {
        auto &d = synthetic.districts[first.places[i]];
        d.tension = scores[i];
        d.strike = d.curfew = d.damage = d.guard = 0;
    }
    subject.drive = 100;
    auto choice = synthetic.forecastUnit(9);
    assert((choice.scores == std::vector<int>{10,15,16,21}));
    assert(choice.reason == 0 && choice.preferred == 9 && choice.destination == 9);
    subject.drive = choice.roll;
    choice = synthetic.forecastUnit(9);
    assert(choice.reason == 2 && choice.destination == choice.origin);
    subject.district = 8;
    subject.drive = 0;
    bool ninety = false, higher = false;
    for (int i = 1; i < 3000 && !(ninety && higher); ++i) {
        synthetic.day = i;
        auto f = synthetic.forecastUnit(9);
        if (f.roll == 90) {
            assert(f.reason == 2 && f.destination == 8);
            ninety = true;
        } else if (f.roll > 90) {
            assert(f.reason == 1 && f.destination == subject.home);
            subject.drive = 100;
            assert(synthetic.forecastUnit(9).reason == 0);
            subject.drive = 0;
            higher = true;
        }
    }
    assert(ninety && higher);

    // Le quattro varianti di salvataggio devono produrre lo stesso passo della
    // partita reale, con una missione in scadenza e dopo un cambio di lingua.
    for (auto file : {"crisi", "legami", "nuclei-controllo", "nuclei", "presidi"}) {
        Config c;
        assert(readConfig(std::string("scenari/") + file + ".cfg", c, err));
        World active(c);
        auto due = active.offer(0, 5, 0);
        assert(due.allowed && active.order(0, 5, 0));
        active.advance(due.days - 1);
        assert(!active.pending.empty() && active.agents[0].busy == 1);
        const auto path = (dir / "unit-pending").string();
        assert(active.save(path));
        World resumed;
        resumed.setEnglish(true);
        assert(resumed.load(path) && resumed.english);
        World next = active;
        next.advance();
        assert(next.rng != active.rng);
        bool seen[11]{};
        for (int id = 0; id < int(active.people.size()); ++id) {
            const auto &p = active.people[id];
            if (!p.unit && p.roleId != 3) {
                assert(!active.forecastUnit(id).available);
                continue;
            }
            auto f = active.forecastUnit(id);
            assert(f.available && f == resumed.forecastUnit(id));
            assert(f.day == next.day && f.origin == p.district && f.drive == p.drive);
            assert(f.destination == next.people[id].district && f.places.front() == f.origin);
            assert(f.scores.size() == f.places.size());
            assert(f.coordinated == (c.coordination && (p.roleId == 8 || p.roleId == 9)));
            auto n = f.coordinated ? f.places.size() : 0;
            assert(f.peers.size() == n && f.backtrack.size() == n && f.emergency.size() == n);
            const auto &links = active.districts[p.district].links;
            assert(std::equal(links.begin(), links.end(), f.places.begin()+1, f.places.end()));
            seen[p.roleId] = true;
        }
        assert(seen[3] && seen[8] && seen[9] && seen[10]);
        assert(active.save((dir / "unit-copy").string()) && read(path) == read(dir / "unit-copy"));
        resumed.advance();
        resumed.setEnglish(false);
        assert(next.save(path) && resumed.save((dir / "unit-copy").string()));
        assert(read(path) == read(dir / "unit-copy"));
    }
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
void checkHouseholds(const fs::path &dir) {
    std::string err;
    Config plain, watch, effect;
    assert(readConfig("scenari/legami.cfg", plain, err) && !plain.households);
    assert(readConfig("scenari/nuclei-controllo.cfg", watch, err) && watch.households == 1);
    assert(readConfig("scenari/nuclei.cfg", effect, err) && effect.households == 2);
    for (auto line : {"households=1", "sandbox=1\nhouseholds=1", "contacts=1\nhouseholds=2",
                      "sandbox=1\ncontacts=1\nhouseholds=3", "households=-1",
                      "sandbox=1\ncontacts=1\nhouseholds=2\nhouseholds=1"}) {
        std::ofstream(dir / "hh.cfg") << line;
        Config cfg;
        assert(!readConfig((dir / "hh.cfg").string(), cfg, err) && cfg.households == 0);
    }
    std::ofstream(dir / "hh.cfg") << "households=1\ncontacts=1\nsandbox=1\n";
    Config ordered;
    assert(readConfig((dir / "hh.cfg").string(), ordered, err) && ordered.households == 1);
    for (int bad : {-1, 1, 2, 3}) {
        Config cfg;
        cfg.households = bad;
        bool rejected = false;
        try {
            World invalid(cfg);
        } catch (const std::invalid_argument &) {
            rejected = true;
        }
        assert(rejected);
    }

    auto path = (dir / "households").string();
    for (int density : {8, 9, 52, 128}) {
        auto cfg = watch;
        cfg.density = density;
        World w(cfg);
        std::vector<int> counts(w.people.size());
        for (int i = 0; i < int(w.people.size()); ++i) {
            const auto &p = w.people[i];
            assert(!p.householdBias);
            if (i < 2 || p.unit || p.roleId == 3) {
                assert(p.household == -1);
            } else {
                assert(p.household >= 0 && p.household <= i);
                const auto &first = w.people[p.household];
                assert(first.home == p.home && first.household == p.household);
                ++counts[p.household];
            }
        }
        for (int n : counts)
            assert(n == 0 || (n >= 2 && n <= 4));
        assert(w.save(path) && read(path).starts_with("SAO_6 "));
        assert(w.load(path));
    }

    // Isoliamo un nucleo di quattro persone. Anche se qualcuno si muove
    // durante il passo, il segnale di ciascuno dipende solo dalla vigilia.
    World sample(watch);
    std::vector<int> group;
    for (int i = 0; i < int(sample.people.size()); ++i) {
        if (sample.people[i].household != i)
            continue;
        group.clear();
        for (int j = i; j < int(sample.people.size()); ++j)
            if (sample.people[j].household == i)
                group.push_back(j);
        if (group.size() == 4)
            break;
    }
    assert(group.size() == 4);
    for (int away = 1; away <= 4; ++away) {
        World trial = sample;
        for (int i = 0; i < away; ++i) {
            auto &p = trial.people[group[i]];
            p.district = trial.districts[p.home].links.front();
            p.displacedDays = 1;
        }
        trial.advance();
        constexpr int expected[] = {0, 8, 5, -2, -8};
        for (int i = 0; i < 4; ++i)
            assert(trial.people[group[i]].householdBias == (i < away ? expected[away] : 0));
    }
    World baseline(plain), observed(watch), applied(effect);
    int nonzero = 0, differences = 0;
    for (int day = 2; day <= 91; ++day) {
        baseline.advance();
        observed.advance();
        applied.advance();
        assert(baseline.rng == observed.rng && observed.rng == applied.rng);
        for (size_t i = 0; i < applied.people.size(); ++i) {
            const auto &p = baseline.people[i], &q = observed.people[i], &r = applied.people[i];
            assert(p.household == -1 && p.householdBias == 0);
            assert(q.household == r.household && q.household == sample.people[i].household);
            assert(p.district == q.district && p.contacts == q.contacts && p.activityId == q.activityId &&
                   p.opinion == q.opinion && p.evacuations == q.evacuations);
            nonzero += q.householdBias != 0;
            differences += q.displacedDays != r.displacedDays;
        }
        if (day == 61) {
            assert(applied.save(path));
            World en;
            en.setEnglish(true);
            assert(en.load(path) && en.english && en.config.households == 2);
            en.advance(30);
            en.setEnglish(false);
            assert(en.save((dir / "hh-resume").string()));
        }
    }
    assert(nonzero && differences);
    assert(baseline.csv((dir / "base.csv").string()) && observed.csv((dir / "watch.csv").string()));
    assert(read(dir / "base.csv") == read(dir / "watch.csv"));
    assert(applied.save(path) && read(path) == read(dir / "hh-resume"));
    assert(observed.save((dir / "watch").string()));
    const auto intact = read(path);
    auto body = intact.substr(intact.find('\n') + 1);
    auto mutate = [&](const std::string &bad) {
        unsigned sum = 2166136261u;
        for (unsigned char c : bad)
            sum = (sum ^ c) * 16777619u;
        std::ofstream(dir / "hh-bad") << "SAO_6 " << sum << '\n' << bad;
        assert(!applied.load((dir / "hh-bad").string()));
        assert(applied.save(path) && read(path) == intact);
    };
    size_t mode = 0;
    for (int i = 0; i < 27; ++i)
        mode = body.find('\n', mode) + 1;
    assert(body.substr(mode, 3) == "2 \n");
    mutate(std::string(body).replace(mode, 1, "0"));
    mutate(std::string(body).replace(mode, 1, "3"));
    auto start = body.size();
    for (size_t i = 0; i < applied.people.size(); ++i)
        start = body.rfind('\n', start - 2) + 1;
    assert(body.substr(start, 6) == "-1 0 \n");
    mutate(body.substr(0, start));
    mutate(body.substr(0, body.size() - 6));
    mutate(std::string(body).replace(start, 2, "0"));
    mutate(std::string(body).replace(start + 3, 1, "1"));
    mutate(std::string(body).replace(start + 3, 1, "-9"));
    mutate(body + "0 0\n");
    for (const auto &p : applied.people) {
        if (p.householdBias != 0) {
            auto pos = body.find(' ', start) + 1;
            mutate(std::string(body).replace(pos, body.find(' ', pos) - pos, "0"));
            break;
        }
        start = body.find('\n', start) + 1;
    }
    assert(applied.load((dir / "watch").string()) && applied.config.households == 1);
    assert(baseline.save(path) && read(path).starts_with("SAO_5 "));
    assert(applied.load(path) && !applied.config.households);
    for (const auto &p : applied.people)
        assert(p.household == -1 && !p.householdBias);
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
    assert(archive.starts_with("SAO_5 "));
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
        std::ofstream(dir / "bad-network") << "SAO_5 " << sum << '\n' << bad;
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
    // Il primo blocco conserva esattamente il formato SAO_4.
    auto journal = [](const std::string &bytes) {
        size_t pos = bytes.rfind("\n1360 2 \n") + 1;
        assert(pos != 0);
        for (int line = 0; line < 1 + 3 * 1360; ++line) {
            pos = bytes.find('\n', pos) + 1;
            assert(pos != 0);
        }
        return pos;
    };
    auto start = journal(data);
    reject(data.substr(0, start));
    reject(std::string(data).replace(start, 1, "0"));
    reject(std::string(data).replace(start, 1, "27"));
    auto firstPerson = data.find('\n', start) + 1;
    for (auto line : {"0 5", "1 0", "0 -1", "0 1 4 0 9 10"})
        reject(std::string(data).replace(firstPerson, data.find('\n', firstPerson)-firstPerson, line));

    auto path = (dir / "journey").string();
    assert(original.save(path) && read(path).starts_with("SAO_5 "));
    World journey;
    assert(journey.load(path) && journey.journalStart == 1);
    for (const auto &p : journey.people)
        assert(!p.earlierEvacuations && p.evacuations.empty());
    journey.advance(60);
    assert(journey.save(path));
    auto g61 = read(path);
    auto body = g61.substr(g61.find('\n') + 1);
    auto at = body.find("\n21 0 9 0 ", journal(body));
    assert(at != std::string::npos);
    for (auto invalid : {"0 0 9 0", "62 0 9 0", "20 0 9 0", "21 0 0 0", "21 0 26 0",
                         "21 -1 9 0", "21 26 9 0", "21 9 9 0", "21 0 9 21", "21 0 9 62", "21 0 9 54"})
        reject(std::string(body).replace(at+1, 8, invalid));

    // Migreremo soltanto le partenze ancora aperte. La sorgente del viaggio è ignota.
    auto old = body.substr(0, journal(body));
    unsigned sum = 2166136261u;
    for (unsigned char c : old)
        sum = (sum ^ c) * 16777619u;
    std::ofstream(path) << "SAO_4 " << sum << '\n' << old;
    World legacy;
    legacy.setEnglish(true);
    assert(legacy.load(path) && legacy.journalStart == 61 && legacy.english);
    assert((legacy.people[21].evacuations == std::vector<Evacuation>{{21,-1,9,0}}));
    for (const auto &p : legacy.people)
        assert(p.evacuations.size() == size_t(p.displacedDays > 0) && !p.earlierEvacuations);
    assert(legacy.save(path) && read(path).starts_with("SAO_5 "));
    World restored;
    restored.setEnglish(false);
    assert(restored.load(path) && !restored.english && restored.journalStart == 61);
    restored.advance(2);
    journey.advance(2);
    assert((restored.people[21].evacuations == std::vector<Evacuation>{{21,-1,9,63}}));
    assert(restored.rng == journey.rng && restored.save(path));
    assert(restored.csv((dir/"after.csv").string()) && journey.csv((dir/"before.csv").string()));
    assert(read(dir/"after.csv") == read(dir/"before.csv"));

    // Confronto con un elenco completo delle partenze e dei rientri.
    World longRun(network);
    std::vector<std::vector<Evacuation>> exhaustive(longRun.people.size());
    while (longRun.day < 261) {
        longRun.advance();
        for (size_t j=0; j<longRun.people.size(); ++j) {
            const auto &p = longRun.people[j];
            auto &events = exhaustive[j];
            if (p.displacedDays == 1)
                events.push_back({longRun.day, p.previous, p.district, 0});
            if (!p.displacedDays && !events.empty() && !events.back().returned)
                events.back().returned = longRun.day;
            assert(p.earlierEvacuations == (events.size() > 4));
            assert(p.evacuations.size() == std::min<size_t>(4, events.size()));
            assert(std::equal(p.evacuations.rbegin(), p.evacuations.rend(), events.rbegin()));
        }
    }
    assert(std::any_of(longRun.people.begin(), longRun.people.end(),
                       [](const Person &p){return p.earlierEvacuations;}));
    assert(longRun.save(path) && restored.load(path));
    for (auto &p : restored.people) {
        if (!p.earlierEvacuations) continue;
        std::swap(p.evacuations[0], p.evacuations[1]);
        assert(!restored.save(path));
        break;
    }
    for (const auto &p : baseline.people)
        assert(p.evacuations.empty() && !p.earlierEvacuations);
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
    checkForecast(dir);
    checkDeployment(dir);
    checkContinuity(dir);
    checkListening(dir);
    checkProvenance(dir);
    checkTrace(dir);
    checkCivil(dir);
    checkMutual(dir);
    checkRequests(dir);
    checkWork(dir);
    checkShifts(dir);
    checkShiftOutlook(dir);
    checkGovernment(dir);
    checkCouncil(dir);
    checkReview(dir);
    checkReviewOutlook(dir);
    checkReportBounds(dir);
    checkBulletin(dir);
    checkHandovers(dir);
    checkResponse(dir);
    checkFlows();
    checkHosting(dir);
    checkHostingOutlook(dir);
    checkHostingPaths(dir);
    checkHostLoad(dir);
    checkLoadOutlook(dir);
    checkSeparation(dir);
    checkContacts(dir);
    checkHouseholds(dir);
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
