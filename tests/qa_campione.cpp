// CI-22C. L'unità di analisi è la coppia di mondi con lo stesso seme.
// I totali provengono soltanto dal mondo avanzato un giorno alla volta.
#include "sim.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <numeric>
using namespace ci;
using namespace std;
namespace {
struct Finestra {
    int assenze=0,sotto=0,insieme=0,massimo=0;
};
ostream &operator<<(ostream &out,const Finestra &f) {
    return out<<','<<f.assenze<<','<<f.sotto<<','<<f.insieme<<','<<f.massimo;
}
struct Centro {
    array<ServiceDay,90> sera{};
    Finestra misura(int durata) const {
        Finestra f;
        int inizio=0;
        for(int i=0;i<durata;++i) {
            const auto &v=sera[i];
            const bool vuoto=v.police+v.garrison==0;
            f.assenze+=vuoto;
            if(v.services>=40) inizio=i+1;
            else {
                ++f.sotto;
                f.insieme+=vuoto;
                f.massimo=max(f.massimo,i+1-inizio);
            }
        }
        return f;
    }
};
struct Percorso {
    int ruolo;
    size_t id;
    array<int,91> localita{};
};
void osserva(unsigned seme,string nome,ostream &mondi,ostream &centri) {
    Config cfg;
    string err;
    assert(readConfig("scenari/"+nome+".cfg",cfg,err));
    assert(cfg.sandbox && cfg.contacts && cfg.households==2 && cfg.coordination==(nome=="presidi"));
    cfg.seed=seme;
    World w(cfg);
    const auto proiezione=w.serviceOutlook();
    vector<Percorso> tracce;
    for(size_t id=0;id<w.people.size();++id) {
        const auto &p=w.people[id];
        if(p.roleId==8 || p.roleId==9) tracce.push_back({p.roleId,id,{p.district}});
    }
    assert(tracce.size()==52 && w.day==1);
    array<Centro,26> dati{};
    int sfollati=0,incroci8=0,incroci9=0,incroci=0;
    for(int giorno=0;giorno<90;++giorno) {
        w.advance();
        assert(w.day==giorno+2 && w.pending.empty());
        sfollati+=count_if(w.people.begin(),w.people.end(),[](auto &p){return p.displacedDays>0;});
        for(auto &t:tracce) {
            const auto &p=w.people.at(t.id);
            assert(p.roleId==t.ruolo && p.previous==t.localita[giorno]);
            t.localita[giorno+1]=p.district;
            auto &r=dati.at(p.district).sera[giorno];
            ++(p.roleId==8?r.police:r.garrison);
        }
        int p8=0,p9=0;
        bool a=false,b=false;
        for(int d=0;d<26;++d) {
            auto &r=dati[d].sera[giorno];
            r.services=w.districts[d].services;
            p8+=r.police;
            p9+=r.garrison;
            a|=r.police>=13;
            b|=r.garrison>=13;
            if(giorno<30) assert(r==proiezione[d].days.at(giorno));
        }
        assert(p8==26 && p9==26);
        incroci8+=a;
        incroci9+=b;
        incroci+=a||b;
    }
    assert(displacement(w,1).personDays==sfollati);
    int mov[2]{},inv[2]{};
    for(auto &t:tracce) {
        const auto &v=t.localita;
        int r=t.ruolo-8;
        for(int i=1;i<=90;++i) if(v[i]!=v[i-1]) {
            ++mov[r];
            if(i>=2 && v[i]==v[i-2]) ++inv[r];
        }
    }
    array<Finestra,2> tot{};
    for(int d=0;d<26;++d) {
        centri<<seme<<','<<nome<<','<<d;
        for(int i:{0,1}) {
            Finestra f=dati[d].misura(i?90:30);
            centri<<f;
            if(!i) {
                const auto &e=proiezione[d];
                assert(e.days.size()==30 && e.lowDays==f.sotto && e.uncovered==f.assenze && e.longest==f.massimo);
            }
            auto &s=tot[i];
            s.assenze+=f.assenze;
            s.sotto+=f.sotto;
            s.insieme+=f.insieme;
            s.massimo=max(s.massimo,f.massimo);
        }
        centri<<'\n';
    }
    mondi<<seme<<','<<nome<<tot[0]<<tot[1]<<','<<sfollati<<','<<mov[0]<<','<<inv[0]<<','
         <<mov[1]<<','<<inv[1]<<','<<incroci8<<','<<incroci9<<','<<incroci<<'\n';
}
}
int main(int argc,char **argv) {
    if(argc!=2) {cerr<<"Uso: qa/campione cartella\n";return 2;}
    const filesystem::path dir=argv[1];
    filesystem::create_directories(dir);
    ofstream mondi(dir/"mondi.csv"),centri(dir/"centri.csv");
    assert(mondi && centri);
    const string comuni="assenze30,sotto30,insieme30,massimo30,assenze90,sotto90,insieme90,massimo90";
    mondi<<"seme,scenario,"<<comuni<<",sfollati90,mov8,inv8,mov9,inv9,incroci8,incroci9,incroci\n";
    centri<<"seme,scenario,distretto,"<<comuni<<'\n';
    for(unsigned seme=33001;seme<=33032;++seme)
        for(string nome:{"nuclei","presidi"}) osserva(seme,nome,mondi,centri);
    mondi.close();centri.close();
    assert(mondi && centri);
    cout<<"Campione 33001–33032, 64 mondi, 1664 centri e 49920 giornate-distretto di proiezione verificate.\n";
}
