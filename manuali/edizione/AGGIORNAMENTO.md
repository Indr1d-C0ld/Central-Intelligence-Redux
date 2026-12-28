# Aggiornare le guide di Sao Madrigal

Le guide modificabili sono [it.txt](it.txt) ed [en.txt](en.txt). Le due edizioni seguono la stessa sequenza di 20 pagine. Il generatore usa schermate reali e localizzate della build scelta. Si avvia dalla radice del progetto.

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

Il generatore avvia sei volte la build in modalità galleria, tre volte per lingua, usando un percorso temporaneo separato dai salvataggi del giocatore. La galleria classica contiene 14 schermate. Con `--scenario scenari/legami.cfg` la galleria contiene 16 schermate. Da questa si estraggono `15-legami.bmp` per pagina 16 e `16-percorsi.bmp` per pagina 17. Con `--scenario scenari/nuclei.cfg` si ottengono 18 schermate. Da questa galleria si estraggono `17-nucleo.bmp` per pagina 19 e `18-separazioni.bmp` per pagina 20. La lingua delle schermate cambia con quella del testo. Il programma controlla che i titoli siano estraibili dal PDF, le pagine abbiano margine sufficiente e le due guide abbiano la stessa estensione. Il PDF conserva un indice cliccabile e i segnalibri dei capitoli. Le immagini sono incorporate e la lettura rimane possibile offline.

## Formato dei testi

- Tre trattini su una riga separano le pagine. La prima riga della pagina diventa il titolo. Le prime due pagine fungono da copertina e indice.
- Ogni paragrafo usa una sola riga. Il cancelletto iniziale introduce un sottotitolo. Il punto esclamativo iniziale mette il paragrafo in evidenza.
- Una riga che inizia con una barra verticale contiene una riga di tabella con due, tre o quattro celle separate dalla stessa barra.
- Il dollaro iniziale introduce un comando monospaziato.
- La chiocciola iniziale indica una schermata del comando --gallery, seguita dal nome senza estensione, una barra verticale e la didascalia.

Aggiornare i due testi insieme quando variano comandi, azioni, presupposti numerici, esiti o archivi. Dopo un intervento sulla simulazione, rieseguire la verifica del primo ordine e la coppia di Carrillos. In particolare i valori dei giorni 1, 8 e 31 compaiono anche in [DESIGN.md](../../docs/DESIGN.md).

## Verifica delle pagine

```sh
mkdir -p /tmp/ci-guide-render
pdftoppm -scale-to 1200 -png manuali/edizione/Sao-Madrigal-IT.pdf /tmp/ci-guide-render/IT
pdftoppm -scale-to 1200 -png manuali/edizione/Sao-Madrigal-EN.pdf /tmp/ci-guide-render/EN
pdftotext -layout manuali/edizione/Sao-Madrigal-IT.pdf /tmp/ci-guide-render/it.txt
pdftotext -layout manuali/edizione/Sao-Madrigal-EN.pdf /tmp/ci-guide-render/en.txt
```

Controllare grafica, lingue, testi, titoli e margini dopo il rendering. Prestare particolare attenzione all'indice, alla tabella delle quattordici azioni, alle soglie di vittoria, alla mappa dei 26 identificatori e alle pagine dell'esperimento e del glossario. Il pacchetto Linux deve contenere i due PDF, i sette esempi in scenari, README.md, docs/DESIGN.md e docs/SIMULAZIONE.md.

## Variante Legami personali

Controllare le due copertine e i piè di pagina per SAO_3, SAO_5 e SAO_6. A pagina 6 sono spiegate la ricezione delle notizie e la decisione di rientro. Le pagine 11–13 distinguono gli archivi, il selettore del laboratorio e il vincolo sandbox. A pagina 15 il confronto fra crisi.cfg e legami.cfg usa il seme 1994 per 90 giorni con Osservazione. Dopo una modifica al modello verificare entrambi i conteggi di giorni-persona con i comandi riportati nel glossario. Il confronto riguarda due esecuzioni distinte. I quattro rami della schermata B condividono invece la variante attiva.

A pagina 15 verificare i comandi di navigazione. A pagina 16 la seconda riga di Los Verado deve mostrare Fabio Cruz al giorno 61. Controllare le date 60 e 61, le fonti Miguel Lemos e Julia Sosa e le correzioni +8 e −10. Rieseguire [la prova del caso](../../tests/sim_legami.cpp) con i comandi di [SIMULAZIONE.md](../../docs/SIMULAZIONE.md), controllando anche il rientro al giorno 63. L'indice deve aprire il caso e il collegamento in fondo alla pagina deve riportare all'indice.

## Simboli cartografici

