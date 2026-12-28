// Da eseguire dalla radice dei sorgenti. Scrive una riga CSV per campagna.
#include "sim.hpp"
#include <iostream>
#include <stdexcept>
#include <string>

namespace {
void require(bool ok, const std::string &message) {
    if (!ok) throw std::runtime_error(message);
}

// Una copia indipendente per condotta. Il ciclo continua dopo la prima decisione.
void campagna(ci::World w, ci::Policy policy) {
    const auto &c = w.config;
    const bool attiva = policy == ci::Policy::Opposition;
    const std::string vittoria = "Mandato riuscito. Governo civile insediato.";
    const std::string scadenza = "Mandato scaduto. Transizione incompleta.";
    int primo = 0, vinta = 0, somma = 0, primoGoverno = 0, cambiEsito = 0;
    require(w.day == 1 && w.outcome.empty() && w.people.size() == 1360, "Inizio inatteso");
    for (int giorno = 2; giorno <= c.deadline; ++giorno) {
        ci::simulate(w, 1, policy);
        const auto &s = w.history.back();
        require(w.day == giorno && s.day == giorno, "Calendario inatteso");
        somma += s.displaced;
        if (w.oppositionRules && !primoGoverno) primoGoverno = giorno;
        // L'esito dipende dai giorni stabili anche al giorno limite.
        // Lo si verifica ogni giorno per intercettare anche cambi retroattivi.
        if (!primo && (w.stableDays >= 10 || giorno == c.deadline)) {
            primo = giorno;
            vinta = w.stableDays >= 10;
            cambiEsito = s.transitions;
            if (vinta)
                require(w.stableDays == 10 && s.civilian && s.legitimacy >= 35 &&
                        s.services >= 35 && s.trust >= 45 && s.pacts >= 3, "Vittoria incoerente");
        }
        require(primo ? w.outcome == (vinta ? vittoria : scadenza) : w.outcome.empty(),
                "Esito anticipato, tardivo o modificato");
    }
    // La finestra comune esclude il giorno iniziale e include la scadenza.
    const auto d = ci::displacement(w, 1);
    const auto &s = w.history.back();
    require(primo && w.history.size() == 120 && d.days == 119 && d.personDays == somma,
            "Orizzonte o giorni-persona incoerenti");
    std::cout << c.seed << ',' << c.difficulty << ',' << (attiva ? "opposizione" : "osservazione")
              << ',' << vinta << ',' << primo << ',' << primo-1 << ',' << primoGoverno
              << ',' << cambiEsito << ',' << s.day << ',' << d.days << ',' << s.civilian
              << ',' << s.transitions << ',' << s.support << ',' << s.services << ',' << s.tension
              << ',' << s.displaced << ',' << d.personDays << '\n';
}
}
int main() {
    try {
        ci::Config c;
        std::string errore;
        if (!ci::readConfig("scenari/sao.cfg", c, errore)) throw std::runtime_error(errore);
        require(!c.sandbox && !c.contacts && !c.hasLocal() && c.crisis == 45 && c.rumors == 45 &&
                c.repression == 55 && c.budget == 120 && c.deadline == 120 && c.density == 52,
                "Scenario di riferimento cambiato");
        std::cout << "seme,classe,condotta,vittoria,giorno_esito,passi_esito,primo_governo_civile,"
                     "cambi_esito,giorno_finale,passi_totali,civile,cambi,consenso,servizi,tensione,"
                     "sfollati,giorni_persona\n";
        // Si usano gli stessi 64 semi nelle tre classi di difficoltà.
        for (c.seed = 26001; c.seed <= 26064; ++c.seed)
            for (c.difficulty = 1; c.difficulty <= 3; ++c.difficulty) {
                const ci::World iniziale(c);
                campagna(iniziale, ci::Policy::Observe);
                campagna(iniziale, ci::Policy::Opposition);
            }
    } catch (const std::exception &e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
