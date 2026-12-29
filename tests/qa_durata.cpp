// CI-57C. Due partite intere per seme. Si ricavano gli eventi dai
// cambiamenti quotidiani dei distretti, senza concatenare anteprime.
#include "sim.hpp"
#include <algorithm>
#include <array>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <tuple>
using namespace std;
using namespace ci;
namespace fs=std::filesystem;
namespace {
void verifica(bool condizione,const char *messaggio){
    if(!condizione)throw runtime_error(messaggio);
}
ofstream apri(const fs::path &nome,const char *intestazione){
    ofstream out(nome,ios::binary);
    out.exceptions(ios::badbit|ios::failbit);
    out<<intestazione<<'\n';
    return out;
}
Config leggi(string nome){
    Config c;string errore;
    verifica(readConfig("scenari/"+nome+".cfg",c,errore),"Configurazione non leggibile");
    return c;
}
auto opzioni(const Config &c){
    return tie(c.seed,c.sandbox,c.contacts,c.crisis,c.repression,c.rumors,c.budget,
               c.deadline,c.difficulty,c.density,c.coordination,c.households,c.provenance,
               c.mutual,c.hosting,c.hostLoad,c.shifts);
}
auto stato(const District &d){
    return tie(d.name,d.x,d.y,d.links,d.support,d.tension,d.services,d.supply,d.rumors,
               d.intel,d.damage,d.population,d.displaced,d.curfew,d.strike,d.aid,d.guard,
               d.pact,d.bias,d.reviewDays);
}
void partenza(const World &a,const World &b){
    verifica(a.day==1 && b.day==1 && a.rng==b.rng && a.trust==b.trust &&
             a.oppositionRules==b.oppositionRules && a.legitimacy==b.legitimacy &&
             a.transitions==b.transitions && a.president==b.president && a.rival==b.rival,
             "Partenza diversa");
    verifica(a.districts.size()==26 && b.districts.size()==26,"Numero di centri");
    for(int i=0;i<26;++i)
        verifica(stato(a.districts[i])==stato(b.districts[i]) && !a.districts[i].reviewDays,
                 "Centro iniziale differente");
}
void senzaOrdini(const World &w){
    verifica(w.pending.empty() && all_of(w.agents.begin(),w.agents.end(),
        [](const auto &a){return a.action==-1 && !a.busy;}),"Ordine inatteso");
}
struct Totali {
    int patti=0,attese=0,fuori=0,aperture=0,conferme=0,revoche=0,civili=0;
};
Totali partita(World &w,ostream &dati,ostream &isola,array<int,120> &governo){
    const int ramo=w.config.review;
    const auto seme=w.config.seed;
    const int iniziali=w.transitions;
    senzaOrdini(w);
    Totali t;
    int patti=0,inCorso=0;
    for(int giorno=2;giorno<=121;++giorno){
        auto ieri=w.districts;
        bool prima=w.oppositionRules;
        int passaggi=w.transitions;
        w.advance();
        senzaOrdini(w);
        verifica(w.day==giorno && w.transitions==passaggi+(prima!=w.oppositionRules),
                 "Calendario o passaggio di governo");
        patti=0;inCorso=0;
        int avviati=0,confermati=0,revocati=0;
        for(int i=0;i<26;++i){
            const auto &a=ieri[i],&b=w.districts[i];
            const bool attesa=b.reviewDays>0,crisi=b.tension>82||b.support<24;
            verifica((!attesa || (ramo && b.pact)) && b.reviewDays>=0 && b.reviewDays<=3,
                     "Rinvio privo di patto o durata non valida");
            // Nuove pratiche solo per patti in vigore prima della chiusura.
            if(a.reviewDays){
                verifica(b.reviewDays==a.reviewDays-1,"Scadenza non rispettata");
                if(a.reviewDays==1){
                    verifica(bool(b.pact)==!crisi,"Riesame incoerente con gli indicatori");
                    confermati+=b.pact;
                }
            }else if(attesa){
                verifica(a.pact && crisi && b.reviewDays==3,"Apertura non valida");
                ++avviati;
            }
            // In assenza di ordini una perdita è una revoca locale.
            // Crisi e adesione spontanea hanno requisiti incompatibili.
            if(a.pact && !b.pact){
                verifica(crisi && (!ramo || a.reviewDays==1),"Revoca anticipata");
                ++revocati;
            }
            if(!a.pact && b.pact)
                verifica(giorno%10==0 && b.support>=62 && b.services>28 && b.tension<72,
                         "Adesione inattesa");
            patti+=b.pact;inCorso+=attesa;
            t.fuori+=b.pact && !attesa;
        }
        const auto &s=w.history.back();
        verifica(s.day==giorno && s.pacts==patti && s.trust==w.trust &&
                 s.transitions==w.transitions && s.civilian==int(w.oppositionRules),
                 "Cronologia nazionale incoerente");
        governo[giorno-2]=s.civilian;
        t.patti+=patti;t.attese+=inCorso;t.civili+=s.civilian;
        t.aperture+=avviati;t.conferme+=confermati;t.revoche+=revocati;
        verifica(t.fuori==t.patti-t.attese,"Saldo dei patti");
        if(ramo)verifica(t.aperture==t.conferme+t.revoche+inCorso,"Saldo delle pratiche");
        isola<<seme<<','<<ramo<<','<<giorno<<','<<patti<<','<<w.trust<<','<<w.transitions<<','
             <<s.civilian<<','<<inCorso<<','<<avviati<<','<<confermati<<','<<revocati<<'\n';
    }
    dati<<seme<<','<<ramo<<','<<t.patti<<','<<t.attese<<','<<t.fuori<<','<<t.aperture<<','
        <<t.conferme<<','<<t.revoche<<','<<inCorso<<','<<patti<<','<<w.trust<<','
        <<w.transitions-iniziali<<','<<t.civili<<'\n';
    return t;
}
}
int main(int argc,char **argv){
    if(argc!=2)return 2;
    auto c=leggi("turni"),d=leggi("rinvio");
    verifica(!c.review && d.review && c.sandbox && !c.hasLocal() && !d.hasLocal() &&
             opzioni(c)==opzioni(d),"Gli scenari non differiscono solo per Rinvio");
    fs::path dir=argv[1];fs::create_directories(dir);
    auto dati=apri(dir/"durata.csv","seed,branch,pact_days,waiting_days,outside_days,opened,upheld,revoked,pending,pacts,trust,transitions,civilian_days");
    auto isola=apri(dir/"isola.csv","seed,branch,day,pacts,trust,transitions,civilian,waiting,opened,upheld,revoked");
    array<int,32> scarti{};
    int diversi=0;
    for(unsigned seme=40001;seme<=40032;++seme){
        c.seed=d.seed=seme;
        World a(c),b(d);
        partenza(a,b);
        array<int,120> formaA{},formaB{};
        auto x=partita(a,dati,isola,formaA);
        auto y=partita(b,dati,isola,formaB);
        diversi+=formaA!=formaB;
        scarti[seme-40001]=y.fuori-x.fuori;
    }
    dati.close();isola.close();
    cout<<"Coppie con almeno una sera di governo diverso "<<diversi<<". Scarti in ordine di seme";
    for(int x:scarti)cout<<' '<<x;
    cout<<endl;
}
