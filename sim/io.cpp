#include "sim.hpp"
#include <algorithm>
#include <charconv>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <limits>
#include <set>
#include <sstream>
#include <stdexcept>
#include <utility>
namespace ci {
namespace {
using std::string;
namespace fs = std::filesystem;
bool valid(const Config &c, bool complete = true) {
    if (complete && c.contacts && !c.sandbox)
        return false;
    for (auto &d : c.local)
        for (int v : {d.support, d.services, d.rumors, d.supply, d.tension})
            if (v < -1 || v > 100)
                return false;
    return c.difficulty >= 1 && c.difficulty <= 3 && c.crisis >= 0 && c.crisis <= 100 && c.repression >= 0 &&
           c.repression <= 100 && c.rumors >= 0 && c.rumors <= 100 && c.budget >= 0 && c.budget <= 10000 &&
           c.deadline >= 10 && c.deadline <= 3650 && c.density >= 8 && c.density <= 128;
}
string trim(string s) {
    auto first = s.find_first_not_of(" \r\t");
    if (first == string::npos)
        return {};
    return s.substr(first, s.find_last_not_of(" \r\t") - first + 1);
}
bool writeFile(const string &path, const string &data) {
    if (path.empty())
        return false;
    string temp = path + ".writing";
    std::error_code ec;
    if (fs::is_symlink(temp, ec))
        return false;
    std::ofstream out(temp, std::ios::binary | std::ios::trunc);
    if (!out)
        return false;
    out.write(data.data(), static_cast<std::streamsize>(data.size()));
    out.close();
    if (out)
        fs::rename(temp, path, ec);
    if (!out || ec) {
        fs::remove(temp, ec);
        return false;
    }
    return true;
}
unsigned check(const string &data) {
    unsigned value = 2166136261u;
    for (unsigned char c : data)
        value = (value ^ c) * 16777619u;
    return value;
}
struct Writer {
    std::ostringstream stream;
    void put(const string &s) { stream << std::quoted(s) << ' '; }
    void put(unsigned value) { stream << value << ' '; }
    void put(int value) { stream << value << ' '; }
    template <class... T> void line(const T &...values) {
        (put(values), ...);
        stream << '\n';
    }
};
struct Reader {
    std::istringstream stream;
    explicit Reader(const string &data) : stream(data) {
        stream.exceptions(std::ios::failbit | std::ios::badbit);
    }
    void get(string &s) {
        stream >> std::quoted(s);
        if (s.size() > 512 || s.find_first_of("\r\n") != string::npos)
            throw std::runtime_error("text");
    }
    template <class T> void get(T &v) { stream >> v; }
    template <class... T> void line(T &...values) { (get(values), ...); }
};
template <class Archive, class C> void configFields(Archive &a, C &c, bool local = true) {
    a.line(c.seed, c.sandbox, c.crisis, c.repression, c.rumors, c.budget, c.deadline, c.difficulty,
           c.density);
    if (local)
        for (auto &d : c.local)
            a.line(d.support, d.services, d.rumors, d.supply, d.tension);
}
template <class Archive, class W> void fields(Archive &f, W &w) {
    f.line(w.day, w.budget, w.legitimacy, w.transitions, w.trust, w.president, w.rival, w.outcome,
           w.oppositionRules, w.english, w.otherOutcome, w.rng, w.crisisDays, w.stableDays, w.mandate,
           w.trade, w.treaty);
    for (auto &d : w.districts)
        f.line(d.support, d.tension, d.services, d.supply, d.rumors, d.intel, d.damage, d.population,
               d.displaced, d.curfew, d.strike, d.aid, d.guard, d.pact, d.bias);
    for (auto &p : w.people)
        f.line(p.home, p.district, p.previous, p.loyalty, p.memory, p.need, p.fear, p.opinion, p.drive,
               p.work, p.initial, p.known, p.faction, p.unit, p.roleId, p.activityId, p.displacedDays);
    for (auto &a : w.agents)
        f.line(a.grade, a.statusId, a.district, a.skill, a.exposure, a.busy, a.action, a.target);
}
template <class Archive, class W> void records(Archive &f, W &w) {
    for (auto &e : w.log)
        f.line(e.day, e.district, e.severity, e.text, e.alternate);
    for (auto &s : w.history)
        f.line(s.day, s.support, s.tension, s.services, s.rumors, s.displaced, s.legitimacy, s.budget,
               s.pacts, s.transitions, s.bySite, s.trade, s.trust, s.civilian);
    for (auto &t : w.pending)
        f.line(t.due, t.district, t.action, t.strength);
}
template <class Archive, class W> void contactFields(Archive &f, W &w) {
    for (auto &p : w.people) {
        f.line(p.influence, p.returnBias);
        for (auto &link : p.contacts)
            f.line(link.person, link.trust, link.report, link.lastDay);
    }
}
bool saneContacts(const World &w) {
    if (!w.config.sandbox || int(w.people.size()) != 8 + w.config.density * 26)
        return false;
    for (int id = 0; id < int(w.people.size()); ++id) {
        const auto &p = w.people[id];
        if (p.influence < -8 || p.influence > 8 || p.returnBias < -10 || p.returnBias > 10 ||
            p.contacts[0].person == p.contacts[1].person)
            return false;
        for (int k = 0; k < 2; ++k) {
            const auto &link = p.contacts[k];
            if (link.person < 0 || link.person >= int(w.people.size()) || link.person == id ||
                link.trust < 5 || link.trust > 95 || link.report < 0 || link.report > 100 ||
                link.lastDay < 0 || link.lastDay == 1 || link.lastDay > w.day ||
                (link.lastDay == 0 && link.report != 0))
                return false;
            const auto &target = w.people[link.person];
            if (k == 0 ? target.home != p.home : target.work != p.work)
                return false;
        }
    }
    return true;
}
bool sane(const World &w) {
    if (w.config.contacts && !saneContacts(w))
        return false;
    auto valid = [](int value, int low, int high) { return value >= low && value <= high; };
    auto pct = [&](int n) { return valid(n, 0, 100); };
    auto loc = [&](int n) { return valid(n, 0, 25); };
    if (!valid(w.day, 1, 1000000) || !valid(w.budget, 0, 999999) || !pct(w.legitimacy) || !pct(w.trust) ||
        !valid(w.transitions, 0, w.day) || !valid(w.trade, -100, 100) || !valid(w.treaty, 0, 20) ||
        !valid(w.crisisDays, 0, w.day) || !valid(w.stableDays, 0, w.day) || !valid(w.mandate, -1, w.day))
        return false;
    int count = 0;
    for (auto &d : w.districts) {
        if (!pct(d.support) || !pct(d.tension) || !pct(d.services) || !pct(d.supply) || !pct(d.rumors) ||
            !pct(d.intel) || !pct(d.damage) || !pct(d.bias) ||
            !valid(d.population, 0, int(w.people.size())) || !valid(d.displaced, 0, d.population) ||
            !valid(d.curfew, 0, 4) || !valid(d.strike, 0, 7) || !valid(d.aid, 0, 9) ||
            !valid(d.guard, 0, 12) || !valid(d.pact, 0, 1))
            return false;
        count += d.population;
    }
    if (count != int(w.people.size()))
        return false;
    for (auto &p : w.people)
        if (!loc(p.home) || !loc(p.district) || !loc(p.previous) || !loc(p.work) || !pct(p.loyalty) ||
            !valid(p.memory, -50, 50) || !pct(p.need) || !pct(p.fear) || !pct(p.opinion) || !pct(p.drive) ||
            !pct(p.initial) || !valid(p.known, 0, 5) || !valid(p.faction, 0, 4) || !valid(p.roleId, 0, 22) ||
            !valid(p.activityId, 0, 19) || !valid(p.displacedDays, 0, w.day))
            return false;
    for (auto &a : w.agents) {
        if (!valid(a.grade, 0, 3) || !valid(a.statusId, 0, 4) || !loc(a.district) || !loc(a.target) ||
            !pct(a.skill) || !pct(a.exposure) || !valid(a.busy, 0, 14) || !valid(a.action, -1, 13))
            return false;
        if (a.action != -1 && (!a.busy || std::none_of(w.pending.begin(), w.pending.end(), [&](auto &t) {
                return t.action == a.action && t.district == a.target && t.due == w.day + a.busy;
            })))
            return false;
    }
    for (auto &e : w.log)
        if (!valid(e.day, 1, w.day) || !valid(e.district, -1, 25) || !valid(e.severity, 0, 2))
            return false;
    for (auto &e : w.pending)
        if (!valid(e.due, w.day + 1, w.day + 14) || !loc(e.district) || !valid(e.action, -1, 13) ||
            !pct(e.strength))
            return false;
    for (auto &s : w.history)
        if (!valid(s.day, 1, w.day) || !pct(s.support) || !pct(s.tension) || !pct(s.services) ||
            !pct(s.rumors) || !pct(s.legitimacy) || !valid(s.displaced, 0, count) ||
            !valid(s.budget, 0, 999999) || !valid(s.pacts, 0, 26) || !valid(s.transitions, 0, w.day) ||
            !pct(s.bySite) || !pct(s.trust) || !valid(s.trade, -100, 100) || !valid(s.civilian, 0, 1))
            return false;
    return !w.history.empty() && w.history.back().day == w.day;
}
void headerFields(std::ostream &out, bool en) {
    out << (en ? "day,support,tension,services,rumours,displaced,legitimacy,budget,pacts,transitions,site_"
                 "support,trade,trust,civilian"
               : "giorno,consenso,tensione,servizi,voci,sfollati,legittimita,bilancio,patti,transizioni,"
                 "consenso_sedi,commercio,fiducia,civile");
}
void statsFields(std::ostream &out, const Stats &s) {
    out << s.day << ',' << s.support << ',' << s.tension << ',' << s.services << ',' << s.rumors << ','
        << s.displaced << ',' << s.legitimacy << ',' << s.budget << ',' << s.pacts << ',' << s.transitions
        << ',' << s.bySite << ',' << s.trade << ',' << s.trust << ',' << s.civilian;
}
} // namespace
bool readConfig(const string &path, Config &config, string &error) {
    std::ifstream in(path);
    auto fail = [&](const char *it, const char *en, int line = 0) {
        error = isEnglish() ? en : it;
        if (line)
            error += " " + std::to_string(line);
        return false;
    };
    if (!in)
        return fail("Scenario non disponibile", "Scenario unavailable");
    string line;
    int index = 0;
    Config c = config;
    std::set<string> keys;
    while (std::getline(in, line)) {
        ++index;
        line = trim(line.substr(0, line.find('#')));
        if (line.empty())
            continue;
        auto eq = line.find('=');
        string key = trim(line.substr(0, eq)), v = trim(line.substr(eq + 1));
        unsigned n = 0;
        auto [end, ec] = std::from_chars(v.data(), v.data() + v.size(), n);
        if (eq == string::npos || ec != std::errc{} || end != v.data() + v.size() || !keys.insert(key).second)
            return fail("Errore di sintassi alla riga", "Syntax error on line", index);
        if (key == "seed")
            c.seed = n;
        else if (n > 10000)
            return fail("Fuori intervallo alla riga", "Out of range on line", index);
        else if (key.starts_with("district.")) {
            auto separator = key.find('.', 9);
            auto id = key.substr(9, separator - 9);
            unsigned i = 0;
            auto [last, err] = std::from_chars(id.data(), id.data() + id.size(), i);
            if (separator == string::npos || err != std::errc{} || last != id.data() + id.size() ||
                i >= c.local.size() || id != std::to_string(i) || n > 100)
                return fail("Distretto o valore errato alla riga", "Invalid district or value on line",
                            index);
            auto field = key.substr(separator + 1);
            auto &d = c.local[i];
            if (field == "support")
                d.support = n;
            else if (field == "services")
                d.services = n;
            else if (field == "supply")
                d.supply = n;
            else if (field == "rumors")
                d.rumors = n;
            else if (field == "tension")
                d.tension = n;
            else
                return fail("Campo locale errato alla riga", "Invalid local field on line", index);
        } else if (key == "sandbox" && n <= 1)
            c.sandbox = n;
        else if (key == "contacts" && n <= 1)
            c.contacts = n;
        else if (key == "crisis")
            c.crisis = n;
        else if (key == "repression")
            c.repression = n;
        else if (key == "rumors")
            c.rumors = n;
        else if (key == "budget")
            c.budget = n;
        else if (key == "deadline")
            c.deadline = n;
        else if (key == "density")
            c.density = n;
        else if (key == "difficulty")
            c.difficulty = n;
        else
            return fail("Parametro non valido alla riga", "Invalid setting on line", index);
        if (!valid(c, false))
            return fail("Fuori intervallo alla riga", "Out of range on line", index);
    }
    if (in.bad() || keys.empty())
        return fail("Scenario illeggibile", "Unreadable scenario");
    if (c.contacts && !c.sandbox)
        return fail("I legami richiedono il laboratorio", "Contacts require the sandbox");
    config = c;
    error.clear();
    return true;
}
bool World::save(const string &path) const {
    if (config.contacts && (!valid(config) || !sane(*this)))
        return false;
    Writer f;
    configFields(f, config);
    fields(f, *this);
    f.line(int(log.size()), int(history.size()), int(pending.size()));
    records(f, *this);
    if (config.contacts) {
        f.line(int(people.size()), 2);
        contactFields(f, *this);
    }
    auto data = f.stream.str();
    return writeFile(path,
                     (config.contacts ? "SAO_4 " : "SAO_3 ") + std::to_string(check(data)) + "\n" + data);
}
bool World::load(const string &path) {
    std::error_code ec;
    auto size = fs::file_size(path, ec);
    if (ec || size > 4 * 1024 * 1024)
        return false;
    try {
        std::ifstream file(path, std::ios::binary);
        string magic;
        if (!std::getline(file, magic))
            return false;
        string data((std::istreambuf_iterator<char>(file)), {});
        bool previous = magic.starts_with("SAO_2 ");
        bool contacts = magic.starts_with("SAO_4 ");
        if (file.bad() || magic != (previous   ? "SAO_2 "
                                    : contacts ? "SAO_4 "
                                               : "SAO_3 ") +
                                       std::to_string(check(data)))
            return false;
        Reader f(data);
        Config c;
        c.contacts = contacts;
        configFields(f, c, !previous);
        if (!valid(c))
            return false;
        World candidate(c);
        fields(f, candidate);
        int logs = 0, days = 0, effects = 0;
        f.line(logs, days, effects);
        if (logs < 0 || logs > 512 || days <= 0 || days > 7300 || effects < 0 || effects > 1024)
            return false;
        candidate.log.resize(logs);
        candidate.history.resize(days);
        candidate.pending.resize(effects);
        records(f, candidate);
        if (contacts) {
            int nodes, degree;
            f.line(nodes, degree);
            if (nodes != int(candidate.people.size()) || degree != 2)
                return false;
            contactFields(f, candidate);
        }
        f.stream >> std::ws;
        if (!f.stream.eof() || !sane(candidate))
            return false;
        // Anche gli archivi precedenti riportano il saldo effettivo della giornata
        // corrente. I saldi delle giornate già chiuse restano quelli registrati.
        candidate.history.back().budget = candidate.budget;
        candidate.setEnglish(english);
        *this = std::move(candidate);
        return true;
    } catch (const std::exception &) {
        return false;
    }
}
bool World::csv(const string &path) const {
    std::ostringstream out;
    headerFields(out, english);
    out << '\n';
    for (const auto &s : history) {
        statsFields(out, s);
        out << '\n';
    }
    return writeFile(path, out.str());
}
bool compare(const Config &c, int days, int seeds, const string &path) {
    if (!valid(c) || days < 0 || days > 3650 || seeds < 1 || seeds > 10000)
        return false;
    bool en = isEnglish();
    std::ostringstream out;
    out << (en ? "seed,policy," : "seme,politica,");
    headerFields(out, en);
    out << (en ? ",displaced_peak,peak_day,person_days,observed_days\n"
               : ",picco_sfollati,giorno_picco,giorni_persona,giorni_osservati\n");
    constexpr const char *names[][2] = {{"osservazione", "observation"},
                                        {"soccorsi", "relief"},
                                        {"opposizione", "opposition"},
                                        {"pressione", "pressure"}};
    for (int i = 0; i < seeds; ++i) {
        Config cfg = c;
        cfg.seed += i;
        World base(cfg);
        for (int p = 0; p < 4; ++p) {
            World branch = base;
            simulate(branch, days, Policy(p));
            out << cfg.seed << ',' << names[p][en] << ',';
            statsFields(out, branch.stats());
            const auto impact = displacement(branch, base.day);
            out << ',' << impact.peak << ',' << impact.peakDay << ',' << impact.personDays << ','
                << impact.days << '\n';
        }
    }
    return writeFile(path, out.str());
}
} // namespace ci
