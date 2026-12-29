# Atlante di Sao Madrigal · CI-07

[Schermata effettiva del gioco](CARTA.png) · [Tavola delle 26 vedute](VEDUTE.png)

La carta dà la posizione di un centro. La veduta permette di riconoscerlo al primo sguardo quando si passa da un distretto all'altro. Le quattro sedi istituzionali riprendono le associazioni fra luoghi e centri confermate sul CD. Le architetture, il paesaggio e le attività ritratte sono interpretazioni per questa edizione. Il tramonto o la notte di una veduta fanno parte della composizione e non indicano l'ora di gioco.

## Inventario e formato

| File in arte/ | Dimensioni | Fotogrammi | Uso |
|---|---|---:|---|
| palette.rgb | 256 terne RGB da 8 bit | 1 | Tavolozza comune, 768 byte |
| carta.idx | 646 × 379 | 1 | Carta in rilievo, curve di profondità e zone coltivate |
| tipi.bin | 5 × 256 glifi, celle da 26 × 26 | 1 | Larghezza di un byte e 26 righe di quattro byte per glifo. Altezze nominali 10, 12, 14, 18 e 22 |
| ritratto0.idx – ritratto2.idx | 34 × 38 | 1 per reparto | Occhiali e cravatta, orecchini e giacca verde, berretto e uniforme. Identificano i reparti, non la fisionomia del singolo agente |
| vista0.idx – vista2.idx | 278 × 70 | 1 per classe | Vedute di riserva già presenti, prima tavola anche nel dossier |
| luogo0.idx – luogo25.idx | 278 × 70 | 1 per centro | 19.460 byte ciascuno, 505.960 in totale. Prodotto specifico di CI-07 |

Tutti i file IDX contengono indici senza intestazione, in righe contigue da sinistra a destra, a partire dall'angolo superiore sinistro. Il motore disegna in una memoria di 960 × 540 byte e converte gli indici nei colori del monitor alla presentazione. Il campionamento a vicino più prossimo mantiene nitidi i pixel.

Gli indici 0–47 definiscono interfaccia e segnalazioni, 48–71 il mare, 72–111 la vegetazione, 112–135 la roccia e le facciate, 136–151 la pietra, 152–167 le terre rosse, 168–183 i metalli, 184–199 i toni freddi, 200–219 il cielo caldo, 220–235 le ombre viola, 236–255 il fogliame. Non cambiare l'ordine della tavolozza. La carta identifica l'acqua tramite gli indici inferiori a 72. Le vedute riutilizzano tutte le gamme liberamente.

## Vedute

| ID | Centro | Elementi di riconoscimento |
|---:|---|---|
| 0 | Santa Helena | Parlamento con cupola verde, frontone, colonnato e terrazza sul mare |
| 1 | Carrillos | Consiglio con orologio, ospedale e ambulanza |
| 2 | Iguala | Convoglio sul viadotto ad archi |
| 3 | Morelos | Invaso con cinque paratoie |
| 4 | San Reynosa | Serbatoi, distillazione e nave alla banchina |
| 5 | Diablo Domingo | Torce e terminale illuminato nel turno di notte |
| 6 | Nueva Laguana | Sede dell'opposizione con antenne, drappi azzurri e furgoni |
| 7 | Porta Loreto | Gru portuali e stiva di carico |
| 8 | Ometepe | Chiesa a due campanili |
| 9 | Los Verado | Mercato dei pescatori con tende a righe |
| 10 | Mesa Grande | Altopiano, campagna e silos |
| 11 | Tapajos | Ponte a travatura e furgone rosso |
| 12 | San Valpraiso | Scuola e campo da pallacanestro |
| 13 | Matto Hanmos | Palafitte e argini delle risaie |
| 14 | La Paz | Cappella e lampioni notturni |
| 15 | Compos Reynosa | Trasporto delle casse dal magazzino agricolo |
| 16 | Sierra Compos | Cascata nella gola boscosa |
| 17 | Los Melinos | Tre mulini nella luce dell'alba |
| 18 | Marsala | Tenuta agricola fra filari e cipressi |
| 19 | Paranos | Cinema illuminato e autobus serale |
| 20 | Mesa Caldera | Pennacchio sulla caldera |
| 21 | La Verde | Canoa sul fiume della foresta |
| 22 | Monte Atacama | Osservatorio sotto le stelle |
| 23 | San Jerez | Villaggio su pali e barche nell'estuario |
| 24 | Estanchias Goucho | Palazzo presidenziale, due torri, drappi rossi e cancellata |
| 25 | Cape Paulo | Faro sulla scogliera e vela al tramonto |

## Integrazione e verifica

Il motore mostra le vedute a coordinate (669, 62) nella carta e (116, 104) nello stato locale. Un file di lunghezza errata o assente richiama la veduta generica della classe territoriale. In carta le città maggiori e i villaggi differiscono per raggio e disegno centrale. Il Palazzo usa il rosso e la sede del rivale l'azzurro nel livello geografico. Le unità in movimento misurano 3 × 3 pixel, i civili 2 × 2, entrambi con un bordo scuro. Il motore interpola gli spostamenti per 2.100, 850 o 240 millisecondi in base alla velocità. L'anello delle operazioni in corso percorre quattro raggi da 10 a 13 pixel con un passo ogni 130 millisecondi. Queste animazioni appartengono al codice della carta.

La costa modernizzata nasce dai punti salienti della sagoma di MAP_G. Nella regione interna al margine del 6% su ciascun lato, l'accordo fra la classificazione terra/mare al primo livello DOS e la carta in rilievo è del 91,32%. L'indice 65 è usato come mare sul livello originale. Questa percentuale misura la concordanza di due maschere, non la precisione delle coste. I centri sono posizionati secondo i baricentri del disco e tutti e 26 ricadono su terra. Il confronto è facoltativo e in sola lettura.

