// CI-24C. Lo stesso programma misura sia il tag v0.4.0 (QA_ASCOLTO_BASE)
// sia il modello con l'anteprima. Le categorie sono mutuamente esclusive.
#include "sim.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <numeric>
#include <set>
using namespace ci;
using namespace std;
namespace fs=std::filesystem;
namespace {
enum Stato { Nuovo, Riuso, Assente, Scaduto };
struct Conta { array<int,4> n{}; int scadeOggi=0; };
array<Conta,2> tot{};
#ifndef QA_ASCOLTO_BASE
int previsti=0;
set<int> osservati;
#endif
string salva(const World &w,fs::path f) {
    assert(w.save(f.string()));
    ifstream in(f,ios::binary);
    return string(istreambuf_iterator<char>(in),{});
}
unsigned sorteggio(unsigned seme,unsigned giorno,unsigned id,unsigned k) {
    uint32_t v=seme+giorno*2654435761u+3266489917u*id+668265263u*(560+k);
    v=(v^(v>>16))*0x7feb352du;
    v=(v^(v>>15))*0x846ca68bu;
    return v^(v>>16);
}
void misura(unsigned seme,ofstream &csv,const fs::path &dir) {
    Config cfg;
    string err;
    assert(readConfig("scenari/legami.cfg",cfg,err) && cfg.sandbox && cfg.contacts && !cfg.households);
    cfg.seed=seme;
    World oggi(cfg);
    const auto prefisso=dir/to_string(seme);
    for(int g=2;g<=91;++g) {
        const auto rng=oggi.rng;
        auto domani=oggi;
        domani.advance();
        assert(domani.day==g);
        array<Conta,2> giorno{};
        int civili=0;
        for(int i=2;i<int(oggi.people.size());++i) {
            const auto &p=oggi.people[i],&q=domani.people[i];
            if(p.unit || p.roleId==3) continue;
            ++civili;
            int rientro=0;
            array<int,2> pesi{},stati{};
            for(int k=0;k<2;++k) {
                const auto &a=p.contacts[k],&b=q.contacts[k];
                const auto &fonte=oggi.people.at(a.person);
                const auto &luogo=oggi.districts.at(fonte.district);
                const bool vicino=fonte.district==p.district;
                const unsigned x=sorteggio(seme,g,i,k);
                const bool riceve=int(x%100)<28+a.trust/3+24*vicino-13*bool(luogo.curfew);
                assert(a.person==b.person && (b.lastDay==g)==riceve);
                const int eta=g-b.lastDay;
                int stato=stati[k]=riceve?Nuovo:!b.lastDay?Assente:eta<3?Riuso:Scaduto;
                ++giorno[k].n[stato];
                giorno[k].scadeOggi+=stato==Scaduto && eta==3;
                if(riceve) {
                    const int errore=(int((x>>8)%41)-20)*luogo.rumors/100;
                    int stima=clamp((2*fonte.opinion+fonte.loyalty)/3+errore,0,100);
                    int distanza=abs(stima-p.opinion);
                    int delta=distanza<12?1+int(vicino):distanza>24?-1-2*int(vicino):0;
                    assert(b.report==stima && b.trust==clamp(a.trust+delta,5,95));
                    if(p.displacedDays && fonte.district==p.home)
                        rientro+=clamp((50-(fonte.fear+fonte.need)/2+errore/2)*b.trust/300,-6,6);
                } else {
                    assert(b.lastDay==a.lastDay && b.report==a.report);
                    assert(b.trust==a.trust+(g%7?0:clamp(45-a.trust,-1,1)));
                }
                if(stato==Nuovo || stato==Riuso)
                    pesi[k]=(b.report-p.opinion)*(3-eta)*b.trust;
            }
            assert(q.influence==clamp((pesi[0]+pesi[1])/700,-8,8));
            assert(q.returnBias==clamp(rientro,-10,10));
            // Due riceventi fissi di verifica giornaliera, più il primo caso
            // di ogni stato per ciascuna fonte, senza chiamare l'API per tutti.
            const bool fabio=seme==1994 && g==62 && i==21;
            if(fabio) {
                assert(p.name=="Fabio Cruz" && p.district==9);
                cout<<"Fabio G61 → G62. Opinione iniziale "<<p.opinion<<"\n";
                for(int k=0;k<2;++k) {
                    const auto &a=p.contacts[k],&b=q.contacts[k];
                    cout<<"Fonte "<<a.person<<" a "<<oggi.districts.at(oggi.people.at(a.person).district).name
                        <<", G"<<a.lastDay<<" "<<a.report<<"% fiducia "<<a.trust
                        <<" → G"<<b.lastDay<<" "<<b.report<<"% fiducia "<<b.trust<<" peso "<<pesi[k]<<"\n";
                }
                cout<<"Influenza "<<q.influence<<", rientro "<<q.returnBias<<"\n";
            }
#ifndef QA_ASCOLTO_BASE
            if(i==21 || i==55 || !osservati.count(stati[0]) || !osservati.count(4+stati[1])) {
                const auto f=oggi.forecastListening(i);
                assert(f.available && f.day==g && f.contacts==q.contacts && f.weights==pesi);
                assert(f.influence==q.influence && f.returnBias==q.returnBias);
                osservati.insert(stati[0]);
                osservati.insert(4+stati[1]);
                ++previsti;
            }
#endif
        }
        assert(oggi.rng==rng && oggi.day==g-1);
        for(int k=0;k<2;++k) {
            const auto &c=giorno[k];
            assert(accumulate(c.n.begin(),c.n.end(),0)==civili);
            csv<<seme<<','<<g<<','<<k<<','<<civili;
            for(int j=0;j<4;++j) {csv<<','<<c.n[j];tot[k].n[j]+=c.n[j];}
            csv<<','<<c.scadeOggi<<'\n';
            tot[k].scadeOggi+=c.scadeOggi;
        }
        if(g==62 && seme==1994) salva(oggi,dir/"fabio61.sav");
        oggi.advance();
        assert(oggi.rng==domani.rng && oggi.day==g);
        if(g==31 || g==61 || g==91)
            assert(salva(oggi,prefisso.string()+"-"+to_string(g)+".sav")==salva(domani,dir/"diretta.sav"));
    }
    assert(oggi.csv(prefisso.string()+".csv"));
}
}
int main(int argc,char **argv) {
    if(argc!=2) return 2;
    fs::path dir=argv[1];
    fs::create_directories(dir);
    ofstream csv(dir/"ascolto.csv");
    csv<<"seme,giorno,fonte,civili,nuovi,riuso,assenti,scaduti,prima_scadenza\n";
    for(unsigned seme=1994;seme<=2001;++seme) misura(seme,csv,dir);
    csv.close(); assert(csv);
    for(int k=0;k<2;++k) {
        cout<<"Fonte "<<k<<" nuovi, riuso, assenti, scaduti";
        for(int n:tot[k].n) {assert(n>0);cout<<" "<<n;}
        cout<<", di cui alla prima scadenza "<<tot[k].scadeOggi<<"\n";
    }
#ifndef QA_ASCOLTO_BASE
    World w;
    assert(!w.forecastListening(21).available);
    Config c;c.sandbox=true;
    assert(!World(c).forecastListening(21).available);
    w.setEnglish(true);
    assert(w.load((dir/"fabio61.sav").string()) && w.english);
    assert(!w.forecastListening(-1).available && !w.forecastListening(int(w.people.size())).available);
    const auto prima=salva(w,dir/"prima.sav");
    auto f=w.forecastListening(21);
    assert(f.available && f.day==62 && f==w.forecastListening(21));
    assert(prima==salva(w,dir/"dopo.sav"));
    w.advance();
    assert(w.people[21].contacts==f.contacts);
    w.day=1000000;
    assert(!w.forecastListening(21).available && osservati.size()==8);
    cout<<previsti<<" anteprime verificate, due fonti e quattro stati.\n";
#endif
}
