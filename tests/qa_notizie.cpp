// CI-27C. Studio accoppiato delle notizie. Si osservano le chiusure
// giornaliere senza invocare previsioni, tracce o riepiloghi del gioco.
#include "sim.hpp"
#include <algorithm>
#include <array>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>
using namespace ci;
using namespace std;
namespace fs=std::filesystem;
namespace {
void controlla(bool ok,const char *errore) {
    if(!ok) throw runtime_error(errore);
}
Config scenario(string nome,unsigned seme) {
    Config c;
    string err;
    controlla(readConfig("scenari/"+nome+".cfg",c,err),"Scenario illeggibile");
    controlla(c.sandbox && c.contacts && c.provenance==(nome=="provenienza"),"Variante errata");
    c.seed=seme;
    return c;
}
void partenza(const World &a,const World &b) {
    controlla(a.day==1 && b.day==1 && a.rng==b.rng && a.budget==b.budget &&
              a.people.size()==1360 && a.people.size()==b.people.size() &&
              a.districts.size()==26 && b.districts.size()==26,"Avvio incoerente");
    for(size_t j=0;j<a.districts.size();++j) {
        const auto &x=a.districts[j], &y=b.districts[j];
        controlla(x.support==y.support && x.population==y.population && x.rumors==y.rumors &&
                  x.services==y.services && x.tension==y.tension,"Centri iniziali diversi");
    }
    for(size_t i=0;i<a.people.size();++i) {
        const auto &x=a.people[i], &y=b.people[i];
        controlla(x.name==y.name && x.roleId==y.roleId && x.unit==y.unit && x.district==y.district &&
            x.home==y.home && x.work==y.work && x.displacedDays==y.displacedDays &&
            x.opinion==y.opinion && x.loyalty==y.loyalty && x.contacts==y.contacts,
            "Popolazioni iniziali diverse");
    }
}
struct Totali {
    int giorni=0,opinioni=0,nuovi=0,rapporti=0,riusi=0,cambi=0,sfollati=0,finali=0;
    bool operator==(const Totali &) const=default;
};
struct Ricezione {
    int giorno=0,invio=-1,ascolto=-1,stima=0;
};
// Il giorno di arrivo è escluso dai riusi. Se entrambi si sono mossi,
// il contatto contribuisce comunque una sola volta.
void riuso(Totali &t,const Ricezione &m,int giorno,int fonte,int ascolto) {
    if(!m.giorno || giorno<=m.giorno || giorno>m.giorno+2) return;
    ++t.riusi;
    t.cambi+=m.invio!=fonte || m.ascolto!=ascolto;
}
void limiti() {
    Totali t;
    riuso(t,{},2,1,2);
    const Ricezione m{2,1,2,0};
    riuso(t,m,2,1,2);
    riuso(t,m,3,1,2);
    riuso(t,m,4,3,4);
    riuso(t,m,5,3,4);
    controlla(t.riusi==2 && t.cambi==1,"Limiti del riuso errati");
}
Totali misura(World &w,const fs::path &ripresa={}) {
    Totali t;
    // Si conserva il distretto di ogni fonte, comprese quelle non civili.
    vector<int> posizione(w.people.size());
    vector<array<Ricezione,2>> storia(w.people.size());
    for(int g=2;g<=91;++g) {
        array<int,26> consenso{};
        for(int d=0;d<26;++d) consenso[d]=w.districts[d].support;
        for(size_t i=0;i<w.people.size();++i) posizione[i]=w.people[i].district;
        w.advance();
        controlla(w.day==g && w.pending.empty(),"Calendario o ordini inattesi");
        int civili=0;
        t.finali=0;
        for(size_t i=0;i<w.people.size();++i) {
            const auto &p=w.people[i];
            t.finali+=p.displacedDays>0;
            if(i<=1 || p.unit || p.roleId==3) continue;
            ++civili;
            t.opinioni+=abs(p.opinion-w.districts.at(p.district).support);
            for(size_t k=0;k<2;++k) {
                const auto &r=p.contacts[k];
                auto &m=storia[i][k];
                const int fonte=posizione.at(r.person);
                if(r.lastDay==g) {
                    ++t.nuovi;
                    t.rapporti+=abs(r.report-consenso.at(fonte));
                    m={g,fonte,posizione[i],r.report};
                } else {
                    controlla(m.giorno==r.lastDay && (!m.giorno || m.stima==r.report),
                              "Rapporto mutato senza ricezione");
                    riuso(t,m,g,fonte,posizione[i]);
                }
            }
        }
        controlla(civili==1300,"Campione civile incompleto");
        t.giorni+=civili;
        t.sfollati+=t.finali;
        if(g==46 && !ripresa.empty()) {
            controlla(w.save(ripresa.string()),"Salvataggio al giorno 46 fallito");
            World copia(w.config);
            copia.setEnglish(!w.english);
            controlla(copia.load(ripresa.string()) && copia.english!=w.english &&
                      copia.config.provenance && copia.rng==w.rng && copia.day==46,
                      "Ripristino con cambio di lingua fallito");
            w=move(copia);
        }
    }
    controlla(t.giorni==117000 && t.cambi<=t.riusi && t.nuovi+t.riusi<=2*t.giorni,"Totali incoerenti");
    return t;
}
string archivio(World &w,const fs::path &file) {
    w.setEnglish(false);
    controlla(w.save(file.string()),"Archivio finale non scritto");
    ifstream in(file,ios::binary);
    string bytes(istreambuf_iterator<char>(in),{});
    controlla(bytes.starts_with("SAO_8 "),"Archivio finale errato");
    return bytes;
}
void replica(World &diretta,Totali attesi,const fs::path &dir) {
    fs::create_directories(dir);
    auto originale=archivio(diretta,dir/"diretta.sav");
    for(bool en:{false,true}) {
        World w(diretta.config);
        w.setEnglish(en);
        auto rilevati=misura(w,dir/(en?"g46-en.sav":"g46-it.sav"));
        controlla(w.english!=en && rilevati==attesi,"Misure diverse dopo il caricamento");
        controlla(archivio(w,dir/(en?"ripresa-it.sav":"ripresa-en.sav"))==originale,
                  "Stato finale diverso dalla partita diretta");
    }
}
void riga(ostream &out,const World &w,const Totali &t) {
    out<<w.config.seed<<','<<(w.config.provenance?"provenienza":"legami")<<','
       <<t.giorni<<','<<t.opinioni<<','<<t.nuovi<<','<<t.rapporti<<','<<t.riusi<<','
       <<t.cambi<<','<<t.sfollati<<','<<t.finali<<'\n';
}
}
int main(int argc,char **argv) try {
    if(argc!=2) {cerr<<"Uso: qa/notizie cartella\n";return 2;}
    limiti();
    const fs::path dir=argv[1];
    fs::create_directories(dir);
    ofstream out(dir/"notizie.csv",ios::binary);
    controlla(out.good(),"Scrittura della tabella impossibile");
    out<<"seme,scenario,giornate_civili,scarto_opinione,nuovi,scarto_rapporti,riusi,riusi_spostati,sfollati90,sfollati_finali\n";
    for(unsigned seme=34001;seme<=34032;++seme) {
        World a(scenario("legami",seme)),b(scenario("provenienza",seme));
        partenza(a,b);
        riga(out,a,misura(a));
        auto t=misura(b);
        riga(out,b,t);
        if(seme==34001) replica(b,t,dir/"ripresa");
    }
    out.close();
    controlla(out.good(),"Errore durante la scrittura della tabella");
    cout<<"Riuso ai giorni 1 e 2 di età, trasferimento doppio, SAO_8 al G46 in IT ed EN verificati.\n";
    cout<<"Notizie 34001–34032, 32 coppie di popolazioni e 64 serie di 117.000 giornate civili verificate.\n";
} catch(const exception &e) {
    cerr<<e.what()<<'\n';
    return 1;
}
