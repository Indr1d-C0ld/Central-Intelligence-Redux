// CI-10C. Prove indipendenti sul selettore, gli archivi e gli abitanti.
// Tutti gli archivi sono creati in una directory riservata al collaudo.
#include "ui.hpp"
#include "icone_legami.hpp"
#include <algorithm>
#include <cassert>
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
    assert(bytes.starts_with(w.config.contacts ? "SAO_4 " : "SAO_3 "));
    return bytes;
}
void equivalenza(const World &a, const World &b) {
    assert(a.people.size()==b.people.size() && a.rng==b.rng && a.day==b.day);
    for(size_t i=0;i<a.people.size();i++) {
        const auto &p=a.people[i], &q=b.people[i];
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
    std::cout<<"Archivi "<<(en?"EN → IT":"IT → EN")<<" | SAO_3 e SAO_4 | ripresa 48 giorni, file troncati e scenario assente superati.\n";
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
    assert(leggi(dati/"partita1.sav").starts_with("SAO_4 "));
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
void scritta(const UI &u, const string &s, int y, int colore, int taglia=1) {
    for(int x=438;x+u.width(s,taglia)<=839;++x) {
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
    premi(u,"contact1");
    assert(u.dist==0 && u.subject==55 && u.offset==36 && u.showTies);
    u.key(SDLK_L); u.draw();
    assert(u.en!=en && u.subject==55 && u.offset==36 && u.dist==0);
    foto("julia-altra-lingua");
    tastiera(u,"contact0");
    assert(u.subject==u.world.people.at(55).contacts.at(0).person);
    premi(u,"back");
    assert(u.subject==55 && u.dist==0 && u.offset==36);
    premi(u,"profile");
    assert(!u.showTies);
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
    premi(u,"ties");
    scritta(u,t("-8 punti percentuali","-8 percentage points"),375,gold);
    foto("rientro");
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
        for(bool en:{false,true}) { selettore(en); navigazione(en); }
        SDL_Quit();
    }
}
