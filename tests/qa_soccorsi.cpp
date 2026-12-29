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
using namespace ci;
using namespace std;
namespace fs=std::filesystem;
namespace {
fs::path dir;
int visite=0,vuote=0,negati=0,pendenti=0,falliti=0,rientri=0,ripartiti=0,fuori=0;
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
                for(int sera=1;sera<=atteso.days;++sera){
                    copia.advance();
                    if(k && sera==offerta.days){
                        esito=copia.agents[2].statusId;
                        falliti+=esito>=2;
                    }
                    for(int id:gruppo){
                        const auto &p=copia.people.at(id);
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
    assert(w.hostingOutlook(d)==atteso);
    assert(stato==w.rng && giorno==w.day && crediti==w.budget && ordini==w.pending.size() && giorni==w.history.size());
    return atteso;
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
}
