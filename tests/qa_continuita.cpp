// CI-21C. Osservazione diretta dei 26 distretti a ogni chiusura.
// Si conserva la fotografia della giornata, senza riusare i totali della vista.
#include "sim.hpp"
#include <algorithm>
#include <cassert>
#include <filesystem>
#include <fstream>
#include <iostream>
using namespace ci;
using namespace std;
namespace {
const string base="qa/prove/ci21c/";
using Finestre=array<ServiceWindow,26>;
int pari=0, soloPolizia=0, soloGuarnigione=0, intervalli=0;

Config scenario(string nome,unsigned seme=1994) {
    Config c;
    string errore;
    assert(readConfig("scenari/"+nome+".cfg",c,errore));
    c.seed=seme;
    return c;
}
string salva(const World &w,string nome) {
    assert(w.save(base+nome));
    ifstream f(base+nome,ios::binary);
    string bytes(istreambuf_iterator<char>(f),{});
    assert(bytes.starts_with(w.config.coordination?"SAO_7 ":w.config.households?"SAO_6 ":
                             w.config.contacts?"SAO_5 ":"SAO_3 "));
    return bytes;
}
void verifica(const World &inizio,string nome="",ostream *csv=nullptr) {
    const auto rng=inizio.rng;
    const auto oggi=inizio.day;
    const auto stima=inizio.serviceOutlook();
    assert(inizio.rng==rng && inizio.day==oggi);
    World w=inizio;
    const int n=min(30,1000000-oggi);
    // Ordine della prova indipendente. Ogni giorno si percorre una volta la popolazione.
    vector<array<ServiceDay,26>> giorni(n);
    for(int k=0;k<n;++k) {
        w.advance();
        assert(w.day==oggi+k+1);
        for(int i=0;i<26;++i) giorni[k][i].services=w.districts.at(i).services;
        for(auto &p:w.people) {
            auto &r=giorni[k].at(p.district);
            if(p.roleId==8) ++r.police;
            if(p.roleId==9) ++r.garrison;
        }
    }
    for(int i=0;i<26;++i) {
        const auto &s=stima[i];
        assert(int(s.days.size())==n);
        int bassi=0, massimo=0, vuoti=0, entrambi=0, ultimoRegolare=-1;
        for(int k=0;k<n;++k) {
            auto r=giorni[k][i];
            assert(r==s.days.at(k));
            bool basso=r.services<40;
            bool vuoto=r.police+r.garrison==0;
            if(!basso) ultimoRegolare=k;
            massimo=max(massimo,k-ultimoRegolare);
            bassi+=basso;
            vuoti+=vuoto;
            entrambi+=vuoto && basso;
            pari+=r.services==40;
            soloPolizia+=r.police && !r.garrison;
            soloGuarnigione+=r.garrison && !r.police;
        }
        assert(bassi==s.lowDays && massimo==s.longest && vuoti==s.uncovered);
        if(csv) *csv<<inizio.config.seed<<','<<nome<<','<<i<<','<<inizio.districts[i].services
                    <<','<<bassi<<','<<massimo<<','<<vuoti<<','<<entrambi
                    <<','<<giorni.back()[i].services<<'\n';
        ++intervalli;
    }
}
void ripresa(string nome) {
    World w(scenario(nome));
    w.advance(8);
    assert(w.order(1,2,6) && !w.pending.empty());
    const auto prima=salva(w,"prima.sav");
    const auto f=w.serviceOutlook();
    verifica(w);
    assert(prima==salva(w,"dopo.sav") && !w.pending.empty());
    World copia;
    copia.setEnglish(!w.english);
    assert(copia.load(base+"prima.sav") && copia.english!=w.english);
    assert(copia.serviceOutlook()==f && !copia.pending.empty());
    copia.advance(15);
    auto seconda=copia.serviceOutlook();
    for(int d=0;d<26;++d)
        assert(equal(f[d].days.begin()+15,f[d].days.end(),seconda[d].days.begin()));
    copia.advance(15);
    copia.setEnglish(w.english);
    w.advance(30);
    assert(salva(w,"diretta.sav")==salva(copia,"ripresa.sav"));
}
}
int main() {
    filesystem::create_directories(base);
    World campagna;
    const auto prima=salva(campagna,"inizio.sav");
    assert(campagna.serviceOutlook()==Finestre{} && salva(campagna,"fine.sav")==prima);
    ofstream csv("qa/esiti/continuita.csv");
    csv<<"seme,scenario,distretto,servizi_iniziali,giorni_sotto_40,sequenza_massima,"
          "giorni_senza_entrambi,giorni_sotto_40_senza_entrambi,servizi_finali\n";
    for(unsigned seme=1994;seme<=2001;++seme) for(string nome:{"nuclei","presidi"}) {
        World w(scenario(nome,seme));
        assert(w.day==1 && w.config.sandbox && w.config.households==2);
        assert(w.districts.at(6).name=="Nueva Laguana");
        const auto bytes=salva(w,"prima.sav");
        verifica(w,nome,&csv);
        assert(bytes==salva(w,"dopo.sav"));
    }
    csv.close();
    assert(csv && intervalli==416 && pari && soloPolizia && soloGuarnigione);
    cout<<"416 finestre, 12480 chiusure, servizi esattamente a 40 in "<<pari
        <<" casi, sola polizia "<<soloPolizia<<", sola guarnigione "<<soloGuarnigione<<".\n";
    for(string nome:{"crisi","legami","nuclei-controllo","nuclei","presidi"}) ripresa(nome);
    for(int n:{0,1,7,29,30,31}) {
        World t(scenario("presidi"));
        t.day=1000000-n;
        verifica(t);
        if(!n) assert(t.serviceOutlook()==Finestre{});
    }
    cout<<"Campagna, limite del calendario, ordini pendenti, ripresa in seconda lingua e archivi SAO_3/5/6/7 superati.\n";
}