### Rigenerazione

Se `arte/tipi.bin` è già presente, la build locale usa direttamente i glifi. Quando il file manca, come nel checkout pubblico, la generazione dei soli caratteri durante la build richiede Python 3 con Pillow e DejaVu Sans Bold installato nel sistema. Il percorso di riferimento Debian è `/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf`. Le altre risorse indicizzate restano invariate.

Per rigenerare anche l'atlante di base e ripetere tutte le verifiche di sviluppo servono inoltre NumPy e SciPy. Eseguire i comandi seguenti dalla radice della copia di lavoro completa.

```sh
mkdir -p build
python3 tools/atlante.py
python3 tools/vedute.py
cmake -S . -B build
cmake --build build --parallel 4
python3 tools/verifica_vedute.py build
ctest --test-dir build --output-on-failure
build/cintel --lang it --place 0 --snapshot build/carta-gioco.bmp
```

Per aggiornare solo le scene, eseguire il secondo generatore e ricopiare i dati con il target CMake `grafica`. Il seme indipendente di ciascuna scena permette di modificarla senza cambiare le altre. La tavola viene rigenerata in `docs/VEDUTE.png`.

La verifica di CI-07 ha confrontato 52 schermate, una per località e lingua, con il file IDX corrispondente. Dimensioni, palette e ciascuno degli indici della veduta coincidono. I 26 contenuti sono tutti diversi. Controllati anche 60 glifi accentati sulle cinque taglie. La schermata iniziale è stata ispezionata visivamente, con distanza fra le etichette di Porta Loreto e Nueva Laguana. Il supporto di scritture oltre il repertorio latino degli attuali caratteri richiederebbe una nuova tabella.

## CI-12B · Simboli delle carte tematiche

La sagoma esprime il livello del valore misurato, indipendentemente dal suo effetto sul gioco. Un triangolo rivolto in basso indica un valore basso, il quadrato un valore intermedio e il triangolo rivolto in alto un valore alto. In particolare, la tensione alta ha il vertice in alto e il riempimento rosso.

| Livello | Triangolo in basso | Quadrato | Triangolo in alto |
|---|---|---|---|
| Consenso | 0–39%, rosso 36 | 40–54%, grigio 11 | 55–100%, azzurro 44 |
| Tensione | 0–40%, verde 29 | 41–60%, ambra 21 | 61–100%, rosso 36 |
| Servizi | 0–39%, rosso 36 | 40–59%, ambra 21 | 60–100%, verde 29 |

Le tre maschere originali in `src/simboli_carta.hpp` occupano 363 byte. Ogni simbolo è un fotogramma statico di 11 × 11 pixel, per righe, con centro (5, 5). Il codice 0 lascia inalterato il fondo, 1 traccia il contorno con l'indice 0 della palette, 2 applica il colore di classe e 3 illumina il bordo con l'avorio 14. La stessa maschera vale per villaggi, città e legenda.

Ogni triangolo contiene 45 pixel di colore, quattro di luce e 30 di profilo. Il quadrato ha rispettivamente 75, sei e 40 pixel. La sagoma dei due triangoli differisce su 60 posizioni, la differenza fra un triangolo e il quadrato è di 42 pixel. Anche quando il verde e l'ambra si riducono a livelli di grigio quasi uguali, il vertice e il bordo diritto distinguono le categorie.

Il provino di CI-12B usa quattro porzioni di `arte/carta.idx` con rilievi, foresta, costa e mare. Contiene 36 campioni a dimensioni reali e i dettagli ingranditi di sei volte senza interpolazione. Per ripeterlo dalla radice del progetto servono Python 3, NumPy, Pillow 9.1 o successivo e DejaVu Sans Bold installato nel sistema. Su Debian i pacchetti sono `python3-numpy`, `python3-pil` e `fonts-dejavu-core`.

```sh
python3 tools/verifica_simboli.py
```

Lo script legge le maschere del codice sorgente, la carta e la palette. Crea la cartella `build/prova-simboli` e vi salva `colore.png` e `monocromia.png`. La prova funziona anche senza compilare il gioco.

In scala di grigio, con la luma approssimata dai pesi 0,299, 0,587 e 0,114, il profilo vale 13 e il riempimento da 163 a 192 su 255. La verifica riguarda i simboli a scala intera. Il collaudo di etichette, cornici di selezione e altri elementi sovrapposti va effettuato sulla schermata completa del motore.

## Traccia / Trace

**Italiano** · [Esempio di Ariel al giorno 3](TRACCIA-IT.png). Confronta i numeri accanto ai luoghi. Il numero **1** indica Carrillos all’invio, alla ricezione e per Ariel oggi. Il numero **2** indica Tapajos, dove si trova oggi Andres. La carta mostra un solo simbolo per distretto. Il 65% è la stima di Andres. Il tragitto intermedio resta ignoto.

Un punto interrogativo (**?**) indica un luogo sconosciuto. Se manca un rapporto, la stima è un trattino. Se è scaduto, la stima rimane visibile con peso nullo. Con **Sinistra/Destra** cambi fonte. Per tornare alla scheda precedente scegli **Provenienza** in basso a sinistra o premi **Esc**.

**English** · [Ariel on day 3](TRACCIA-EN.png). Match the numbers beside the place names. **1** marks Carrillos at dispatch and reception, and Ariel’s location today. **2** marks Tapajos, where Andres is today. Each district has a single marker. The 65% estimate is Andres’s own. The route between recorded locations is unknown.

A question mark (**?**) marks an unknown location. A dash replaces the estimate when no report has arrived. An expired estimate remains visible with zero weight. Use **Left/Right** to switch sources. Choose **Origins** at the bottom left or press **Esc** to return.
