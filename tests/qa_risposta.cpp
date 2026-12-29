// CI-41C. Ogni previsione del laboratorio è confrontata con tre partite
// distinte, impartendo gli ordini e registrando le chiusure successive.
#include "sim.hpp"
#include <algorithm>
#include <array>
#include <bitset>
#include <vector>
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
// CI-44C. Conserviamo le posizioni alle chiusure, poi leggiamo ogni storia
// per persona. Il codice -1 comprende tutti i casi fuori dallo sfollamento.
using Traccia=array<int,8>;
using Registro=vector<Traccia>;
using Centri=array<DisplacementFlow,26>;
void osserva(const World &w,Registro &dati,int sera) {
    assert(w.people.size()==dati.size());
    for(size_t p=0;p<dati.size();++p){
        const auto &persona=w.people[p];
        dati[p][sera]=persona.displacedDays>0 ? persona.district : -1;
    }
}
int entrati=0,usciti=0,trasferiti=0,ripetuti=0;
Centri misura(const Registro &dati,int giorni) {
    Centri totale{};
    array<int,26> presenti{};
    for(const auto &persona:dati){
        bitset<26> visti;
        if(persona[0]>=0)++totale[persona[0]].initial;
        if(persona[giorni]>=0)++presenti[persona[giorni]];
        for(int sera=0;sera<=giorni;++sera){
            const int ora=persona[sera];
            if(ora>=0 && !visti.test(ora)){
                ++totale[ora].unique;
                visti.set(ora);
            }
            if(!sera)continue;
            const int ieri=persona[sera-1];
            if(ora==ieri)continue;
            if(ieri<0)++totale[ora].arrivals;
            else if(ora<0)++totale[ieri].returns;
            else {
                ++totale[ieri].transfersOut;
                ++totale[ora].transfersIn;
            }
        }
    }
    int isola=0,interni=0;
    for(int k=0;k<26;++k){
        const auto &v=totale[k];
        int saldo=v.initial+v.arrivals-v.returns;
        int transito=v.transfersIn-v.transfersOut;
        assert(saldo+transito==presenti[k]);
        assert(v.unique>=max(v.initial,presenti[k]) && v.unique<=v.initial+v.arrivals+v.transfersIn);
        isola+=saldo-presenti[k];interni+=transito;
    }
    assert(isola==0 && interni==0);
    return totale;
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
                assert(vietato==r && b.budget==saldo && f.flows[i]==DisplacementFlow{});
                ++esclusi;
                continue;
            }
            durata=o.days;
            assert(b.agents[agente].busy==durata && b.budget==saldo-o.cost);
            assert(b.pending.size()==mandati+1 && b.pending.back().due==g+durata);
        }
        ++rami;
        const int giorniAttesi=min(7,1000000-g);
        Registro dati(w.people.size());
        osserva(w,dati,0);
        int tensione=0,passaggi=0;
        if(stampa) cout<<"G"<<g<<" "<<w.districts[d].name<<" ramo "<<i<<" costo "<<r.cost<<" tensioni";
        while(b.day<g+giorniAttesi) {
            bool civile=b.oppositionRules;
            b.advance();
            osserva(b,dati,b.day-g);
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
        auto flussi=misura(dati,giorniAttesi);
        const auto &v=flussi[d];
        assert(f.flows[i]==v);
        assert(v.initial+v.arrivals+v.transfersIn-v.returns-v.transfersOut==r.displaced);
        entrati+=v.arrivals;usciti+=v.returns;trasferiti+=v.transfersIn;
        ripetuti+=v.initial+v.arrivals+v.transfersIn-v.unique;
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
    // Solo controllo del contatore. Una persona si trasferisce due volte
    // e inizia un secondo episodio nello stesso centro entro la finestra.
    auto prova=misura({Traccia{1,2,1,-1,1}},4);
    assert((prova[1]==DisplacementFlow{1,1,1,1,1,1}));
    assert((prova[2]==DisplacementFlow{0,0,1,0,1,1}));
    World morelos(cfg(37030));morelos.advance(38);
    assert(centro(morelos)==3 && morelos.districts[3].name=="Morelos");
    auto stato=salva(morelos,"morelos.sav");
    auto casiReali=verifica(morelos,3,true);
    assert(salva(morelos,"morelos-dopo.sav")==stato);
    for(int i=0;i<3;++i){
        int n=i==0?0:16;
        assert((casiReali.flows[i]==DisplacementFlow{8,n,0,0,0,8+n}));
        assert(casiReali.branches[i].displaced==8+n);
    }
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
    assert(cambi && fallimenti && esclusi && inCorso && entrati && usciti);
    cout<<"Centri scelti nelle finestre sovrapposte, episodi "<<entrati<<", rientri "<<usciti
        <<", trasferimenti in ingresso "<<trasferiti<<", presenze ripetute "<<ripetuti<<"."<<endl;
    cout<<finestre<<" finestre, "<<rami<<" partite, "<<esclusi<<" rami esclusi, "<<fallimenti
        <<" insuccessi, "<<inCorso<<" ordini in corso, "<<cambi<<" passaggi di governo."<<endl;
}
