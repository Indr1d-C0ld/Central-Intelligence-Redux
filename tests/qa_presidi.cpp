// CI-20C. Il riscontro usa le posizioni vere della sera precedente e
// una copia con Presidi spenti come riferimento per il punteggio lordo.
#include "sim.hpp"
#include <algorithm>
#include <cassert>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <set>
using namespace ci;
using namespace std;
namespace {
const string base="qa/prove/ci20c/";
int prove=0, ritorni=0, diretti=0, esenzioni=0, tetto=0;
set<int> ruoli;
string salva(const World &w,string nome) {
    assert(w.save(base+nome));
    ifstream f(base+nome,ios::binary);
    string bytes(istreambuf_iterator<char>(f),{});
    assert(bytes.starts_with(w.config.coordination?"SAO_7 ":w.config.households?"SAO_6 ":
                             w.config.contacts?"SAO_5 ":"SAO_3 "));
    return bytes;
}
void verifica(const World &w,int id,const World &domani,bool radio=false) {
    const auto &p=w.people.at(id);
    const auto f=w.forecastUnit(id);
    World controllo=w;
    controllo.config.coordination=false;
    const auto lordo=controllo.forecastUnit(id);
    assert(f.available && f.roll==lordo.roll && f.drive==p.drive && f.day==w.day+1);
    assert(f.places==lordo.places && f.destination==domani.people.at(id).district);
    ++prove;
    ruoli.insert(p.roleId);
    if(p.roleId!=8 && p.roleId!=9) {
        assert(f==lordo && !f.coordinated && f.peers.empty() && f.backtrack.empty() && f.emergency.empty());
        return;
    }
    const size_t n=f.places.size();
    assert(f.coordinated && n==f.peers.size() && n==f.emergency.size() && n==f.backtrack.size());
    size_t scelto=0;
    for(size_t j=0;j<n;++j) {
        int centro=f.places[j];
        const auto &d=w.districts.at(centro);
        int altri=0;
        for(auto &q:w.people) altri+=&q!=&p && q.roleId==p.roleId && q.district==centro;
        bool torna=p.previous!=p.district && centro==p.previous;
        int tensione=min(100,d.tension+(radio && centro==0?6:0));
        bool emergenza=tensione>=85 || d.services<=25;
        assert(f.peers[j]==altri && f.backtrack[j]==torna && f.emergency[j]==emergenza);
        int costo=emergenza?0:min(12,4*altri)+8*torna;
        int punti=lordo.scores.at(j)-costo;
        assert(punti==f.scores.at(j));
        if(punti-f.scores[scelto]>5) scelto=j;
        ritorni+=torna && !emergenza;
        tetto+=altri>3 && !emergenza;
        esenzioni+=emergenza && (altri || torna);
    }
    int motivo=f.roll<p.drive?0:f.roll>90?1:2;
    int arrivo=motivo==0?f.places[scelto]:motivo==1?p.home:p.district;
    assert(f.preferred==f.places[scelto] && motivo==f.reason && arrivo==f.destination);
    diretti+=motivo==1 && find(f.places.begin(),f.places.end(),p.home)==f.places.end();
}
void estremi() {
    Config c;
    c.sandbox=c.coordination=true;
    World w(c);
    // Juan lascia come traccia il primo vicino. Raggruppare le altre
    // pattuglie rende visibili simultaneamente tetto ed eccezioni locali.
    auto &p=w.people.at(9);
    int meta=p.previous=w.districts.at(p.district).links.front();
    for(auto &q:w.people) if(&q!=&p && q.roleId==p.roleId) q.district=meta;
    auto &d=w.districts.at(meta);
    for(auto [t,s]:{pair{84,26},{85,26},{84,25},{85,25}}) {
        d.tension=t;
        d.services=s;
        auto domani=w;
        domani.advance();
        verifica(w,9,domani);
        auto f=w.forecastUnit(9);
        assert(f.peers[1]==25 && f.backtrack[1] && f.emergency[1]==(t==85 || s==25));
    }
}
void ciclo(string nome) {
    Config c;
    string err;
    assert(readConfig("scenari/"+nome+".cfg",c,err));
    c.coordination=true;
    World w(c);
    assert(!w.forecastUnit(21).available);
    for(int g=1;g<=10;++g) {
        World domani=w;
        domani.advance();
        const auto rng=w.rng;
        for(int i=2;i<int(w.people.size());++i)
            if(w.people[i].unit || w.people[i].roleId==3) verifica(w,i,domani);
        assert(w.rng==rng && w.day==g);
        w.advance();
        assert(w.rng==domani.rng);
    }
    assert(w.order(1,2,0));
    w.advance(w.agents[1].busy-1);
    w.districts[0].tension=79;
    w.districts[0].services=26;
    auto prima=salva(w,"prima.sav");
    auto domani=w;
    domani.advance();
    bool bersaglio=false;
    for(int i=2;i<int(w.people.size());++i) if(w.people[i].unit || w.people[i].roleId==3) {
        verifica(w,i,domani,true);
        const auto f=w.forecastUnit(i);
        bersaglio|=f.coordinated && find(f.places.begin(),f.places.end(),0)!=f.places.end();
    }
    assert(bersaglio && prima==salva(w,"dopo.sav"));
    World en;
    en.setEnglish(!w.english);
    assert(en.load(base+"prima.sav") && en.config.coordination && en.english!=w.english);
    assert(en.config.contacts==c.contacts && en.config.households==c.households);
    assert(en.forecastUnit(9)==w.forecastUnit(9));
    en.advance(20);
    en.setEnglish(w.english);
    w.advance(20);
    assert(salva(w,"diretta.sav")==salva(en,"ripresa.sav"));
    for(size_t n:{size_t(0),prima.size()/2,prima.size()-1}) {
        ofstream(base+"manca.sav",ios::binary)<<prima.substr(0,n);
        assert(!w.load(base+"manca.sav") && salva(w,"dopo.sav")==salva(en,"ripresa.sav"));
    }
    c.coordination=false;
    World storico(c);
    storico.advance(8);
    auto vecchio=salva(storico,"storico.sav");
    assert(w.load(base+"storico.sav") && !w.config.coordination && vecchio==salva(w,"dopo.sav"));
}
}
int main() {
    filesystem::create_directories(base);
    Config c;
    string err;
    for(string testo:{"coordination=1","sandbox=1\ncoordination=-1","sandbox=1\ncoordination=2",
                       "sandbox=1\ncoordination=1\ncoordination=0"}) {
        ofstream(base+"errato.cfg")<<testo<<"\n";
        assert(!readConfig(base+"errato.cfg",c,err));
    }
    estremi();
    for(string nome:{"crisi","legami","nuclei-controllo","presidi"}) ciclo(nome);
    assert(ruoli.size()==4 && ritorni && diretti && esenzioni && tetto);
    cout<<prove<<" previsioni, "<<ritorni<<" candidati di ritorno penalizzati, "<<esenzioni
        <<" esenzioni, "<<tetto<<" limiti applicati e "<<diretti<<" rientri non adiacenti.\n";
    cout<<"SAO_7 senza legami e con legami e nuclei, IT → EN, archivi troncati e ripresa SAO_3/5/6 verificati.\n";
}
