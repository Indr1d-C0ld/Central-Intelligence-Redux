# Aggiornare le guide di Sao Madrigal

Le guide modificabili sono [it.txt](it.txt) ed [en.txt](en.txt). Le due edizioni seguono la stessa sequenza di 54 pagine. Il generatore usa schermate reali e localizzate della build scelta. Si avvia dalla radice del progetto.

## Ambiente

Servono Python 3 e i pacchetti ReportLab, Pillow e pypdf. Il collaudo usa pdffonts, pdftoppm e pdftotext di Poppler. L'esempio impiega Python 3.12 e usa uv soltanto per installare l'ambiente. Per la compilazione del gioco dai sorgenti vedi README.md. Quando manca arte/tipi.bin, la build usa Pillow e DejaVu Sans Bold per i glifi del gioco.

Le guide fanno riferimento ai caratteri standard PDF Helvetica, Helvetica-Bold e Courier. Con pdffonts verificare che la colonna emb indichi no per ogni riga. I PDF dichiarano it-IT ed en-GB. Il rendering WinAnsi converte il meno matematico in trattino ASCII. La modalità ripetibile di ReportLab usa per creazione e modifica il 1 gennaio 2000 alle 00:00 UTC. Il generatore identifica le immagini dal contenuto per rendere l'output indipendente dal percorso temporaneo.

```sh
uv venv /tmp/ci-guides
uv pip install --python /tmp/ci-guides/bin/python reportlab==5.2.0 pillow==13.0.0 pypdf==7.4.2
```

Per aggiornare un ambiente già predisposto basta il passaggio seguente.

```sh
/tmp/ci-guides/bin/python manuali/edizione/genera.py ./build/cintel
```

Il generatore avvia ventidue volte la build in modalità galleria, undici volte per lingua, usando un percorso temporaneo separato dai salvataggi del giocatore. La galleria della campagna contiene 15 schermate, fra cui `36-fonti.bmp` per pagina 53. Con `--scenario scenari/bollettino.cfg` si ottengono 15 immagini, inclusa `37-bollettino.bmp` per pagina 54. Con `--scenario scenari/legami.cfg` la galleria contiene 17 schermate. Da questa si estraggono `15-legami.bmp` per pagina 16, `16-percorsi.bmp` per pagina 17 e `17-ascolto.bmp` per pagina 25. Con `--scenario scenari/provenienza.cfg` si ottengono 21 schermate, fra cui `18-provenienza.bmp` per pagina 26, `19-traccia.bmp` per pagina 27, `20-giornata.bmp` per pagina 29 e `21-lavoro.bmp` per pagina 33. Con `--scenario scenari/nuclei.cfg` si ottengono 19 schermate. Da questa galleria si estraggono `17-nucleo.bmp` per pagina 19, `18-separazioni.bmp` per pagina 20 e `19-previsione.bmp` per pagina 21. Con `--scenario scenari/presidi.cfg` si ottengono 21 schermate. Da questa galleria si estrae `20-continuita.bmp` per pagina 23. Con `--scenario scenari/mutuo.cfg` si ottengono 19 schermate, fra cui `18-mutuo.bmp` per pagina 30 e `19-richieste.bmp` per pagina 31. Con `--scenario scenari/turni.cfg` si ottengono 28 schermate, fra cui `22-turni.bmp` per pagina 34, `23-confronto.bmp` per pagina 35, `24-governo.bmp` per pagina 37, `25-passaggi.bmp` per pagina 38, `26-risposta.bmp` per pagina 39, `27-movimenti.bmp` per pagina 41 e `33-consigli.bmp` per pagina 49. Con `--scenario scenari/rinvio.cfg` si ottengono 30 schermate. Da questa galleria si estraggono `34-rinvio.bmp` per pagina 50 e `35-durata.bmp` per pagina 51. Con `--scenario scenari/ospitalita.cfg` si ottengono 22 schermate, fra cui `28-ospitalita.bmp` per pagina 42, `29-soccorsi.bmp` per pagina 43 e `30-rientri.bmp` per pagina 45. Con `--scenario scenari/carico.cfg` si ottengono 24 schermate, fra cui `31-carico.bmp` per pagina 46 e `32-sostegno.bmp` per pagina 47. La lingua delle schermate cambia con quella del testo. Il programma controlla che i titoli siano estraibili dal PDF, le pagine abbiano margine sufficiente e le due guide abbiano la stessa estensione. Il PDF conserva un indice cliccabile e i segnalibri dei capitoli. Le immagini sono incorporate e la lettura rimane possibile offline.

## Formato dei testi

- Tre trattini su una riga separano le pagine. La prima riga della pagina diventa il titolo. Le prime due pagine fungono da copertina e indice.
- Ogni paragrafo usa una sola riga. Il cancelletto iniziale introduce un sottotitolo. Il punto esclamativo iniziale mette il paragrafo in evidenza.
- Una riga che inizia con una barra verticale contiene una riga di tabella con due, tre o quattro celle separate dalla stessa barra.
- Il dollaro iniziale introduce un comando monospaziato.
- La chiocciola iniziale indica una schermata del comando --gallery, seguita dal nome senza estensione, una barra verticale e la didascalia.

Il generatore aggiunge i collegamenti interni di pagina 34 verso la 35, della 35 verso la 36 e della 36 verso la 35. Le pagine 39 e 40 si richiamano a vicenda. La 42 rimanda alla 43, con collegamenti reciproci fra le pagine 43 e 44. La pagina 45 rimanda alla 43, la 46 alla 42, la 47 alla 46 e alla 48, la 48 alla 47, la 49 alla 37 e la 50 alla 49 e alla 51, la 51 alla 50 e alla 52, la 52 alla 51, la 53 alla 5 e alla 54, la 54 alla 53. L’indice ha due colonne di 26 voci. Verificare che ogni riga apra la pagina corrispondente e che la lettura prosegua dalla pagina 28 alla 29 nel passaggio di colonna. I titoli di destinazione provengono dal testo nella lingua scelta.

Aggiornare i due testi insieme quando variano comandi, azioni, presupposti numerici, esiti o archivi. Dopo un intervento sulla simulazione, rieseguire la verifica del primo ordine e la coppia di Carrillos. In particolare i valori dei giorni 1, 8 e 31 compaiono anche in [DESIGN.md](../../docs/DESIGN.md).

## Verifica delle pagine

```sh
mkdir -p /tmp/ci-guide-render
pdftoppm -scale-to 1200 -png manuali/edizione/Sao-Madrigal-IT.pdf /tmp/ci-guide-render/IT
pdftoppm -scale-to 1200 -png manuali/edizione/Sao-Madrigal-EN.pdf /tmp/ci-guide-render/EN
pdftotext -layout manuali/edizione/Sao-Madrigal-IT.pdf /tmp/ci-guide-render/it.txt
pdftotext -layout manuali/edizione/Sao-Madrigal-EN.pdf /tmp/ci-guide-render/en.txt
```

