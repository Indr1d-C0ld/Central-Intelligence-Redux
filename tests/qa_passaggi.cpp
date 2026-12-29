// CI-40C. Registro indipendente, costruito leggendo lo stato del mondo dopo
// ogni avanzamento. I cambi sono individuati dal lato che governa.
#include "sim.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <map>
#include <tuple>
using namespace ci;
using namespace std;
namespace fs=std::filesystem;
namespace {
fs::path dir;
int controlli=0,righe=0,assenti=0;
Config cfg(string nome,unsigned seme=1994) {
    Config c;string errore;
    assert(readConfig("scenari/"+nome+".cfg",c,errore));
    c.seed=seme;
    return c;
}
auto valori(const Stats &s) {
    return tie(s.day,s.support,s.tension,s.services,s.rumors,s.displaced,s.legitimacy,
               s.budget,s.pacts,s.transitions,s.bySite,s.trade,s.trust,s.civilian);
}
string leggi(const string &nome) {
    ifstream in(dir/nome,ios::binary);
    assert(in.good());
    return string(istreambuf_iterator<char>(in),{});
}
string salva(const World &w,const string &nome) {
    assert(w.save((dir/nome).string()));
    return leggi(nome);
}
Stats misura(const World &w) {
    Stats s{};
    s.day=w.day;
    s.budget=w.budget;
    s.trust=w.trust;
    s.civilian=w.oppositionRules;
    s.transitions=w.transitions;
    s.legitimacy=w.legitimacy;
    s.trade=w.trade;
    s.bySite=w.stats().bySite;
    for(const auto &p:w.people){
        s.support+=p.loyalty;
        s.displaced+=p.displacedDays>0;
    }
    for(const auto &d:w.districts){
        s.services+=d.services;
        s.tension+=d.tension;
        s.rumors+=d.rumors;
        s.pacts+=d.pact;
    }
    s.support/=int(w.people.size());
    s.services/=26;s.tension/=26;s.rumors/=26;
    return s;
}
void verifica(const World &w,const map<int,Stats> &registro,const vector<int> &cambi) {
    unsigned rng=w.rng;
    int g=w.day,crediti=w.budget;
    const auto passaggi=w.handovers();
    assert(w.rng==rng && w.day==g && w.budget==crediti);
    assert(passaggi.size()==cambi.size());
    ++controlli;
    for(size_t n=0;n<passaggi.size();++n) {
        const auto &h=passaggi[n];
        int cambio=cambi[cambi.size()-1-n];
        for(int i=0;i<4;++i) {
            int giorno=cambio+array{-1,0,7,30}[i];
            auto it=registro.find(giorno);
            if(it==registro.end()) {
                assert(h.rows[i].day==0);
                assert(i>=2);
                ++assenti;
            } else {
                assert(valori(h.rows[i])==valori(it->second));
                ++righe;
            }
        }
    }
}
void osserva(unsigned seme) {
    World w(cfg("turni",seme));
    w.setEnglish(seme%2);
    vector<int> cambi;
    map<int,Stats> registro;
    for(int g=1;g<=121;++g) {
        if(g>1)w.advance();
        assert(w.day==g);
        registro[g]=misura(w);
        if(g>1 && registro[g-1].civilian!=w.oppositionRules)cambi.push_back(g);
        assert(w.transitions==int(cambi.size()));
        verifica(w,registro,cambi);
        if(seme==1994 && g==82) {
            const auto v=w.handovers();
            assert(v.size()==2 && v[0].rows[1].day==75 && v[0].rows[2].day==82 && !v[0].rows[3].day);
            cout<<"G82, prima scheda G75, seconda G44. Giorno, civile, servizi, tensione, sfollati, legittimità\n";
            for(const auto &s:v[1].rows)
                cout<<s.day<<" "<<s.civilian<<" "<<s.services<<" "<<s.tension<<" "
                    <<s.displaced<<" "<<s.legitimacy<<endl;
            assert(v[1].rows[1].day==44 && v[1].rows[1].legitimacy==58);
        }
    }
}
Stats riga(int giorno,int conteggio) {
    Stats s{};
    s.day=giorno;s.transitions=conteggio;s.civilian=conteggio%2;
    s.services=giorno%101;
    return s;
}
void margini() {
    World w(cfg("turni"));
    w.history.clear();w.day=82;w.transitions=11;
    assert(w.handovers().empty());
    // Il totale include i passaggi non più documentati. G51 manca,
    // ma G74 è disponibile e contiene un ulteriore passaggio.
    w.history={riga(43,9),riga(44,10),riga(45,10),riga(46,11),riga(52,11),riga(74,11),riga(82,11)};
    auto v=w.handovers();
    assert(v.size()==2 && v[0].rows[1].day==46 && v[1].rows[1].day==44);
    assert(!v[1].rows[2].day && v[1].rows[3].day==74 && v[1].rows[3].transitions==11);
    assert(!v[0].rows[2].day && !v[0].rows[3].day);
    w.history.erase(w.history.begin());
    assert(w.handovers().size()==1 && w.handovers().front().rows[1].day==46);
    w.history={riga(42,9),riga(44,10)};
    assert(w.handovers().empty());
    w.history={riga(43,7),riga(44,10)};
    assert(w.handovers().empty());
    w.history={riga(43,9),riga(44,10)};
    w.history.back().civilian=1;
    assert(w.handovers().empty());
    w.history.back().civilian=0;w.history.back().transitions=9;
    assert(w.handovers().empty());
    w.history={riga(43,9),riga(44,10),riga(44,10)};
    assert(w.handovers().empty());
    w.history={riga(43,9),riga(44,10),riga(51,10),riga(51,10),riga(74,10)};
    v=w.handovers();
    assert(v.size()==1 && !v[0].rows[2].day && v[0].rows[3].day==74);
    w.day=50;v=w.handovers();
    assert(v.size()==1 && !v[0].rows[2].day && !v[0].rows[3].day);
    w.day=43;assert(w.handovers().empty());
    w.day=82;w.history={riga(43,9),riga(44,10),riga(41,9)};
    assert(w.handovers().empty());
    // Cronologia sintetica con passaggi quotidiani, fino al limite.
    w.day=1000000;w.transitions=7300;w.history.clear();
    for(int i=1;i<=7300;++i) w.history.push_back(riga(w.day-7300+i,i));
    v=w.handovers();
    assert(v.size()==7299 && v[0].rows[1].day==1000000 && !v[0].rows[2].day);
    assert(v[7].rows[2].day==1000000 && v[30].rows[3].day==1000000);
    assert(v.back().rows[0].day==992701 && v.back().rows[1].day==992702);
    w.config.sandbox=false;
    assert(w.handovers().empty());
}
void ripresa(string nome,bool en) {
    World w(cfg(nome));w.setEnglish(en);w.advance(81);
    assert(w.order(2,3,18));
    const auto prima=salva(w,"prima.sav");
    if(nome=="turni")assert(prima.starts_with("SAO_10 "));
    assert(w.csv((dir/"prima.csv").string()));
    const auto v=w.handovers();
    assert(prima==salva(w,"dopo.sav"));
    assert(w.csv((dir/"dopo.csv").string()) && leggi("prima.csv")==leggi("dopo.csv"));
    World b;b.setEnglish(!en);
    assert(b.load((dir/"prima.sav").string()) && b.english!=en);
    const auto ripresi=b.handovers();
    assert(ripresi.size()==v.size());
    for(size_t j=0;j<v.size();++j)for(int k=0;k<4;++k)
        assert(valori(v[j].rows[k])==valori(ripresi[j].rows[k]));
    b.advance(30);w.advance(30);b.setEnglish(en);
    assert(salva(b,"ripresa.sav")==salva(w,"diretta.sav"));
}
}
int main(int argc,char **argv) {
    if(argc!=2)return 2;
    dir=argv[1];fs::create_directories(dir);
    for(unsigned seme=1994;seme<=2001;++seme)osserva(seme);
    cout<<controlli<<" letture, "<<righe<<" righe verificate, "<<assenti<<" righe non maturate."<<endl;
    margini();
    for(auto nome:{"crisi","legami","nuclei","presidi","provenienza","mutuo","turni"})
        for(bool en:{false,true})ripresa(nome,en);
    cout<<"Lacune, passaggi ravvicinati, 7300 righe, campagna, CSV e 14 riprese bilingui verificati."<<endl;
}
