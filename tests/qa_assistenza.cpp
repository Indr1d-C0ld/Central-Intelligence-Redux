// CI-37C. Ricostruzione delle esposizioni e dei contributi dai singoli
// abitanti presenti, alla chiusura di ognuna delle novanta giornate.
#include "sim.hpp"
#include <algorithm>
#include <array>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <numeric>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;
namespace fs = std::filesystem;
namespace {
void controlla(bool condizione,const char *messaggio) {
    if(!condizione) throw runtime_error(messaggio);
}
vector<string> parametri(const string &nome) {
    ifstream in("scenari/"+nome+".cfg");
    controlla(bool(in),"Impossibile leggere lo scenario");
    vector<string> righe;
    for(string r;getline(in,r);) {
        if(!r.empty() && r.back()=='\r') r.pop_back();
        if(!r.empty() && r.front()!='#') righe.push_back(r);
    }
    return righe;
}
struct Misura {
    int chiusure=0,locali45=0,locali40=0;
    int sfollati=0,sotto45=0,sotto40=0,altri45=0;
    int turni=0,costo=0,beneficio=0,g90=0,g91=0;
};
void osserva(const string &nome,unsigned seme,ostream &csv) {
    ci::Config c;string errore;
    controlla(ci::readConfig("scenari/"+nome+".cfg",c,errore),"Configurazione non valida");
    controlla(c.shifts==(nome=="turni") && c.contacts && c.provenance && c.sandbox,"Variante inattesa");
    c.seed=seme;
    ci::World w(c);
    controlla(w.day==1 && w.districts.size()==26,"Stato iniziale inatteso");
    Misura m;
    vector<int> carico(w.people.size()),ultimo(w.people.size());
    for(int giorno=2;giorno<=91;++giorno) {
        w.advance();
        controlla(w.day==giorno && w.people.size()==carico.size(),"Discontinuità nella serie");
        array<int,26> attivi{},turnisti{},presenze{},rifugiati{};
        array<bool,26> occupato{};
        int oggi=0;
        for(size_t id=0;id<w.people.size();++id) {
            const auto &p=w.people[id];
            int sede=p.district;
            const auto &d=w.districts.at(sede);
            ++presenze[sede];
            if(p.displacedDays>0) {
                ++oggi;
                ++rifugiati[sede];
                m.sotto45+=d.services<45;
                m.sotto40+=d.services<40;
            } else if(d.services<45) ++m.altri45;
            const bool attivo=(p.roleId==13 || p.roleId==17) && !p.displacedDays &&
                              p.activityId!=0 && p.activityId!=8;
            attivi[sede]+=attivo;
            if(p.shiftFrom!=-1) {
                const int origine=p.shiftFrom;
                controlla(c.shifts && origine>=0 && origine<26 && origine!=sede && origine==p.work &&
                          attivo && !p.unit && p.activityId==4,"Trasferimento non valido");
                controlla(find(d.links.begin(),d.links.end(),origine)!=d.links.end(),"Sedi non collegate");
                controlla(!occupato[origine] && !occupato[sede],"Centro impegnato due volte");
                occupato[origine]=occupato[sede]=true;
                controlla(!ultimo[id] || giorno-ultimo[id]>=3,"Intervallo fra turni insufficiente");
                ultimo[id]=giorno;
                ++carico[id];++m.turni;
                --turnisti[origine];++turnisti[sede];
            }
            controlla(ultimo[id]==p.shiftDay && carico[id]==p.shiftCount,"Memoria del lavoratore discordante");
        }
        m.sfollati+=oggi;
        if(giorno==90) m.g90=oggi;
        if(giorno==91) m.g91=oggi;
        int prima=0,dopo=0;
        for(int j=0;j<26;++j) {
            const auto &d=w.districts[j];
            controlla(presenze[j]==d.population && rifugiati[j]==d.displaced,"Presenze incoerenti");
            ++m.chiusure;
            m.locali45+=d.services<45;
            m.locali40+=d.services<40;
            // Ogni sede è coinvolta al più una volta. Si annulla il saldo
            // per ricostruire il numero di addetti prima del trasferimento.
            int iniziali=attivi[j]-turnisti[j];
            prima+=iniziali;dopo+=attivi[j];
            controlla(iniziali>=0 && (!turnisti[j] || (turnisti[j]>0 ? iniziali<4 : iniziali>=3)),
                      "Disponibilità sanitaria incompatibile con il turno");
            int differenza=min(4,attivi[j])-min(4,iniziali);
            m.costo+=differenza<0;
            m.beneficio+=differenza>0;
        }
        controlla(prima==dopo,"Personale duplicato o perso");
    }
    vector<size_t> ordine(carico.size());
    iota(ordine.begin(),ordine.end(),0);
    stable_sort(ordine.begin(),ordine.end(),[&](size_t a,size_t b){return carico[a]>carico[b];});
    int distinti=count_if(carico.begin(),carico.end(),[](int n){return n>0;});
    int dieci=0;
    for(int i=0;i<min(10,distinti);++i) dieci+=carico[ordine[i]];
    controlla(m.chiusure==2340 && m.costo<=m.turni && m.beneficio==m.turni &&
              accumulate(carico.begin(),carico.end(),0)==m.turni,"Bilancio finale incoerente");
    csv<<seme<<','<<nome<<','<<m.chiusure<<','<<m.locali45<<','<<m.locali40<<','
       <<m.sfollati<<','<<m.sotto45<<','<<m.sotto40<<','<<m.altri45<<','<<m.turni<<','
       <<m.costo<<','<<m.beneficio<<','<<distinti<<','<<m.turni-distinti<<','
       <<(distinti?carico[ordine[0]]:0)<<','<<dieci<<','<<m.g90<<','<<m.g91<<'\n';
}
}
int main(int argc,char **argv) try {
    if(argc!=2) return 2;
    auto base=parametri("provenienza"),variante=parametri("turni");
    base.push_back("shifts=1");
    sort(base.begin(),base.end());
    sort(variante.begin(),variante.end());
    controlla(base==variante,"Oltre ai turni differiscono altri parametri");
    fs::path dir=argv[1];
    fs::create_directories(dir);
    ofstream csv(dir/"assistenza.csv",ios::binary);
    csv.exceptions(ios::badbit|ios::failbit);
    csv<<"seme,scenario,giornate_centri,centri_sotto45,centri_sotto40,giornate_sfollati,"
         "sfollati_sotto45,sfollati_sotto40,altri_sotto45,turni,costo,beneficio,lavoratori,"
         "ripetuti,massimo,primi10,sfollati90,sfollati91\n";
    for(unsigned seme=36001;seme<=36032;++seme) {
        osserva("provenienza",seme,csv);
        osserva("turni",seme,csv);
    }
    csv.close();
    cout<<"Assistenza, 32 coppie, 64 mondi e 149.760 giornate di distretto verificate.\n";
} catch(const exception &e) {
    cerr<<e.what()<<'\n';
    return 1;
}
