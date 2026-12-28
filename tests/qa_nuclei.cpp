// CI-15C. Il misuratore conserva le posizioni di ieri, prima di avanzare
// il mondo. Non accede alle routine che formano i nuclei o calcolano i segnali.
#include "sim.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <map>
#include <stdexcept>
#include <tuple>

namespace {
using namespace ci;
using std::string;
namespace fs = std::filesystem;
using Gruppi = std::map<int,std::vector<int>>;
const fs::path dati = "qa/prove/ci15c";
const std::array<string,3> scenari{"legami","nuclei-controllo","nuclei"};

string contenuto(const fs::path &file) {
    std::ifstream in(file,std::ios::binary);
    assert(in.good());
    return string(std::istreambuf_iterator<char>(in),{});
}

string scrivi(const World &w,const string &nome) {
    const auto path=dati/nome;
    assert(w.save(path.string()));
    auto bytes=contenuto(path);
    assert(bytes.starts_with(w.config.households?"SAO_6 ":"SAO_5 "));
    return bytes;
}

Config configura(int modo,unsigned seme) {
    Config c;
    string errore;
    const auto file="scenari/"+scenari.at(modo)+".cfg";
    assert(readConfig(file,c,errore));
    assert(c.seed==1994 && c.sandbox && c.contacts && c.households==modo);
    c.seed=seme;
    return c;
}

Gruppi classifica(const World &w) {
    Gruppi g;
    for(int id=0;id<int(w.people.size());++id) {
        const auto &p=w.people[id];
        if(!w.config.households || id<=1 || p.unit || p.roleId==3) {
            assert(p.household==-1 && !p.householdBias);
        } else {
            assert(p.household>=0 && p.household<int(w.people.size()));
            assert(w.people[p.household].home==p.home);
            g[p.household].push_back(id);
        }
    }
    for(const auto &[id,membri]:g) {
        assert(membri.size()>=2 && membri.size()<=4);
        assert(membri.front()==id);
    }
    return g;
}

// Canale giornaliero 33 documentato dal test del caso Fabio Cruz.
// Non usa World::rng e non modifica il modello in esame.
int estrazione(unsigned seme,unsigned giorno,unsigned id) {
    uint32_t x=seme+giorno*2654435761u+id*3266489917u+33u*668265263u;
    x=(x^(x>>16))*0x7feb352du;
    x=(x^(x>>15))*0x846ca68bu;
    return int((x^(x>>16))%100);
}
struct Ieri {
    int luogo, assenza, casa=0, rifugio=0, base=0, segnale=0;
};
struct Misura {
    int rientri=0, sfollati=0, totale=0, positivi=0, negativi=0;
    int ordinari=0, assistiti=0;
};
std::vector<Ieri> osserva(const World &w,const Gruppi &g) {
    std::vector<Ieri> datiIeri;
    datiIeri.reserve(w.people.size());
    for(int i=0;i<int(w.people.size());++i) {
        const auto &p=w.people[i];
        Ieri v{p.district,p.displacedDays};
        if(v.assenza) {
            const auto &d=w.districts[p.home];
            if(d.tension<55 && d.supply>30 && d.services>35) v.base=25;
            if(v.assenza>6 && d.aid>0 && d.services>=25) v.base=38;
            if(w.config.households) {
                for(int j:g.at(p.household)) if(i!=j) {
                    const auto &q=w.people[j];
                    v.casa+=!q.displacedDays && q.district==p.home;
                    v.rifugio+=q.displacedDays>0 && q.district==p.district;
                }
                v.segnale=std::clamp(4*v.casa-3*v.rifugio,-8,8);
            }
        }
        datiIeri.push_back(v);
    }
    return datiIeri;
}

void verifica(const World &w,const std::vector<Ieri> &ieri,Misura &m) {
    m.sfollati=0;
    for(int i=0;i<int(w.people.size());++i) {
        const auto &p=w.people[i];
        const auto &v=ieri[i];
        assert(p.householdBias==v.segnale);
        m.positivi+=v.segnale>0;
        m.negativi+=v.segnale<0;
        m.sfollati+=p.displacedDays>0;
        if(!v.assenza) continue;
        const int soglia=v.base+p.returnBias+(w.config.households==2?v.segnale:0);
        const bool torna=v.base && estrazione(w.config.seed,w.day,i)<soglia;
        assert((p.displacedDays==0)==torna);
        assert(p.activityId==(torna?10:15));
        assert(p.district==(torna?p.home:v.luogo));
        assert(p.displacedDays==(torna?0:v.assenza+1));
        m.rientri+=torna;
        m.ordinari+=torna && v.base==25;
        m.assistiti+=torna && v.base==38;
    }
    m.totale+=m.sfollati;
    assert(w.history.back().displaced==m.sfollati);
}

void ripresa(const World &w,int passi) {
    const auto stato=scrivi(w,"partita.sav");
    World copia;
    copia.setEnglish(!w.english);
    assert(copia.load((dati/"partita.sav").string()));
    assert(copia.english!=w.english && copia.config.households==w.config.households);
    copia.setEnglish(w.english);
    assert(stato==scrivi(copia,"ripresa.sav"));
    std::ofstream(dati/"incompleta.sav",std::ios::binary)<<stato.substr(0,stato.size()-10);
    assert(!copia.load((dati/"incompleta.sav").string()));
    assert(stato==scrivi(copia,"dopo.sav"));
    World intera=w;
    copia.advance(passi);
    intera.advance(passi);
    assert(scrivi(intera,"intera.sav")==scrivi(copia,"proseguita.sav"));
}

void misura() {
    std::ofstream tabella("qa/esiti/nuclei.csv");
    std::ofstream casi("qa/esiti/scelte-nuclei.csv");
    assert(tabella && casi);
    tabella<<"seme,modalita,nuclei,rientri,sfollati_g91,giorni_persona,segnali_positivi,segnali_negativi,rientri_ordinari,rientri_assistiti\n";
    casi<<"seme,giorno,id,nome,casa,rifugio,giorni_ieri,conviventi_casa,conviventi_rifugio,base,contatti,nuclei,estrazione,rientro_osserva,rientro_influenza\n";
    int divergenze=0;
    for(unsigned seme=1994;seme<=2001;++seme) {
        World a(configura(0,seme)), b(configura(1,seme)), c(configura(2,seme));
        const auto g=classifica(b);
        assert(classifica(a).empty() && !g.empty() && classifica(c)==g);
        assert(a.rng==b.rng && b.rng==c.rng);
        const std::array<World*,3> mondi{&a,&b,&c};
        for(auto w:mondi) for(const auto &p:w->people) assert(!p.householdBias);
        std::array<Misura,3> m{};
        bool distinte=false;
        for(int giorno=2;giorno<=91;++giorno) {
            const auto primaB=osserva(b,g), primaC=osserva(c,g), primaA=osserva(a,g);
            for(auto w:mondi) simulate(*w,1,Policy::Observe);
            assert(a.rng==b.rng && b.day==giorno && c.day==giorno);
            verifica(a,primaA,m[0]);
            verifica(b,primaB,m[1]);
            verifica(c,primaC,m[2]);
            for(size_t i=0;i<a.people.size();++i) {
                const auto &p=a.people[i], &q=b.people[i], &r=c.people[i];
                assert(q.household==r.household);
                assert(p.household==-1 && p.activityId==q.activityId && p.district==q.district &&
                       p.displacedDays==q.displacedDays && p.loyalty==q.loyalty && p.contacts==q.contacts &&
                       p.returnBias==q.returnBias && p.evacuations==q.evacuations);
                // Si sceglie solo il primo esito diverso di ogni seme. Prima
                // di quel passo le posizioni dei due rami coincidono ancora.
                if(!distinte && q.displacedDays!=r.displacedDays) {
                    const auto &v=primaB[i];
                    assert(v.assenza && v.segnale && v.segnale==primaC[i].segnale &&
                           q.returnBias==r.returnBias && v.base==primaC[i].base);
                    casi<<seme<<','<<giorno<<','<<i<<','<<q.name<<','<<b.districts[q.home].name<<','
                        <<b.districts[v.luogo].name<<','<<v.assenza<<','<<v.casa<<','<<v.rifugio<<','
                        <<v.base<<','<<q.returnBias<<','<<v.segnale<<','<<estrazione(seme,giorno,i)<<','
                        <<!q.displacedDays<<','<<!r.displacedDays<<'\n';
                    distinte=true;
                    ++divergenze;
                }
            }
            if(giorno==46) {
                ripresa(b,45);
                ripresa(c,45);
            }
        }
        assert(classifica(b)==g && classifica(c)==g);
        assert(a.csv((dati/"legami.csv").string()) && b.csv((dati/"osserva.csv").string()));
        assert(contenuto(dati/"legami.csv")==contenuto(dati/"osserva.csv"));
        // Controllo dell'intero stato persistente, rimuovendo dalla copia
        // solo gli identificatori e i segnali aggiunti dalla modalità 1.
        World normalizzata=b;
        normalizzata.config.households=0;
        for(auto &p:normalizzata.people) {p.household=-1;p.householdBias=0;}
        assert(scrivi(a,"base.sav")==scrivi(normalizzata,"normalizzata.sav"));
        for(int modo=0;modo<3;++modo) {
            const auto &v=m[modo];
            assert(displacement(*mondi[modo],1).personDays==v.totale);
            tabella<<seme<<','<<modo<<','<<(modo?g.size():0)<<','<<v.rientri<<','<<v.sfollati<<','
                   <<v.totale<<','<<v.positivi<<','<<v.negativi<<','<<v.ordinari<<','<<v.assistiti<<'\n';
        }
        std::cout<<seme<<" | gruppi "<<g.size()<<" | variazione rientri "<<m[2].rientri-m[1].rientri
                 <<" | sfollati finali "<<m[2].sfollati-m[1].sfollati
                 <<" | giorni-persona "<<m[2].totale-m[1].totale<<'\n';
    }
    assert(divergenze>0);
}

void parametri() {
    const auto path=dati/"variante.cfg";
    for(auto caso:{"households=1","contacts=1\nhouseholds=2","sandbox=1\nhouseholds=2",
                  "sandbox=1\ncontacts=0\nhouseholds=1","sandbox=1\ncontacts=1\nhouseholds=3",
                  "sandbox=1\ncontacts=1\nhouseholds=-1","sandbox=1\ncontacts=1\nhouseholds=1\nhouseholds=2"}) {
        std::ofstream(path)<<caso<<'\n';
        Config cfg;
        string errore;
        assert(!readConfig(path.string(),cfg,errore) && !errore.empty());
    }
    for(int modo:{1,2}) for(int densita:{8,128}) {
        std::ofstream(path)<<"households="<<modo<<"\ncontacts=1\nsandbox=1\ndensity="<<densita<<"\n";
        Config cfg;
        string errore;
        assert(readConfig(path.string(),cfg,errore));
        World w(cfg);
        assert(int(w.people.size())==8+26*densita);
        const auto g=classifica(w);
        assert(!g.empty());
        w.advance(30);
        assert(classifica(w)==g);
        ripresa(w,14);
    }
    std::cout<<"Configurazioni incoerenti respinte, densità 8 e 128 e ripresa bilingue superate.\n";
}
void precedenti(const fs::path &base) {
    for(string nome:{"giorno1.sav","anno.sav","migrata.sav"}) {
        World w(configura(2,1994));
        auto path=base/nome;
        assert(contenuto(path).starts_with("SAO_5 ") && w.load(path.string()));
        assert(w.config.contacts && !w.config.households && classifica(w).empty());
        assert(scrivi(w,"precedente.sav")==contenuto(path));
        assert(w.journalStart==(nome=="migrata.sav"?61:1));
        ripresa(w,12);
    }
    std::cout<<"Tre archivi SAO_5 del ciclo 6 riletti e riscritti byte per byte, senza nuclei.\n";
}
} // namespace
int main(int argc,char **argv) {
    fs::create_directories(dati);
    fs::create_directories("qa/esiti");
    setEnglish(false);
    parametri();
    misura();
    if(argc>1) precedenti(argv[1]);
}
