// CI-25C. Ricostruzione delle memorie dalla posizione reale di ieri,
// senza impiegare origin o recipient della simulazione come riferimento.
#include "sim.hpp"
#include <algorithm>
#include <cassert>
#include <filesystem>
#include <fstream>
#include <iostream>
using namespace std;
using namespace ci;
namespace {
const string base="qa/prove/ci25c/";
Config scenario(string nome) {
    Config c;
    string err;
    assert(readConfig("scenari/"+nome+".cfg",c,err));
    return c;
}
string salva(const World &w,string nome) {
    assert(w.save(base+nome));
    ifstream f(base+nome,ios::binary);
    string bytes(istreambuf_iterator<char>(f),{});
    assert(bytes.starts_with(w.config.provenance?"SAO_8 ":w.config.coordination?"SAO_7 ":
        w.config.households?"SAO_6 ":w.config.contacts?"SAO_5 ":"SAO_3 "));
    return bytes;
}
struct Memoria { int fonte=-1, destinatario=-1, rapporto=0, giorno=0; };
int proiezioni=0,limiti=0,tracciati=0,esclusi=0;
// CI-26C. La data si aggiorna solo a ricezione avvenuta. Origine e
// destinatario sono le posizioni osservate prima di avanzare la partita.
void verificaTraccia(const World &w, int id, int k, const Memoria &m, int fonte) {
    auto t=w.traceReport(id,k);
    if(!w.config.provenance) {
        assert(t==ReportTrace{});
        ++esclusi;
        return;
    }
    assert(t.available && t.sourceNow==w.people.at(fonte).district);
    assert(t.recipientNow==w.people.at(id).district);
    assert(t.origin==m.fonte && t.recipient==m.destinatario);
    assert(t.received==m.giorno && t.observed==(m.giorno?m.giorno-1:0));
    int eta=m.giorno?w.day-m.giorno:-1;
    assert(t.age==eta && t.remaining==(eta<0 || eta>=3?0:3-eta));
    ++tracciati;
}
void misura(Config c,ostream &csv) {
    World w(c);
    // Memorie ricostruite anche nel controllo per misurare gli stessi eventi.
    vector<array<Memoria,2>> tracce(w.people.size());
    int nuovi=0,riusi=0,spostamenti=0,scaduti=0,assenti=0,sfollati=0;
    int diversi=0,cambioFonte=0,cambioDest=0;
    for(int g=2;g<=91;++g) {
        const auto rng=w.rng;
        auto domani=w;
        domani.advance();
        assert(domani.day==g);
        for(int i=0;i<int(w.people.size());++i) {
            const auto &p=w.people[i],&q=domani.people[i];
            bool civile=i>1 && !p.unit && p.roleId!=3;
            sfollati+=q.displacedDays>0;
            array<int,2> pesi{};
            int lordo=0,rientro=0;
            for(int k:{0,1}) {
                const auto &a=p.contacts[k],&b=q.contacts[k];
                auto &m=tracce[i][k];
                assert(a.person==b.person);
                const auto &fonte=w.people.at(a.person);
                const bool vicini=p.district==fonte.district;
                if(b.lastDay==g) {
                    m.giorno=g;
                    m.fonte=fonte.district;
                    m.destinatario=p.district;
                    m.rapporto=clamp(m.rapporto+(vicini?1:-1),-4,4);
                    const int distanza=abs(b.report-p.opinion);
                    int delta=distanza<12?1+int(vicini):distanza>24?-1-2*int(vicini):0;
                    assert(b.trust==clamp(a.trust+delta,5,95));
                    nuovi+=civile;
                    if(p.displacedDays && fonte.district==p.home) {
                        uint32_t v=c.seed+g*2654435761u+i*3266489917u+(560u+k)*668265263u;
                        v=(v^(v>>16))*0x7feb352du;
                        v=(v^(v>>15))*0x846ca68bu;
                        int errore=(int(((v^(v>>16))>>8)%41)-20)*w.districts[fonte.district].rumors/100;
                        rientro+=clamp((50-(fonte.fear+fonte.need)/2+errore/2)*b.trust/300,-6,6);
                    }
                } else {
                    assert(b.lastDay==a.lastDay && b.report==a.report);
                    assert(b.trust==a.trust+(g%7?0:clamp(45-a.trust,-1,1)));
                    if(civile) {
                        if(!b.lastDay) ++assenti;
                        else if(g-b.lastDay>=3) ++scaduti;
                        else {
                            ++riusi;
                            cambioFonte+=m.fonte!=fonte.district;
                            cambioDest+=m.destinatario!=p.district;
                            spostamenti+=m.fonte!=fonte.district || m.destinatario!=p.district;
                        }
                    }
                }
                if(c.provenance)
                    assert(b.origin==m.fonte && b.recipient==m.destinatario && b.familiarity==m.rapporto);
                else assert(b.origin==-1 && b.recipient==-1 && !b.familiarity);
                verificaTraccia(domani,i,k,m,a.person);
                if(!b.lastDay || g-b.lastDay>=3) continue;
                int fiducia=b.trust+(c.provenance?3*m.rapporto:0);
                limiti+=fiducia<5 || fiducia>95;
                int basePeso=(b.report-p.opinion)*(3-(g-b.lastDay));
                pesi[k]=basePeso*clamp(fiducia,5,95);
                lordo+=basePeso*b.trust;
            }
            assert(q.influence==clamp((pesi[0]+pesi[1])/700,-8,8));
            assert(q.returnBias==clamp(rientro,-10,10));
            diversi+=civile && q.influence!=clamp(lordo/700,-8,8);
            if(i==21) {
                auto f=w.forecastListening(i);
                assert(f.available && f.weights==pesi && f.contacts==q.contacts);
                ++proiezioni;
                if(g==62 && c.provenance && c.seed==1994) {
                    int riga=1;
                    for(int t=0;t<i;++t) riga+=w.people[t].district==p.district;
                    cout<<p.name<<" G61 "<<p.district<<" "<<w.districts[p.district].name
                        <<" riga "<<riga<<" opinione "<<p.opinion<<"\n";
                    for(auto &a:p.contacts) cout<<a.person<<" oggi "<<w.people[a.person].district
                        <<" G"<<a.lastDay<<" stima "<<a.report<<" invio "<<a.origin<<" arrivo "<<a.recipient
                        <<" familiarità "<<a.familiarity<<" fiducia "<<a.trust<<" effettiva "
                        <<clamp(a.trust+3*a.familiarity,5,95)<<"\n";
                    cout<<"G62 pesi "<<pesi[0]<<" "<<pesi[1]<<" influenza "<<f.influence<<" rientro "<<f.returnBias<<endl;
                }
            }
        }
        assert(w.rng==rng && w.day==g-1);
        w=move(domani);
    }
    assert(nuovi+riusi+scaduti+assenti==1300*2*90 && spostamenti && scaduti && assenti);
    assert(sfollati==displacement(w,1).personDays && (diversi>0)==c.provenance);
    csv<<c.seed<<','<<(c.provenance?"provenienza":"legami")<<','<<nuovi<<','<<riusi<<','
       <<scaduti<<','<<assenti<<','<<cambioFonte<<','<<cambioDest<<','<<spostamenti
       <<','<<diversi<<','<<sfollati<<','<<w.stats().displaced<<'\n';
}
void archivi() {
    for(string nome:{"crisi","legami","nuclei","presidi"}) {
        World w(scenario(nome));
        w.advance(8);
        const auto vecchio=salva(w,"vecchio.sav");
        for(int modo:{0,1,2}) for(bool presidi:{false,true}) {
            auto c=scenario("provenienza");
            c.households=modo;
            c.coordination=presidi;
            World a(c);
            a.advance(60);
            assert(a.order(1,2,6));
            auto prima=salva(a,"stato.sav");
            World b;
            b.setEnglish(!a.english);
            assert(b.load(base+"stato.sav") && b.config.provenance && b.english!=a.english);
            assert(b.config.households==modo && b.config.coordination==presidi);
            assert(b.forecastListening(21)==a.forecastListening(21));
            assert(prima==salva(a,"dopo.sav"));
            a.advance(30); b.advance(30); b.setEnglish(a.english);
            assert(salva(a,"diretta.sav")==salva(b,"ripresa.sav"));
            auto guasto=b;
            guasto.people[21].contacts[0].familiarity=5;
            assert(!guasto.save(base+"errato.sav"));
            assert(b.load(base+"vecchio.sav") && !b.config.provenance && salva(b,"storico.sav")==vecchio);
        }
    }
}
}
int main() {
    filesystem::create_directories(base);
    ofstream csv("qa/esiti/provenienza.csv");
    csv<<"seme,scenario,nuovi,riusi,scaduti,assenti,fonte_diversa,destinatario_diverso,almeno_uno_diverso,segnali_diversi,giorni_persona_sfollati,sfollati_finali\n";
    for(unsigned seme=1994;seme<=2001;++seme) for(string nome:{"legami","provenienza"}) {
        auto c=scenario(nome);
        assert(c.provenance==(nome=="provenienza"));
        c.seed=seme;
        misura(c,csv);
    }
    csv.close(); assert(csv && limiti);
    for(string righe:{"provenance=1","contacts=1\nprovenance=1","sandbox=1\nprovenance=1",
        "sandbox=1\ncontacts=1\nprovenance=2","sandbox=1\ncontacts=1\nprovenance=0\nprovenance=1"}) {
        ofstream(base+"errato.cfg")<<righe<<'\n';
        Config c;string errore;assert(!readConfig(base+"errato.cfg",c,errore));
    }
    archivi();
    assert(tracciati==esclusi && tracciati>0);
    cout<<tracciati<<" tracce verificate e "<<esclusi<<" accessi esclusi in Legami.\n";
    cout<<proiezioni<<" anteprime, "<<limiti<<" pesi limitati, ripresa SAO_8 e regressioni superate.\n";
}
