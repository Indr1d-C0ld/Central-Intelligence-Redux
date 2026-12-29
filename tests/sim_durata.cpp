// Durata dei patti. Dalla radice del progetto passare una cartella di uscita.
// Il registro di ogni consiglio si ricostruisce dagli eventi alla chiusura
// della giornata, prima che possano uscire dalla cronaca del gioco.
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
constexpr int count = 26, first = 2, last = 121;

void check(bool ok, const char *why) {
    if (!ok)
        throw std::runtime_error(why);
}

ci::Config scenario(const std::string &path, bool review) {
    ci::Config c;
    std::string error;
    if (!ci::readConfig(path, c, error))
        throw std::runtime_error(error);
    check(c.review == review && c.sandbox && c.contacts && c.shifts && c.provenance &&
              !c.mutual && !c.coordination && !c.hosting && !c.hostLoad && !c.households &&
              !c.hasLocal() && c.difficulty == 2 && c.crisis == 72 && c.rumors == 80 &&
              c.repression == 78 && c.budget == 165 && c.deadline == 120 && c.density == 52,
          "Lo scenario non corrisponde al piano");
    return c;
}

void noOrders(const ci::World &w) {
    check(w.pending.empty() &&
              std::all_of(w.agents.begin(), w.agents.end(),
                          [](const auto &a) { return !a.busy && a.action == -1; }),
          "Ordini inattesi");
}

void sameStart(const ci::World &a, const ci::World &b) {
    noOrders(a);
    noOrders(b);
    check(a.day == 1 && b.day == 1 && a.config.seed == b.config.seed && a.rng == b.rng &&
              a.trust == b.trust && a.transitions == b.transitions && a.legitimacy == b.legitimacy &&
              a.oppositionRules == b.oppositionRules && a.president == b.president && a.rival == b.rival &&
              a.districts.size() == count && b.districts.size() == count &&
              a.stats().pacts == b.stats().pacts && a.people.size() == b.people.size(),
          "Condizioni iniziali diverse");
    auto fields = [](const ci::District &d) {
        return std::tie(d.name, d.x, d.y, d.links, d.support, d.tension, d.services, d.supply,
                        d.rumors, d.intel, d.damage, d.population, d.displaced, d.curfew, d.strike,
                        d.aid, d.guard, d.pact, d.bias, d.reviewDays);
    };
    for (int i = 0; i < count; ++i)
        check(fields(a.districts[i]) == fields(b.districts[i]) && !a.districts[i].reviewDays,
              "Centri iniziali diversi");
}

struct Council {
    bool active = false;
    int due = 0; // giorno della decisione, zero in assenza di rinvio
};

struct Events {
    int opened = 0, upheld = 0, revoked = 0;
};

Events readDay(const ci::World &w, std::array<Council, count> &councils) {
    const auto &log = w.log;
    auto firstEvent = log.end();
    while (firstEvent != log.begin() && (firstEvent - 1)->day == w.day)
        --firstEvent;
    Events totals;
    for (auto it = firstEvent; it != log.end(); ++it) {
        if (it->district < 0)
            continue;
        auto &c = councils.at(it->district);
        const auto &text = w.english ? it->alternate : it->text;
        if (text.ends_with("Il consiglio aderisce spontaneamente alla coalizione.")) {
            check(!c.active && !c.due, "Adesione duplicata");
            c.active = true;
        } else if (text.ends_with("Il patto resta in vigore per tre giorni prima del riesame.")) {
            check(w.config.review && c.active && !c.due, "Apertura senza patto o gia in corso");
            c.due = w.day + 3;
            ++totals.opened;
        } else if (text.ends_with("Il consiglio conferma il patto.")) {
            check(w.config.review && c.active && c.due == w.day, "Conferma fuori calendario");
            c.due = 0;
            ++totals.upheld;
        } else if (text.ends_with("Il consiglio revoca il patto.")) {
            check(c.active && c.due == (w.config.review ? w.day : 0), "Revoca inattesa");
            c = {};
            ++totals.revoked;
        }
    }
    return totals;
}

void measure(ci::World &w, std::ostream &data, std::ostream &daily) {
    std::array<Council, count> councils{};
    for (int i = 0; i < count; ++i)
        councils[i].active = w.districts[i].pact;
    const int initial = w.transitions, branch = w.config.review;
    const auto seed = w.config.seed;
    int pactDays = 0, waitingDays = 0, outside = 0, pacts = 0, waiting = 0, civilian = 0;
    Events total;
    // Unica traiettoria dal giorno 1. Anche un mondo privo di patti
    // contribuisce con tutte le 120 chiusure, senza estendere il periodo.
    for (int day = first; day <= last; ++day) {
        w.advance();
        noOrders(w);
        const auto changes = readDay(w, councils);
        total.opened += changes.opened;
        total.upheld += changes.upheld;
        total.revoked += changes.revoked;
        pacts = waiting = 0;
        for (int i = 0; i < count; ++i) {
            const auto &c = councils[i];
            const auto &d = w.districts[i];
            check(c.active == bool(d.pact) && (!c.due || (c.active && c.due > day)) &&
                      d.reviewDays == (c.due ? c.due - day : 0),
                  "Esito del consiglio incoerente con il centro");
            pacts += c.active;
            waiting += c.due != 0;
            outside += c.active && !c.due;
        }
        const auto &s = w.history.back();
        check(w.day == day && s.day == day && s.pacts == pacts && s.trust == w.trust &&
                  s.transitions == w.transitions && s.civilian == int(w.oppositionRules),
              "Cronologia nazionale incoerente");
        pactDays += pacts;
        waitingDays += waiting;
        civilian += s.civilian;
        daily << seed << ',' << branch << ',' << day << ',' << pacts << ',' << w.trust << ','
              << w.transitions << ',' << s.civilian << ',' << waiting << ',' << changes.opened
              << ',' << changes.upheld << ',' << changes.revoked << '\n';
    }
    check(outside == pactDays - waitingDays &&
              (branch ? total.opened == total.upheld + total.revoked + waiting
                      : !total.opened && !total.upheld && !waitingDays),
          "Bilancio dei rinvii incoerente");
    data << seed << ',' << branch << ',' << pactDays << ',' << waitingDays << ',' << outside
         << ',' << total.opened << ',' << total.upheld << ',' << total.revoked << ',' << waiting
         << ',' << pacts << ',' << w.trust << ',' << w.transitions - initial << ',' << civilian << '\n';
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
        check(argc == 2, "Uso: sim_durata CARTELLA");
        const fs::path dest(argv[1]);
        auto immediate = scenario("scenari/turni.cfg", false);
        auto review = scenario("scenari/rinvio.cfg", true);
        std::ostringstream data, daily;
        data << "seed,branch,pact_days,waiting_days,outside_days,opened,upheld,revoked,"
                "pending,pacts,trust,transitions,civilian_days\n";
        daily << "seed,branch,day,pacts,trust,transitions,civilian,waiting,opened,upheld,revoked\n";
        for (unsigned seed = 40001; seed <= 40032; ++seed) {
            immediate.seed = review.seed = seed;
            ci::World a(immediate), b(review);
            sameStart(a, b);
            measure(a, data, daily);
            measure(b, data, daily);
        }
        fs::create_directories(dest);
        write(dest / "durata.csv", data.str());
        write(dest / "isola.csv", daily.str());
        return 0;
    } catch (const std::exception &e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
