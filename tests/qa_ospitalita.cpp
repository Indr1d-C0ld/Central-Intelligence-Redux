// CI-45C. Ricostruzione delle proposte dai bisogni di una copia della
// giornata senza ospitalità né mutuo aiuto, con gli stessi turni.
#include "sim.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <map>
#include <set>
#include <stdexcept>
using namespace std;
using namespace ci;
namespace fs=std::filesystem;
namespace {
fs::path dir;
Config scenario(string s) {
    Config c;string errore;
    assert(readConfig("scenari/"+s+".cfg",c,errore));
    return c;
}
string salva(const World &w,string nome) {
    auto f=dir/nome;
    assert(w.save(f.string()));
    ifstream in(f,ios::binary);
    return string(istreambuf_iterator<char>(in),{});
}
struct Totali {
    int inizi=0,proseguono=0,limite=0,interruzioni=0,rientri=0,insieme=0;
};
void verifica(const World &ieri,const World &oggi,Totali &t) {
    auto base=ieri;
    base.config.hosting=false;base.config.mutual=false;
    base.advance();
    assert(base.day==oggi.day && base.rng==oggi.rng);
    const auto &p=base.people;
    const auto &a=ieri.people;
    int n=int(p.size());
    vector<int> partner(n,-1),durata(n),riposo(n),delta(n);
    set<int> occupati;
    auto civile=[&](int i){return i>1 && !p[i].unit && p[i].roleId!=3;};
    auto offre=[&](int i){
        return civile(i) && p[i].household>=0 && !p[i].displacedDays &&
               p[i].district==p[i].home && p[i].need<=55;
    };
    auto accetta=[&](int i){return civile(i) && p[i].displacedDays>0 && p[i].need>=45;};
    auto abbina=[&](int h,int g,int giorni){
        assert(occupati.insert(p[h].household).second);
        assert(partner[h]==-1 && partner[g]==-1 && p[h].district==p[g].district);
        partner[h]=g;partner[g]=h;durata[h]=durata[g]=giorni;
        delta[h]=2;delta[g]=-2;
        if(giorni==1)++t.inizi;else ++t.proseguono;
    };
    for(int i=0;i<n;++i)riposo[i]=max(0,a[i].hostRest-1);
    // I due partecipanti lasciano insieme il posto se un requisito cade.
    for(int h=0;h<n;++h)if(a[h].hostDelta==2) {
        int g=a[h].hostPartner;
        if(a[h].hostDays<3 && offre(h) && accetta(g) && p[h].district==p[g].district)
            abbina(h,g,a[h].hostDays+1);
        else {
            riposo[h]=riposo[g]=2;
            if(a[h].hostDays==3)++t.limite;else ++t.interruzioni;
            t.rientri+=p[g].displacedDays==0;
        }
    }
    // Per ogni nucleo libero selezioniamo un solo rappresentante. Ordinando
    // offerte e richieste separatamente per centro ricaviamo coppie e priorità.
    map<int,pair<int,int>> minimi;
    using Lista=vector<pair<int,int>>;
    array<Lista,26> offerte,richieste;
    for(int i=0;i<n;++i)if(!riposo[i] && partner[i]<0) {
        if(accetta(i))richieste[p[i].district].emplace_back(-p[i].need,i);
        int nucleo=p[i].household;
        if(offre(i) && !occupati.count(nucleo)){
            pair<int,int> valore{p[i].need,i};
            if(!minimi.count(nucleo) || valore<minimi[nucleo])minimi[nucleo]=valore;
        }
    }
    for(auto [nucleo,x]:minimi)offerte[p[x.second].district].push_back(x);
    for(int d=0;d<26;++d){
        auto &o=offerte[d],&r=richieste[d];
        sort(o.begin(),o.end());sort(r.begin(),r.end());
        for(size_t j=0;j<min(o.size(),r.size());++j)abbina(o[j].second,r[j].second,1);
    }
    array<int,26> saldo{},coppie{};
    for(int i=0;i<n;++i){
        auto &q=oggi.people[i];
        assert(q.activityId==p[i].activityId && q.district==p[i].district && q.displacedDays==p[i].displacedDays);
        assert(q.hostPartner==partner[i] && q.hostDelta==delta[i]);
        assert(q.hostDays==durata[i] && q.hostRest==riposo[i]);
        assert(q.hostTotal==a[i].hostTotal+(partner[i]>=0));
        int dopo=p[i].need+delta[i];
        if(oggi.config.mutual)assert(q.aidBefore==dopo);
        assert(q.need==dopo+q.aidDelta);
        t.insieme+=q.hostDelta && q.aidDelta;
        saldo.at(q.district)+=q.need-p[i].need;
        coppie.at(q.district)+=delta[i]==-2;
    }
    for(int s:saldo)assert(!s);
    if(oggi.day==31 && oggi.config.seed==1994 && !oggi.config.mutual) {
        int d=max_element(coppie.begin(),coppie.end())-coppie.begin();
        cout<<"G31 "<<d<<" "<<oggi.districts[d].name<<" "<<coppie[d]<<" coppie"<<endl;
        for(int i=0;i<n;++i)if(p[i].district==d && delta[i]==2)
            cout<<i<<" "<<p[i].name<<" / "<<partner[i]<<" "<<p[partner[i]].name<<" giorno "<<durata[i]<<endl;
    }
}
void prova(unsigned seme,bool insieme,ostream &csv) {
    auto c=scenario("ospitalita");c.seed=seme;
    assert(c.hosting && c.sandbox && c.contacts && c.households==2);
    if(insieme)c.mutual=c.provenance=c.shifts=c.coordination=true;
    World w(c);Totali t;
    for(int g=2;g<=91;++g){
        World oggi=w;oggi.advance();
        verifica(w,oggi,t);
        w=move(oggi);
    }
    int giorni=0;
    for(const auto &p:w.people)giorni+=p.hostTotal;
    assert(giorni==2*(t.inizi+t.proseguono) && t.inizi && t.proseguono && t.limite && t.interruzioni);
    csv<<seme<<','<<insieme<<','<<t.inizi<<','<<t.proseguono<<','<<t.limite<<','<<t.interruzioni<<','
       <<t.rientri<<','<<t.insieme<<','<<giorni/2<<endl;
}
void archivi() {
    auto c=scenario("ospitalita");
    for(int n=0;n<32;++n){
        c.households=1+(n&1);c.mutual=n&2;c.shifts=n&4;c.provenance=n&8;c.coordination=n&16;
        World w(c);assert(salva(w,"inizio.sav").starts_with("SAO_11 "));
        w.advance(30);assert(w.order(1,2,0));
        auto bytes=salva(w,"prova.sav");
        int id=-1;
        for(int i=0;i<int(w.people.size());++i)if(w.people[i].hostDays==2){id=i;break;}
        assert(id>=0 && bytes.starts_with("SAO_11 "));
        auto domani=w.forecastCivil(id);
        auto f=w.responseOutlook(w.people[id].district);
        World b;b.setEnglish(true);
        assert(b.load((dir/"prova.sav").string()) && b.english && b.config.hosting);
        assert(b.forecastCivil(id)==domani && b.responseOutlook(w.people[id].district)==f);
        b.setEnglish(false);assert(salva(b,"ripresa.sav")==bytes);
        if(n==0){
            for(int k=0;k<6;++k){
                auto err=w;auto &p=err.people[id];
                switch(k){
                    case 0:p.hostPartner=id;break;
                    case 1:p.hostPartner=-1;break;
                    case 2:p.hostDelta=0;break;
                    case 3:p.hostDays=4;break;
                    case 4:p.hostRest=1;break;
                    case 5:p.hostTotal=0;break;
                }
                assert(!err.save((dir/"errore.sav").string()));
            }
            for(size_t lunghezza:{size_t(0),bytes.size()/2,bytes.size()-16}){
                ofstream(dir/"tronco.sav",ios::binary)<<bytes.substr(0,lunghezza);
                assert(!b.load((dir/"tronco.sav").string()));
                assert(salva(b,"intatto.sav")==bytes);
            }
        }
        w.advance(15);b.advance(15);
        assert(salva(w,"diretta.sav")==salva(b,"ripresa.sav"));
    }
    for(string nome:{"sao","crisi","ospedale","controllo","legami","nuclei-controllo","nuclei",
                     "presidi","provenienza","mutuo","turni"}) {
        World w(scenario(nome));w.advance(30);
        auto bytes=salva(w,"precedente.sav");
        assert(!w.config.hosting && !bytes.starts_with("SAO_11 "));
        World b(c);assert(b.load((dir/"precedente.sav").string()) && !b.config.hosting);
        assert(salva(b,"ripresa.sav")==bytes);
    }
    for(string nome:{"sao","legami","crisi"}){
        auto x=scenario(nome);x.hosting=true;
        bool respinto=false;
        try{World err(x);}catch(const invalid_argument &){respinto=true;}
        assert(respinto);
    }
}
}
int main(int argc,char **argv){
    if(argc!=2)return 2;
    dir=argv[1];fs::create_directories(dir);
    ofstream csv(dir/"ospitalita.csv");
    csv<<"seme,combinato,inizi,prosecuzioni,fine_durata,interruzioni,rientri,anche_mutuo,giornate_coppia\n";
    for(unsigned seme=1994;seme<=2001;++seme)for(bool insieme:{false,true})prova(seme,insieme,csv);
    csv.close();assert(csv);
    archivi();
    cout<<"Ospitalità, 16 partite, 32 riprese SAO_11, 11 scenari precedenti e prove negative superate."<<endl;
}