Controllare grafica, lingue, testi, titoli e margini dopo il rendering. Prestare particolare attenzione all'indice, alla tabella delle quattordici azioni, alle soglie di vittoria, alla mappa dei 26 identificatori e alle pagine dell'esperimento e del glossario. Il pacchetto Linux deve contenere i due PDF, i quattordici esempi in scenari, README.md, docs/DESIGN.md, docs/SIMULAZIONE.md e gli studi docs/ESPERIMENTO.md, docs/NOTIZIE.md, docs/SOLIDARIETA.md, docs/ASSISTENZA.md, docs/MEDIAZIONE.md, docs/OSPITI.md, docs/SOSTEGNO.md e docs/DURATA.md.

## Variante Legami personali

Controllare le due copertine e i piè di pagina per la dicitura SAO_3 + SAO_5–SAO_14. Verificare che resti spazio libero prima del collegamento all’indice. A pagina 6 sono spiegate la ricezione delle notizie e la decisione di rientro. Le pagine 11–13 distinguono gli archivi, il selettore del laboratorio e il vincolo sandbox. A pagina 15 il confronto fra crisi.cfg e legami.cfg usa il seme 1994 per 90 giorni con Osservazione. Dopo una modifica al modello verificare entrambi i conteggi di giorni-persona con i comandi riportati nel glossario. Il confronto riguarda due esecuzioni distinte. I quattro rami della schermata B condividono invece la variante attiva.

A pagina 15 verificare i comandi di navigazione. A pagina 16 la seconda riga di Los Verado deve mostrare Fabio Cruz al giorno 61. Controllare le date 60 e 61, le fonti Miguel Lemos e Julia Sosa e le correzioni +8 e −10. Rieseguire [la prova del caso](../../tests/sim_legami.cpp) con i comandi di [SIMULAZIONE.md](../../docs/SIMULAZIONE.md), controllando anche il rientro al giorno 63. L'indice deve aprire il caso e il collegamento in fondo alla pagina deve riportare all'indice.

## Simboli cartografici

A pagina 5 controllare le sigle P per Palazzo e Q per il quartier generale anche in inglese. Verificare i tre intervalli di ciascuna carta contro la legenda a video. Il triangolo verso il basso, il quadrato e il triangolo verso l'alto indicano rispettivamente valori bassi, medi e alti. Le classi media e alta iniziano a 40 e 55 per il consenso civile, 41 e 61 per la tensione, 40 e 60 per i servizi. Anche se la scala dei colori della tensione è invertita, le forme seguono sempre il valore crescente. La campagna usa stime locali e il laboratorio dati esatti. Dopo una modifica rieseguire la generazione delle 54 pagine per lingua e verificare la tabella e lo spazio sopra il piè di pagina.

## Percorsi

Controllare il riferimento a SAO_5 a pagina 11 e l'avviso sulla compatibilità con la versione 0.2.0 a pagina 17. Aprire la pagina 17 dall'indice in entrambe le lingue e verificare la figura 9. Nello scenario legami.cfg con seme 1994 senza ordini, Fabio Cruz parte da Santa Helena il giorno 21 e arriva a Los Verado. Al giorno 61 conta 41 giorni di sfollamento. Il rientro del giorno 63 è escluso dai 42 giorni totali. Da un archivio SAO_4 al giorno 61 la data di partenza si ricava dal contatore ma manca il distretto di origine. La schermata della guida deve provenire da una partita nuova, con origine documentata. Verificare anche la dicitura relativa agli ultimi quattro episodi e la distinzione tra archivio importato e storia con episodi rimossi.

## Nuclei di convivenza

La pagina 18 usa solo testo e tabella. Verificare che l'indice la apra in entrambe le lingue e che il collegamento in fondo ritorni all'indice. Controllare le undici gallerie. La campagna ha 15 immagini, Bollettino 15, Legami 17, Mutuo aiuto 19, Provenienza 21, Nuclei 19, Presidi 21, Turni 28, Rinvio 30, Ospitalità 22 e Carico 24. A pagina 11 controllare gli undici formati di scrittura e la lettura da SAO_2 a SAO_14. A pagina 13 la voce households richiede i legami nelle modalità positive. Aggiornare insieme il glossario e il numero di esempi quando cambia la cartella scenari.

Provare Off, Osserva e Influenza nel laboratorio con Legami personali. Sulla scheda Legami tenere distinta la correzione di rientro delle fonti dal segnale dei conviventi. L'esempio +4 − 3 = +1 è ipotetico. Per i risultati misurati eseguire i due comandi della pagina 18 e controllare la politica Osservazione con seme 1994 e 90 avanzamenti. Sono attesi 32.861 giorni-persona con nuclei-controllo.cfg e 32.695 con nuclei.cfg.

## Ieri e oggi

Pagina 19, figura 10. Verificare che l'indice apra la pagina e che il titolo e la didascalia siano estraibili. La cattura viene dalla partita con Influenza. Al giorno 61 con seme 1994 Fabio Cruz è già a Santa Helena, seconda pagina e seconda riga. Ieri era sfollato a Los Verado. Il segnale è +4 per Eva Roca a casa, mentre Carmen Cruz in un altro rifugio contribuisce zero. Con nuclei-controllo.cfg la galleria ha anch'essa 19 immagini e mostra Fabio a Los Verado, prima pagina e seconda riga. Evitare di sostituire le immagini di Legami e Percorsi delle pagine 16 e 17 con quelle delle partite con nuclei.

Verificare Profilo, Nucleo, Esc e ritorno alla stessa pagina. Nel primo giorno la situazione precedente è ignota. Il secondo esempio usa seme 1999. Al giorno 26 Rita Rivera riceve −6 per due conviventi nello stesso rifugio ieri. Tony Garcia oggi è tornato a casa ma contribuisce ancora −3 al segnale della giornata.

## Piattaforme e seguito di Fabio

Controllare Windows, Debian 13 e Linux x86-64 sulle copertine e i tre comandi di avvio a pagina 3. Conservare il riferimento alla shell Linux per CINTEL_VOLUME. A pagina 19 verificare il giorno 63 anche con Influenza. Dopo il rientro al giorno 61 Fabio si sfolla di nuovo a Los Verado, mentre in Osserva torna a Santa Helena proprio il giorno 63.

## Separazioni e ricongiungimenti

Verificare il rinvio dalle pagine 12 e 14 e l'apertura della pagina 20 dall'indice in entrambe le lingue. La figura 11 usa nuclei.cfg con il seme 1994 e un confronto di 30 giorni dal giorno 1. La riga Osservazione riporta 441 nuclei, 0 iniziali, 205 inizi, 0 ricongiungimenti a casa e 3 in rifugio, 202 finali e 2.751 giornate separate su 13.230 giorni-nucleo. Il comando nella guida usa invece l'orizzonte di 90 giorni. Per confrontarlo con la figura impostare `--days 30`. A 90 giorni il rapporto atteso è 18.185 su 39.690. Verificare anche la scelta della lingua del file con `--lang it` e `--lang en`.

La schermata di pagina 19 conserva il giorno 61. La schermata del confronto deve ripartire dal giorno 1 anche se la galleria ha appena mostrato Fabio. Controllare che la riga evidenziata nella scheda personale sia leggibile nelle due lingue.

