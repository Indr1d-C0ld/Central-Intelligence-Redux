// CI-50C. Ricostruzione delle offerte e del carico dai bisogni precedenti
// agli scambi e dai soggiorni osservati a partire dal primo giorno.
#include "sim.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <map>
#include <set>
using namespace std;
using namespace ci;
namespace fs=std::filesystem;
namespace {
fs::path dir;
Config leggi(string nome) {
    Config c;string errore;
    assert(readConfig("scenari/"+nome+".cfg",c,errore));
    return c;
}
string salva(const World &w,string nome){
    auto f=dir/nome;
    assert(w.save(f.string()));
    ifstream in(f,ios::binary);
    return string(istreambuf_iterator<char>(in),{});
}
struct Storia {
    vector<int> carico,ultimo;
    long long esiti[5]{};
    int rinnoviAlti=0,cambi=0,altro=0,soglia=0,recuperi=0;
    explicit Storia(size_t n):carico(n),ultimo(n,-1){}
};
void giorno(const World &prima,const World &ora,Storia &storia,ostream *csv=nullptr){
    auto senza=prima;
    senza.config.hostLoad=senza.config.hosting=senza.config.mutual=false;
    senza.advance();
    assert(senza.day==ora.day && senza.rng==ora.rng);
    int n=int(prima.people.size());
    const auto &p=senza.people;
    const auto &ieri=prima.people;
    vector<int> posto(n,-1),durata(n),riposo(n),delta(n),decisione(n),candidato(n,-1);
    auto civile=[&](int i){return i>1 && !p[i].unit && p[i].roleId!=3;};
    auto offre=[&](int i){return civile(i) && p[i].household>=0 && p[i].district==p[i].home
                          && !p[i].displacedDays && p[i].need<=55;};
    auto accetta=[&](int i){return civile(i) && p[i].displacedDays && p[i].need>=45;};
    auto assegna=[&](int h,int g,int giorni){
        int capofila=p[h].household;
        assert(p[h].district==p[g].district && capofila>=0 && decisione[capofila]!=1);
        assert(posto[h]<0 && posto[g]<0 && giorni>0 && giorni<=3);
        posto[h]=g;posto[g]=h;durata[h]=durata[g]=giorni;
        delta[h]=2;delta[g]=-2;
        decisione[capofila]=1;
        if(giorni>1)storia.rinnoviAlti+=storia.carico[capofila]>=4;
        else assert(storia.carico[capofila]<4);
        int precedente=storia.ultimo[capofila];
        storia.cambi+=precedente>=0 && precedente!=h;
        storia.altro+=capofila!=h;
        storia.ultimo[capofila]=h;
    };
    for(int i=0;i<n;++i)riposo[i]=max(0,ieri[i].hostRest-1);
    // I rinnovi non dipendono dal carico. A fine soggiorno il riposo
    // riguarda la coppia appena uscita, non i conviventi rimasti a casa.
    for(int h=0;h<n;++h)if(ieri[h].hostDelta==2){
        int g=ieri[h].hostPartner;
        if(ieri[h].hostDays<3 && offre(h) && accetta(g) && p[h].district==p[g].district)
            assegna(h,g,ieri[h].hostDays+1);
        else riposo[h]=riposo[g]=2;
    }
    using Coda=set<pair<int,int>>;
    array<Coda,26> proposte,domanda;
    for(int i=0;i<n;++i)if(posto[i]<0 && !riposo[i]){
        if(accetta(i))domanda[p[i].district].emplace(-p[i].need,i);
        if(offre(i)){
            int &m=candidato[p[i].household];
            if(m<0 || p[i].need<p[m].need)m=i; // a parità resta il primo
        }
    }
    // Si aggrega per nucleo prima di ordinare i candidati nel distretto.
    for(int i=0;i<n;++i)if(p[i].household==i && !decisione[i]){
        int m=candidato[i];
        if(m<0)decisione[i]=4;
        else if(storia.carico[i]>=4)decisione[i]=2;
        else {
            decisione[i]=3;
            assert(p[m].district==p[i].home);
            proposte[p[i].home].emplace(p[m].need,m);
        }
    }
    for(int d=0;d<26;++d){
        auto r=domanda[d].begin();
        for(auto [bisogno,h]:proposte[d]){
            if(r==domanda[d].end())break;
            assegna(h,r->second,1);++r;
        }
    }
    array<int,26> saldo{},blocchi{};
    for(int i=0;i<n;++i){
        auto &q=ora.people[i];
        assert(q.district==p[i].district && q.activityId==p[i].activityId && q.displacedDays==p[i].displacedDays);
        assert(q.hostPartner==posto[i] && q.hostDelta==delta[i] && q.hostDays==durata[i]);
        assert(q.hostRest==riposo[i] && q.hostTotal==ieri[i].hostTotal+(posto[i]>=0));
        assert(q.need==p[i].need+delta[i]+q.aidDelta);
        if(ora.config.mutual)assert(q.aidBefore==p[i].need+delta[i]);
        saldo[q.district]+=q.need-p[i].need;
        assert(ieri[i].hostLoad==storia.carico[i]);
        if(p[i].household==i){
            int &c=storia.carico[i];
            storia.soglia+=decisione[i]==2 && c==4;
            storia.recuperi+=c==1 && decisione[i]!=1;
            c=clamp(c+(decisione[i]==1?2:-1),0,10);
            ++storia.esiti[decisione[i]];
            if(decisione[i]==2)++blocchi[p[i].home];
            if(csv)*csv<<i<<','<<p[i].home<<','<<c<<','<<decisione[i]<<'\n';
        }
        assert(q.hostChoice==decisione[i] && q.hostLoad==storia.carico[i]);
    }
    for(auto x:saldo)assert(!x);
    if(csv){
        int d=max_element(blocchi.begin(),blocchi.end())-blocchi.begin();
        cout<<"G31 "<<d<<" "<<ora.districts[d].name<<", blocchi "<<blocchi[d]<<endl;
        for(int i=0;i<n;++i)if(p[i].household==i && p[i].home==d)
            cout<<i<<" "<<p[i].name<<" "<<storia.carico[i]<<" "<<decisione[i]<<endl;
    }
}
int coppie(const World &w){
    return count_if(w.people.begin(),w.people.end(),[](auto &p){return p.hostDelta<0;});
}
void serie(unsigned seme,bool insieme,ostream &csv){
    auto c=leggi("carico"),b=leggi("ospitalita");
    assert(c.hostLoad && c.hosting && !b.hostLoad);
    c.seed=b.seed=seme;
    if(insieme){
        c.provenance=c.mutual=c.shifts=c.coordination=true;
        b.provenance=b.mutual=b.shifts=b.coordination=true;
    }
    World ora(c),base(b);
    Storia storia(ora.people.size());
    int normali=0;
    for(auto &p:ora.people)assert(!p.hostChoice && !p.hostLoad);
    for(int g=2;g<=91;++g){
        World prima=ora;
        ora.advance();base.advance();normali+=coppie(base);
        if(g==31 && seme==1994 && !insieme){
            ofstream registro(dir/"verifica.csv",ios::binary);
            registro<<"nucleo,casa,carico,esito\n";
            giorno(prima,ora,storia,&registro);
            registro.close();assert(registro);
        } else giorno(prima,ora,storia);
        for(auto &p:base.people)assert(!p.hostLoad && !p.hostChoice);
    }
    assert(storia.rinnoviAlti && storia.cambi && storia.altro && storia.soglia && storia.recuperi);
    csv<<seme<<','<<insieme<<','<<normali;
    for(int k=1;k<=4;++k)csv<<','<<storia.esiti[k];
    csv<<','<<storia.rinnoviAlti<<','<<storia.cambi<<','<<storia.altro<<','<<storia.soglia<<','<<storia.recuperi<<endl;
}
void soglie(){
    // Due copie sintetiche delle stesse condizioni di G30 differiscono
    // soltanto per il carico imposto ai capifila. Nessuna viene salvata.
    auto c=leggi("carico");World w(c);w.advance(29);
    for(int imposto:{0,3,4,9,10}){
        World prima=w;
        Storia storia(w.people.size());
        for(int i=0;i<int(prima.people.size());++i)if(prima.people[i].household==i)
            prima.people[i].hostLoad=storia.carico[i]=imposto;
        auto poi=prima;poi.advance();
        giorno(prima,poi,storia);
        if(imposto<4)assert(!storia.esiti[2] && storia.esiti[1]);
        else assert(storia.esiti[2] && storia.esiti[1]==storia.rinnoviAlti);
    }
}
// CI-51C. Ripetizione con ordini reali. Ricostruzione delle presenze
// ogni sera e delle disponibilità per domicilio di ciascun nucleo.
LoadDay misura(const World &w,int centro){
    LoadDay lettura;
    set<int> nuclei;
    for(const auto &p:w.people){
        if(p.household>=0 && p.home==centro)nuclei.insert(p.household);
        if(p.displacedDays>0 && p.district==centro){
            ++lettura.displaced;
            lettura.need+=p.need;
            if(p.hostPartner<0)++lettura.unmet;
            else assert(p.hostDelta<0);
        }
    }
    lettura.households=int(nuclei.size());
    for(int id:nuclei){
        const auto &h=w.people.at(id);
        assert(h.home==centro && h.household==id);
        lettura.load+=h.hostLoad;
        lettura.active+=h.hostChoice==1;
        lettura.blocked+=h.hostChoice==2;
        lettura.free+=h.hostChoice==3;
    }
    assert(lettura.active==lettura.displaced-lettura.unmet);
    return lettura;
}
LoadOutlook ripeti(const World &w,int centro,ostream *csv=nullptr){
    LoadOutlook atteso;
    atteso.available=true;
    atteso.days=min(7,1000000-w.day);
    for(int k=0;k<2;++k){
        World copia=w;
        auto &r=atteso.branches[k];
        r.cost=k?w.offer(2,3,centro).cost:0;
        r.available=!k || copia.order(2,3,centro);
        if(!r.available)continue;
        assert(copia.budget==w.budget-r.cost);
        for(int s=0;s<=atteso.days;++s){
            if(s)copia.advance();
            auto &a=r.days[s];
            a=misura(copia,centro);
            assert(copia.day==w.day+s);
            if(csv)*csv<<w.config.seed<<','<<centro<<','<<k<<','<<copia.day<<','
                <<a.households<<','<<a.load<<','<<a.active<<','<<a.blocked<<','<<a.free<<','
                <<a.displaced<<','<<a.unmet<<','<<a.need<<'\n';
        }
    }
    assert(atteso==w.loadOutlook(centro));
    return atteso;
}
void sostegno(){
    ofstream csv(dir/"sostegno.csv",ios::binary);
    csv<<"seme,centro,ramo,giorno,nuclei,carico,attivi,blocchi,liberi,sfollati,scoperti,bisogno\n";
    for(unsigned seme=1994;seme<=2001;++seme){
        auto c=leggi("carico");c.seed=seme;
        World w(c);w.advance(30);
        auto prima=salva(w,"prima.sav");
        for(int d=0;d<26;++d)assert(ripeti(w,d,&csv).branches[1].available);
        assert(prima==salva(w,"dopo.sav"));
    }
    csv.close();assert(csv);
    World w(leggi("carico"));
    auto primo=ripeti(w,2);
    assert(!primo.branches[0].days[0].displaced && primo.branches[1].available);
    assert(World(leggi("ospitalita")).loadOutlook(2)==LoadOutlook{});
    for(int d:{-1,26})assert(w.loadOutlook(d)==LoadOutlook{});
    w.advance(30);
    for(int g:{999993,999997,999999}){
        World fine=w;fine.day=g;ripeti(fine,2);
    }
    World fine=w;fine.day=1000000;assert(fine.loadOutlook(2)==LoadOutlook{});
    World povero=w;povero.budget=0;
    assert(!ripeti(povero,2).branches[1].available);
    assert(w.order(1,2,0));
    assert(ripeti(w,2).branches[1].available);
    assert(w.order(2,3,2));
    assert(!ripeti(w,2).branches[1].available);
    cout<<"Sostegno, 208 centri, 416 alternative, 3328 osservazioni, orizzonte e vincoli verificati."<<endl;
}
void riprese(){
    for(int n=0;n<32;++n){
        auto c=leggi("carico");
        c.households=1+(n&1);c.mutual=n&2;c.shifts=n&4;c.provenance=n&8;c.coordination=n&16;
        World w(c);assert(salva(w,"inizio.sav").starts_with("SAO_12 "));
        w.advance(30);
        assert(w.order(1,2,0));
        string bytes=salva(w,"trenta.sav");
        assert(bytes.starts_with("SAO_12 "));
        World b;b.setEnglish(true);
        assert(b.load((dir/"trenta.sav").string()) && b.english && b.config.hostLoad);
        assert(b.hostingOutlook(0)==w.hostingOutlook(0));
        assert(b.loadOutlook(2)==ripeti(w,2));
        b.setEnglish(false);assert(salva(b,"ripresa.sav")==bytes);
        if(!n){
            int h=-1,m=-1;
            for(int i=0;i<int(w.people.size());++i){
                const auto &p=w.people[i];
                if(p.household==i && p.hostChoice==1)h=i;
                if(p.household>=0 && p.household!=i)m=i;
            }
            assert(h>=0 && m>=0);
            for(int k=0;k<7;++k){
                auto err=w;
                switch(k){
                    case 0:err.people[h].hostLoad=11;break;
                    case 1:err.people[h].hostLoad=-1;break;
                    case 2:err.people[h].hostChoice=5;break;
                    case 3:err.people[h].hostChoice=0;break;
                    case 4:err.people[m].hostChoice=1;break;
                    case 5:err.people[m].hostLoad=1;break;
                    case 6:err.people[h].hostChoice=3;break;
                }
                assert(!err.save((dir/"errore.sav").string()));
            }
            ofstream(dir/"tronco.sav",ios::binary)<<bytes.substr(0,bytes.size()-20);
            assert(!b.load((dir/"tronco.sav").string()) && salva(b,"intatto.sav")==bytes);
        }
        w.advance(15);b.advance(15);
        assert(salva(w,"diretta.sav")==salva(b,"ripresa.sav"));
    }
    for(string nome:{"sao","nuclei","turni","ospitalita"}){
        World old(leggi(nome));old.advance(30);
        auto bytes=salva(old,"precedente.sav");
        assert(!bytes.starts_with("SAO_12 "));
        World w(leggi("carico"));
        assert(w.load((dir/"precedente.sav").string()) && !w.config.hostLoad);
        assert(salva(w,"ripresa.sav")==bytes);
    }
}
}
int main(int argc,char **argv){
    if(argc!=2)return 2;
    dir=argv[1];fs::create_directories(dir);
    sostegno();
    ofstream serieCsv(dir/"serie.csv");
    serieCsv<<"seme,combinato,controllo,ospita,blocchi,libero,indisponibile,rinnovi_alti,cambi_membro,altri_membri,blocchi_a_4,recuperi_a_0\n";
    for(unsigned seme=1994;seme<=2001;++seme)
        for(bool insieme:{false,true})serie(seme,insieme,serieCsv);
    serieCsv.close();assert(serieCsv);
    soglie();riprese();
    cout<<"Carico, 16 confronti, 5 casi sintetici, 32 riprese SAO_12 e continuità con SAO_11 superati."<<endl;
}
