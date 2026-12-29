#include "sim.hpp"
#include <algorithm>
#include <array>
#include <bit>
#include <cstdlib>
#include <numeric>
#include <utility>
#include <tuple>
#include <limits>
#include <stdexcept>

namespace ci {
namespace {
using std::clamp;
using std::string;
using std::to_string;
constexpr int N = 26, HQ = 6;
using V = std::array<int, N>;
struct Place {
    const char *name;
    int x, y;
};
constexpr Place places[N] = {
#include "luoghi.inc"
};
struct Text {
    const char *it, *en;
    const char *operator()(bool e) const { return e ? en : it; }
};
constexpr Text roles[] = {{"Presidente", "President"},
                          {"Leader rivale", "Rival leader"},
                          {"Ministro", "Minister"},
                          {"Generale", "General"},
                          {"Sindacalista", "Union leader"},
                          {"Ambasciatore", "Ambassador"},
                          {"Sindaco", "Mayor"},
                          {"Capovillaggio", "Village chief"},
                          {"Polizia", "State police"},
                          {"Guarnigione", "Garrison"},
                          {"Ribelle", "Rebel"},
                          {"Studente", "Student"},
                          {"Reporter", "Reporter"},
                          {"Ingegnere", "Engineer"},
                          {"Autista", "Driver"},
                          {"Operaio", "Worker"},
                          {"Commerciante", "Trader"},
                          {"Medico", "Doctor"},
                          {"Insegnante", "Teacher"},
                          {"Portuale", "Dock worker"},
                          {"Impiegato", "Clerk"},
                          {"Segretario", "Secretary"},
                          {"Delegato", "Delegate"}};
constexpr Text activity[] = {{"A casa", "At home"},
                             {"In fabbrica", "Working"},
                             {"In viaggio", "Commuting"},
                             {"Cerca viveri", "Seeking food"},
                             {"In soccorso", "Giving aid"},
                             {"In presidio", "On guard"},
                             {"In pattuglia", "On patrol"},
                             {"In assemblea", "At assembly"},
                             {"In sciopero", "On strike"},
                             {"In fuga", "Displaced"},
                             {"Rientro", "Returning home"},
                             {"In Parlamento", "At Parliament"},
                             {"Al Palazzo", "At the Palace"},
                             {"In visita", "Visiting districts"},
                             {"Al comando", "At headquarters"},
                             {"In rifugio", "In shelter"},
                             {"Contrattazione", "Negotiating"},
                             {"Cura i feriti", "Treating injuries"},
                             {"In redazione", "Reporting"},
                             {"In servizio", "On duty"}};
constexpr Text departments[] = {
    {"Politica", "Politics"}, {"Propaganda", "Propaganda"}, {"Militare", "Military"}};
constexpr Text states[] = {{"Pronto", "Ready"},
                           {"In missione", "On mission"},
                           {"Ferito", "Wounded"},
                           {"Arrestato", "Detained"},
                           {"Al rifugio", "At safe house"}};
const std::vector<Action> italian = {
    {"Osservazione", "Rileva scorte, opinioni e fonti. Dati più precisi riducono i rischi.", 0, 3, 1, 7},
    {"Patto civico", "Accordo locale con il rivale. I patti decadono nelle crisi.", 0, 12, 3, 16},
    {"Radio libera", "Dibattito pubblico con gli studenti. Sfida il governo e alza la tensione.", 1, 8, 2,
     16},
    {"Soccorsi", "Rifornisce ospedali e famiglie. Riduce gli sfollamenti.", 2, 9, 2, 10},
    {"Verifica fonti", "Contrasta le voci e il danno alla fiducia. Migliora le stime.", 1, 5, 1, 8},
    {"Mediazione", "Sospende scioperi e coprifuoco. Consuma capitale politico.", 0, 7, 2, 12},
    {"Sciopero", "Ferma la produzione. Erode il consenso al potere e le scorte.", 1, 7, 3, 24},
    {"Voci coperte", "Influenza opaca. Rischio di smentite, sfiducia e danni duraturi.", 1, 5, 1, 26},
    {"Presidio", "Difende i servizi ma aumenta la paura se manca consenso.", 2, 9, 3, 18},
    {"Incontro", "A Nueva Laguana rafforza la fiducia del rivale.", 0, 8, 2, 10},
    {"Palazzo", "Specialista e rivale al Palazzo. Richiede 6 patti, 50% e fiducia 55.", 2, 18, 4, 22},
    {"Ricostruzione", "Ripara gli impianti. Richiede almeno 15 di scorte locali.", 2, 12, 3, 10},
    {"Patto con la Cina", "Santa Helena. Credito e forniture per 20 giorni. Rafforza la giunta.", 0, 10, 3,
     15},
    {"Patto occidentale", "Santa Helena. Credito e stampa libera per 20 giorni. Rischio di rincari.", 0, 10,
     3, 18}};
const std::vector<Action> british = {
    {"Observation", "Survey supplies, opinions and sources. Better data reduce risk.", 0, 3, 1, 7},
    {"Civic pact", "Local agreement with the rival. Pacts may collapse in a crisis.", 0, 12, 3, 16},
    {"Free radio", "Public debate with students. Challenges the incumbent and raises tension.", 1, 8, 2, 16},
    {"Relief", "Supplies hospitals and families. Reduces displacement.", 2, 9, 2, 10},
    {"Check sources", "Counters rumours and damaged trust. Improves estimates.", 1, 5, 1, 8},
    {"Mediation", "Suspends strikes and curfews. Costs political capital.", 0, 7, 2, 12},
    {"Strike", "Halts production. Erodes support for the incumbent and supplies.", 1, 7, 3, 24},
    {"Covert rumours", "Opaque influence. Risk of exposure, distrust and lasting harm.", 1, 5, 1, 26},
    {"Protection", "Protects services but raises fear where support is low.", 2, 9, 3, 18},
    {"Meeting", "Builds the rival's trust at Nueva Laguana.", 0, 8, 2, 10},
    {"Palace", "Specialist and rival at the Palace. Needs 6 pacts, 50% and 55 trust.", 2, 18, 4, 22},
    {"Rebuild", "Repairs facilities. Requires at least 15 local supplies.", 2, 12, 3, 10},
    {"China agreement", "Santa Helena. Credit and supplies for 20 days. Strengthens the junta.", 0, 10, 3,
     15},
    {"Western agreement", "Santa Helena. Credit and free press for 20 days. Prices may rise.", 0, 10, 3, 18}};
thread_local bool language = false;
int pct(int v) { return clamp(v, 0, 100); }
int step(int value, int target, int rate) { return value + clamp(target - value, -rate, rate); }
int distance(int a, int b) {
    int dx = (places[a].x - places[b].x) * 16, dy = (places[a].y - places[b].y) * 9;
    return dx * dx + dy * dy;
}
// Un calendario di shock comune per tutti i controfattuali di uno stesso seme.
unsigned noise(unsigned seed, unsigned day, unsigned id, unsigned channel = 0) {
    unsigned x = seed + day * 2654435761u + id * 3266489917u + channel * 668265263u;
    x ^= x >> 16;
    x *= 0x7feb352du;
    x ^= x >> 15;
    x *= 0x846ca68bu;
    return x ^ (x >> 16);
}
string alias(int i, unsigned seed) {
    constexpr const char *given[] = {"Mar",   "Luis",  "Mario",  "Isabel", "Teresa", "Rita",  "Joao",
                                     "Pedro", "Pilar", "Ines",   "Rosa",   "Paulo",  "Rui",   "Miguel",
                                     "Tomas", "Luisa", "Carmen", "Rafael", "Raul",   "Eva",   "Jorge",
                                     "Juan",  "Ariel", "Andres", "Ana",    "Fabio",  "Irene", "Lia",
                                     "Jose",  "Diego", "Tony",   "Julia"};
    constexpr const char *surname[] = {
        "Rios",   "Brito",     "Cruz",  "Vega",    "Torres",    "Pena",    "Sosa",   "Prado",
        "Rivera", "Bosco",     "Vidal", "Reyes",   "Alves",     "Flores",  "Campos", "Santos",
        "Arias",  "Garcia",    "Leon",  "Prieto",  "Peres",     "Guerra",  "Nunes",  "Matos",
        "Sol",    "Dominguez", "Pinto", "Ferro",   "Costa",     "Paz",     "Serra",  "Vaz",
        "Lemos",  "Pires",     "Cano",  "Braga",   "Roca",      "Alba",    "Lobo",   "Silva",
        "Mesa",   "Tejo",      "Bravo", "Rubio",   "Barros",    "Batista", "Luiz",   "Lira",
        "Baraja", "Leiva",     "Lugo",  "Melo",    "Casas",     "Lima",    "Carro",  "Gil",
        "Rocha",  "Marin",     "Ramos", "Almeida", "Rodrigues", "Mora",    "Faria",  "Lopez"};
    unsigned z = (unsigned(i) * 787 + seed) % 2048;
    string name = string(given[z % 32]) + " " + surname[z / 32];
    if (i >= 2048)
        name += " II";
    return name;
}
// Il campione garantisce almeno tre lavoratori stabili in ogni centro
// (amministratore locale e due unità). Restano sempre due candidati distinti.
void connectPeople(std::vector<Person> &people, unsigned seed) {
    std::array<std::vector<int>, N> residents, workers;
    for (int i = 0; i < int(people.size()); ++i) {
        residents[people[i].home].push_back(i);
        workers[people[i].work].push_back(i);
    }
    for (int i = 0; i < int(people.size()); ++i) {
        auto &p = people[i];
        for (int k = 0; k < 2; ++k) {
            const auto &pool = k ? workers[p.work] : residents[p.home];
            const unsigned hash = noise(seed, 0, i, 550 + k);
            for (size_t n = 0; n < pool.size(); ++n) {
                int candidate = pool[(hash % pool.size() + n) % pool.size()];
                if (candidate == i || candidate == p.contacts[0].person)
                    continue;
                p.contacts[k].person = candidate;
                p.contacts[k].trust = (k ? 35 : 45) + int((hash >> 12) % 41);
                break;
            }
        }
    }
}

// Convivenze sintetiche. Due canali dedicati per ordine e taglia lasciano
// intatto il generatore degli eventi e delle missioni. L'indice minimo del
// gruppo identifica il primo membro nell'elenco stabile delle persone.
std::vector<int> assignHouseholds(const std::vector<Person> &people, unsigned seed) {
    std::array<std::vector<int>, N> residents;
    std::vector<int> assignment(people.size(), -1);
    for (int id = 2; id < int(people.size()); ++id) {
        const auto &p = people[id];
        if (!p.unit && p.roleId != 3)
            residents[p.home].push_back(id);
    }
    for (int d = 0; d < N; ++d) {
        auto &ids = residents[d];
        std::sort(ids.begin(), ids.end(), [=](int a, int b) {
            unsigned x = noise(seed, d, a, 580), y = noise(seed, d, b, 580);
            return x == y ? a < b : x < y;
        });
        for (int pos = 0, left = int(ids.size()); left >= 2;) {
            int n = left <= 4 ? left : 2 + int(noise(seed, d, pos, 581) % 3);
            // Con cinque persone residue, quattro più una diventano tre più due.
            if (left - n == 1)
                --n;
            auto begin = ids.begin() + pos;
            int first = *std::min_element(begin, begin + n);
            for (int j = 0; j < n; ++j)
                assignment[ids[pos + j]] = first;
            pos += n;
            left -= n;
        }
    }
    return assignment;
}

// Si calcolano tutti i segnali prima di muovere la prima persona. Al controllo
// dell'archivio la posizione di ieri è previous e chi è rientrato oggi era
// sfollato ieri, mentre chi è partito oggi non lo era.
std::vector<int> householdSignals(const std::vector<Person> &people, bool replay) {
    struct Group {
        int count = 0;
        std::array<int, 4> members{};
    };
    std::vector<Group> groups(people.size());
    std::vector<int> result(people.size());
    for (int i = 0; i < int(people.size()); ++i) {
        int id = people[i].household;
        if (id == -1)
            continue;
        if (id < 0 || id >= int(groups.size()) || groups[id].count >= 4)
            throw std::invalid_argument("household");
        auto &group = groups[id];
        group.members[group.count++] = i;
    }
    auto displaced = [replay](const Person &p) {
        return replay ? p.displacedDays > 1 || p.activityId == 10 : p.displacedDays > 0;
    };
    auto place = [replay](const Person &p) { return replay ? p.previous : p.district; };
    for (int i = 0; i < int(people.size()); ++i) {
        const auto &p = people[i];
        if (p.household < 0 || !displaced(p))
            continue;
        int bias = 0;
        const auto &group = groups[p.household];
        for (int j = 0; j < group.count; ++j) {
            int id = group.members[j];
            if (id == i)
                continue;
            const auto &q = people[id];
            if (!displaced(q) && place(q) == p.home)
                bias += 4;
            if (displaced(q) && place(q) == place(p))
                bias -= 3;
        }
        result[i] = clamp(bias, -8, 8);
    }
    return result;
}

// Le fonti descrivono ciò che hanno percepito alla chiusura del giorno precedente.
// Nessuno può ricevere e ritrasmettere la stessa notizia in una singola giornata.
void listen(World &world, int subject = -1, ListeningForecast *forecast = nullptr) {
    struct Witness {
        int district, loyalty, opinion, fear, need;
        bool displaced;
    };
    std::vector<Witness> previous;
    previous.reserve(world.people.size());
    for (const auto &p : world.people)
        previous.push_back({p.district, p.loyalty, p.opinion, p.fear, p.need, p.displacedDays > 0});
    // Nella previsione basta il soggetto scelto. Tutti leggono dalla stessa
    // istantanea e nessun ricevente dipende dai risultati degli altri.
    const int first = forecast ? subject : 0;
    const int end = forecast ? subject + 1 : int(previous.size());
    for (int i = first; i < end; ++i) {
        auto &p = world.people[i];
        const auto &self = previous[i];
        int influence = 0, returnBias = 0;
        for (int k = 0; k < 2; ++k) {
            auto &link = p.contacts[k];
            const auto &source = previous[link.person];
            const auto &area = world.districts[source.district];
            const bool nearby = source.district == self.district;
            const unsigned hash = noise(world.config.seed, world.day, i, 560 + k);
            const int chance = 28 + link.trust / 3 + (nearby ? 24 : 0) - (area.curfew ? 13 : 0);
            if (int(hash % 100) < chance) {
                int error = (int((hash >> 8) % 41) - 20) * area.rumors / 100;
                link.report = pct((source.opinion * 2 + source.loyalty) / 3 + error);
                link.lastDay = world.day;
                if (world.config.provenance) {
                    link.origin = source.district;
                    link.recipient = self.district;
                    link.familiarity = clamp(link.familiarity + (nearby ? 1 : -1), -4, 4);
                }
                // Un confronto diretto è più informativo del semplice accordo a distanza.
                int gap = std::abs(link.report - self.opinion);
                int change = gap < 12 ? (nearby ? 2 : 1) : gap > 24 ? (nearby ? -3 : -1) : 0;
                link.trust = clamp(link.trust + change, 5, 95);
                if (self.displaced && source.district == p.home) {
                    int safety = 50 - (source.fear + source.need) / 2;
                    returnBias += clamp((safety + error / 2) * link.trust / 300, -6, 6);
                }
            } else if (world.day % 7 == 0) {
                link.trust = step(link.trust, 45, 1);
            }
            const int age = world.day - link.lastDay;
            if (link.lastDay && age < 3) {
                // La familiarità modifica il solo segnale, anche nei due giorni di riuso.
                const int trust = world.config.provenance
                                      ? clamp(link.trust + 3 * link.familiarity, 5, 95)
                                      : link.trust;
                const int weight = (link.report - self.opinion) * trust * (3 - age);
                influence += weight;
                if (forecast)
                    forecast->weights[k] = weight;
            }
        }
        p.influence = clamp(influence / 700, -8, 8);
        p.returnBias = clamp(returnBias, -10, 10);
    }
}
// La scheda e la simulazione leggono gli stessi ruoli dopo lo spostamento.
// Il solo fatto di trovarsi nel centro non implica un contributo.
bool contributes(const Person &p) {
    return p.activityId != 8 && p.activityId != 0 && !p.displacedDays;
}
void countWork(WorkSummary &s, const Person &p, int id) {
    ++s.population;
    s.displaced += p.displacedDays > 0;
    int group;
    switch (p.roleId) {
    case 14: case 19: case 16: group = 0; break; // autisti, portuali, commercianti
    case 17: case 13: group = 1; break; // medici e ingegneri
    case 12: group = 2; break; // reporter
    case 8: case 9: group = 3; break; // polizia e guarnigione
    case 10: group = 4; break; // ribelli
    default: return;
    }
    ++s.present[group];
    if (contributes(p)) {
        if (!s.active[group])
            s.firstActive[group] = id;
        ++s.active[group];
    }
}
void workTerms(WorkSummary &s) {
    s.foodTerm = std::min(5, s.active[0]);
    s.healthTerm = std::min(4, s.active[1]);
    s.rumorTerm = -std::min(10, s.active[2] * 2);
    s.tensionTerm = std::min(8, s.active[4] * s.active[3]);
}
bool aidCivilian(const World &w, int i) {
    return i > 1 && i < int(w.people.size()) && !w.people[i].unit && w.people[i].roleId != 3;
}
// L'idoneità dipende dal bisogno prima dello scambio, anche se il
// donatore ha già assunto il costo nel consuntivo di fine giornata.
bool canDonate(const World &w, int id, int district) {
    return aidCivilian(w, id) && w.people[id].district == district && w.people[id].aidBefore <= 60;
}
// L'istantanea resta immutata mentre si risolvono le richieste concorrenti.
// I canali 590 e 591 non consumano il generatore della partita.
std::vector<int> aidPairs(const World &w) {
    const auto &people = w.people;
    std::vector<int> requests, partner(people.size(), -1);
    for (int i = 2; i < int(people.size()); ++i)
        if (aidCivilian(w, i) && people[i].aidBefore > 68)
            requests.push_back(i);
    std::sort(requests.begin(), requests.end(), [&](int a, int b) {
        if (people[a].aidBefore != people[b].aidBefore)
            return people[a].aidBefore > people[b].aidBefore;
        return noise(w.config.seed, w.day, a, 590) < noise(w.config.seed, w.day, b, 590);
    });
    for (int i : requests) {
        const auto &p = people[i];
        int first = int(noise(w.config.seed, w.day, i, 591) % 2);
        for (int k : {first, 1 - first}) {
            int j = p.contacts[k].person;
            if (canDonate(w, j, p.district) && partner[j] == -1) {
                partner[i] = j;
                partner[j] = i;
                break;
            }
        }
    }
    return partner;
}
// L'ospitalità si decide dopo gli spostamenti, prima del mutuo aiuto.
// Le persone già accolte hanno precedenza. Il riposo riguarda le due
// persone, non gli altri membri del nucleo che ha offerto il posto.
void hosting(World &w) {
    auto &people = w.people;
    std::vector<bool> used(people.size());
    // Il capofila custodisce lo stato comune anche se oggi è lontano.
    if (w.config.hostLoad)
        for (int id = 0; id < int(people.size()); ++id)
            if (people[id].household == id)
                people[id].hostChoice = 4;
    auto canHost = [](const Person &p) {
        return p.household >= 0 && p.district == p.home && !p.displacedDays && p.need <= 55;
    };
    auto canVisit = [](const Person &p) { return p.displacedDays > 0 && p.need >= 45; };
    auto pair = [&](int h, int g) {
        auto &host = people[h];
        auto &guest = people[g];
        used[host.household] = true;
        if (w.config.hostLoad)
            people[host.household].hostChoice = 1;
        host.hostPartner = g;
        guest.hostPartner = h;
        ++host.hostDays;
        ++guest.hostDays;
        ++host.hostTotal;
        ++guest.hostTotal;
        host.hostDelta = 2;
        guest.hostDelta = -2;
        host.need += 2;
        guest.need -= 2;
    };
    auto release = [](Person &p) {
        p.hostPartner = -1;
        p.hostDays = p.hostDelta = 0;
        p.hostRest = 2; // la chiusura corrente è la prima delle due
    };
    for (auto &p : people)
        if (p.hostRest > 0)
            --p.hostRest;
    for (int h = 2; h < int(people.size()); ++h) {
        auto &host = people[h];
        if (host.hostDelta != 2)
            continue;
        auto &guest = people[host.hostPartner];
        if (host.hostDays < 3 && canHost(host) && canVisit(guest) && host.district == guest.district)
            pair(h, host.hostPartner);
        else {
            release(host);
            release(guest);
        }
    }
    std::vector<int> hosts, guests;
    for (int id = 2; id < int(people.size()); ++id) {
        const auto &p = people[id];
        if (!aidCivilian(w, id) || p.hostRest || p.hostDays)
            continue;
        if (canHost(p) && !used[p.household]) {
            // Lo sbarramento vale solo per i nuovi posti. Gli impegni
            // idonei sono già stati rinnovati prima di questo esame.
            if (w.config.hostLoad) {
                auto &head = people[p.household];
                head.hostChoice = head.hostLoad >= 4 ? 2 : 3;
                if (head.hostChoice == 2)
                    continue;
            }
            hosts.push_back(id);
        } else if (canVisit(p))
            guests.push_back(id);
    }
    // A parità di bisogno prevale l'indice minore in entrambe le code.
    std::sort(hosts.begin(), hosts.end(), [&](int a, int b) {
        return std::tie(people[a].need, a) < std::tie(people[b].need, b);
    });
    std::sort(guests.begin(), guests.end(), [&](int a, int b) {
        return std::tie(people[b].need, a) < std::tie(people[a].need, b);
    });
    std::array<std::vector<int>, N> offers;
    for (int h : hosts) {
        auto &p = people[h];
        if (!used[p.household]) {
            offers[p.district].push_back(h);
            used[p.household] = true;
        }
    }
    std::array<size_t, N> next{};
    for (int g : guests) {
        const int d = people[g].district;
        if (next[d] < offers[d].size())
            pair(offers[d][next[d]++], g);
    }
    // Registrare una sola variazione per nucleo, dopo tutte le scelte.
    if (w.config.hostLoad)
        for (int id = 0; id < int(people.size()); ++id) {
            auto &p = people[id];
            if (p.household == id)
                p.hostLoad = clamp(p.hostLoad + (p.hostChoice == 1 ? 2 : -1), 0, 10);
        }
}
void mutualAid(World &w) {
    for (auto &p : w.people)
        p.aidBefore = p.need;
    const auto partners = aidPairs(w);
    for (size_t i = 0; i < partners.size(); ++i) {
        auto &p = w.people[i];
        p.aidPartner = partners[i];
        p.aidDelta = partners[i] < 0 ? 0 : p.aidBefore > 68 ? -4 : 4;
        p.need += p.aidDelta;
        p.aidGiven += p.aidDelta == 4;
        p.aidReceived += p.aidDelta == -4;
    }
}
void act(Person &p, int id, bool en) {
    if (id != p.activityId) {
        p.activityId = id;
        p.activity = activity[id](en);
    }
}
// Solo nel ramo di lavoro ordinario. La sede cedente è il posto di lavoro,
// che può differire dalla posizione di ieri. Le disponibilità sono locali.
void offerShift(const World &w, V &candidate, int id) {
    const auto &p = w.people[id];
    if ((p.roleId != 17 && p.roleId != 13) || p.need > 68 || !contributes(p) ||
        (p.shiftDay && w.day - p.shiftDay <= 2))
        return;
    auto priority = [&](int i) {
        const auto &person = w.people[i];
        return std::tuple(person.shiftCount, -person.drive, i);
    };
    int &best = candidate[p.district];
    if (best < 0 || priority(id) < priority(best))
        best = id;
}
void assignShifts(World &w, const V &candidate) {
    // Istantanea comune prima dei turni. Ogni centro entra in una sola coppia.
    std::array<WorkSummary, N> normal{};
    for (int id = 0; id < int(w.people.size()); ++id) {
        auto &p = w.people[id];
        p.shiftFrom = -1;
        countWork(normal[p.district], p, id);
    }
    const auto &districts = w.districts;
    std::array<bool, N> busy{};
    std::vector<int> requests;
    for (int d = 0; d < N; ++d) {
        busy[d] = districts[d].curfew || districts[d].strike;
        if (!busy[d] && districts[d].services < 45 && normal[d].displaced && normal[d].active[1] < 4)
            requests.push_back(d);
    }
    auto priority = [&](int d) {
        return std::tuple(districts[d].services, -normal[d].displaced, d);
    };
    auto capacity = [&](int d) {
        return std::tuple(normal[d].active[1], districts[d].services, -d);
    };
    std::sort(requests.begin(), requests.end(), [&](int a, int b) { return priority(a) < priority(b); });
    for (int to : requests) {
        if (busy[to])
            continue;
        int from = -1;
        for (int d : districts[to].links)
            if (!busy[d] && candidate[d] >= 0 && normal[d].active[1] >= 3 &&
                districts[d].services > districts[to].services && (from < 0 || capacity(d) > capacity(from)))
                from = d;
        if (from < 0)
            continue;
        busy[from] = busy[to] = true;
        auto &p = w.people[candidate[from]];
        p.shiftFrom = from;
        p.shiftDay = w.day;
        ++p.shiftCount;
        p.district = to;
        act(p, 4, w.english);
    }
}
void status(Agent &a, int id, bool en) {
    a.statusId = id;
    a.status = states[id](en);
}
} // namespace
std::string activityName(int id, bool english) {
    return id >= 0 && id < int(std::size(activity)) ? activity[id](english) : "";
}
bool World::validHosting() const {
    if (!config.hosting)
        return true;
    if (!config.sandbox || !config.contacts || !config.households || day < 1 || day > 1000000)
        return false;
    std::vector<bool> used(people.size());
    long long total = 0;
    for (int id = 0; id < int(people.size()); ++id) {
        const auto &p = people[id];
        if (p.hostPartner < -1 || p.hostPartner >= int(people.size()) || p.hostPartner == id ||
            p.hostDays < 0 || p.hostDays > 3 || p.hostRest < 0 || p.hostRest > 2 ||
            p.hostTotal < p.hostDays || p.hostTotal >= day ||
            (p.hostTotal && !aidCivilian(*this, id)))
            return false;
        total += p.hostTotal;
        // Ogni blocco di al massimo tre giorni implica due giornate
        // di riposo prima del successivo, anche se cambia il partner.
        int elapsed = p.hostTotal;
        int previous = p.hostTotal - p.hostDays;
        if (previous > 0) {
            elapsed += 2 * ((previous + 2) / 3);
            if (!p.hostDays && p.hostRest == 2)
                --elapsed;
            if (!p.hostDays && !p.hostRest)
                ++elapsed;
        }
        if (elapsed >= day || (p.hostRest && !p.hostTotal))
            return false;
        if (p.hostPartner < 0) {
            if (p.hostDays || p.hostDelta)
                return false;
            continue;
        }
        if (!p.hostDays || p.hostRest || (p.hostDelta != 2 && p.hostDelta != -2))
            return false;
        const auto &q = people[p.hostPartner];
        if (q.hostPartner != id || q.hostDelta != -p.hostDelta ||
            q.hostDays != p.hostDays || q.district != p.district)
            return false;
        // Il bisogno subito dopo l'ospitalità precede l'eventuale Mutuo.
        const int before = (config.mutual ? p.aidBefore : p.need) - p.hostDelta;
        if (p.hostDelta == 2) {
            if (p.household < 0 || p.household >= int(people.size()) || used[p.household] ||
                p.district != p.home || p.displacedDays || before < 0 || before > 55 ||
                (p.hostDays > 1 && p.previous != p.home))
                return false;
            used[p.household] = true;
        } else if (p.displacedDays < p.hostDays || before < 45 || before > 100)
            return false;
    }
    return total % 2 == 0;
}
bool World::validHostLoad() const {
    // Solo i capofila memorizzano il carico. La partizione e i soggiorni
    // sono già convalidati da validHouseholds e validHosting.
    if (!config.hostLoad)
        return true;
    if (!config.hosting || day < 1 || day > 1000000)
        return false;
    std::vector<int> duration(people.size());
    std::vector<bool> eligible(people.size());
    std::array<bool, N> waiting{};
    for (int id = 0; id < int(people.size()); ++id) {
        const auto &p = people[id];
        if ((day == 1 || p.household != id) && (p.hostLoad || p.hostChoice))
            return false;
        if (day == 1 || !aidCivilian(*this, id))
            continue;
        if (p.hostDelta == 2)
            duration[p.household] = p.hostDays;
        if (p.hostDays || p.hostRest)
            continue;
        // I membri liberi non hanno scambi di ospitalità. In presenza
        // di Mutuo si recupera il bisogno antecedente al suo intervento.
        const int need = config.mutual ? p.aidBefore : p.need;
        if (p.household >= 0 && p.home == p.district && !p.displacedDays && need <= 55)
            eligible[p.household] = true;
        if (p.displacedDays && need >= 45)
            waiting[p.district] = true;
    }
    if (day == 1)
        return true;
    for (int id = 0; id < int(people.size()); ++id) {
        const auto &p = people[id];
        if (p.household != id)
            continue;
        if (p.hostLoad < 0 || p.hostLoad > 10 || p.hostLoad > 2 * (day - 1))
            return false;
        if (duration[id]) {
            // All'inizio di un soggiorno il carico era fra zero e tre.
            const int start = p.hostLoad - 2 * duration[id];
            if (p.hostChoice != 1 || start < 0 || start >= 4)
                return false;
        } else {
            // A riposo il valore è sceso di uno. Sotto zero si arresta,
            // quindi zero oggi corrisponde a zero oppure uno ieri.
            if (p.hostLoad > std::min(8, std::max(0, 2 * (day - 2) - 1)))
                return false;
            const int choice = !eligible[id] ? 4 : p.hostLoad >= 3 ? 2 : 3;
            if (p.hostChoice != choice || (choice == 3 && waiting[p.home]))
                return false;
        }
    }
    return true;
}
bool World::validAid() const {
    if (!config.mutual)
        return true;
    if (!config.contacts || !config.sandbox || day < 1 || day > 1000000)
        return false;
    const auto expected = aidPairs(*this);
    long long given = 0, received = 0;
    for (int i = 0; i < int(people.size()); ++i) {
        const auto &p = people[i];
        int delta = expected[i] < 0 ? 0 : p.aidBefore > 68 ? -4 : 4;
        if (p.aidBefore < 0 || p.aidBefore > 100 || p.aidPartner != expected[i] ||
            p.aidDelta != delta || (day == 1 ? p.aidBefore != 0 : p.need != p.aidBefore + delta) ||
            p.aidGiven < (delta == 4) || p.aidReceived < (delta == -4) ||
            p.aidGiven >= day || p.aidReceived >= day ||
            p.aidGiven + p.aidReceived > std::max(0, day - 2) + (delta != 0) ||
            (!aidCivilian(*this, i) && (p.aidGiven || p.aidReceived)))
            return false;
        given += p.aidGiven;
        received += p.aidReceived;
    }
    return given == received;
}
void setEnglish(bool enabled) { language = enabled; }
bool isEnglish() { return language; }
const std::vector<Action> &actions() { return language ? british : italian; }
void World::setEnglish(bool enabled) {
    ci::setEnglish(enabled);
    if (english != enabled) {
        std::swap(outcome, otherOutcome);
        for (auto &e : log)
            std::swap(e.text, e.alternate);
    }
    english = enabled;
    for (auto &p : people) {
        p.role = roles[p.roleId](english);
        p.activity = activity[p.activityId](english);
    }
    for (unsigned i = 0; i < agents.size(); ++i) {
        auto &a = agents[i];
        a.role = departments[i % 3](english);
        a.status = states[a.statusId](english);
    }
}
int World::random(int n) {
    rng = rng * 1664525u + 1013904223u;
    return int((std::uint64_t(rng) * unsigned(n)) >> 32);
}
void World::event(int i, int severity, string it, string en) {
    if (i >= 0) {
        string prefix = districts[i].name + " - ";
        it = prefix + it;
        en = prefix + en;
    }
    if (english)
        std::swap(it, en);
    log.push_back({day, i, severity, std::move(it), std::move(en)});
    if (log.size() > 512)
        log.erase(log.begin(), log.begin() + 64);
}
bool World::validHouseholds() const {
    // sane() ha già verificato gli indici dei distretti.
    if (!config.households)
        return std::all_of(people.begin(), people.end(), [](const Person &p) {
            return p.household == -1 && p.householdBias == 0;
        });
    const auto ids = assignHouseholds(people, config.seed);
    for (size_t i = 0; i < people.size(); ++i)
        if (people[i].household != ids[i])
            return false;
    const auto signals = householdSignals(people, true);
    for (size_t i = 0; i < people.size(); ++i)
        if (people[i].householdBias != (day == 1 ? 0 : signals[i]))
            return false;
    return true;
}
bool World::validReviews() const {
    // Solo un patto attivo può attendere. Il canale 51 permette di
    // verificare la data di apertura senza far avanzare il generatore.
    for (int i = 0; i < N; ++i) {
        const auto &d = districts[i];
        if (!d.reviewDays)
            continue;
        if (!config.review || d.pact != 1 || d.reviewDays < 1 || d.reviewDays > 3 ||
            day < 2 || day > 1000000)
            return false;
        const int opened = day - (3 - d.reviewDays);
        if (opened < 2 || noise(config.seed, opened, i, 51) % 100 >= 9)
            return false;
        // Gli indicatori iniziali sono ancora leggibili soltanto all'apertura.
        if (opened == day && d.tension <= 82 && d.support >= 24)
            return false;
    }
    return true;
}
World::World(Config c)
    : config(c), day(1), legitimacy(64), transitions(0), oppositionRules(false), english(language),
      rng(c.seed), crisisDays(0), stableDays(0), mandate(-1) {
    if (config.bulletin && !config.sandbox)
        throw std::invalid_argument(english ? "Bulletin requires the sandbox" : "Il bollettino richiede il laboratorio");
    if (config.review && !config.sandbox)
        throw std::invalid_argument(english ? "Review requires the sandbox" : "Il rinvio richiede il laboratorio");
    if (config.hostLoad && !config.hosting)
        throw std::invalid_argument(english ? "Load requires hosting" : "Carico richiede ospitalità");
    if (config.hosting && (!config.households || !config.contacts || !config.sandbox))
        throw std::invalid_argument(english ? "Hosting requires the sandbox, ties and households"
                                            : "Ospitalità richiede laboratorio, legami e nuclei");
    if (config.shifts && (!config.sandbox || !config.contacts))
        throw std::invalid_argument(english ? "Relief shifts require the sandbox and personal ties"
                                            : "I turni richiedono laboratorio e legami personali");
    if (config.mutual && (!config.sandbox || !config.contacts))
        throw std::invalid_argument(english ? "Mutual aid requires the sandbox and personal ties"
                                            : "Mutuo aiuto richiede laboratorio e legami personali");
    if (config.provenance && (!config.sandbox || !config.contacts))
        throw std::invalid_argument(english ? "Origins requires the sandbox and personal ties"
                                            : "Provenienza richiede laboratorio e legami personali");
    if (config.coordination && !config.sandbox)
        throw std::invalid_argument(english ? "Deployment requires the sandbox"
                                            : "I presidi richiedono il laboratorio");
    if (config.households < 0 || config.households > 2 ||
        (config.households && (!config.contacts || !config.sandbox)))
        throw std::invalid_argument(english ? "Households require the sandbox and personal ties"
                                            : "I nuclei richiedono laboratorio e legami personali");
    if (config.contacts && !config.sandbox)
        throw std::invalid_argument(english ? "Contacts require the sandbox"
                                            : "I legami richiedono il laboratorio");
    config.difficulty = clamp(c.difficulty, 1, 3);
    config.density = clamp(c.density, 8, 128);
    config.crisis = pct(c.crisis);
    config.repression = pct(c.repression);
    config.rumors = pct(c.rumors);
    config.deadline = clamp(c.deadline, 10, 3650);
    budget = config.budget = clamp(c.budget, 0, 10000);
    int level = config.difficulty - 2;
    trust = 39 + level * 7;
    legitimacy -= level * 7;
    districts.resize(N);
    for (int i = 0; i < N; ++i) {
        auto &d = districts[i];
        d.name = places[i].name;
        d.x = places[i].x;
        d.y = places[i].y;
        d.support = clamp(39 + level * (level < 0 ? 5 : 8) + random(29) - 14 +
                              (i == HQ   ? 25
                               : i == 24 ? -9
                                         : 0),
                          10, 88);
        d.bias = d.support;
        d.services = clamp(91 - config.crisis * 2 / 3 + random(33) - 16, 8, 96);
        d.supply = pct(d.services + random(25) - 12);
        d.rumors = pct(config.rumors + random(33) - 16);
        d.tension = pct(config.crisis * 2 / 3 + random(27) - 10);
        d.intel = i == HQ ? 92 : random(41) + 22;
        std::array<int, N> sorted{};
        std::iota(sorted.begin(), sorted.end(), 0);
        std::sort(sorted.begin(), sorted.end(),
                  [i](int a, int b) { return std::pair(distance(i, a), a) < std::pair(distance(i, b), b); });
        for (int k = 1; k <= 3; ++k) {
            int j = sorted[k];
            if (std::find(d.links.begin(), d.links.end(), j) == d.links.end()) {
                d.links.push_back(j);
                districts[j].links.push_back(i);
            }
        }
    }
    for (int i = 0; i < 8 + config.density * N; ++i) {
        Person p{};
        constexpr int bases[] = {24, HQ, 0, 0, 0, 1, 1, 7};
        constexpr int office[] = {0, 1, 2, 2, 3, 3, 4, 5};
        int h = i < 8 ? bases[i] : (i - 8) / config.density;
        int k = i < 8 ? -1 : (i - 8) % config.density;
        auto &d = districts[h];
        p.home = p.district = p.previous = h;
        p.work = random(5) == 0 ? d.links[random(int(d.links.size()))] : h;
        p.name = alias(i, c.seed);
        if (k == -1)
            p.roleId = office[i];
        else if (k == 0)
            p.roleId = h < 10 ? 6 : 7;
        else if (k == 1 || k == 2)
            p.roleId = 8 + (k == 2);
        else if (k == 3)
            p.roleId = (h == 21 || h == 7 || h == 22 || h == 6) ? 10 : 22;
        else if (k < 6)
            p.roleId = 11;
        else
            p.roleId = 12 + random(10);
        int r = p.roleId;
        p.faction = (r == 0 || r == 2 || r == 3 || r == 8 || r == 9) ? 0
                    : r == 1 || r == 22                              ? 1
                    : r == 10                                        ? 4
                    : r == 11                                        ? 3
                                                                     : 2;
        p.unit = r == 8 || r == 9 || r == 10;
        if (p.unit || i < 8 || k == 0)
            p.work = h;
        p.drive = 15 + random(86);
        p.loyalty = pct(d.support + random(45) - 22 +
                        (p.faction == 0   ? -24
                         : p.faction == 1 ? 24
                         : p.faction == 4 ? 35
                                          : 0));
        if (i == 0)
            p.loyalty = 0;
        if (i == 1)
            p.loyalty = 100;
        p.initial = p.loyalty;
        p.opinion = d.support;
        p.need = 100 - d.supply;
        p.fear = d.tension / 2;
        p.known = i < 2 ? 5 : random(6) * d.intel / 100;
        ++d.population;
        people.push_back(p);
    }
    V populationVote{};
    for (auto &p : people)
        populationVote[p.district] += p.loyalty;
    for (int i = 0; i < N; ++i)
        districts[i].support = populationVote[i] / districts[i].population;
    // Gli interventi iniziali non consumano numeri casuali. I rami A e B
    // condividono persone e calendario, anche con indicatori locali diversi.
    for (int i = 0; i < N; ++i) {
        auto &m = config.local[i];
        if (!m.modified())
            continue;
        auto &d = districts[i];
        int delta = m.services >= 0 ? (d.services - pct(m.services)) / 2 : 0;
        if (m.services >= 0)
            d.services = pct(m.services);
        if (m.supply >= 0)
            d.supply = pct(m.supply);
        if (m.rumors >= 0)
            d.rumors = pct(m.rumors);
        if (m.tension >= 0)
            d.tension = pct(m.tension);
        if (m.support >= 0) {
            // Redistribuzione saturata fino alla media richiesta, estremi inclusi.
            int shift = pct(m.support) - d.support;
            int missing = pct(m.support) * d.population;
            for (auto &p : people)
                if (p.district == i) {
                    p.loyalty = pct(p.loyalty + shift);
                    missing -= p.loyalty;
                }
            while (missing)
                for (auto &p : people)
                    if (p.district == i && missing) {
                        int adjusted = pct(p.loyalty + (missing > 0 ? 1 : -1));
                        missing -= adjusted - p.loyalty;
                        p.loyalty = adjusted;
                    }
            d.support = d.bias = pct(m.support);
        }
        for (unsigned id = 0; id < people.size(); ++id) {
            auto &p = people[id];
            if (p.district != i)
                continue;
            if (m.support >= 0) {
                p.initial = p.loyalty;
                p.opinion = d.support;
            }
            if (m.services >= 0 || m.supply >= 0)
                p.need = pct(100 - d.supply + delta);
            if (m.tension >= 0)
                p.fear = d.tension / 2;
            if (m.rumors >= 0)
                p.opinion = pct(p.opinion + (int(noise(c.seed, 1, id, 19) % 41) - 20) * d.rumors / 100);
        }
    }
    if (config.contacts)
        connectPeople(people, config.seed);
    if (config.households) {
        const auto ids = assignHouseholds(people, config.seed);
        for (size_t i = 0; i < people.size(); ++i)
            people[i].household = ids[i];
    }
    president = people[0].name;
    rival = people[1].name;
    for (unsigned i = 0; i < agents.size(); ++i) {
        auto &a = agents[i];
        a.name = alias(8 + config.density * N + int(i), c.seed);
        a.grade = i < 3 ? 0 : 1 + int((i - 3) / 9);
        a.district = i < 3 ? HQ : random(N);
        a.skill = 92 - 10 * a.grade - random(6);
        a.exposure = a.busy = a.statusId = 0;
        a.action = -1;
        a.target = a.district;
    }
    setEnglish(english);
    event(-1, 0, "Giunta al potere. Contesi i contratti petroliferi con Cina e Occidente.",
          "Junta in power. Oil contracts with China and the West are in dispute.");
    event(HQ, 0, "Il rivale chiede patti locali e un mandato per il Palazzo.",
          "The rival seeks local pacts and a mandate for the Palace.");
    history.push_back(stats());
    if (config.bulletin)
        issueBulletins();
}
Stats World::stats() const {
    Stats s{};
    s.day = day;
    s.budget = budget;
    s.legitimacy = legitimacy;
    s.transitions = transitions;
    for (auto &d : districts) {
        s.services += d.services;
        s.tension += d.tension;
        s.rumors += d.rumors;
        s.displaced += d.displaced;
        s.pacts += d.pact;
    }
    // Secondo indice, aggregazione per domicilio e impiego su 808 sedi sintetiche.
    constexpr V sites = {89, 112, 30, 13, 61, 25, 49, 74, 47, 63, 14, 32, 12,
                         17, 16,  12, 9,  11, 13, 14, 9,  20, 10, 24, 20, 12};
    V base{};
    for (int j = 1; j < N; ++j)
        base[j] = base[j - 1] + sites[j - 1];
    std::array<int, 808> count{}, score{};
    unsigned index = 0;
    for (auto &p : people) {
        s.support += p.loyalty;
        for (int j : {p.home, p.work}) {
            int slot = base[j] + int(noise(config.seed, 0, index++) % unsigned(sites[j]));
            ++count[slot];
            score[slot] += p.loyalty;
        }
    }
    int used = 0;
    for (unsigned i = 0; i < count.size(); ++i)
        if (count[i]) {
            s.bySite += score[i] / count[i];
            ++used;
        }
    s.bySite /= std::max(used, 1);
    s.trade = trade;
    s.trust = trust;
    s.civilian = oppositionRules;
    s.support /= int(people.size());
    s.tension /= N;
    s.services /= N;
    s.rumors /= N;
    return s;
}
District World::report(int i) const {
    if (i < 0 || i >= N)
        return {};
    return config.sandbox ? districts[i] : campaignReport(i);
}
Bulletin World::issue(int district) const {
    // La stessa formula della campagna, senza cambiare modalità.
    const auto d = campaignReport(district);
    return {day, d.intel, {d.support, d.tension, d.services, d.supply, d.damage, d.rumors}};
}
void World::issueBulletins() {
    // Una sola emissione alla chiusura del giorno 1 e poi ogni tre sere.
    if ((day - 1) % 3 == 0)
        for (int i = 0; i < N; ++i)
            bulletins[i] = issue(i);
}
bool World::validBulletins() const {
    if (day < 1 || day > 1000000)
        return !config.bulletin;
    const int issued = day - (day - 1) % 3;
    for (int i = 0; i < N; ++i) {
        const auto &b = bulletins[i];
        if (!config.bulletin) {
            if (b != Bulletin{})
                return false;
            continue;
        }
        if (b.day != issued || b.intel < 0 || b.intel > 100)
            return false;
        for (int value : b.estimates)
            if (value < 0 || value > 100)
                return false;
        // La fotografia locale di emissione esiste ancora soltanto oggi.
        if (issued == day && b != issue(i))
            return false;
    }
    return true;
}
District World::campaignReport(int i) const {
    District d = districts[i];
    auto estimate = [&](int v, int channel) {
        int error = (100 - d.intel) * (80 + d.rumors) / 650;
        return pct(v + int(noise(config.seed, day / 3, i, channel) % unsigned(2 * error + 1)) - error);
    };
    d.support = estimate(d.support, 1);
    d.tension = estimate(d.tension, 2);
    d.services = estimate(d.services, 3);
    d.supply = estimate(d.supply, 4);
    d.rumors = estimate(d.rumors, 5);
    d.damage = estimate(d.damage, 6);
    return d;
}
ReportBounds World::reportBounds(int district) const {
    ReportBounds result;
    if (district < 0 || district >= N)
        return result;
    const auto d = report(district);
    result.available = true;
    result.exact = config.sandbox;
    result.intel = d.intel;
    const std::array<int, 6> estimates{d.support, d.tension, d.services, d.supply, d.damage, d.rumors};
    auto error = [&](int rumors) { return (100 - d.intel) * (80 + rumors) / 650; };
    // Per ogni intensità ipotetica delle voci, il valore pubblicato deve
    // essere raggiungibile. Non si usa il tiro che ha prodotto il rapporto.
    int maximum = 0;
    if (!result.exact)
        for (int rumors = 0; rumors <= 100; ++rumors) {
            const int radius = error(rumors);
            if (std::abs(rumors - d.rumors) <= radius)
                maximum = std::max(maximum, radius);
        }
    for (size_t i = 0; i < estimates.size(); ++i) {
        // Solo i danni sono stimati dopo la sostituzione delle voci
        // nel rapporto. Anche in laboratorio la fascia è inclusiva.
        const int radius = (i == 4 && !result.exact) ? error(d.rumors) : maximum;
        const int value = estimates[i];
        result.bands[i] = {value, pct(value - radius), pct(value + radius)};
    }
    return result;
}
string World::objective() const {
    if (config.sandbox)
        return english ? "Sandbox. Observe or intervene without a deadline."
                       : "Laboratorio. Osserva o intervieni senza scadenza.";
    if (!outcome.empty())
        return outcome;
    if (oppositionRules)
        return (english ? "3 pacts, trust 45, legitimacy and services 35+. Days left "
                        : "3 patti, fiducia 45, legittimità e servizi 35+. Giorni rimasti ") +
               to_string(10 - stableDays);
    auto s = stats();
    return (english ? "Palace. Pacts " : "Palazzo. Patti ") + to_string(s.pacts) + "/6" +
           (english ? ", support " : ", consenso ") + to_string(s.support) + "/50%, " +
           (english ? "trust " : "fiducia ") + to_string(trust) + "/55.";
}
Offer World::offer(int agent, int action, int district) const {
    Offer o{};
    auto reject = [&](const char *it, const char *en) {
        o.reason = english ? en : it;
        return o;
    };
    if (agent < 0 || agent >= int(agents.size()) || action < 0 || action >= int(italian.size()) ||
        district < 0 || district >= N)
        return reject("Selezione non valida", "Invalid selection");
    auto &a = agents[agent];
    auto &m = italian[action];
    auto &d = districts[district];
    int mismatch = (agent % 3 != m.specialist && action != 0) ? 1 : 0;
    o.cost = m.cost;
    o.days = m.days + (distance(a.district, district) > 3500 * 3500) + mismatch + (d.curfew > 0);
    o.risk = clamp(m.risk + 8 * mismatch + (100 - a.skill) / 4 + (d.tension - 40) / 5 + (50 - d.intel) / 6 +
                       a.exposure / 4 + (config.repression - 50) / 6 + (d.curfew ? 8 : 0),
                   2, 85);
    if (a.busy)
        return reject("Agente impegnato", "Agent unavailable");
    if (budget < o.cost)
        return reject("Crediti insufficienti", "Insufficient funds");
    if (action == 1 && d.pact)
        return reject("Patto in vigore", "Pact already signed");
    if (action == 9 && district != HQ)
        return reject("Seleziona Nueva Laguana", "Select Nueva Laguana");
    if (action == 10) {
        if (oppositionRules)
            return reject("Rivale al governo", "Rival in office");
        if (district != 24)
            return reject("Seleziona Estanchias Goucho", "Select Estanchias Goucho");
        if (a.grade)
            return reject("Serve uno specialista", "Specialist required");
        auto s = stats();
        if (s.pacts < 6 || s.support < 50 || trust < 55)
            return reject("Servono 6 patti, 50% e fiducia 55", "Needs 6 pacts, 50% and 55 trust");
    }
    if (action >= 12) {
        if (district != 0)
            return reject("Seleziona Santa Helena", "Select Santa Helena");
        if (treaty)
            return reject("Contratto in vigore", "Contract active");
        for (auto &peer : agents)
            if (peer.action >= 12)
                return reject("Trattative in corso", "Talks in progress");
    }
    if (action == 11 && d.supply < 15)
        return reject("Servono scorte locali 15", "Needs 15 local supplies");
    for (auto &peer : agents)
        if (peer.action == action && peer.target == district)
            return reject("Ordine già in corso", "Already assigned here");
    o.allowed = true;
    return o;
}
bool World::order(int agent, int action, int district) {
    auto o = offer(agent, action, district);
    if (!o.allowed)
        return false;
    auto &a = agents[agent];
    a.action = action;
    a.target = district;
    a.busy = o.days;
    status(a, 1, english);
    budget -= o.cost;
    // La riga di oggi rimane aperta fino al passaggio al giorno successivo.
    history.back().budget = budget;
    pending.push_back({day + o.days, district, action, o.risk});
    event(district, 0, a.name + " / " + italian[action].name + " - giorno " + to_string(day + o.days),
          a.name + " / " + british[action].name + " - day " + to_string(day + o.days));
    return true;
}
void World::missions() {
    for (auto &a : agents) {
        if (a.action == -1) {
            a.exposure = std::max(0, a.exposure - 2);
            if (a.busy && !--a.busy) {
                status(a, 0, english);
                event(a.district, 0, a.name + " torna disponibile.", a.name + " returns to duty.");
            }
            continue;
        }
        if (--a.busy)
            continue;
        int i = a.district = a.target, m = a.action;
        auto &d = districts[i];
        auto task = std::find_if(pending.begin(), pending.end(),
                                 [&](auto e) { return e.action == m && e.district == i && e.due == day; });
        int risk = task == pending.end() ? 20 : task->strength;
        if (task != pending.end())
            pending.erase(task);
        a.action = -1;
        a.exposure = pct(a.exposure + 4 + risk / 3);
        if (random(100) < risk) {
            int state = a.exposure > 65 ? 3 : random(2) ? 2 : 4;
            status(a, state, english);
            a.busy = state == 3 ? 14 : state == 2 ? 7 : 3;
            d.tension = pct(d.tension + 6);
            d.intel = pct(d.intel - 8);
            if (m == 7 || m == 10 || m == 1)
                trust = pct(trust - 4);
            event(i, 2, "Missione fallita - " + italian[m].name + ". " + a.name + " / " + states[state].it,
                  british[m].name + " failed. " + a.name + " / " + states[state].en);
            continue;
        }
        status(a, 0, english);
        int power = 7 + a.skill / 15;
        string it, en;
        switch (m) {
        case 0:
            d.intel = 100;
            for (auto &p : people)
                if (p.district == i)
                    p.known = std::min(5, p.known + 3);
            it = "Fonti acquisite. Stime aggiornate.";
            en = "Sources acquired. Estimates updated.";
            break;
        case 1:
            d.pact = 1;
            trust = pct(trust + 4);
            d.bias = pct(d.bias + 8);
            it = "Patto firmato. Cresce la fiducia del rivale.";
            en = "Pact signed. The rival gains trust.";
            break;
        case 2:
            d.bias = pct(d.bias + power + 4);
            d.tension = pct(d.tension + 6);
            for (int j : d.links)
                districts[j].bias = pct(districts[j].bias + 4);
            it = "Dibattito alla radio. Il dissenso si diffonde.";
            en = "Radio debate. Dissent spreads.";
            break;
        case 3:
            d.aid = 9;
            d.supply = pct(d.supply + power * 2);
            it = "Medicinali distribuiti. Ospedali assistiti per 9 giorni.";
            en = "Medicines delivered. Hospitals covered for 9 days.";
            break;
        case 4:
            d.rumors = pct(d.rumors - power * 3);
            d.intel = pct(d.intel + 25);
            it = "Smentite le voci. Fonti aggiornate.";
            en = "Rumours debunked. Sources updated.";
            break;
        case 5:
            d.curfew = d.strike = 0;
            d.tension = pct(d.tension - 2 * power);
            trust = pct(trust - 1);
            it = "Mediazione riuscita. Si torna al lavoro.";
            en = "Mediation succeeded. Work resumes.";
            break;
        case 6:
            d.strike = 7;
            d.bias = pct(d.bias + (oppositionRules ? -1 : 1) * power);
            it = "Sciopero generale. Consegne a rischio.";
            en = "General strike. Deliveries at risk.";
            break;
        case 7:
            d.bias = pct(d.bias + power * 2);
            d.rumors = pct(d.rumors + 28);
            pending.push_back({day + 5 + random(6), i, -1, power});
            it = "Voci in circolazione. Rischio di smentita.";
            en = "Rumours spreading. Risk of exposure.";
            break;
        case 8:
            d.guard = 12;
            d.tension = pct(d.tension + (d.support < 45 ? 8 : -10));
            it = "Presidio attivo per 12 giorni.";
            en = "Protection in place for 12 days.";
            break;
        case 9:
            trust = pct(trust + power);
            it = "Il rivale conferma la collaborazione.";
            en = "The rival renews cooperation.";
            break;
        case 10:
            if (!oppositionRules && stats().pacts >= 6 && stats().support >= 50 && trust >= 55) {
                mandate = day;
                it = "Il rivale entra nel Palazzo.";
                en = "The rival enters the Palace.";
            } else {
                event(i, 2, "Manca il mandato. Transizione annullata.",
                      "Mandate lost. Transition cancelled.");
                continue;
            }
            break;
        case 12:
        case 13: {
            bool china = m == 12;
            int side = china ? 1 : -1;
            if (trade * side < 0) {
                legitimacy = pct(legitimacy - 8);
                event(i, 2, "Cambio di partner. La fiducia nelle istituzioni scende.",
                      "Trade partner changed. Public confidence falls.");
            }
            trade = side * clamp(side * trade + 35, 35, 100);
            treaty = 20;
            budget = std::min(999999, budget + (china ? 30 : 20));
            for (auto &t : districts) {
                t.bias = pct(t.bias - (china ? 4 : -5));
                t.rumors = pct(t.rumors + (china ? 4 : -6));
            }
            it = china ? "Credito cinese. Più scorte e sostegno alla giunta."
                       : "Intesa occidentale. L'opposizione ottiene spazio nei media.";
            en = china ? "Chinese credit. More supplies and junta support."
                       : "Western deal. The opposition gains media access.";
            break;
        }
        case 11:
            if (d.supply < 15) {
                event(i, 2, "Scorte esaurite. Cantiere sospeso.", "Out of supplies. Repairs on hold.");
                continue;
            }
            d.supply -= 15;
            d.damage = pct(d.damage - power * 3);
            d.services = pct(d.services + power * 2);
            it = "Ripristinati impianti e servizi.";
            en = "Facilities and services restored.";
            break;
        }
        event(i, 1, it, en);
    }
    for (auto &e : pending)
        if (e.action == -1 && e.due == day) {
            auto &d = districts[e.district];
            bool exposed = random(100) < clamp(35 + d.rumors - d.intel / 2, 15, 95);
            d.bias = pct(d.bias - (exposed ? 3 : 1) * e.strength);
            if (exposed) {
                trust = pct(trust - 7);
                d.tension = pct(d.tension + 10);
                d.pact = 0;
                d.reviewDays = 0; // la smentita ha effetto immediato
                event(e.district, 2, "Smentita pubblica. Il rivale perde fiducia, salta il patto.",
                      "Public rebuttal. Trust falls and the pact collapses.");
            } else
                event(e.district, 0, "Si attenua la voce.", "The rumour fades.");
        }
    std::erase_if(pending, [&](auto &e) { return e.due <= day; });
}
void World::society(int subject, UnitForecast *forecast, CivilForecast *civil, CouncilOutlook *council) {
    // I trasporti e le voci usano solo le condizioni della sera precedente.
    V oldSupply{}, oldRumor{}, oldSupport{}, oldTension{};
    V students{}, loyalty{}, candidate{};
    candidate.fill(-1);
    std::array<WorkSummary, N> work{};
    for (int i = 0; i < N; ++i) {
        auto &d = districts[i];
        oldSupply[i] = d.supply;
        oldRumor[i] = d.rumors;
        oldSupport[i] = d.support;
        oldTension[i] = d.tension;
    }
    // Statica per l'intero passo: anche le unità valutate per ultime
    // vedono la distribuzione esistente prima del primo spostamento.
    std::array<V, 2> presence{};
    if (config.coordination)
        for (const auto &p : people)
            if (p.roleId == 8 || p.roleId == 9)
                ++presence[p.roleId - 8][p.district];
    for (int id = 0; id < int(people.size()); ++id) {
        auto &p = people[id];
        const int yesterday = p.previous;
        int i = p.previous = p.district;
        auto &here = districts[i];
        unsigned draw = noise(config.seed, day, id, 33);
        int roll = int(draw % 100), best = i, r = p.roleId;
        // I valori osservati precedono la scelta e gli aggiornamenti di fine
        // giornata. Le missioni in scadenza sono già state applicate.
        auto *plan = id == subject ? civil : nullptr;
        if (plan) {
            const auto &home = districts[p.home];
            plan->available = true;
            plan->day = day;
            plan->origin = i;
            plan->need = p.need;
            plan->fear = p.fear;
            plan->roll = roll;
            plan->drive = p.drive;
            plan->damage = here.damage;
            plan->displacedDays = p.displacedDays;
            plan->curfew = here.curfew > 0;
            plan->strike = here.strike > 0;
            plan->homeTension = home.tension;
            plan->homeSupply = home.supply;
            plan->homeServices = home.services;
        }
        if (id <= 1) {
            p.district = (int(oppositionRules) == id) ? (day % 2 ? 0 : 24) : HQ;
            act(p, p.district == HQ ? 14 : day % 2 ? 11 : 12, english);
        } else if (p.unit || r == 3) {
            // Le pattuglie hanno una vista locale. Le forze ribelli cercano anche
            // centri amici e scorte, quelle di Stato preferiscono focolai di crisi.
            // Le missioni sono già state risolte. Ogni centro ha la propria
            // eccezione di emergenza, compreso quello di partenza.
            UnitForecast *trace = id == subject ? forecast : nullptr;
            const bool coordinated = config.coordination && (r == 8 || r == 9);
            if (trace)
                trace->coordinated = coordinated;
            auto utility = [&](int j) {
                const auto &d = districts[j];
                int localReport = (j == p.home || j == p.work) ? p.influence / 2 : 0;
                if (r == 10)
                    return d.support + d.supply / 2 - d.curfew * 5 + d.aid * 4 - d.guard + localReport;
                int score = d.tension + 2 * d.strike + (d.curfew ? 15 : 0) + d.damage / 3 -
                            4 * d.guard + localReport;
                if (coordinated) {
                    const int peers = presence[r - 8][j] - int(j == i);
                    const bool backtrack = yesterday != i && j == yesterday;
                    const bool emergency = d.tension >= 85 || d.services <= 25;
                    if (!emergency)
                        score -= 4 * std::min(peers, 3) + (backtrack ? 8 : 0);
                    if (trace) {
                        // La vista distingue un'esenzione da un'assenza di colleghi.
                        trace->peers.push_back(peers);
                        trace->backtrack.push_back(backtrack);
                        trace->emergency.push_back(emergency);
                    }
                }
                return score;
            };
            int bestScore = utility(i);
            if (trace) {
                trace->places.push_back(i);
                trace->scores.push_back(bestScore);
            }
            for (int j : here.links) {
                const int score = utility(j);
                if (trace) {
                    trace->places.push_back(j);
                    trace->scores.push_back(score);
                }
                // Il margine vale sul migliore provvisorio, nell'ordine dei collegamenti.
                if (score > bestScore + 5) {
                    best = j;
                    bestScore = score;
                }
            }
            int reason = 2;
            if (roll < p.drive) {
                p.district = best;
                reason = 0;
            } else if (roll > 90) {
                p.district = p.home;
                reason = 1;
            }
            if (trace) {
                trace->available = true;
                trace->day = day;
                trace->origin = i;
                trace->preferred = best;
                trace->destination = p.district;
                trace->roll = roll;
                trace->drive = p.drive;
                trace->reason = reason;
            }
            act(p, p.district == i ? 5 : 6, english);
        } else if (p.displacedDays) {
            auto &home = districts[p.home];
            bool returnAid = p.displacedDays > 6 && home.aid > 0 && home.services >= 25;
            const int bias = p.returnBias + (config.households == 2 ? p.householdBias : 0);
            const bool ordinary = home.tension < 55 && home.supply > 30 && home.services > 35;
            const bool regularReturn = ordinary && roll < 25 + bias;
            if (plan) {
                plan->returnAid = returnAid;
                plan->bias = bias;
            }
            if (regularReturn || (returnAid && roll < 38 + bias)) {
                if (plan)
                    plan->reason = regularReturn ? 0 : 1;
                p.district = p.home;
                // Registro passivo. Il giorno del rientro è già trascorso a casa.
                if (config.contacts && !p.evacuations.empty())
                    p.evacuations.back().returned = day;
                p.displacedDays = 0;
                act(p, 10, english);
            } else {
                if (plan)
                    plan->reason = ordinary || returnAid ? 3 : 2;
                ++p.displacedDays;
                act(p, 15, english);
            }
        } else if ((p.need + p.fear > 110 || here.damage > 55) && roll < p.drive / 5) {
            auto utility = [&](int j) {
                auto &d = districts[j];
                return d.services + d.supply - d.tension - d.displaced * 2;
            };
            for (int j : here.links)
                if (j != p.home && districts[j].displaced < config.density / 3 &&
                    utility(j) > utility(best) + 8)
                    best = j;
            if (plan)
                plan->reason = best != i ? 4 : 5;
            if (best != i) {
                p.district = best;
                p.displacedDays = 1;
                if (config.contacts) {
                    if (p.evacuations.size() == 4) {
                        p.evacuations.erase(p.evacuations.begin());
                        p.earlierEvacuations = true;
                    }
                    // Può partire anche dal lavoro o da un centro visitato.
                    p.evacuations.push_back({day, i, best, 0});
                }
                act(p, 9, english);
            } else
                act(p, 3, english);
        } else if (r == 2 || r == 5 || r == 22) {
            if (plan)
                plan->reason = 6;
            p.district = roll < 65 ? p.home : here.links[(draw >> 16) % here.links.size()];
            act(p, 13, english);
        } else if (here.curfew && r != 17) {
            if (plan)
                plan->reason = 7;
            p.district = p.home;
            act(p, 0, english);
        } else if ((r == 15 || r == 14 || r == 4 || r == 19) && here.strike) {
            if (plan)
                plan->reason = 8;
            act(p, 8, english);
        } else if (p.need > 68 && roll < 55) {
            if (plan)
                plan->reason = 9;
            act(p, 3, english);
        } else {
            // Le tre fasi di una giornata sono aggregate in uno spostamento e un'attività.
            // La preferenza per casa o lavoro non si deduce dalla meta finale:
            // per molte persone casa e lavoro ricadono nello stesso distretto.
            const int routine = day % 7 == 0 ? 10 : roll < 16 ? 11 : 12;
            if (plan)
                plan->reason = routine;
            p.district = routine == 12 ? p.work : p.home;
            int job = r == 4    ? 16
                      : r == 11 ? 7
                      : r == 12 ? 18
                      : r == 17 ? 17
                      : r == 15 ? 1
                      : r == 14 ? 2
                                : 19;
            act(p, p.district != p.home ? 2 : day % 7 == 0 ? 0 : job, english);
            if (config.shifts && routine == 12)
                offerShift(*this, candidate, id);
        }
    }
    if (config.shifts)
        assignShifts(*this, candidate);
    // Lavoro, bisogni e opinione seguono la destinazione effettiva.
    for (int id = 0; id < int(people.size()); ++id) {
        auto &p = people[id];
        const unsigned draw = noise(config.seed, day, id, 33);
        const int r = p.roleId;
        if (auto *plan = id == subject ? civil : nullptr) {
            if (config.shifts && p.shiftFrom >= 0)
                plan->reason = 13;
            plan->destination = p.district;
            plan->activity = p.activityId;
        }
        int j = p.district;
        auto &d = districts[j];
        countWork(work[j], p, id);
        students[j] += r == 11 && contributes(p);
        p.need = step(p.need, pct(100 - d.supply + (p.displacedDays ? 18 : 0) - 2 * d.aid), 7);
        p.fear = step(p.fear, pct(d.tension / 2 + d.damage / 2 + (d.curfew ? 20 : 0) + d.rumors / 7), 5);
        // Il ricordo di uno sfollamento o di un aiuto sopravvive alla causa.
        p.memory = clamp(p.memory + (p.displacedDays ? 2
                                     : d.curfew      ? 1
                                     : d.aid         ? -2
                                                     : -(day % 6 == 0) * ((p.memory > 0) - (p.memory < 0))),
                         -50, 50);
        int distortion = ((int((draw >> 8) % 41) - 20) * d.rumors) / 100;
        int local = (oldSupport[j] * 2 + oldSupport[p.home] + oldSupport[p.work]) / 4;
        p.opinion = step(p.opinion, pct(local + distortion + p.influence), 4);
        int grievance = (p.need - 38) / 4 + (p.fear - 25) / 5 + p.memory / 3 + (58 - legitimacy) / 4;
        int political =
            (d.bias - 39) * 2 / 3 + (d.pact ? 10 : 0) + (p.opinion - 45) / 4 + std::max(0, trust - 45) / 6;
        int target = p.initial + political + (oppositionRules ? -1 : 1) * grievance;
        if (p.faction == 0)
            target -= 4;
        if (p.faction == 3)
            target += d.rumors > 75 ? -6 : 5;
        if (id > 1)
            p.loyalty = step(p.loyalty, pct(target), 1 + p.drive / 40);
        loyalty[j] += p.loyalty;
        if (day % 10 == 0 && d.intel < 40 && id > 1)
            p.known = std::max(0, p.known - 1);
    }
    unsigned shock = noise(config.seed, day, 0, 101);
    int hit = day % 5 == 0 ? int(shock % N) : -1;
    for (int i = 0; i < N; ++i) {
        auto &d = districts[i];
        auto &localWork = work[i];
        workTerms(localWork);
        d.population = localWork.population;
        d.displaced = localWork.displaced;
        d.support = d.population ? loyalty[i] / d.population : d.support;
        auto nearby = [&](const V &values) {
            int sum = 0;
            for (int j : d.links)
                sum += values[j];
            return sum / int(d.links.size());
        };
        unsigned q = noise(config.seed, day, i, 51);
        int r = int(q % 100);
        int aid = d.aid ? 12 : 0, guard = d.guard ? 12 : 0;
        int base = 92 - config.crisis * 3 / 5 + (treaty ? (trade > 0 ? 12 : -4) : -std::abs(trade) / 12);
        int shipments = (nearby(oldSupply) - oldSupply[i]) / 6;
        int foodTarget = base + aid + localWork.foodTerm - d.damage / 2 - d.displaced / 3;
        d.supply = pct(step(d.supply, foodTarget, 2) + shipments - (d.strike ? 7 : 0) - (d.curfew ? 2 : 0) +
                       int((q >> 8) % 5) - 2);
        int healthTarget = (base + d.supply) / 2 + aid + localWork.healthTerm - d.damage / 2;
        d.services = pct(step(d.services, healthTarget, 2) - (d.strike ? 2 : 0) + int((q >> 16) % 3) - 1);
        int diffusion = (nearby(oldRumor) - d.rumors) / 7;
        d.rumors = pct(step(d.rumors, config.rumors + d.tension / 5 + localWork.rumorTerm, 2) +
                       diffusion + int((q >> 19) % 7) - 3);
        int risk = (100 - d.services) / 2 + (100 - d.supply) / 4 + d.rumors / 4 + config.repression / 5 +
                   d.damage / 3 + (d.strike ? 18 : 0) + d.displaced / 3 - guard - aid - 10;
        risk += (nearby(oldTension) - d.tension) / 4;
        risk += localWork.tensionTerm;
        d.tension = pct(step(d.tension, risk, 3) + int((q >> 23) % 7) - 3);
        if (d.strike)
            --d.strike;
        if (d.guard)
            --d.guard;
        if (d.aid)
            --d.aid;
        if (d.curfew)
            --d.curfew;
        if (i == hit) {
            switch ((shock >> 12) % 5) {
            case 0:
                d.damage = pct(d.damage + 22 - guard);
                d.supply = pct(d.supply - 18);
                event(i, 2, "Guasto al polo chimico. Consegne ridotte.",
                      "Chemical plant failure. Fewer deliveries.");
                break;
            case 1:
                d.supply = pct(d.supply + 24);
                d.services = pct(d.services + 12);
                d.damage = pct(d.damage - 12);
                event(i, 1, "Ricavi petroliferi reinvestiti in servizi.",
                      "Oil revenues reinvested in services.");
                break;
            case 2:
                d.rumors = pct(d.rumors + 24);
                d.tension = pct(d.tension + 18);
                event(i, 2, "Notizie discordanti sui contratti esteri.",
                      "Conflicting reports on foreign contracts.");
                break;
            case 3:
                d.bias = pct(d.bias + (oppositionRules ? 8 : -8));
                d.rumors = pct(d.rumors + 10);
                event(i, 0, "Il governo annuncia un accordo commerciale.",
                      "Government announces a trade deal.");
                break;
            default:
                d.strike = 4;
                d.tension = pct(d.tension + 10);
                event(i, 2, "Il sindacato contesta i salari. Sciopero di 4 giorni.",
                      "Union disputes wages. Four-day strike.");
            }
        }
        if (!d.curfew && d.tension > 64 && r < config.repression / 5) {
            d.curfew = 4;
            d.tension = pct(d.tension - 8);
            event(i, 2, "Tensione alta. Coprifuoco per 4 giorni.", "High tension. Four-day curfew.");
        } else if (!d.strike && d.tension > 52 && d.supply < 48 && r > 96) {
            d.strike = 3;
            d.tension = pct(d.tension + 6);
            if (i % 3 == day % 3)
                event(i, 2, "Scorte basse. I lavoratori scioperano.", "Low supplies. Workers on strike.");
        }
        if (d.tension > 69 && r < 8 && guard == 0)
            d.damage = pct(d.damage + 6);
        if (d.damage && d.supply > 42 && day % 4 == 0)
            --d.damage;
        if (d.services < 27 && day % 12 == (i % 12)) {
            d.aid = 7;
            d.curfew = d.strike = 0;
            d.supply = pct(d.supply + 32);
            d.services = pct(d.services + 14);
            d.damage = pct(d.damage - 24);
            d.tension = pct(d.tension - 16);
            if (i % 4 == 0)
                event(i, 1, "Ospedali in crisi. Scattano gli aiuti regionali.",
                      "Hospitals in crisis. Regional aid arrives.");
        }
        // Solo alla scadenza si torna a esaminare le due cause, dopo
        // gli aiuti locali. Nessun tiro aggiuntivo e nessun nuovo rinvio.
        const bool crisis = d.tension > 82 || d.support < 24;
        bool revoke = false;
        if (config.review && d.reviewDays) {
            if (--d.reviewDays == 0) {
                if (crisis)
                    revoke = true;
                else {
                    if (council)
                        ++council->upheld;
                    event(i, 1, "Riesame concluso. Il consiglio conferma il patto.",
                          "Review complete. The council upholds the pact.");
                }
            }
        } else if (d.pact && crisis && r < 9) {
            if (config.review) {
                d.reviewDays = 3;
                if (council)
                    ++council->opened;
                event(i, 1, "Crisi locale. Il patto resta in vigore per tre giorni prima del riesame.",
                      "Local crisis. The pact stays in force for three days before review.");
            } else
                revoke = true;
        }
        if (revoke) {
            d.pact = 0;
            if (council)
                ++council->revoked;
            trust = pct(trust - 2);
            if (config.review)
                event(i, 2, "Riesame concluso. Il consiglio revoca il patto.",
                      "Review complete. The council revokes the pact.");
            else
                event(i, 2, "Crisi locale. Il consiglio revoca il patto.",
                      "Local crisis. Council revokes the pact.");
        }
        if (students[i] && d.tension > 48 && r < 10)
            d.bias = pct(d.bias + (oppositionRules ? -1 : 1));
        if (day % 12 == 0)
            d.bias = step(d.bias, 39, 1);
        d.intel = std::max(i == HQ ? 60 : 8, d.intel - 1);
    }
}
void World::government(GovernmentOutlook *decision, CouncilOutlook *council) {
    if (treaty) {
        --treaty;
        if (!treaty) {
            bool shock = std::abs(trade) >= 60;
            if (shock) {
                for (auto &d : districts) {
                    d.supply = pct(d.supply - 18);
                    d.services = pct(d.services - 9);
                }
                legitimacy = pct(legitimacy - 11);
                event(0, 2, "Dipendenza estera. Contratto scaduto, tagli ai servizi.",
                      "Trade dependency. Contract expires, services cut.");
            } else
                event(0, 0, "Concessioni scadute. Il Parlamento riapre le trattative.",
                      "Concessions expire. Parliament reopens talks.");
        }
    } else if (day % 4 == 0)
        trade = step(trade, 0, 1);
    auto s = stats();
    int incumbent = oppositionRules ? s.support : 100 - s.support;
    if (day % 10 == 0) {
        int i = int(noise(config.seed, day, 0, 411) % N);
        auto &d = districts[i];
        // La verifica nazionale usa la fotografia precedente alla seduta.
        // I servizi locali includono già eventuali tagli del contratto scaduto.
        if (council) {
            council->day = day;
            council->district = i;
            council->pact = d.pact;
            council->support = d.support;
            council->services = d.services;
            council->tension = d.tension;
            council->decisionPacts = s.pacts;
            council->trustBefore = trust;
        }
        if (!d.pact && d.support >= 62 && d.services > 28 && d.tension < 72) {
            d.pact = 1;
            trust = pct(trust + 1);
            if (council)
                council->joined = true;
            event(i, 1, "Il consiglio aderisce spontaneamente alla coalizione.",
                  "Council joins coalition on its own initiative.");
        }
        if (council)
            council->trustAfter = trust;
    }
    int target = (incumbent + s.services + 100 - s.tension) / 3 - config.repression / 9;
    legitimacy = step(legitimacy, pct(target), 2);
    budget = std::min(999999, budget + 2 + (day % 7 == 0 ? 7 + trust / 10 : 0));
    if (day % 15 == 0 && s.pacts == 0)
        trust = pct(trust - 2);
    if (day % 14 == 0) {
        int shift = (oppositionRules ? 1 : -1) * (config.repression / 25 + 1);
        int targetDistrict = int(noise(config.seed, day, 0, 77) % N);
        auto &d = districts[targetDistrict];
        d.bias = pct(d.bias + shift);
        d.rumors = pct(d.rumors + 6);
        event(targetDistrict, 0, "Bollettino governativo. Aumenta la pressione sui media.",
              "Government bulletin. Media pressure rises.");
    }
    crisisDays = (legitimacy < 33 || incumbent < 36) ? crisisDays + 1 : 0;
    bool election = day % 30 == 0 && incumbent < 45 && s.pacts >= 8 && trust >= 60;
    bool revolt = crisisDays >= 8 && day - mandate > 30 &&
                  (oppositionRules || s.support >= 57 || (s.pacts >= 3 && trust >= 45));
    const bool palace = mandate == day;
    if (decision) {
        // La decisione usa i patti fotografati da stats() prima di un'eventuale
        // adesione spontanea, ma la fiducia aggiornata fino a questo istante.
        decision->available = true;
        decision->day = day;
        decision->civilian = oppositionRules;
        decision->support = s.support;
        decision->incumbent = incumbent;
        decision->legitimacy = legitimacy;
        decision->crisisDays = crisisDays;
        decision->pacts = s.pacts;
        decision->trust = trust;
        decision->cooldown = std::max(0, 31 - (day - mandate));
        decision->palace = palace;
        decision->election = election;
        decision->revolt = revolt;
        decision->reason = palace ? 1 : election ? 2 : revolt ? 3 : 0;
    }
    if (palace || revolt || election) {
        mandate = day;
        oppositionRules = !oppositionRules;
        ++transitions;
        stableDays = crisisDays = 0;
        legitimacy = 58;
        std::swap(president, rival);
        if (oppositionRules) {
            event(24, 1,
                  palace     ? "Palazzo ceduto. Il rivale assume il governo."
                  : election ? "Elezioni anticipate. Vince il rivale."
                             : "Crolla il governo. Il rivale prende il potere.",
                  palace     ? "Palace transferred. Rival forms government."
                  : election ? "Early election. The rival wins."
                             : "Government falls. Rival takes power.");
        } else {
            trust = pct(trust - 14);
            event(24, 2, "Cade il governo civile. Torna la giunta.",
                  "Civilian government falls. Junta returns.");
        }
        for (int id = 0; id < 2; ++id) {
            auto &p = people[id];
            p.roleId = id == int(oppositionRules) ? 0 : 1;
            p.role = roles[p.roleId](english);
        }
    } else if (oppositionRules) {
        if (legitimacy >= 35 && s.services >= 35 && trust >= 45 && s.pacts >= 3)
            ++stableDays;
        else
            stableDays = 0;
    }
    if (!config.sandbox && outcome.empty() && (stableDays >= 10 || day >= config.deadline)) {
        bool won = stableDays >= 10;
        string it =
            won ? "Mandato riuscito. Governo civile insediato." : "Mandato scaduto. Transizione incompleta.";
        string en = won ? "Mandate achieved. Civilian government installed."
                        : "Mandate expired. Transition incomplete.";
        event(-1, won ? 1 : 2, it, en);
        outcome = english ? en : it;
        otherOutcome = english ? it : en;
    }
}
void World::advanceDay(int subject, UnitForecast *forecast, CivilForecast *civil,
                       GovernmentOutlook *decision, CouncilOutlook *council) {
    ++day;
    if (config.contacts)
        listen(*this);
    if (config.households) {
        const auto signals = householdSignals(people, false);
        for (size_t i = 0; i < people.size(); ++i)
            people[i].householdBias = signals[i];
    }
    // Più missioni nello stesso centro e nella stessa fase possono
    // annullarsi. Confrontare lo stato di ciascun patto ai due estremi.
    V prior;
    if (council)
        for (int i = 0; i < N; ++i)
            prior[i] = districts[i].pact;
    missions();
    if (council)
        for (int i = 0; i < N; ++i) {
            council->missionGains += districts[i].pact > prior[i];
            council->missionLosses += districts[i].pact < prior[i];
        }
    society(subject, forecast, civil, council);
    if (config.hosting)
        hosting(*this);
    if (config.mutual)
        mutualAid(*this);
    government(decision, council);
    history.push_back(stats());
    if (config.bulletin)
        issueBulletins();
    if (history.size() > 7300)
        history.erase(history.begin(), history.begin() + 365);
}
void World::advance(int days) {
    while (days-- > 0 && day < 1000000)
        advanceDay();
}
LoadOutlook World::loadOutlook(int district) const {
    LoadOutlook result;
    if (!config.sandbox || !config.hostLoad || day < 1 || day >= 1000000 || district < 0 || district >= N)
        return result;
    result.available = true;
    result.days = std::min(7, 1000000 - day);

    // L'offerta appartiene al domicilio del nucleo, anche se il capofila è
    // altrove. La domanda cambia ogni sera con le persone presenti sul posto.
    auto snapshot = [district](const World &world) {
        LoadDay row;
        for (int id = 0; id < int(world.people.size()); ++id) {
            const auto &p = world.people[id];
            if (p.home == district && p.household == id) {
                ++row.households;
                row.load += p.hostLoad;
                row.active += p.hostChoice == 1;
                row.blocked += p.hostChoice == 2;
                row.free += p.hostChoice == 3;
            }
            if (p.district == district && p.displacedDays > 0) {
                ++row.displaced;
                row.unmet += p.hostDelta >= 0;
                row.need += p.need;
            }
        }
        return row;
    };
    const auto today = snapshot(*this);
    for (size_t i = 0; i < result.branches.size(); ++i) {
        auto &branch = result.branches[i];
        World trial = *this;
        if (i) {
            constexpr int specialist = 2, relief = 3;
            const auto quote = trial.offer(specialist, relief, district);
            branch.cost = quote.cost;
            if (!quote.allowed || !trial.order(specialist, relief, district))
                continue;
        }
        // Le due copie mantengono gli impegni presi. La disponibilità del
        // secondo ramo riguarda l'invio, anche se la missione fallirà.
        branch.available = true;
        branch.days[0] = today;
        for (int j = 1; j <= result.days; ++j) {
            trial.advance();
            branch.days[j] = snapshot(trial);
        }
    }
    return result;
}
HostingOutlook World::hostingOutlook(int district) const {
    HostingOutlook result;
    if (!config.sandbox || !config.hosting || day < 1 || day >= 1000000 || district < 0 || district >= N)
        return result;
    result.available = true;
    result.days = std::min(7, 1000000 - day);

    // L'identità dei membri resta fissa nelle due copie, anche se qualcuno
    // cambia centro, rientra o comincia un nuovo episodio di sfollamento.
    std::vector<size_t> ids;
    for (size_t id = 0; id < people.size(); ++id)
        if (people[id].district == district && people[id].displacedDays > 0)
            ids.push_back(id);
    result.members = int(ids.size());
    if (ids.empty())
        return result;

    for (size_t i = 0; i < result.branches.size(); ++i) {
        auto &branch = result.branches[i];
        World trial = *this;
        if (i) {
            constexpr int specialist = 2, relief = 3;
            const auto quote = trial.offer(specialist, relief, district);
            branch.cost = quote.cost;
            if (!quote.allowed || !trial.order(specialist, relief, district))
                continue;
        }
        // Anche una missione fallita o ancora pendente rimane nel confronto.
        branch.available = true;
        // Il primo campione precede gli avanzamenti. Il riepilogo usa solo
        // le chiusure future, lette dalle stesse persone nello stesso passo.
        auto record = [](const Person &p) {
            return HostingDay{p.district, p.need, p.displacedDays > 0, p.hostDelta < 0};
        };
        branch.paths.resize(ids.size());
        for (size_t k = 0; k < ids.size(); ++k) {
            branch.paths[k].person = int(ids[k]);
            branch.paths[k].days[0] = record(people[ids[k]]);
        }
        std::vector<bool> returned(ids.size());
        for (int step = 0; step < result.days; ++step) {
            trial.advance();
            for (size_t k = 0; k < ids.size(); ++k) {
                const auto &p = trial.people[ids[k]];
                branch.paths[k].days[step + 1] = record(p);
                branch.needSum += p.need;
                branch.highNeedDays += p.need > 68;
                branch.hostedDays += p.hostDelta < 0;
                if (!p.displacedDays && !returned[k]) {
                    ++branch.returned;
                    returned[k] = true;
                }
            }
        }
        for (auto id : ids)
            branch.finalDisplaced += trial.people[id].displacedDays > 0;
    }
    return result;
}
ResponseOutlook World::responseOutlook(int district) const {
    ResponseOutlook result;
    if (!config.sandbox || day < 1 || day >= 1000000 || district < 0 || district >= N)
        return result;
    result.available = true;
    result.days = std::min(7, 1000000 - day);
    for (size_t option = 0; option < result.branches.size(); ++option) {
        auto &branch = result.branches[option];
        // Anche il riferimento esegue le missioni pendenti. Ogni copia
        // conserva gli stessi impegni e lo stato del generatore casuale.
        World trial = *this;
        if (option) {
            const int agent = option == 1 ? 0 : 2;
            const int action = option == 1 ? 5 : 3;
            const auto quote = trial.offer(agent, action, district);
            branch.cost = quote.cost;
            if (!quote.allowed || !trial.order(agent, action, district))
                continue;
        }
        // La missione può fallire o restare in corso alla fine della finestra.
        // Tensione cumulata solo sulle chiusure successive a oggi.
        branch.available = true;
        auto &flow = result.flows[option];
        // Indici delle persone stabili. Un rifugio pari a −1 significa che
        // alla chiusura la persona non era sfollata in alcun distretto.
        auto shelter = [](const Person &p) { return p.displacedDays > 0 ? p.district : -1; };
        struct Visit {
            int previous;
            bool seen;
        };
        std::vector<Visit> visits;
        visits.reserve(trial.people.size());
        for (const auto &p : trial.people) {
            const int start = shelter(p);
            visits.push_back({start, start == district});
            flow.initial += start == district;
        }
        flow.unique = flow.initial;
        for (int step = 0; step < result.days; ++step) {
            trial.advance();
            branch.tensionSum += trial.districts[district].tension;
            for (size_t id = 0; id < visits.size(); ++id) {
                auto &visit = visits[id];
                const int now = shelter(trial.people[id]);
                if (now == visit.previous)
                    continue;
                if (now == district) {
                    if (visit.previous < 0)
                        ++flow.arrivals;
                    else
                        ++flow.transfersIn;
                    // Un nuovo episodio della stessa persona conta un ingresso.
                    // La persona resta una sola anche dopo più rientri.
                    if (!visit.seen) {
                        ++flow.unique;
                        visit.seen = true;
                    }
                } else if (visit.previous == district) {
                    if (now < 0)
                        ++flow.returns;
                    else
                        ++flow.transfersOut;
                }
                visit.previous = now;
            }
        }
        branch.services = trial.districts[district].services;
        branch.displaced = trial.districts[district].displaced;
        branch.trust = trial.trust;
        branch.transitions = trial.transitions - transitions;
    }
    return result;
}
std::vector<Handover> World::handovers() const {
    std::vector<Handover> result;
    if (!config.sandbox || day <= 1 || history.size() < 2)
        return result;

    // La cronologia si conserva in ordine di giorno. Non riordinare una
    // sequenza incoerente e non scegliere fra due chiusure della stessa data.
    if (!std::is_sorted(history.begin(), history.end(),
                        [](const Stats &a, const Stats &b) { return a.day < b.day; }))
        return result;
    auto uniqueDay = [&](size_t i) {
        return (!i || history[i - 1].day != history[i].day) &&
               (i + 1 == history.size() || history[i + 1].day != history[i].day);
    };
    // I due cursori arretrano soltanto. Anche con lacune e passaggi
    // ravvicinati ogni finestra scorre al massimo una volta l'intera serie.
    size_t week = history.size(), month = history.size();
    auto later = [&](size_t &end, int start, int offset) -> Stats {
        if (day - start < offset)
            return {};
        const int date = start + offset;
        while (end && history[end - 1].day > date)
            --end;
        if (end && history[end - 1].day == date && uniqueDay(end - 1))
            return history[end - 1];
        return {};
    };
    for (size_t i = history.size() - 1; i > 0; --i) {
        const auto &now = history[i];
        const auto &prior = history[i - 1];
        if (now.day > day || now.day <= 1 || prior.day != now.day - 1 ||
            !uniqueDay(i) || !uniqueDay(i - 1) ||
            prior.transitions < 0 || now.transitions <= 0 || prior.transitions != now.transitions - 1 ||
            (prior.civilian != 0 && prior.civilian != 1) || now.civilian != 1 - prior.civilian)
            continue;
        result.push_back({{prior, now, later(week, now.day, 7), later(month, now.day, 30)}});
    }
    return result;
}
ReviewOutlook World::reviewOutlook() const {
    ReviewOutlook result;
    if (!config.sandbox || !config.review || day < 1 || day >= 1000000)
        return result;
    // Un rinvio già aperto è un impegno precedente. Togliere l'opzione
    // durante l'attesa cambierebbe la storia di quel patto.
    for (const auto &d : districts)
        if (d.reviewDays)
            return result;
    result.available = true;
    result.days = std::min(10, 1000000 - day);
    for (int i = 0; i < 2; ++i) {
        World trial = *this;
        trial.config.review = i == 1;
        auto &branch = result.branches[i];
        CouncilOutlook events;
        for (int j = 0; j < result.days; ++j) {
            // Riutilizzare i contatori locali. La perdita di un patto nella
            // fase missioni non è una revoca decisa dal consiglio.
            trial.advanceDay(-1, nullptr, nullptr, nullptr, &events);
            const auto &s = trial.history.back();
            branch.pactDays += s.pacts;
            branch.civilianDays += s.civilian;
            branch.pending = 0;
            for (const auto &d : trial.districts)
                branch.pending += d.reviewDays > 0;
            branch.waitingDays += branch.pending; // già compresi in pactDays
        }
        branch.opened = events.opened;
        branch.upheld = events.upheld;
        branch.revoked = events.revoked;
        branch.pacts = trial.history.back().pacts;
        branch.trust = trial.trust;
        branch.transitions = trial.transitions - transitions;
    }
    return result;
}
CouncilOutlook World::councilOutlook() const {
    CouncilOutlook result;
    if (!config.sandbox || day < 1 || day >= 1000000)
        return result;
    World trial = *this;
    result.initialPacts = stats().pacts;
    // Anche partendo da un giorno di seduta si attende la successiva.
    // Nessun ordine aggiunto. I contatori comprendono l'intero intervallo.
    const int next = day + 10 - day % 10;
    while (trial.day < next)
        trial.advanceDay(-1, nullptr, nullptr, nullptr, &result);
    result.finalPacts = trial.history.back().pacts;
    if (config.review)
        for (const auto &d : trial.districts)
            result.pending += d.reviewDays > 0;
    result.available = true;
    return result;
}
GovernmentOutlook World::governmentOutlook() const {
    GovernmentOutlook result;
    if (!config.sandbox || day < 1 || day >= 1000000)
        return result;
    // Un passo completo sulla copia include missioni pendenti, attività
    // locali e scadenze commerciali. Il mondo consultato rimane intatto.
    World branch = *this;
    branch.advanceDay(-1, nullptr, nullptr, &result);
    result.afterCivilian = branch.oppositionRules;
    result.afterLegitimacy = branch.legitimacy;
    return result;
}
ReportTrace World::traceReport(int id, int k) const {
    ReportTrace result;
    if (!config.sandbox || !config.contacts || !config.provenance || day < 1 || day > 1000000 ||
        id < 0 || id >= int(people.size()) || k < 0 || k >= 2)
        return result;
    const auto &self = people[id];
    const auto &link = self.contacts[k];
    if (link.person < 0 || link.person >= int(people.size()) || link.person == id ||
        link.lastDay < 0 || link.lastDay == 1 || link.lastDay > day)
        return result;
    const auto &source = people[link.person];
    auto known = [](int place) { return place >= 0 && place < N; };
    if (!known(self.district) || !known(source.district) ||
        (link.lastDay && (!known(link.origin) || !known(link.recipient))))
        return result;
    result.available = true;
    result.sourceNow = source.district;
    result.recipientNow = self.district;
    if (link.lastDay) {
        // La percezione precede la ricezione di un giorno. Le posizioni
        // storiche restano quelle registrate, anche a rapporto scaduto.
        result.observed = link.lastDay - 1;
        result.received = link.lastDay;
        result.age = day - link.lastDay;
        result.remaining = std::max(0, 3 - result.age);
        result.origin = link.origin;
        result.recipient = link.recipient;
    }
    return result;
}
ListeningForecast World::forecastListening(int id) const {
    ListeningForecast result;
    if (!config.sandbox || !config.contacts || day < 1 || day >= 1000000 ||
        id < 0 || id >= int(people.size()))
        return result;
    for (const auto &link : people[id].contacts)
        if (link.person < 0 || link.person >= int(people.size()))
            return result;

    // Ascolto apre la giornata, prima di ordini e spostamenti. La copia
    // si arresta qui senza interpretare l'opinione finale o il rientro.
    World branch = *this;
    ++branch.day;
    listen(branch, id, &result);
    const auto &p = branch.people[id];
    result.available = true;
    result.day = branch.day;
    result.contacts = p.contacts;
    result.influence = p.influence;
    result.returnBias = p.returnBias;
    return result;
}
CivilForecast World::forecastCivil(int id) const {
    CivilForecast result;
    if (!config.sandbox || day < 1 || day >= 1000000 || id <= 1 || id >= int(people.size()) ||
        people[id].unit || people[id].roleId == 3)
        return result;
    // Un passo ordinario sulla copia. L'osservatore registra il primo ramo
    // realmente eseguito senza replicare la logica della decisione.
    World branch = *this;
    branch.advanceDay(id, nullptr, &result);
    return result;
}
UnitForecast World::forecastUnit(int id) const {
    UnitForecast result;
    if (!config.sandbox || day >= 1000000 || id < 2 || id >= int(people.size()))
        return result;
    const auto &p = people[id];
    if (!p.unit && p.roleId != 3)
        return result;
    // Un passo ordinario, inclusi gli ordini in scadenza. La copia e
    // l'osservatore esistono soltanto durante questa chiamata.
    World branch = *this;
    branch.advanceDay(id, &result);
    return result;
}
WorkSummary World::workSummary(int district) const {
    WorkSummary result;
    if (!config.sandbox || day <= 1 || day > 1000000 || district < 0 || district >= N)
        return result;
    result.available = true;
    for (int id = 0; id < int(people.size()); ++id)
        if (people[id].district == district)
            countWork(result, people[id], id);
    workTerms(result);
    return result;
}
ShiftOutlook World::shiftOutlook(int id) const {
    ShiftOutlook result;
    if (!config.sandbox || !config.contacts || !config.shifts || day <= 1 || day >= 1000000 ||
        id <= 1 || id >= int(people.size()))
        return result;
    const auto &p = people[id];
    if (p.unit || (p.roleId != 13 && p.roleId != 17) || p.displacedDays || p.activityId != 4 ||
        p.shiftDay != day || p.shiftCount <= 0 || p.shiftFrom < 0 || p.shiftFrom >= N ||
        p.shiftFrom != p.work || p.district < 0 || p.district >= N || p.shiftFrom == p.district)
        return result;
    const auto &links = districts[p.district].links;
    if (std::find(links.begin(), links.end(), p.shiftFrom) == links.end())
        return result;

    // Il turno è già avvenuto. Le due sedi di oggi restano i riferimenti
    // anche se domani il professionista e gli sfollati si spostano altrove.
    result.available = true;
    result.days = std::min(7, 1000000 - day);
    const std::array<int, 2> places{p.shiftFrom, p.district};
    constexpr int specialist = 2, relief = 3;
    for (size_t option = 0; option < result.branches.size(); ++option) {
        auto &branch = result.branches[option];
        // Un nuovo mondo per ogni alternativa conserva impegni e crediti correnti.
        World trial = *this;
        if (option) {
            const int target = places[option - 1];
            const auto quote = trial.offer(specialist, relief, target);
            branch.cost = quote.cost;
            if (!quote.allowed || !trial.order(specialist, relief, target))
                continue;
        }
        branch.available = true;
        for (int step = 0; step < result.days; ++step) {
            trial.advance();
            for (size_t k = 0; k < places.size(); ++k) {
                auto &impact = branch.sites[k];
                const auto &d = trial.districts[places[k]];
                impact.services = d.services;
                // La soglia dei turni è 45. Si sommano giorni-persona con
                // servizi bassi, comprese le unità presenti tra i non sfollati.
                if (d.services < 45) {
                    ++impact.lowDays;
                    impact.displacedLow += d.displaced;
                    impact.othersLow += d.population - d.displaced;
                }
            }
        }
    }
    return result;
}
AidSummary World::aidSummary(int district) const {
    AidSummary result;
    if (!config.sandbox || !config.contacts || !config.mutual || day <= 1 || day > 1000000 ||
        district < 0 || district >= N)
        return result;
    result.available = true;
    for (int i = 2; i < int(people.size()); ++i) {
        const auto &p = people[i];
        if (p.district != district || !aidCivilian(*this, i))
            continue;
        result.highNeed += p.need > 68;
        if (p.aidBefore <= 68)
            continue;
        ++result.requests;
        result.displacedRequests += p.displacedDays > 0;
        if (p.aidDelta == -4)
            ++result.served;
        else if (canDonate(*this, p.contacts[0].person, district) ||
                 canDonate(*this, p.contacts[1].person, district))
            // Se la richiesta è rimasta scoperta tutti i donatori idonei
            // nell'istantanea erano già assegnati a richieste precedenti.
            ++result.contested;
        else
            ++result.noDonor;
    }
    return result;
}
AidOutlook World::aidOutlook(int district) const {
    AidOutlook result;
    if (!config.sandbox || !config.contacts || !config.mutual || day < 1 || day >= 1000000 ||
        district < 0 || district >= N)
        return result;
    result.available = true;
    result.days = std::min(7, 1000000 - day);
    constexpr int specialist = 2, relief = 3;
    const auto quote = offer(specialist, relief, district);
    result.cost = quote.cost;
    // Stesso calendario, stesso stato iniziale e ordini preesistenti nei due rami.
    auto count = [&](World &branch, int &unmet, int &high) {
        for (int step = 0; step < result.days; ++step) {
            branch.advance();
            const auto today = branch.aidSummary(district);
            unmet += today.noDonor + today.contested;
            high += today.highNeed;
        }
    };
    World base = *this;
    count(base, result.baseUnmet, result.baseHigh);
    if (quote.allowed) {
        World intervention = *this;
        result.canOrder = intervention.order(specialist, relief, district);
        if (result.canOrder)
            count(intervention, result.reliefUnmet, result.reliefHigh);
    }
    return result;
}
std::array<ServiceWindow, N> World::serviceOutlook() const {
    std::array<ServiceWindow, N> windows{};
    if (!config.sandbox || day >= 1000000)
        return windows;
    const int count = std::min(30, 1000000 - day);
    for (auto &window : windows)
        window.days.reserve(count);

    // Si osserva lo stesso ramo per tutti i centri. Il giorno corrente
    // è il riferimento esterno alla finestra, anche se sotto soglia.
    World branch = *this;
    V streak{};
    for (int step = 0; step < count; ++step) {
        branch.advance();
        std::array<ServiceDay, N> sample{};
        for (const auto &p : branch.people) {
            if (p.roleId == 8)
                ++sample[p.district].police;
            else if (p.roleId == 9)
                ++sample[p.district].garrison;
        }
        for (int i = 0; i < N; ++i) {
            auto &window = windows[i];
            auto &today = sample[i];
            today.services = branch.districts[i].services;
            window.days.push_back(today);
            if (today.services < 40) {
                ++window.lowDays;
                window.longest = std::max(window.longest, ++streak[i]);
            } else {
                streak[i] = 0;
            }
            if (!today.police && !today.garrison)
                ++window.uncovered;
        }
    }
    return windows;
}
Displacement displacement(const World &world, int afterDay) {
    Displacement result;
    for (const auto &row : world.history) {
        if (row.day <= afterDay)
            continue;
        ++result.days;
        result.personDays += row.displaced;
        if (row.displaced > result.peak ||
            (row.displaced == result.peak && row.day < result.peakDay && result.peak > 0)) {
            result.peak = row.displaced;
            result.peakDay = row.day;
        }
    }
    return result;
}
namespace {
// Osservatore locale alla chiamata. Il gruppo usa come indice il primo
// convivente. Un bit per distretto distingue le basi senza contare due
// volte chi condivide il rifugio. I pendolari conservano la base di casa.
struct SeparationWindow {
    std::vector<std::uint32_t> bases;
    std::vector<unsigned char> wasSeparated;

