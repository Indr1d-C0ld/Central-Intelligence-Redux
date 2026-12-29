// Legami e Mutuo aiuto, protocollo di docs/SOLIDARIETA.md.
// Eseguire dalla radice con una sola cartella di uscita.
#include "sim.hpp"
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
constexpr int population = 1360, civilians = 1300, districts = 26, days = 90;
constexpr unsigned first = 35001, last = 35032;

void check(bool ok, const char *why) {
    if (!ok)
        throw std::runtime_error(why);
}

ci::Config scenario(const std::string &name) {
    ci::Config c;
    std::string error;
    if (!ci::readConfig("scenari/" + name + ".cfg", c, error))
        throw std::runtime_error(error);
    check(c.sandbox && c.contacts && c.mutual == (name == "mutuo") && !c.provenance &&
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
                        p.aidDelta, p.aidGiven, p.aidReceived, p.evacuations, p.earlierEvacuations);
    };
    for (int i = 0; i < population; ++i)
        check(person(a.people[i]) == person(b.people[i]), "Popolazione o contatti iniziali diversi");
}

struct Totals {
    int count = 0, requests = 0, served = 0, absent = 0, contested = 0, high = 0, resolved = 0;
    int donors = 0, recipients = 0, points = 0;
    int sheltered = 0, shelteredHigh = 0, shelteredRequests = 0, shelteredIn = 0, shelteredOut = 0;
    int displaced = 0, finalDisplaced = 0;
    void print(std::ostream &out, const ci::Config &c) const {
        out << c.seed << ',' << (c.mutual ? "mutuo" : "legami") << ',' << count << ',' << requests
            << ',' << served << ',' << requests - served << ',' << (c.mutual ? absent : -1)
            << ',' << (c.mutual ? contested : -1) << ',' << high << ',' << resolved << ',' << donors
            << ',' << recipients << ',' << points << ',' << sheltered << ',' << shelteredHigh
            << ',' << shelteredRequests << ',' << shelteredIn << ',' << shelteredOut << ','
            << displaced << ',' << finalDisplaced << '\n';
    }
};

bool civilian(const ci::World &w, int id) {
    return id > 1 && id < population && !w.people[id].unit && w.people[id].roleId != 3;
}

// La disponibilità iniziale dipende da aidBefore. Se una domanda resta
// scoperta, ogni contatto idoneo deve aver già donato a qualcun altro.
bool contested(const ci::World &w, const ci::Person &p) {
    bool found = false;
    for (const auto &link : p.contacts) {
        const auto &q = w.people.at(link.person);
        if (civilian(w, link.person) && q.district == p.district && q.aidBefore <= 60) {
            found = true;
            check(q.aidDelta == 4, "Donatore idoneo inutilizzato");
        }
    }
    return found;
}

Totals measure(ci::World &w) {
    Totals out;
    std::array<int, population> given{}, received{};
    for (int day = 2; day <= days + 1; ++day) {
        w.advance();
        check(w.day == day && w.people.size() == population, "Calendario o popolazione inattesi");
        std::array<ci::AidSummary, districts> local{};
        int displaced = 0, balance = 0;
        for (int id = 0; id < population; ++id) {
            const auto &p = w.people[id];
            bool shelter = p.displacedDays > 0;
            displaced += shelter;
            if (!w.config.mutual || !civilian(w, id))
                check(p.aidPartner == -1 && !p.aidGiven && !p.aidReceived && !p.aidDelta,
                      "Scambio in un gruppo non ammesso");
            if (!civilian(w, id))
                continue;
            ++out.count;
            out.sheltered += shelter;
            auto &here = local.at(p.district);
            here.highNeed += p.need > 68;
            out.shelteredHigh += shelter && p.need > 68;
            const int before = w.config.mutual ? p.aidBefore : p.need;
            check(before + p.aidDelta == p.need, "Variazione del bisogno non conservata");
            balance += p.aidDelta;
            if (before > 68) {
                ++here.requests;
                here.displacedRequests += shelter;
                out.resolved += p.need <= 68;
                if (w.config.mutual && !p.aidDelta) {
                    if (contested(w, p))
                        ++here.contested;
                    else
                        ++here.noDonor;
                }
            }
            if (p.aidDelta) {
                check(civilian(w, p.aidPartner), "Controparte non civile");
                const auto &q = w.people.at(p.aidPartner);
                check(q.district == p.district && q.aidPartner == id && q.aidDelta == -p.aidDelta,
                      "Scambio non locale o non reciproco");
                if (p.aidDelta == -4) {
                    check(before > 68 && q.aidBefore <= 60 &&
                          (p.contacts[0].person == p.aidPartner || p.contacts[1].person == p.aidPartner),
                          "Ricezione incoerente con soglie o legami");
                    ++here.served;
                    out.recipients += ++received[id] == 1;
                    out.shelteredIn += shelter;
                } else {
                    check(p.aidDelta == 4 && before <= 60, "Donazione fuori protocollo");
                    out.donors += ++given[id] == 1;
                    out.points += p.aidDelta;
                    out.shelteredOut += shelter;
                }
            } else {
                check(p.aidPartner == -1, "Controparte senza scambio");
            }
            check(p.aidGiven == given[id] && p.aidReceived == received[id], "Contatori personali errati");
        }
        check(balance == 0 && out.count == (day - 1) * civilians, "Saldo o numero di civili errato");
        for (int area = 0; area < districts; ++area) {
            auto summary = w.aidSummary(area);
            if (w.config.mutual) {
                local[area].available = true;
                check(summary == local[area] &&
                      summary.requests == summary.served + summary.noDonor + summary.contested,
                      "Consuntivo locale diverso dalle osservazioni individuali");
            } else {
                check(!summary.available, "Consuntivo attivo nel controllo");
                summary = local[area];
            }
            out.requests += summary.requests;
            out.served += summary.served;
            out.absent += summary.noDonor;
            out.contested += summary.contested;
            out.high += summary.highNeed;
            out.shelteredRequests += summary.displacedRequests;
        }
        const auto stats = w.stats();
        check(stats.day == day && stats.displaced == displaced && w.history.back().displaced == displaced,
              "Sfollati diversi dalla serie giornaliera");
        out.displaced += stats.displaced;
        out.finalDisplaced = stats.displaced;
    }
    check(out.requests == out.high + out.resolved && out.points == out.served * 4,
          "Bilancio finale incoerente");
    return out;
}
} // namespace

int main(int argc, char **argv) {
    try {
        check(argc == 2 && *argv[1], "Uso: sim_solidarieta CARTELLA");
        const fs::path dir(argv[1]);
        fs::create_directories(dir);
        auto control = scenario("legami"), aid = scenario("mutuo");
        std::ostringstream data;
        data << "seme,scenario,giornate_civili,richieste,scambi,scoperte,senza_donatore,contese,"
                "oltre_68,rientri_soglia,donatori_distinti,riceventi_distinti,punti_trasferiti,"
                "giornate_sfollati_civili,oltre_68_sfollati,richieste_sfollati,ricezioni_sfollati,"
                "doni_sfollati,sfollati90,sfollati_finali\n";
        for (unsigned seed = first; seed <= last; ++seed) {
            control.seed = aid.seed = seed;
            ci::World a(control), b(aid);
            checkPair(a, b);
            measure(a).print(data, control);
            measure(b).print(data, aid);
        }
        std::ofstream out(dir / "solidarieta.csv", std::ios::binary);
        out << data.str();
        out.close();
        check(bool(out), "Scrittura non riuscita");
        std::cout << "32 coppie verificate. Consuntivi locali e saldi individuali confermati.\n";
    } catch (const std::exception &error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
