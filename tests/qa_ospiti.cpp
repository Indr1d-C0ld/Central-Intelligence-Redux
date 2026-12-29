// CI-47C. Replica sulle partite giocate. Il gruppo è congelato prima
// di impartire ordini e non viene ridefinito al cambio di distretto.
#include "sim.hpp"
#include <algorithm>
#include <array>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <set>
#include <stdexcept>
using namespace ci;
using namespace std;
namespace fs=std::filesystem;
namespace {
void controlla(bool ok,const char *motivo){
    if(!ok)throw runtime_error(motivo);
}
struct Registri {
    ofstream serie,isola,esiti;
    explicit Registri(const fs::path &dir)
        :serie(dir/"soccorsi.csv",ios::binary),isola(dir/"isola.csv",ios::binary),esiti(dir/"esiti.csv",ios::binary) {
        serie<<"seme,centro,ospiti,membri,giorni,ramo,disponibile,costo,bisogno_somma,oltre_68,ospitalita,rientrati,sfollati_finali\n";
        isola<<"seme,giorno,sfollati,fiducia,transizioni\n";
        esiti<<"seme,ramo,centro,scadenza,rischio,stato_agente,addebito,sfollati_centro_38,gruppo_sfollato_qui,gruppo_sfollato_altrove,estranei_sfollati_qui,rientri_totali,rientri_ripetuti,ripartiti_finali,giornate_fuori_centro\n";
    }
    void nazionale(const World &w){
        int n=0;
        for(const auto &p:w.people)n+=p.displacedDays>0;
        controlla(w.stats().displaced==n,"Totale isola incoerente");
        isola<<w.config.seed<<','<<w.day<<','<<n<<','<<w.trust<<','<<w.transitions<<'\n';
    }
    void chiudi(){
        serie.close();isola.close();esiti.close();
        controlla(serie && isola && esiti,"Errore di scrittura");
    }
};
void partita(const World &inizio,Registri &file,int d,int ospiti,const set<int> &gruppo,int ramo){
    World w=inizio;
    const auto seme=w.config.seed;
    file.serie<<seme<<','<<d<<','<<ospiti<<','<<gruppo.size()<<",7,"<<ramo<<',';
    file.esiti<<seme<<','<<ramo<<','<<d;
    const auto offerta=w.offer(2,3,d);
    int scadenza=-1,rischio=-1,stato=-1;
    const bool disponibile=!gruppo.empty() && (!ramo || offerta.allowed);
    if(disponibile && ramo){
        controlla(w.order(2,3,d),"Ordine ammesso ma respinto");
        scadenza=31+offerta.days;
        rischio=offerta.risk;
        stato=1;
        controlla(w.pending.size()==1 && w.pending[0].due==scadenza && w.pending[0].strength==rischio,
                  "Missione diversa dal preventivo");
    }
    int costo=inizio.budget-w.budget;
    controlla(costo==(disponibile && ramo ? offerta.cost:0),"Addebito incoerente");
    int somma=0,oltre=0,ospitati=0,fuori=0,rientri=0;
    set<int> rientrati,ancora=gruppo;
    for(int giorno=32;giorno<=38;++giorno){
        w.advance();
        controlla(w.day==giorno,"Chiusura mancante");
        if(giorno==scadenza){
            const auto &a=w.agents[2];
            stato=a.statusId;
            controlla(a.action==-1 && (stato==0 || (stato>=2 && stato<=4)),"Esito inatteso alla scadenza");
        }
        for(int id:gruppo){
            const auto &p=w.people.at(id);
            somma+=p.need;
            oltre+=p.need>68;
            ospitati+=p.hostDelta<0;
            fuori+=p.district!=d;
            if(p.displacedDays>0)ancora.insert(id);
            else if(ancora.erase(id)){
                ++rientri;
                rientrati.insert(id);
            }
        }
    }
    if(!ramo)file.nazionale(w);
    if(!disponibile){
        file.serie<<"0,-1,-1,-1,-1,-1,-1\n";
        for(int i=0;i<12;++i)file.esiti<<",-1";
        file.esiti<<'\n';
        return;
    }
    int qui=0,altri=0,ripartiti=0;
    for(int i=0;i<int(w.people.size());++i){
        const auto &p=w.people[i];
        if(p.district==d && p.displacedDays>0)
            ++(gruppo.count(i)?qui:altri);
    }
    for(int id:ancora)ripartiti+=rientrati.count(id);
    int altrove=int(ancora.size())-qui;
    controlla(w.districts[d].displaced==qui+altri && altrove>=0,"Composizione locale incoerente");
    controlla(ancora.size()+rientrati.size()==gruppo.size()+ripartiti,"Rientri incoerenti");
    file.serie<<"1,"<<costo<<','<<somma<<','<<oltre<<','<<ospitati<<','<<rientrati.size()<<','<<ancora.size()<<'\n';
    file.esiti<<','<<scadenza<<','<<rischio<<','<<stato<<','<<costo<<','<<qui+altri<<','<<qui<<','<<altrove
              <<','<<altri<<','<<rientri<<','<<rientri-int(rientrati.size())<<','<<ripartiti<<','<<fuori<<'\n';
}
}
int main(int argc,char **argv){
    if(argc!=2)return 2;
    try{
        Config cfg;string errore;
        if(!readConfig("scenari/ospitalita.cfg",cfg,errore))throw runtime_error(errore);
        controlla(cfg.hosting,"Ospitalità richiesta");
        fs::create_directories(argv[1]);
        Registri file(argv[1]);
        for(unsigned seme=38001;seme<=38032;++seme){
            cfg.seed=seme;
            World w(cfg);
            w.advance(30);
            controlla(w.day==31 && w.pending.empty(),"Stato iniziale inatteso");
            file.nazionale(w);
            array<int,26> ospiti{};
            for(const auto &p:w.people)if(p.hostDelta<0)++ospiti.at(p.district);
            auto it=max_element(ospiti.begin(),ospiti.end());
            int d=*it?int(it-ospiti.begin()):-1;
            set<int> gruppo;
            for(int i=0;i<int(w.people.size());++i)
                if(w.people[i].district==d && w.people[i].displacedDays>0)gruppo.insert(i);
            for(int ramo:{0,1})partita(w,file,d,*it,gruppo,ramo);
        }
        file.chiudi();
    }catch(const exception &e){cerr<<e.what()<<'\n';return 1;}
}