A pagina 5 controllare le sigle P per Palazzo e Q per il quartier generale anche in inglese. Verificare i tre intervalli di ciascuna carta contro la legenda a video. Il triangolo verso il basso, il quadrato e il triangolo verso l'alto indicano rispettivamente valori bassi, medi e alti. Le classi media e alta iniziano a 40 e 55 per il consenso civile, 41 e 61 per la tensione, 40 e 60 per i servizi. Anche se la scala dei colori della tensione è invertita, le forme seguono sempre il valore crescente. La campagna usa stime locali e il laboratorio dati esatti. Dopo una modifica rieseguire la generazione delle 20 pagine per lingua e verificare la tabella e lo spazio sopra il piè di pagina.

## Percorsi

Controllare il riferimento a SAO_5 a pagina 11 e l'avviso sulla compatibilità con la versione 0.2.0 a pagina 17. Aprire la pagina 17 dall'indice in entrambe le lingue e verificare la figura 9. Nello scenario legami.cfg con seme 1994 senza ordini, Fabio Cruz parte da Santa Helena il giorno 21 e arriva a Los Verado. Al giorno 61 conta 41 giorni di sfollamento. Il rientro del giorno 63 è escluso dai 42 giorni totali. Da un archivio SAO_4 al giorno 61 la data di partenza si ricava dal contatore ma manca il distretto di origine. La schermata della guida deve provenire da una partita nuova, con origine documentata. Verificare anche la dicitura relativa agli ultimi quattro episodi e la distinzione tra archivio importato e storia con episodi rimossi.

## Nuclei di convivenza

La pagina 18 usa solo testo e tabella. Verificare che l'indice la apra in entrambe le lingue e che il collegamento in fondo ritorni all'indice. Controllare le tre gallerie da 14, 16 e 18 immagini. A pagina 11 controllare i tre formati di scrittura e la lettura da SAO_2 a SAO_6. A pagina 13 la voce households richiede i legami nelle modalità positive. Aggiornare insieme il glossario e il numero di esempi quando cambia la cartella scenari.

Provare Off, Osserva e Influenza nel laboratorio con Legami personali. Sulla scheda Legami tenere distinta la correzione di rientro delle fonti dal segnale dei conviventi. L'esempio +4 − 3 = +1 è ipotetico. Per i risultati misurati eseguire i due comandi della pagina 18 e controllare la politica Osservazione con seme 1994 e 90 avanzamenti. Sono attesi 32.861 giorni-persona con nuclei-controllo.cfg e 32.695 con nuclei.cfg.

## Ieri e oggi

Pagina 19, figura 10. Verificare che l'indice apra la pagina e che il titolo e la didascalia siano estraibili. La cattura viene dalla partita con Influenza. Al giorno 61 con seme 1994 Fabio Cruz è già a Santa Helena, seconda pagina e seconda riga. Ieri era sfollato a Los Verado. Il segnale è +4 per Eva Roca a casa, mentre Carmen Cruz in un altro rifugio contribuisce zero. Con nuclei-controllo.cfg la galleria ha anch'essa 18 immagini e mostra Fabio a Los Verado, prima pagina e seconda riga. Evitare di sostituire le immagini di Legami e Percorsi delle pagine 16 e 17 con quelle delle partite con nuclei.

Verificare Profilo, Nucleo, Esc e ritorno alla stessa pagina. Nel primo giorno la situazione precedente è ignota. Il secondo esempio usa seme 1999. Al giorno 26 Rita Rivera riceve −6 per due conviventi nello stesso rifugio ieri. Tony Garcia oggi è tornato a casa ma contribuisce ancora −3 al segnale della giornata.

## Piattaforme e seguito di Fabio

Controllare Windows, Debian 13 e Linux x86-64 sulle copertine e i tre comandi di avvio a pagina 3. Conservare il riferimento alla shell Linux per CINTEL_VOLUME. A pagina 19 verificare il giorno 63 anche con Influenza. Dopo il rientro al giorno 61 Fabio si sfolla di nuovo a Los Verado, mentre in Osserva torna a Santa Helena proprio il giorno 63.

## Separazioni e ricongiungimenti

Verificare il rinvio dalle pagine 12 e 14 e l'apertura della pagina 20 dall'indice in entrambe le lingue. La figura 11 usa nuclei.cfg con il seme 1994 e un confronto di 30 giorni dal giorno 1. La riga Osservazione riporta 441 nuclei, 0 iniziali, 205 inizi, 0 ricongiungimenti a casa e 3 in rifugio, 202 finali e 2.751 giornate separate su 13.230 giorni-nucleo. Il comando nella guida usa invece l'orizzonte di 90 giorni. Per confrontarlo con la figura impostare `--days 30`. A 90 giorni il rapporto atteso è 18.185 su 39.690. Verificare anche la scelta della lingua del file con `--lang it` e `--lang en`.

La schermata di pagina 19 conserva il giorno 61. La schermata del confronto deve ripartire dal giorno 1 anche se la galleria ha appena mostrato Fabio. Controllare che la riga evidenziata nella scheda personale sia leggibile nelle due lingue.
