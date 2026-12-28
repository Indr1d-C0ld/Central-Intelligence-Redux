// CI-06. Eseguire dalla radice con bash tests/qa_verifica.sh.
// Le sole scritture riguardano il profilo temporaneo di QA e i risultati.
#include "ui.hpp"
#include "simboli_carta.hpp"
#include <cassert>
#include <iostream>
#include <memory>
#include <set>
#include <algorithm>
using namespace ci;
using std::cout;
constexpr char tmp[]="qa/prove/profilo/";
string readFile(fs::path p) {
    std::ifstream in(p, std::ios::binary);
    assert(in.good());
    return string(std::istreambuf_iterator<char>(in), {});
}
string dump(const World &w, string name = "controllo.sav") {
    string path=tmp+name;
    assert(w.save(path));
    return readFile(path);
}
void press(UI &u, string id) {
    u.draw();
    for(auto &b:u.buttons)
        if(b.id==id) {
            auto box=b.box;
            u.click(box.x+box.w/2, box.y+box.h/2);
            return;
        }
    throw std::runtime_error(id);
}
// CI-12D. I dati reali vengono conservati nella campagna. Le sei prove ai
// confini di classe usano una copia sandbox senza toccare i file di scenario.
void cartaTematica() {
    fs::create_directories("qa/prove/ci12d");
    auto app=std::make_unique<UI>();
    auto &u=*app;
    u.open("qa/rilascio/arte");
    u.data=tmp;
    int controlli=0, diverse=0, selezioni=0;
    for(bool en:{false,true}) for(bool lab:{false,true}) {
        Config c;
        c.sandbox=lab;
        u.world=World(c);
        u.lang(en);
        u.layer=u.dist=0;
        u.mx=u.my=-1;
        const auto rng=u.world.rng;
        auto punto=[&](int i) {
            const auto &d=u.world.districts.at(i);
            return std::pair{9+d.x*646/1000,58+d.y*379/1000};
        };
        auto foto=[&] {
            auto path=string("qa/prove/ci12d/")+(en?"en":"it")+(lab?"-lab-":"-campagna-");
            assert(u.capture(path+to_string(u.layer)+".bmp"));
        };
        auto sede=[&](int i) {
            auto [x,y]=punto(i);
            const int lx=i==24?394:491;
            for(int dy=-7;dy<=7;dy++) for(int dx=-7;dx<=7;dx++)
                assert(u.buf.at((y+dy)*960+x+dx)==u.buf.at((99+dy)*960+lx+dx));
        };
        u.draw();
        foto();
        for(int livello=0;livello<4;livello++) {
            assert(u.layer==livello);
            const int minimo[]={0,40,41,40}, alto[]={0,55,61,60};
            const int colori[][3]={{0,0,0},{red,11,cyan},{green,gold,red},{red,gold,green}};
            auto classe=[&](int v){return int(v>=minimo[livello])+int(v>=alto[livello]);};
            auto valore=[&](const District &d){return livello==1?d.support:livello==2?d.tension:d.services;};
            auto forma=[&](int x,int y,int gruppo) {
                for(int n=0;n<121;n++) {
                    const auto ink=ci::simboliCarta[gruppo][n];
                    if(!ink) continue;
                    const int indice=ink==1?0:ink==2?colori[livello][gruppo]:ivory;
                    assert(u.buf.at((y-5+n/11)*960+x-5+n%11)==indice);
                }
            };
            auto verifica=[&] {
                if(!livello) { sede(24); sede(6); return; }
                for(int k=0;k<3;k++) forma(391+87*k,99,k);
                for(int i=0;i<26;i++) {
                    auto [x,y]=punto(i);
                    auto d=u.world.report(i);
                    forma(x,y,classe(valore(d)));
                    controlli++;
                }
            };
            u.draw();
            foto();
            verifica();
            int scarti=0;
            if(livello && !lab) {
                for(int i=0;i<26;i++) {
                    const int reale=valore(u.world.districts[i]), stimato=valore(u.world.report(i));
                    scarti+=classe(reale)!=classe(stimato);
                }
                assert(scarti>0);
                if(!en) diverse+=scarti;
            }
            // Selezione e passaggio del puntatore su un altro centro.
            for(int i=0;i<26;i++) {
                auto [x,y]=punto(i);
                u.click(x,y);
                assert(u.dist==i);
                auto [hx,hy]=punto((i+7)%26);
                u.mx=hx;u.my=hy;
                u.draw();
                verifica();
                ++selezioni;
                for(auto &b:u.buttons) if(b.id.empty() && b.box.h==13 && b.box.x<655) {
                    const auto &r=b.box;
                    assert(r.x+r.w<379 || r.x>645 || r.y+r.h<87 || r.y>127);
                    for(int j=0;j<26;j++) {
                        auto [cx,cy]=punto(j);
                        const int rad=!livello&&(j==24||j==6)?7:5;
                        assert(r.x+r.w<cx-rad || r.x>cx+rad || r.y+r.h<cy-rad || r.y>cy+rad);
                    }
                }
            }
            u.mx=u.my=-1;
            u.dist=0;
            if(livello && lab) {
                const auto salvi=u.world.districts;
                for(int n:{0,minimo[livello]-1,minimo[livello],alto[livello]-1,alto[livello],100}) {
                    for(auto &d:u.world.districts) d.support=d.tension=d.services=n;
                    u.draw();
                    verifica();
                }
                u.world.districts=salvi;
            }
            u.key(SDLK_M);
            u.draw();
        }
        assert(u.layer==0);
        for(int n:{3,2,1,0}) {
            press(u,"layer"+to_string(n));
            assert(u.layer==n);
        }
        assert(u.world.rng==rng && u.world.day==1);
    }
    cout<<"Carta | "<<selezioni<<" selezioni | "<<controlli<<" simboli verificati | "
        <<diverse<<" classi stimate differenti dai dati reali sui 78 valori della campagna.\n";
}

