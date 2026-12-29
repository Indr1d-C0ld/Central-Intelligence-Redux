// CI-31C. Conteggio indipendente dalla scheda. Il bisogno prima dello
// scambio si ricava sottraendo la variazione dal bisogno osservato.
#include "sim.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <filesystem>
#include <fstream>
#include <iostream>
using namespace ci;
using namespace std;
namespace fs=std::filesystem;
namespace {
fs::path dir;
int controlli=0,confronti=0,soleBasi=0;
Config cfg(string nome,unsigned seed=1994) {
    Config c;string errore;
    assert(readConfig("scenari/"+nome+".cfg",c,errore));
    c.seed=seed;
    return c;
}
bool civile(const World &w,int id) {
    const auto &p=w.people.at(id);
    return id>1 && !p.unit && p.roleId!=3;
}
array<AidSummary,26> classifica(const World &w) {
    array<AidSummary,26> locali{};
    for(auto &x:locali) x.available=true;
    for(int id=2;id<int(w.people.size());++id) {
        if(!civile(w,id)) continue;
        const auto &p=w.people[id];
        auto &x=locali.at(p.district);
        x.highNeed+=p.need>68;
        int prima=p.need-p.aidDelta;
        assert(prima==p.aidBefore);
        if(prima<=68) continue;
        ++x.requests;
        x.displacedRequests+=p.displacedDays>0;
        if(p.aidPartner>=0) {
            assert(p.aidDelta==-4);
            ++x.served;
            continue;
        }
        bool perso=false;
        for(auto &f:p.contacts) {
            const auto &q=w.people.at(f.person);
            if(!civile(w,f.person) || q.district!=p.district || q.need-q.aidDelta>60) continue;
            assert(q.aidDelta==4 && q.aidPartner>=2 && q.aidPartner!=id);
            perso=true;
        }
        ++(perso?x.contested:x.noDonor);
    }
    return locali;
}
// Le due partite avanzano tramite l'interfaccia normale del modello.
// Un beneficiario può restare oltre 68 anche dopo aver ricevuto aiuto.
pair<int,int> osserva(World w,int d,int passi) {
    int scoperti=0,oltre=0;
    for(int k=0;k<passi;++k) {
        w.advance();
        for(int i=2;i<int(w.people.size());++i) {
            const auto &p=w.people[i];
            if(p.district!=d || !civile(w,i)) continue;
            oltre+=p.need>68;
            scoperti+=p.need>68 && p.aidPartner<0;
        }
    }
    return {scoperti,oltre};
}
AidOutlook confronto(const World &w,int d) {
    const auto giorno=w.day,bilancio=w.budget;
    const auto casuale=w.rng;
    const auto n=w.pending.size();
    const auto offerta=w.offer(2,3,d);
    auto f=w.aidOutlook(d);
    assert(w.day==giorno && w.budget==bilancio && w.rng==casuale && w.pending.size()==n);
    assert(f.available && f.days==min(7,1000000-w.day));
    assert(f.cost==offerta.cost && f.canOrder==offerta.allowed);
    auto [base,alto]=osserva(w,d,f.days);
    assert(base==f.baseUnmet && alto==f.baseHigh);
    World soccorsi=w;
    assert(soccorsi.order(2,3,d)==f.canOrder);
    if(f.canOrder) {
        assert(soccorsi.budget==bilancio-f.cost && soccorsi.pending.size()==n+1);
        auto [residuo,rischio]=osserva(soccorsi,d,f.days);
        assert(residuo==f.reliefUnmet && rischio==f.reliefHigh);
    } else {
        assert(f.reliefUnmet==0 && f.reliefHigh==0);
        ++soleBasi;
    }
    ++confronti;
    return f;
}
string salva(const World &w,string nome) {
    assert(w.save((dir/nome).string()));
    ifstream in(dir/nome,ios::binary);
    string bytes(istreambuf_iterator<char>(in),{});
    assert(bytes.starts_with("SAO_9 "));
    return bytes;
}
void casi() {
    for(auto c:{Config{},cfg("crisi"),cfg("legami"),cfg("provenienza")}) {
        World w(c);w.advance();
        assert(w.aidSummary(9)==AidSummary{} && w.aidOutlook(9)==AidOutlook{});
    }
    World w(cfg("mutuo"));
    assert(!w.aidSummary(9).available);
    confronto(w,9);
    w.advance();
    for(int i:{-1,26}) assert(w.aidSummary(i)==AidSummary{} && w.aidOutlook(i)==AidOutlook{});
    auto pochi=w;pochi.budget=0;
    assert(!confronto(pochi,9).canOrder);
    auto impegnato=w;
    assert(impegnato.order(2,3,9));
    assert(!confronto(impegnato,9).canOrder && !confronto(impegnato,0).canOrder);
    for(int n:{1,3,6,7}) {
        auto fine=w;fine.day=1000000-n;
        assert(confronto(fine,9).days==n);
    }
    auto fine=w;fine.day=1000000;
    assert(fine.aidSummary(9).available && fine.aidOutlook(9)==AidOutlook{});
    for(bool en:{false,true}) {
        auto c=cfg("mutuo");
        c.coordination=true;c.provenance=true;c.households=2;
        World a(c);a.setEnglish(en);a.advance(60);
        assert(a.order(1,2,0));
        auto prima=salva(a,"prima.sav");
        auto f=confronto(a,9);
        auto r=a.aidSummary(9);
        assert(salva(a,"dopo.sav")==prima);
        World b(c);b.setEnglish(!en);
        assert(b.load((dir/"prima.sav").string()) && b.english!=en);
        assert(b.aidSummary(9)==r && confronto(b,9)==f);
        a.advance(7);b.advance(7);b.setEnglish(en);
        assert(salva(a,"diretta.sav")==salva(b,"ripresa.sav"));
    }
}
}
int main(int argc,char **argv) {
    if(argc!=2) return 2;
    dir=argv[1];fs::create_directories(dir);
    int richieste=0,servite=0,assenti=0,contese=0,sfollati=0,oltre=0;
    for(unsigned seme=1994;seme<=2001;++seme) {
        World w(cfg("mutuo",seme));
        for(int g=2;g<=91;++g) {
            w.advance();
            const auto locali=classifica(w);
            for(int d=0;d<26;++d) {
                auto r=w.aidSummary(d);
                assert(r==locali[d] && r.requests==r.served+r.noDonor+r.contested);
                ++controlli;
                richieste+=r.requests;servite+=r.served;assenti+=r.noDonor;
                contese+=r.contested;sfollati+=r.displacedRequests;oltre+=r.highNeed;
                if((seme==1994 && g==2) || ((g==2 || g==61 || g==91) && d==9)) {
                    const auto f=confronto(w,d);
                    if(seme==1994 && g==2 && d==9)
                        cout<<"Los Verado G2 richieste "<<r.requests<<" servite "<<r.served
                            <<" senza donatore "<<r.noDonor<<" contese "<<r.contested
                            <<" sfollati "<<r.displacedRequests<<" oltre 68 "<<r.highNeed
                            <<". Sette giorni, costo "<<f.cost<<", scoperte "<<f.baseUnmet<<" -> "
                            <<f.reliefUnmet<<", oltre 68 "<<f.baseHigh<<" -> "<<f.reliefHigh<<endl;
                }
            }
        }
    }
    assert(richieste==257520 && servite==4356 && oltre==255844 && assenti+contese==253164 && contese>0);
    casi();
    cout<<controlli<<" consuntivi. Richieste "<<richieste<<", servite "<<servite<<", senza donatore "
        <<assenti<<", contese "<<contese<<", sfollati "<<sfollati<<", oltre 68 "<<oltre<<".\n"
        <<confronti<<" proiezioni di cui "<<soleBasi<<" con soccorsi non disponibili. Ripresa IT/EN verificata.\n";
}