## Previsione dell'unità

Controllare il rinvio a pagina 6, l'indice, la figura 12 a pagina 21 e il ritorno all'indice. L'ultima schermata della galleria con nuclei usa nuclei.cfg, seme 1994, giorno 1, Santa Helena, quinta riga della prima pagina. Confrontare i punteggi per Juan Ferro nell'ordine Santa Helena 46, Iguala 40, Los Verado 42 e Ometepe 55. La previsione per il giorno 2 deve indicare un tiro di 64 con soglia 93 e destinazione Ometepe. Verificare anche la partita dopo un avanzamento senza nuovi ordini.

Le gallerie del laboratorio classico e con soli legami contengono 14 e 17 schermate. Il pannello è comunque disponibile nel laboratorio anche con nuclei e legami disattivati. In campagna il comando deve essere assente.

## Presidi

La pagina 22 contiene solo testo e tabella. Dal giorno 1 ripetere la prova a pagina 21 con presidi.cfg. Juan Ferro resta a Santa Helena con 46 punti contro i 51 di Ometepe, tiro 64 e soglia 93. Controllare l'indice, la tabella e SAO_7. La galleria della figura 12 deve continuare a provenire da nuclei.cfg senza Presidi.

## Continuità dei servizi

Controllare il rinvio a pagina 5, l’indice e la figura 13 a pagina 23. La cattura usa presidi.cfg, seme 1994, giorno 1 a Nueva Laguana, prima di ogni ordine. Oggi si leggono 35 servizi, 1 poliziotto e 1 guarnigione. I giorni da 2 a 31 compresi danno 2, 1 e 3 rispettivamente per i giorni sotto 40, la serie più lunga e le assenze simultanee. Il primo e l’ultimo giorno della serie hanno servizi a 37 e 38. Verificare che il giorno 3, con servizi a 40, resti escluso dal primo totale. La colonna +30 deve indicare 38, 13 e 3. Gli stessi dati sono verificati da `checkContinuity` in [sim_tests.cpp](../../tests/sim_tests.cpp).

La galleria Presidi contiene anche `21-lettura.bmp` per il collaudo della lettura a caratteri grandi. La pagina 23 conserva la schermata con le note. Al giorno 1, colonna +10, controllare il giorno 11 con servizi a 50, polizia e guarnigioni assenti. Verificare che Su parta da +1, che Sinistra e Destra conservino la data e che N ripristini le note.

## Presidi in 32 mondi

La pagina 24 usa testo e tabella, senza schermate. Controllare i rinvii all'[esperimento](../../docs/ESPERIMENTO.md) e alla [procedura](../../docs/SIMULAZIONE.md), l'indice e i margini nelle due lingue. La prova impiega i semi 33001–33032 e due finestre sovrapposte, giorni 2–31 e 2–91. Verificare che la differenza mediana fra le quote in coppia non venga calcolata come differenza tra le quote complessive. A 30 giorni le quote sono 36,71% e 25,34% con mediana delle differenze −11,67 punti percentuali. A 90 giorni sono 40,90% e 33,83% con mediana −7,01. Distinguere giorni-distretto di servizi bassi, giorni-persona di sfollamento e giorni di concentrazione per partita. Conservare il riferimento agli esiti sfavorevoli.

## Ascolto

La pagina 25 usa `17-ascolto.bmp` della galleria con legami.cfg. Verificare anche il rimando da pagina 16 e il collegamento dall'indice IT ed EN. Seme 1994, giorno 61 a Los Verado, Fabio Cruz. I due contatti oggi sono a Santa Helena e l'ascolto riguarda il giorno 62. Miguel invia 34% con fiducia 74 e peso 2.220. Per Julia restano stima 36%, giorno di ricezione 61, fiducia 63 e peso 1.512. Il segnale complessivo è +5 e la correzione di rientro dei soli contatti è −6 punti percentuali. Confrontare i dati con `checkListening` in [sim_tests.cpp](../../tests/sim_tests.cpp).

## Provenienza

La figura 15 a pagina 26 usa `18-provenienza.bmp` da provenienza.cfg. A pagina 25 conservare la figura 14 dallo scenario legami.cfg, che lascia la variante spenta. Controllare i riferimenti a SAO_8 e al nono scenario, l'indice e la voce provenance a pagina 13. Provenienza funziona soltanto nel laboratorio con Legami personali. È compatibile con le tre modalità dei nuclei e con Presidi attivi o spenti.

Con seme 1994, giorno 61 e nessun ordine, Fabio è la seconda persona della prima pagina a Los Verado. Entrambe le notizie ricevute il giorno 61 provengono da Santa Helena. Familiarità −4 per entrambe. Il peso di fiducia effettivo è 60 per Miguel e 51 per Julia. Tornando ad Ascolto il segnale previsto per il giorno 62 è +4 e la correzione di rientro −6 punti percentuali. Verificare anche la ripresa nella seconda lingua con `checkProvenance` in [sim_tests.cpp](../../tests/sim_tests.cpp).

## Traccia di un rapporto

Controllare l’indice e le figure 15 e 16. La prima deve includere il pulsante Traccia nella vista di Fabio. La seconda usa `19-traccia.bmp` da provenienza.cfg, distinta da `19-previsione.bmp` di nuclei.cfg. Eseguire la prova di pagina 27 nelle due lingue con seme 1994. Annotare il consenso a Carrillos al giorno 1 prima dei due avanzamenti. Il dato del modello vale 48%, la stima 65%. Al giorno 3 Ariel Dominguez è a Carrillos, pagina 3 riga 9. La scheda si apre sul vicino Andres Serra, oggi a Tapajos. Il rapporto percepito il giorno 1 e ricevuto il 2 a Carrillos è in riuso. Al giorno 4 il nuovo rapporto indica 68%, origine Tapajos e fonte a Carrillos. Verificare anche la coincidenza delle quattro posizioni del collega al giorno 3. I numeri sono controllati da `checkTrace` in [sim_tests.cpp](../../tests/sim_tests.cpp).

## Familiarità e opinione

La pagina 28 usa una tabella di tre colonne senza schermate. Controllare il collegamento dall’indice, il ritorno e il riferimento a [NOTIZIE.md](../../docs/NOTIZIE.md). Con seme 34020 e 90 avanzamenti senza ordini la somma degli sfollati dal giorno 2 al 91 è 28.251 per Legami e 29.353 per Provenienza. I valori finali sono 500 e 497. Il CSV giornaliero consente di controllare questi dati sullo sfollamento. Per lo scarto individuale, ripetere la misura sui 32 semi del protocollo con [sim_notizie.cpp](../../tests/sim_notizie.cpp) e [qa_notizie.cpp](../../tests/qa_notizie.cpp). Verificare che entrambe le guide mantengano il verso Provenienza meno Legami, la mediana di −0,01527 punti, i 27 cali e i 5 aumenti. La soglia fissata di 0,10 punti non è raggiunta.

## Giornata di un civile

