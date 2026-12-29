// CI-30C. Ogni giornata attiva ha anche un controllo di un solo passo,
// avviato dallo stesso stato ma senza trasferimenti. Questo confronto
// ricostruisce i bisogni prima dello scambio, indipendentemente da aidBefore.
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
bool civile(const World &w,int i) {
    const auto &p=w.people.at(i);
    return i>1 && !p.unit && p.roleId!=3;
}
Config scenario(string nome,unsigned seed=1994) {
    Config c;string errore;
    assert(readConfig("scenari/"+nome+".cfg",c,errore));
    c.seed=seed;
    return c;
}
struct Misura {
    int persone=0,scambi=0,richieste=0,oltre=0,riparo=0,riparoOltre=0;
    int riceveInRiparo=0,donaInRiparo=0,perde=0,senzaFonte=0,donatori=0,riceventi=0;
};
int confronti=0,paritaPrima=0,paritaDopo=0,contesi=0;
void giornata(const World &ieri,const World &oggi,const World &senza,Misura &t) {
    assert(ieri.day+1==oggi.day && oggi.day==senza.day && oggi.rng==senza.rng);
    int ricevuti=0,donati=0;
    array<int,26> saldo{};
    vector<int> partecipazioni(oggi.people.size());
    const bool attivo=oggi.config.mutual;
    bool prima=true;
    for(int i=0;i<int(oggi.people.size());++i) {
        const auto &a=ieri.people.at(i),&p=oggi.people.at(i),&q=senza.people.at(i);
        assert(a.district==p.previous && p.district==q.district && p.activityId==q.activityId);
        assert(p.displacedDays==q.displacedDays && p.contacts==q.contacts);
        assert(p.aidDelta==0 || p.aidDelta==4 || p.aidDelta==-4);
        assert(p.need==q.need+p.aidDelta);
        assert(p.aidGiven==a.aidGiven+(p.aidDelta==4));
        assert(p.aidReceived==a.aidReceived+(p.aidDelta==-4));
        assert(p.aidGiven+p.aidReceived<=oggi.day-1);
        assert((p.aidPartner==-1)==(p.aidDelta==0));
        if(!attivo || !civile(oggi,i)) {
            assert(!p.aidDelta && !p.aidGiven && !p.aidReceived);
            if(!attivo) assert(p.aidBefore==0);
        }
        if(!civile(oggi,i)) continue;
        ++t.persone;
        t.oltre+=p.need>68;
        t.riparo+=p.displacedDays>0;
        t.riparoOltre+=p.displacedDays>0 && p.need>68;
        t.richieste+=q.need>68;
        if(!attivo) continue;
        assert(p.aidBefore==q.need);
        saldo.at(p.district)+=p.aidDelta;
        if(p.aidDelta) {
            assert(p.aidPartner>=2 && p.aidPartner!=i && civile(oggi,p.aidPartner));
            const auto &partner=oggi.people.at(p.aidPartner);
            assert(partner.aidPartner==i && partner.district==p.district && partner.aidDelta==-p.aidDelta);
            if(p.aidDelta==4) {
                ++donati;
                t.donaInRiparo+=p.displacedDays>0;
                assert(q.need<=60);
            } else {
                ++ricevuti;
                t.riceveInRiparo+=p.displacedDays>0;
                assert(q.need>68 && (p.contacts[0].person==p.aidPartner || p.contacts[1].person==p.aidPartner));
                assert(++partecipazioni.at(i)==1 && ++partecipazioni.at(p.aidPartner)==1);
                if(prima) {
                    const auto f=ieri.forecastCivil(i);
                    assert(f.available && f.day==oggi.day && f.need==a.need && f.activity==p.activityId);
                    assert(f.origin==a.district && f.destination==p.district);
                    ++confronti;prima=false;
                    if(oggi.config.seed==1994 && t.scambi==0)
                        cout<<"G"<<oggi.day<<" "<<oggi.districts[p.district].name<<" "<<p.name<<" id "<<i
                            <<" ieri "<<a.need<<" prima "<<q.need<<" dopo "<<p.need<<" da "<<partner.name
                            <<" id "<<p.aidPartner<<" prima "<<partner.aidBefore<<" dopo "<<partner.need<<endl;
                }
            }
        }
        // Per chi resta escluso, nessun possibile donatore locale deve
        // essere inutilizzato o assegnato a un bisogno strettamente minore.
        if(q.need>68 && !p.aidDelta) {
            bool fonte=false;
            for(const auto &k:p.contacts) {
                const auto &d=senza.people.at(k.person);
                if(!civile(senza,k.person) || d.district!=p.district || d.need>60) continue;
                fonte=true;
                const auto &donatore=oggi.people.at(k.person);
                assert(donatore.aidDelta==4);
                const int scelto=donatore.aidPartner;
                const int bisogno=senza.people.at(scelto).need;
                assert(bisogno>=q.need);
                ++contesi;
                if(bisogno==q.need) ++(scelto<i?paritaPrima:paritaDopo);
            }
            ++(fonte?t.perde:t.senzaFonte);
        }
    }
    assert(ricevuti==donati);
    for(int v:saldo) assert(v==0);
    t.scambi+=ricevuti;
}
void misura(unsigned seed,bool attivo,ostream &csv) {
    const string nome=attivo?"mutuo":"legami";
    World w(scenario(nome,seed));
    assert(w.config.mutual==attivo && w.config.sandbox && w.config.contacts);
    for(const auto &p:w.people)
        assert(p.aidPartner==-1 && !p.aidDelta && !p.aidBefore && !p.aidGiven && !p.aidReceived);
    Misura t;
    for(int g=2;g<=91;++g) {
        auto oggi=w;
        oggi.advance();
        if(attivo) {
            auto senza=w;
            senza.config.mutual=false;
            senza.advance();
            giornata(w,oggi,senza,t);
        } else giornata(w,oggi,oggi,t);
        w=move(oggi);
    }
    assert(t.persone==117000 && t.oltre<=t.richieste);
    if(attivo) assert(t.scambi>0 && t.richieste==t.scambi+t.senzaFonte+t.perde);
    else assert(t.richieste==t.oltre && t.scambi==0);
    for(const auto &p:w.people) {
        t.donatori+=p.aidGiven>0;
        t.riceventi+=p.aidReceived>0;
    }
    csv<<seed<<','<<nome<<','<<t.persone<<','<<t.scambi<<','<<t.richieste<<','<<t.richieste-t.scambi<<','
       <<t.oltre<<','<<t.riparo<<','<<t.riparoOltre<<','<<t.riceveInRiparo<<','<<t.donaInRiparo<<','
       <<t.donatori<<','<<t.riceventi<<','<<t.scambi*4<<'\n';
}
string salva(const World &w,string nome) {
    auto f=dir/nome;
    assert(w.save(f.string()));
    ifstream in(f,ios::binary);
    string bytes(istreambuf_iterator<char>(in),{});
    assert(bytes.starts_with(w.config.mutual?"SAO_9 ":w.config.provenance?"SAO_8 ":
        w.config.coordination?"SAO_7 ":w.config.households?"SAO_6 ":w.config.contacts?"SAO_5 ":"SAO_3 "));
    return bytes;
}
void persistenza() {
    for(string testo:{"mutual=1","contacts=1\nmutual=1","sandbox=1\nmutual=1",
        "sandbox=1\ncontacts=1\nmutual=2","sandbox=1\ncontacts=1\nmutual=0\nmutual=1"}) {
        ofstream(dir/"errore.cfg")<<testo<<'\n';
        string errore;Config c;
        assert(!readConfig((dir/"errore.cfg").string(),c,errore));
    }
    for(string nome:{"crisi","legami","nuclei","presidi","provenienza"}) {
        World w(scenario(nome));
        w.advance(8);
        const auto bytes=salva(w,"vecchio.sav");
        World x(scenario("mutuo"));x.advance();
        assert(x.load((dir/"vecchio.sav").string()) && !x.config.mutual);
        assert(salva(x,"nuovo.sav")==bytes);
    }
    for(int modalita:{0,1,2}) for(bool origini:{false,true}) for(bool presidi:{false,true}) {
        auto c=scenario("mutuo");
        c.households=modalita;c.provenance=origini;c.coordination=presidi;
        World w(c);
        salva(w,"giorno1.sav");w.advance(44);
        assert(w.order(1,2,0));
        const auto bytes=salva(w,"stato.sav");
        World y(c);y.setEnglish(true);
        assert(y.load((dir/"stato.sav").string()) && y.english && y.config.mutual);
        assert(y.forecastCivil(18)==w.forecastCivil(18));
        assert(salva(w,"lettura.sav")==bytes);
        w.advance(46);y.advance(46);y.setEnglish(false);
        assert(salva(w,"diretta.sav")==salva(y,"ripresa.sav"));
    }
    World w(scenario("mutuo"));w.advance();
    const auto buono=salva(w,"g2.sav");
    int id=-1;
    for(int i=2;i<int(w.people.size());++i) if(w.people[i].aidDelta==-4) {id=i;break;}
    assert(id>=0);
    for(int k=0;k<6;++k) {
        World errato=w;auto &p=errato.people[id];
        switch(k) {
            case 0:p.aidPartner=id;break;
            case 1:p.aidPartner=-1;break;
            case 2:p.aidDelta=-3;break;
            case 3:++p.aidBefore;break;
            case 4:p.aidReceived=0;break;
            case 5:++p.aidGiven;break;
        }
        assert(!errato.save((dir/"guasto.sav").string()));
    }
    auto alterato=buono;alterato.back()='X';
    for(auto &testo:vector<string>{alterato,buono.substr(0,buono.size()/2)}) {
        ofstream(dir/"guasto.sav",ios::binary)<<testo;
        assert(!w.load((dir/"guasto.sav").string()));
        assert(salva(w,"intatto.sav")==buono);
    }
}
}
int main(int argc,char **argv) {
    if(argc!=2) return 2;
    dir=argv[1];fs::create_directories(dir);
    ofstream csv(dir/"mutuo.csv");
    csv<<"seme,scenario,giornate_civili,scambi,richieste,non_assistiti,oltre_68,in_rifugio,oltre_68_in_rifugio,ricezioni_in_rifugio,doni_in_rifugio,donatori_distinti,riceventi_distinti,punti_trasferiti\n";
    for(unsigned seme=1994;seme<=2001;++seme)
        for(bool attivo:{false,true}) misura(seme,attivo,csv);
    csv.close();assert(csv);
    cout<<"Previsioni "<<confronti<<", donatori contesi "<<contesi<<", pari bisogno con id vincitore minore "
        <<paritaPrima<<" o maggiore "<<paritaDopo<<endl;
    persistenza();
    cout<<"Mutuo aiuto, 8 coppie, 90 avanzamenti, conservazione locale, ripresa SAO_9 e prove negative superate.\n";
}
