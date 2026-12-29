// CI-29C. Le decisioni vengono registrate anche compilando con CI29_BASE
// contro il modello di v0.5.0, privo delle previsioni individuali.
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
string salva(const World &w,fs::path file) {
    assert(w.save(file.string()));
    ifstream in(file,ios::binary);
    return string(istreambuf_iterator<char>(in),{});
}
#ifndef CI29_BASE
array<int,13> ragioni{};
int previsioni=0;
void verifica(const World &oggi,const World &domani,int i) {
    const auto &p=oggi.people[i],&q=domani.people[i];
    const auto f=oggi.forecastCivil(i);
    assert(f.available && f.day==domani.day && f.origin==p.district);
    assert(f.destination==q.district && f.activity==q.activityId && f.origin==q.previous);
    assert(f.need==p.need && f.fear==p.fear && f.drive==p.drive && f.displacedDays==p.displacedDays);
    // Numero deterministico del singolo, canale di mobilità 33.
    unsigned x=oggi.config.seed+domani.day*2654435761u+i*3266489917u+33u*668265263u;
    x=(x^(x>>16))*0x7feb352du;
    x=(x^(x>>15))*0x846ca68bu;
    assert(f.roll==int((x^(x>>16))%100));
    // Ricostruzione delle precedenze usando il contesto dopo le missioni.
    int motivo=-1;
    const int r=p.roleId;
    if(p.displacedDays) {
        const int correzione=q.returnBias+(oggi.config.households==2?q.householdBias:0);
        assert(f.bias==correzione);
        const bool normale=f.homeTension<55 && f.homeSupply>30 && f.homeServices>35;
        motivo=normale && f.roll<25+correzione?0:f.returnAid && f.roll<38+correzione?1:
               !normale && !f.returnAid?2:3;
        assert((q.displacedDays==0)==(motivo<=1));
    } else if((p.need+p.fear>110 || f.damage>55) && f.roll<p.drive/5)
        motivo=q.displacedDays?4:5;
    else if(r==2 || r==5 || r==22) motivo=6;
    else if(f.curfew && r!=17) motivo=7;
    else if((r==15 || r==14 || r==4 || r==19) && f.strike) motivo=8;
    else if(p.need>68 && f.roll<55) motivo=9;
    else motivo=domani.day%7==0?10:f.roll<16?11:12;
    assert(f.reason==motivo);
    ++ragioni.at(motivo); ++previsioni;
    if(i==21 && oggi.day==61 && oggi.config.provenance) {
        cout<<p.name<<" G61 "<<oggi.districts[p.district].name<<" -> "
            <<domani.districts[q.district].name<<" attività "<<f.activity<<" motivo "<<motivo
            <<" tiro "<<f.roll<<" correzione "<<f.bias<<" sfollato da "<<f.displacedDays
            <<" giorni, aiuti "<<f.returnAid<<" tensione "<<f.homeTension
            <<" rifornimenti "<<f.homeSupply<<" servizi "<<f.homeServices<<endl;
    }
}
#endif
void prova(const string &nome,const fs::path &dir,ostream &scelte) {
    Config c;string errore;
    assert(readConfig("scenari/"+nome+".cfg",c,errore));
    World w(c);
#ifndef CI29_BASE
    for(int id:{-1,0,1,9,int(w.people.size())}) assert(!w.forecastCivil(id).available);
    auto fine=w;fine.day=1000000;assert(!fine.forecastCivil(21).available);
#endif
    for(int g=1;g<=90;++g) {
        if(g==1 && nome!="provenienza") assert(w.order(1,2,0));
        auto dopo=w;
        dopo.advance();
        assert(dopo.day==g+1);
        array<bool,24> visto{};
        for(int i=2;i<int(w.people.size());++i) {
            const auto &p=w.people[i],&q=dopo.people[i];
            if(p.unit || p.roleId==3) continue;
            scelte<<nome<<','<<g+1<<','<<i<<','<<q.previous<<','<<q.district<<','<<q.activityId<<','<<q.displacedDays<<'\n';
#ifndef CI29_BASE
            if(i==21 || !visto.at(q.activityId) || i==int((g*47)%w.people.size())) verifica(w,dopo,i);
            visto.at(q.activityId)=true;
#endif
        }
        if(g==1 || g==61) {
            auto path=dir/(nome+"-"+to_string(g)+".sav");
            auto stato=salva(w,path);
#ifndef CI29_BASE
            auto f=w.forecastCivil(21);
            assert(stato==salva(w,dir/"riletto.sav"));
            World copia(c);copia.setEnglish(true);
            assert(copia.load(path.string()) && copia.english && copia.forecastCivil(21)==f);
            copia.advance();copia.setEnglish(false);
            assert(salva(copia,dir/"ripresa.sav")==salva(dopo,dir/"diretta.sav"));
            assert(copia.forecastCivil(21)==dopo.forecastCivil(21));
#endif
        }
        w=move(dopo);
    }
    salva(w,dir/(nome+"-91.sav"));
}
}
int main(int argc,char **argv) {
    if(argc!=2) return 2;
    fs::path dir=argv[1];
    fs::create_directories(dir);
    ofstream scelte(dir/"scelte.csv");
    scelte<<"scenario,giorno,id,partenza,arrivo,attivita,giorni_sfollato\n";
    for(string nome:{"crisi","legami","nuclei","presidi","provenienza"}) prova(nome,dir,scelte);
    scelte.close(); assert(scelte);
#ifndef CI29_BASE
    World campagna;
    assert(!campagna.forecastCivil(21).available);
    cout<<previsioni<<" previsioni su 585000 decisioni. Frequenze per motivo da 0 a 12";
    for(int n:ragioni) cout<<" "<<n;
    cout<<endl;
#endif
}
