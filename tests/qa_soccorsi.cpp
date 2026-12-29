// CI-46C. Ripetizione con ordini reali. Congeliamo soltanto gli indici
// delle persone all'inizio e raccogliamo ogni sera il loro stato individuale.
#include "sim.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <set>
#include <map>
using namespace ci;
using namespace std;
namespace fs=std::filesystem;
namespace {
fs::path dir;
int visite=0,vuote=0,negati=0,pendenti=0,falliti=0,rientri=0,ripartiti=0,fuori=0;
// CI-49C. Il movimento cambia episodio solo quando si passa da non
// sfollato a sfollato. Lo spostamento tra rifugi è un trasferimento.
struct Eventi {
    int rientro=0,ripartenza=0,trasferimenti=0;
};
Eventi eventi(const HostingPath &p,int giorni){
    Eventi e;
    for(int s=1;s<=giorni;++s){
        auto &a=p.days[s-1],&b=p.days[s];
        if(a.displaced && !b.displaced && !e.rientro)e.rientro=s;
        if(!a.displaced && b.displaced && !e.ripartenza)e.ripartenza=s;
        if(a.displaced && b.displaced && a.district!=b.district)++e.trasferimenti;
    }
    return e;
}
int percorsi=0,osservazioni=0,trasferimenti=0;
Config leggi(string nome="ospitalita"){
    Config c;string errore;
    assert(readConfig("scenari/"+nome+".cfg",c,errore));
    return c;
}
string salva(const World &w,string nome){
    auto f=dir/nome;
    assert(w.save(f.string()));
    ifstream in(f,ios::binary);
    return string(istreambuf_iterator<char>(in),{});
}
int ospiti(const World &w,int centro){
    int n=0;
    for(const auto &p:w.people) n+=p.district==centro && p.hostDelta<0;
    return n;
}
int primo(const World &w){
    array<int,26> n{};
    for(const auto &p:w.people)if(p.hostDelta<0)++n.at(p.district);
    return int(max_element(n.begin(),n.end())-n.begin());
}
HostingOutlook partita(const World &w,int d,ostream *csv=nullptr){
    vector<int> gruppo;
    for(int id=0;id<int(w.people.size());++id){
        const auto &p=w.people[id];
        if(p.district==d && p.displacedDays>0)gruppo.push_back(id);
    }
    HostingOutlook atteso;
    atteso.available=true;
    atteso.days=min(7,1000000-w.day);
    atteso.members=int(gruppo.size());
    ++visite;
    if(gruppo.empty())++vuote;
    for(int k=0;k<2;++k){
        auto &r=atteso.branches[k];
        int esito=-1;
        if(!gruppo.empty()){
            World copia=w;
            auto offerta=w.offer(2,3,d);
            r.available=!k || copia.order(2,3,d);
            r.cost=k?offerta.cost:0;
            if(k)assert(offerta.allowed==r.available && r.cost==9);
            if(!r.available){
                assert(!offerta.reason.empty() && w.budget==copia.budget);
                ++negati;
            }else{
                assert(copia.budget==w.budget-r.cost);
                set<int> rientrati;
                // Costruzione autonoma per identità ordinata dalle vere
                // chiusure, inclusa quella iniziale prima dell'ordine.
                map<int,HostingPath> tracce;
                auto registra=[&](int id,int giorno,const Person &p){
                    auto &traccia=tracce[id];
                    traccia.person=id;
                    auto &sera=traccia.days.at(giorno);
                    sera.need=p.need;
                    sera.district=p.district;
                    sera.displaced=p.displacedDays>0;
                    sera.hosted=p.hostDelta<0;
                    ++osservazioni;
                };
                for(int id:gruppo)registra(id,0,w.people.at(id));
                for(int sera=1;sera<=atteso.days;++sera){
                    copia.advance();
                    if(k && sera==offerta.days){
                        esito=copia.agents[2].statusId;
                        falliti+=esito>=2;
                    }
                    for(int id:gruppo){
                        const auto &p=copia.people.at(id);
                        registra(id,sera,p);
                        r.needSum+=p.need;
                        r.highNeedDays+=p.need>68;
                        r.hostedDays+=p.hostDelta<0;
                        if(!p.displacedDays)rientrati.insert(id);
                        fuori+=p.district!=d;
                        if(sera==atteso.days && p.displacedDays){
                            ++r.finalDisplaced;
                            ripartiti+=rientrati.count(id);
                        }
                    }
                }
                for(const auto &[id,traccia]:tracce){
                    auto e=eventi(traccia,atteso.days);
                    assert(bool(e.rientro)==bool(rientrati.count(id)));
                    if(e.ripartenza)assert(e.rientro>0 && e.ripartenza>e.rientro);
                    trasferimenti+=e.trasferimenti;
                    ++percorsi;r.paths.push_back(traccia);
                }
                r.returned=int(rientrati.size());rientri+=r.returned;
                assert(r.returned+r.finalDisplaced>=atteso.members);
                if(k && offerta.days>atteso.days){
                    assert(copia.agents[2].busy==offerta.days-atteso.days);
                    ++pendenti;
                }
            }
        }
        if(csv)*csv<<w.config.seed<<','<<w.day<<','<<d<<','<<w.districts[d].name<<','<<ospiti(w,d)
            <<','<<atteso.members<<','<<atteso.days<<','<<atteso.members*atteso.days<<','<<k<<','<<r.available
            <<','<<r.cost<<','<<r.needSum<<','<<r.highNeedDays<<','<<r.hostedDays<<','<<r.returned
            <<','<<r.finalDisplaced<<','<<esito<<endl;
    }
    auto stato=w.rng;
    int giorno=w.day,crediti=w.budget;
    auto ordini=w.pending.size(),giorni=w.history.size();
    const auto osservato=w.hostingOutlook(d);
    assert(osservato==atteso);
    for(const auto &b:osservato.branches){
        if(!b.available){assert(b.paths.empty());continue;}
        assert(b.paths.size()==gruppo.size());
        for(size_t n=0;n<gruppo.size();++n){
            const auto &p=b.paths[n];
            assert(p.person==gruppo[n] && p.days[0].district==d && p.days[0].displaced);
            for(int j=atteso.days+1;j<8;++j)assert(p.days[j]==HostingDay{});
        }
    }
    assert(stato==w.rng && giorno==w.day && crediti==w.budget && ordini==w.pending.size() && giorni==w.history.size());
    return atteso;
}
void percorsiNoti(){
    // Traccia artificiale separata per verificare la classificazione in
    // assenza di eventuali spostamenti fra rifugi nelle partite giocate.
    HostingPath esempio{};
    esempio.days[0]={9,71,true,true};esempio.days[1]={3,66,true,false};
    esempio.days[2]={6,62,false,false};esempio.days[3]={6,61,true,false};
    auto sintesi=eventi(esempio,3);
    assert(sintesi.trasferimenti==1 && sintesi.rientro==2 && sintesi.ripartenza==3);
    for(unsigned seme:{38007,38019}){
        auto c=leggi();c.seed=seme;
        World w(c);w.advance(30);
        const int d=primo(w);
        assert(d==(seme==38007?9:1));
        auto stato=salva(w,"gruppo.sav");
        auto x=partita(w,d);
        assert(salva(w,"intatto.sav")==stato);
        World y;y.setEnglish(true);
        assert(y.load((dir/"gruppo.sav").string()) && partita(y,d)==x);
        for(int k=0;k<2;++k){
            const auto &b=x.branches[k];
            assert(b.available && x.members==(seme==38007?17:18));
            set<int> tornati;
            for(const auto &p:b.paths){
                auto e=eventi(p,x.days);
                if(e.rientro)tornati.insert(p.person);
                if(seme==38007 && p.person==434){
                    assert(e.rientro==3 && e.ripartenza==5 && !e.trasferimenti);
                    assert(p.days[3].district==8 && p.days[5].district==(k?24:0));
                    assert(p.days[7].displaced && p.days[7].district==(k?24:0));
                }else assert(!e.ripartenza);
                if(seme==38019 && e.rientro)assert(e.rientro==7 && p.days[7].district==13);
            }
            if(seme==38007)assert((tornati==set<int>{434,447,449}));
            else if(!k)assert((tornati==set<int>{690,708,718}));
            else assert(tornati.empty());
        }
    }
}
void estremi(){
    for(string nome:{"sao","nuclei","turni"})
        assert(World(leggi(nome)).hostingOutlook(0)==HostingOutlook{});
    World w(leggi());
    assert(partita(w,0).members==0);
    w.advance(30);
    assert(primo(w)==0 && ospiti(w,0)==15);
    for(int d:{-1,26})assert(w.hostingOutlook(d)==HostingOutlook{});
    for(int g:{0,1000000,1000001}){
        auto x=w;x.day=g;
        assert(x.hostingOutlook(0)==HostingOutlook{});
    }
    for(int n=1;n<=7;++n){
        auto x=w;x.day=1000000-n;
        assert(partita(x,0).days==n);
    }
    for(int soldi:{0,8,9}){
        auto x=w;x.budget=soldi;
        assert(partita(x,0).branches[1].available==(soldi==9));
    }
    for(int agente:{2,5}){
        auto x=w;assert(x.order(agente,3,agente==2?1:0));
        assert(!partita(x,0).branches[1].available);
    }
    for(bool en:{false,true}){
        auto x=w;x.setEnglish(en);
        assert(x.order(1,2,0));
        x.advance(x.agents[1].busy-1);
        assert(x.agents[1].busy==1);
        string stato=salva(x,"attesa.sav");
        auto previsione=partita(x,0);
        assert(stato.starts_with("SAO_11 ") && stato==salva(x,"visita.sav"));
        World y;y.setEnglish(!en);
        assert(y.load((dir/"attesa.sav").string()) && y.english!=en);
        assert(partita(y,0)==previsione);
        x.advance(7);y.advance(7);y.setEnglish(en);
        assert(salva(x,"diretta.sav")==salva(y,"ripresa.sav"));
    }
}
}
int main(int argc,char **argv){
    if(argc!=2)return 2;
    dir=argv[1];fs::create_directories(dir);
    ofstream csv(dir/"soccorsi.csv");
    csv<<"seme,giorno,centro,nome,ospiti,gruppo,giorni,denominatore,ramo,disponibile,costo,bisogno_somma,giornate_oltre68,giornate_ospiti,rientrati,sfollati_finali,stato_agente\n";
    estremi();
    for(unsigned seme=1994;seme<=2001;++seme){
        auto c=leggi();c.seed=seme;
        World w(c);w.setEnglish(seme%2);
        for(int g:{1,8,16,31,45,61,75,91}){
            w.advance(g-w.day);
            int scelto=primo(w);
            if(g==31){
                for(int d=0;d<26;++d)partita(w,d,d==scelto?&csv:nullptr);
            }else partita(w,scelto);
        }
    }
    csv.close();assert(csv);
    assert(vuote && negati && pendenti && falliti && rientri && fuori);
    cout<<visite<<" confronti, "<<vuote<<" gruppi vuoti, "<<negati<<" soccorsi negati, "
        <<pendenti<<" ancora in corso, "<<falliti<<" falliti. "<<rientri<<" rientrati per ramo, "
        <<ripartiti<<" sfollati di nuovo alla fine, "<<fuori<<" giornate fuori centro."<<endl;
    percorsiNoti();
    cout<<percorsi<<" percorsi, "<<osservazioni<<" osservazioni incluse le riprese, "
        <<trasferimenti<<" trasferimenti osservati. Casi 38007 e 38019 verificati."<<endl;
}
