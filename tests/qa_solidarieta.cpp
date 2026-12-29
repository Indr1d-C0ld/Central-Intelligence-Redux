// CI-32C. La misurazione usa i singoli abitanti a fine giorno, senza
// consultare i conteggi della scheda Richieste o le sue proiezioni.
#include "sim.hpp"
#include <array>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <tuple>
#include <vector>
using namespace ci;
using namespace std;
namespace fs=std::filesystem;
namespace {
void verifica(bool condizione,const char *messaggio) {
    if(!condizione) throw runtime_error(messaggio);
}
Config scenario(const string &nome,unsigned seme) {
    Config c;
    string errore;
    verifica(readConfig("scenari/"+nome+".cfg",c,errore),"Configurazione illeggibile");
    verifica(c.sandbox && c.contacts && c.mutual==(nome=="mutuo") && !c.provenance &&
             !c.coordination && !c.households && !c.hasLocal(),"Variante non prevista");
    c.seed=seme;
    return c;
}
bool civile(const World &w,int i) {
    const auto &p=w.people.at(i);
    return i>1 && !p.unit && p.roleId!=3;
}
void partenza(const World &a,const World &b) {
    auto quadro=[](const World &w) {
        const auto &c=w.config;
        return tie(c.seed,c.crisis,c.repression,c.rumors,c.budget,c.deadline,c.difficulty,c.density,
                   w.day,w.rng,w.budget,w.legitimacy,w.transitions,w.trust,w.president,w.rival,w.outcome,
                   w.oppositionRules,w.crisisDays,w.stableDays,w.mandate,w.trade,w.treaty);
    };
    verifica(quadro(a)==quadro(b) && a.day==1 && a.pending.empty() && b.pending.empty(),
             "Parametri o stato iniziale differenti");
    verifica(a.people.size()==1360 && a.people.size()==b.people.size() &&
             a.districts.size()==26 && b.districts.size()==26,"Dimensioni inattese");
    auto centro=[](const District &d) {
        return tie(d.name,d.x,d.y,d.links,d.support,d.tension,d.services,d.supply,d.rumors,d.intel,d.damage,
                   d.population,d.displaced,d.curfew,d.strike,d.aid,d.guard,d.pact,d.bias);
    };
    auto persona=[](const Person &p) {
        return tie(p.evacuations,p.earlierEvacuations,p.name,p.role,p.activity,p.home,p.district,p.previous,
                   p.loyalty,p.memory,p.need,p.fear,p.opinion,p.drive,p.work,p.initial,p.known,p.faction,
                   p.unit,p.roleId,p.activityId,p.displacedDays,p.contacts,p.influence,p.household,
                   p.householdBias,p.returnBias,p.aidPartner,p.aidDelta,p.aidBefore,p.aidGiven,p.aidReceived);
    };
    auto agente=[](const Agent &p) {
        return tie(p.name,p.role,p.status,p.grade,p.statusId,p.district,p.skill,p.exposure,p.busy,p.action,p.target);
    };
    for(size_t j=0;j<a.districts.size();++j)
        verifica(centro(a.districts[j])==centro(b.districts[j]),"Distretti iniziali differenti");
    for(size_t i=0;i<a.people.size();++i)
        verifica(persona(a.people[i])==persona(b.people[i]),"Popolazioni o contatti iniziali differenti");
    for(size_t i=0;i<a.agents.size();++i)
        verifica(agente(a.agents[i])==agente(b.agents[i]),"Agenti iniziali differenti");
}
struct Totali {
    int giornate=0,richieste=0,scambi=0,scoperte=0,senza=0,contese=0,oltre=0,rientri=0;
    int donatori=0,riceventi=0,punti=0,sfollati=0,oltreSf=0,richiesteSf=0,riceveSf=0,donaSf=0;
    int sfollati90=0,finali=0;
};
struct Locale {
    int presenze=0,sfollati=0,richieste=0,servite=0,scoperte=0,senza=0,contese=0;
    int costo=0,beneficio=0,oltre=0,rientri=0;
};
struct Storico {int doni=0,ricezioni=0;};
void chiusura(const World &w,Totali &t,vector<Storico> &storia) {
    const bool attivo=w.config.mutual;
    array<Locale,26> luoghi{};
    vector<bool> coinvolto(w.people.size());
    int numero=0;
    for(int i=0;i<int(w.people.size());++i) {
        const auto &p=w.people[i];
        auto &d=luoghi.at(p.district);
        ++d.presenze;
        d.sfollati+=p.displacedDays>0;
        if(!attivo || !civile(w,i))
            verifica(p.aidPartner==-1 && !p.aidDelta && !p.aidGiven && !p.aidReceived,
                     "Partecipazione senza diritto");
        if(!civile(w,i)) continue;
        ++numero;
        auto &persona=storia[i];
        const bool sf=p.displacedDays>0;
        const int prima=attivo?p.aidBefore:p.need;
        verifica(prima+p.aidDelta==p.need && (p.aidPartner==-1)==(p.aidDelta==0),
                 "Variazione individuale incoerente");
        t.sfollati+=sf;
        t.oltreSf+=sf && p.need>68;
        d.oltre+=p.need>68;
        if(prima>68) {
            ++d.richieste;
            t.richiesteSf+=sf;
            d.rientri+=p.need<=68;
        }
        if(p.aidDelta>0) {
            verifica(prima<=60 && p.aidDelta==4,"Donatore o costo non valido");
            ++persona.doni;
            t.donaSf+=sf;
            d.costo+=p.aidDelta;
        } else if(p.aidDelta<0) {
            int j=p.aidPartner;
            verifica(prima>68 && p.aidDelta==-4 && j!=i && civile(w,j),"Ricezione non valida");
            const auto &q=w.people.at(j);
            verifica(q.district==p.district && q.aidPartner==i && q.aidDelta==4 &&
                     (p.contacts[0].person==j || p.contacts[1].person==j),"Scambio non locale o non reciproco");
            verifica(!coinvolto[i] && !coinvolto[j],"Partecipazione multipla");
            coinvolto[i]=coinvolto[j]=true;
            ++persona.ricezioni;
            ++d.servite;
            t.riceveSf+=sf;
            d.beneficio-=p.aidDelta;
        } else if(prima>68) {
            ++d.scoperte;
            if(attivo) {
                bool contesa=false;
                for(auto &fonte:p.contacts) {
                    const auto &q=w.people.at(fonte.person);
                    if(!civile(w,fonte.person) || q.district!=p.district || q.aidBefore>60) continue;
                    verifica(q.aidDelta==4 && q.aidPartner!=i,"Donatore idoneo inutilizzato");
                    contesa=true;
                }
                ++(contesa?d.contese:d.senza);
            }
        }
        verifica(persona.doni==p.aidGiven && persona.ricezioni==p.aidReceived,
                 "Contatori cumulativi incoerenti");
    }
    verifica(numero==1300,"Campione civile differente");
    t.giornate+=numero;
    int sfollati=0;
    for(size_t n=0;n<luoghi.size();++n) {
        const auto &d=luoghi[n];
        verifica(d.presenze==w.districts[n].population && d.sfollati==w.districts[n].displaced,
                 "Presenza o sfollamento distrettuale errato");
        verifica(d.costo==d.beneficio && d.costo==4*d.servite,"Saldo distrettuale non conservato");
        verifica(d.richieste==d.servite+d.scoperte && d.richieste==d.oltre+d.rientri &&
                 (!attivo || d.scoperte==d.senza+d.contese),"Classificazione locale incoerente");
        t.richieste+=d.richieste;t.scambi+=d.servite;t.scoperte+=d.scoperte;
        t.oltre+=d.oltre;t.rientri+=d.rientri;t.punti+=d.costo;
        t.senza+=d.senza;t.contese+=d.contese;
        sfollati+=d.sfollati;
    }
    const auto s=w.stats();
    verifica(sfollati==s.displaced && s.displaced==w.history.back().displaced,"Statistica sfollati errata");
    t.sfollati90+=s.displaced;
    t.finali=s.displaced;
}
void misura(World &w,ostream &out) {
    Totali t;
    vector<Storico> storia(w.people.size());
    for(int g=2;g<=91;++g) {
        w.advance();
        verifica(w.day==g && w.pending.empty(),"Calendario o ordini inattesi");
        chiusura(w,t,storia);
    }
    for(const auto &x:storia) {
        t.donatori+=x.doni>0;
        t.riceventi+=x.ricezioni>0;
    }
    verifica(t.giornate==117000 && t.richieste==t.scambi+t.scoperte &&
             t.richieste==t.oltre+t.rientri && t.punti==4*t.scambi &&
             t.scoperte==t.senza+t.contese+(w.config.mutual?0:t.richieste),
             "Totali incoerenti");
    if(!w.config.mutual) t.senza=t.contese=-1;
    out<<w.config.seed<<','<<(w.config.mutual?"mutuo":"legami")<<','<<t.giornate<<','<<t.richieste
       <<','<<t.scambi<<','<<t.scoperte<<','<<t.senza<<','<<t.contese<<','<<t.oltre<<','<<t.rientri
       <<','<<t.donatori<<','<<t.riceventi<<','<<t.punti<<','<<t.sfollati<<','<<t.oltreSf
       <<','<<t.richiesteSf<<','<<t.riceveSf<<','<<t.donaSf<<','<<t.sfollati90<<','<<t.finali<<'\n';
}
}
int main(int argc,char **argv) try {
    if(argc!=2) {cerr<<"Uso: qa/solidarieta cartella\n";return 2;}
    const fs::path dir=argv[1];
    fs::create_directories(dir);
    ostringstream out;
    out<<"seme,scenario,giornate_civili,richieste,scambi,scoperte,senza_donatore,contese,oltre_68,rientri_soglia,donatori_distinti,riceventi_distinti,punti_trasferiti,giornate_sfollati_civili,oltre_68_sfollati,richieste_sfollati,ricezioni_sfollati,doni_sfollati,sfollati90,sfollati_finali\n";
    for(unsigned seme=35001;seme<=35032;++seme) {
        World a(scenario("legami",seme)),b(scenario("mutuo",seme));
        partenza(a,b);
        misura(a,out);
        misura(b,out);
    }
    ofstream csv(dir/"solidarieta.csv",ios::binary);
    csv<<out.str();
    csv.close();verifica(csv.good(),"Errore durante la scrittura del CSV");
    cout<<"Solidarietà 35001–35032, 32 coppie, 64 mondi, 149.760 consuntivi distrettuali verificati.\n";
} catch(const exception &e) {
    cerr<<e.what()<<'\n';
    return 1;
}
