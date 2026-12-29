// CI-42C. Replica indipendente sulle traiettorie del gioco. Le tre copie
// ricevono davvero gli ordini. La data T non entra nella somma settimanale.
#include "sim.hpp"
#include <algorithm>
#include <array>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <numeric>
#include <stdexcept>
#include <string>

namespace fs=std::filesystem;
using namespace std;
namespace {
void controlla(bool condizione,const char *errore) {
    if(!condizione) throw runtime_error(errore);
}
void mancante(ostream &out) {
    out<<"0,-1,-1,-1,-1,-1,-1\n";
}
void partita(const ci::World &inizio,int centro,int ramo,ostream &out) {
    ci::World w=inizio;
    const int agente=ramo==1?0:2;
    const int azione=ramo==1?5:3;
    int scadenza=0;
    if(ramo) {
        const auto preventivo=w.offer(agente,azione,centro);
        if(!preventivo.allowed) {
            mancante(out);
            return;
        }
        controlla(w.order(agente,azione,centro),"Ordine ammesso ma non assegnato");
        controlla(w.budget==inizio.budget-preventivo.cost,"Addebito incoerente");
        scadenza=w.day+preventivo.days;
    }
    const int costo=inizio.budget-w.budget;
    int cambi=0;
    array<int,7> giorni{};
    int esito=-1;
    for(int k=0;k<7;++k) {
        const auto prima=w.oppositionRules;
        w.advance();
        controlla(w.day==inizio.day+k+1,"Data non consecutiva");
        cambi+=prima!=w.oppositionRules;
        giorni[k]=w.districts.at(centro).tension;
        controlla(giorni[k]>=0 && giorni[k]<=100,"Tensione fuori intervallo");
        // Registrazione diagnostica, senza esclusioni o nuovi tentativi.
        // Il segno della variazione di tensione non indica l'esito.
        if(w.day==scadenza) {
            controlla(w.agents[agente].action==-1,"Ordine ancora attivo dopo la scadenza");
            esito=w.agents[agente].statusId;
        }
    }
    const int somma=accumulate(giorni.begin(),giorni.end(),0);
    const int sfollati=count_if(w.people.begin(),w.people.end(),[&](const auto &p){
        return p.district==centro && p.displacedDays>0;
    });
    const auto &d=w.districts.at(centro);
    controlla(w.transitions-inizio.transitions==cambi && d.displaced==sfollati,
              "Conteggi locali o nazionali incoerenti");
    out<<"1,"<<costo<<','<<somma<<','<<d.services<<','<<sfollati<<','<<w.trust<<','<<cambi<<'\n';
    cout<<"Serie "<<w.config.seed<<" "<<ramo<<" "<<esito;
    for(int t:giorni)cout<<" "<<t;
    cout<<'\n';
}
void misura(unsigned seme,ostream &out) {
    ci::Config c;string errore;
    controlla(ci::readConfig("scenari/turni.cfg",c,errore),"Lettura di turni.cfg fallita");
    c.seed=seme;
    ci::World w(c);
    controlla(w.day==1 && w.districts.size()==26 && w.config.shifts,"Scenario inatteso");
    const auto governo=w.oppositionRules;
    while(w.day<121 && w.oppositionRules==governo) w.advance();
    if(w.oppositionRules==governo) {
        for(int ramo=0;ramo<3;++ramo) {
            out<<seme<<",-1,-1,-1,"<<ramo<<',';
            mancante(out);
        }
        return;
    }
    // max_element restituisce la prima posizione tra i valori massimi.
    const auto massimo=max_element(w.districts.begin(),w.districts.end(),
        [](const auto &a,const auto &b){return a.tension<b.tension;});
    const int centro=int(massimo-w.districts.begin());
    controlla(w.transitions==1 && w.pending.empty(),"Il cambio osservato non è il primo");
    for(int ramo=0;ramo<3;++ramo) {
        out<<seme<<','<<w.day<<','<<centro<<','<<massimo->tension<<','<<ramo<<',';
        partita(w,centro,ramo,out);
    }
}
}
int main(int argc,char **argv) try {
    if(argc!=2) return 2;
    const fs::path dir=argv[1];
    fs::create_directories(dir);
    ofstream out(dir/"risposta.csv",ios::binary);
    out.exceptions(ios::badbit|ios::failbit);
    out<<"seme,giorno,centro,tensione_iniziale,ramo,disponibile,costo,tensione_somma,"
         "servizi,sfollati,fiducia,cambi\n";
    for(unsigned seme=37001;seme<=37032;++seme) misura(seme,out);
    out.close();
    cout<<"Mediazione, 32 semi e 96 alternative registrate.\n";
} catch(const exception &e) {
    cerr<<e.what()<<'\n';
    return 1;
}
