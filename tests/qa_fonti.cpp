// CI-59C. La tabella pubblica si costruisce per propagazione in avanti:
// per ogni intensità ipotetica e ogni scarto possibile registriamo quale
// margine è prudente conservare alla ricezione di quella notizia.
#include "sim.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <filesystem>
#include <fstream>
#include <iostream>
using namespace std;
using namespace ci;
namespace fs=std::filesystem;
namespace {
fs::path dir;
using Sei=array<int,6>;
Sei valori(const District &d){return {d.support,d.tension,d.services,d.supply,d.damage,d.rumors};}
using Tabella=array<array<int,101>,101>;
int margine(int qualita,int voci){return ((100-qualita)*(80+voci))/650;}
Tabella costruisci(){
    Tabella raggi{};
    for(int q=0;q<=100;++q){
        raggi[q].fill(-1);
        for(int ipotesi=0;ipotesi<=100;++ipotesi){
            int limite=margine(q,ipotesi);
            for(int scarto=-limite;scarto<=limite;++scarto){
                int visto=clamp(ipotesi+scarto,0,100);
                raggi[q][visto]=max(raggi[q][visto],limite);
            }
        }
        for(int r:raggi[q])assert(r>=0 && r<=27);
    }
    return raggi;
}
const auto raggi=costruisci();
// Non passare né il mondo né i dati non pubblici al calcolo delle fasce.
ReportBounds calcola(const Sei &stime,int qualita,bool esatto){
    ReportBounds r;
    r.available=true;r.exact=esatto;r.intel=qualita;
    for(int k=0;k<6;++k){
        int scarto=k==4?margine(qualita,stime[5]):raggi[qualita][stime[5]];
        if(esatto)scarto=0;
        r.bands[k]={stime[k],max(0,stime[k]-scarto),min(100,stime[k]+scarto)};
    }
    return r;
}
ReportBounds controlla(const World &w,int d,ostream *csv=nullptr){
    auto relazione=w.report(d);
    auto atteso=calcola(valori(relazione),relazione.intel,w.config.sandbox);
    assert(atteso==w.reportBounds(d));
    const auto reali=valori(w.districts[d]);
    for(int k=0;k<6;++k){
        auto b=atteso.bands[k];
        assert(0<=b.low && b.low<=b.estimate && b.estimate<=b.high && b.high<=100);
        assert(b.low<=reali[k] && reali[k]<=b.high);
        if(w.config.sandbox)assert(b.low==b.high && b.estimate==reali[k]);
        if(csv)*csv<<w.config.seed<<','<<w.day<<','<<d<<','<<k<<','<<b.estimate<<','
                   <<b.low<<','<<b.high<<','<<reali[k]<<','<<atteso.intel<<'\n';
    }
    return atteso;
}
Config scenario(unsigned seme){
    Config c;string errore;assert(readConfig("scenari/sao.cfg",c,errore) && !c.sandbox);
    c.seed=seme;return c;
}
string salva(const World &w,const string &nome){
    auto percorso=dir/nome;
    assert(w.save(percorso.string()));
    ifstream in(percorso,ios::binary);
    return string(istreambuf_iterator<char>(in),{});
}
void serie(){
    ofstream csv(dir/"fonti.csv",ios::binary);
    csv<<"seed,day,district,channel,estimate,low,high,true_value,intel\n";
    for(unsigned seme=1994;seme<=2001;++seme){
        World w(scenario(seme));w.setEnglish(seme%2);
        for(int giorno:{1,2,3,7,15,30}){
            w.advance(giorno-w.day);
            assert(w.day==giorno);
            auto rng=w.rng;
            for(int d=0;d<26;++d)controlla(w,d,&csv);
            assert(w.rng==rng && w.day==giorno);
        }
    }
    csv.close();assert(csv);
    cout<<"Campagna, 7488 osservazioni nei sei canali, 8 semi, 6 date e 26 centri."<<endl;
}
void equivalenza(){
    World w(scenario(1994));
    auto &d=w.districts[6];
    int comuni=0,diversi=0,opachi=0;
    for(int q=0;q<=100;++q){
        array<ReportBounds,101> visti{};
        array<int,101> effettivi{};
        d.intel=q;
        for(int v=0;v<=100;++v){
            d.rumors=v;
            for(int n:{0,1,50,99,100}){
                d.support=d.tension=d.services=d.supply=d.damage=n;
                controlla(w,6);
                w.config.sandbox=true;controlla(w,6);w.config.sandbox=false;
            }
            // Centro, giorno, seme e qualità fissi. Allineare le prime
            // cinque stime a 50 per ottenere osservazioni indistinguibili
            // a partire da stati nascosti diversi.
            d.support=d.tension=d.services=d.supply=d.damage=50;
            auto x=w.report(6);
            d.support=100-x.support;d.tension=100-x.tension;
            d.services=100-x.services;d.supply=100-x.supply;d.damage=100-x.damage;
            auto pubblico=valori(w.report(6));
            for(int i=0;i<5;++i)assert(pubblico[i]==50);
            int voce=pubblico[5];
            const auto risultato=controlla(w,6);
            if(visti[voce].available){
                ++comuni;
                assert(visti[voce]==risultato && effettivi[voce]!=v);
                diversi+=margine(q,effettivi[voce])!=margine(q,v);
            }else{visti[voce]=risultato;effettivi[voce]=v;}
            opachi+=raggi[q][voce]>margine(q,v);
        }
    }
    // Per ogni coppia qualità/stima pubblica, usare uno scarto nullo
    // sulle voci. Basta una copia di prova, senza iniziare altre partite.
    for(int q=0;q<=100;++q)for(int v=0;v<=100;++v){
        d.intel=q;d.rumors=v;
        for(w.config.seed=1994;w.report(6).rumors!=v;++w.config.seed)
            assert(w.config.seed<6000);
        auto b=controlla(w,6);
        assert(b.bands[5].estimate==v);
    }
    assert(comuni>0 && diversi>0 && opachi>0);
    cout<<"10201 combinazioni reali e 10201 pubbliche, "<<comuni
        <<" coincidenze, "<<diversi<<" con margini interni diversi e "<<opachi
        <<" margini pubblici più prudenti."<<endl;
}
void isolamento(){
    for(bool lab:{false,true})for(bool en:{false,true}){
        auto c=scenario(1994);c.sandbox=lab;
        World w(c);w.setEnglish(en);w.advance(2);
        assert(w.order(0,0,6));
        auto prima=salva(w,"prima.sav");
        auto rng=w.rng;
        for(int indice:{-1,26,99})assert(w.reportBounds(indice)==ReportBounds{});
        World b;b.setEnglish(!en);
        assert(b.load((dir/"prima.sav").string()) && b.english!=en);
        for(int i=0;i<26;++i)assert(controlla(w,i)==controlla(b,i));
        assert(w.rng==rng && salva(w,"dopo.sav")==prima);
        w.advance(10);b.advance(10);b.setEnglish(en);
        assert(salva(w,"diretta.sav")==salva(b,"ripresa.sav"));
    }
    cout<<"Indici, ripresa bilingue, ordine pendente e invarianza della partita verificati."<<endl;
}
// CI-60C. Il mondo di controllo è il laboratorio Crisi, senza bollettini.
// L'unica lettura come campagna avviene sulla copia del giorno di emissione.
Config bollettino(){
    Config c;string errore;
    assert(readConfig("scenari/bollettino.cfg",c,errore) && c.sandbox && c.bulletin);
    return c;
}
using Rapporti=array<Bulletin,26>;
Rapporti emissione(const World &oggi){
    assert(oggi.config.sandbox && (oggi.day-1)%3==0);
    World fermo=oggi;
    Rapporti attesi{};
    fermo.config.sandbox=false;
    for(int i=0;i<26;++i){
        auto osservato=fermo.report(i);
        attesi[i]={oggi.day,osservato.intel,valori(osservato)};
    }
    fermo.config.sandbox=true;
    return attesi;
}
void verificaGiorno(const World &w,const Rapporti &attesi,ostream *csv=nullptr){
    assert(w.config.sandbox && w.config.bulletin);
    assert(attesi==w.bulletins);
    for(int i=0;i<26;++i){
        auto &b=attesi[i];
        assert(b.day==w.day-(w.day-1)%3);
        auto oggi=valori(w.districts[i]);
        assert(oggi==valori(w.report(i)) && w.districts[i].intel==w.report(i).intel);
        if(csv)for(int k=0;k<6;++k)*csv<<w.config.seed<<','<<w.day<<','<<i<<','<<b.day<<','
            <<b.intel<<','<<k<<','<<b.estimates[k]<<','<<oggi[k]<<'\n';
    }
}
void calendario(){
    Config base;string errore;
    assert(readConfig("scenari/crisi.cfg",base,errore) && base.sandbox && !base.bulletin);
    ofstream csv(dir/"bollettino.csv",ios::binary);
    csv<<"seed,day,district,issued,intel,channel,estimate,current\n";
    for(unsigned seme=1994;seme<=2001;++seme){
        auto c=bollettino();c.seed=base.seed=seme;
        World con(c),senza(base);
        con.setEnglish(seme%2);senza.setEnglish(seme%2);
        Rapporti attesi{};
        for(int g=1;g<=30;++g){
            if(g>1){con.advance();senza.advance();}
            if(g%3==1)attesi=emissione(senza);
            assert(con.day==g && senza.day==g && senza.bulletins==Rapporti{});
            auto rng=con.rng;
            verificaGiorno(con,attesi,&csv);
            assert(con.rng==rng && rng==senza.rng);
            for(int i=0;i<26;++i)assert(valori(con.districts[i])==valori(senza.districts[i]));
        }
        // Rimossa l'opzione dalla sola copia da confrontare, devono
        // coincidere anche storia, missioni, persone e stato casuale.
        auto copia=con;copia.config.bulletin=false;copia.bulletins={};
        auto vecchio=salva(senza,"controllo.sav");
        assert(vecchio.starts_with("SAO_3 ") && salva(copia,"senza.sav")==vecchio);
        assert(con.load((dir/"controllo.sav").string()) && !con.config.bulletin);
        assert(con.bulletins==Rapporti{} && salva(con,"ripresa.sav")==vecchio);
    }
    csv.close();assert(csv);
    cout<<"Bollettino, 37440 letture, otto mondi, dieci emissioni e 30 date per seme."<<endl;
}
void corruzione(const World &w){
    auto prima=salva(w,"valido.sav");
    assert(prima.starts_with("SAO_14 "));
    World b=w;
    for(int k=0;k<4;++k){
        auto errato=w;
        auto &d=errato.bulletins[25];
        if(!k)d.day=w.day+1;
        if(k==1)d.intel=101;
        if(k==2)d.estimates[0]=-1;
        if(k==3)d.estimates[5]=101;
        assert(!errato.save((dir/"errato.sav").string()));
    }
    // Ultimo record impossibile anche a somma di controllo aggiornata.
    auto testo=prima.substr(prima.find('\n')+1);
    auto fine=testo.rfind('\n',testo.size()-2)+1;
    auto file=dir/"alterato.sav";
    for(string riga:{"0 90 1 1 1 1 1 1 ","1 101 1 1 1 1 1 1 ","1 90 1 1 1 1 1 -1 "}){
        auto dati=testo.substr(0,fine)+riga+"\n";
        unsigned somma=2166136261u;
        for(unsigned char c:dati)somma=(somma^c)*16777619u;
        ofstream(file,ios::binary)<<"SAO_14 "<<somma<<'\n'<<dati;
        assert(!b.load(file.string()) && salva(b,"dopo.sav")==prima);
    }
    ofstream(file,ios::binary)<<prima.substr(0,prima.size()-5);
    assert(!b.load(file.string()) && salva(b,"dopo.sav")==prima);
}
void riprendi(){
    for(string testo:{"bulletin=1\n","sandbox=0\nbulletin=1\n","sandbox=1\nbulletin=2\n"}){
        auto file=dir/"incompatibile.cfg";
        ofstream(file)<<testo;
        Config c;string errore;
        assert(!readConfig(file.string(),c,errore));
    }
    auto errato=scenario(1994);errato.bulletin=true;
    try{World impossibile(errato);assert(false);}catch(const invalid_argument &){}
    for(bool en:{false,true})for(int variante=0;variante<4;++variante){
        auto c=bollettino();
        if(variante&1)c.review=true;
        if(variante&2){
            c.hostLoad=c.hosting=c.contacts=c.shifts=c.mutual=c.provenance=c.coordination=true;
            c.households=2;
        }
        World w(c);w.setEnglish(en);
        auto rapporti=emissione(w);
        // Nel giorno di emissione si può respingere anche una stima
        // formalmente valida ma diversa da quella appena calcolata.
        auto alterato=w;
        auto &v=alterato.bulletins[6].estimates[0];
        v=(v+1)%101;
        assert(!alterato.save((dir/"stima.sav").string()));
        assert(w.order(0,0,6));
        w.advance();verificaGiorno(w,rapporti);
        assert(w.order(1,2,0)); // la missione prosegue al caricamento
        auto prima=salva(w,"mezzo.sav");
        assert(prima.starts_with("SAO_14 "));
        if(!variante)corruzione(w);
        World b;b.setEnglish(!en);
        assert(b.load((dir/"mezzo.sav").string()) && b.english!=en);
        assert(b.config.bulletin && b.config.review==c.review && b.config.hostLoad==c.hostLoad);
        verificaGiorno(b,rapporti);
        for(int g=3;g<=10;++g){
            w.advance();b.advance();
            if(g%3==1)rapporti=emissione(w);
            verificaGiorno(w,rapporti);verificaGiorno(b,rapporti);
        }
        b.setEnglish(en);
        assert(salva(w,"diretta.sav")==salva(b,"ripresa.sav"));
        auto altra=c;altra.bulletin=false;
        World vecchio(altra);vecchio.setEnglish(en);vecchio.advance(2);
        auto bytes=salva(vecchio,"precedente.sav");
        assert(bytes.starts_with(variante&1?"SAO_13 ":variante&2?"SAO_12 ":"SAO_3 "));
        assert(b.load((dir/"precedente.sav").string()) && b.bulletins==Rapporti{});
        assert(salva(b,"ripresa.sav")==bytes);
    }
    cout<<"Bollettino, otto riprese in altra lingua, ordini, dati corrotti e archivi precedenti verificati."<<endl;
}
}
int main(int argc,char **argv){
    if(argc!=2)return 2;
    dir=argv[1];fs::create_directories(dir);
    serie();equivalenza();isolamento();
    calendario();riprendi();
}