A pagina 29 verificare la figura 17, l'indice e la previsione di Fabio Cruz nello scenario provenienza.cfg, seme 1994, giorno 61, a Los Verado. La galleria deve usare `20-giornata.bmp` da Provenienza. Per il giorno 62 la soglia assistita è 32, il tiro 87 e la destinazione resta Los Verado. Per il 63 la soglia è 30 e il tiro 5. Per il 64 il bisogno di 73 e il tiro 45 portano alla ricerca di viveri a Santa Helena. Ripetere il controllo in entrambe le lingue con `checkCivil` in [sim_tests.cpp](../../tests/sim_tests.cpp).

## Mutuo aiuto

A pagina 30 controllare la figura 18 da `18-mutuo.bmp`, il collegamento dall'indice e il ritorno. In mutuo.cfg, seme 1994, giorno 2 senza ordini a Los Verado, prima riga della prima pagina, Mar Marin riceve aiuto da Luis Luiz. Il bisogno di Mar passa da 71 a 67 e quello di Luis da 50 a 54. Verificare anche la voce mutual a pagina 13, il decimo scenario nel glossario e il formato SAO_9. La prova `checkMutual` in [sim_tests.cpp](../../tests/sim_tests.cpp) copre i 17 scambi del giorno 2 e la ripresa nelle due lingue.

## Richieste di aiuto

A pagina 31 verificare la figura 19, l'indice e il ritorno. Usare [mutuo.cfg](../../scenari/mutuo.cfg), seme 1994, giorno 2 senza ordini a Los Verado. La schermata `19-richieste.bmp` mostra una richiesta servita, nessuna scoperta e nessun bisogno finale sopra 68. Per i sette giorni successivi senza nuovi ordini entrambi i totali sono 10. Con Soccorsi entrambi scendono a 0 e il costo è 9. A San Reynosa sempre al giorno 2 verificare 50 richieste, 5 servite, 43 senza donatore idoneo e 2 contese. Tutti e 50 restano sopra 68. La prova `checkRequests` in [sim_tests.cpp](../../tests/sim_tests.cpp) ripete entrambi gli esempi e verifica i casi di ordine indisponibile.

## Mutuo aiuto in 32 coppie di partite

La pagina 32 usa una tabella di tre colonne senza illustrazioni. Controllare i rinvii dalle pagine 30 e 31, la voce dell’indice, il collegamento di ritorno e il riferimento a [SOLIDARIETA.md](../../docs/SOLIDARIETA.md). I conteggi seguono il protocollo dello studio. Eseguire i due programmi [di simulazione](../../tests/sim_solidarieta.cpp) e [di verifica](../../tests/qa_solidarieta.cpp) in cartelle separate. I due file `solidarieta.csv` devono coincidere, con intestazione e 64 righe di dati. Il CSV della singola partita non espone il bisogno individuale.

Per ogni seme da 35001 a 35032 sottrarre Legami da Mutuo aiuto. Controllare 117.000 giornate civili per partita e 3.744.000 per variante. I totali oltre 68 sono 1.107.707 e 1.096.587. La mediana dei 32 scarti è −245,5 giornate, pari a −0,210 punti percentuali arrotondati. Verificare 23 cali, zero parità e nove aumenti. La soglia mediana è superata, il requisito di 24 cali resta insoddisfatto. Controllare anche gli estremi 35017 e 35006 e gli 8.635 rientri immediati a 68 o meno su 22.096 scambi.

### English edition

Check the links from pages 30 and 31, the contents entry and the return link. Page 32 uses a three-column table without an image and refers to [the mutual aid study](../../docs/SOLIDARIETA.md). Compare both CSV files as described there. The subtraction is Mutual aid minus Ties. Keep the 11,120 fewer civilian person-days above 68 separate from the 8,635 immediate drops to 68 or below. The median decrease clears 0.10 percentage points, but 23 decreases fall short of the required 24. Preserve both outcomes and the caveat about real communities.

## Lavoro locale

A pagina 33 controllare la figura 20 da `21-lavoro.bmp` della galleria di [provenienza.cfg](../../scenari/provenienza.cfg), l'indice e il ritorno. Al giorno 61 senza ordini a Los Verado, seme 1994, verificare 40 presenti e 10 sfollati. I cinque gruppi contano 13, 7, 3, 1, 0 presenti e 0, 3, 0, 1, 0 attivi. Luisa Prado continua a curare i feriti il giorno 62. Teresa Bravo si sposta a Ometepe. Il termine della salute vale +3 al giorno 61 e +4 al giorno 62. Ripetere la verifica con `checkWork` in [sim_tests.cpp](../../tests/sim_tests.cpp).

On page 33 check figure 20 and the contents links. Use the Origins gallery, seed 1994, day 61 in Los Verado without orders. Confirm the Local work panel opens Luisa Prado’s profile and Teresa Bravo’s profile. The health term is +3 even though services fell from 48 to 45. On day 62 five active workers contribute the maximum of +4.

## Turni di assistenza

A pagina 34 controllare la figura 21 da `22-turni.bmp`, l'indice, la voce shifts a pagina 13 e i quattordici esempi nel glossario. Avviare [turni.cfg](../../scenari/turni.cfg), seme 1994, e lasciare passare 36 giorni senza ordini a Marsala. Il giorno 37 Juan Lira arriva da Los Melinos. Verificare che siano sei gli attivi alla partenza e due all'arrivo. Il giorno 38 parte Isabel Costa. Ripetere `checkShifts` in [sim_tests.cpp](../../tests/sim_tests.cpp), comprese le 24 combinazioni del formato SAO_10.

On page 34 check figure 21 and the contents links. Use the Shifts gallery, seed 1994, day 37 in Marsala without orders. Juan Lira arrives from Los Melinos. The health group goes from seven to six active workers at the origin and from one to two at the destination. Isabel Costa follows on day 38.

## Confronto soccorsi

A pagina 35 controllare la figura 22 da `23-confronto.bmp`, il rinvio da pagina 34, l'indice e il ritorno. La galleria [turni.cfg](../../scenari/turni.cfg) deve conservare a pagina 34 anche la figura 21 con il nuovo pulsante. Sul turno di Juan Lira del giorno 37, seme 1994, verificare gli esiti dal giorno 38 al 44. Confrontare i sei risultati con la [tabella di controllo](../../docs/DESIGN.md#confronto-soccorsi). Per la verifica delle alternative e dei costi ripetere `checkShiftOutlook` in [sim_tests.cpp](../../tests/sim_tests.cpp).

On page 35 check figure 22, the link from page 34, the contents entry and the return link. For Juan Lira’s shift on day 37, compare days 38–44. In Marsala the final service scores are 46, 47 and 53. Each branch has two days below 45. Displaced person-days are 26, 26 and 28. Other person-days are 33, 33 and 45. Check both forecasts costing 9 credits each and the baseline costing zero.

## Turni e servizi in 32 coppie di partite