void interfaccia() {
    fs::create_directories(tmp);
    auto ui=std::make_unique<UI>();
    auto &u=*ui;
    u.data=tmp;
    u.open("qa/rilascio/arte");
    auto &w=u.world;
    u.lang(false);
    assert(w.people.size()==1360 && w.agents.size()==27 && w.districts.size()==26 && actions().size()==14);
    assert(w.districts.at(24).name=="Estanchias Goucho" && w.districts.at(6).name=="Nueva Laguana");
    assert(w.people[1].district==6 && w.offer(0,9,6).allowed && !w.offer(0,9,24).allowed);
    assert(w.offer(2,10,6).reason.find("Estanchias Goucho")!=string::npos);
    u.key(SDLK_LEFT); assert(u.dist==25); u.key(SDLK_RIGHT); assert(u.dist==0);
    for(int k=1;k<=3;k++) {u.key(SDLK_0+k); assert(u.speed==k);}
    u.key(SDLK_SPACE); assert(!u.speed);
    for(auto [k,p]:std::vector<std::pair<SDL_Keycode,Page>>{
        {SDLK_F1,Page::Help},{SDLK_I,Page::Local},{SDLK_D,Page::Brief},{SDLK_O,Page::Orders},
        {SDLK_P,Page::People},{SDLK_A,Page::Agents},{SDLK_T,Page::Trends},{SDLK_F,Page::File},
        {SDLK_N,Page::Setup},{SDLK_R,Page::Log}}) {
        u.key(SDLK_SPACE); u.key(k); u.draw(); assert(u.page==p && !u.speed);
        u.key(SDLK_ESCAPE); assert(u.page==Page::Map);
    }
    press(u,"place0"); press(u,"agents"); press(u,"agent0"); press(u,"give"); press(u,"op0");
    auto o=w.offer(0,0,0);
    assert(w.agents.at(0).name=="Irene Alba" && o.allowed && o.cost==3 && o.days==2 && o.risk==9);
    press(u,"confirm");
    assert(w.budget==117 && w.day==1 && w.agents[0].busy==2 && !w.offer(1,0,0).allowed);
    u.key(SDLK_C);
    cout<<"G1 dopo l'ordine | saldo "<<w.budget<<" | storico "<<w.history.back().budget<<"\n";
    auto csv=readFile(u.data/"cronologia.csv");
    cout<<csv;
    assert(w.history.back().budget==117 && csv.find(",117,")!=string::npos);
    if(fs::exists("qa/prove/precedente.sav")) {
        World vecchio;
        assert(vecchio.load("qa/prove/precedente.sav") && vecchio.budget==117 && vecchio.history.back().budget==117);
        cout<<"Anche il salvataggio pregresso ha la cronologia aggiornata a 117.\n";
    }
    u.key(SDLK_F5);
    auto orig=readFile(u.data/"partita1.sav"); assert(orig.starts_with("SAO_3 "));
    u.key(SDLK_RETURN); u.key(SDLK_RETURN);
    assert(w.day==3 && w.districts[0].intel==99 && w.agents[0].action==-1);
    auto continuous=dump(w);
    u.key(SDLK_L); u.key(SDLK_F9);
    assert(w.day==1 && u.en && w.english && readFile(u.data/"lingua.txt")=="en");
    assert(w.log.back().text.find("Observation")!=string::npos);
    u.key(SDLK_RETURN); u.key(SDLK_RETURN); u.key(SDLK_L);
    assert(!w.english && readFile(u.data/"lingua.txt")=="it" && continuous==dump(w));
    // Simula un file incompleto, alla fine reinstalla i dati di prova integri.
    for(size_t n:{size_t(0),size_t(12),orig.size()/2,orig.size()-1}) {
        std::ofstream(u.data/"partita1.sav",std::ios::binary)<<orig.substr(0,n);
        u.key(SDLK_F9); assert(u.toast=="Errore di archivio" && dump(w)==continuous);
    }
    std::ofstream(u.data/"partita1.sav",std::ios::binary)<<orig;
    u.key(SDLK_L); u.key(SDLK_F9);
    assert(w.day==1 && w.agents[0].busy==2);
    u.key(SDLK_N); press(u,"sandbox"); press(u,"start"); press(u,"continue");
    assert(w.config.sandbox && w.day==1);
    assert(w.order(0,0,1)); auto was=dump(w);
    u.key(SDLK_B); u.draw();
    assert(u.comparisons.size()==4 && dump(w)==was);
    u.key(SDLK_S); assert(readFile(u.data/"audio.txt")=="off" && !soundEnabled());
    u.key(SDLK_S); assert(readFile(u.data/"audio.txt")=="on" && soundEnabled());
    setEnglish(false);
    cout<<"Prima partita, lingue, F5/F9, file troncati e quattro rami senza mutazioni superati.\n";
}
// CI-09C. Partire anche da una crisi avanzata permette di rilevare
// un eventuale conteggio del giorno iniziale o di un picco precedente.
void confrontoUI() {
    Config cfg;
    string msg;
    assert(readConfig("scenari/crisi.cfg",cfg,msg));
    auto app=std::make_unique<UI>();
    auto &u=*app;
    u.open("qa/rilascio/arte");
    u.data=tmp;
    for(bool en:{false,true}) {
        for(int inizio:{1,67}) {
            u.world=World(cfg);
            u.lang(en);
            u.world.advance(inizio-1);
            if(inizio>1) {
                assert(u.world.stats().displaced>0);
                assert(u.world.order(0,0,1));
            }
            const auto partenza=dump(u.world);
            u.openPage(Page::Map);
            u.key(SDLK_B);
            for(int giorni:{7,30,90}) {
                press(u,"period"+to_string(giorni));
                u.draw();
                assert(u.page==Page::Compare && u.comparisons.size()==4 && u.period==giorni);
                assert(dump(u.world)==partenza);
                for(int p=0;p<4;p++) {
                    World copia=u.world;
                    int somma=0,picco=0,primo=0;
                    for(int i=1;i<=giorni;i++) {
                        simulate(copia,1,Policy(p));
                        const int attuali=int(std::count_if(copia.people.begin(),copia.people.end(),
                            [](const Person &a){ return a.displacedDays>0; }));
                        somma+=attuali;
                        if(attuali>picco) { picco=attuali; primo=inizio+i; }
                    }
                    const auto &b=u.comparisons.at(p);
                    const auto &d=b.displacement;
                    assert(b.final.day==inizio+giorni && b.final.displaced==copia.stats().displaced);
                    assert(d.days==giorni && d.personDays==somma && d.peak==picco && d.peakDay==primo);
                }
                string file="qa/prove/ci09c/ui-"+string(en?"en":"it")+"-"+to_string(inizio)+"-"+to_string(giorni)+".bmp";
                assert(u.capture(file));
            }
        }
    }
    setEnglish(false);
    cout<<"UI confronto | 48 rami verificati sui singoli abitanti | 2 lingue, partenze G1/G67, durate 7/30/90 | stato invariato.\n";
}
void esperimenti() {
    string err;
    for(int i=0;i<2;++i) {
        Config c;
        assert(readConfig(i?"scenari/ospedale.cfg":"scenari/controllo.cfg",c,err));
        World w(c);
        int valori[][3]={{75,34,58},{69,33,66},{71,37,71},{15,34,56},{29,51,65},{66,36,70}};
        int fase=0;
        for(int day:{1,8,31}) {
            w.advance(day-w.day);
            auto &atteso=valori[3*i+fase++];
            assert(w.districts[1].services==atteso[0] && w.districts[1].tension==atteso[1] && w.stats().services==atteso[2]);
        }
    }
    for(unsigned seed=1994;seed<2014;seed++) {
        Config c; c.seed=seed; c.sandbox=true;
        World w(c);
        auto o=w.offer(1,7,0); assert(w.order(1,7,0)); w.advance(o.days);
        if(w.pending.empty()) continue;
        auto event=w.pending.at(0); assert(event.action==-1 && event.due>=w.day+5 && event.due<=w.day+10);
        World r; assert(w.save(string(tmp)+"effetto.sav") && r.load(string(tmp)+"effetto.sav"));
        cout<<"Voci | seme "<<seed<<" | giorno "<<w.day<<" | effetto al giorno "<<event.due<<"\n";
        w.advance(event.due-w.day); r.advance(event.due-r.day);
        assert(w.pending.empty() && dump(r)==dump(w));
        for(auto &e:w.log) if(e.day==event.due && (e.text.find("Smentita")!=string::npos || e.text.find("attenua")!=string::npos)) {
            cout<<e.text<<"\n";
            return;
        }
    }
    assert(false);
}
void laboratorio() {
    Config cfg; string msg;
    assert(readConfig("scenari/crisi.cfg",cfg,msg));
    long long passaggi=0,unita=0,rientri=0,civili=0;
    int maxSfollati=0;
    for(unsigned seed=8081;seed<8093;seed++) for(int p=0;p<4;p++) {
        cfg.seed=seed;
        World w(cfg);
        std::set<int> opinioni;
        bool ancheBisogni=false,ancheMemoria=false;
        for(int day=2;day<=120;++day) {
            simulate(w,1,Policy(p));
            std::array<int,26> presenti{},sfollati{};
            for(auto &a:w.people) {
                ++passaggi;
                ++presenti.at(a.district);
                sfollati.at(a.district)+=a.displacedDays>0;
                if(a.previous!=a.district) ++(a.unit?unita:civili);
                rientri+=(a.district==a.home && a.previous!=a.home && !a.displacedDays && a.memory>0);
                assert(a.need>=0 && a.need<=100 && a.memory>=-50 && a.memory<=50 && a.loyalty>=0 && a.loyalty<=100);
                ancheBisogni|=a.need>0;
                ancheMemoria|=a.memory!=0;
                if(day==120) opinioni.insert(a.opinion);
            }
            int tot=0;
            for(int i=0;i<26;i++) {
                auto &d=w.districts[i];
                assert(d.population==presenti[i] && d.displaced==sfollati[i]);
                assert(d.supply>=0 && d.supply<=100 && d.services>=0 && d.services<=100);
                tot+=d.population;
            }
            assert(w.budget>=0 && tot==1360 && w.history.back().day==day && w.log.size()<=512 && w.outcome.empty());
            maxSfollati=std::max(maxSfollati,w.stats().displaced);
        }
        assert(ancheBisogni && ancheMemoria && opinioni.size()>1 && w.log.size()>2);
        World r;
        assert(w.save(string(tmp)+"lab.sav") && r.load(string(tmp)+"lab.sav") && dump(w)==dump(r));
    }
    assert(unita>0 && civili>0 && maxSfollati>0 && rientri>0);
    cout<<"Laboratorio | verifiche persona-giorno "<<passaggi<<" | movimenti unità "<<unita<<" | altri movimenti "<<civili<<" | rientri con memoria positiva "<<rientri<<" | massimo sfollati "<<maxSfollati<<"\n";
}
void campagne() {
    std::ofstream out("qa/esiti/campagne.csv");
    out<<"classe,seme,giorno_primo_esito,vittoria,transizioni_g120,patti_g120,fiducia_g120,servizi_g120\n";
    int completate=0;
    for(int k=1;k<=3;k++) {
        int vittorie=0;
        for(unsigned n=8081;n<8101;n++) {
            Config cfg; cfg.difficulty=k; cfg.seed=n;
            World w(cfg); int t=0,primo=0;
            while(w.day<120) {
                auto prev=w.president; auto r=w.rival;
                simulate(w,1,Policy::Opposition);
                if(w.transitions!=t) {
                    assert(w.president==r && w.rival==prev && w.transitions==t+1);
                    ++t;
                }
                if(!primo && !w.outcome.empty()) {
                    primo=w.day;
                    if(w.outcome.starts_with("Mandato riuscito")) {
                        assert(w.stableDays==10 && w.oppositionRules && w.legitimacy>=35 && w.stats().services>=35 && w.trust>=45 && w.stats().pacts>=3);
                        ++vittorie;
                    } else assert(primo==120 && w.outcome.starts_with("Mandato scaduto"));
                }
            }
            assert(primo);
            auto s=w.stats();
            out<<k<<','<<n<<','<<primo<<','<<w.outcome.starts_with("Mandato riuscito")<<','<<t<<','<<s.pacts<<','<<w.trust<<','<<s.services<<'\n';
            auto esito=w.outcome;
            w.advance(20);
            assert(w.day==140 && w.outcome==esito);
            completate+=t>0;
        }
        cout<<"Classe "<<k<<" | vittorie "<<vittorie<<"/20\n";
    }
    cout<<"Campagne con almeno una transizione "<<completate<<"/60\n";
}
int main(int argc,char **argv) {
    assert(SDL_Init(SDL_INIT_VIDEO));
    soundInit();
    if(argc>2 && string(argv[1])=="effetto") {
        assert(soundEnabled());
        int id=std::stoi(argv[2]);
        if(id==-1) soundToggle();
        soundPlay(id==-1?1:id);
        SDL_Delay(350);
        soundClose(); SDL_Quit();
        return 0;
    }
    bool muto=argc>1 && string(argv[1])=="muto";
    assert(soundEnabled()!=muto);
    for(int i=0;i<7;i++) soundPlay(i);
    if(muto) {
        soundToggle();assert(!soundEnabled());cout<<"Avvio silenzioso e audio indisponibile gestiti.\n";
    } else {
        interfaccia();
        cartaTematica();
        confrontoUI();
        esperimenti();
        laboratorio();
        campagne();
    }
    soundClose(); SDL_Quit();
}