    void sample(const World &w, Separation &s, bool opening) {
        if (opening) {
            bases.resize(w.people.size());
            wasSeparated.resize(w.people.size());
        }
        std::fill(bases.begin(), bases.end(), 0u);
        for (const auto &p : w.people) {
            if (p.household < 0)
                continue;
            const int base = p.displacedDays > 0 ? p.district : p.home;
            bases[p.household] |= std::uint32_t{1} << base;
        }
        s.final = 0;
        for (size_t id = 0; id < bases.size(); ++id) {
            const auto occupied = bases[id];
            if (!occupied)
                continue;
            const bool separated = !std::has_single_bit(occupied);
            s.final += separated;
            if (opening)
                ++s.groups;
            else if (!wasSeparated[id] && separated)
                ++s.starts;
            else if (wasSeparated[id] && !separated) {
                if (occupied == (std::uint32_t{1} << w.people[id].home))
                    ++s.home;
                else
                    ++s.shelter;
            }
            wasSeparated[id] = separated;
        }
        if (opening) {
            // Le separazioni già in corso sono il riferimento per il primo passo.
            s.initial = s.final;
        } else {
            ++s.days;
            s.separatedDays += s.final;
            s.groupDays += s.groups;
        }
    }
};
} // namespace
void simulate(World &w, int days, Policy policy, Separation *separation) {
    SeparationWindow window;
    if (separation) {
        *separation = {};
        if (w.config.households > 0)
            window.sample(w, *separation, true);
        else
            separation = nullptr;
    }
    for (int d = 0; d < days; ++d) {
        if (policy != Policy::Observe) {
            for (int a = 0; a < 3; ++a) {
                if (w.agents[a].busy)
                    continue;
                auto best = [&](auto score) {
                    int j = 0;
                    for (int i = 1; i < N; ++i)
                        if (score(w.districts[i]) > score(w.districts[j]))
                            j = i;
                    return j;
                };
                int location = best([](auto &t) { return t.tension - t.services; });
                int m = 0;
                if (policy == Policy::Relief) {
                    if (a == 0 && w.day % 7 < 5)
                        continue;
                    m = a == 0 ? 5 : a == 1 ? 4 : 3;
                }
                if (policy == Policy::Pressure)
                    m = a == 0 ? 6 : a == 1 ? 7 : 8;
                if (policy == Policy::Opposition) {
                    if (w.order(a, 10, 24))
                        continue;
                    if (!w.oppositionRules && w.stats().support >= 50 && w.stats().pacts >= 6 &&
                        w.trust >= 55)
                        continue;
                    if (w.oppositionRules) {
                        if (!a && w.trust < 55) {
                            m = 9;
                            location = HQ;
                        } else if (!a && w.stats().pacts < 4) {
                            m = 1;
                            location = best([](auto &t) { return t.pact ? -999 : t.support - t.tension; });
                        } else
                            m = a == 0 ? 5 : a == 1 ? 4 : 3;
                    } else if (a == 0) {
                        if (w.trust < 55) {
                            m = 9;
                            location = HQ;
                        } else if (w.stats().pacts >= 6 && w.stats().support < 48 && !w.treaty &&
                                   w.trade > -58) {
                            m = 13;
                            location = 0;
                        } else if (w.stats().pacts < 9) {
                            m = 1;
                            location = best([](auto &t) { return t.pact ? -999 : t.support - t.tension; });
                        } else
                            continue;
                    } else if (a == 1) {
                        m = 2;
                        location = best([](auto &t) { return 100 - t.bias - t.tension / 3; });
                    } else
                        continue;
                }
                if (policy == Policy::Pressure)
                    location = (w.day / 3 + a) % N;
                w.order(a, m, location);
            }
        }
        const int before = w.day;
        w.advance();
        // La giornata si conta solo dopo la decisione di tutti gli individui.
        if (separation && w.day > before)
            window.sample(w, *separation, false);
    }
}
} // namespace ci
