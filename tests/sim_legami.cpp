// Caso osservabile nella guida. Il test esegue soltanto il modello di produzione,
// senza modificare persone, legami, estrazioni o regole durante la partita.
#include "sim.hpp"
#include <algorithm>
#include <cstdint>
#include <iostream>
#include <stdexcept>
#include <string>

namespace {
constexpr int fabio = 21, casa = 0, rifugio = 9;
void verifica(bool condizione, const std::string &descrizione) {
    if (!condizione)
        throw std::runtime_error(descrizione);
}

// Riproduce il canale giornaliero documentato in sim.cpp senza toccare World::rng.
// Il valore permette di confrontare due soglie sulla stessa estrazione individuale.
std::uint32_t estrazione(unsigned seme, int giorno, unsigned canale) {
    std::uint32_t x = seme + giorno * 2654435761u + fabio * 3266489917u + canale * 668265263u;
    x = (x ^ (x >> 16)) * 0x7feb352du;
    x = (x ^ (x >> 15)) * 0x846ca68bu;
    return x ^ (x >> 16);
}

void posizione(const ci::World &w, int centro, int pagina, int riga) {
    const auto &p = w.people.at(fabio);
    verifica(p.name == "Fabio Cruz" && p.district == centro, "Nome o distretto inatteso");
    int n = int(std::count_if(w.people.begin(), w.people.begin() + fabio,
                              [centro](const auto &q) { return q.district == centro; }));
    verifica(n / 12 + 1 == pagina && n % 12 + 1 == riga, "Posizione in Persone cambiata");
    std::cout << "Giorno " << w.day << "  " << w.districts.at(centro).name << ", pagina " << pagina
              << ", riga " << riga << ". " << p.name << ", " << p.activity << ".\n";
}

void rientro(const ci::World &prima, const ci::World &dopo, int variazione, int numero) {
    const auto &p = prima.people.at(fabio);
    const auto &q = dopo.people.at(fabio);
    const auto &d = prima.districts.at(p.home);
    verifica(p.displacedDays > 6 && d.aid > 0 && d.services >= 25 && d.tension >= 55,
             "Criterio di rientro assistito inatteso");
    const int base = 38, effettiva = base + q.returnBias;
    const int esito = int(estrazione(prima.config.seed, dopo.day, 33) % 100);
    verifica(q.returnBias == variazione && esito == numero, "Variazione o estrazione inattesa");
    verifica((q.displacedDays == 0) == (esito < effettiva), "Decisione di rientro incoerente");
    std::cout << "Rientro assistito. Base " << base << "%, con correzione " << effettiva
              << "%, estrazione " << esito << ". A parità di estrazione, senza correzione "
              << (esito < base ? "rientrerebbe" : "resterebbe fuori") << ".\n";
}

void prova() {
    ci::Config config;
    std::string errore;
    const bool letto = ci::readConfig("scenari/legami.cfg", config, errore);
    verifica(letto, errore);
    verifica(config.seed == 1994 && config.sandbox && config.contacts, "Scenario diverso da quello della guida");
    ci::World w(config);
    w.advance(59);
    const ci::World ieri = w;
    const auto &p = ieri.people.at(fabio);
    verifica(ieri.day == 60 && p.home == casa && p.work == casa && p.district == rifugio &&
                 p.displacedDays == 40 && p.opinion == 20,
             "Stato di Fabio alla vigilia inatteso");
    verifica(ieri.districts.at(casa).support == 24, "Consenso effettivo a Santa Helena inatteso");
    w.advance();
    posizione(w, rifugio, 1, 2);
    const auto &q = w.people.at(fabio);
    verifica(w.day == 61 && q.displacedDays == 41 && q.loyalty == 30 && q.opinion == 24,
             "Stato di Fabio al giorno 61 inatteso");

    verifica(w.journalStart == 1 && q.evacuations == std::vector<ci::Evacuation>{{21, casa, rifugio, 0}},
             "Percorso di Fabio al giorno 61 inatteso");
    int segnale = 0, rientroGrezzo = 0;
    for (int k : {0, 1}) {
        const auto &link = q.contacts[k];
        verifica(link.person == (k ? 55 : 17) && link.lastDay == 61, "Fonte o data di ricezione inattesa");
        const auto &fonte = ieri.people.at(link.person);
        verifica(fonte.name == (k ? "Julia Sosa" : "Miguel Lemos") && fonte.district == casa &&
                     link.trust == (k ? 63 : 73) && link.report == (k ? 36 : 35),
                 "Fonte, fiducia o notizia inattesa");
        const auto &zona = ieri.districts.at(fonte.district);
        auto dado = estrazione(config.seed, w.day, 560 + k);
        int soglia = 28 + p.contacts[k].trust / 3;
        verifica(!zona.curfew && fonte.district != p.district && int(dado % 100) < soglia,
                 "Condizioni di ricezione inattese");
        int erroreLocale = (int((dado >> 8) % 41) - 20) * zona.rumors / 100;
        verifica((2 * fonte.opinion + fonte.loyalty) / 3 + erroreLocale == link.report,
                 "Stima non coerente con la percezione del giorno 60");
        segnale += (link.report - p.opinion) * link.trust * 3;
        int sicurezza = 50 - (fonte.fear + fonte.need) / 2;
        rientroGrezzo += std::clamp((sicurezza + erroreLocale / 2) * link.trust / 300, -6, 6);
        std::cout << fonte.name << ". Percezione " << link.lastDay - 1 << ", ricezione " << link.lastDay
                  << ", fiducia " << link.trust << ", stima " << link.report << "%.\n";
    }
    verifica(q.influence == 8 && q.influence == std::clamp(segnale / 700, -8, 8), "Segnale inatteso");
    verifica(q.returnBias == std::clamp(rientroGrezzo, -10, 10), "Correzione di rientro inattesa");
    std::cout << "Segnale +8. Percezione " << p.opinion << " -> " << q.opinion << ".\n";
    rientro(ieri, w, -10, 28);
    w.advance();
    const ci::World giorno62 = w;
    verifica(w.people.at(fabio).displacedDays == 42, "Rientro anticipato");
    w.advance();
    posizione(w, casa, 2, 1);
    rientro(giorno62, w, -8, 5);
    const auto &registro = w.people.at(fabio).evacuations;
    verifica(registro == std::vector<ci::Evacuation>{{21, casa, rifugio, 63}},
             "Percorso di Fabio al giorno 63 inatteso");
    std::cout << "Partenza G21, rientro G63. Giorni-persona "
              << registro.back().returned - registro.back().departed << ".\n";
    verifica(w.day == 63 && w.people.at(fabio).displacedDays == 0, "Rientro mancante");
}
} // namespace
int main() {
    try {
        prova();
    } catch (const std::exception &e) {
        std::cerr << "Verifica fallita. " << e.what() << '\n';
        return 1;
    }
}
