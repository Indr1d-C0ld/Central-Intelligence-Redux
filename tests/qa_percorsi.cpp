// CI-14C. Ricostruzione delle partenze dai cambiamenti di posizione giornalieri.
// Nessuna decisione viene imposta al modello. Il dato atteso non usa il suo registro.
#include "sim.hpp"
#include <algorithm>
#include <cassert>
#include <filesystem>
#include <fstream>
#include <iostream>

namespace {
using namespace ci;
namespace fs = std::filesystem;
const fs::path dati = "qa/prove/ci14c";
std::string salva(const World &w, const std::string &nome) {
    auto path = dati / nome;
    assert(w.save(path.string()));
    std::ifstream file(path, std::ios::binary);
    std::string s(std::istreambuf_iterator<char>(file), {});
    assert(s.starts_with(w.config.contacts ? "SAO_5 " : "SAO_3 "));
    return s;
}
Config scenario(std::string nome) {
    Config c;
    std::string err;
    assert(readConfig("scenari/" + nome + ".cfg", c, err));
    return c;
}
void osserva() {
    int partenze=0, fuoriCasa=0, rientri=0, rimossi=0;
    for(unsigned seme=1994; seme<2002; ++seme) {
        auto c=scenario("legami");
        c.seed=seme;
        World w(c);
        assert(w.journalStart==1);
        salva(w,"giorno1.sav");
        std::vector<std::vector<Evacuation>> serie(w.people.size());
        std::vector<int> ieri, giorni(w.people.size());
        for(const auto &p:w.people) {
            assert(!p.displacedDays && p.evacuations.empty() && !p.earlierEvacuations);
            ieri.push_back(p.district);
        }
        int totale=0, primoTaglio=0;
        for(int g=2; g<=366; ++g) {
            w.advance();
            int oggi=0, durate=0, omesse=0;
            for(size_t i=0; i<w.people.size(); ++i) {
                const auto &p=w.people[i];
                auto &e=serie[i];
                const bool attivo=!e.empty() && e.back().returned==0;
                if(p.displacedDays>0) {
                    assert(!p.unit);
                    if(!attivo) {
                        assert(ieri[i]!=p.district);
                        e.push_back({g,ieri[i],p.district,0});
                        ++partenze;
                        fuoriCasa+=ieri[i]!=p.home;
                        if(e.size()>4) {
                            ++rimossi;
                            if(!primoTaglio) primoTaglio=g;
                        }
                    }
                    assert(p.district==e.back().shelter && p.displacedDays==g-e.back().departed+1);
                    ++oggi;
                    ++giorni[i];
                } else if(attivo) {
                    assert(p.district==p.home);
                    e.back().returned=g;
                    ++rientri;
                }
                ieri[i]=p.district;
                assert(p.earlierEvacuations==(e.size()>4));
                assert(p.evacuations.size()==std::min(e.size(),size_t(4)));
                assert(std::equal(p.evacuations.rbegin(),p.evacuations.rend(),e.rbegin()));
                int durata=0;
                for(size_t j=0; j<e.size(); ++j) {
                    int n=(e[j].returned?e[j].returned:g+1)-e[j].departed;
                    if(j+4<e.size()) omesse+=n;
                    else durata+=n;
                }
                assert(durata<=giorni[i]);
                if(e.size()<=4) assert(durata==giorni[i]);
                durate+=durata;
            }
            totale+=oggi;
            assert(w.history.back().displaced==oggi && totale==durate+omesse);
            assert(displacement(w,1).personDays==totale);
            if(seme==1994 && g==61) {
                const auto &e=w.people.at(21).evacuations.back();
                assert(e.departed==21 && e.shelter==9 && !e.returned);
                std::cout<<"Fabio G61, origine "<<e.origin<<" e rifugio "<<e.shelter<<" dal G"<<e.departed<<".\n";
            }
        }
        auto stato=salva(w,"anno.sav");
        World r;
        assert(r.load((dati/"anno.sav").string()) && stato==salva(r,"riletto.sav"));
        std::cout<<seme<<" | giorni-persona "<<totale<<" | prima quinta partenza G"<<primoTaglio<<'\n';
    }
    assert(rimossi && rientri && fuoriCasa);
    std::cout<<partenze<<" partenze, "<<fuoriCasa<<" fuori casa, "<<rientri<<" rientri, "<<rimossi<<" episodi rimossi.\n";
}
void migra(const fs::path &precedente) {
    World w;
    w.setEnglish(true);
    assert(w.load(precedente.string()) && w.config.contacts && w.english && w.day==61 && w.journalStart==61);
    assert(w.rng==2204358120u && w.people.at(21).name=="Fabio Cruz");
    int attivi=0;
    for(const auto &p:w.people) {
        assert(!p.earlierEvacuations);
        if(!p.displacedDays) { assert(p.evacuations.empty()); continue; }
        ++attivi;
        assert(p.evacuations.size()==1);
        const auto &e=p.evacuations.front();
        assert(e.origin==-1 && !e.returned && e.shelter==p.district && e.departed==62-p.displacedDays);
    }
    assert(attivi==w.history.back().displaced);
    auto stato=salva(w,"importato.sav");
    World ripresa;
    ripresa.setEnglish(false);
    assert(ripresa.load((dati/"importato.sav").string()) && !ripresa.english);
    ripresa.setEnglish(true);
    assert(stato==salva(ripresa,"ripreso.sav"));
    ripresa.setEnglish(false);
    ripresa.advance(2);
    const auto &p=ripresa.people.at(21);
    const auto &e=p.evacuations.at(0);
    assert(ripresa.journalStart==61 && !p.displacedDays && p.district==0 && e.origin==-1 &&
           e.departed==21 && e.shelter==9 && e.returned==63);
    ripresa.advance(28);
    World riferimento(scenario("legami"));
    riferimento.advance(90);
    // Confronta l'intero stato persistente di due partite con copertura diversa,
    // normalizzando esclusivamente i registri prima del confronto.
    assert(ripresa.journalStart==61 && riferimento.journalStart==1);
    riferimento.journalStart=61;
    for(size_t i=0;i<ripresa.people.size();++i) {
        riferimento.people[i].evacuations=ripresa.people[i].evacuations;
        riferimento.people[i].earlierEvacuations=ripresa.people[i].earlierEvacuations;
    }
    assert(salva(riferimento,"intera.sav")==salva(ripresa,"migrata.sav"));
    std::cout<<"SAO_4 G61, "<<attivi<<" episodi importati, SAO_5 EN → IT, rientro di Fabio G63, stato G91 invariato.\n";
}
} // namespace
int main(int argc,char **argv) {
    fs::create_directories(dati);
    for(std::string nome:{"sao","crisi"}) {
        World w(scenario(nome));
        w.advance(90);
        for(const auto &p:w.people) assert(!p.earlierEvacuations && p.evacuations.empty());
        salva(w,nome+".sav");
    }
    osserva();
    if(argc>1) migra(argv[1]);
}
