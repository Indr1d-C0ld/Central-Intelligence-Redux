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
template <class Archive, class W> void bulletinFields(Archive &f, W &w) {
    for (auto &b : w.bulletins) {
        auto &v = b.estimates;
        f.line(b.day, b.intel, v[0], v[1], v[2], v[3], v[4], v[5]);
    }
}
template <class Archive, class W> void reviewFields(Archive &f, W &w) {
    for (auto &d : w.districts)
        f.line(d.reviewDays);
}
template <class Archive, class W> void aidFields(Archive &f, W &w) {
    for (auto &p : w.people)
        f.line(p.aidPartner, p.aidDelta, p.aidBefore, p.aidGiven, p.aidReceived);
}
template <class Archive, class W> void shiftFields(Archive &f, W &w) {
    for (auto &p : w.people)
        f.line(p.shiftFrom, p.shiftDay, p.shiftCount);
}
template <class Archive, class W> void hostingFields(Archive &f, W &w) {
    for (auto &p : w.people)
        f.line(p.hostPartner, p.hostDays, p.hostDelta, p.hostRest, p.hostTotal);
}
template <class Archive, class W> void loadFields(Archive &f, W &w) {
    for (auto &p : w.people)
        f.line(p.hostLoad, p.hostChoice);
}
bool validShifts(const World &w) {
    if (!w.config.shifts)
        return true;
    std::array<bool, 26> busy{};
    for (int id = 0; id < int(w.people.size()); ++id) {
        const auto &p = w.people[id];
        bool today = p.shiftDay == w.day;
        if (p.shiftFrom < -1 || p.shiftFrom >= 26 || p.shiftDay < 0 || p.shiftDay > w.day ||
            p.shiftDay == 1 || p.shiftCount < 0 || (p.shiftCount == 0) != (p.shiftDay == 0) ||
            p.shiftCount > (p.shiftDay + 1) / 3 || today != (p.shiftFrom >= 0) ||
            today != (p.activityId == 4))
            return false;
        if (p.shiftCount && (id <= 1 || p.unit || (p.roleId != 17 && p.roleId != 13) || p.shiftDay % 7 == 0))
            return false;
        if (!today)
            continue;
        const auto &links = w.districts[p.district].links;
        if (p.shiftFrom != p.work || p.shiftFrom == p.district || p.displacedDays ||
            busy[p.shiftFrom] || busy[p.district] || !w.districts[p.district].displaced ||
            std::find(links.begin(), links.end(), p.shiftFrom) == links.end())
            return false;
        busy[p.shiftFrom] = busy[p.district] = true;
        const auto from = w.workSummary(p.shiftFrom), to = w.workSummary(p.district);
        if (from.active[1] < 2 || to.active[1] > 4)
            return false;
    }
    return true;
}
bool valid(const Config &c, bool complete = true) {
    if (c.households < 0 || c.households > 2 || (complete && c.households && !c.contacts))
        return false;
    if (complete && c.hostLoad && !c.hosting)
        return false;
    if (complete && c.hosting && !c.households)
        return false;
    if (complete && (c.provenance || c.mutual || c.shifts) && !c.contacts)
        return false;
    if (complete && (c.contacts || c.coordination || c.review || c.bulletin) && !c.sandbox)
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
        for (auto &link : p.contacts) {
            if (w.config.provenance)
                f.line(link.person, link.trust, link.report, link.lastDay,
                       link.origin, link.recipient, link.familiarity);
            else
                f.line(link.person, link.trust, link.report, link.lastDay);
        }
    }
}
// La sezione SAO_5 segue l'intera rete SAO_4. Il numero di persone è
// già verificato. Il limite viene applicato prima di allocare gli episodi.
void writeJournal(Writer &f, const World &w) {
    f.line(w.journalStart);
    for (const auto &p : w.people) {
        f.line(p.earlierEvacuations, int(p.evacuations.size()));
        for (const auto &e : p.evacuations)
            f.line(e.departed, e.origin, e.shelter, e.returned);
    }
}
bool readJournal(Reader &f, World &w, bool legacy) {
    if (w.day < 1 || w.day > 1000000)
        return false;
    if (legacy)
        w.journalStart = w.day;
    else
        f.line(w.journalStart);
    for (auto &p : w.people) {
        if (legacy) {
            // SAO_4 conserva il contatore e il rifugio, ma non l'origine.
            if (p.displacedDays < 0 || p.displacedDays >= w.day)
                return false;
            if (p.displacedDays)
                p.evacuations.push_back({w.day + 1 - p.displacedDays, -1, p.district, 0});
        } else {
            int n;
            f.line(p.earlierEvacuations, n);
            if (n < 0 || n > 4)
                return false;
            p.evacuations.resize(n);
            for (auto &e : p.evacuations)
                f.line(e.departed, e.origin, e.shelter, e.returned);
        }
    }
    return true;
}
bool saneJournal(const World &w) {
    if (w.journalStart < 1 || w.journalStart > w.day || w.history.empty() ||
        w.history.size() > 7300 || w.history.size() > size_t(w.day))
        return false;
    // Intervalli semiaperti. Il confronto con la cronologia nazionale è
    // esatto dove la copertura è completa, un limite inferiore nel passato.
    const int first = w.day + 1 - int(w.history.size());
    std::vector<int> delta(w.history.size() + 1);
    int complete = w.journalStart;
    std::array<int, 26> displaced{};
    for (size_t id = 0; id < w.people.size(); ++id) {
        const auto &p = w.people[id];
        const auto &list = p.evacuations;
        if (list.size() > 4 || (p.earlierEvacuations && list.size() != 4) ||
            (!list.empty() && (p.unit || id < 2 || p.roleId == 3)))
            return false;
        int previous = 1;
        if (p.earlierEvacuations) {
            if (list.front().departed < w.journalStart + 2)
                return false;
            complete = std::max(complete, list.front().departed);
        }
        for (const auto &e : list) {
            if (!previous || e.departed <= previous || e.departed > w.day ||
                e.shelter < 0 || e.shelter >= 26 || e.shelter == p.home ||
                (e.returned && (e.returned <= e.departed || e.returned > w.day)))
                return false;
            if (e.departed <= w.journalStart) {
                if (e.origin != -1 || &e != &list.front() ||
                    (e.returned && e.returned <= w.journalStart))
                    return false;
            } else {
                if (e.origin < 0 || e.origin >= 26 || e.origin == e.shelter)
                    return false;
                const auto &links = w.districts[e.origin].links;
                if (std::find(links.begin(), links.end(), e.shelter) == links.end())
                    return false;
            }
            int end = e.returned ? e.returned : w.day + 1;
            if (end > first) {
                ++delta[std::max(e.departed, first) - first];
                --delta[end - first];
            }
            previous = e.returned;
        }
        bool active = !list.empty() && !list.back().returned;
        bool returned = !list.empty() && list.back().returned == w.day;
        if (active != (p.displacedDays > 0) || active != (p.activityId == 9 || p.activityId == 15))
            return false;
        if (active) {
            const auto &e = list.back();
            bool departure = e.departed == w.day;
            if (p.district != e.shelter || w.day - e.departed + 1 != p.displacedDays ||
                p.activityId != (departure ? 9 : 15) ||
                (departure ? (e.origin >= 0 && p.previous != e.origin) : p.previous != e.shelter))
                return false;
            ++displaced[e.shelter];
        }
        // Un rientro concluso il giorno dell'importazione non è ricostruibile.
        if ((returned && (p.district != p.home || p.previous != list.back().shelter || p.activityId != 10)) ||
            (!returned && p.activityId == 10 && w.day != w.journalStart))
            return false;
    }
    for (int j = 0; j < 26; ++j)
        if (w.districts[j].displaced != displaced[j])
            return false;
    int total = 0;
    for (int i = 0; i < int(w.history.size()); ++i) {
        const auto &row = w.history[i];
        total += delta[i];
        if (row.day != first + i || row.displaced < total ||
            (row.day >= complete && row.displaced != total))
            return false;
    }
    return true;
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
            if (!w.config.provenance || !link.lastDay) {
                if (link.origin != -1 || link.recipient != -1 || link.familiarity != 0)
                    return false;
                continue;
            }
            if (link.origin < 0 || link.origin >= 26 || link.recipient < 0 || link.recipient >= 26 ||
                link.familiarity < -4 || link.familiarity > 4)
                return false;
            // Il primo rapporto possibile arriva il giorno 2. Ogni ricezione
            // cambia l'accumulatore di un passo nel verso dell'ultimo scambio.
            const int direction = link.origin == link.recipient ? 1 : -1;
            const int signedValue = link.familiarity * direction;
            if ((link.lastDay == 2 && signedValue != 1) ||
                signedValue > link.lastDay - 1 || signedValue < -3 || signedValue < 3 - link.lastDay)
                return false;
            // Solo per una ricezione odierna sono ancora note entrambe le posizioni.
            if (link.lastDay == w.day && (link.origin != target.previous || link.recipient != p.previous))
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
    if (w.config.contacts && !saneJournal(w))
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
        else if (key == "bulletin" && n <= 1)
            c.bulletin = n != 0;
        else if (key == "review" && n <= 1)
            c.review = n != 0;
        else if (key == "host_load" && n <= 1)
            c.hostLoad = n != 0;
        else if (key == "hosting" && n <= 1)
            c.hosting = n != 0;
        else if (key == "shifts" && n <= 1)
            c.shifts = n != 0;
        else if (key == "mutual" && n <= 1)
            c.mutual = n != 0;
        else if (key == "provenance" && n <= 1)
            c.provenance = n != 0;
        else if (key == "coordination" && n <= 1)
            c.coordination = n != 0;
        else if (key == "households" && n <= 2)
            c.households = int(n);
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
    if (c.bulletin && !c.sandbox)
        return fail("Il bollettino richiede il laboratorio", "Bulletin requires the sandbox");
    if (c.review && !c.sandbox)
        return fail("Il rinvio richiede il laboratorio", "Review requires the sandbox");
    if (c.hostLoad && !c.hosting)
        return fail("Carico richiede ospitalità", "Load requires hosting");
    if (c.hosting && (!c.households || !c.contacts || !c.sandbox))
        return fail("Ospitalità richiede laboratorio, legami e nuclei",
                    "Hosting requires the sandbox, ties and households");
    if (c.households && (!c.contacts || !c.sandbox))
        return fail("I nuclei richiedono laboratorio e legami personali",
                    "Households require the sandbox and personal ties");
    if (c.shifts && (!c.sandbox || !c.contacts))
        return fail("I turni richiedono laboratorio e legami personali",
                    "Relief shifts require the sandbox and personal ties");
    if (c.mutual && (!c.sandbox || !c.contacts))
        return fail("Mutuo aiuto richiede laboratorio e legami personali",
                    "Mutual aid requires the sandbox and personal ties");
    if (c.provenance && (!c.sandbox || !c.contacts))
        return fail("Provenienza richiede laboratorio e legami personali",
                    "Origins requires the sandbox and personal ties");
    if (c.coordination && !c.sandbox)
        return fail("I presidi richiedono il laboratorio", "Deployment requires the sandbox");
    if (c.contacts && !c.sandbox)
        return fail("I legami richiedono il laboratorio", "Contacts require the sandbox");
    config = c;
    error.clear();
    return true;
}
bool World::save(const string &path) const {
    if (!valid(config) || ((config.contacts || config.coordination || config.review || config.bulletin) && !sane(*this)) ||
        !validBulletins() || !validReviews() || !validHouseholds() ||
        !validAid() || !validHosting() || !validHostLoad() || !validShifts(*this))
        return false;
    Writer f;
    configFields(f, config);
    // SAO_7 dichiara indipendentemente i tre modelli. Le posizioni
    // district e previous sono già conservate nei campi di ciascuna persona.
    if (config.bulletin)
        f.line(config.bulletin, config.review, config.hostLoad, config.hosting, config.shifts,
               config.mutual, config.provenance, config.coordination, config.contacts, config.households);
    else if (config.review)
        f.line(config.review, config.hostLoad, config.hosting, config.shifts, config.mutual,
               config.provenance, config.coordination, config.contacts, config.households);
    else if (config.hostLoad)
        f.line(config.hostLoad, config.hosting, config.shifts, config.mutual, config.provenance,
               config.coordination, config.contacts, config.households);
    else if (config.hosting)
        f.line(config.hosting, config.shifts, config.mutual, config.provenance, config.coordination,
               config.contacts, config.households);
    else if (config.shifts)
        f.line(config.shifts, config.mutual, config.provenance, config.coordination,
               config.contacts, config.households);
    else if (config.mutual)
        f.line(config.mutual, config.provenance, config.coordination, config.contacts, config.households);
    else if (config.provenance)
        f.line(config.provenance, config.coordination, config.contacts, config.households);
    else if (config.coordination)
        f.line(config.coordination, config.contacts, config.households);
    else if (config.households)
        f.line(config.households);
    fields(f, *this);
    f.line(int(log.size()), int(history.size()), int(pending.size()));
    records(f, *this);
    if (config.contacts) {
        f.line(int(people.size()), 2);
        contactFields(f, *this);
        writeJournal(f, *this);
        if (config.households)
            for (const auto &p : people)
                f.line(p.household, p.householdBias);
    }
    if (config.mutual)
        aidFields(f, *this);
    if (config.shifts)
        shiftFields(f, *this);
    if (config.hosting)
        hostingFields(f, *this);
    if (config.hostLoad)
        loadFields(f, *this);
    if (config.review)
        reviewFields(f, *this);
    if (config.bulletin)
        bulletinFields(f, *this);
    auto data = f.stream.str();
    const char *version = config.bulletin ? "SAO_14 " : config.review ? "SAO_13 " : config.hostLoad ? "SAO_12 " : config.hosting ? "SAO_11 " : config.shifts ? "SAO_10 " : config.mutual ? "SAO_9 " : config.provenance ? "SAO_8 " : config.coordination ? "SAO_7 " : config.households ? "SAO_6 "
                           : config.contacts ? "SAO_5 " : "SAO_3 ";
    return writeFile(path, version + std::to_string(check(data)) + "\n" + data);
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
        const bool bulletin = magic.starts_with("SAO_14 ");
        const bool review = magic.starts_with("SAO_13 ");
        const bool hostLoad = magic.starts_with("SAO_12 ");
        const bool hosting = magic.starts_with("SAO_11 ");
        const bool twoDigits = bulletin || review || hostLoad || hosting || magic.starts_with("SAO_10 ");
        if (file.bad() || magic.size() < 7 || !magic.starts_with("SAO_") ||
            (!twoDigits && (magic[4] < '2' || magic[4] > '9' || magic[5] != ' ')) ||
            magic.substr(twoDigits ? 7 : 6) != std::to_string(check(data)))
            return false;
        const int version = bulletin ? 14 : review ? 13 : hostLoad ? 12 : hosting ? 11 : twoDigits ? 10 : magic[4] - '0';
        Reader f(data);
        Config c;
        configFields(f, c, version >= 3);
        if (version == 14) {
            f.line(c.bulletin, c.review, c.hostLoad, c.hosting, c.shifts, c.mutual,
                   c.provenance, c.coordination, c.contacts, c.households);
            if (!c.bulletin)
                return false;
        } else if (version == 13) {
            f.line(c.review, c.hostLoad, c.hosting, c.shifts, c.mutual, c.provenance,
                   c.coordination, c.contacts, c.households);
            if (!c.review)
                return false;
        } else if (version == 12) {
            f.line(c.hostLoad, c.hosting, c.shifts, c.mutual, c.provenance, c.coordination,
                   c.contacts, c.households);
            if (!c.hostLoad)
                return false;
        } else if (version == 11) {
            f.line(c.hosting, c.shifts, c.mutual, c.provenance, c.coordination, c.contacts, c.households);
            if (!c.hosting)
                return false;
        } else if (version == 10) {
            f.line(c.shifts, c.mutual, c.provenance, c.coordination, c.contacts, c.households);
            if (!c.shifts)
                return false;
        } else if (version == 9) {
            f.line(c.mutual, c.provenance, c.coordination, c.contacts, c.households);
            if (!c.mutual)
                return false;
        } else if (version == 8) {
            f.line(c.provenance, c.coordination, c.contacts, c.households);
            if (!c.provenance)
                return false;
        } else if (version == 7) {
            f.line(c.coordination, c.contacts, c.households);
            if (!c.coordination)
                return false;
        } else {
            c.contacts = version >= 4;
            if (version == 6) {
                f.line(c.households);
                if (c.households < 1 || c.households > 2)
                    return false;
            }
        }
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
        if (c.contacts) {
            int nodes, degree;
            f.line(nodes, degree);
            if (nodes != int(candidate.people.size()) || degree != 2)
                return false;
            contactFields(f, candidate);
            if (!readJournal(f, candidate, version == 4))
                return false;
        }
        if (c.households) {
            // Le identità devono coincidere anche con la partizione originale
            // generata dal seme, prima di interpretare i dati mutabili.
            for (auto &p : candidate.people) {
                int id;
                f.line(id, p.householdBias);
                if (id != p.household)
                    return false;
            }
        }
        if (c.mutual)
            aidFields(f, candidate);
        if (c.shifts)
            shiftFields(f, candidate);
        if (c.hosting)
            hostingFields(f, candidate);
        if (c.hostLoad)
            loadFields(f, candidate);
        if (c.review)
            reviewFields(f, candidate);
        if (c.bulletin)
            bulletinFields(f, candidate);
        f.stream >> std::ws;
        if (!f.stream.eof() || !sane(candidate) || !candidate.validBulletins() || !candidate.validReviews() ||
            !candidate.validHouseholds() ||
            !candidate.validAid() || !candidate.validHosting() || !candidate.validHostLoad() || !validShifts(candidate))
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
namespace {
// Le due esportazioni usano le stesse quattro copie e la stessa politica.
// Le colonne storiche rimangono invariate anche quando i nuclei sono attivi.
bool compareBranches(const Config &c, int days, int seeds, const string &path, bool separations) {
    if (!valid(c) || days < 0 || days > 3650 || seeds < 1 || seeds > 10000 ||
        (separations && !c.households) || path.empty())
        return false;
    bool en = isEnglish();
    std::ostringstream out;
    out << (en ? "seed,policy," : "seme,politica,");
    if (separations) {
        out << (en ? "households,days,initial,final,starts,reunited_home,reunited_shelter,"
                     "separated_days,household_days\n"
                   : "nuclei,giorni,iniziali,finali,inizi,riuniti_casa,riuniti_rifugio,"
                     "giorni_separati,giorni_nucleo\n");
    } else {
        headerFields(out, en);
        out << (en ? ",displaced_peak,peak_day,person_days,observed_days\n"
                   : ",picco_sfollati,giorno_picco,giorni_persona,giorni_osservati\n");
    }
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
            Separation s;
            simulate(branch, days, Policy(p), separations ? &s : nullptr);
            out << cfg.seed << ',' << names[p][en] << ',';
            if (separations) {
                out << s.groups << ',' << s.days << ',' << s.initial << ',' << s.final << ','
                    << s.starts << ',' << s.home << ',' << s.shelter << ',' << s.separatedDays << ','
                    << s.groupDays << '\n';
                continue;
            }
            statsFields(out, branch.stats());
            const auto impact = displacement(branch, base.day);
            out << ',' << impact.peak << ',' << impact.peakDay << ',' << impact.personDays << ','
                << impact.days << '\n';
        }
    }
    return writeFile(path, out.str());
}
} // namespace
bool compare(const Config &c, int days, int seeds, const string &path) {
    return compareBranches(c, days, seeds, path, false);
}
bool compareSeparations(const Config &c, int days, int seeds, const string &path) {
    return compareBranches(c, days, seeds, path, true);
}
} // namespace ci
