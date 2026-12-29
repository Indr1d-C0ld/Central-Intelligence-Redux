// CI-39C. Ricostruzione dalla chiusura del giorno effettivamente giocato.
// La sintesi istituzionale precede l'eventuale adesione spontanea.
#include "sim.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <filesystem>
#include <fstream>
#include <iostream>
using namespace ci;
using namespace std;
namespace fs=std::filesystem;
namespace {
fs::path dir;
array<int,4> ragioni{};
int adesioni=0;
Config cfg(unsigned seme) {
    Config c;string errore;
    assert(readConfig("scenari/turni.cfg",c,errore));
    c.seed=seme;
    return c;
}
string salva(const World &w,string nome) {
    assert(w.save((dir/nome).string()));
    ifstream in(dir/nome,ios::binary);
    return string(istreambuf_iterator<char>(in),{});
}
GovernmentOutlook osserva(const World &a,World &b,bool palazzo=false) {
    auto rng=a.rng;
    int g=a.day,saldo=a.budget;
    size_t ordini=a.pending.size();
    auto f=a.governmentOutlook();
    assert(a.rng==rng && a.day==g && a.budget==saldo && a.pending.size()==ordini);
    b=a;b.advance();
    assert(f.available && f.day==g+1 && b.day==f.day && f.civilian==a.oppositionRules);
    int consenso=0,servizi=0,tensione=0,patti=0;
    for(auto &p:b.people) consenso+=p.loyalty;
    consenso/=int(b.people.size());
    for(auto &d:b.districts) {
        servizi+=d.services;
        tensione+=d.tension;
        patti+=d.pact;
    }
    bool adesione=false;
    for(auto &e:b.log) if(e.day==b.day && (e.text.find("aderisce spontaneamente")!=string::npos ||
                                            e.alternate.find("aderisce spontaneamente")!=string::npos))
        adesione=true;
    adesioni+=adesione;
    patti-=adesione;
    assert(f.support==consenso && f.pacts==patti);
    const int governo=a.oppositionRules?consenso:100-consenso;
    int target=clamp((governo+servizi/26+100-tensione/26)/3-a.config.repression/9,0,100);
    int leg=a.legitimacy;
    if(a.treaty==1 && abs(a.trade)>=60) leg=max(0,leg-11);
    leg=clamp(target,leg-2,leg+2);
    assert(f.incumbent==governo && f.legitimacy==leg);
    int crisi=(leg<=32 || governo<=35)?a.crisisDays+1:0;
    int pausa=palazzo?31:max(0,a.mandate+31-b.day);
    assert(f.crisisDays==crisi && f.cooldown==pausa && f.palace==palazzo);
    // Se il governo civile cade, la penalità di 14 arriva dopo la verifica.
    bool caduta=a.oppositionRules && !b.oppositionRules;
    if(!caduta || b.trust) assert(f.trust==b.trust+(caduta?14:0));
    else assert(f.trust<=14);
    bool voto=b.day%30==0 && governo<=44 && patti>7 && f.trust>59;
    bool rivolta=crisi>7 && !pausa && (a.oppositionRules || consenso>56 || (patti>2 && f.trust>44));
    int motivo=palazzo?1:voto?2:rivolta?3:0;
    assert(f.revolt==rivolta && f.election==voto && f.reason==motivo);
    assert(b.transitions==a.transitions+(motivo!=0) && b.crisisDays==(motivo?0:crisi));
    assert(f.afterCivilian==b.oppositionRules && f.afterCivilian==(f.civilian!=(motivo!=0)));
    assert(f.afterLegitimacy==b.legitimacy && b.legitimacy==(motivo?58:leg));
    ++ragioni.at(motivo);
    return f;
}
// Stati sintetici: il voto può coincidere con il raggiungimento della crisi
// o con la conclusione di una missione a Palazzo.
void casi() {
    World campagna;assert(campagna.governmentOutlook()==GovernmentOutlook{});
    World w(cfg(1994)),dopo=w;
    w.day=999999;assert(osserva(w,dopo).day==1000000);
    assert(dopo.governmentOutlook()==GovernmentOutlook{});
    w.day=59;w.trust=60;w.legitimacy=20;w.crisisDays=7;
    for(auto &p:w.people) p.loyalty=80;
    for(auto &d:w.districts){d.support=80;d.services=80;d.tension=20;d.pact=1;}
    auto doppio=osserva(w,dopo);
    assert(doppio.election && doppio.revolt && doppio.reason==2);
    auto x=w;
    assert(x.order(0,10,24));
    x.agents[0].busy=1;x.pending.back().due=60;x.pending.back().strength=0;
    auto palazzo=osserva(x,dopo,true);
    assert(palazzo.election && !palazzo.revolt && palazzo.reason==1);
    x=w;x.trust=59;x.mandate=30;
    assert(osserva(x,dopo).reason==0);
    x.mandate=29;assert(osserva(x,dopo).reason==3);
    x.crisisDays=6;assert(osserva(x,dopo).reason==0);
    // Si cerca un ottavo patto entrato dopo la fotografia del voto.
    bool ottavo=false;
    for(int k=0;k<26 && !ottavo;++k) {
        x=w;x.crisisDays=0;x.trust=59;
        for(int i=0;i<26;++i) x.districts[i].pact=(i+k)%26<7;
        auto y=osserva(x,dopo);
        if(dopo.stats().pacts==8) {
            assert(y.pacts==7 && y.trust==60 && !y.election && y.reason==0);
            ottavo=true;
        }
    }
    assert(ottavo);
    x=w;x.treaty=1;x.trade=60;osserva(x,dopo);
    for(bool en:{false,true}) {
        World a(cfg(1994));a.setEnglish(en);a.advance(42);
        assert(a.order(2,3,18));
        a.advance(a.agents[2].busy-1);
        assert(a.agents[2].busy==1);
        auto prima=salva(a,"prima.sav");
        auto f=osserva(a,dopo);
        assert(prima==salva(a,"dopo.sav"));
        World b;b.setEnglish(!en);
        assert(b.load((dir/"prima.sav").string()) && b.english!=en);
        assert(f==b.governmentOutlook());
        b.advance();b.setEnglish(en);
        assert(salva(b,"ripresa.sav")==salva(dopo,"diretta.sav"));
    }
}
}
int main(int argc,char **argv) {
    if(argc!=2) return 2;
    dir=argv[1];fs::create_directories(dir);
    for(unsigned seme=1994;seme<=2001;++seme) {
        World w(cfg(seme)),dopo=w;
        w.setEnglish(seme%2);
        for(int g=2;g<=91;++g) {
            auto f=osserva(w,dopo);
            if(seme==1994 && g==44) {
                cout<<"G44 civile "<<f.civilian<<" supporto "<<f.support<<" governo "<<f.incumbent
                    <<" legittimità "<<f.legitimacy<<" crisi "<<f.crisisDays<<" patti "<<f.pacts
                    <<" fiducia "<<f.trust<<" attesa "<<f.cooldown<<" motivo "<<f.reason
                    <<" poi civile "<<f.afterCivilian<<" legittimità "<<f.afterLegitimacy<<endl;
                assert(f.reason==3);
            }
            w=dopo;
        }
    }
    cout<<"720 giorni. Continuità "<<ragioni[0]<<", crisi "<<ragioni[3]<<", adesioni "<<adesioni<<endl;
    casi();
    cout<<"Voto, Palazzo, crisi, adesioni, calendario e riprese bilingui con missione in scadenza verificati.\n";
}