A pagina 36 usare solo testo e tabella a tre colonne. Verificare dall’indice i collegamenti interni alle pagine 34, 35 e 36, poi seguire il rimando a pagina 35 dall’ultima pagina. Controllare che il collegamento in basso a destra torni all’indice. Lo [studio](../../docs/ASSISTENZA.md) riporta i risultati dei 64 mondi. Per ripetere il conteggio confrontare [le sintesi](../../tests/sim_assistenza.cpp) con [la verifica per persona](../../tests/qa_assistenza.cpp).

Nel CSV le presenze di sfollati sotto 45 si dividono per tutte le giornate di sfollamento di quella partita. Ripetere per l’altro mondo della coppia prima di sottrarre Provenienza da Turni. Conservare durante il calcolo tutte le cifre, i due denominatori e le parità. Le giornate sotto 40 rispondono a una domanda distinta. Indicare come non valutabile il criterio per l’intero campione in presenza di un denominatore nullo, mantenendo entrambi i mondi.

On page 36 verify the three-column table, the [study reference](../../docs/ASSISTENZA.md) and links to the comparison and contents. Compare the [summary counts](../../tests/sim_assistenza.cpp) with the [independent counts](../../tests/qa_assistenza.cpp). Use Shifts minus Origins for each seed. The median of paired differences gives equal weight to all pairs. Pooling person-days across all games gives greater weight to games with more displacement.

Controllare 18 cali, una parità con seme 36002 e 13 aumenti. I segni di conteggio e quota discordano in zero coppie. La mediana di −0,083787 punti percentuali e i 18 cali non raggiungono il criterio. Lo scarto fra quote aggregate è −0,007962 punti. Calcolare su numeri interi prima di arrotondare le quote. Il conteggio sotto 45 cresce di 292 giornate su un denominatore che cresce di 949.

Check 18 decreases, one tie at seed 36002 and 13 increases. No pair has opposite signs for the count and share. The median of −0.083787 percentage points and 18 decreases fall short of the criterion. Calculate the pooled difference of −0.007962 points before rounding the two shares. The count below 45 rises by 292 person-days while the denominator rises by 949.

## Governo

A pagina 37 controllare la figura 23 da `24-governo.bmp`, l'indice e il ritorno. Usare [turni.cfg](../../scenari/turni.cfg), seme 1994, e lasciare passare 42 giorni senza ordini a Santa Helena. In Dossier scegliere Governo. La previsione per il 44 indica giunta, consenso civile 66 e al potere 34, legittimità 28, otto giorni di crisi, attesa zero, un patto e fiducia 36. Solo la crisi è attiva. A fine giornata governa la parte civile e la legittimità è 58. Ripetere la verifica di [checkGovernment](../../tests/sim_tests.cpp), comprese adesioni spontanee e missioni in scadenza. La cattura `02-dossier.bmp` della campagna non deve offrire Governo.

On page 37 check figure 23, the contents entry and the return link. From the Briefing open Government in the Shifts scenario, seed 1994, on day 43 without orders. Check civilian support of 66, incumbent support of 34 and legitimacy of 28 at the decision on day 44. Only the crisis test is met. Civilians govern at day’s end with legitimacy at 58. The campaign Briefing must omit this control.

## Passaggi

A pagina 38 controllare la figura 24 da `25-passaggi.bmp`, l'indice, il rimando testuale a pagina 37 e il ritorno. Usare [turni.cfg](../../scenari/turni.cfg), seme 1994, e lasciare passare 81 giorni senza ordini a Santa Helena. Dossier → Passaggi apre il giorno 75. Il giorno 105 è futuro. Selezionare Precedente per la cattura del giorno 44. Confrontare le quattro righe con [checkHandovers](../../tests/sim_tests.cpp). Controllare che `02-dossier.bmp` offra la scheda solo nel laboratorio.

On page 38 check figure 24, the contents entry, the reference to page 37 and the return link. Advance 81 days without orders in Santa Helena with the Shifts scenario and seed 1994. Briefing → Handovers opens day 75. Day 105 is still in the future. Select Older to capture day 44. Compare all four rows with the test above and check that Handovers is available only in the laboratory.

## Risposta

