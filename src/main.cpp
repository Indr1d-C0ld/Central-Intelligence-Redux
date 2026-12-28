#include "ui.hpp"
#include <charconv>
#include <iostream>
#include <memory>
#include <optional>

// Le prove invocano le stesse aree sensibili del mouse. Le partite di prova
// sono separate da quelle del giocatore anche senza specificare --data.
void UI::testRun(const fs::path &gallery) {
    auto check = [](bool c, string s) {
        if (!c)
            throw std::runtime_error(s);
    };
    data /= "test-ui";
    fs::create_directories(data);
    if (!gallery.empty())
        fs::create_directories(gallery);
    auto press = [&](string id) {
        draw();
        for (auto &b : buttons)
            if (b.id == id) {
                auto r = b.box;
                click(r.x + r.w / 2, r.y + r.h / 2);
                return;
            }
        throw std::runtime_error(id);
    };
    auto shot = [&](string id) {
        draw();
        if (!gallery.empty())
            check(capture(gallery / (id + ".bmp")), id);
    };
    // Ogni bersaglio deve rispondere anche con il livello più affollato.
    for (layer = 0; layer < 4; layer++)
        for (int i = 0; i < 26; i++) {
            press("place" + to_string(i));
            check(dist == i, "place" + to_string(i));
        }
    dist = layer = 0;
    shot("01-carta");
    press("brief");
    shot("02-dossier");
    press("continue");
    press("place6");
    check(dist == 6, "place6");
    press("layer1");
    shot("03-consenso");
    press("local");
    shot("14-stato");
    press("close");
    press("people");
    shot("04-persone");
    check(std::any_of(buttons.begin(), buttons.end(), [](auto &b) { return b.id == "ties"; }) ==
              world.config.contacts,
          "ties visibility");
    if (world.config.contacts) {
        press("ties");
        draw();
        check(showTies && !world.people[subject].contacts[0].lastDay, "no report");
        press("profile");
    }
    press("close");
    press("agents");
    press("agent3");
    shot("05-agenti");
    press("give");
    press("op0");
    shot("06-ordini");
    int cost = world.budget;
    press("confirm");
    check(world.budget < cost, "order");
    auto pending = world.agents[3].busy;
    check(pending > 0, "mission");
    focus = -1;
    key(SDLK_F5);
    int day = world.day;
    press("step");
    check(world.day == day + 1, "step");
    key(SDLK_L);
    key(SDLK_F9);
    check(world.day == day && world.english == en && world.agents[3].busy == pending &&
              world.agents[3].action == 0 && world.log.back().text.find(actions()[0].name) != string::npos,
          "load");
    key(SDLK_L);
    days(15);
    until = 0;
    check(world.agents[3].action < 0 && world.log.size() > 3, "dispatch");
    check(world.english == en, "language");
    if (world.config.hasLocal()) {
        press("setup");
        check(setup.hasLocal(), "local scenario");
        press("defaults");
        check(!setup.hasLocal(), "defaults");
        press("close");
    }
    press("log");
    shot("07-registro");
    press("close");
    press("trends");
    shot("08-andamento");
    press("close");
    press("file");
    shot("09-archivio");
    if (soundEnabled()) {
        press("sound");
        check(!soundEnabled(), "audio off");
        key(SDLK_S);
        check(soundEnabled(), "audio on");
    }
    press("close");
    press("help");
    shot("10-guida");
    press("close");
    press("setup");
    press("sandbox");
    shot("11-laboratorio");
    press("start");
    press("continue");
    press("compare");
    check(comparisons.size() == 4 && world.day == 1, "compare");
    shot("12-confronto");
    // Una nuova durata e il cambio della lingua non devono consumare
    // il generatore casuale della partita né spostarne il calendario.
    const auto initialRng = world.rng;
    const auto initialConfig = world.config;
    for (int horizon : {7, 90, 30}) {
        press("period" + to_string(horizon));
        check(world.day == 1 && world.rng == initialRng && comparisons.size() == 4, "branch isolation");
        for (const auto &branch : comparisons) {
            const auto &d = branch.displacement;
            check(d.days == horizon && branch.final.day == world.day + horizon &&
                      d.peak >= branch.final.displaced && d.personDays >= d.peak &&
                      (d.peak ? d.peakDay > world.day && d.peakDay <= branch.final.day : d.peakDay == 0),
                  "displacement window");
        }
    }
    press("lang");
    draw();
    press("lang");
    press("close");
    // I legami appartengono alla nuova partita, senza mutare il laboratorio
    // attivo se il giocatore chiude il pannello o ripristina i valori di base.
    const bool previousContacts = world.config.contacts;
    press("setup");
    press("defaults");
    check(setup.sandbox && !setup.contacts, "default contacts");
    draw();
    const auto offPixel = buf[339 * W + 124];
    press("contacts");
    draw();
    check(setup.contacts && buf[339 * W + 124] != offPixel, "contacts button");
    press("defaults");
    check(!setup.contacts, "contacts reset");
    press("contacts");
    key(SDLK_ESCAPE);
    check(page == Page::Map && world.config.contacts == previousContacts && world.rng == initialRng,
          "cancel contacts");
    press("setup");
    check(setup.contacts == previousContacts, "restore model selection");
    press("defaults");
    draw();
    for (size_t i = 0; i < buttons.size(); ++i) {
        key(SDLK_TAB);
        if (buttons.at(focus).id == "contacts")
            break;
    }
    check(focus >= 0 && buttons.at(focus).id == "contacts", "keyboard contacts");
    key(SDLK_RETURN);
    check(setup.contacts, "confirm contacts");
    press("start");
    press("continue");
    check(world.config.sandbox && world.config.contacts, "personal ties active");
    days(35);
    const auto saved = world;
    slot = 2;
    key(SDLK_F5);
    string version;
    std::ifstream(data / "partita2.sav") >> version;
    check(version == "SAO_4", "contacts save");
    press("setup");
    press("campaign");
    draw();
    check(!setup.contacts && !setup.sandbox &&
              std::none_of(buttons.begin(), buttons.end(), [](const auto &b) { return b.id == "contacts"; }),
          "campaign selection");
    press("start");
    press("continue");
    check(!world.config.contacts && !world.config.sandbox, "campaign reset");
    key(SDLK_L);
    key(SDLK_F9);
    check(world.day == saved.day && world.config.contacts && world.english != saved.english &&
              world.english == en && world.people.size() == saved.people.size(),
          "restore contacts");
    for (size_t i = 0; i < world.people.size(); ++i) {
        const auto &p = world.people[i];
        const auto &q = saved.people[i];
        check(p.contacts == q.contacts && p.influence == q.influence && p.returnBias == q.returnBias,
              "restored relationships");
    }
    key(SDLK_L);
    slot = 1;
    // Si riparte dallo scenario senza impartire ordini. Con legami.cfg
    // il secondo nome di Los Verado al giorno 61 è Fabio Cruz.
    if (initialConfig.contacts) {
        world = World(initialConfig);
        world.advance(60);
        // Se lo scenario è personalizzato, scegli una fonte effettivamente
        // attiva anche quando Los Verado è quasi o del tutto deserta.
        auto target = world.people.begin();
        int best = -1;
        for (auto it = world.people.begin(); it != world.people.end(); ++it) {
            const auto &links = it->contacts;
            const int score = (links[0].lastDay > 0) + (links[1].lastDay > 0) +
                              (it->district == 9 && it - world.people.begin() == 21 ? 1 : 0);
            if (score > best) {
                best = score;
                target = it;
            }
        }
        press("place" + to_string(target->district));
        press("people");
        const int row =
            std::count_if(world.people.begin(), target, [this](const auto &p) { return p.district == dist; });
        for (int i = 0; i < row / 12; ++i)
            press("nextPeople");
        press("person" + to_string(row % 12));
        press("ties");
        shot("15-legami");
        press("close");
        world = saved;
    }
    press("place0");
    key(SDLK_P);
    press("nextPeople");
    draw();
    const int origin = subject;
    const auto originRng = world.rng;
    check(offset == 12 && origin >= 12, "page selection");
    press("ties");
    for (int k = 0; k < 2; k++) {
        int source = world.people[origin].contacts[k].person;
        press("contact" + to_string(k));
        check(showTies && subject == source && dist == world.people[source].district, "visit source");
        key(SDLK_L);
        press("profile");
        check(!showTies && subject == source, "source profile");
        key(SDLK_L);
        press("ties");
        if (k)
            key(SDLK_ESCAPE);
        else
            press("back");
        check(dist == 0 && offset == 12 && subject == origin && showTies && visits.empty(),
              "return to subject");
    }
    check(world.rng == originRng, "ties isolation");
    key(SDLK_ESCAPE);
    check(page == Page::People && !showTies, "close ties");
    press("close");
    press("setup");
    press("campaign");
    setup.deadline = 10;
    press("start");
    press("continue");
    days(10);
    check(page == Page::Result, "outcome");
    shot("13-esito");
    press("lang");
    check(!world.outcome.empty() && world.english == en, "result translation");
    press("lang");
    press("continue");
    press("setup");
    auto before = setup.crisis;
    press(before == 100 ? "minus2" : "plus2");
    check(setup.crisis != before, "config");
    press("close");
    draw();
    key(SDLK_TAB);
    key(SDLK_RETURN);
    check(page == Page::Brief, "keyboard");
    std::cout << t("Interfaccia verificata", "UI tests passed") << "  " << (en ? "EN" : "IT") << "\n";
}

