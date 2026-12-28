# Aggiornare le guide di Sao Madrigal

Le guide modificabili sono [it.txt](it.txt) ed [en.txt](en.txt). Le due edizioni seguono la stessa sequenza di 16 pagine. Il generatore usa schermate reali e localizzate della build scelta. Si avvia dalla radice del progetto.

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

Il generatore avvia quattro volte la build in modalità galleria, due volte per lingua, usando un percorso temporaneo separato dai salvataggi del giocatore. La galleria classica contiene 14 schermate. Da quella con `--scenario scenari/legami.cfg` si estrae solo `15-legami.bmp` per pagina 16. La lingua delle schermate cambia con quella del testo. Il programma controlla che i titoli siano estraibili dal PDF, le pagine abbiano margine sufficiente e le due guide abbiano la stessa estensione. Il PDF conserva un indice cliccabile e i segnalibri dei capitoli. Le immagini sono incorporate e la lettura rimane possibile offline.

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

Controllare grafica, lingue, testi, titoli e margini dopo il rendering. Prestare particolare attenzione all'indice, alla tabella delle quattordici azioni, alle soglie di vittoria, alla mappa dei 26 identificatori e alle pagine dell'esperimento e del glossario. Il pacchetto Linux deve contenere i due PDF, i cinque esempi in scenari, README.md, docs/DESIGN.md e docs/SIMULAZIONE.md.

## Variante Legami personali

Controllare le due copertine e i piè di pagina per SAO_3 e SAO_4. A pagina 6 sono spiegate la ricezione delle notizie e la decisione di rientro. Le pagine 11–13 distinguono gli archivi, il selettore del laboratorio e il vincolo sandbox. A pagina 15 il confronto fra crisi.cfg e legami.cfg usa il seme 1994 per 90 giorni con Osservazione. Dopo una modifica al modello verificare entrambi i conteggi di giorni-persona con i comandi riportati nel glossario. Il confronto riguarda due esecuzioni distinte. I quattro rami della schermata B condividono invece la variante attiva.

A pagina 15 verificare i comandi di navigazione. A pagina 16 la seconda riga di Los Verado deve mostrare Fabio Cruz al giorno 61. Controllare le date 60 e 61, le fonti Miguel Lemos e Julia Sosa e le correzioni +8 e −10. Rieseguire [la prova del caso](../../tests/sim_legami.cpp) con i comandi di [SIMULAZIONE.md](../../docs/SIMULAZIONE.md), controllando anche il rientro al giorno 63. L'indice deve aprire il caso e il collegamento in fondo alla pagina deve riportare all'indice.

## Simboli cartografici

A pagina 5 controllare le sigle P per Palazzo e Q per il quartier generale anche in inglese. Verificare i tre intervalli di ciascuna carta contro la legenda a video. Il triangolo verso il basso, il quadrato e il triangolo verso l'alto indicano rispettivamente valori bassi, medi e alti. Le classi media e alta iniziano a 40 e 55 per il consenso civile, 41 e 61 per la tensione, 40 e 60 per i servizi. Anche se la scala dei colori della tensione è invertita, le forme seguono sempre il valore crescente. La campagna usa stime locali e il laboratorio dati esatti. Dopo una modifica rieseguire la generazione delle 16 pagine per lingua e verificare la tabella e lo spazio sopra il piè di pagina.