A pagina 39 controllare la figura 25 da `26-risposta.bmp`, l'indice e il ritorno. Usare [turni.cfg](../../scenari/turni.cfg), seme 1994, e lasciare passare 43 giorni senza ordini a Santa Helena. D → Risposta → Centro più teso apre San Valpraiso al giorno 44. Confrontare le tre somme 588, 504 e 546 per i giorni 45–51 con [checkResponse](../../tests/sim_tests.cpp) e l'[esempio di lettura](../../docs/DESIGN.md#risposta). Verificare che le due preparazioni aprano Ordini sul centro corretto senza spesa fino alla conferma. La scheda è riservata al laboratorio.

On page 39 check figure 25, the contents entry and the return link. Advance 43 days without orders in Santa Helena with the Shifts scenario and seed 1994. D → Response → Highest tension selects San Valpraiso on day 44. Check the sums for days 45–51 against the test above. Both preparation buttons should open Orders for the same district. No credits are spent before confirmation. The panel is available only in the sandbox.

## Mediazione dopo il cambio di governo

Verificare nell’indice i collegamenti alle pagine 39 e 40, il rinvio da ciascuna all’altra e il ritorno all’indice. La pagina 40 presenta due tabelle a tre colonne. Lo [studio](../../docs/MEDIAZIONE.md) descrive i 32 semi di Turni, dal 37001 al 37032. Eseguire il [programma delle previsioni](../../tests/sim_mediazione.cpp) e la [verifica delle traiettorie](../../tests/qa_mediazione.cpp) in cartelle separate. Confrontare i due file `risposta.csv`, ciascuno con intestazione e 96 righe, compresi gli ordini falliti.

Con il seme 37003 il primo passaggio avviene al giorno 32 e il centro selezionato è Nueva Laguana. Nella verifica delle traiettorie leggere le sette chiusure dal giorno 33 al 39. Senza nuovi ordini si ottengono 81, 82, 85, 85, 87, 85 e 78. Con Mediazione si ottengono 81, 87, 89, 87, 89, 84 e 77. Lo scarto fra le somme è +11 punti-giorno. Quello fra le ultime due letture è −1 punto.

Controllare i 23 cali, le tre parità e i sei aumenti. I due scarti centrali sono −60 e −57, mediana −58,5. Il criterio richiedeva anche almeno 24 cali e resta insoddisfatto. Conservare separati i soccorsi, con mediana −21, e il confronto principale. La verifica riguarda soltanto il modello del gioco.

On page 40 check both tables, the links to the contents and page 39, and the [study](../../docs/MEDIAZIONE.md). The [forecast](../../tests/sim_mediazione.cpp) and [day-by-day check](../../tests/qa_mediazione.cpp) must agree on all 96 rows. Subtract the baseline from Mediation for each seed. The median of −58.5 clears the threshold of −35 but 23 decreases fall short of the required 24. With seed 37003 in Nueva Laguana, check that the weekly total rises from 583 to 594 while the final score falls from 78 to 77.

## Movimenti degli sfollati

A pagina 41 controllare la figura 26 da `27-movimenti.bmp`, l'indice e il ritorno. Il pulsante Movimenti compare nella schermata precedente, sempre a San Valpraiso con il seme 1994. Per la nuova schermata usare una seconda partita [Turni](../../scenari/turni.cfg) con seme 37030, senza ordini per 38 avanzamenti. D → Risposta → Centro più teso → Movimenti apre Morelos al giorno 39. Usare [checkFlows](../../tests/sim_tests.cpp) per verificare il saldo finale di 8, 24 e 24 e i 16 nuovi episodi. I totali dell'isola del [caso di studio](../../docs/DESIGN.md#movimenti-degli-sfollati) sono un approfondimento nel testo. Controllare che Risposta o Esc torni sullo stesso centro e che la galleria ripristini la partita precedente.

On page 41 check figure 26, the contents entry and the return link. The preceding image still uses San Valpraiso and seed 1994. For this image use a separate Shifts game with seed 37030, advancing 38 days without orders. D → Response → Highest tension → Movements opens Morelos on day 39. Check final counts of 8, 24 and 24 and the 16 new episodes. The island totals are additional context in the text. Verify that Response or Esc keeps the same district and that the gallery restores the previous game.

## Ospitalità

A pagina 42 controllare la figura 27 da `28-ospitalita.bmp`, l'indice, il ritorno, le pagine 11 e 13 e la firma SAO_11. Con [ospitalita.cfg](../../scenari/ospitalita.cfg) e seme 1994 avanzare 30 giorni senza ordini. D → Ospitalità → Più ospiti apre Santa Helena con 15 ospiti su 219, 162 persone a riposo sull'isola. Prima coppia Joao Bravo e Mario Ramos, giorno 1 su 3. Confrontare con [checkHosting](../../tests/sim_tests.cpp). Controllare sei coppie per pagina e ritorno al Dossier.

On page 42 check figure 27, the contents entry, the return link, pages 11 and 13 and the SAO_11 signature. From the Hosting scenario and seed 1994 advance 30 days without orders. D → Hosting → Most guests opens Santa Helena with 15 of 219 guests and 162 people resting across the island. First pair Joao Bravo and Mario Ramos on day 1 of 3. Verify six pairs per page and return to the Briefing.

## Soccorsi agli sfollati

Verificare il collegamento dalla pagina 42 alla 43, l'indice, il ritorno e la figura 28 da `29-soccorsi.bmp`. Riprendere [ospitalita.cfg](../../scenari/ospitalita.cfg), seme 1994, giorno 31 dopo 30 avanzamenti senza ordini. D → Ospitalità → Più ospiti → Soccorsi apre Santa Helena. I 15 ospiti nella figura 27 diventano un gruppo di 16 sfollati nella figura 28. Verificare su 112 giornate-persona le medie 83,0 e 68,5 e le giornate sopra 68, rispettivamente 112 e 64. Confrontare con [checkHostingOutlook](../../tests/sim_tests.cpp) e l'[esempio di Santa Helena](../../docs/DESIGN.md#soccorsi-agli-sfollati). Esc riporta al centro e alla pagina di provenienza. Prepara soccorsi apre Ordini senza addebito.

Check the link from page 42 to page 43, the contents entry, the return link and figure 28. Advance 30 days without orders from the Hosting scenario, seed 1994. D → Hosting → Most guests → Relief opens Santa Helena. Figure 27 has 15 guests, while figure 28 follows all 16 displaced people. Check means of 83.0 and 68.5 and 112 and 64 days above 68 over 112 person-days. Esc returns to the previous district and page. Prepare relief opens Orders without spending credits.

## Soccorsi in 32 partite

Controllare l’indice nelle due lingue, il passaggio dalla pagina 42 alla 43, i collegamenti in entrambe le direzioni fra le pagine 43 e 44 e il ritorno all’indice. La figura 28 resta l’esempio della pagina 43, con il seme di sviluppo 1994. La pagina 44 usa testo e tabella. I soli semi della verifica sono quelli da 38001 a 38032.

Consultare lo [studio](../../docs/OSPITI.md) e avviare in cartelle separate il [programma delle previsioni](../../tests/sim_ospiti.cpp) e la [verifica delle persone](../../tests/qa_ospiti.cpp). Confrontare prima i due file `soccorsi.csv` e poi i due `isola.csv`. Ognuno contiene l’intestazione e 64 righe. Le misure del gruppo sono divise per seme e alternativa. I dati dell’isola riguardano il riferimento senza ordini ai giorni 31 e 38. La suite salva le copie concordi in `qa/esiti/ospiti.csv` e `qa/esiti/ospiti-isola.csv`. Il precedente `qa/esiti/soccorsi.csv` appartiene al collaudo di [qa_soccorsi.cpp](../../tests/qa_soccorsi.cpp).

Per ogni seme sottrarre la somma senza ordini da quella con i soccorsi e dividere per sette volte il numero di sfollati presenti al giorno 31 nel centro scelto. Conservare il gruppo anche dopo trasferimenti e rientri. Mantenere nel confronto i tentativi falliti. Calcolare la mediana sui rapporti esatti prima degli arrotondamenti. Se una coppia manca, indicare quante ne rimangono valide e dichiarare non valutabile il criterio complessivo.

On page 44 check the table, the [study](../../docs/OSPITI.md), the contents and the links to and from page 43. Compare both CSV files from the [forecast](../../tests/sim_ospiti.cpp) and [day-by-day check](../../tests/qa_ospiti.cpp). The first tracks each group in two alternatives. The second checks island totals on days 31 and 38 without orders. Give each seed equal weight. Average the exact differences in positions 16 and 17 before rounding. Keep the example on page 43 separate from the study.

Verificare 32 coppie valide, 22 cali, dieci parità e nessun aumento. I due valori centrali sono −871/63 e −856/63, con mediana −1727/126. La soglia mediana di −2 punti è soddisfatta, ma mancano due cali per raggiungere 24. I dieci insuccessi sono verificati direttamente, senza ricavarli dalle parità. Confrontare 567 persone, 3.969 giornate per alternativa e i dati di Carrillos nel seme 38019. Le giornate oltre 68 passano da 123 a 54, i rientri da tre a zero.

Check 32 valid pairs, 22 decreases, ten ties and no increases. The median of −1727/126 clears the −2 point threshold, but 22 decreases fall short of 24. Verify failures at mission completion. Check 567 people and 3,969 person-days per plan. In Carrillos, seed 38019, days above 68 fall from 123 to 54 and returns from three to zero.

## Rientri

Verificare il collegamento dalla pagina 45 alla 43, l'indice, il ritorno e la figura 29 da `30-rientri.bmp`. Per questa schermata usare [ospitalita.cfg](../../scenari/ospitalita.cfg), seme 38007. Avanzare di 30 giorni senza ordini, poi D → Ospitalità → Più ospiti → Soccorsi → Rientri → Giù. Controllare Miguel Guerra, ID 434, primo di 17 a Los Verado. Rientro a Ometepe al giorno 34. Al giorno 36 lo sfollamento riprende a Santa Helena senza un nuovo ordine e a Estanchias Goucho con i soccorsi. Alla chiusura 38 i bisogni sono 75 e 74. Confrontare con [checkHostingPaths](../../tests/sim_tests.cpp) e l'[esempio](../../docs/DESIGN.md#rientri). I due scatti precedenti restano sul seme 1994.

Check the link from page 45 to page 43, the contents entry, the return link and figure 29. Advance 30 days without orders from the Hosting scenario, seed 38007. D → Hosting → Most guests → Relief → Returns → Down shows Miguel Guerra, ID 434, the first of 17 at Los Verado. He returns to Ometepe on day 34. On day 36 he is displaced again, at Santa Helena without a new order and at Estanchias Goucho with relief. Final need is 75 and 74. The preceding two images still use seed 1994.

## Carico

A pagina 46 controllare la figura 30 da `31-carico.bmp`, l'indice, il rimando a pagina 42 e il ritorno. Usare [carico.cfg](../../scenari/carico.cfg), seme 1994, giorno 31 senza ordini. D → Ospitalità → Carico → Più blocchi apre Iguala, dove il carico blocca 12 nuclei su 15. Il nucleo 134 è a pagina due con carico 3 dopo il blocco. Verificare anche la chiave host_load=1 a pagina 13 e la firma SAO_12 con [checkHostLoad](../../tests/sim_tests.cpp).

On page 46 check figure 30, the contents entry and the links to page 42 and back to the contents. Use seed 1994 and advance 30 days without orders. D → Hosting → Load → Most blocked opens Iguala. Load blocks 12 of 15 households. Household 134 on the second page has recovered to 3 after being blocked.

## Sostegno

A pagina 47 controllare la figura 31 da `32-sostegno.bmp`, il rimando a pagina 46, l’indice e il ritorno. Usare [carico.cfg](../../scenari/carico.cfg), seme 1994, e avanzare 30 giorni senza ordini. D → Ospitalità → Carico → Più blocchi → Sostegno apre il confronto di Iguala. La colonna Oggi mostra 12 blocchi sui 15 nuclei. Nelle sette sere future il bisogno totale è 8.504 senza nuovi ordini e 6.627 con i soccorsi. Sinistra da Totali apre il giorno 38 e destra da Totali il 32. Controllare il giorno 36 con soccorsi, il ritorno alla stessa sera da Ordini e la conservazione del centro in Carico. [checkLoadOutlook](../../tests/sim_tests.cpp) verifica le serie.

On page 47 check figure 31, the link to page 46 and navigation through the contents. Use Load, seed 1994 and 30 days without orders. D → Hosting → Load → Most blocked → Support opens Iguala. Today shows 12 blocked offers for 15 households. Future total need is 8,504 without new orders and 6,627 with relief. From Totals, left opens day 38 and right opens day 32. Check the relief branch on day 36, returning to the same evening from Orders and keeping the district in Load.

## Sostegno in 32 partite

A pagina 48 verificare la tabella e il collegamento a pagina 47 e viceversa. La figura di Iguala usa il seme di sviluppo 1994 e resta fuori dallo [studio](../../docs/SOSTEGNO.md). Confrontare i file del [programma delle previsioni](../../tests/sim_sostegno.cpp) e della [prova indipendente](../../tests/qa_sostegno.cpp) dopo l’esecuzione in cartelle separate. Entrambi producono `sostegno.csv` e `isola.csv`, ciascuno con intestazione e 64 righe. Verificare che ogni centro, da G32 a G38, abbia tante giornate di sfollamento quante sono le giornate con ospitante e senza ospitante sommate. La suite salva solo le copie concordi in `qa/esiti/sostegno.csv` e `qa/esiti/sostegno-isola.csv`. Mantenere separata la prova di sviluppo in `qa/prove/ci50c`.

Per ogni seme da 39001 a 39032 sottrarre le giornate senza ospitante del riferimento da quelle con un invio. Conservare tutti i tentativi, anche gli insuccessi. Calcolare la mediana come media degli scarti in posizione 16 e 17 dopo averli ordinati. Se manca una coppia, riportare il motivo e dichiarare il criterio non valutabile. Usare il file dell’isola solo per la verifica nazionale della partita senza ordini ai giorni 31 e 38.

On page 48 check the table, the [study](../../docs/SOSTEGNO.md) and the links to and from page 47. Keep the Iguala example separate. Compare the [forecast](../../tests/sim_sostegno.cpp) with the [independent check](../../tests/qa_sostegno.cpp). Subtract person-days without a host under no new order from those under relief. Retain failed missions and give each seed one vote. Check the median against the two central differences. Use the island file only to check national totals on days 31 and 38 without orders.

Controllare le 32 coppie valide, i 17 cali, le 10 parità, i 5 aumenti e i due scarti centrali di −1 giornata. Nessuna delle due soglie è raggiunta. Verificare a Carrillos il seme 39029. Le giornate di sfollamento salgono da 69 a 117 e quelle senza ospitante da 26 a 66. Tenere separati i dieci pareggi dagli undici insuccessi della missione, valutati alla scadenza.

Check the 32 valid pairs, 17 decreases, 10 ties and 5 increases. Both central differences are −1 day. Neither threshold is met. Verify the 39029 example in Carrillos. Displaced person-days rise from 69 to 117 and those without a host from 26 to 66. Verify the 11 mission failures independently of the 10 ties.

## Consigli

A pagina 49 controllare la figura 32 da `33-consigli.bmp`, il rimando a pagina 37, l’indice e il ritorno. Avviare [turni.cfg](../../scenari/turni.cfg) con seme 1994 e avanzare 38 giorni senza ordini. D → Governo → Consigli mostra Matto Hanmos, giorno 40. Assenza di patto, consenso 69%, servizi 61, tensione 69. Zero patti alla verifica nazionale e uno alla chiusura. Fiducia da 35 a 36. Governo o Esc torna alla previsione nazionale. Al giorno 40 la prossima seduta è il 50, con consenso e tensione sfavorevoli a Santa Helena. Verificare [checkCouncil](../../tests/sim_tests.cpp).

On page 49 check figure 32, the link to page 37, the contents entry and the return link. Advance 38 days without orders in the Shifts scenario with seed 1994. D → Government → Councils shows Matto Hanmos on day 40. No existing pact, 69% support, services 61 and tension 69. Zero pacts at the national check, one at the close. Trust rises from 35 to 36. Government or Esc returns to the national forecast. Starting on day 40, the next meeting is on day 50. Santa Helena fails both support and tension requirements.

## Rinvio

A pagina 50 controllare la figura 33 da `34-rinvio.bmp`, il ritorno alla pagina 49 e l’indice. La galleria di [rinvio.cfg](../../scenari/rinvio.cfg) usa il seme 1994 ma la figura riparte con il seme 2001. Dopo 62 avanzamenti senza ordini aprire D → Governo → Consigli → Rinvio. Verificare giorno 63, Sierra Compos, tensione 83, consenso 36%, riesame il 66 e una revoca nella previsione per il 70. Il terzo archivio di prova in SAO_13 conserva tre giorni residui. La seconda verifica riguarda Nueva Laguana al giorno 87 e la conferma al giorno 90.

On page 50 check figure 33 from `34-rinvio.bmp`, the link to page 49 and the return to the contents. The Review gallery uses seed 1994 and restarts with seed 2001 for this image. Advance 62 days without orders and select D → Government → Councils → Review. Check day 63, Sierra Compos, tension 83, support 36%, review due on day 66 and one revocation forecast through day 70. The third SAO_13 test save has three days left. The second example concerns Nueva Laguana on day 87 and the pact upheld on day 90.

## Durata

A pagina 51 controllare la figura 34 da `35-durata.bmp`, il ritorno alla pagina 50 e l’indice. Lo scenario [rinvio.cfg](../../scenari/rinvio.cfg) usa il seme 2001 per entrambe le figure. Al giorno 63 è visibile l’avviso di indisponibilità durante il riesame. Al giorno 86 scegliere D → Governo → Consigli → Rinvio → Durata. Verificare giorni 87–96, giornate di patto 0 e 10, attesa 0 e 3, patti finali 0 e 1, fiducia 21 e 25. Al giorno 62 le tre giornate in più sono tutte in attesa. Le due copie terminano con un patto e fiducia 25.

On page 51 check figure 34 from `35-durata.bmp`, the link to page 50 and the contents. Both images use the Review scenario with seed 2001. The day 63 warning explains that an open review prevents comparison. On day 86 choose D → Government → Councils → Review → Duration. Check days 87–96, pact-days 0 and 10, waiting 0 and 3, final pacts 0 and 1, trust 21 and 25. Starting on day 62, all three extra pact-days are spent waiting and both copies end with one pact and 25 trust.

## Durata in 32 coppie

A pagina 52 verificare la tabella e il collegamento reciproco con pagina 51. La figura 34 è un esempio di sviluppo e resta esclusa dallo [studio](../../docs/DURATA.md). Il confronto in gioco copre al massimo dieci sere e si blocca durante un riesame. Per lo studio si seguono invece 120 chiusure consecutive senza ordini, dal giorno 2 al 121. Tutti i 32 semi da 40001 a 40032 hanno lo stesso peso.

Eseguire il [conteggio](../../tests/sim_durata.cpp) e il [controllo indipendente](../../tests/qa_durata.cpp) in cartelle separate. Confrontare `durata.csv` e `isola.csv`, rispettivamente 64 e 7.680 righe oltre all’intestazione. La suite deposita i risultati concordi in `qa/esiti/durata.csv` e `qa/esiti/durata-isola.csv`. Conservare separatamente il file di sviluppo `qa/prove/ci39c/durata.csv`.

Per ogni ramo verificare che `outside_days` sia la differenza fra `pact_days` e `waiting_days`. Sottrarre Turni da Rinvio per ciascun seme e calcolare la mediana dal sedicesimo e dal diciassettesimo scarto ordinato. In Rinvio controllare che le aperture coincidano con la somma di conferme, revoche e riesami ancora aperti al giorno 121. Confrontare anche il calendario del governo civile, giorno per giorno.

Controllare 2.701 e 2.873 giornate totali, 71 di attesa in Rinvio e scarto fuori attesa di +101. Cinque aumenti, 27 parità, media +3,15625 e mediana zero. Nessuna soglia raggiunta. Il maggiore scarto assoluto è +41 con il seme 40029. Per la verifica a video aprire Durata al giorno 77. Dal 78 all’87 le due copie mostrano 20 e 30 giornate, di cui zero e tre in attesa. Le 120 sere e le dieci dell’anteprima sono intervalli diversi.

On page 52, **Duration in 32 pairs**, check the table, [study](../../docs/DURATA.md) and links to and from page 51. Exclude the development example in figure 34. Compare the [count](../../tests/sim_durata.cpp) and [independent check](../../tests/qa_durata.cpp) in separate directories. Each pair spans 120 consecutive evenings from day 2 to 121. Deduct waiting days from pact-days in each run, then subtract Shifts from Review. Give all 32 seeds equal weight. Check the median against the two central differences and keep any reviews still open on day 121.

Verify 2,701 and 2,873 pact-days, including 71 under review in the second run, and a gain of 101 days outside review. Five pairs improved and 27 tied. A mean of +3.15625 and median zero leave both targets unmet. The largest absolute difference is +41 with seed 40029. Open Duration on day 77 to check 20 and 30 pact-days from day 78 to 87, including zero and three days under review. Keep this ten-day window separate from the complete study.

## Fonti

A pagina 53 controllare la figura 35 da `36-fonti.bmp` della campagna, il collegamento a pagina 5 e il ritorno all’indice. Nella figura 2 di pagina 5 deve comparire il pulsante **Fonti**. Verificare [la schermata](../../docs/FONTI-IT.png) a Nueva Laguana il primo giorno, seme 1994. Con qualità 92 la tacca della tensione indica 41% e il tratteggio si estende da 40 a 42%. Il laboratorio mantiene i valori esatti e omette il pulsante.

On page 53 check figure 35 from the campaign’s `36-fonti.bmp`, the link to page 5 and the return to the contents. Figure 2 on page 5 should include the **Intel** button. Check [the panel](../../docs/FONTI-EN.png) in Nueva Laguana on day one, seed 1994. At quality 92 the tension marker reads 41% and hatching spans 40 to 42%. The sandbox keeps exact values and omits the button.

## Bollettino

A pagina 54 controllare la figura 36 da `37-bollettino.bmp`, il rinvio alla 53, il ritorno all’indice e il tasto **B** in Nuova partita nel laboratorio. Ai giorni 1, 4, 7 e poi ogni tre giorni il gioco registra le stime dei 26 centri. A pagina 11 controllare SAO_14 e a pagina 13 la voce `bulletin=1`.

Per [la schermata](../../docs/BOLLETTINO-IT.png) usare [bollettino.cfg](../../scenari/bollettino.cfg), seme 1994, Nueva Laguana al giorno 3 dopo due avanzamenti senza ordini. La qualità 92 è quella del primo giorno. Le stime sono 69, 58, 37, 34, 0 e 88. I dati esatti odierni sono 68, 57, 40, 39, 0 e 86. Leggere gli scarti con il segno anche nell’immagine ridotta, in particolare −1 per opposizione e tensione, +3 per servizi e +5 per scorte.

On page 54 check figure 36 from `37-bollettino.bmp`, the links to page 53 and the contents, and **B** in sandbox setup. The game records estimates for all 26 settlements on days 1, 4, 7 and every three days thereafter. Check SAO_14 on page 11 and `bulletin=1` on page 13.

For [the panel](../../docs/BOLLETTINO-EN.png) use [bollettino.cfg](../../scenari/bollettino.cfg), seed 1994, Nueva Laguana on day 3 after advancing two days without orders. Quality 92 refers to day one. The estimates are 69, 58, 37, 34, 0 and 88. The exact figures today are 68, 57, 40, 39, 0 and 86. Check that the signed gaps remain legible at the reduced image size, especially −1 for opposition and tension, +3 for services and +5 for supplies.
