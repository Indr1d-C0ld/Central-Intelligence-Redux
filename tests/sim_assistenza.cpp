// Provenienza e Turni, protocollo in docs/ASSISTENZA.md.
// Eseguire dalla radice con una sola cartella di uscita.
#include "sim.hpp"
#include <array>
#include <algorithm>
#include <numeric>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <tuple>

namespace {
namespace fs = std::filesystem;
constexpr int population = 1360, districts = 26, days = 90;
constexpr unsigned first = 36001, last = 36032;

void check(bool ok, const char *why) {
    if (!ok)
        throw std::runtime_error(why);
}

ci::Config scenario(const std::string &name) {
    ci::Config c;
    std::string error;
    if (!ci::readConfig("scenari/" + name + ".cfg", c, error))
        throw std::runtime_error(error);
    check(c.sandbox && c.contacts && c.shifts == (name == "turni") && c.provenance && !c.mutual &&
          !c.households && !c.coordination && !c.hasLocal() && c.difficulty == 2 &&
          c.crisis == 72 && c.rumors == 80 && c.repression == 78 && c.budget == 165 &&
          c.deadline == 120 && c.density == 52, "Scenario diverso dal protocollo");
    return c;
}

void checkPair(const ci::World &a, const ci::World &b) {
    auto state = [](const ci::World &w) {
        return std::tie(w.day, w.rng, w.budget, w.legitimacy, w.trust, w.transitions, w.president,
                        w.rival, w.oppositionRules, w.trade, w.treaty, w.config.seed, w.mandate);
    };
    check(state(a) == state(b) && a.day == 1 && a.people.size() == population &&
          b.people.size() == population && a.districts.size() == districts &&
          b.districts.size() == districts && a.pending.empty() && b.pending.empty(),
          "Condizioni iniziali incompatibili");
    auto district = [](const ci::District &d) {
        return std::tie(d.name, d.x, d.y, d.links, d.support, d.tension, d.services, d.supply,
                        d.rumors, d.intel, d.damage, d.population, d.displaced, d.curfew,
                        d.strike, d.aid, d.guard, d.pact, d.bias);
    };
    for (int i = 0; i < districts; ++i)
        check(district(a.districts[i]) == district(b.districts[i]), "Distretti iniziali diversi");
    auto agent = [](const ci::Agent &p) {
        return std::tie(p.name, p.role, p.status, p.grade, p.statusId, p.district, p.skill, p.exposure,
                        p.busy, p.action, p.target);
    };
    for (size_t i = 0; i < a.agents.size(); ++i)
        check(agent(a.agents[i]) == agent(b.agents[i]), "Agenti iniziali diversi");
    auto person = [](const ci::Person &p) {
        return std::tie(p.name, p.role, p.activity, p.home, p.district, p.previous, p.loyalty, p.memory,
                        p.need, p.fear, p.opinion, p.drive, p.work, p.initial, p.known, p.faction,
                        p.unit, p.roleId, p.activityId, p.displacedDays, p.contacts, p.influence,
                        p.household, p.householdBias, p.returnBias, p.aidPartner, p.aidBefore,
                        p.aidDelta, p.aidGiven, p.aidReceived, p.shiftFrom, p.shiftDay,
                        p.shiftCount, p.evacuations, p.earlierEvacuations);
    };
    for (int i = 0; i < population; ++i)
        check(person(a.people[i]) == person(b.people[i]), "Popolazione o contatti iniziali diversi");
}

struct Totals {
    int districtDays = 0, low45 = 0, low40 = 0;
    int displaced = 0, displaced45 = 0, displaced40 = 0, others45 = 0;
    int shifts = 0, costs = 0, gains = 0, workers = 0, maximum = 0, topTen = 0;
    int day90 = 0, day91 = 0;
    void print(std::ostream &out, const ci::Config &c) const {
        out << c.seed << ',' << (c.shifts ? "turni" : "provenienza") << ',' << districtDays
            << ',' << low45 << ',' << low40 << ',' << displaced << ',' << displaced45
            << ',' << displaced40 << ',' << others45 << ',' << shifts << ',' << costs
            << ',' << gains << ',' << workers << ',' << shifts - workers << ',' << maximum
            << ',' << topTen << ',' << day90 << ',' << day91 << '\n';
    }
};

Totals measure(ci::World &w) {
    Totals out;
    std::array<int, population> count{}, previous{};
    for (int day = 2; day <= days + 1; ++day) {
        w.advance();
        check(w.day == day && w.people.size() == population, "Calendario o popolazione inattesi");
        int present = 0, evacuated = 0, health = 0;
        std::array<ci::WorkSummary, districts> local{};
        for (int d = 0; d < districts; ++d) {
            const auto &area = w.districts[d];
            local[d] = w.workSummary(d);
            check(local[d].available && local[d].population == area.population &&
                  local[d].displaced == area.displaced, "Presenze distrettuali incoerenti");
            ++out.districtDays;
            present += area.population;
            health += local[d].active[1];
            evacuated += area.displaced;
            if (area.services < 45) {
                ++out.low45;
                out.displaced45 += area.displaced;
                out.others45 += area.population - area.displaced;
            }
            if (area.services < 40) {
                ++out.low40;
                out.displaced40 += area.displaced;
            }
        }
        check(present == population && w.history.back().day == day &&
              w.history.back().displaced == evacuated, "Totale giornaliero incompatibile");
        out.displaced += evacuated;
        if (day == 90)
            out.day90 = evacuated;
        if (day == 91)
            out.day91 = evacuated;

        // Un solo ruolo per centro. Ciascun lavoratore lascia un posto
        // attivo nella sede ordinaria e ne occupa uno nella destinazione.
        std::array<bool, districts> used{};
        int normalHealth = 0;
        for (int id = 0; id < population; ++id) {
            const auto &p = w.people[id];
            bool professional = p.roleId == 13 || p.roleId == 17;
            if (professional && p.activityId != 0 && p.activityId != 8 && !p.displacedDays)
                ++normalHealth;
            if (p.shiftFrom != -1) {
                int from = p.shiftFrom, to = p.district;
                check(w.config.shifts && id > 1 && professional && !p.unit && !p.displacedDays &&
                      p.activityId == 4 && p.work == from && from != to &&
                      from >= 0 && from < districts && to >= 0 && to < districts,
                      "Trasferimento non valido");
                const auto &links = w.districts[to].links;
                check(std::find(links.begin(), links.end(), from) != links.end() &&
                      !used[from] && !used[to], "Centro duplicato o non collegato");
                used[from] = used[to] = true;
                check(!previous[id] || day - previous[id] >= 3, "Riposo non rispettato");
                previous[id] = day;
                ++count[id];
                ++out.shifts;
                const int start = local[from].active[1], end = local[to].active[1];
                check(start >= 2 && end > 0 && end <= 4 && local[to].displaced > 0,
                      "Personale o sfollati non coerenti con il turno");
                // Differenza fra i termini sanitari ricostruiti prima del
                // turno e quelli effettivi. Il massimo contributo è quattro.
                out.costs += std::min(4, start + 1) - local[from].healthTerm;
                out.gains += local[to].healthTerm - std::min(4, end - 1);
            } else {
                check(p.activityId != 4, "Attività di soccorso senza origine");
            }
            check(p.shiftCount == count[id] && p.shiftDay == previous[id],
                  "Registro dei turni incoerente");
        }
        check(normalHealth == health, "Numero di addetti incoerente");
    }
    check(out.districtDays == days * districts && out.costs <= out.shifts &&
          out.gains == out.shifts && std::accumulate(count.begin(), count.end(), 0) == out.shifts,
          "Bilancio dei turni incoerente");
    std::array<int, population> ids{};
    std::iota(ids.begin(), ids.end(), 0);
    std::sort(ids.begin(), ids.end(), [&](int a, int b) {
        return count[a] == count[b] ? a < b : count[a] > count[b];
    });
    out.maximum = count[ids.front()];
    for (int i = 0; i < population; ++i) {
        out.workers += count[i] > 0;
        if (i < 10)
            out.topTen += count[ids[i]];
    }
    return out;
}
} // namespace

int main(int argc, char **argv) {
    try {
        check(argc == 2 && *argv[1], "Uso: sim_assistenza CARTELLA");
        const fs::path dir(argv[1]);
        fs::create_directories(dir);
        auto control = scenario("provenienza"), shifts = scenario("turni");
        std::ostringstream data;
        data << "seme,scenario,giornate_centri,centri_sotto45,centri_sotto40,giornate_sfollati,"
                "sfollati_sotto45,sfollati_sotto40,altri_sotto45,turni,costo,beneficio,lavoratori,"
                "ripetuti,massimo,primi10,sfollati90,sfollati91\n";
        for (unsigned seed = first; seed <= last; ++seed) {
            control.seed = shifts.seed = seed;
            ci::World a(control), b(shifts);
            checkPair(a, b);
            measure(a).print(data, control);
            measure(b).print(data, shifts);
        }
        std::ofstream out(dir / "assistenza.csv", std::ios::binary);
        out << data.str();
        out.close();
        check(bool(out), "Scrittura non riuscita");
        std::cout << "32 coppie verificate. Presenze, termini del lavoro e riposo confermati.\n";
    } catch (const std::exception &error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
