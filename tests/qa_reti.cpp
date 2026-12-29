// CI-10C. Prove indipendenti sul selettore, gli archivi e gli abitanti.
// Tutti gli archivi sono creati in una directory riservata al collaudo.
#include "ui.hpp"
#include "icone_legami.hpp"
#include <algorithm>
#include <cassert>
#include <cstdlib>
#include <iostream>
#include <memory>
#include <numeric>
#include <set>
#include <tuple>

namespace {
using namespace ci;
const fs::path dati = "qa/prove/ci10c";

string leggi(const fs::path &file) {
    std::ifstream in(file, std::ios::binary);
    assert(in.good());
    return string(std::istreambuf_iterator<char>(in), {});
}
string salva(const World &w, string nome) {
    const auto percorso = (dati / nome).string();
    assert(w.save(percorso));
    const auto bytes = leggi(percorso);
    assert(bytes.starts_with(w.config.provenance ? "SAO_8 " : w.config.coordination ? "SAO_7 " : w.config.households ? "SAO_6 " : w.config.contacts ? "SAO_5 " : "SAO_3 "));
    return bytes;
}
void equivalenza(const World &a, const World &b) {
    assert(a.people.size()==b.people.size() && a.rng==b.rng && a.day==b.day);
    assert(a.config.coordination==b.config.coordination);
    assert(a.journalStart==b.journalStart && a.config.households==b.config.households);
    for(size_t i=0;i<a.people.size();i++) {
        const auto &p=a.people[i], &q=b.people[i];
        assert(p.household==q.household && p.householdBias==q.householdBias);
        assert(p.earlierEvacuations==q.earlierEvacuations && p.evacuations==q.evacuations);
        assert(p.contacts==q.contacts && p.influence==q.influence && p.returnBias==q.returnBias);
        assert(p.opinion==q.opinion && p.district==q.district && p.loyalty==q.loyalty);
    }
    World copia=b;
    copia.setEnglish(a.english);
    assert(salva(a,"a.sav")==salva(copia,"b.sav"));
}
void fileDiProva(bool en) {
    setEnglish(en);
    Config c;
    string err;
    assert(readConfig("scenari/crisi.cfg",c,err) && !c.contacts);
    World a(c);
    // Ordine registrato dal programma distribuito prima del ciclo 2.
    assert(a.order(3,0,6));
    const auto classico=salva(a,"classico.sav");
    const auto originale=dati/"precedente"/(en?"en":"it")/"test-ui"/"partita1.sav";
    if(fs::exists(originale)) assert(leggi(originale)==classico);
    const auto temp=dati/"temporaneo.cfg";
    fs::copy_file("scenari/legami.cfg",temp,fs::copy_options::overwrite_existing);
    assert(readConfig(temp.string(),c,err) && c.contacts);
    World b(c);
    b.advance(42);
    assert(b.order(0,0,1));
    const auto rete=salva(b,"rete.sav");
    assert(fs::remove(temp));
    World ripresa;
    ripresa.setEnglish(!en);
    // Nessuno scenario presente nella directory di lavoro durante il caricamento.
    const auto origine=fs::current_path();
    const auto sito=fs::absolute(dati);
    fs::create_directories(sito/"vuota");
    fs::current_path(sito/"vuota");
    assert(ripresa.load((sito/"rete.sav").string()));
    fs::current_path(origine);
    assert(ripresa.english!=en && ripresa.config.contacts);
    equivalenza(b,ripresa);
    b.advance(48);
    ripresa.advance(48);
    equivalenza(b,ripresa);
    const auto prima=salva(ripresa,"prima.sav");
    for(const auto &file : {classico,rete}) {
        for(auto n : {size_t(0),file.size()/2,file.size()-1}) {
            std::ofstream(dati/"incompleto.sav",std::ios::binary)<<file.substr(0,n);
            assert(!ripresa.load((dati/"incompleto.sav").string()));
            assert(prima==salva(ripresa,"dopo.sav"));
        }
    }
    assert(ripresa.load((dati/"classico.sav").string()));
    assert(!ripresa.config.contacts && ripresa.english!=en);
    a.advance(48);
    ripresa.advance(48);
    equivalenza(a,ripresa);
    assert(ripresa.load((dati/"rete.sav").string()) && ripresa.config.contacts);
    std::cout<<"Archivi "<<(en?"EN → IT":"IT → EN")<<" | SAO_3 e SAO_5 | ripresa 48 giorni, file troncati e scenario assente superati.\n";
}

Button *cerca(UI &u, const string &id) {
    for(auto &b:u.buttons) if(b.id==id) return &b;
    return nullptr;
}
void premi(UI &u,const string &id) {
    u.draw();
    auto *b=cerca(u,id);
    if(!b) throw std::runtime_error("Manca il comando "+id);
    auto r=b->box;
    u.click(r.x+r.w/2,r.y+r.h/2);
    u.draw();
}
void selettore(bool en) {
    auto app=std::make_unique<UI>();
    auto &u=*app;
    u.data=dati;
    u.open("qa/rilascio/arte");
    u.lang(en);
    u.key(SDLK_N);
    u.draw();
    assert(!u.setup.contacts && !cerca(u,"contacts"));
    premi(u,"sandbox");
    assert(!u.setup.contacts && cerca(u,"contacts"));
    for(size_t i=0;i<u.buttons.size();++i) {
        u.key(SDLK_TAB);
        if(u.buttons.at(u.focus).id=="contacts") break;
    }
    assert(u.buttons.at(u.focus).id=="contacts");
    u.key(SDLK_RETURN);
    u.draw();
    assert(u.setup.contacts && !u.world.config.contacts);
    assert(u.capture(dati/(en?"selettore-en.bmp":"selettore-it.bmp")));
    u.key(SDLK_ESCAPE);
    assert(!u.world.config.contacts && !u.world.config.sandbox);
    u.key(SDLK_N);
    premi(u,"sandbox");
    assert(!u.setup.contacts);
    premi(u,"contacts");
    premi(u,"defaults");
    assert(!u.setup.contacts);
    premi(u,"sandbox");
    premi(u,"contacts");
    premi(u,"start");
    premi(u,"continue");
    assert(u.world.config.contacts && u.world.config.sandbox);
    assert(u.capture(dati/(en?"rete-en.bmp":"rete-it.bmp")));
    u.days(35);
    u.key(SDLK_F5);
    assert(leggi(dati/"partita1.sav").starts_with("SAO_5 "));
    World prima=u.world;
    u.key(SDLK_L);
    u.days(2);
    u.key(SDLK_F9);
    assert(u.world.config.contacts && u.world.english!=en);
    equivalenza(prima,u.world);
    u.key(SDLK_N);
    u.draw();
    assert(u.setup.contacts);
    premi(u,"campaign");
    assert(!u.setup.contacts && !cerca(u,"contacts"));
    premi(u,"start");
    premi(u,"continue");
    assert(!u.world.config.contacts && !u.world.config.sandbox);
    u.key(SDLK_F5);
    assert(leggi(dati/"partita1.sav").starts_with("SAO_3 "));
    std::cout<<"Selettore "<<(en?"EN":"IT")<<" | Tab, Invio, Esc, mouse, reset, attivazione, F5/L/F9 e campagna superati.\n";
}

// CI-11D. Usa la lista effettiva dei comandi e aziona Tab e Invio.
void tastiera(UI &u, const string &id) {
    u.draw();
    for(size_t n=0;n<u.buttons.size();++n) {
        u.key(SDLK_TAB);
        if(u.buttons.at(u.focus).id==id) {
            u.key(SDLK_RETURN);
            u.draw();
            return;
        }
    }
    throw std::runtime_error("Tab non raggiunge "+id);
}

// Confronta gli indici dei glifi previsti con quelli esposti a video.
void scritta(const UI &u, const string &s, int y, int colore, int taglia=1, int x0=438, int x1=839) {
    for(int x=x0;x+u.width(s,taglia)<=x1;++x) {
        int inizio=x;
        bool ok=true;
        for(auto c:s) {
            const auto &g=u.glyphs[taglia][static_cast<unsigned char>(c)];
            for(int j=0;j<26 && ok;j++)
                for(int i=0;i<g.width && ok;i++)
                    if((g.rows[j][i/8] & (128>>(i%8))) && u.buf.at((y+j)*W+inizio+i)!=colore) ok=false;
            if(!ok) break;
            inizio+=g.width;
        }
        if(ok) return;
    }
    throw std::runtime_error("Dato mancante a video "+s);
}

// CI-22C. L'informazione deve essere leggibile anche senza il codice colore.
void controllaLettura(const UI &u,int indice) {
    assert(u.showContinuity && u.continuityDay==indice);
    const auto &r=u.continuity.at(u.continuityDist).days.at(indice);
    scritta(u,u.t("Giorno ","Day ")+to_string(u.world.day+indice+1),394,ivory,3,40,282);
    scritta(u,u.t("Oggi +","Today +")+to_string(indice+1),425,cyan,2,40,282);
    scritta(u,to_string(r.services),392,gold,4,402,474);
    scritta(u,to_string(r.police),392,gold,4,593,657);
    scritta(u,to_string(r.garrison),392,gold,4,850,914);
    string soglia=r.services<40?u.t("Sotto 40","Below 40"):
        r.services==40?u.t("Sulla soglia 40","At threshold 40"):u.t("Sopra 40","Above 40");
    scritta(u,soglia,425,ivory,2,280,500);
    string presenza=r.police?(r.garrison?u.t("Entrambi presenti","Both present"):u.t("Solo polizia","Police only")):
        (r.garrison?u.t("Solo guarnigioni","Garrisons only"):u.t("Entrambi assenti","Both absent"));
    scritta(u,presenza,425,ivory,2,500,921);
    assert(u.buf.at(136*W+164+25*indice)==ivory);
}
void lettura(UI &u,bool en) {
    assert(u.continuityDay==-1 && !cerca(u,"cnotes"));
    const auto tasto=[&](auto k){u.key(k);u.draw();};
    premi(u,"cday9");
    controllaLettura(u,9);
    const auto &r=u.continuity.at(6).days.at(9);
    assert(r.services==50 && !r.police && !r.garrison);
    assert(u.capture(u.data/(en?"lettura-en.bmp":"lettura-it.bmp")));
    tasto(SDLK_L);
    assert(u.world.english!=en);
    controllaLettura(u,9);
    tasto(SDLK_L);
    tasto(SDLK_RIGHT);
    assert(u.continuityDist==7);
    controllaLettura(u,9);
    tasto(SDLK_LEFT);
    assert(u.continuityDist==6);
    tasto(SDLK_N);
    assert(u.continuityDay==-1);
    tasto(SDLK_UP);
    controllaLettura(u,0);
    tasto(SDLK_UP);
    controllaLettura(u,1);
    assert(u.continuity[6].days[1].services==40);
    tasto(SDLK_DOWN);
    tasto(SDLK_DOWN);
    controllaLettura(u,0);
    premi(u,"cnotes");
    tasto(SDLK_DOWN);
    controllaLettura(u,0);
    // Clic effettivi dall'estremo alto sinistro a quello basso destro.
    for(int j=0;j<30;++j) {
        u.click(164+j*25+(j%2?24:0),j%2?332:136);
        u.draw();
        controllaLettura(u,j);
    }
    tasto(SDLK_UP);
    controllaLettura(u,29);
    tasto(SDLK_ESCAPE);
    assert(!u.showContinuity && u.page==Page::Local && u.dist==6);
    premi(u,"continuity");
    assert(u.continuityDay==-1);
}

// CI-21C. Dalla carta all'anteprima e ritorno al centro iniziale.
void continuita(bool en) {
    auto app=std::make_unique<UI>();
    auto &u=*app;
    u.data="qa/prove/ci21c";
    fs::create_directories(u.data);
    u.open("qa/rilascio/arte");
    u.lang(en);
    int stime=0;
    for(int i=0;i<26;++i) {
        u.select(i);
        u.key(SDLK_I); u.draw();
        assert(u.page==Page::Local && !cerca(u,"continuity"));
        int servizi=u.world.report(i).services;
        stime+=servizi!=u.world.districts[i].services;
        scritta(u,pc(servizi),239,green,1,395,450);
    }
    assert(stime);
    for(string nome:{"crisi","legami","nuclei","presidi"}) {
        Config c;
        string err;
        assert(readConfig("scenari/"+nome+".cfg",c,err));
        World prima(c);
        u.world=prima;
        u.select(6);
        u.layer=1;
        u.key(SDLK_I);
        tastiera(u,"continuity");
        assert(u.showContinuity && !u.speed && u.continuityDist==6);
        if(c.coordination) assert(u.capture(u.data/(en?"continuita-en.bmp":"continuita-it.bmp")));
        if(c.coordination) lettura(u,en);
        const auto finestre=prima.serviceOutlook();
        for(int k=0;k<26;++k) {
            int d=(k+6)%26;
            assert(u.continuityDist==d && u.continuity==finestre);
            const auto &s=finestre[d];
            scritta(u,u.t("Servizi   ","Services   ")+to_string(prima.districts[d].services),82,ivory,1,230,420);
            scritta(u,u.t("Proiezione   /   Giorni 2 - 31","Projection   /   Days 2 - 31"),112,gold,1,35,490);
            scritta(u,to_string(s.lowDays),354,gold,2,260,310);
            scritta(u,to_string(s.longest),354,gold,2,560,610);
            scritta(u,to_string(s.uncovered),354,gold,2,860,910);
            for(int j=0;j<30;++j) {
                int x=176+j*25;
                const auto &r=s.days.at(j);
                scritta(u,to_string(r.services),256,ivory,0,x-12,x+12);
                scritta(u,to_string(r.police),276,cyan,0,x-12,x+12);
                scritta(u,to_string(r.garrison),296,green,0,x-12,x+12);
                scritta(u,to_string(j+1),316,muted,0,x-12,x+12);
            }
            premi(u,"cnext");
        }
        assert(u.continuityDist==6);
        tastiera(u,"cprev");
        assert(u.continuityDist==5);
        u.key(SDLK_RIGHT);
        assert(u.continuityDist==6);
        u.key(SDLK_LEFT);
        assert(u.continuityDist==5);
        u.key(SDLK_ESCAPE); u.draw();
        assert(!u.showContinuity && u.page==Page::Local && u.dist==6);
        premi(u,"continuity");
        premi(u,"cnext");
        tastiera(u,"cback");
        assert(!u.showContinuity && u.page==Page::Local && u.dist==6);
        equivalenza(prima,u.world);
        assert(u.world.order(1,2,6));
        prima=u.world;
        premi(u,"continuity");
        const auto ordini=prima.serviceOutlook();
        assert(u.continuity==ordini);
        u.key(SDLK_F5);
        u.key(SDLK_L); u.draw();
        assert(u.world.english!=en && u.showContinuity && u.continuity==ordini);
        u.key(SDLK_F9);
        assert(u.page==Page::Map && !u.showContinuity && u.world.english!=en);
        equivalenza(prima,u.world);
        u.select(6); u.key(SDLK_I); u.draw();
        premi(u,"continuity");
        assert(u.continuity==ordini);
        u.key(SDLK_L);
        u.select(6);
        if(c.coordination) for(int n:{29,7,1}) {
            u.world.day=1000000-n;
            u.key(SDLK_I); u.draw();
            premi(u,"continuity");
            assert(u.continuityDay==-1 && !cerca(u,"cday"+to_string(n)));
            premi(u,"cday"+to_string(n-1));
            u.key(SDLK_UP); u.draw();
            controllaLettura(u,n-1);
            u.select(6);
        }
        u.world.day=1000000;
        u.key(SDLK_I); u.draw();
        assert(!cerca(u,"continuity"));
    }
    std::cout<<"Continuità "<<(en?"EN":"IT")<<" | 4 scenari, 26 centri, 30 colonne, lettura G11, stime, calendario e ripresa superati.\n";
}

// CI-15C. Nuclei utilizzabili solo con legami personali nel laboratorio.
// I cambi provvisori non devono toccare la partita già avviata.
void nuclei(bool en) {
    auto app=std::make_unique<UI>();
    auto &u=*app;
    u.data="qa/prove/ci15c";
    fs::create_directories(u.data);
    u.open("qa/rilascio/arte");
    u.lang(en);
    auto foto=[&](string nome) { assert(u.capture(u.data/(nome+(en?"-en.bmp":"-it.bmp")))); };
    const auto stato=salva(u.world,"prima-nuclei.sav");
    u.key(SDLK_N); u.draw();
    assert(!cerca(u,"households"));
    premi(u,"sandbox");
    assert(!cerca(u,"households"));
    tastiera(u,"contacts");
    assert(cerca(u,"households") && !u.setup.households);
    tastiera(u,"households");
    assert(u.setup.households==1);
    premi(u,"households");
    assert(u.setup.households==2);
    foto("selettore");
    premi(u,"households");
    assert(!u.setup.households);
    premi(u,"households");
    premi(u,"contacts");
    assert(!u.setup.households && !cerca(u,"households"));
    premi(u,"contacts");
    premi(u,"households");
    premi(u,"defaults");
    assert(!u.setup.households && !u.setup.contacts && !cerca(u,"households"));
    premi(u,"sandbox");
    premi(u,"contacts");
    premi(u,"households");
    premi(u,"campaign");
    assert(!u.setup.households && !u.setup.contacts && !cerca(u,"households"));
    premi(u,"sandbox");
    premi(u,"contacts");
    premi(u,"households");
    u.key(SDLK_ESCAPE);
    assert(stato==salva(u.world,"annullato-nuclei.sav"));
    for(int modo:{1,2}) {
        Config c;
        string errore;
        // I parametri iniziali sono identici fra i due rami.
        assert(readConfig("scenari/legami.cfg",c,errore));
        u.world=World(c);
        u.select(0);
        u.key(SDLK_N);
        for(int i=0;i<modo;++i) tastiera(u,"households");
        premi(u,"start");
        premi(u,"continue");
        assert(u.world.config.households==modo && u.world.config.contacts);
        u.days(60);
        u.key(SDLK_F5);
        assert(leggi(u.data/"partita1.sav").starts_with("SAO_6 "));
        World prima=u.world;
        u.key(SDLK_L);
        u.days(2);
        u.key(SDLK_F9);
        assert(u.en!=en && u.world.english!=en);
        equivalenza(prima,u.world);
        u.key(SDLK_L);
        const auto &p=u.world.people.at(21);
        assert(p.name=="Fabio Cruz" && p.householdBias==4 && p.returnBias==-10);
        assert(p.district==(modo==1?9:0) && p.displacedDays==(modo==1?41:0));
        premi(u,"place"+to_string(p.district));
        u.key(SDLK_P);
        if(modo==2) premi(u,"nextPeople");
        premi(u,"person1");
        assert(u.subject==21);
        tastiera(u,"ties");
        scritta(u,modo==1?u.t("Nuclei, solo osservazione","Households, observed only"):
                          u.t("Nuclei, incluso nel calcolo","Households, included in calculation"),396,cyan,0);
        scritta(u,u.t("+4 punti percentuali","+4 percentage points"),396,cyan,0);
        scritta(u,u.t("-10 punti percentuali","-10 percentage points"),375,gold);
        foto("fabio-"+to_string(modo));
        premi(u,"profile");
        premi(u,"journeys");
        scritta(u,modo==1?u.t("41 giorni","41 days"):u.t("40 giorni","40 days"),234,gold,0);
        foto("durata-"+to_string(modo));
        premi(u,"close");
        equivalenza(prima,u.world);
    }
    std::cout<<"Nuclei "<<(en?"EN":"IT")<<" | selettore, annullamento, reset, Fabio G61, archivio SAO_6 e cambio lingua superati.\n";
}

// CI-16C. Ricava la pagina dal distretto corrente senza ipotizzare un
// ordinamento diverso da quello usato nell'elenco Persone.
void profilo(UI &u,int id) {
    const auto &v=u.world.people;
    int d=v.at(id).district;
    u.select(d);
    u.key(SDLK_P);
    int indice=std::count_if(v.begin(),v.begin()+id,[d](const auto &p){return p.district==d;});
    for(int k=0;k<indice/12;++k) premi(u,"nextPeople");
    tastiera(u,"person"+to_string(indice%12));
    assert(u.subject==id && u.offset==indice/12*12);
    assert(!u.showTies && !u.showJourneys && !u.showHousehold);
}

// CI-19C. Si legge la scheda usando soltanto i pulsanti del profilo.
void previsioni(bool en) {
    auto app=std::make_unique<UI>();
    auto &u=*app;
    u.data="qa/prove/ci19c";
    fs::create_directories(u.data);
    u.open("qa/rilascio/arte");
    u.lang(en);
    // CI-20C. L'opzione è indipendente dai legami e si azzera in campagna.
    u.key(SDLK_N); u.draw();
    assert(!cerca(u,"coordination"));
    premi(u,"sandbox");
    tastiera(u,"coordination");
    assert(u.setup.coordination && !u.setup.contacts);
    premi(u,"contacts");
    premi(u,"contacts");
    assert(u.setup.coordination);
    premi(u,"campaign");
    assert(!u.setup.coordination && !cerca(u,"coordination"));
    premi(u,"sandbox");
    premi(u,"coordination");
    premi(u,"defaults");
    assert(!u.setup.coordination);
    premi(u,"coordination");
    premi(u,"start");
    premi(u,"continue");
    assert(u.world.config.coordination && !u.world.config.contacts);
    u.key(SDLK_F5);
    assert(leggi(u.data/"partita1.sav").starts_with("SAO_7 "));
    bool multipla=false;
    for(string nome:{"sao","crisi","legami","nuclei-controllo","nuclei","presidi"}) {
        Config c;
        string err;
        assert(readConfig("scenari/"+nome+".cfg",c,err));
        World prima(c);
        u.world=prima;
        for(int id:{0,1,4,9,21,165}) {
            profilo(u,id);
            const auto &p=prima.people.at(id);
            bool ammesso=c.sandbox && (p.roleId==3 || p.unit);
            assert(bool(cerca(u,"forecast"))==ammesso);
            if(!ammesso) continue;
            const auto pagina=u.offset;
            tastiera(u,"forecast");
            assert(u.showForecast && u.forecast==prima.forecastUnit(id) && !u.forecastPage && !u.speed);
            if(c.households && id==9)
                assert(u.capture(u.data/(nome+(en?"-en.bmp":"-it.bmp"))));
            const auto f=u.forecast;
            scritta(u,u.t("Proiezione del giorno 2","Projection for day 2"),108,gold,2,48,490);
            scritta(u,u.t("Tiro   ","Roll   ")+to_string(f.roll),249,cyan,2,490,720);
            scritta(u,u.t("Soglia   ","Threshold   ")+to_string(f.drive),249,cyan,2,650,905);
            scritta(u,prima.districts.at(f.destination).name,345,green,1,590,905);
            for(size_t j=0;j<f.places.size();++j) {
                if(j && j%7==0) {
                    multipla=true;
                    tastiera(u,"fnext");
                }
                assert(u.forecastPage==int(j/7));
                int colore=f.places[j]==f.preferred?gold:ivory, y=172+27*(j%7);
                if(f.coordinated) {
                    const auto yes=u.t("Sì","Yes");
                    scritta(u,to_string(f.peers[j]),y,ivory,1,205,245);
                    scritta(u,f.backtrack[j]?yes:"No",y,f.backtrack[j]?gold:muted,1,248,315);
                    scritta(u,f.emergency[j]?yes:"No",y,f.emergency[j]?cyan:muted,1,319,405);
                    int costo=f.emergency[j]?0:std::min(12,4*f.peers[j])+8*f.backtrack[j];
                    scritta(u,to_string(-costo),y,costo?red:muted,1,412,480);
                    scritta(u,to_string(f.scores[j]),y,colore,1,481,540);
                    continue;
                }
                scritta(u,prima.districts.at(f.places[j]).name,y,colore,1,155,412);
                scritta(u,to_string(f.scores[j]),y,colore,1,415,466);
            }
            assert(!cerca(u,"fnext"));
            while(u.forecastPage) premi(u,"fprev");
            assert(!cerca(u,"fprev"));
            u.key(SDLK_ESCAPE);
            u.draw();
            assert(!u.showForecast && u.page==Page::People && u.subject==id && u.offset==pagina);
            premi(u,"forecast");
            tastiera(u,"profile");
            assert(!u.showForecast && u.subject==id && u.offset==pagina);
            equivalenza(prima,u.world);
        }
        if(!c.sandbox) continue;
        profilo(u,9);
        premi(u,"forecast");
        auto projection=u.forecast;
        u.key(SDLK_F5);
        u.key(SDLK_L);
        u.draw();
        assert(u.showForecast && u.forecast==projection && u.world.english!=en);
        scritta(u,u.t("Proiezione del giorno 2","Projection for day 2"),108,gold,2,48,490);
        u.key(SDLK_F9);
        assert(u.page==Page::Map && !u.showForecast && u.world.english!=en);
        equivalenza(prima,u.world);
        profilo(u,9);
        premi(u,"forecast");
        assert(u.forecast==projection);
        premi(u,"close");
        u.days(1);
        assert(u.world.people.at(9).district==projection.destination);
        prima.advance();
        equivalenza(prima,u.world);
        u.key(SDLK_L);
    }
    assert(multipla);
    std::cout<<"Previsioni "<<(en?"EN":"IT")<<" | visibilità, pagine, glifi, mouse, tastiera, F5/L/F9 e avanzamento superati.\n";
}

// Ieri viene letto dalla copia del mondo ancora ferma alla sera prima.
// Confrontiamo separatamente i glifi delle due colonne, anche se il
// soggetto si trova nel medesimo distretto in entrambe le date.
void testoNucleo(UI &u,const World &ieri) {
    assert(u.showHousehold && !u.showTies && !u.showJourneys && !u.speed);
    assert(!cerca(u,"nextPeople") && cerca(u,"profile"));
    const auto &w=u.world;
    const auto &p=w.people.at(u.subject), &prima=ieri.people.at(u.subject);
    bool passato=w.day>1;
    auto firma=[](int v){return (v>=0?"+":"")+to_string(v);};
    scritta(u,w.config.households==1?u.t("Nuclei Osserva","Households Observe"):
                                      u.t("Nuclei Influenza","Households Influence"),110,gold,2,126,422);
    scritta(u,passato?u.t("IERI   G","YESTERDAY   D")+to_string(ieri.day):u.t("IERI   -","YESTERDAY   -"),
            144,muted,0,317,514);
    scritta(u,u.t("OGGI   G","TODAY   D")+to_string(w.day),144,muted,0,515,707);
    int riga=0,somma=0;
    for(int id=0;id<int(w.people.size());++id) {
        const auto &q=w.people[id], &q0=ieri.people[id];
        if(q.household!=p.household) continue;
        int y=166+43*riga++;
        bool me=id==u.subject;
        scritta(u,q.name,y+7,me?gold:ivory,1,128,310);
        if(me) {
            scritta(u,u.t("SOGGETTO","SUBJECT"),y+24,gold,0,128,308);
            assert(u.buf.at(y*W+117)==gold && u.buf.at(y*W+121)==24);
        }
        auto posizione=[&](const Person &persona,int x) {
            scritta(u,w.districts.at(persona.district).name,y+7,ivory,1,x,x+195);
            scritta(u,persona.displacedDays?u.t("Sfollato","Displaced"):u.t("Non sfollato","Not displaced"),
                    y+24,persona.displacedDays?red:green,0,x,x+195);
        };
        if(passato) {
            assert(q.previous==q0.district);
            assert((q.displacedDays>1 || q.activityId==10)==(q0.displacedDays>0));
            posizione(q0,317);
        } else scritta(u,u.t("Nessun dato","No history"),y+15,muted,1,317,514);
        posizione(q,515);
        int punti=0;
        if(!me && passato && prima.displacedDays) {
            if(q0.displacedDays && q0.district==prima.district) punti=-3;
            if(!q0.displacedDays && q0.district==prima.home) punti=4;
        }
        int colore=me || !passato ? muted : punti<0 ? red : punti>0 ? green : ivory;
        scritta(u,me || !passato ? "-" : firma(punti),y+14,colore,2,710,831);
        somma+=punti;
    }
    assert(riga>=2 && riga<=4);
    if(u.subject==2) assert(riga==4);
    if(u.subject==3) assert(riga==3);
    if(u.subject==6) assert(riga==2);
    assert(p.householdBias==std::clamp(somma,-8,8));
    scritta(u,u.t("Somma  ","Sum  ")+(passato?firma(somma):"-"),359,ivory,1,128,295);
    scritta(u,u.t("Segnale  ","Signal  ")+(passato?firma(p.householdBias):"-"),358,gold,2,510,831);
}


void schedaNucleo(bool en) {
    auto app=std::make_unique<UI>();
    auto &u=*app;
    u.data="qa/prove/ci16c";
    fs::create_directories(u.data);
    u.open("qa/rilascio/arte");
    u.lang(en);
    Config c;
    string err;
    auto esci=[&]{u.key(SDLK_ESCAPE);u.draw();};
    auto foto=[&](string nome) { assert(u.capture(u.data/(nome+(en?"-en.bmp":"-it.bmp")))); };
    for(string nome:{"sao","crisi","legami","nuclei-controllo","nuclei"}) {
        assert(readConfig("scenari/"+nome+".cfg",c,err));
        u.world=World(c);
        // Presidente, rivale, ruolo 3 e unità sono sempre esclusi.
        for(int id:{0,1,4,9,21}) {
            profilo(u,id);
            assert(bool(cerca(u,"household"))==(id==21 && c.households>0));
        }
    }
    for(int modo:{1,2}) {
        const string scenario=modo==1?"nuclei-controllo":"nuclei";
        assert(readConfig("scenari/"+scenario+".cfg",c,err));
        for(int id:{21,690}) {
            const bool fabio=id==21;
            c.seed=fabio?1994:1999;
            const int giorno=fabio?61:26;
            World ieri(c);
            ieri.advance(giorno-2);
            u.world=ieri;
            u.world.advance();
            const auto &p=u.world.people.at(id);
            assert(p.name==(fabio?"Fabio Cruz":"Rita Rivera"));
            assert(p.householdBias==(fabio?4:-6));
            assert(bool(p.displacedDays)==(fabio?(modo==1):(modo==2)));
            const string caso=scenario+(fabio?"-fabio":"-rita");
            const World iniziale=u.world;
            profilo(u,id);
            const auto dist=u.dist, pagina=u.offset;
            tastiera(u,"household");
            testoNucleo(u,ieri);
            foto(caso);
            u.key(SDLK_L); u.draw();
            assert(u.en!=en && u.subject==id && u.dist==dist && u.offset==pagina);
            testoNucleo(u,ieri);
            esci();
            assert(!u.showHousehold && u.page==Page::People && u.subject==id && u.offset==pagina);
            premi(u,"household");
            tastiera(u,"profile");
            assert(!u.showHousehold && u.page==Page::People && u.subject==id && u.offset==pagina);
            u.key(SDLK_L);
            if(fabio) {
                // Il ritorno al profilo di una fonte lascia intatta la visita.
                premi(u,"ties"); premi(u,"contact1"); premi(u,"profile");
                assert(u.visits.size()==1 && u.subject==55);
                auto paginaFonte=u.offset;
                premi(u,"household");
                esci();
                assert(!u.showHousehold && u.subject==55 && u.offset==paginaFonte && u.visits.size()==1);
                esci();
                assert(u.showTies && u.subject==id && u.dist==dist && u.offset==pagina);
            }
            premi(u,"close");
            equivalenza(iniziale,u.world);
            profilo(u,id);
            premi(u,"household");
            u.key(SDLK_F5);
            assert(u.showHousehold && u.subject==id);
            const auto file=u.data/"partita1.sav";
            assert(leggi(file).starts_with("SAO_6 "));
            if(const char *cartella=std::getenv("QA_SAO6")) {
                const auto prima=fs::path(cartella)/(caso+".sav");
                assert(leggi(prima).starts_with("SAO_6 "));
                if(!en) assert(leggi(prima)==leggi(file));
                fs::copy_file(prima,file,fs::copy_options::overwrite_existing);
            }
            u.key(SDLK_L);
            u.key(SDLK_F9);
            assert(u.page==Page::Map && !u.showHousehold && u.world.english!=en);
            equivalenza(iniziale,u.world);
            profilo(u,id);
            premi(u,"household");
            testoNucleo(u,ieri);
            esci();
            assert(u.subject==id && u.offset==pagina);
            premi(u,"close");
            u.key(SDLK_L);
            World diretta=iniziale;
            diretta.advance(2);
            u.days(2);
            equivalenza(diretta,u.world);
            if(fabio) {
                // Il primo rientro può essere seguito da ulteriori spostamenti.
                const auto &storia=u.world.people.at(id).evacuations;
                auto evento=std::find_if(storia.begin(),storia.end(),[](auto &e){return e.departed==21;});
                assert(u.world.day==63 && evento!=storia.end() && evento->returned==(modo==1?63:61));
            }
        }
    }
    // Casi naturali. Primo giorno, gruppi da 2, 3 e 4 membri, prima
    // partenza, due conviventi a casa e tre nello stesso rifugio.
    assert(readConfig("scenari/nuclei-controllo.cfg",c,err));
    struct Caso { int giorno,id,atteso; };
    for(auto caso:std::array<Caso,7>{{{1,21,0},{2,2,0},{2,3,0},{2,6,0},{5,1111,0},{6,1117,8},{21,600,-8}}}) {
        c.seed=caso.id==600?1999:1994;
        World ieri(c);
        if(caso.giorno>1) ieri.advance(caso.giorno-2);
        u.world=ieri;
        if(caso.giorno>1) u.world.advance();
        assert(u.world.people.at(caso.id).householdBias==caso.atteso);
        if(caso.id==1111) assert(u.world.people.at(caso.id).displacedDays==1);
        profilo(u,caso.id);
        premi(u,"household");
        testoNucleo(u,ieri);
        foto("caso-"+to_string(caso.id));
        premi(u,"profile");
        assert(u.subject==caso.id && !u.showHousehold);
    }
    std::cout<<"Nucleo "<<(en?"EN":"IT")<<" | Fabio, Rita, 2–4 membri, primo giorno, nuova partenza, rientro, estremi e visite verificati.\n";
}

// CI-17C. Il pannello conserva le stesse quattro copie passando da
// Sfollamenti a Separazioni. Controlliamo anche le cifre della carta.
void separazioni(bool en) {
    auto app=std::make_unique<UI>();
    auto &u=*app;
    u.data="qa/prove/ci17c";
    fs::create_directories(u.data);
    u.open("qa/rilascio/arte");
    u.lang(en);
    for(string nome:{"sao","crisi","legami","nuclei-controllo","nuclei"}) {
        Config c;
        string errore;
        assert(readConfig("scenari/"+nome+".cfg",c,errore));
        u.world=World(c);
        u.select(0);
        u.period=30;
        u.key(SDLK_B);
        u.draw();
        assert(bool(cerca(u,"separations"))==bool(c.households));
        if(!c.households) continue;
        assert(!u.showSeparations && u.comparisons.size()==4);
        tastiera(u,"separations");
        assert(u.showSeparations && !u.speed);
        assert(u.capture(u.data/(nome+(en?"-en.bmp":"-it.bmp"))));
        premi(u,"separations");
        assert(!u.showSeparations);
        u.key(SDLK_ESCAPE);
        u.days(60);
        assert(u.world.order(0,0,1));
        const auto prima=salva(u.world,"prima-separazioni.sav");
        u.key(SDLK_B);
        premi(u,"separations");
        for(int giorni:{7,30,90}) {
            premi(u,"period"+to_string(giorni));
            assert(u.period==giorni && u.showSeparations && u.world.day==61);
            const auto copie=u.comparisons;
            assert(copie.size()==4);
            scritta(u,u.t("SEPARAZIONI","SEPARATIONS"),169,green,0,708,912);
            scritta(u,to_string(copie[0].separation.groups)+u.t(" nuclei  x  "," households  x  ")+
                      to_string(giorni)+u.t(" giorni"," days"),169,ivory,1,251,708);
            for(int i=0;i<4;i++) {
                World copia=u.world;
                Separation s;
                simulate(copia,giorni,Policy(i),&s);
                assert(s==copie[i].separation && s.initial>0 && s.days==giorni);
                assert(s.final==s.initial+s.starts-s.home-s.shelter);
                int y=229+36*i;
                const int centri[]={221,305,389,473,558};
                const int valori[]={s.initial,s.final,s.starts,s.home,s.shelter};
                for(int j=0;j<5;j++) {
                    const auto v=to_string(valori[j]);
                    int x=centri[j]-u.width(v)/2;
                    scritta(u,v,y,j==1?gold:ivory,1,x,x+u.width(v));
                }
                scritta(u,to_string(s.separatedDays)+" / "+to_string(s.groupDays),y,green,1,613,912);
            }
            u.key(SDLK_L); u.draw();
            assert(u.showSeparations && u.en!=en);
            scritta(u,u.t("SEPARAZIONI","SEPARATIONS"),169,green,0,708,912);
            tastiera(u,"separations");
            assert(!u.showSeparations && u.period==giorni);
            premi(u,"separations");
            assert(u.showSeparations);
            for(int i=0;i<4;i++) assert(u.comparisons[i].separation==copie[i].separation);
            u.key(SDLK_L); u.draw();
        }
        u.key(SDLK_ESCAPE);
        assert(u.page==Page::Map && !u.showSeparations);
        assert(prima==salva(u.world,"dopo-separazioni.sav"));
    }
    std::cout<<"Separazioni "<<(en?"EN":"IT")<<" | esclusioni, 7/30/90 giorni, cambio vista, lingua, cifre e stato invariato.\n";
}

// CI-25C. La scheda delle posizioni riguarda il rapporto già ricevuto.
// CI-26C. La visita di Ariel è raggiunta dalla carta con i comandi
// del giocatore. La cattura generata da --gallery viene confrontata a parte.
void traccia(bool en) {
    auto app=std::make_unique<UI>();
    auto &u=*app;
    u.data="qa/prove/ci26c";
    fs::create_directories(u.data);
    u.open("qa/rilascio/arte");
    auto avvia=[&](Config c,int giorni,int id) {
        u.world=World(c);
        u.lang(en);
        u.world.advance(giorni);
        profilo(u,id);
    };
    auto apri=[&] {
        premi(u,"ties");tastiera(u,"listening");premi(u,"origins");tastiera(u,"trace");
        assert(u.showTrace && !u.traceContact);
    };
    Config c;
    string err;
    avvia(c,0,100);
    assert(!cerca(u,"trace") && !cerca(u,"origins") && !u.world.traceReport(100,0).available);
    assert(readConfig("scenari/legami.cfg",c,err));
    avvia(c,2,100);
    premi(u,"ties");premi(u,"listening");
    assert(!cerca(u,"trace") && !cerca(u,"origins") && !u.world.traceReport(100,0).available);
    assert(readConfig("scenari/provenienza.cfg",c,err));
    avvia(c,2,100);
    auto prima=u.world;
    auto t=prima.traceReport(100,0);
    assert(u.offset==24 && prima.people[100].name=="Ariel Dominguez");
    assert(prima.people[100].contacts[0].person==95 && prima.people[100].contacts[0].report==65);
    assert(t.available && t.observed==1 && t.received==2 && t.age==1 && t.remaining==2);
    assert(prima.districts[t.origin].name=="Carrillos" && t.origin==t.recipient && t.recipient==t.recipientNow);
    assert(prima.districts[t.sourceNow].name=="Tapajos" && prima.people[95].name=="Andres Serra");
    apri();
    const auto foto=u.data/(en?"ariel-en.bmp":"ariel-it.bmp");
    assert(u.capture(foto));
    scritta(u,pc(65),130,gold,3,830,912);
    scritta(u,u.t("G1","D1"),158,ivory,1,650,714);
    scritta(u,u.t("G2","D2"),158,ivory,1,855,912);
    scritta(u,"1",181,ivory,1,675,714);
    scritta(u,"2",181,ivory,1,870,912);
    scritta(u,u.t("Attivo   /   Riutilizzato","Active   /   Reused"),206,green,2,540,925);
    for(int k=0;k<4;++k) {
        scritta(u,k==2?"Tapajos":"Carrillos",252+41*k,ivory,1,785,912);
        scritta(u,k==2?"2":"1",252+41*k,1,1,537,556);
    }
    u.key(SDLK_RIGHT); u.draw();assert(u.traceContact==1);
    u.key(SDLK_LEFT); u.draw();assert(u.traceContact==0);
    premi(u,"trace1");assert(u.traceContact==1);
    premi(u,"trace0");assert(u.traceContact==0);
    tastiera(u,"trace1");assert(u.traceContact==1);
    u.key(SDLK_ESCAPE);u.draw();
    assert(u.showOrigins && !u.showTrace && u.subject==100 && u.offset==24);
    premi(u,"trace");assert(!u.traceContact);
    premi(u,"origins"); assert(!u.showTrace && u.showOrigins && u.subject==100);
    premi(u,"trace"); u.key(SDLK_RIGHT);
    equivalenza(prima,u.world);
    u.key(SDLK_F5); u.key(SDLK_L); u.draw();
    assert(u.showTrace && u.traceContact==1 && u.world.english!=en);
    u.world.advance(); u.key(SDLK_F9);
    assert(u.page==Page::Map && !u.showTrace && u.world.english!=en);
    equivalenza(prima,u.world);
    assert(u.world.traceReport(100,0)==t);
    // Copia privata facoltativa della partita del ciclo 17, senza sovrascriverla.
    if(auto *file=getenv("QA_SAO8")) {
        assert(u.world.load(file) && u.world.traceReport(100,0)==t);
        equivalenza(prima,u.world);
        u.lang(en);profilo(u,100);apri();
        auto ripresa=u.data/(en?"ripresa-en.bmp":"ripresa-it.bmp");
        assert(u.capture(ripresa) && leggi(foto)==leggi(ripresa));
    }
    for(int caso:{0,1,2}) {
        int n=caso==0?0:caso==1?1:4;
        World w(c); w.advance(n);
        int id=-1;
        for(int i=2;i<int(w.people.size());++i) {
            if(w.people[i].unit || w.people[i].roleId==3) continue;
            auto a=w.traceReport(i,0);
            if(!a.available) continue;
            if((!caso&&!a.received) || (caso==1&&a.received&&a.origin==a.recipient&&
                a.origin==a.sourceNow&&a.origin==a.recipientNow) || (caso==2&&a.received&&!a.remaining)) {
                id=i;break;
            }
        }
        assert(id>=0);
        avvia(c,n,id); apri();
        if(!caso) {
            scritta(u,"-",130,gold,3,870,912);
            scritta(u,u.t("Nessun rapporto   /   Peso nullo","No report   /   Zero weight"),206,gold,2,540,925);
            for(int y:{252,293}) scritta(u,u.t("Ignoto","Unknown"),y,ivory,1,810,912);
        } else if(caso==1) {
            for(int y:{252,293,334,375}) scritta(u,"1",y,1,1,537,556);
        } else {
            scritta(u,"0",181,ivory,1,865,912);
            scritta(u,u.t("Scaduto   /   Peso nullo","Expired   /   Zero weight"),206,gold,2,540,925);
        }
        assert(u.capture(u.data/(string(caso==0?"assente":caso==1?"coincidente":"scaduto")+(en?"-en.bmp":"-it.bmp"))));
    }
    std::cout<<"Traccia "<<(en?"EN":"IT")<<" | Ariel, vicinato, collega, dati mancanti, coincidenza, scadenza, F5/L/F9"
             <<(getenv("QA_SAO8")?" e SAO_8 precedente":"")<<" verificati.\n";
}

// CI-29C. Si parte dal profilo, senza inizializzare la previsione a mano.
void giornata(bool en) {
    auto app=std::make_unique<UI>();
    auto &u=*app;
    u.data="qa/prove/ci29c";
    fs::create_directories(u.data);
    u.open("qa/rilascio/arte");
    u.lang(en);
    profilo(u,21);
    assert(!cerca(u,"routine"));
    Config c;string errore;
    assert(readConfig("scenari/provenienza.cfg",c,errore));
    u.world=World(c); u.lang(en);
    profilo(u,9);
    assert(cerca(u,"forecast") && !cerca(u,"routine"));
    u.world.advance(60);
    auto prima=u.world;
    auto domani=prima;
    domani.advance();
    profilo(u,21);
    assert(u.offset==0 && u.dist==9 && !cerca(u,"forecast"));
    tastiera(u,"routine");
    const auto f=u.routine;
    assert(u.showRoutine && f.available && f.day==62);
    const auto &p=domani.people.at(21);
    assert(f.destination==p.district && f.activity==p.activityId);
    assert(u.capture(u.data/(en?"fabio-en.bmp":"fabio-it.bmp")));
    scritta(u,u.name(f.destination),205,gold,2,48,395);
    scritta(u,activityName(f.activity,en),258,green,2,48,395);
    scritta(u,to_string(f.roll),209,ivory,1,548,598);
    u.key(SDLK_ESCAPE);u.draw();
    assert(!u.showRoutine && u.subject==21 && u.offset==0);
    premi(u,"routine");premi(u,"profile");
    assert(!u.showRoutine && u.subject==21);
    premi(u,"routine");
    equivalenza(prima,u.world);
    u.key(SDLK_F5);u.key(SDLK_L);u.draw();
    assert(u.showRoutine && u.routine==f && u.world.english!=en);
    u.world.advance();u.key(SDLK_F9);
    assert(u.page==Page::Map && !u.showRoutine);
    equivalenza(prima,u.world);
    profilo(u,21);premi(u,"routine");assert(u.routine==f);
    u.key(SDLK_ESCAPE);u.world.advance();
    equivalenza(domani,u.world);
    profilo(u,21);premi(u,"routine");
    assert(u.routine.day==63 && u.routine==domani.forecastCivil(21));
    u.world.day=1000000;profilo(u,21);
    assert(!cerca(u,"routine"));
    std::cout<<"Giornata "<<(en?"EN":"IT")<<" | Profilo, tastiera, mouse, F5/L/F9 e ricostruzione verificati.\n";
}

void provenienza(bool en) {
    auto app=std::make_unique<UI>();
    auto &u=*app;
    u.data="qa/prove/ci25c";
    fs::create_directories(u.data);
    u.open("qa/rilascio/arte");
    u.lang(en);
    u.key(SDLK_N);u.draw();
    assert(!cerca(u,"provenance"));
    premi(u,"sandbox");
    assert(!cerca(u,"provenance"));
    premi(u,"contacts");
    tastiera(u,"provenance");
    assert(u.setup.provenance && u.setup.contacts);
    premi(u,"contacts");
    assert(!u.setup.provenance && !cerca(u,"provenance"));
    premi(u,"contacts"); premi(u,"provenance");
    premi(u,"campaign");
    assert(!u.setup.provenance && !cerca(u,"provenance"));
    u.key(SDLK_ESCAPE);
    Config c;
    string err;
    assert(readConfig("scenari/provenienza.cfg",c,err));
    u.world=World(c);
    profilo(u,21);
    premi(u,"ties");premi(u,"listening");premi(u,"origins");
    scritta(u,u.t("Nessun rapporto","No report"),191,cyan,1,206,465);
    scritta(u,"-",356,gold,2,410,465);
    u.select(6);
    u.world.advance(60);
    auto prima=u.world;
    profilo(u,21);
    assert(u.dist==9 && u.offset==0);
    premi(u,"ties");
    tastiera(u,"listening");
    auto f=u.listening;
    assert(f.day==62 && f.influence==4 && f.returnBias==-6);
    tastiera(u,"origins");
    assert(u.showOrigins && u.showListening && u.subject==21);
    assert(u.capture(u.data/(en?"fabio-en.bmp":"fabio-it.bmp")));
    for(int k:{0,1}) {
        int x=463+435*k;
        scritta(u,"Santa Helena",163,ivory,1,x-175,x+2);
        scritta(u,u.t("G61   /   ","D61   /   ")+pc(34+2*k),191,cyan,1,x-175,x+2);
        scritta(u,"Santa Helena",229,ivory,1,x-175,x+2);
        scritta(u,"Los Verado",248,ivory,1,x-175,x+2);
        scritta(u,"No",267,ivory,1,x-80,x+2);
        scritta(u,"-4",308,cyan,1,x-80,x+2);
        scritta(u,k?"63":"72",332,ivory,1,x-80,x+2);
        scritta(u,k?"51":"60",356,gold,2,x-80,x+2);
    }
    u.key(SDLK_ESCAPE);u.draw();
    assert(!u.showOrigins && u.showListening && u.listening==f);
    premi(u,"origins"); premi(u,"listening"); premi(u,"origins");
    u.key(SDLK_F5);
    assert(leggi(u.data/"partita1.sav").starts_with("SAO_8 "));
    u.key(SDLK_L);u.draw();
    assert(u.showOrigins && u.world.english!=en);
    u.key(SDLK_F9);
    assert(u.page==Page::Map && !u.showOrigins && u.world.english!=en);
    equivalenza(prima,u.world);
    std::cout<<"Provenienza "<<(en?"EN":"IT")<<" selettore, dati storici, ritorno e SAO_8 verificati.\n";
}

void navigazione(bool en) {
    const auto base=fs::path("qa/prove/ci11d");
    fs::create_directories(base);
    auto app=std::make_unique<UI>();
    auto &u=*app;
    u.open("qa/rilascio/arte");
    u.data=base;
    u.lang(en);
    Config c;
    string err;
    auto t=[&](const char *it, const char *inglese){return string(en?inglese:it);};
    auto foto=[&](const string &nome) {assert(u.capture(base/(nome+t("-it.bmp","-en.bmp"))));};
    auto esc=[&](){u.key(SDLK_ESCAPE);u.draw();};
    for(string file:{"sao","crisi","legami"}) {
        assert(readConfig("scenari/"+file+".cfg",c,err));
        u.world=World(c);
        u.key(SDLK_P);
        u.draw();
        assert(u.page==Page::People && cerca(u,"observe"));
        assert(bool(cerca(u,"ties"))==(file=="legami"));
        assert(!cerca(u,"listening"));
        assert(bool(cerca(u,"journeys"))==c.contacts);
        if(c.contacts) {
            premi(u,"ties");
            for(int y:{209,307}) scritta(u,t("Nessuna notizia ricevuta","No report received"),y,muted);
            foto("assenza");
            esc();
            assert(!u.showTies);
        }
        esc();
        assert(u.page==Page::Map);
    }
    u.days(60);
    assert(u.world.day==61 && u.world.config.seed==1994);
    const auto prima=salva(u.world,"prima-visita.sav");
    const auto rng=u.world.rng;
    premi(u,"place9");
    u.key(SDLK_P);
    tastiera(u,"person1");
    assert(u.subject==21 && u.world.people.at(21).name=="Fabio Cruz" && u.offset==0);
    // CI-14C. Apertura da tastiera, ritorno con il mouse e scheda sempre in pausa.
    tastiera(u,"journeys");
    assert(u.showJourneys && !u.showTies && !u.speed);
    scritta(u,t("Registro dal giorno 1","Records from day 1"),153,cyan);
    scritta(u,"Santa Helena",215,ivory);
    scritta(u,"Los Verado",215,ivory);
    scritta(u,t("Partenza G21","Left D21"),234,cyan,0);
    scritta(u,t("In corso","Ongoing"),234,gold,0);
    scritta(u,t("41 giorni","41 days"),234,gold,0);
    foto("percorsi");
    premi(u,"nextPeople");
    assert(u.showJourneys && u.subject==490 && u.offset==12);
    tastiera(u,"prevPeople");
    premi(u,"person1");
    premi(u,"profile");
    assert(u.subject==21 && u.offset==0 && !u.showJourneys && !u.showTies);
    tastiera(u,"ties");
    assert(u.showTies && !cerca(u,"back"));
    const auto &p=u.world.people.at(21);
    assert(p.influence==8 && p.returnBias==-10 && p.displacedDays==41);
    scritta(u,"Fabio Cruz",119,ivory,3);
    scritta(u,"+8",353,gold,2);
    scritta(u,t("-10 punti percentuali","-10 percentage points"),375,gold);
    for(int k=0;k<2;k++) {
        const auto &link=p.contacts.at(k);
        const auto &fonte=u.world.people.at(link.person);
        assert(link.lastDay==61 && link.report==35+k && link.trust==73-10*k);
        assert(fonte.district==0 && fonte.name==(k?"Julia Sosa":"Miguel Lemos"));
        const int y=151+98*k;
        scritta(u,"Santa Helena",y+34,ivory);
        scritta(u,t("Fiducia ","Trust ")+to_string(link.trust)+"/100",y+34,ivory);
        scritta(u,to_string(link.report)+"%",y+52,cyan);
        scritta(u,t("Rapporto attivo","Active report"),y+52,green);
        scritta(u,t("Percezione  G60","Perception  D60"),y+70,muted);
        scritta(u,t("Ricezione  G61","Received  D61"),y+70,muted);
        for(int i=0;i<576;i++) {
            int atteso=ci::legameIcona[k][i];
            assert(u.buf.at((y+i/24)*W+447+i%24)==(atteso?atteso:2));
        }
    }
    foto("fabio");
    // CI-24C. Il destinatario è Fabio. La posizione della fonte
    // è quella di G61, anche quando il rapporto conserva la propria data.
    tastiera(u,"listening");
    assert(u.showListening && !u.speed && u.listening==u.world.forecastListening(21));
    foto("ascolto");
    const auto f=u.listening;
    assert(f.day==62 && f.influence==5 && f.returnBias==-6);
    scritta(u,t("Previsione   G62","Forecast   D62"),93,gold,2,47,370);
    scritta(u,"24%",93,ivory,2,830,915);
    for(int k=0;k<2;++k) {
        int x=50+435*k;
        scritta(u,k?"Julia Sosa":"Miguel Lemos",132,ivory,2,x+180,x+416);
        scritta(u,"Santa Helena",166,ivory,1,x+210,x+416);
        scritta(u,to_string(35+k)+t("%   /   G61","%   /   D61"),190,ivory,1,x+210,x+416);
        scritta(u,k?t("Riutilizzato","Reused"):t("Nuovo rapporto","New report"),214,k?cyan:green,1,x+210,x+416);
        scritta(u,k?t("36%   /   G61","36%   /   D61"):t("34%   /   G62","34%   /   D62"),238,ivory,1,x+210,x+416);
        scritta(u,k?"63  >  63":"73  >  74",262,cyan,1,x+220,x+416);
        scritta(u,k?"+1512":"+2220",286,gold,2,x+250,x+416);
    }
    scritta(u,"+3732",336,ivory,2,138,248);
    scritta(u,"+5",336,gold,2,440,508);
    scritta(u,t("-6 punti percentuali","-6 percentage points"),336,gold,2,655,902);
    u.key(SDLK_F5);
    assert(u.showListening && leggi(u.data/"partita1.sav")==prima);
    u.key(SDLK_L); u.draw();
    assert(u.showListening && u.en!=en && u.listening==f);
    u.key(SDLK_L); u.draw();
    premi(u,"ties");
    assert(!u.showListening && u.showTies && u.subject==21);
    premi(u,"listening");
    esc();
    assert(!u.showListening && u.showTies && u.subject==21 && u.visits.empty());
    premi(u,"contact1");
    assert(u.dist==0 && u.subject==55 && u.offset==36 && u.showTies);
    u.key(SDLK_L); u.draw();
    assert(u.en!=en && u.subject==55 && u.offset==36 && u.dist==0);
    foto("julia-altra-lingua");
    premi(u,"listening");
    assert(u.showListening && u.subject==55 && u.visits.size()==1);
    esc();
    assert(!u.showListening && u.showTies && u.dist==0 && u.subject==55 && u.visits.size()==1);
    tastiera(u,"contact0");
    assert(u.subject==u.world.people.at(55).contacts.at(0).person);
    premi(u,"back");
    assert(u.subject==55 && u.dist==0 && u.offset==36);
    premi(u,"profile");
    assert(!u.showTies);
    premi(u,"journeys");
    assert(u.showJourneys && u.subject==55 && u.offset==36 && u.visits.size()==1);
    u.key(SDLK_L); u.draw();
    assert(u.en==en && u.showJourneys && u.subject==55 && u.offset==36);
    u.key(SDLK_L); u.draw();
    esc();
    assert(!u.showJourneys && !u.showTies && u.subject==55 && u.offset==36 && u.visits.size()==1);
    esc();
    assert(u.subject==21 && u.offset==0 && u.dist==9 && u.showTies);
    u.key(SDLK_L);
    tastiera(u,"contact0");
    assert(u.dist==0 && u.subject==17 && u.offset==0);
    tastiera(u,"back");
    assert(u.subject==21 && u.offset==0 && u.dist==9 && u.showTies);
    premi(u,"nextPeople");
    assert(u.offset==12 && u.subject==490);
    // Al terzo giorno trascorso il vecchio rapporto cessa di essere attivo.
    assert(u.world.people.at(490).contacts.at(0).lastDay==58);
    scritta(u,t("Rapporto scaduto","Report expired"),203,red);
    scritta(u,t("Ricezione  G58","Received  D58"),221,muted);
    foto("scaduto");
    premi(u,"person1");
    assert(u.subject==492);
    premi(u,"contact1");
    assert(u.dist==24 && u.subject==516 && u.offset==12);
    esc();
    assert(u.dist==9 && u.offset==12 && u.subject==492 && u.showTies);
    premi(u,"prevPeople");
    assert(u.offset==0 && u.world.people.at(u.subject).district==9);
    esc();
    assert(u.page==Page::People && !u.showTies);
    esc();
    assert(u.page==Page::Map && u.visits.empty());
    assert(u.world.rng==rng && prima==salva(u.world,"dopo-visita.sav"));
    u.days(2);
    premi(u,"place0");
    u.key(SDLK_P);
    premi(u,"nextPeople");
    assert(u.subject==21 && u.offset==12 && u.world.people.at(21).displacedDays==0);
    premi(u,"journeys");
    scritta(u,t("Rientro G63","Back D63"),234,green,0);
    scritta(u,t("42 giorni","42 days"),234,gold,0);
    foto("percorsi-rientro");
    tastiera(u,"profile");
    assert(!u.showJourneys && u.offset==12 && u.subject==21);
    premi(u,"ties");
    scritta(u,t("-8 punti percentuali","-8 percentage points"),375,gold);
    foto("rientro");
    if(const char *precedente=std::getenv("QA_SAO4")) {
        u.select(9);
        assert(u.world.load(precedente) && u.world.journalStart==61);
        u.key(SDLK_P);
        premi(u,"person1");
        premi(u,"journeys");
        assert(u.subject==21);
        scritta(u,t("Registro dal giorno 61","Records from day 61"),153,gold);
        scritta(u,t("DATI PARZIALI","PARTIAL DATA"),154,gold,0);
        scritta(u,t("Luogo ignoto","Unknown origin"),215,ivory);
        scritta(u,t("41 giorni","41 days"),234,gold,0);
        foto("percorsi-importati");
    }
    std::cout<<"Legami "<<(en?"EN":"IT")<<" | Fabio Cruz, 2 icone, stime e giorni, 3 distretti, 2 livelli di visita, scadenza e ritorno superati.\n";
}

struct Serie {
    int picco=0, primo=0, durata=0, unita=0, civili=0;
    void misura(const World &w) {
        assert(w.people.size()==1360);
        std::array<int,26> presenti{},fuori{};
        for(const auto &p:w.people) {
            presenti.at(p.district)++;
            fuori.at(p.district)+=p.displacedDays>0;
            if(p.previous!=p.district) ++(p.unit?unita:civili);
        }
        for(int i=0;i<26;i++) {
            assert(w.districts[i].population==presenti[i] && w.districts[i].displaced==fuori[i]);
        }
        const int n=std::accumulate(fuori.begin(),fuori.end(),0);
        assert(n==w.history.back().displaced);
        if(n>picco) { picco=n; primo=w.day; }
        durata+=n;
    }
    void verifica(const World &w) const {
        auto d=displacement(w,1);
        assert(d.days==90 && d.peak==picco && d.peakDay==primo && d.personDays==durata);
        assert(unita>0 && civili>0);
    }
};
auto anagrafica(const Person &p) {
    return std::tie(p.name,p.home,p.district,p.work,p.initial,p.opinion,p.loyalty,p.unit,p.drive,p.roleId,
                    p.need,p.memory,p.fear,p.faction,p.known,p.activityId,p.displacedDays);
}
void societa() {
    setEnglish(false);
    Config c;
    string err;
    assert(readConfig("scenari/crisi.cfg",c,err));
    std::ofstream tabella("qa/esiti/reti.csv");
    tabella<<"seme,contatti,picco,giorno_picco,giorni_persona,sfollati_finali,movimenti_unita,movimenti_altri,opinioni_diverse_g91,legami_con_fiducia_variata_g91\n";
    for(unsigned seme=1994;seme<2002;seme++) {
        c.seed=seme;
        World controllo(c);
        auto attivi=c;
        attivi.contacts=true;
        World rete(attivi);
        const auto origine=rete.people;
        assert(controllo.rng==rete.rng && controllo.people.size()==1360 && rete.people.size()==1360);
        for(size_t i=0;i<origine.size();++i) {
            assert(anagrafica(controllo.people[i])==anagrafica(origine[i]));
            for(auto &link:controllo.people[i].contacts) assert(link.person==-1);
        }
        Serie a,b;
        int opinioni=0,fiducia=0;
        bool notizie=false,influenza=false,rientro=false;
        for(int giorno=2;giorno<=91;++giorno) {
            controllo.advance();
            rete.advance();
            a.misura(controllo);
            b.misura(rete);
            opinioni=fiducia=0;
            for(int i=0;i<1360;i++) {
                const auto &p=rete.people[i];
                opinioni+=p.opinion!=controllo.people[i].opinion;
                assert(p.contacts[0].person!=p.contacts[1].person);
                assert(std::abs(p.influence)<=8 && std::abs(p.returnBias)<=10);
                influenza|=p.influence!=0;
                rientro|=p.returnBias!=0;
                for(int k=0;k<2;k++) {
                    const auto &link=p.contacts[k];
                    assert(link.person!=i && link.person>=0 && link.person<1360);
                    assert(link.person==origine[i].contacts[k].person);
                    assert(link.trust>=5 && link.trust<=95 && link.lastDay>=0 && link.lastDay!=1 && link.lastDay<=giorno);
                    const auto &fonte=rete.people.at(link.person);
                    assert(k==0 ? p.home==fonte.home : p.work==fonte.work);
                    assert(!link.lastDay || (link.report>=0 && link.report<=100));
                    fiducia+=link.trust!=origine[i].contacts[k].trust;
                    notizie|=link.lastDay>0;
                }
            }
        }
        assert(notizie && influenza && rientro && opinioni>0 && fiducia>0);
        a.verifica(controllo);
        b.verifica(rete);
        for(int attivo=0;attivo<=1;attivo++) {
            auto &s=attivo?b:a;
            auto &w=attivo?rete:controllo;
            tabella<<seme<<','<<attivo<<','<<s.picco<<','<<s.primo<<','<<s.durata<<','<<w.stats().displaced
                   <<','<<s.unita<<','<<s.civili<<','<<(attivo?opinioni:0)<<','<<(attivo?fiducia:0)<<'\n';
        }
    }
    std::cout<<"Otto coppie osservate 90 giorni | popolazione iniziale, legami, fiducia, unità e sfollamento verificati.\n";
}
} // namespace

int main(int argc,char **argv) {
    fs::create_directories(dati);
    for(bool en:{false,true}) fileDiProva(en);
    societa();
    if(argc==1 || string(argv[1])!="modello") {
        assert(SDL_Init(SDL_INIT_VIDEO));
        for(bool en:{false,true}) { selettore(en); navigazione(en); nuclei(en); schedaNucleo(en); separazioni(en); previsioni(en); continuita(en); provenienza(en); traccia(en); giornata(en); }
        SDL_Quit();
    }
}
