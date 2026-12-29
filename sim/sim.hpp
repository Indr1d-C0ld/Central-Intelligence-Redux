#pragma once
#include <array>
#include <cstdint>
#include <string>
#include <vector>

// Modello indipendente da SDL. Gli indici partono da 0 e restano stabili.
namespace ci {
struct Local {
    int support = -1, services = -1, rumors = -1, supply = -1, tension = -1;
    bool modified() const {
        return support >= 0 || services >= 0 || rumors >= 0 || supply >= 0 || tension >= 0;
    }
};
struct Config {
    unsigned seed = 1994;
    bool sandbox = false;
    bool contacts = false;                         // solo laboratorio
    int crisis = 45, repression = 55, rumors = 45; // 0..100
    int budget = 120, deadline = 120;              // crediti e giorni
    int difficulty = 2;                            // classe 3 facile, 2 media, 1 difficile
    std::array<Local, 26> local{};
    bool hasLocal() const {
        for (auto &d : local)
            if (d.modified())
                return true;
        return false;
    }
    int density = 52; // civili campione per distretto
    bool coordination = false;  // Presidi, solo laboratorio
    int households = 0; // 0 disattivato, 1 osservazione, 2 influenza sui rientri
    bool provenance = false; // Provenienza, solo con legami personali
    bool mutual = false; // Mutuo aiuto
    bool hosting = false; // ospitalità volontaria, solo laboratorio con nuclei
    bool review = false; // rinvio della revoca locale, solo in laboratorio
    bool hostLoad = false; // memoria del carico per nucleo, solo con ospitalità
    bool bulletin = false; // stime datate di campagna, solo in laboratorio
    bool shifts = false; // turni di assistenza, solo laboratorio con legami
};
struct District {
    std::string name;
    int x, y; // 0..1000, origine in alto a sinistra
    std::vector<int> links;
    int support, tension, services, supply, rumors, intel, damage; // 0..100, support = opposizione
    int population, displaced, curfew; // persone simulate presenti, sfollati presenti, giorni
    int strike, aid, guard, pact, bias;
    int reviewDays = 0; // chiusure ancora da attendere prima del riesame
};
struct Contact {
    int person = -1; // indice in World::people
    int trust = 0;   // fiducia personale 0..100
    int report = 0;  // stima del consenso 0..100, valida se lastDay > 0
    int lastDay = 0; // giorno di ricezione, 0 se nessun messaggio
    int origin = -1, recipient = -1, familiarity = 0; // ultimo rapporto, familiarità da -4 a +4
    bool operator==(const Contact &) const = default;
};
struct Evacuation {
    int departed, origin, shelter, returned; // origine ignota -1 da SAO_4, rientro 0 se in corso
    bool operator==(const Evacuation &) const = default;
};
struct Person {
    std::vector<Evacuation> evacuations{}; // ultimi quattro episodi, in ordine cronologico
    bool earlierEvacuations = false;        // almeno un episodio rimosso per raggiunto limite
    std::string name, role, activity;
    int home, district, previous, loyalty, memory, need, fear, opinion, drive; // loyalty = opposizione
    int work, initial, known; // lavoro, lealtà iniziale, grado di fonte 0..5
    int faction;              // 0 governo, 1 opposizione, 2 civili, 3 studenti, 4 ribelli
    bool unit;
    int roleId, activityId, displacedDays;
    std::array<Contact, 2> contacts{}; // 0 vicino di casa, 1 collega
    int influence = 0;                 // correzione della percezione locale, da -8 a +8
    int household = -1;     // indice del primo convivente, -1 se escluso
    int householdBias = 0;  // segnale potenziale di ieri, da -8 a +8 punti percentuali
    int returnBias = 0;                // correzione della probabilità di rientro, da -10 a +10
    int aidPartner = -1, aidDelta = 0, aidBefore = 0, aidGiven = 0, aidReceived = 0;
    int hostPartner = -1, hostDays = 0, hostDelta = 0, hostRest = 0, hostTotal = 0;
    int hostLoad = 0, hostChoice = 0; // solo sul capofila del nucleo
    int shiftFrom = -1, shiftDay = 0, shiftCount = 0;
};
struct Agent {
    std::string name, role, status;
    int grade; // 0 specialista, agenti di classe 1..3
    int statusId;
    int district, skill, exposure, busy, action, target; // busy giorni residui, action -1 se nessuna
};
struct Action {
    std::string name, description;
    int specialist, cost, days, risk; // indice agente preferito, crediti, giorni, %
};
struct Offer {
    bool allowed;
    int cost, days, risk;
    std::string reason; // ostacolo se non disponibile
};
struct Event {
    int day, district, severity; // -1 nazionale, 0 informazione 1 positivo 2 allerta
    std::string text, alternate;
};
struct Stats {
    int day, support, tension, services, rumors, displaced, legitimacy, budget, pacts, transitions;
    int bySite, trade, trust, civilian;
};
struct Bulletin {
    int day = 0, intel = 0;
    std::array<int, 6> estimates{}; // opposizione, tensione, servizi, scorte, danni, voci
    bool operator==(const Bulletin &) const = default;
};
struct ReportBand {
    int estimate = 0, low = 0, high = 0;
    bool operator==(const ReportBand &) const = default;
};
struct ReportBounds {
    bool available = false, exact = false;
    int intel = 0;
    std::array<ReportBand, 6> bands{}; // consenso, tensione, servizi, scorte, danni, voci
    bool operator==(const ReportBounds &) const = default;
};
struct ReportTrace {
    bool available = false; // contatto consultabile, anche prima della prima notizia
    int observed = 0, received = 0, age = -1, remaining = 0;
    int origin = -1, recipient = -1, sourceNow = -1, recipientNow = -1;
    bool operator==(const ReportTrace &) const = default;
};
struct ListeningForecast {
    bool available = false;
    int day = 0;
    std::array<Contact, 2> contacts{}; // dopo l'ascolto, prima degli spostamenti
    std::array<int, 2> weights{}; // contributi firmati prima della divisione per 700
    int influence = 0, returnBias = 0;
    bool operator==(const ListeningForecast &) const = default;
};
struct WorkSummary {
    bool available = false;
    int population = 0, displaced = 0;
    // Alimentazione, salute, informazione, pattuglie, ribelli.
    std::array<int, 5> present{}, active{}, firstActive{-1, -1, -1, -1, -1};
    int foodTerm = 0, healthTerm = 0, rumorTerm = 0, tensionTerm = 0;
    bool operator==(const WorkSummary &) const = default;
};
struct HostingDay {
    int district = -1, need = 0;
    bool displaced = false, hosted = false;
    bool operator==(const HostingDay &) const = default;
};
struct HostingPath {
    int person = -1;
    std::array<HostingDay, 8> days{}; // oggi, poi le chiusure previste
    bool operator==(const HostingPath &) const = default;
};
struct HostingBranch {
    bool available = false;
    int cost = 0, needSum = 0, highNeedDays = 0, hostedDays = 0, returned = 0, finalDisplaced = 0;
    std::vector<HostingPath> paths{}; // per indice della popolazione, vuoto se indisponibile
    bool operator==(const HostingBranch &) const = default;
};
struct HostingOutlook {
    bool available = false;
    int days = 0, members = 0;
    std::array<HostingBranch, 2> branches{}; // nessun nuovo ordine, un invio di soccorsi
    bool operator==(const HostingOutlook &) const = default;
};
struct LoadDay {
    int households = 0, load = 0, active = 0, blocked = 0, free = 0;
    int displaced = 0, unmet = 0, need = 0;
    bool operator==(const LoadDay &) const = default;
};
struct LoadBranch {
    bool available = false;
    int cost = 0;
    std::array<LoadDay, 8> days{}; // oggi, poi le chiusure previste
    bool operator==(const LoadBranch &) const = default;
};
struct LoadOutlook {
    bool available = false;
    int days = 0;
    std::array<LoadBranch, 2> branches{}; // impegni esistenti, un ordine in più
    bool operator==(const LoadOutlook &) const = default;
};
struct ResponseBranch {
    bool available = false;
    int cost = 0, tensionSum = 0, services = 0, displaced = 0, trust = 0, transitions = 0;
    bool operator==(const ResponseBranch &) const = default;
};
struct DisplacementFlow {
    int initial = 0, arrivals = 0, transfersIn = 0, returns = 0, transfersOut = 0, unique = 0;
    bool operator==(const DisplacementFlow &) const = default;
};
struct ResponseOutlook {
    bool available = false;
    int days = 0;
    std::array<ResponseBranch, 3> branches{}; // nessun nuovo ordine, mediazione, soccorsi
    std::array<DisplacementFlow, 3> flows{}; // stessi rami, dalla chiusura attuale fino all’ultima
    bool operator==(const ResponseOutlook &) const = default;
};
struct Handover {
    std::array<Stats, 4> rows{}; // giorno −1, passaggio, +7, +30. Giorno zero se assente.
};
struct ReviewBranch {
    int pactDays = 0, waitingDays = 0, opened = 0, upheld = 0, revoked = 0;
    int pending = 0, pacts = 0, trust = 0, transitions = 0, civilianDays = 0;
    bool operator==(const ReviewBranch &) const = default;
};
struct ReviewOutlook {
    bool available = false;
    int days = 0;
    std::array<ReviewBranch, 2> branches{}; // revoca immediata, rinvio di tre giorni
    bool operator==(const ReviewOutlook &) const = default;
};
struct CouncilOutlook {
    bool available = false, pact = false, joined = false;
    int day = 0, district = -1, support = 0, services = 0, tension = 0;
    int initialPacts = 0, missionGains = 0, missionLosses = 0, revoked = 0;
    int decisionPacts = 0, finalPacts = 0, trustBefore = 0, trustAfter = 0;
    int opened = 0, upheld = 0, pending = 0; // rinvii e conferme nel periodo, aperti alla chiusura
    bool operator==(const CouncilOutlook &) const = default;
};
struct GovernmentOutlook {
    bool available = false, civilian = false, palace = false, election = false, revolt = false;
    bool afterCivilian = false;
    int day = 0, support = 0, incumbent = 0, legitimacy = 0, crisisDays = 0;
    int pacts = 0, trust = 0, cooldown = 0, reason = 0, afterLegitimacy = 0;
    // Motivo prevalente. 0 continuità, 1 Palazzo, 2 voto anticipato, 3 crisi.
    bool operator==(const GovernmentOutlook &) const = default;
};
struct ShiftImpact {
    int services = 0, lowDays = 0, displacedLow = 0, othersLow = 0;
    bool operator==(const ShiftImpact &) const = default;
};
struct ShiftBranch {
    bool available = false;
    int cost = 0;
    std::array<ShiftImpact, 2> sites{}; // centro cedente, poi destinazione
    bool operator==(const ShiftBranch &) const = default;
};
struct ShiftOutlook {
    bool available = false;
    int days = 0;
    std::array<ShiftBranch, 3> branches{}; // nessun nuovo ordine, soccorsi all'origine, a destinazione
    bool operator==(const ShiftOutlook &) const = default;
};
struct AidSummary {
    bool available = false; // giorno chiuso dal secondo in poi
    int requests = 0, served = 0, noDonor = 0, contested = 0, displacedRequests = 0, highNeed = 0;
    bool operator==(const AidSummary &) const = default;
};
struct AidOutlook {
    bool available = false, canOrder = false; // se indisponibile l'ordine resta il ramo base
    int days = 0, cost = 0, baseUnmet = 0, reliefUnmet = 0, baseHigh = 0, reliefHigh = 0;
    bool operator==(const AidOutlook &) const = default;
};
struct ServiceDay {
    int services = 0, police = 0, garrison = 0;
    bool operator==(const ServiceDay &) const = default;
};
struct ServiceWindow {
    std::vector<ServiceDay> days; // chiusure successive a oggi, al massimo 30
    int lowDays = 0, longest = 0, uncovered = 0;
    bool operator==(const ServiceWindow &) const = default;
};
struct CivilForecast {
    bool available = false;
    int day = 0, origin = -1, destination = -1, activity = -1, reason = -1;
    // Condizione che decide il ramo. 0 rientro ordinario, 1 assistito,
    // 2 rifugio senza requisiti, 3 rifugio per tiro insufficiente,
    // 4 fuga, 5 ricerca senza meta valida, 6 incarico di ruolo, 7 coprifuoco,
    // 8 sciopero, 9 bisogno, 10 riposo settimanale, 11 casa per tiro, 12 lavoro, 13 turno.
    int need = 0, fear = 0, roll = 0, drive = 0, damage = 0, displacedDays = 0, bias = 0;
    bool curfew = false, strike = false, returnAid = false;
    int homeTension = 0, homeSupply = 0, homeServices = 0;
    bool operator==(const CivilForecast &) const = default;
};
struct UnitForecast {
    bool available = false;
    int day = 0, origin = -1, preferred = -1, destination = -1;
    int roll = 0, drive = 0;
    int reason = -1; // 0 segue la preferenza, 1 torna alla base, 2 resta
    std::vector<int> places, scores; // origine, poi vicini in ordine di esame
    bool coordinated = false; // Presidi attivi per il ruolo esaminato
    std::vector<int> peers, backtrack, emergency; // paralleli a places solo con coordinated
    bool operator==(const UnitForecast &) const = default;
};
struct World {
    Config config;
    int journalStart = 1; // inizio della copertura continua, anche dopo importazione di SAO_4
    int day, budget, legitimacy, transitions, trust; // trust = fiducia del rivale 0..100
    std::string president, rival, outcome;           // outcome vuoto se in corso
    bool oppositionRules;
    bool english;
    std::string otherOutcome;
    void setEnglish(bool enabled);
    std::array<Bulletin, 26> bulletins{};
    std::vector<District> districts; // 26 centri, 0 parlamento, 24 palazzo
    std::vector<Person> people;
    std::array<Agent, 27> agents; // indice % 3 = politico, propaganda, militare
    std::vector<Event> log;       // ultimo evento in fondo
    std::vector<Stats> history;   // ultimo giorno in fondo
    explicit World(Config config = {});
    Offer offer(int agent, int action, int district) const;
    bool order(int agent, int action, int district); // nessun avanzamento implicito
    void advance(int days = 1);                      // può proseguire dopo l'esito
    ReportTrace traceReport(int id, int k) const; // ultimo rapporto, solo con Provenienza
    ListeningForecast forecastListening(int id) const; // solo laboratorio con legami personali
    CivilForecast forecastCivil(int id) const; // decisione di domani su copia, solo laboratorio
    UnitForecast forecastUnit(int id) const; // solo laboratorio, copia indipendente
    std::array<ServiceWindow, 26> serviceOutlook() const; // solo laboratorio, una copia per tutti
    WorkSummary workSummary(int district) const; // chiusura locale, dal secondo giorno di laboratorio
    LoadOutlook loadOutlook(int district) const; // nuclei domiciliati e sfollati presenti ogni sera
    HostingOutlook hostingOutlook(int district) const; // gruppo degli sfollati presenti oggi
    ResponseOutlook responseOutlook(int district) const; // prossime sette chiusure su copie del laboratorio
    std::vector<Handover> handovers() const; // dal più recente, solo nella cronologia del laboratorio
    ReviewOutlook reviewOutlook() const; // dieci sere, solo con Rinvio e nessun esame in corso
    CouncilOutlook councilOutlook() const; // prossima seduta, solo laboratorio
    GovernmentOutlook governmentOutlook() const; // decisione di domani su copia, solo laboratorio
    ShiftOutlook shiftOutlook(int id) const; // turno di oggi, fino a sette chiusure future
    AidSummary aidSummary(int district) const;
    AidOutlook aidOutlook(int district) const; // dal giorno successivo, fino a sette giorni
    Stats stats() const;
    std::string objective() const;
    ReportBounds reportBounds(int district) const; // estremi inclusi ricavati dal rapporto pubblico
    District report(int district) const; // stime per il giocatore, esatte in sandbox
    bool save(const std::string &path) const;
    bool load(const std::string &path); // fallimento senza modificare lo stato
    bool csv(const std::string &path) const;
    // Stato di persistenza, uso interno.
    unsigned rng;
    int crisisDays, stableDays, mandate;
    int trade = 0, treaty = 0; // dipendenza -100 Occidente .. +100 Cina e giorni di accordo
    struct Effect {
        int due, district, action, strength;
    };
    std::vector<Effect> pending;

