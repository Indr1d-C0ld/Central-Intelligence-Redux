// CI-36C. Gli effetti dei soccorsi sono ricontati persona per persona
// alla chiusura di ogni giornata dopo avere davvero impartito l'ordine.
#include "sim.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <filesystem>
#include <fstream>
#include <iostream>
using namespace std;
using namespace ci;
namespace fs=std::filesystem;
namespace {
fs::path dir;
int rami=0,esclusi=0,limite=0;
Config cfg(unsigned seme) {
    Config c;string errore;
    assert(readConfig("scenari/turni.cfg",c,errore));
    c.seed=seme;
    return c;
}
string salva(const World &w,string nome) {
    assert(w.save((dir/nome).string()));
    ifstream in(dir/nome,ios::binary);
    string s(istreambuf_iterator<char>(in),{});
    assert(s.starts_with("SAO_10 "));
    return s;
}
ShiftOutlook verifica(const World &w,int id,bool stampa=false) {
    auto rng=w.rng;
    int g=w.day,crediti=w.budget;
    auto ordini=w.pending.size();
    auto f=w.shiftOutlook(id);
    assert(w.day==g && w.rng==rng && w.pending.size()==ordini && w.budget==crediti);
    assert(f.available && f.days==min(7,1000000-g));
    const auto &p=w.people.at(id);
    const array sedi{p.shiftFrom,p.district};
    for(int ramo=0;ramo<3;++ramo) {
        World partita=w;
        auto &b=f.branches[ramo];
        if(ramo==0) assert(b.available && !b.cost);
        else {
            auto distretto=sedi[ramo-1];
            auto offerta=w.offer(2,3,distretto);
            assert(b.available==offerta.allowed && b.cost==offerta.cost);
            assert(partita.order(2,3,distretto)==b.available);
            if(!b.available) {
                ++esclusi;
                assert(b.sites[0]==ShiftImpact{} && b.sites[1]==ShiftImpact{});
                continue;
            }
            assert(partita.budget==crediti-b.cost && partita.pending.size()==ordini+1);
        }
        ++rami;
        array<ShiftImpact,2> misure{};
        while(partita.day<g+f.days) {
            partita.advance();
            for(int j=0;j<2;++j) {
                auto &m=misure[j];
                m.services=partita.districts[sedi[j]].services;
                if(m.services==45) ++limite;
                if(m.services>=45) continue;
                ++m.lowDays;
                for(auto &persona:partita.people) if(persona.district==sedi[j]) {
                    if(persona.displacedDays) ++m.displacedLow;
                    else ++m.othersLow;
                }
            }
        }
        if(stampa) {
            cout<<"G"<<g<<" "<<p.name<<" ramo "<<ramo<<" costo "<<b.cost;
            for(auto &m:misure)
                cout<<" | "<<m.services<<" "<<m.lowDays<<" "<<m.displacedLow<<" "<<m.othersLow;
            cout<<endl;
        }
        assert(b.sites==misure);
    }
    return f;
}
void casi() {
    constexpr int id=905;
    World oggi(cfg(1994));
    assert(oggi.shiftOutlook(id)==ShiftOutlook{});
    oggi.advance(36);
    assert(oggi.people[id].shiftFrom==17 && oggi.people[id].district==18);
    for(int i:{-1,0,1,int(oggi.people.size())}) assert(oggi.shiftOutlook(i)==ShiftOutlook{});
    const auto prima=salva(oggi,"inizio.sav");
    verifica(oggi,id,true);
    assert(prima==salva(oggi,"dopo.sav"));
    auto limiteFondi=oggi;
    limiteFondi.budget=oggi.offer(2,3,17).cost-1;
    auto pochi=verifica(limiteFondi,id);
    assert(!pochi.branches[1].available && !pochi.branches[2].available);
    ++limiteFondi.budget;
    auto giusti=verifica(limiteFondi,id);
    assert(giusti.branches[1].available && giusti.branches[2].available);
    auto occupato=oggi;
    assert(occupato.order(2,3,0));
    auto r=verifica(occupato,id);
    assert(!r.branches[1].available && !r.branches[2].available);
    // Un secondo agente ha già disposto Soccorsi solo in uno dei due centri.
    for(int j:{1,2}) {
        auto a=oggi;
        a.setEnglish(j==2);
        assert(a.order(5,3,j==1?17:18));
        auto stato=salva(a,"ordine.sav");
        auto f=verifica(a,id);
        assert(!f.branches[j].available && f.branches[3-j].available);
        assert(stato==salva(a,"immutata.sav"));
        World b;b.setEnglish(!a.english);
        assert(b.load((dir/"ordine.sav").string()) && b.english!=a.english);
        assert(verifica(b,id)==f);
        a.advance(7);b.advance(7);b.setEnglish(a.english);
        assert(salva(a,"diretta.sav")==salva(b,"ripresa.sav"));
    }
    for(int n=0;n<=7;++n) {
        auto z=oggi;z.day=1000000-n;
        z.people[id].shiftDay=z.day;
        if(!n) assert(z.shiftOutlook(id)==ShiftOutlook{});
        else assert(verifica(z,id).days==n);
    }
    auto spento=oggi;spento.config.shifts=false;
    assert(spento.shiftOutlook(id)==ShiftOutlook{});
    auto campagna=oggi;campagna.config.sandbox=false;
    assert(campagna.shiftOutlook(id)==ShiftOutlook{});
    oggi.advance();assert(oggi.shiftOutlook(id)==ShiftOutlook{});
}
}
int main(int argc,char **argv) {
    if(argc!=2) return 2;
    dir=argv[1];fs::create_directories(dir);
    casi();
    int turni=0,vuoti=0,multipli=0;
    for(unsigned seme=1994;seme<=2001;++seme) {
        World w(cfg(seme));w.setEnglish(seme%2);
        for(int g=2;g<=91;++g) {
            w.advance();
            int oggi=0;
            for(int i=0;i<int(w.people.size());++i) if(w.people[i].shiftFrom>=0) {
                verifica(w,i);
                ++oggi;
            }
            if(!oggi) assert(w.shiftOutlook(905)==ShiftOutlook{});
            turni+=oggi;vuoti+=oggi==0;multipli+=oggi>1;
        }
    }
    assert(turni==457 && multipli && vuoti && limite && esclusi);
    cout<<turni<<" turni su 8 semi, "<<vuoti<<" giornate vuote e "<<multipli<<" multiple. "
        <<rami<<" rami riprodotti, "<<esclusi<<" indisponibili, "<<limite
        <<" chiusure a 45. Calendario, bilancio e riprese IT/EN verificati."<<endl;
}
