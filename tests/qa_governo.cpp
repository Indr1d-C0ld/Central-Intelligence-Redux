// CI-39C. Ricostruzione dalla chiusura del giorno effettivamente giocato.
// La sintesi istituzionale precede l'eventuale adesione spontanea.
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
array<int,4> ragioni{};
int adesioni=0;
Config cfg(unsigned seme) {
    Config c;string errore;
    assert(readConfig("scenari/turni.cfg",c,errore));
    c.seed=seme;
    return c;
}
string salva(const World &w,string nome) {
    assert(w.save((dir/nome).string()));
    ifstream in(dir/nome,ios::binary);
    return string(istreambuf_iterator<char>(in),{});
}
GovernmentOutlook osserva(const World &a,World &b,bool palazzo=false) {
    auto rng=a.rng;
    int g=a.day,saldo=a.budget;
    size_t ordini=a.pending.size();
    auto f=a.governmentOutlook();
    assert(a.rng==rng && a.day==g && a.budget==saldo && a.pending.size()==ordini);
    b=a;b.advance();
    assert(f.available && f.day==g+1 && b.day==f.day && f.civilian==a.oppositionRules);
    int consenso=0,servizi=0,tensione=0,patti=0;
    for(auto &p:b.people) consenso+=p.loyalty;
    consenso/=int(b.people.size());
    for(auto &d:b.districts) {
        servizi+=d.services;
        tensione+=d.tension;
        patti+=d.pact;
    }
    bool adesione=false;
    for(auto &e:b.log) if(e.day==b.day && (e.text.find("aderisce spontaneamente")!=string::npos ||
                                            e.alternate.find("aderisce spontaneamente")!=string::npos))
        adesione=true;
    adesioni+=adesione;
    patti-=adesione;
    assert(f.support==consenso && f.pacts==patti);
    const int governo=a.oppositionRules?consenso:100-consenso;
    int target=clamp((governo+servizi/26+100-tensione/26)/3-a.config.repression/9,0,100);
    int leg=a.legitimacy;
    if(a.treaty==1 && abs(a.trade)>=60) leg=max(0,leg-11);
    leg=clamp(target,leg-2,leg+2);
    assert(f.incumbent==governo && f.legitimacy==leg);
    int crisi=(leg<=32 || governo<=35)?a.crisisDays+1:0;
    int pausa=palazzo?31:max(0,a.mandate+31-b.day);
    assert(f.crisisDays==crisi && f.cooldown==pausa && f.palace==palazzo);
    // Se il governo civile cade, la penalità di 14 arriva dopo la verifica.
    bool caduta=a.oppositionRules && !b.oppositionRules;
    if(!caduta || b.trust) assert(f.trust==b.trust+(caduta?14:0));
    else assert(f.trust<=14);
    bool voto=b.day%30==0 && governo<=44 && patti>7 && f.trust>59;
    bool rivolta=crisi>7 && !pausa && (a.oppositionRules || consenso>56 || (patti>2 && f.trust>44));
    int motivo=palazzo?1:voto?2:rivolta?3:0;
    assert(f.revolt==rivolta && f.election==voto && f.reason==motivo);
    assert(b.transitions==a.transitions+(motivo!=0) && b.crisisDays==(motivo?0:crisi));
    assert(f.afterCivilian==b.oppositionRules && f.afterCivilian==(f.civilian!=(motivo!=0)));
    assert(f.afterLegitimacy==b.legitimacy && b.legitimacy==(motivo?58:leg));
    ++ragioni.at(motivo);
    return f;
}
// Stati sintetici: il voto può coincidere con il raggiungimento della crisi
// o con la conclusione di una missione a Palazzo.
void casi() {
    World campagna;assert(campagna.governmentOutlook()==GovernmentOutlook{});
    World w(cfg(1994)),dopo=w;
    w.day=999999;assert(osserva(w,dopo).day==1000000);
    assert(dopo.governmentOutlook()==GovernmentOutlook{});
    w.day=59;w.trust=60;w.legitimacy=20;w.crisisDays=7;
    for(auto &p:w.people) p.loyalty=80;
    for(auto &d:w.districts){d.support=80;d.services=80;d.tension=20;d.pact=1;}
    auto doppio=osserva(w,dopo);
    assert(doppio.election && doppio.revolt && doppio.reason==2);
    auto x=w;
    assert(x.order(0,10,24));
    x.agents[0].busy=1;x.pending.back().due=60;x.pending.back().strength=0;
    auto palazzo=osserva(x,dopo,true);
    assert(palazzo.election && !palazzo.revolt && palazzo.reason==1);
    x=w;x.trust=59;x.mandate=30;
    assert(osserva(x,dopo).reason==0);
    x.mandate=29;assert(osserva(x,dopo).reason==3);
    x.crisisDays=6;assert(osserva(x,dopo).reason==0);
    // Si cerca un ottavo patto entrato dopo la fotografia del voto.
    bool ottavo=false;
    for(int k=0;k<26 && !ottavo;++k) {
        x=w;x.crisisDays=0;x.trust=59;
        for(int i=0;i<26;++i) x.districts[i].pact=(i+k)%26<7;
        auto y=osserva(x,dopo);
        if(dopo.stats().pacts==8) {
            assert(y.pacts==7 && y.trust==60 && !y.election && y.reason==0);
            ottavo=true;
        }
    }
    assert(ottavo);
    x=w;x.treaty=1;x.trade=60;osserva(x,dopo);
    for(bool en:{false,true}) {
        World a(cfg(1994));a.setEnglish(en);a.advance(42);
        assert(a.order(2,3,18));
        a.advance(a.agents[2].busy-1);
        assert(a.agents[2].busy==1);
        auto prima=salva(a,"prima.sav");
        auto f=osserva(a,dopo);
        assert(prima==salva(a,"dopo.sav"));
        World b;b.setEnglish(!en);
        assert(b.load((dir/"prima.sav").string()) && b.english!=en);
        assert(f==b.governmentOutlook());
        b.advance();b.setEnglish(en);
        assert(salva(b,"ripresa.sav")==salva(dopo,"diretta.sav"));
    }
}
// CI-54C. Selettore deterministico del centro, canale 411 con soggetto zero.
int centro(unsigned seme,int giorno){
    unsigned x=seme+unsigned(giorno)*2654435761u+411u*668265263u;
    x=(x^(x>>16))*0x7feb352du;
    x=(x^(x>>15))*0x846ca68bu;
    return int((x^(x>>16))%26u);
}
CouncilOutlook seduta(const World &inizio,ostream *csv=nullptr){
    CouncilOutlook r;
    r.available=true;
    r.day=10*(inizio.day/10+1);
    r.district=centro(inizio.config.seed,r.day);
    World w=inizio;
    array<int,26> patti{};
    for(int i=0;i<26;++i){
        patti[i]=w.districts[i].pact;
        r.initialPacts+=patti[i];
    }
    // Riproduzione delle giornate reali e dei soli tipi di missione qui
    // impartiti. L'ordine degli eventi consente di separare una revoca
    // locale da una perdita durante la fase degli ordini.
    while(w.day<r.day){
        const auto ieri=patti;
        int fiducia=w.trust;
        auto sposta=[&](int n){fiducia=clamp(fiducia+n,0,100);};
        const auto anteriori=w.districts;
        bool civile=w.oppositionRules;
        w.advance();
        array<int,26> revoche{};
        bool entrato=false;
        for(auto &e:w.log)if(e.day==w.day){
            auto &t=w.english?e.alternate:e.text;
            if(t.find("Patto firmato.")!=string::npos){
                patti.at(e.district)=1;sposta(4);
            }else if(t.find("Smentita pubblica.")!=string::npos){
                patti.at(e.district)=0;sposta(-7);
            }else if(t.find("Missione fallita - Patto civico")!=string::npos)sposta(-4);
            else if(t.find("revoca il patto")!=string::npos){
                ++r.revoked;++revoche.at(e.district);sposta(-2);
            }else if(t.find("aderisce spontaneamente")!=string::npos){
                assert(w.day==r.day && e.district==r.district && !entrato);
                entrato=true;
            }
        }
        int verifica=0;
        for(int i=0;i<26;++i){
            if(w.config.review){
                const auto &oggi=w.districts[i];
                r.opened+=oggi.reviewDays==3;
                r.upheld+=anteriori[i].reviewDays==1 && patti[i] && !revoche[i];
                if(w.day==r.day)r.pending+=oggi.reviewDays>0;
            }
            r.missionGains+=patti[i]>ieri[i];
            r.missionLosses+=patti[i]<ieri[i];
            patti[i]-=revoche[i];
            assert(patti[i]>=0);
            verifica+=patti[i];
        }
        if(w.day==r.day){
            const auto &d=w.districts[r.district];
            r.support=d.support;r.services=d.services;r.tension=d.tension;
            r.pact=patti[r.district];
            r.decisionPacts=verifica;
            r.trustBefore=fiducia;
            r.joined=!r.pact && r.support>=62 && r.services>28 && r.tension<72;
            assert(r.joined==entrato);
            if(r.joined){++patti[r.district];sposta(1);}
            r.trustAfter=fiducia;
            r.finalPacts=w.history.back().pacts;
            assert(r.decisionPacts==r.initialPacts+r.missionGains-r.missionLosses-r.revoked);
            assert(r.finalPacts==r.decisionPacts+r.joined);
        }
        if(w.day%15==0 && !verifica)sposta(-2);
        if(civile && !w.oppositionRules)sposta(-14);
        assert(fiducia==w.trust);
        for(int i=0;i<26;++i)assert(patti[i]==w.districts[i].pact);
    }
    if(csv)*csv<<inizio.config.seed<<','<<inizio.day<<','<<r.day<<','<<r.district<<','<<r.pact
        <<','<<r.support<<','<<r.services<<','<<r.tension<<','<<r.initialPacts<<','<<r.missionGains
        <<','<<r.missionLosses<<','<<r.revoked<<','<<r.decisionPacts<<','<<r.joined<<','<<r.finalPacts
        <<','<<r.trustBefore<<','<<r.trustAfter<<'\n';
    assert(r==inizio.councilOutlook());
    return r;
}
// CI-55C. Il tiro che apre una pratica dipende dal giorno e dal centro.
// Una pratica già aperta scade in ogni caso dopo tre chiusure.
int tiro(unsigned seme,unsigned giorno,unsigned d){
    unsigned x=seme+giorno*2654435761u+d*3266489917u+51u*668265263u;
    x=(x^(x>>16))*0x7feb352du;
    x=(x^(x>>15))*0x846ca68bu;
    return int((x^(x>>16))%100u);
}
Config rinvio(unsigned seme){
    Config c;string errore;
    assert(readConfig("scenari/rinvio.cfg",c,errore) && c.review);
    c.seed=seme;return c;
}
void archivio(const World &oggi,int d){
    const auto file=dir/"attesa.sav";
    auto bytes=salva(oggi,"attesa.sav");
    assert(bytes.starts_with("SAO_13 "));
    World b;b.setEnglish(!oggi.english);
    assert(b.load(file.string()) && b.english!=oggi.english && b.config.review);
    assert(b.districts[d].reviewDays==oggi.districts[d].reviewDays);
    World a=oggi;
    a.advance(4);b.advance(4);b.setEnglish(oggi.english);
    assert(salva(a,"diretta.sav")==salva(b,"ripresa.sav"));
    if(oggi.districts[d].reviewDays!=3)return;
    for(int k=0;k<4;++k){
        auto x=oggi;
        if(!k)x.districts[d].reviewDays=-1;
        if(k==1)x.districts[d].reviewDays=4;
        if(k==2)x.districts[d].pact=0;
        if(k==3)x.config.review=false;
        assert(!x.save((dir/"errore.sav").string()));
    }
    auto saldo=salva(b,"intatto.sav");
    ofstream(dir/"tronco.sav",ios::binary)<<bytes.substr(0,bytes.size()-3);
    assert(!b.load((dir/"tronco.sav").string()) && saldo==salva(b,"dopo.sav"));
    // Valore impossibile con somma di controllo del formato aggiornata.
    auto corpo=bytes.substr(bytes.find('\n')+1);
    auto pos=corpo.size();
    for(int j=25;j>=d;--j)pos=corpo.rfind('\n',pos-2)+1;
    assert(corpo[pos]=='3');
    corpo[pos]='4';
    unsigned verifica=2166136261u;
    for(unsigned char c:corpo)verifica=(verifica^c)*16777619u;
    ofstream(dir/"incoerente.sav",ios::binary)<<"SAO_13 "<<verifica<<'\n'<<corpo;
    assert(!b.load((dir/"incoerente.sav").string()) && saldo==salva(b,"dopo.sav"));
}
void revisioni(){
    for(string testo:{"review=1\n","sandbox=0\nreview=1\n","sandbox=1\nreview=2\n"}){
        auto file=dir/"config.cfg";
        ofstream(file)<<testo;
        Config c;string errore;
        assert(!readConfig(file.string(),c,errore));
    }
    Config errata;errata.sandbox=false;errata.review=true;
    try{World impossibile(errata);assert(false);}catch(const invalid_argument &){}
    ofstream csv(dir/"rinvio.csv",ios::binary);
    csv<<"seed,day,district,pact,review,trust,pacts\n";
    int avvii=0,conferme=0,revoche=0,riprese=0;
    for(unsigned s=1994;s<=2001;++s){
        World w(rinvio(s)),base(cfg(s));
        w.setEnglish(s%2);base.setEnglish(s%2);
        array<int,26> attesa{};
        bool uguali=true;
        for(int g=2;g<=121;++g){
            if(w.day==1 || w.day%10==0)seduta(w);
            const auto ieri=w.districts;
            w.advance();base.advance();
            assert(w.rng==base.rng);
            int patti=0;
            for(auto &d:w.districts)patti+=d.pact;
            for(int d=0;d<26;++d){
                auto &oggi=w.districts[d];
                auto &ieriD=ieri[d];
                assert(!base.districts[d].reviewDays && attesa[d]==ieriD.reviewDays);
                bool crisi=oggi.tension>82 || oggi.support<24;
                int prima=attesa[d];
                bool apre=ieriD.pact && !prima && crisi && tiro(s,g,d)<9;
                if(apre){attesa[d]=3;++avvii;uguali=false;}
                else if(prima)--attesa[d];
                assert(attesa[d]==oggi.reviewDays);
                if(uguali)assert(oggi.pact==base.districts[d].pact);
                if(!prima && !apre)continue;
                assert(oggi.pact==(prima!=1 || !crisi));
                conferme+=prima==1 && !crisi;
                revoche+=prima==1 && crisi;
                if(apre || prima==1){
                    bool trovato=false;
                    for(const auto &e:w.log)if(e.day==g && e.district==d){
                        auto &it=w.english?e.alternate:e.text;
                        auto &en=w.english?e.text:e.alternate;
                        trovato|=it.find(apre?"tre giorni prima":crisi?"revoca il patto":"conferma il patto")!=string::npos
                            && en.find(apre?"before review":crisi?"revokes the pact":"upholds the pact")!=string::npos;
                    }
                    assert(trovato);
                }
                if(oggi.reviewDays){archivio(w,d);++riprese;}
                csv<<s<<','<<g<<','<<d<<','<<oggi.pact<<','<<attesa[d]<<','<<w.trust<<','<<patti<<'\n';
            }
            if(uguali)assert(w.trust==base.trust);
        }
        auto bytes=salva(base,"vecchio.sav");assert(bytes.starts_with("SAO_10 "));
        assert(w.load((dir/"vecchio.sav").string()) && !w.config.review);
        assert(salva(w,"ripresa.sav")==bytes);
    }
    csv.close();assert(csv && conferme && revoche && avvii==conferme+revoche);
    cout<<"Rinvio, aperture "<<avvii<<", conferme "<<conferme<<", revoche "<<revoche<<", riprese "<<riprese<<endl;
    // Alla scadenza si può passare da tensione elevata a consenso basso.
    // Una smentita pubblica precedente annulla l'attesa senza la revoca.
    World a(rinvio(1995));a.advance(88);
    assert(a.districts[24].reviewDays==3 && a.districts[24].support>=24);
    auto b=a;b.advance(2);
    b.districts[24].tension=0;
    for(auto &p:b.people)p.loyalty=0;
    int fiducia=b.trust;
    b.advance();
    assert(b.districts[24].support<24 && b.districts[24].tension<=82 && !b.districts[24].pact);
    assert(!b.districts[24].reviewDays && b.trust==fiducia-2);
    for(unsigned k=1;k<=32;++k){
        b=a;b.rng=k;b.districts[24].rumors=100;
        b.pending.push_back({90,24,-1,1});
        auto f=seduta(b);
        if(!f.missionLosses)continue;
        b.advance();
        assert(!b.districts[24].pact && !b.districts[24].reviewDays && !f.revoked && !f.upheld);
        assert(b.trust==a.trust-7);
        break;
    }
    assert(!b.districts[24].reviewDays);
    for(int k=0;k<2;++k){
        Config c;c.sandbox=true;c.review=true;
        if(k){c.hostLoad=c.hosting=c.contacts=c.shifts=c.mutual=c.provenance=c.coordination=true;c.households=2;}
        World x(c);x.advance(8);auto bytes=salva(x,"insieme.sav");
        assert(bytes.starts_with("SAO_13 "));
        World y;y.setEnglish(x.english);
        assert(y.load((dir/"insieme.sav").string()) && y.config.review && salva(y,"ripresa.sav")==bytes);
    }
}
// CI-56C. Due partite indipendenti dalla stessa chiusura. I registri
// distinguono le perdite da missioni dalle revoche del consiglio.
ReviewOutlook durata(const World &inizio,ostream *csv=nullptr){
    ReviewOutlook atteso;
    const auto rng=inizio.rng;
    bool pratica=any_of(inizio.districts.begin(),inizio.districts.end(),
                        [](auto &d){return d.reviewDays>0;});
    if(!inizio.config.sandbox || !inizio.config.review || pratica || inizio.day>=1000000){
        assert(atteso==inizio.reviewOutlook());
        return atteso;
    }
    atteso.available=true;
    atteso.days=min(10,1000000-inizio.day);
    for(int k=0;k<2;++k){
        World w=inizio;w.config.review=k;
        auto &r=atteso.branches[k];
        for(int s=1;s<=atteso.days;++s){
            auto ieri=w.districts;
            w.advance();
            assert(w.day==inizio.day+s);
            int patti=0,attese=0;
            for(int i=0;i<26;++i){
                const auto &d=w.districts[i];
                patti+=d.pact;
                attese+=d.reviewDays>0;
                r.opened+=d.reviewDays==3;
                if(d.reviewDays){
                    assert(k && d.pact);
                    assert(d.reviewDays==(ieri[i].reviewDays?ieri[i].reviewDays-1:3));
                }
            }
            // La smentita è un effetto di missione. Il registro bilingue
            // segnala a parte revoca e conferma nella fase locale.
            for(auto &e:w.log)if(e.day==w.day){
                const auto &testo=w.english?e.alternate:e.text;
                if(testo.find("revoca il patto")!=string::npos){
                    ++r.revoked;
                    if(k)assert(ieri.at(e.district).reviewDays==1);
                }
                if(testo.find("conferma il patto")!=string::npos){
                    ++r.upheld;
                    assert(k && ieri.at(e.district).reviewDays==1);
                }
            }
            const auto &stato=w.history.back();
            assert(stato.day==w.day && stato.pacts==patti && stato.civilian==int(w.oppositionRules));
            r.pactDays+=patti;r.waitingDays+=attese;
            r.pending=attese;
            r.civilianDays+=w.oppositionRules;
            assert(r.waitingDays<=r.pactDays);
        }
        r.pacts=w.history.back().pacts;
        r.transitions=w.transitions-inizio.transitions;
        r.trust=w.trust;
        if(csv)*csv<<inizio.config.seed<<','<<inizio.day<<','<<k<<','<<atteso.days<<','
            <<r.pactDays<<','<<r.waitingDays<<','<<r.opened<<','<<r.upheld<<','<<r.revoked<<','
            <<r.pending<<','<<r.pacts<<','<<r.trust<<','<<r.transitions<<','<<r.civilianDays<<'\n';
    }
    assert(atteso==inizio.reviewOutlook() && inizio.rng==rng);
    return atteso;
}
void confronti(){
    ofstream csv(dir/"durata.csv",ios::binary);
    csv<<"seed,start,branch,days,pact_days,waiting_days,opened,upheld,revoked,pending,pacts,trust,transitions,civilian_days\n";
    int validi=0,esclusi=0;
    for(unsigned seme=1994;seme<=2001;++seme){
        World w(rinvio(seme));w.setEnglish(seme%2);
        for(int g:{1,11,21,31,41,51,61,62,71,81,86,91,101,111}){
            w.advance(g-w.day);
            assert(w.day==g);
            auto f=durata(w,&csv);
            if(!f.available){++esclusi;continue;}
            ++validi;
            const auto &a=f.branches[0],&b=f.branches[1];
            if(seme==2001 && g==62){
                assert(b.waitingDays==3 && b.revoked==1 && a.revoked==1 && !b.upheld);
                assert(a.pactDays+3==b.pactDays && a.pacts==b.pacts && a.trust==b.trust);
            }
            if(seme==2001 && g==86){
                assert(b.waitingDays==3 && !b.revoked && b.upheld==1 && a.revoked==1);
                assert(!a.pactDays && b.pactDays==10 && !a.pacts && b.pacts==1);
            }
        }
    }
    csv.close();assert(csv && validi+esclusi==112 && esclusi);
    assert(!durata(World()).available && !durata(World(cfg(1994))).available);
    World a(rinvio(1995));a.advance(87);
    auto breve=durata(a);
    assert(breve.branches[1].revoked==1);
    for(int i=0;i<3;++i){a.advance();assert(!durata(a).available);}
    a.advance();assert(durata(a).available);
    // Una smentita durante il rinvio annulla l'attesa senza aggiungere
    // una seconda revoca. Caso costruito a partire dalla vigilia reale.
    World smentita(rinvio(1995));smentita.advance(87);
    smentita.pending.push_back({90,24,-1,1});
    smentita.districts[24].rumors=100;smentita.rng=1;
    auto esito=durata(smentita).branches[1];
    assert(esito.opened==1 && esito.waitingDays==1 && !esito.revoked && !esito.upheld && !esito.pending);
    World fine(rinvio(1994));
    for(int giorno:{999990,999994,999999,1000000}){
        fine.day=giorno;
        assert(durata(fine).days==1000000-giorno);
    }
    for(bool en:{false,true}){
        World w(rinvio(2001));w.setEnglish(en);w.advance(85);
        assert(w.order(0,1,0));
        auto bytes=salva(w,"durata.sav");
        auto f=durata(w);
        assert(f.available && salva(w,"intatto.sav")==bytes);
        World b;b.setEnglish(!en);
        assert(b.load((dir/"durata.sav").string()) && b.english!=en && f==durata(b));
        w.advance(10);b.advance(10);b.setEnglish(en);
        assert(salva(w,"diretta.sav")==salva(b,"ripresa.sav"));
    }
    cout<<"Durata, confronti "<<validi<<", pratiche già aperte "<<esclusi<<endl;
}
void consigli(){
    assert(World().councilOutlook()==CouncilOutlook{});
    ofstream csv(dir/"consigli.csv",ios::binary);
    csv<<"seme,inizio,seduta,centro,patto,consenso,servizi,tensione,iniziali,nuovi,persi,revoche,verifica,adesione,finali,fiducia_prima,fiducia_dopo\n";
    int ingressi=0,ostacoli=0,revoche=0,esistenti=0;
    for(unsigned seme=1994;seme<=2001;++seme){
        World w(cfg(seme));w.setEnglish(seme%2);
        for(int inizio=1;inizio<=111;inizio+=10){
            assert(w.day==inizio);
            auto r=seduta(w,&csv);
            ingressi+=r.joined;revoche+=r.revoked;esistenti+=r.pact;
            ostacoli+=int(r.pact)+(r.support<62)+(r.services<=28)+(r.tension>=72)>1;
            if(seme==1994 && inizio==31)assert(r.joined && !r.decisionPacts && r.finalPacts==1);
            w.advance(10);
        }
    }
    csv.close();assert(csv && ingressi && ostacoli);
    cout<<"96 sedute, adesioni "<<ingressi<<", vincoli multipli "<<ostacoli<<", revoche "<<revoche
        <<", patti esistenti "<<esistenti<<endl;
    World a(cfg(1994));
    for(int i=1;i<=21;++i){seduta(a);a.advance();}
    for(int g:{999990,999999}){a.day=g;assert(seduta(a).day==1000000);}
    a.day=1000000;assert(a.councilOutlook()==CouncilOutlook{});
    int firmati=0;
    for(unsigned s=1994;s<=2001;++s){
        World w(cfg(s));w.setEnglish(false);assert(w.order(0,1,0));
        auto prima=salva(w,"consiglio.sav");
        auto r=seduta(w);firmati+=r.missionGains;
        assert(prima==salva(w,"intatto.sav"));
        World b;b.setEnglish(true);
        assert(b.load((dir/"consiglio.sav").string()) && seduta(b)==r);
        w.advance(9);b.advance(9);b.setEnglish(false);
        assert(salva(w,"diretta.sav")==salva(b,"ripresa.sav"));
    }
    assert(firmati);
    // Casi sintetici. Contratto estero in scadenza, smentita pendente
    // e revoche per crisi locale in distretti distinti.
    int revocate=0,perdite=0;
    for(unsigned s=1994;s<=2001;++s){
        World w(cfg(s));w.advance(8);w.treaty=1;w.trade=65;
        for(auto &d:w.districts){d.pact=1;d.tension=100;d.support=10;}
        w.pending.push_back({10,0,-1,1});
        w.districts[0].rumors=100;
        auto r=seduta(w);revocate+=r.revoked;perdite+=r.missionLosses;
    }
    assert(revocate && perdite);
    cout<<"Patti firmati "<<firmati<<", revoche sintetiche "<<revocate<<", perdite sintetiche "<<perdite<<endl;
}
}
int main(int argc,char **argv) {
    if(argc!=2) return 2;
    dir=argv[1];fs::create_directories(dir);
    for(unsigned seme=1994;seme<=2001;++seme) {
        World w(cfg(seme)),dopo=w;
        w.setEnglish(seme%2);
        for(int g=2;g<=91;++g) {
            auto f=osserva(w,dopo);
            if(seme==1994 && g==44) {
                cout<<"G44 civile "<<f.civilian<<" supporto "<<f.support<<" governo "<<f.incumbent
                    <<" legittimità "<<f.legitimacy<<" crisi "<<f.crisisDays<<" patti "<<f.pacts
                    <<" fiducia "<<f.trust<<" attesa "<<f.cooldown<<" motivo "<<f.reason
                    <<" poi civile "<<f.afterCivilian<<" legittimità "<<f.afterLegitimacy<<endl;
                assert(f.reason==3);
            }
            w=dopo;
        }
    }
    cout<<"720 giorni. Continuità "<<ragioni[0]<<", crisi "<<ragioni[3]<<", adesioni "<<adesioni<<endl;
    consigli();
    revisioni();
    confronti();
    casi();
    cout<<"Voto, Palazzo, crisi, adesioni, calendario e riprese bilingui con missione in scadenza verificati.\n";
}
