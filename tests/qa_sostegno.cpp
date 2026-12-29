// CI-52C. Partite effettive e verifica dalle coppie ospitanti.
// Gli otto totali sono riferiti alle sole chiusure successive alla scelta.
#include "sim.hpp"
#include <algorithm>
#include <array>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <set>
#include <stdexcept>
using namespace std;
using namespace ci;
namespace fs=std::filesystem;
namespace {
void controlla(bool condizione) {
    if(!condizione) throw runtime_error("Sostegno, controllo della traiettoria fallito");
}
ofstream file(const fs::path &nome,const char *intestazione){
    ofstream out(nome,ios::binary);
    out.exceptions(ios::badbit|ios::failbit);
    out<<intestazione<<'\n';
    return out;
}
void isola(const World &w,ostream &out){
    auto sfollati=count_if(w.people.begin(),w.people.end(),[](auto &p){return p.displacedDays>0;});
    const auto &s=w.history.back();
    controlla(s.day==w.day && s.displaced==sfollati && s.trust==w.trust && s.transitions==w.transitions);
    out<<w.config.seed<<','<<w.day<<','<<sfollati<<','<<w.trust<<','<<w.transitions<<'\n';
}
set<int> presenti(const World &w,int centro){
    set<int> ids;
    for(int i=0;i<int(w.people.size());++i){
        const auto &p=w.people[i];
        if(p.district==centro && p.displacedDays>0)ids.insert(i);
    }
    return ids;
}
struct Dati {
    array<int,8> somme{};
    int nuovi=0,fuori=0;
    void sera(const World &w,int centro,const set<int> &iniziali){
        const auto ora=presenti(w,centro);
        set<int> nuclei,ospitali;
        for(int i:ora){
            const auto &p=w.people[i];
            nuovi+=!iniziali.contains(i);
            ++somme[5];somme[7]+=p.need;
            if(p.hostPartner<0){
                controlla(!p.hostDays && !p.hostDelta);
                ++somme[6];
            }else{
                const auto &h=w.people.at(p.hostPartner);
                controlla(h.hostPartner==i && h.district==centro && h.home==centro && !h.displacedDays);
                controlla(h.hostDays==p.hostDays && p.hostDays>0 && h.hostDelta==2 && p.hostDelta==-2);
                controlla(ospitali.insert(h.household).second);
            }
        }
        for(int i:iniziali)fuori+=!ora.contains(i);
        for(const auto &p:w.people)
            if(p.home==centro && p.household>=0)nuclei.insert(p.household);
        for(int id:nuclei){
            const auto &h=w.people.at(id);
            controlla(h.home==centro && h.household==id && (h.hostChoice==1)==ospitali.contains(id));
            ++somme[0];somme[1]+=h.hostLoad;
            somme[3]+=h.hostChoice==2;somme[4]+=h.hostChoice==3;
        }
        somme[2]+=int(ospitali.size());
        controlla(somme[2]+somme[6]==somme[5]);
    }
};
}
int main(int argc,char **argv){
    if(argc!=2)return 2;
    fs::path cartella=argv[1];fs::create_directories(cartella);
    auto csv=file(cartella/"sostegno.csv","seme,centro,blocchi_31,ramo,disponibile,costo,nuclei,carico,attivi,blocchi,liberi,sfollati,scoperti,bisogno");
    auto nazionale=file(cartella/"isola.csv","seme,giorno,sfollati,fiducia,transizioni");
    auto dettagli=file(cartella/"esiti.csv","seme,centro,massimi,sfollati_31,disponibile,costo,rischio,scadenza,stato,nuovi_0,fuori_0,nuovi_1,fuori_1");
    Config c;string errore;
    controlla(readConfig("scenari/carico.cfg",c,errore) && c.hostLoad);
    for(c.seed=39001;c.seed<=39032;++c.seed){
        World partenza(c);partenza.advance(30);
        controlla(partenza.day==31);
        isola(partenza,nazionale);
        array<int,26> blocchi{};
        for(int i=0;i<int(partenza.people.size());++i){
            auto &p=partenza.people[i];
            if(p.household==i && p.hostChoice==2)++blocchi.at(p.home);
        }
        auto maximo=max_element(blocchi.begin(),blocchi.end());
        int d=int(maximo-blocchi.begin());
        const auto iniziali=presenti(partenza,d);
        auto offerta=partenza.offer(2,3,d);
        Dati dati[2];int stato=-1;
        for(int k=0;k<2;++k){
            World w=partenza;
            bool ammesso=!k || w.order(2,3,d);
            controlla(!k || ammesso==offerta.allowed);
            csv<<c.seed<<','<<d<<','<<*maximo<<','<<k<<','<<int(ammesso);
            if(!ammesso){
                csv<<",-1,-1,-1,-1,-1,-1,-1,-1,-1\n";continue;
            }
            int costo=partenza.budget-w.budget;
            controlla(costo==(k?offerta.cost:0));
            csv<<','<<costo;
            for(int sera=1;sera<=7;++sera){
                w.advance();
                controlla(w.day==31+sera);
                dati[k].sera(w,d,iniziali);
                if(k && sera<=offerta.days){
                    const auto &a=w.agents.at(2);
                    stato=a.statusId;
                    if(sera==offerta.days)controlla(a.action==-1 && stato!=1 && a.district==d);
                    else controlla(a.action==3 && stato==1 && a.busy==offerta.days-sera);
                }
            }
            if(!k)isola(w,nazionale);
            for(int x:dati[k].somme)csv<<','<<x;
            csv<<'\n';
        }
        dettagli<<c.seed<<','<<d<<','<<count(blocchi.begin(),blocchi.end(),*maximo)<<','<<iniziali.size()
            <<','<<int(offerta.allowed)<<','<<(offerta.allowed?offerta.cost:-1)<<','<<offerta.risk<<','
            <<(offerta.allowed?31+offerta.days:-1)<<','<<stato<<','<<dati[0].nuovi<<','<<dati[0].fuori
            <<','<<(offerta.allowed?dati[1].nuovi:-1)<<','<<(offerta.allowed?dati[1].fuori:-1)<<'\n';
    }
    csv.close();nazionale.close();dettagli.close();
    cout<<"Sostegno, traiettorie e partner verificati per 32 semi."<<endl;
}
