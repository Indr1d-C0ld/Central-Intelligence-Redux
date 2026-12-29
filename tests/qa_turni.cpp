// CI-35C. Confronto con il percorso ordinario partendo dallo stesso stato.
#include "sim.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <tuple>
using namespace std;
using namespace ci;
namespace fs=std::filesystem;
namespace {
fs::path dir;
Config leggi(string file) {
    Config c;string errore;
    assert(readConfig("scenari/"+file+".cfg",c,errore));
    return c;
}
string salva(const World &w,string nome) {
    auto f=dir/nome;
    assert(w.save(f.string()));
    ifstream in(f,ios::binary);
    return string(istreambuf_iterator<char>(in),{});
}
bool sanitario(const Person &p) {return p.roleId==13 || p.roleId==17;}
bool presente(const Person &p) {
    return sanitario(p) && !p.displacedDays && p.activityId!=8 && p.activityId!=0;
}
// Un giorno con meta a casa non esclude il lavoro se la sede coincide.
// Il canale 33 distingue il caso dal riposo dovuto al tiro inferiore a 16.
bool alLavoro(const World &w,const Person &p,int i) {
    unsigned x=w.config.seed+w.day*2654435761u+i*3266489917u+33u*668265263u;
    x=(x^(x>>16))*0x7feb352du;
    x=(x^(x>>15))*0x846ca68bu;
    return (x^(x>>16))%100>=16 && w.day%7 && p.district==p.work &&
        (p.activityId==17 || p.activityId==19 || p.activityId==2);
}
struct Totali {
    int turni=0,costo=0,esposti=0,sotto=0,servizi=0;
    void osserva(const World &w) {
        for(auto &d:w.districts) {
            esposti+=(d.services<45)*d.displaced;sotto+=d.services<45;servizi+=d.services;
        }
    }
};
void controlla(const World &prima,const World &dopo,Totali &t) {
    World base=prima;
    base.config.shifts=false;
    base.advance();
    assert(base.rng==dopo.rng);
    const auto &d=prima.districts;
    array<int,26> attivi{},sfollati{},saldo{};
    array<bool,26> usato{};
    vector<int> assegnato(base.people.size(),-1);
    vector<tuple<int,int,int>> richieste;
    vector<vector<int>> candidati(26);
    for(int i=0;i<int(base.people.size());++i) {
        const auto &p=base.people[i],&q=prima.people[i];
        sfollati[p.district]+=p.displacedDays>0;
        attivi[p.district]+=presente(p);
        if(presente(p) && !p.unit && q.need<=68 && (!q.shiftDay || dopo.day-q.shiftDay>=3)
           && alLavoro(base,p,i)) candidati[p.district].push_back(i);
    }
    for(int j=0;j<26;++j) {
        usato[j]=d[j].curfew || d[j].strike;
        if(!usato[j] && d[j].services<45 && sfollati[j] && attivi[j]<4)
            richieste.emplace_back(d[j].services,-sfollati[j],j);
    }
    sort(richieste.begin(),richieste.end());
    for(auto [servizi,rifugiati,j]:richieste) {
        if(usato[j]) continue;
        // Confronto lessicografico di tutte le coppie sede / lavoratore.
        vector<tuple<int,int,int,int,int,int>> priorita;
        for(int k:d[j].links) if(!usato[k] && attivi[k]>=3 && d[k].services>servizi)
            for(int id:candidati[k]) {
                const auto &p=prima.people[id];
                priorita.emplace_back(-attivi[k],-d[k].services,k,p.shiftCount,-p.drive,id);
            }
        if(priorita.empty()) continue;
        auto scelta=*min_element(priorita.begin(),priorita.end());
        int k=get<2>(scelta),i=get<5>(scelta);
        usato[k]=usato[j]=true;
        assert(assegnato[i]<0);
        assegnato[i]=j;
        ++saldo[j];--saldo[k];
        t.costo+=attivi[k]<=4;
    }
    for(int i=0;i<int(assegnato.size());++i) {
        const auto &p=prima.people[i],&q=dopo.people[i],&b=base.people[i];
        if(assegnato[i]<0) {
            assert(q.shiftFrom==-1 && q.shiftDay==p.shiftDay && q.shiftCount==p.shiftCount);
            assert(q.activityId==b.activityId && q.district==b.district);
            continue;
        }
        assert(q.shiftFrom==b.district && q.district==assegnato[i] && q.activityId==4);
        assert(q.shiftDay==dopo.day && q.shiftCount==p.shiftCount+1 && !q.displacedDays);
        auto f=prima.forecastCivil(i);
        assert(f.available && f.reason==13 && f.activity==4 && f.destination==q.district);
        if(!t.turni && prima.config.seed==1994)
            cout<<"G"<<dopo.day<<" "<<i<<" "<<p.name<<" "<<d[q.shiftFrom].name<<" "<<q.shiftFrom
                <<" -> "<<d[q.district].name<<" "<<q.district<<endl;
        ++t.turni;
    }
    for(int j=0;j<26;++j) {
        auto x=dopo.workSummary(j);
        assert(x.active[1]==attivi[j]+saldo[j] && x.displaced==sfollati[j]);
        assert(x.healthTerm==min(4,attivi[j]+saldo[j]));
        assert(x.population==base.districts[j].population+saldo[j]);
    }
}
void ripresa(Config c,bool inglese) {
    World a(c);
    a.setEnglish(inglese);
    a.advance(60);
    assert(a.order(1,2,0));
    auto dati=salva(a,"oggi.sav");
    assert(dati.starts_with("SAO_10 "));
    for(int i=2;i<int(a.people.size());++i)
        if(sanitario(a.people[i])) assert(a.forecastCivil(i)==a.forecastCivil(i));
    assert(dati==salva(a,"dopo.sav"));
    World b;b.setEnglish(!inglese);
    assert(b.load((dir/"oggi.sav").string()) && b.config.shifts && b.english!=inglese);
    b.setEnglish(inglese);
    assert(salva(b,"ripresa.sav")==dati);
    a.advance(30);b.advance(30);
    assert(salva(a,"diretta.sav")==salva(b,"ripresa.sav"));
    World z=b;
    z.people[21].shiftDay=z.day+1;
    assert(!z.save((dir/"invalido.sav").string()));
}
}
int main(int argc,char **argv) {
    if(argc!=2) return 2;
    dir=argv[1];fs::create_directories(dir);
    auto a=leggi("provenienza"),b=leggi("turni");
    assert(!a.shifts && b.shifts && !Config{}.shifts);
    ofstream csv(dir/"turni.csv");
    csv<<"seme,turni,costo,sotto45_base,sotto45_turni,sfollati_sotto45_base,sfollati_sotto45_turni,servizi_base,servizi_turni\n";
    for(unsigned seed=1994;seed<=2001;++seed) {
        a.seed=b.seed=seed;
        World controllo(a),variante(b);
        for(auto &p:variante.people) assert(p.shiftFrom==-1 && !p.shiftDay && !p.shiftCount);
        Totali x,y;
        for(int g=2;g<=91;++g) {
            auto prima=variante;
            controllo.advance(); variante.advance();
            controlla(prima,variante,y);
            x.osserva(controllo);y.osserva(variante);
        }
        int somma=0;
        for(auto &p:variante.people) somma+=p.shiftCount;
        assert(somma==y.turni && y.turni>0);
        csv<<seed<<','<<y.turni<<','<<y.costo<<','<<x.sotto<<','<<y.sotto<<','<<x.esposti<<','
           <<y.esposti<<','<<x.servizi<<','<<y.servizi<<endl;
    }
    b.seed=1994;
    for(int n=0;n<24;++n) {
        b.mutual=n&1;b.coordination=n&2;b.households=n/8;b.provenance=n&4;
        ripresa(b,n%3);
    }
    cout<<"Turni, otto coppie, priorità, riposo, contributi e ventiquattro riprese verificati."<<endl;
}