namespace {
struct Options {
    string lang, scenario, csv, policy = "observe";
    fs::path data, shot, gallery;
    int days = -1, compare = 0, place = 0;
    std::optional<unsigned> seed;
    bool sandbox = false, test = false, help = false;
};
Options parse(int argc, char **argv) {
    Options o;
    for (int i = 1; i < argc; ++i) {
        string a = argv[i];
        auto fail = [&]() { throw std::runtime_error("Parametro non valido / Invalid argument " + a); };
        auto value = [&]() {
            if (i + 1 >= argc)
                fail();
            return string(argv[++i]);
        };
        auto number = [&](unsigned max) {
            string v = value();
            unsigned n = 0;
            auto [e, c] = std::from_chars(v.data(), v.data() + v.size(), n);
            if (c != std::errc{} || e != v.data() + v.size() || n > max)
                fail();
            return n;
        };
        if (a == "--lang") {
            o.lang = value();
            if (o.lang != "it" && o.lang != "en")
                fail();
        } else if (a == "--scenario") {
            if (!o.scenario.empty())
                fail();
            o.scenario = value();
            if (o.scenario.empty())
                fail();
        } else if (a == "--policy")
            o.policy = value();
        else if (a == "--csv")
            o.csv = value();
        else if (a == "--data")
            o.data = value();
        else if (a == "--seed")
            o.seed = number(UINT32_MAX);
        else if (a == "--place")
            o.place = int(number(25));
        else if (a == "--days")
            o.days = int(number(3650));
        else if (a == "--compare") {
            o.compare = int(number(10000));
            if (!o.compare)
                fail();
        } else if (a == "--sandbox")
            o.sandbox = true;
        else if (a == "--self-test")
            o.test = true;
        else if (a == "--snapshot")
            o.shot = value();
        else if (a == "--gallery")
            o.gallery = value();
        else if (a == "--help" || a == "-h")
            o.help = true;
        else
            fail();
    }
    return o;
}
void require(bool ok) {
    if (!ok)
        throw std::runtime_error(SDL_GetError());
}
int run(Options o) {
    if (o.help) {
        std::cout << "Central Intelligence / Sao Madrigal\n"
                     "  --lang it|en   --scenario FILE   --sandbox   --seed N   --place N   --data DIR\n"
                     "  --days N   --policy observe|relief|opposition|pressure   --csv FILE\n"
                     "  --compare N   --self-test   --snapshot FILE.bmp   --gallery DIR\n";
        return 0;
    }
    if (o.data.empty()) {
        char *path = SDL_GetPrefPath("Melchior", "Cintel");
        require(path);
        o.data = path;
        SDL_free(path);
    }
    fs::create_directories(o.data);
    if (o.lang.empty())
        std::ifstream(o.data / "lingua.txt") >> o.lang;
    bool en = o.lang == "en";
    ci::setEnglish(en);
    Config cfg;
    string err;
    // Si valida prima l'intero scenario. --sandbox non può trasformare un
    // file incoerente con contacts=1 e sandbox=0 in una configurazione valida.
    if (!o.scenario.empty() && !ci::readConfig(o.scenario, cfg, err))
        throw std::runtime_error(err);
    if (o.seed)
        cfg.seed = *o.seed;
    if (o.sandbox)
        cfg.sandbox = true;
    auto policy = ci::Policy::Observe;
    if (o.policy == "relief")
        policy = ci::Policy::Relief;
    else if (o.policy == "opposition")
        policy = ci::Policy::Opposition;
    else if (o.policy == "pressure")
        policy = ci::Policy::Pressure;
    else if (o.policy != "observe")
        throw std::runtime_error("--policy " + o.policy);
    if (o.compare) {
        if (o.csv.empty())
            o.csv = "confronto.csv";
        if (!ci::compare(cfg, o.days < 0 ? 30 : o.days, o.compare, o.csv))
            throw std::runtime_error(o.csv);
        std::cout << o.csv << "\n";
        return 0;
    }
    auto app = std::make_unique<UI>();
    auto &ui = *app;
    ui.world = World(cfg);
    ui.dist = o.place;
    ui.data = o.data;
    ui.lang(en);
    if (o.days >= 0)
        ci::simulate(ui.world, o.days, policy);
    if (!o.csv.empty() && !ui.world.csv(o.csv))
        throw std::runtime_error(o.csv);
    bool testing = o.test || !o.gallery.empty();
    bool single = !o.shot.empty();
    if (!testing && !single && (o.days >= 0 || !o.csv.empty())) {
        auto s = ui.world.stats();
        std::cout << (en ? "Day " : "Giorno ") << s.day << "  " << ui.world.objective() << "\n";
        return 0;
    }
    if (testing || single)
        SDL_SetHint(SDL_HINT_VIDEO_DRIVER, "dummy");
    if (testing)
        SDL_SetHint(SDL_HINT_AUDIO_DRIVER, "dummy");
    require(SDL_Init(SDL_INIT_VIDEO));
    ui.open(fs::path(SDL_GetBasePath()) / "arte");
    if (single) {
        ui.draw();
        require(ui.capture(o.shot));
        if (!testing)
            return 0;
    }
    // Presentazione. La conversione indicizzata -> ARGB avviene soltanto qui.
    auto flags = testing ? SDL_WINDOW_HIDDEN : SDL_WINDOW_RESIZABLE;
    auto win = SDL_CreateWindow("Central Intelligence  /  Sao Madrigal", W, H, flags);
    require(win);
    SDL_SetWindowMinimumSize(win, 640, 360);
    auto renderer = SDL_CreateRenderer(win, nullptr);
    require(renderer);
    require(SDL_SetRenderLogicalPresentation(renderer, W, H, SDL_LOGICAL_PRESENTATION_LETTERBOX));
    auto texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, W, H);
    require(texture);
    require(SDL_SetTextureScaleMode(texture, SDL_SCALEMODE_NEAREST));
    auto present = [&]() {
        void *pixels = nullptr;
        int pitch = 0;
        require(SDL_LockTexture(texture, nullptr, &pixels, &pitch));
        for (int y = 0; y < H; y++) {
            auto row = reinterpret_cast<Uint32 *>(static_cast<Byte *>(pixels) + y * pitch);
            for (int x = 0; x < W; x++)
                row[x] = ui.rgba[ui.buf[y * W + x]];
        }
        SDL_UnlockTexture(texture);
        SDL_RenderClear(renderer);
        require(SDL_RenderTexture(renderer, texture, nullptr, nullptr));
        require(SDL_RenderPresent(renderer));
    };
    soundInit();
    string audio;
    if (!testing && std::ifstream(o.data / "audio.txt") >> audio && audio == "off" && soundEnabled())
        soundToggle();
    ui.draw();
    present();
    if (testing)
        ui.testRun(o.gallery);
    while (!testing && ui.running) {
        Uint64 start = SDL_GetTicks();
        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_EVENT_QUIT)
                ui.running = false;
            if (e.type == SDL_EVENT_KEY_DOWN && !e.key.repeat) {
                if (e.key.key == SDLK_F11)
                    SDL_SetWindowFullscreen(win, !(SDL_GetWindowFlags(win) & SDL_WINDOW_FULLSCREEN));
                else
                    ui.key(e.key.key);
                ui.draw();
            }
            if (e.type == SDL_EVENT_MOUSE_MOTION || e.type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
                SDL_ConvertEventToRenderCoordinates(renderer, &e);
                if (e.type == SDL_EVENT_MOUSE_MOTION) {
                    ui.mx = int(e.motion.x);
                    ui.my = int(e.motion.y);
                } else {
                    if (e.button.button == SDL_BUTTON_LEFT)
                        ui.click(int(e.button.x), int(e.button.y));
                    if (e.button.button == SDL_BUTTON_RIGHT)
                        ui.key(SDLK_ESCAPE);
                    ui.draw();
                }
            }
        }
        constexpr Uint64 interval[] = {0, 2100, 850, 240};
        if (ui.speed && SDL_GetTicks() - ui.lastDay >= interval[ui.speed])
            ui.days(1);
        ui.draw();
        present();
        auto elapsed = SDL_GetTicks() - start;
        if (elapsed < 33)
            SDL_Delay(Uint32(33 - elapsed));
    }
    soundClose();
    SDL_DestroyTexture(texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(win);
    return 0;
}
} // namespace
int main(int argc, char **argv) {
    int result = 1;
    try {
        result = run(parse(argc, argv));
    } catch (const std::exception &e) {
        std::cerr << "Cintel: " << e.what() << "\n";
    }
    SDL_Quit();
    return result;
}
