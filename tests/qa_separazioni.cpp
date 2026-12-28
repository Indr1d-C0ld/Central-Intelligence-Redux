// CI-17C. Ogni distretto occupa un bit. La fotografia della sera usa
// i soli dati individuali e non legge né il registro né i contatori di gioco.
#include "sim.hpp"
#include <algorithm>
#include <array>
#include <bit>
#include <cassert>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <numeric>

namespace {
using namespace ci;
namespace fs=std::filesystem;
using std::string;
const fs::path dati="qa/prove/ci17c";
struct Gruppo {
    unsigned basi=0;
    int membri=0;
    bool aCasa=false;
    bool separato() const { return std::popcount(basi)>1; }
    bool operator==(const Gruppo &) const =default;
};
using Foto=std::vector<Gruppo>;
int pendolari=0,parziali=0,rifugi=0;
std::array<bool,5> taglie{};
Foto fotografia(const World &w,bool inversa=false) {
    Foto f(w.people.size());
    for(size_t j=0;j<w.people.size();++j) {
        const auto &p=w.people[inversa?w.people.size()-j-1:j];
        if(p.household<0) continue;
        auto &g=f.at(p.household);
        const int base=p.displacedDays?p.district:p.home;
        g.basi|=1u<<base;
        g.aCasa|=base==p.home;
        g.membri++;
        if(!p.displacedDays && p.district!=p.home) ++pendolari;
    }
    for(auto g:f) if(g.membri) {
        assert(g.membri>=2 && g.membri<=4);
        taglie.at(g.membri)=true;
    }
    return f;
}
int conta(const Foto &f) {
    return std::count_if(f.begin(),f.end(),[](auto g){return g.separato();});
}
void saldo(const Separation &s) {
    assert(s.final==s.initial+s.starts-s.home-s.shelter);
    assert(s.groupDays==s.groups*s.days && s.separatedDays>=0 && s.separatedDays<=s.groupDays);
    assert(s.final>=0 && s.final<=s.groups && s.initial>=0 && s.initial<=s.groups);
}
Separation attesa(World &w,int durata,Policy politica) {
    auto ieri=fotografia(w);
    assert(ieri==fotografia(w,true));
    Separation s;
    s.groups=std::count_if(ieri.begin(),ieri.end(),[](auto g){return g.membri!=0;});
    s.initial=s.final=conta(ieri);
    for(int k=0;k<durata;k++) {
        simulate(w,1,politica);
        auto oggi=fotografia(w);
        if(k+1==durata) assert(oggi==fotografia(w,true));
        for(size_t i=0;i<oggi.size();i++) if(oggi[i].membri) {
            assert(oggi[i].membri==ieri[i].membri);
            const bool prima=ieri[i].separato(),dopo=oggi[i].separato();
            if(!prima && dopo) ++s.starts;
            if(prima && !dopo) {
                if(oggi[i].aCasa) ++s.home;
                else { ++s.shelter; ++rifugi; }
            }
            if(prima && dopo && !ieri[i].aCasa && oggi[i].aCasa) ++parziali;
        }
        ++s.days;
        s.groupDays+=s.groups;
        s.final=conta(oggi);
        s.separatedDays+=s.final;
        saldo(s);
        ieri=std::move(oggi);
    }
    saldo(s);
    return s;
}
string salva(const World &w,string nome) {
    auto file=dati/nome;
    assert(w.save(file.string()));
    std::ifstream in(file,std::ios::binary);
    string bytes(std::istreambuf_iterator<char>(in),{});
    assert(bytes.starts_with("SAO_6 "));
    return bytes;
}
void identici(const World &a,const World &b) {
    assert(a.rng==b.rng && a.day==b.day);
    assert(salva(a,"senza.sav")==salva(b,"con.sav"));
}
void confronta(World iniziale,int giorni,Policy politica,bool ripresa,std::ostream *tabella=nullptr) {
    World giornoPerGiorno=iniziale, intera=iniziale, senza=iniziale;
    const auto atteso=attesa(giornoPerGiorno,giorni,politica);
    Separation s{1,2,3,4,5,6,7,8,9};
    simulate(intera,giorni,politica,&s);
    assert(s==atteso);
    simulate(senza,giorni,politica);
    identici(senza,intera);
    identici(giornoPerGiorno,intera);
    if(tabella) *tabella<<intera.config.households<<','<<intera.config.seed<<','<<int(politica)<<','
        <<s.groups<<','<<s.days<<','<<s.initial<<','<<s.final<<','<<s.starts<<','<<s.home<<','
        <<s.shelter<<','<<s.separatedDays<<','<<s.groupDays<<'\n';
    if(!ripresa) return;
    const int taglio=giorni/2;
    Separation a,b,zero{1,2,3,4,5,6,7,8,9};
    simulate(iniziale,taglio,politica,&a);
    auto stato=salva(iniziale,"confine.sav");
    World riaperta;
    riaperta.setEnglish(true);
    assert(riaperta.load((dati/"confine.sav").string()) && riaperta.english);
    riaperta.setEnglish(false);
    assert(stato==salva(riaperta,"riaperta.sav"));
    simulate(riaperta,0,politica,&zero);
    Separation attesaZero{};
    attesaZero.groups=a.groups;
    attesaZero.initial=attesaZero.final=a.final;
    assert(zero==attesaZero && stato==salva(riaperta,"zero.sav"));
    simulate(riaperta,giorni-taglio,politica,&b);
    saldo(a); saldo(b);
    assert(a.final==b.initial && a.initial==s.initial && b.final==s.final);
    assert(a.groups==s.groups && b.groups==s.groups && a.days+b.days==s.days);
    assert(a.starts+b.starts==s.starts && a.home+b.home==s.home && a.shelter+b.shelter==s.shelter);
    assert(a.groupDays+b.groupDays==s.groupDays && a.separatedDays+b.separatedDays==s.separatedDays);
    identici(riaperta,intera);
}
Config scenario(const string &nome) {
    Config c;
    string err;
    assert(readConfig("scenari/"+nome+".cfg",c,err));
    return c;
}
void casi(int modo) {
    auto c=scenario(modo==1?"nuclei-controllo":"nuclei");
    // Una sola persona rientra, ma il gruppo resta su più basi.
    World fabio(c);
    fabio.advance(59);
    int id=fabio.people.at(21).household;
    assert(std::popcount(fotografia(fabio)[id].basi)==3);
    World domani=fabio;
    domani.advance();
    assert(std::popcount(fotografia(domani)[id].basi)==(modo==1?3:2));
    confronta(fabio,1,Policy::Observe,true);
    // Rita vive con gli altri due nello stesso rifugio fino a G25.
    // Al G26 si apre un solo episodio anche se due membri rientrano.
    c.seed=1999;
    World rita(c);
    rita.advance(24);
    id=rita.people.at(690).household;
    auto prima=fotografia(rita)[id];
    assert(!prima.separato() && !prima.aCasa && prima.membri==3);
    domani=rita;
    domani.advance();
    assert(fotografia(domani)[id].separato());
    assert(!domani.people.at(693).displacedDays && domani.people.at(717).displacedDays);
    confronta(rita,1,Policy::Observe,true);
    for(int n:{8,128}) {
        c.density=n;
        World w(c);
        confronta(w,0,Policy::Observe,true);
        confronta(w,7,Policy::Relief,true);
    }
}
} // namespace
int main() {
    fs::create_directories(dati);
    fs::create_directories("qa/esiti");
    setEnglish(false);
    std::ofstream tabella("qa/esiti/separazioni.csv");
    assert(tabella);
    tabella<<"modalita,seme,politica,nuclei,giorni,iniziali,finali,inizi,riuniti_casa,riuniti_rifugio,giorni_separati,giorni_nucleo\n";
    for(auto nome:{"sao","crisi","legami"}) {
        World w(scenario(nome));
        Separation assente{1,2,3,4,5,6,7,8,9};
        simulate(w,7,Policy::Observe,&assente);
        assert(assente==Separation{});
        assert(!compareSeparations(w.config,7,1,(dati/"assente.csv").string()));
    }
    for(int modo:{1,2}) {
        casi(modo);
        auto c=scenario(modo==1?"nuclei-controllo":"nuclei");
        for(unsigned seme=1994;seme<=2001;++seme) {
            c.seed=seme;
            for(int p=0;p<4;++p)
                confronta(World(c),90,Policy(p),seme==1994,&tabella);
        }
        c.seed=1994;
        World w(c);
        w.advance(60);
        assert(conta(fotografia(w))>0 && w.order(0,0,1));
        for(int p=0;p<4;++p) confronta(w,30,Policy(p),true);
        World lunga(c);
        lunga.advance(365);
        assert(std::any_of(lunga.people.begin(),lunga.people.end(),[](const auto &p){return p.earlierEvacuations;}));
        confronta(lunga,30,Policy::Observe,true);
    }
    assert(taglie[2] && taglie[3] && taglie[4] && pendolari && parziali && rifugi);
    std::cout<<"Separazioni | 2 modi, 8 semi, 4 politiche | 64 finestre da 90 giorni verificate.\n"
             <<"Pendolari, 2–4 membri, rientri parziali, rifugi comuni, giorni zero, densità 8 e 128, "
             <<"ripresa SAO_6, ordini pendenti e archivi identici.\n";
}
