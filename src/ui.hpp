#pragma once
#include "audio.hpp"
#include "pixel.hpp"
#include "sim.hpp"
#include <functional>
using ci::actions;
using ci::Config;
using ci::World;
enum class Page {
    Map,
    Local,
    Brief,
    Help,
    Orders,
    Agents,
    People,
    Log,
    Setup,
    File,
    Trends,
    Compare,
    Result
};
struct Button {
    Box box;
    std::function<void()> fire;
    string id;
};
struct UI : Pixels {
    World world;
    Config setup;
    fs::path data;
    bool en = false, running = true;
    int focus = -1, mx = -1, my = -1, dist = 0, agent = 0, action = 0, layer = 0, speed = 0, offset = 0,
        subject = -1, slot = 1, period = 30;
    Uint64 tick = 0, lastDay = 0, until = 0;
    string toast;
    Page page = Page::Map;
    std::vector<Button> buttons;
    // Finché il pannello è aperto il mondo è in pausa. Gli indici restano
    // validi anche se si entra nel distretto di una fonte o si cambia lingua.
    struct Visit {
        int district, offset, subject;
    };
    bool showTies = false, showJourneys = false, showHousehold = false;
    std::vector<Visit> visits;
    ci::ListeningForecast listening;
    bool showListening = false, showOrigins = false;
    bool showTrace = false;
    int traceContact = 0;
    void tracePanel();
    void originsPanel();
    void listeningPanel();
    bool canListen() const {
        return world.config.sandbox && world.config.contacts && world.day < 1000000 &&
               subject >= 0 && subject < int(world.people.size());
    }
    ci::CivilForecast routine;
    bool showExchange = false;
    void exchangePanel();
    bool showRoutine = false;
    void routinePanel();
    ci::UnitForecast forecast;
    bool showForecast = false;
    int forecastPage = 0;
    void forecastPanel();
    // Gli indici del pannello non modificano il distretto sulla carta.
    int workOrigin = -1, workDist = 0;
    bool showHosting = false, showHostRelief = false;
    ci::HostingOutlook hostRelief;
    void hostReliefPanel();
    bool showReturns = false;
    int returnIndex = 0;
    void browseReturns(int step, int event = 0);
    void returnsPanel();
    int hostDist = 0, hostPage = 0;
    std::array<std::vector<int>, 26> hosts;
    std::array<int, 26> resting{};
    int islandGuests = 0, islandRest = 0;
    void readHosting();
    void browseHosting(int step);
    void hostingPanel();
    // Selezione indipendente per tornare alla pagina esatta del registro.
    bool showLoad = false;
    int loadDist = 0, loadPage = 0;
    std::array<std::vector<int>, 26> families;
    std::array<std::array<int, 5>, 26> choices{};
    void readLoad();
    void browseLoad(int districtStep, int pageStep);
    void loadPanel();
    ci::LoadOutlook support;
    bool showSupport = false, orderFromSupport = false;
    int supportDay = 0; // 0 per il totale delle sole chiusure future
    int supportOrigin = 0, supportAgent = 0, supportAction = 0;
    void supportPanel();
    void browseSupport(int step);
    void prepareSupport();
    bool showResponse = false, showFlows = false;
    int responseDist = 0;
    ci::ResponseOutlook response;
    void readResponse(int district);
    void responsePanel();
    void flowsPanel();
    void prepareResponse(int branch);
    bool showHandovers = false;
    int handoverIndex = 0;
    std::vector<ci::Handover> handovers;
    void handoversPanel();
    void stepHandover(int delta);
    bool showDuration = false;
    ci::ReviewOutlook duration;
    void durationPanel();
    bool showReview = false;
    int reviewPage = 0;
    std::vector<int> reviews;
    void reviewPanel();
    bool showCouncils = false;
    ci::CouncilOutlook councils;
    void councilsPanel();
    bool showGovernment = false;
    ci::GovernmentOutlook government;
    void governmentPanel();
    bool showRelief = false;
    ci::ShiftOutlook relief;
    void reliefPanel();
    bool showShifts = false;
    int shiftIndex = 0;
    std::vector<int> shiftIds;
    void openShifts();
    void browseShifts(int delta);
    void shiftsPanel();
    bool showBulletin = false;
    void bulletinPanel();
    bool showIntel = false;
    ci::ReportBounds intelReport;
    void intelPanel();
    bool showWorkforce = false;
    ci::WorkSummary work;
    void readWork(int index);
    void showWorker(int id);
    void workforcePanel();
    bool showRequests = false;
    int requestDist = 0;
    ci::AidSummary summary;
    ci::AidOutlook outlook;
    void readRequests(int district);
    void requestsPanel();
    bool showContinuity = false;
    int continuityDist = 0, continuityDay = -1; // -1 mostra le note
    void closeContinuity() {
        showContinuity = false;
        continuityDay = -1;
    }
    std::array<ci::ServiceWindow, 26> continuity{};
    void continuityPanel();
    void browseContinuity(int delta) { continuityDist = (continuityDist + delta + 26) % 26; }
    bool showSeparations = false;
    struct Branch {
        ci::Stats final;
        ci::Displacement displacement;
        ci::Separation separation;
    };
    std::vector<Branch> comparisons;
    using Fn = std::function<void()>;
    string t(const char *it, const char *eng) const { return en ? eng : it; }
    // I due esperimenti usano lo stesso nome in tutti i pannelli.
    string householdMode(int mode) const {
        return t("Nuclei ", "Households ") + (mode == 1   ? t("Osserva", "Observe")
                                              : mode == 2 ? t("Influenza", "Influence")
                                                          : t("Off", "Off"));
    }
    auto &area() { return world.districts[dist]; }
    string name(int d) { return d >= 0 ? world.districts[d].name : "Sao Madrigal"; }
    void hit(Box b, Fn fn, string id = "") { buttons.push_back({b, std::move(fn), id}); }
    void button(int x, int y, int w, int h, const string &label, Fn fn, string id = "", int style = 0,
                int f = 1);
    void openPage(Page p) {
        if (p != Page::Compare || page != Page::Compare)
            showSeparations = false;
        page = p;
        offset = 0;
        speed = 0;
        subject = -1;
        orderFromSupport = showSupport = showLoad = showReturns = showHostRelief = showHosting = false;
        showFlows = showResponse = showHandovers = showDuration = showReview = showCouncils = showGovernment = false;
        showRelief = showShifts = showIntel = showBulletin = showWorkforce = false;
        workOrigin = -1;
        showRequests = false;
        closeContinuity();
        showExchange = showRoutine = false;
        showTrace = showOrigins = showListening = showForecast = showTies = showJourneys = showHousehold = false;
        visits.clear();
        until = 0;
    }
    void select(int d) {
        if (d >= 0)
            dist = d;
        openPage(Page::Map);
    }
    void tell(string s) {
        toast = std::move(s);
        until = SDL_GetTicks() + 3000;
    }
    void time(int s) {
        speed = s;
        lastDay = SDL_GetTicks();
    }
    void lang(bool e, bool save = false);
    void days(int n);
    void click(int x, int y);
    void key(SDL_Keycode k);
    void draw();
    void header();
    void map();
    void district();
    void local();
    void dispatches();
    void dialog(int w, int h, const string &title);
    void orders();
    void agents();
    void people();
    void ties();
    void journeys();
    void household();
    bool hasHousehold() const {
        return world.config.sandbox && world.config.contacts && world.config.households > 0 && subject >= 0 &&
               subject < int(world.people.size()) && world.people[subject].household >= 0;
    }
    void visitSource(int id);
    void backToPerson();
    void log();
    void setupForm();
    void files();
    void brief();
    void help();
    void trends();
    void compare();
    void compute();
    void meter(int x, int y, int w, const string &label, int val, int col);
    void useFile(bool write);
    void exportCSV();
    void toggleAudio();
    void testRun(const fs::path &gallery);
};
