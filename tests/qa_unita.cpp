// CI-19C. Misure per singola persona, senza consultare le previsioni.
#include "sim.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <iomanip>
#include <map>
#include <set>
#include <vector>

using namespace ci;
using namespace std;
namespace {
const string base="qa/prove/ci19c/";
Config scenario(string nome) {
    Config c;
    string err;
    assert(readConfig("scenari/"+nome+".cfg",c,err));
    return c;
}
struct Misura {
    int persone=0, giorni=0, trasferimenti=0, inversioni=0, massimo=0, carenze=0;
};
void misure(string variante,string file,ofstream &serie) {
    ofstream csv("qa/esiti/"+file+".csv");
    csv<<"seme,ruolo,persone,giorni_persona,trasferimenti,inversioni,massimo_presenze,giorni_persona_servizi_sotto_40\n";
    for(unsigned seme=1994;seme<=2001;++seme) {
        auto c=scenario(variante);
        assert(c.coordination==(variante=="presidi"));
        int sfollati=0, servizi=0, polizia=0, guarnigioni=0, concentrazione=0;
        c.seed=seme;
        World w(c);
        map<int,Misura> tot;
        map<int,int> ieri,prima;
        for(int i=0;i<int(w.people.size());++i) {
            const auto &p=w.people[i];
            if(p.unit || p.roleId==3) {
                ++tot[p.roleId].persone;
                ieri[i]=p.district;
            }
        }
        assert(tot.size()==4);
        for(int g=2;g<=91;++g) {
            w.advance();
            assert(w.day==g);
            map<pair<int,int>,int> presenti;
            map<int,int> oggi;
            for(auto [i,da]:ieri) {
                const auto &p=w.people.at(i);
                const int a=oggi[i]=p.district;
                assert(p.previous==da);
                auto &r=tot.at(p.roleId);
                ++r.giorni;
                r.trasferimenti+=a!=da;
                // Due passaggi osservati. Non si presume alcun movimento anteriore a G2.
                r.inversioni+=g>=3 && a!=da && a==prima.at(i);
                r.massimo=max(r.massimo,++presenti[{p.roleId,a}]);
                r.carenze+=w.districts.at(a).services<40;
            }
            // La stessa giornata conta una volta nel totale anche se entrambi i ruoli superano la soglia.
            bool a=false,b=false;
            for(auto [chiave,n]:presenti) {
                int ruolo=chiave.first;
                if(2*n<tot.at(ruolo).persone) continue;
                a|=ruolo==8;
                b|=ruolo==9;
            }
            polizia+=a;
            guarnigioni+=b;
            concentrazione+=a||b;
            int somma=0;
            for(auto &d:w.districts) somma+=d.services;
            servizi+=somma/26;
            sfollati+=count_if(w.people.begin(),w.people.end(),[](auto &p){return p.displacedDays>0;});
            prima=ieri;
            ieri=oggi;
        }
        assert(sfollati==displacement(w,1).personDays);
        serie<<seme<<','<<variante<<",90,"<<sfollati<<','<<servizi<<','<<fixed<<setprecision(6)<<servizi/90.0
             <<','<<polizia<<','<<guarnigioni<<','<<concentrazione<<'\n';
        for(int ruolo:{3,8,9,10}) {
            const auto &r=tot.at(ruolo);
            assert(r.giorni==90*r.persone && r.inversioni<=r.trasferimenti && r.massimo<=r.persone);
            csv<<seme<<','<<ruolo<<','<<r.persone<<','<<r.giorni<<','<<r.trasferimenti<<','
               <<r.inversioni<<','<<r.massimo<<','<<r.carenze<<'\n';
        }
    }
    csv.close();
    assert(csv);
}
string archivio(const World &w,string nome) {
    auto path=base+nome;
    assert(w.save(path));
    ifstream f(path,ios::binary);
    string bytes(istreambuf_iterator<char>(f),{});
    assert(bytes.starts_with(w.config.households?"SAO_6 ":w.config.contacts?"SAO_5 ":"SAO_3 "));
    return bytes;
}
int dado(unsigned seme,unsigned giorno,unsigned id) {
    uint32_t v=seme+giorno*2654435761u+3266489917u*id+668265263u*33u;
    v=(v^(v>>16))*0x7feb352du;
    v=(v^(v>>15))*0x846ca68bu;
    return (v^(v>>16))%100;
}
int contati=0;
bool progressivo=false, diretto=false, missione=false;
set<int> motivi, ruoli;
void verifica(const World &w,int id,const World &domani,bool ordine=false) {
    auto f=w.forecastUnit(id);
    const auto &p=w.people.at(id), &q=domani.people.at(id);
    assert(!f.coordinated && f.peers.empty() && f.backtrack.empty() && f.emergency.empty());
    assert(f.available && f.day==w.day+1 && f.origin==p.district && f.drive==p.drive);
    assert(f.roll==dado(w.config.seed,w.day+1,id));
    auto v=w.districts[p.district].links;
    v.insert(v.begin(),p.district);
    assert(v==f.places && f.scores.size()==v.size());
    size_t scelto=0;
    for(size_t j=0;j<v.size();++j) {
        const auto &d=w.districts[v[j]];
        int valore=p.roleId==10 ? d.support+d.supply/2+4*d.aid-5*d.curfew-d.guard :
            d.tension+2*d.strike+15*bool(d.curfew)+d.damage/3-4*d.guard;
        if(v[j]==p.home || v[j]==p.work) valore+=q.influence/2;
        // L'ordine radio aumenta la tensione di sei, anche se fallisce.
        if(ordine && v[j]==0 && p.roleId!=10) {
            valore+=min(6,100-d.tension);
            missione=true;
        }
        assert(valore==f.scores[j]);
        if(valore-f.scores[scelto]>=6) scelto=j;
    }
    assert(v[scelto]==f.preferred);
    const int motivo=f.roll<p.drive?0:f.roll>90?1:2;
    const int destinazione=motivo==0?v[scelto]:motivo==1?p.home:p.district;
    assert(motivo==f.reason && destinazione==q.district && f.destination==destinazione);
    if(!progressivo && motivo==0 && f.scores[scelto]<*max_element(f.scores.begin(),f.scores.end())) {
        cout<<"Progressivo G"<<f.day<<" id "<<id<<" candidati";
        for(size_t k=0;k<v.size();++k) cout<<" "<<v[k]<<"="<<f.scores[k];
        cout<<" preferenza "<<f.preferred<<"\n";
        progressivo=true;
    }
    if(!diretto && motivo==1 && find(v.begin(),v.end(),p.home)==v.end()) {
        cout<<"Rientro diretto G"<<f.day<<" id "<<id<<" da "<<p.district<<" a "<<p.home<<"\n";
        diretto=true;
    }
    if(w.day==1 && w.config.households==2 && !ordine && id==9) {
        assert(p.name=="Juan Ferro" && p.district==0 && f.roll==64 && f.drive==93);
        assert(f.scores==vector<int>({46,40,42,55}) && w.districts[f.destination].name=="Ometepe");
    }
    ++contati;
    ruoli.insert(p.roleId);
    motivi.insert(motivo);
}
void prove() {
    World campagna;
    assert(!campagna.forecastUnit(9).available);
    for(string nome:{"crisi","legami","nuclei-controllo","nuclei"}) {
        World w(scenario(nome));
        assert(w.config.sandbox);
        for(int i:{-1,0,1,21,int(w.people.size())}) assert(!w.forecastUnit(i).available);
        World fine=w;
        fine.day=1000000;
        assert(!fine.forecastUnit(9).available);
        for(int g=1;g<=16;++g) {
            World domani=w;
            domani.advance();
            const auto rng=w.rng;
            for(int i=2;i<int(w.people.size());++i)
                if(w.people[i].unit || w.people[i].roleId==3) verifica(w,i,domani);
            assert(w.rng==rng && w.day==g);
            w.advance();
            if(g==16) assert(archivio(w,"a.sav")==archivio(domani,"b.sav"));
        }
        // Un ordine in scadenza domani deve già contare nell'anteprima.
        w=World(scenario(nome));
        assert(w.order(1,2,0));
        w.advance(w.agents[1].busy-1);
        assert(w.agents[1].busy==1);
        auto prima=archivio(w,"prima.sav");
        auto domani=w;
        domani.advance();
        for(int i=2;i<int(w.people.size());++i)
            if(w.people[i].unit || w.people[i].roleId==3) verifica(w,i,domani,true);
        World en;
        en.setEnglish(!w.english);
        assert(en.load(base+"prima.sav") && en.english!=w.english);
        assert(w.forecastUnit(9)==en.forecastUnit(9));
        assert(archivio(w,"dopo.sav")==prima);
        en.advance();
        en.setEnglish(domani.english);
        assert(archivio(domani,"a.sav")==archivio(en,"b.sav"));
    }
    assert(progressivo && diretto && missione && motivi.size()==3 && ruoli.size()==4);
    cout<<contati<<" previsioni, quattro ruoli, tre esiti, ordine in scadenza e ripresa bilingue superati.\n";
}
}
int main() {
    filesystem::create_directories(base);
    ofstream serie("qa/esiti/presidi-giornate.csv");
    serie<<"seme,scenario,giorni,giorni_persona_sfollati,somma_servizi_giornalieri,servizi_medi_giornalieri,giorni_meta_polizia,giorni_meta_guarnigioni,giorni_meta_almeno_un_ruolo\n";
    misure("nuclei","unita",serie);
    misure("presidi","presidi",serie);
    serie.close();
    assert(serie);
    prove();
}