  private:
    District campaignReport(int district) const;
    Bulletin issue(int district) const;
    void issueBulletins();
    bool validBulletins() const;
    bool validReviews() const;
    bool validHosting() const;
    bool validHostLoad() const;
    bool validAid() const;
    bool validHouseholds() const;
    int random(int n);
    void event(int district, int severity, std::string it, std::string en);
    void missions();
    void advanceDay(int subject = -1, UnitForecast *forecast = nullptr, CivilForecast *civil = nullptr,
                    GovernmentOutlook *decision = nullptr, CouncilOutlook *council = nullptr);
    void society(int subject, UnitForecast *forecast, CivilForecast *civil, CouncilOutlook *council);
    void government(GovernmentOutlook *decision, CouncilOutlook *council);
};
struct Displacement {
    int peak = 0, peakDay = 0, personDays = 0, days = 0;
};
// Conteggio sullo storico disponibile, escluso il giorno iniziale.
Displacement displacement(const World &world, int afterDay);
const std::vector<Action> &actions();
std::string activityName(int id, bool english);
void setEnglish(bool enabled);
bool isEnglish();
bool readConfig(const std::string &path, Config &config, std::string &error);
enum class Policy { Observe, Relief, Opposition, Pressure };
// Misura autonoma della finestra. Senza nuclei tutti i valori restano zero.
// I ricongiungimenti a casa e in rifugio sono eventi, anche ripetuti.
struct Separation {
    int groups = 0, days = 0, initial = 0, final = 0, starts = 0;
    int home = 0, shelter = 0, separatedDays = 0, groupDays = 0;
    bool operator==(const Separation &) const = default;
};
void simulate(World &world, int days, Policy policy = Policy::Observe, Separation *separation = nullptr);
bool compareSeparations(const Config &config, int days, int seeds, const std::string &path);
bool compare(const Config &config, int days, int seeds, const std::string &csvPath);
} // namespace ci
