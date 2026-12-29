// CI-41C. Ogni previsione del laboratorio è confrontata con tre partite
// distinte, impartendo gli ordini e registrando le chiusure successive.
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
int finestre=0,esclusi=0,rami=0,cambi=0,fallimenti=0,inCorso=0;
Config cfg(unsigned seme) {
    Config c;string errore;
    assert(readConfig("scenari/turni.cfg",c,errore));
    c.seed=seme;
    return c;
}
int centro(const World &w) {
    int d=0;
    for(int k=1;k<26;++k)
        if(w.districts[k].tension>w.districts[d].tension) d=k;
    return d;
}
string salva(const World &w,const string &nome) {
    assert(w.save((dir/nome).string()));
    ifstream in(dir/nome,ios::binary);
    return string(istreambuf_iterator<char>(in),{});
}
ResponseOutlook verifica(const World &w,int d,bool stampa=false) {
    auto rng=w.rng;
    int g=w.day,saldo=w.budget;
    size_t mandati=w.pending.size(),giorni=w.history.size();
    auto f=w.responseOutlook(d);
    assert(w.day==g && w.budget==saldo && w.rng==rng && w.pending.size()==mandati && w.history.size()==giorni);
    assert(f.available && f.days==min(7,1000000-g));
    ++finestre;
    for(int i=0;i<3;++i){
        World b=w;
        auto &r=f.branches[i];
        const int agente=i==1?0:2,azione=i==1?5:3;
        int durata=0;
        if(!i) assert(r.available && !r.cost);
        else {
            auto o=w.offer(agente,azione,d);
            assert(o.allowed==r.available && o.cost==r.cost && o.cost==(i==1?7:9));
            assert(b.order(agente,azione,d)==r.available);
            if(!o.allowed){
                assert(!o.reason.empty());
                ResponseBranch vietato{};vietato.cost=o.cost;
                assert(vietato==r && b.budget==saldo);
                ++esclusi;
                continue;
            }
            durata=o.days;
            assert(b.agents[agente].busy==durata && b.budget==saldo-o.cost);
            assert(b.pending.size()==mandati+1 && b.pending.back().due==g+durata);
        }
        ++rami;
        int tensione=0,passaggi=0;
        if(stampa) cout<<"G"<<g<<" "<<w.districts[d].name<<" ramo "<<i<<" costo "<<r.cost<<" tensioni";
        while(b.day<g+f.days) {
            bool civile=b.oppositionRules;
            b.advance();
            passaggi+=b.oppositionRules!=civile;
            tensione+=b.districts[d].tension;
            if(stampa) cout<<" "<<b.districts[d].tension;
            if(i && b.day==g+durata){
                assert(b.agents[agente].action==-1);
                fallimenti+=b.agents[agente].statusId>=2;
            }
        }
        if(i && durata>f.days) {
            assert(b.agents[agente].action==azione && b.agents[agente].busy==durata-f.days);
            ++inCorso;
        }
        int sfollati=0;
        for(const auto &p:b.people) sfollati+=p.district==d && p.displacedDays>0;
        assert(r.tensionSum==tensione && r.services==b.districts[d].services && r.displaced==sfollati);
        assert(r.trust==b.trust && r.transitions==passaggi && passaggi==b.transitions-w.transitions);
        cambi+=passaggi;
        if(stampa) cout<<" | "<<tensione<<" "<<r.services<<" "<<sfollati<<" "<<r.trust<<" "<<passaggi<<endl;
    }
    return f;
}
void casi() {
    World campagna;
    assert(campagna.responseOutlook(0)==ResponseOutlook{});
    World w(cfg(1994));w.advance(43);
    int d=centro(w);assert(d==12 && w.districts[d].tension==87);
    verifica(w,d,true);
    for(int k:{-1,26})assert(w.responseOutlook(k)==ResponseOutlook{});
    auto a=w;
    for(int soldi:{0,6,7,8,9}) {
        a.budget=soldi;
        auto f=verifica(a,d);
        assert(f.branches[1].available==(soldi>=7) && f.branches[2].available==(soldi>=9));
    }
    a=w;
    assert(a.order(0,0,1));
    auto parziale=verifica(a,d);
    assert(!parziale.branches[1].available && parziale.branches[2].available);
    assert(a.order(2,3,18));
    auto occupati=verifica(a,d);
    assert(!occupati.branches[1].available && !occupati.branches[2].available);
    a=w;
    assert(a.order(5,3,d));
    auto duplicato=verifica(a,d);
    assert(duplicato.branches[1].available && !duplicato.branches[2].available);
    for(int n=0;n<=7;++n){
        a=w;a.day=1000000-n;
        if(n)assert(verifica(a,d).days==n);
        else assert(a.responseOutlook(d)==ResponseOutlook{});
    }
    for(bool en:{false,true}) {
        a=w;a.setEnglish(en);
        assert(a.order(1,2,d));
        a.advance(a.agents[1].busy-1);
        assert(a.agents[1].busy==1);
        auto prima=salva(a,"prima.sav");
        auto f=verifica(a,d);
        assert(salva(a,"dopo.sav")==prima);
        World b;b.setEnglish(!en);
        assert(b.load((dir/"prima.sav").string()) && b.english!=en);
        assert(verifica(b,d)==f);
        a.advance(7);b.advance(7);b.setEnglish(en);
        assert(salva(a,"diretta.sav")==salva(b,"ripresa.sav"));
    }
}
}
int main(int argc,char **argv){
    if(argc!=2)return 2;
    dir=argv[1];fs::create_directories(dir);
    casi();
    for(unsigned seme=1994;seme<=2001;++seme){
        World w(cfg(seme));w.setEnglish(seme%2);
        for(int g=1;g<=91;++g) {
            if(g>1)w.advance();
            if(g==44)for(int d=0;d<26;++d)verifica(w,d);
            else if(g==1 || g==43 || g==74 || g==91 || g%10==0)verifica(w,centro(w));
        }
    }
    assert(cambi && fallimenti && esclusi && inCorso);
    cout<<finestre<<" finestre, "<<rami<<" partite, "<<esclusi<<" rami esclusi, "<<fallimenti
        <<" insuccessi, "<<inCorso<<" ordini in corso, "<<cambi<<" passaggi di governo."<<endl;
}
