// CI-34C. L'elenco dei contributi viene ricostruito alla chiusura del
// giorno partendo dalle posizioni effettive e dalle attività individuali.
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
int visite=0;
array<int,4> massimi{};
Config scenario(const string &nome,unsigned seed=1994) {
    Config c;string errore;
    assert(readConfig("scenari/"+nome+".cfg",c,errore));
    c.seed=seed;
    return c;
}
int settore(int ruolo) {
    switch(ruolo) {
        case 14: case 16: case 19: return 0;
        case 13: case 17: return 1;
        case 12: return 2;
        case 8: case 9: return 3;
        case 10: return 4;
        default: return -1;
    }
}
array<WorkSummary,26> misura(const World &w) {
    array<WorkSummary,26> lista{};
    const auto rng=w.rng;
    // Si percorre la popolazione in ordine inverso e si sovrascrive
    // il riferimento ad ogni incontro per ottenere l'indice minimo.
    for(int i=int(w.people.size())-1;i>=0;--i) {
        const auto &p=w.people[i];
        auto &x=lista.at(p.district);
        ++x.population;
        x.displaced+=p.displacedDays>0;
        int k=settore(p.roleId);
        if(k==-1) continue;
        ++x.present[k];
        if(p.displacedDays || p.activityId==0 || p.activityId==8) continue;
        ++x.active[k];
        x.firstActive[k]=i;
    }
    for(int d=0;d<26;++d) {
        auto &s=lista[d];
        s.available=true;
        const auto &a=s.active;
        s.foodTerm=a[0]<5?a[0]:5;
        s.healthTerm=a[1]<4?a[1]:4;
        s.rumorTerm=a[2]<5?-2*a[2]:-10;
        s.tensionTerm=a[3]*a[4]<8?a[3]*a[4]:8;
        assert(s.population==w.districts[d].population && s.displaced==w.districts[d].displaced);
        assert(w.workSummary(d)==s);
        ++visite;
        massimi[0]+=s.foodTerm==5;massimi[1]+=s.healthTerm==4;
        massimi[2]+=s.rumorTerm==-10;massimi[3]+=s.tensionTerm==8;
    }
    assert(w.rng==rng);
    return lista;
}
string salva(const World &w,const string &nome) {
    assert(w.save((dir/nome).string()));
    ifstream in(dir/nome,ios::binary);
    return string(istreambuf_iterator<char>(in),{});
}
void ripresa(const string &nome,bool en) {
    auto c=scenario(nome);
    World a(c);a.setEnglish(en);a.advance(60);
    assert(a.order(1,2,0));
    const auto prima=salva(a,"prima.sav");
    auto origine=misura(a);
    assert(prima==salva(a,"dopo.sav"));
    World b(c);b.setEnglish(!en);
    assert(b.load((dir/"prima.sav").string()) && b.english!=en);
    assert(misura(b)==origine);
    a.advance();b.advance();
    assert(misura(a)==misura(b));
    b.setEnglish(en);
    assert(salva(a,"diretta.sav")==salva(b,"ripresa.sav"));
}
void estremi() {
    World campagna;
    campagna.advance();
    assert(campagna.workSummary(0)==WorkSummary{});
    World w(scenario("provenienza"));
    assert(w.workSummary(0)==WorkSummary{});
    w.advance();
    for(int d:{-1,26}) assert(w.workSummary(d)==WorkSummary{});
    w.day=1000000;assert(w.workSummary(0).available);
    // Mondo sintetico: cinque gruppi di dieci persone a domicilio diverso.
    // Una in sciopero, una a riposo e una sfollata per gruppo.
    for(auto &p:w.people) p.district=0;
    for(int k=0;k<5;++k) for(int j=0;j<10;++j) {
        auto &p=w.people[100+10*k+j];
        p.home=0;p.district=9;
        p.roleId=array{14,17,12,8,10}[k];
        p.activityId=j==0?8:j==1?0:2;
        p.displacedDays=j==2;
    }
    w.districts[9].population=50;w.districts[9].displaced=5;
    auto s=w.workSummary(9);
    assert(s.population==50 && s.displaced==5);
    for(int k=0;k<5;++k)
        assert(s.present[k]==10 && s.active[k]==7 && s.firstActive[k]==103+k*10);
    assert(s.foodTerm==5 && s.healthTerm==4 && s.rumorTerm==-10 && s.tensionTerm==8);
    w.districts[8].population=w.districts[8].displaced=0;
    WorkSummary vuoto;vuoto.available=true;
    assert(w.workSummary(8)==vuoto);
}
}
int main(int argc,char **argv) {
    if(argc!=2) return 2;
    dir=argv[1];fs::create_directories(dir);
    estremi();
    for(unsigned seme=1994;seme<=2001;++seme) {
        World w(scenario("provenienza",seme));
        for(int g=2;g<=91;++g) {
            w.advance();
            auto elenco=misura(w);
            if(seme==1994 && g==61) {
                const auto &s=elenco[9];
                cout<<"G61 Los Verado, presenti "<<s.population<<" sfollati "<<s.displaced<<"\n";
                for(int k=0;k<5;++k) {
                    const int id=s.firstActive[k];
                    cout<<k<<" presenti "<<s.present[k]<<" attivi "<<s.active[k]<<" primo "<<id
                        <<" "<<(id<0?"-":w.people[id].name)<<"\n";
                }
                cout<<"Termini "<<s.foodTerm<<" "<<s.healthTerm<<" "<<s.rumorTerm<<" "<<s.tensionTerm<<endl;
            }
        }
    }
    assert(visite==18720);
    cout<<visite<<" chiusure, limiti raggiunti "<<massimi[0]<<" "<<massimi[1]<<" "
        <<massimi[2]<<" "<<massimi[3]<<endl;
    for(auto nome:{"crisi","legami","nuclei","presidi","provenienza","mutuo"})
        for(bool en:{false,true}) ripresa(nome,en);
    cout<<"Lavoro locale, esclusioni, limiti, dodici riprese bilingui e ordini pendenti verificati.\n";
}
