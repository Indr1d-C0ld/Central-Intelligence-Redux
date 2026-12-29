# Modello nativo SAO_3, SAO_5, SAO_6, SAO_7, SAO_8, SAO_9, SAO_10, SAO_11, SAO_12, SAO_13 e SAO_14

Il contratto C++20 è in [sim.hpp](../sim/sim.hpp). Le transizioni si trovano in [sim.cpp](../sim/sim.cpp), il formato di persistenza e l'esportazione in [io.cpp](../sim/io.cpp). La libreria non richiede SDL. La tabella di progetto in [DESIGN.md](DESIGN.md) documenta azioni, esiti e bilanciamento.

## Prove autonome

Dalla radice del progetto, con GCC 14 o un compilatore C++20 compatibile, eseguire i comandi seguenti. I test usano le asserzioni e richiedono una build senza NDEBUG.

```sh
g++ -std=c++20 -O2 -Wall -Wextra -Wpedantic -Isim tests/sim_tests.cpp sim/*.cpp -o /tmp/cintel-tests
/tmp/cintel-tests
g++ -std=c++20 -O3 -Isim tests/sim_balance.cpp sim/*.cpp -o /tmp/cintel-balance
/tmp/cintel-balance 20 45 > /tmp/serie45.csv
/tmp/cintel-balance 20 85 > /tmp/serie85.csv
/tmp/cintel-balance 20 100 > /tmp/serie100.csv
cmp tests/sim_balance_45.csv /tmp/serie45.csv
cmp tests/sim_balance_85.csv /tmp/serie85.csv
cmp tests/sim_balance_100.csv /tmp/serie100.csv
```

Le prove verificano connettività, limiti degli indicatori, conteggi, attività autonoma, mosse incompatibili, effetti pendenti, dati danneggiati, cambio di lingua, equivalenza binaria dei salvataggi dopo ricarica e altri 140 giorni, configurazioni limite e quattro rami per seme. Nelle tabelle di regressione i codici politica da 0 a 3 rappresentano osservazione, soccorsi, opposizione e pressione. La colonna contratto registra la dipendenza con segno.

## Scenari

Duplicare [sao.cfg](../scenari/sao.cfg) oppure [crisi.cfg](../scenari/crisi.cfg). Una chiave numerica per riga. I commenti iniziano con `#`. Chiavi ignote, duplicate, valore negativo o fuori intervallo vengono respinti. I campi omessi mantengono il valore iniziale.

| Chiave | Intervallo | Predefinito | Significato |
|---|---:|---:|---|
| seed | 0–4294967295 | 1994 | Inizializzazione della popolazione, degli shock e degli ordini |
| sandbox | 0–1 | 0 | 1 attiva il laboratorio senza scadenza |
| contacts | 0–1 | 0 | Attiva i legami personali solo se sandbox vale 1 |
| review | 0–1 | 0 | Rinvio delle revoche locali. Richiede solo sandbox=1 |
| bulletin | 0–1 | 0 | Bollettino ogni tre giorni. Richiede solo sandbox=1 |
| host_load | 0–1 | 0 | Carico, richiede hosting=1 |
| hosting | 0–1 | 0 | Ospitalità. Richiede sandbox=1, contacts=1 e households=1 oppure 2 |
| shifts | 0–1 | 0 | Turni di assistenza. Richiede sandbox=1 e contacts=1 |
| mutual | 0–1 | 0 | Mutuo aiuto. Richiede sandbox=1 e contacts=1 |
| provenance | 0–1 | 0 | Memoria del luogo di scambio. Richiede sandbox=1 e contacts=1 |
| households | 0–2 | 0 | 1 osserva, 2 applica la correzione. Entrambi richiedono sandbox=1 e contacts=1 |
| coordination | 0–1 | 0 | Attiva Presidi con sandbox=1. Indipendente da legami e nuclei |
| difficulty | 1–3 | 2 | 1 difficile, 2 media, 3 facile |
| crisis | 0–100 | 45 | Pressione strutturale sui servizi |
| repression | 0–100 | 55 | Coprifuoco, tensione, legittimità, rischio degli agenti |
| rumors | 0–100 | 45 | Livello di fondo delle voci |
| budget | 0–10000 | 120 | Crediti iniziali |
| deadline | 10–3650 | 120 | Ultimo giorno di campagna |
| density | 8–128 | 52 | Campione per centro a cui si aggiungono 8 vertici nazionali |

La densità modifica gli individui e la disponibilità locale di lavoratori e medici. Per un confronto sulla sola repressione conviene mantenere gli altri valori costanti, compresa la densità. La geometria della carta, le definizioni delle azioni e le regole del modello si modificano nei sorgenti e richiedono una nuova build.

## Riproducibilità

```sh
./build/cintel --scenario scenari/sao.cfg --seed 1994 --days 119 --policy opposition --csv /tmp/campagna.csv
./build/cintel --scenario scenari/crisi.cfg --days 90 --compare 20 --csv /tmp/rami.csv
```

Il giorno iniziale è 1. Il primo comando arriva al giorno 120. Il secondo produce 80 osservazioni finali al giorno 91. Il confronto in gioco copia lo stato corrente incluse le code in corso. Quello da riga di comando crea una nuova partita per ogni seme. Gli shock e il rumore individuale dipendono da seme, giorno, soggetto e canale. Gli esiti delle missioni usano uno stato casuale distinto, che avanza quando si effettuano certe scelte. Quindi i rami condividono il calendario esterno anche se fanno un numero diverso di ordini.

- Osservazione lascia lavorare il mondo e completa gli ordini ereditati.
- Soccorsi usa mediazione, verifica e aiuto nelle zone con più tensione rispetto ai servizi.
- Opposizione tenta di acquisire fiducia, patti, accesso ai media e credito occidentale, poi il Palazzo. Passa al sostegno delle istituzioni dopo il cambio.
- Pressione ruota fra i distretti usando scioperi, voci coperte e presidi.

## Variante del laboratorio con legami personali

[legami.cfg](../scenari/legami.cfg) duplica [crisi.cfg](../scenari/crisi.cfg) aggiungendo la sola riga `contacts=1`. I due file inizializzano gli stessi abitanti, quartieri, opinioni, fondi e agenti. Se il file richiede i contatti, deve specificare anche `sandbox=1` indipendentemente dall'ordine delle chiavi. Il programma valida il file prima di applicare le opzioni della riga di comando. Una seconda dichiarazione di una stessa chiave oppure una combinazione non ammessa causa un errore e lascia intatta la configurazione precedente.

```sh
./build/cintel --scenario scenari/crisi.cfg --seed 1994 --days 90 --compare 20 --csv /tmp/classico.csv
./build/cintel --scenario scenari/legami.cfg --seed 1994 --days 90 --compare 20 --csv /tmp/legami.csv
```

Per ogni politica allineare le righe per seme e confrontare giorni-persona, picco, consenso, servizi e numero di cambi di governo. Nei due rami le estrazioni per le missioni partono dallo stesso stato. Il calendario delle notizie personali usa una funzione distinta di seme, giorno, persona e tipo di legame, senza estrazioni dal generatore delle missioni.

| Campo C++ | Intervallo e significato |
|---|---|
| `Config::contacts` | Falso per la campagna e il laboratorio classico |
| `Person::contacts[0]` | Vicino con lo stesso centro di residenza |
| `Person::contacts[1]` | Collega con lo stesso centro di lavoro |
| `Contact::person` | Indice stabile in `World::people`, pari a -1 quando i legami sono spenti |
| `Contact::trust` | Fiducia diretta nella fonte tra 5 e 95 a rete attiva |
| `Contact::report` | Stima personale del consenso civile tra 0 e 100 |
| `Contact::lastDay` | Ultimo giorno di ricezione, zero prima del primo rapporto |
| `Person::influence` | Correzione del segnale sociale da -8 a +8 |
| `Person::returnBias` | Variazione della probabilità di rientro da -10 a +10 punti percentuali |

La coppia di contatti è direzionale e stabile. Il calcolo giornaliero legge una copia dei valori della sera precedente. I dettagli delle regole e i limiti sono nella sezione dedicata di [DESIGN.md](DESIGN.md).

## Nuclei di convivenza

[Controllo](../scenari/nuclei-controllo.cfg) e [Influenza](../scenari/nuclei.cfg) derivano da legami.cfg con l'aggiunta di `households=1` e `households=2`. Per confrontare i modelli, accoppiare le righe per seme e politica.

```sh
./build/cintel --scenario scenari/nuclei-controllo.cfg --seed 1994 --days 90 --compare 1 --csv /tmp/A.csv
./build/cintel --scenario scenari/nuclei.cfg --seed 1994 --days 90 --compare 1 --csv /tmp/B.csv
```

Per ogni distretto si ordinano gli abitanti ammessi con il canale deterministico 580 e si sceglie la dimensione 2–4 con il canale 581, senza consumare estrazioni delle missioni. Restando in cinque si evita di assegnarne quattro e lasciare un singolo. La densità minima garantisce almeno due candidati. `Person::household` è il minimo indice del gruppo o −1 per gli esclusi. La preparazione costa al massimo O(n log n), il calcolo giornaliero O(n) in tempo e memoria.

Per chi era già sfollato la sera precedente, `householdBias` vale 4 volte il numero di altri conviventi a casa e non sfollati meno 3 volte il numero di altri conviventi sfollati nello stesso rifugio, limitato a [−8, +8]. Altrimenti vale zero. Solo in modalità 2 la soglia è 25 oppure 38 più `returnBias` delle fonti più `householdBias`, rispettivamente per il rientro ordinario e assistito. Si verifica ciascun criterio con la stessa estrazione intera da 0 a 99. Il CSV rimane invariato.

SAO_6 aggiunge la modalità 1 o 2 dopo le 26 righe locali e, dopo il registro di SAO_5, una riga `household householdBias` per persona. Si verificano la partizione ricostruita dal seme e i segnali ricalcolati dalle posizioni precedenti. I rientrati oggi erano sfollati ieri, i partiti oggi erano ancora fuori dal rifugio. Dati mancanti o incoerenti causano il rifiuto atomico. Gli archivi da SAO_2 a SAO_5 restano privi di nuclei. I lettori precedenti non aprono SAO_6.

## Picco e durata degli sfollamenti

Un numero di sfollati a fine periodo descrive una sola giornata. Per confrontare crisi di diversa durata il CSV di `--compare` conserva le sedici colonne iniziali e aggiunge quattro campi. Il CSV della cronologia giornaliera mantiene le sue quattordici colonne. Le intestazioni seguono la lingua attiva.

| Campo italiano | Campo inglese | Significato |
|---|---|---|
| `picco_sfollati` | `displaced_peak` | Massimo numero di persone sfollate nello stesso giorno |
| `giorno_picco` | `peak_day` | Primo giorno del calendario in cui si raggiunge quel massimo positivo. Zero se non vi sono sfollati |
| `giorni_persona` | `person_days` | Somma delle presenze giornaliere in stato di sfollamento |
| `giorni_osservati` | `observed_days` | Numero di giornate effettivamente campionate, comprese quelle con zero sfollati |

Il calcolo `ci::displacement(world, afterDay)` legge le sole righe disponibili di `history` con giorno strettamente successivo ad `afterDay`. Il ramo che parte al giorno 20 per trenta giorni comprende i giorni da 21 a 50. Una finestra vuota restituisce quattro zeri. Una persona lontana da casa per tre giorni genera tre giorni-persona. Tre persone sfollate per un solo giorno producono la stessa somma e un picco maggiore. La misura cumulata non distingue individui unici o episodi ripetuti. Per confrontare durate diverse si può dividere la somma per i giorni osservati, solo quando questi sono positivi.

### Caso riproducibile nel laboratorio

```sh
./build/cintel --lang it --scenario scenari/crisi.cfg --seed 1994 --days 90 --compare 1 --csv /tmp/sfollamenti.csv
```

| Politica | Sfollati al giorno 91 | Picco | Primo giorno del picco | Giorni-persona dal giorno 2 al 91 |
|---|---:|---:|---:|---:|
| Osservazione | 482 | 496 | 66 | 32.680 |
| Soccorsi | 478 | 493 | 80 | 28.083 |
| Opposizione | 517 | 522 | 88 | 33.716 |
| Pressione | 486 | 499 | 88 | 32.209 |

In questa prova il ramo Soccorsi termina con quattro sfollati in meno rispetto a Osservazione. Sommando tutte le giornate si rilevano 4.597 giorni-persona in meno. Il risultato dipende dal modello, dallo scenario e dal seme scelti. Le misure si ricavano dai dati già presenti in archivio senza consumare estrazioni casuali. Per confronti su intervalli storici remoti occorre considerare il limite di conservazione della cronologia.

## Due indici di consenso

Il consenso nazionale è la media intera delle lealtà individuali, sulla scala 0–100 orientata al movimento civile. L'indice per sito assegna a ciascun individuo una sede sintetica di casa e una di lavoro nel rispettivo distretto. I conteggi ricavati dal disco DOS sommano a 808 sedi. La costante `sites` in [World::stats](../sim/sim.cpp) li elenca nell’ordine dei [26 centri](../sim/luoghi.inc). Si calcola la media intera di ciascuna sede e poi la media delle sedi non vuote. Il primo indice dà lo stesso peso agli individui, il secondo alle sedi frequentate. Le due serie possono divergere.

L'aggregazione alternativa si ispira ai riscontri del codice DOS. Le sedi individuali, la granularità giornaliera e la scala continua del modello impediscono un confronto numerico diretto con una partita DOS. Nel programma storico i punteggi più bassi favoriscono l'opposizione. Nell'edizione corrente il verso è invertito.

## Archivi e localizzazione

Bollettino ha precedenza e usa SAO_14. Senza Bollettino, Rinvio usa SAO_13. In sua assenza Carico usa SAO_12. Senza Carico, Ospitalità usa SAO_11. In sua assenza Turni usa SAO_10. Senza entrambi, Mutuo aiuto usa SAO_9. I formati seguenti si applicano quando le sei opzioni sono spente. La campagna e il laboratorio classico continuano a scrivere SAO_3. Senza Presidi né Provenienza, con legami attivi e nuclei disattivati il laboratorio scrive SAO_5, anche senza episodi. Con i nuclei senza Presidi né Provenienza scrive SAO_6. Provenienza usa sempre SAO_8. Legge anche SAO_4. La versione identifica la variante. Dopo gli effetti pendenti la sezione comune a SAO_4 e SAO_5 contiene il numero atteso di persone e il numero di contatti per persona, fissato a due. Seguono le due correzioni individuali e i valori dei contatti. Il caricatore controlla dimensioni, indici, domicilio e lavoro condivisi, assenza di collegamenti a se stessi e duplicati, date e intervalli. Eventuali errori lasciano intatta la partita. È possibile riprendere anche senza il file esterno dello scenario. Le versioni del programma precedenti alla variante non leggono SAO_4.

SAO_5 aggiunge dopo l'intera rete il giorno `journalStart` di copertura continua, 1 per una partita nuova. Nell'ordine delle persone seguono una riga `earlierEvacuations numero` e da zero a quattro righe `departed origin shelter returned`. Il flag vale 1 solo quando una quinta partenza ha sostituito un episodio. Gli indici dei distretti vanno da 0 a 25. Una fuga parte da un centro collegato al rifugio e il rifugio deve differire da casa. La durata è `returned - departed`, oppure `giorno attuale + 1 - departed` per l'ultimo episodio ancora aperto con `returned = 0`.

Alla lettura di SAO_4 la copertura inizia nel giorno salvato. Per chi risulta ancora fuori casa si conserva un solo episodio con `departed = giorno salvato + 1 - displacedDays`, origine ignota −1 e rifugio pari al distretto corrente. Solo questo primo episodio può avere origine ignota e precedere o coincidere con l'inizio della copertura. I viaggi già conclusi non vengono ricostruiti. La versione 0.2.0 non apre SAO_5. Per tornare alla versione precedente conservare una copia di SAO_4.

Si controllano i limiti prima di allocare gli episodi, l'ordine senza sovrapposizioni, le date, gli indici, la coerenza con attività, durata e posizione e i conteggi per distretto. Sul tratto di calendario coperto integralmente il totale giornaliero deve coincidere con la cronologia nazionale. Sul tratto incompleto gli episodi conservati forniscono solo un limite inferiore. Le esportazioni CSV mantengono le stesse colonne. Le prove in [sim_tests.cpp](../tests/sim_tests.cpp) coprono anche l'importazione, la ripresa in un'altra lingua, il rifiuto atomico, la prima quinta fuga al giorno 261 nel caso di prova e il registro vuoto.

Ogni salvataggio contiene un'identificazione di versione, un controllo d'integrità non crittografico, la configurazione, il generatore casuale, gli indicatori, le persone, gli agenti, i due testi dei dispacci e dell'esito, la serie storica e gli effetti pendenti. Il caricamento ricostruisce le parti immutabili dal seme e dalla versione, valida una copia temporanea e la sostituisce alla partita solo a controlli completati. La scrittura rinomina un file temporaneo nella stessa directory. Il limite di lettura è 4 MiB. Il formato non importa archivi DOS.

La cronologia registra una riga per giorno, a partire dalla creazione del mondo. Ogni avanzamento campiona il nuovo giorno dopo le missioni, la società e il governo. La riga corrente resta aperta fino al prossimo avanzamento. Ogni ordine confermato aggiorna subito il saldo su quella stessa riga, anche in pausa. Un ordine rifiutato lascia il saldo intatto. Il salvataggio e il CSV riportano quindi la disponibilità effettiva del momento. Per esempio al giorno 1, con fondi iniziali 120, un’osservazione da 3 crediti lascia 117 nella colonna bilancio.

Al caricamento di un archivio SAO_2 o SAO_3 precedente alla correzione il modello usa il saldo effettivo del mondo per la sola riga corrente. Le righe di giorni già trascorsi conservano i valori memorizzati, che possono precedere le spese effettuate in pausa. Gli importi mancanti non si possono ricostruire con certezza.

Si conservano al massimo 512 dispacci e 7.300 giorni storici. Al superamento della soglia si scartano rispettivamente i 64 o i 365 record più vecchi. Gli indicatori persistenti restano nel mondo. Per serie estese esportare periodicamente il CSV. Il limite tecnico di avanzamento è il giorno 1.000.000.

Le descrizioni dei ruoli e degli stati derivano da identificatori numerici. Le tabelle bilingui degli ordini sono indicizzate nello stesso ordine. Ogni nuovo messaggio deve fornire le due traduzioni. La lingua della sessione prevale su quella del salvataggio. Si consiglia di rieseguire la prova di equivalenza dopo qualsiasi modifica. Per cambiamenti a geometria, identificatori o generazione di nomi e collegamenti, occorre aumentare la versione dell'archivio oppure migrare esplicitamente i dati.

## Interventi iniziali per distretto

Il formato `district.ID.campo=valore` usa un ID decimale da 0 a 25 senza zeri iniziali. Le chiavi sono comuni alle due lingue. I cinque valori ammessi sono interi tra 0 e 100. Le chiavi assenti lasciano invariata la generazione ordinaria.

| Campo | Effetto iniziale |
|---|---|
| support | Media esatta delle lealtà iniziali e correnti nel centro. Si traslano le preferenze e si distribuisce il residuo entro gli estremi. Cambiano anche le opinioni di riferimento e la propensione locale |
| services | Servizi e corrispondente variazione del bisogno dei residenti |
| rumors | Voci e dispersione dell'opinione individuale |
| supply | Scorte, con effetto inverso sul bisogno |
| tension | Tensione e timore iniziale |

| ID | Centro | ID | Centro |
|---:|---|---:|---|
| 0 | Santa Helena | 13 | Matto Hanmos |
| 1 | Carrillos | 14 | La Paz |
| 2 | Iguala | 15 | Compos Reynosa |
| 3 | Morelos | 16 | Sierra Compos |
| 4 | San Reynosa | 17 | Los Melinos |
| 5 | Diablo Domingo | 18 | Marsala |
| 6 | Nueva Laguana | 19 | Paranos |
| 7 | Porta Loreto | 20 | Mesa Caldera |
| 8 | Ometepe | 21 | La Verde |
| 9 | Los Verado | 22 | Monte Atacama |
| 10 | Mesa Grande | 23 | San Jerez |
| 11 | Tapajos | 24 | Estanchias Goucho |
| 12 | San Valpraiso | 25 | Cape Paulo |

```sh
./build/cintel --scenario scenari/controllo.cfg --place 1
./build/cintel --scenario scenari/ospedale.cfg --place 1
```

Entrambi usano il seme 1994. Cambia solo `district.1.services`. L'intervento è applicato dopo la generazione, senza consumare estrazioni casuali, prima della prima osservazione nazionale e dell'indice per sito. Nuova partita conserva gli interventi della configurazione attiva. Valori iniziali li rimuove. In campagna i valori locali restano soggetti all'errore dei rapporti.

SAO_3 memorizza i 130 campi locali anche quando il file di scenario esterno è assente. I salvataggi preliminari SAO_2 sono letti senza interventi locali. Le vecchie build non leggono SAO_3. Le prove hanno confrontato byte per byte le 720 campagne di regressione prima e dopo l'estensione. Per testare la migrazione si può passare un archivio SAO_2 come primo argomento a `/tmp/cintel-tests`.

## Seguire Fabio Cruz

Eseguire dalla radice dei sorgenti. La prima prova richiede solo C++20 e i file locali dello scenario. Il terzo comando apre il gioco compilato.

```sh
g++ -std=c++20 -Wall -Wextra -Wpedantic -Isim tests/sim_legami.cpp sim/sim.cpp sim/io.cpp -o /tmp/sim_legami
/tmp/sim_legami
./build/cintel --scenario scenari/legami.cfg --seed 1994 --place 9
```

A Los Verado avanza di 60 giorni senza ordini. Al giorno 61 premi P, seleziona Fabio Cruz alla seconda riga della prima pagina e apri Legami. Seleziona un nome per seguire la fonte. Indietro, Esc o clic destro ripristinano la persona e la pagina precedenti. Profilo mostra di nuovo la scheda individuale. Una stima assente è ignota. Una stima scaduta rimane consultabile e smette di contribuire al segnale.

Il test verifica percezioni del giorno 60, ricezione il 61 e correzioni +8 e −10. Ricostruisce anche l'estrazione giornaliera di rientro senza modificare lo stato del gioco. Il giorno 61 la probabilità assistita scende dal 38% al 28% ed esce 28. Fabio resta in rifugio fino al giorno 62 incluso. Il giorno 63 la soglia è 30 ed esce 5. Cercalo a Santa Helena, prima riga della pagina 2. In [DESIGN.md](DESIGN.md#due-segnali-di-segno-opposto-per-fabio-cruz) trovi l'interpretazione e i limiti del confronto.

## Ascolto

Nel laboratorio con Legami personali, seguire [la prova di Fabio](#seguire-fabio-cruz). Al giorno 61 aprire Ascolto da Legami. Si possono usare mouse o Tab e Invio. Legami o Esc ripristina la scheda delle fonti. La lingua si cambia con L. F5 conserva la partita corrente. Dopo F9, riaprire la previsione per calcolarla sul mondo caricato.

`World::forecastListening(int id) const` restituisce una `ci::ListeningForecast`. L'identificatore è l'indice stabile della persona in `World::people`, distinto dalla posizione nella lista dei presenti. Per Fabio vale 21. In campagna, senza legami, con indice o contatto fuori intervallo o senza un giorno successivo valido, `available` è falso. Dal giorno 999.999 si può ancora prevedere il giorno 1.000.000.

L'ascolto precede le missioni, gli spostamenti e l'aggiornamento dei distretti. La funzione copia il mondo e porta avanti di un giorno il calendario della copia. Richiama la stessa routine `listen` della partita, limitando la ricezione al solo soggetto. Le fonti forniscono i dati della sera precedente. L'ordine di valutazione dei destinatari non modifica queste informazioni. La routine conserva nel risultato le due notizie e i contributi effettivi prima della divisione. Il calcolo lascia invariati il mondo, il generatore casuale e il formato degli archivi.

| Campo | Interpretazione |
|---|---|
| `day` | Giorno di ricezione previsto, G + 1 |
| `contacts[k]` | Stato dopo l'ascolto, vicino per k = 0 e collega per k = 1 |
| `weights[k]` | Contributo firmato del rapporto al segnale di opinione, prima della divisione |
| `influence` | Somma dei contributi divisa per 700, troncata verso zero e limitata fra −8 e +8 |
| `returnBias` | Correzione del rientro dei soli contatti fra −10 e +10 punti percentuali. Esclude il contributo dei conviventi |

Con `lastDay = 0` il rapporto è assente, anche se il valore numerico iniziale è zero. Una stima ricevuta pari a 0% è invece valida. Negli altri casi l'età è `day − lastDay`. Età zero indica un nuovo rapporto. A uno o due giorni resta attivo il rapporto precedente con la data di ricezione originaria. Da tre giorni è scaduto. Rapporti assenti e scaduti hanno peso zero. Anche una notizia attiva può avere peso zero se la stima concorda con quella del destinatario.

Per un rapporto attivo vale `(report − opinione di oggi) × fiducia dopo l'ascolto × (3 − età)`. Con Provenienza si usa la fiducia effettiva descritta più avanti. In assenza di una nuova notizia, nei giorni multipli di sette la fiducia si sposta di un punto verso 45. Un rapporto riutilizzato può quindi avere una fiducia diversa da quella del giorno in cui è arrivato.

Per il [caso del giorno 62](DESIGN.md#il-prossimo-ascolto) il test `checkListening` in [sim_tests.cpp](../tests/sim_tests.cpp) confronta la proiezione con un avanzamento reale per tutte le 1.360 persone. Verifica anche i limiti di data, gli stati dei rapporti, i contributi individuali e la ripresa in inglese di partite SAO_5, SAO_6 e SAO_7. Dopo un passo, contatti, segnale e correzione del rientro si possono confrontare direttamente con i campi del destinatario. La sua opinione finale e le posizioni delle fonti possono essere già cambiate.

## Leggere il nucleo di una persona

Nel laboratorio con Legami personali e Nuclei in Osserva o Influenza, premi P e scegli il nome. Dal Profilo dei soli membri, Nucleo apre il confronto tra ieri e oggi. Profilo, Esc o clic destro ripristinano soggetto, pagina e cronologia della visita. Il giorno 1 manca lo stato di ieri. Le posizioni odierne restano leggibili.

Per ogni riga la posizione di ieri è `previous`. Ieri era sfollato chi oggi è in rifugio da più di un giorno oppure è appena rientrato, ossia `displacedDays > 1 || activityId == 10`. Oggi valgono `district` e `displacedDays > 0`. L'arrivo odierno in rifugio non rende retroattivo il segnale. La riga del soggetto è esclusa dalla somma. Prima si sommano tutti gli altri contributi, poi si limita il totale a ±8 punti percentuali. La scheda è di sola lettura e usa lo stato già presente in SAO_6.

Per confrontare le partite dalla radice di compilazione eseguire un comando alla volta. In ciascuna prova partire dal giorno 1 senza ordini. I comandi impostano solo lo scenario, il seme e il centro inizialmente selezionato.

```sh
./build/cintel --scenario scenari/nuclei-controllo.cfg --seed 1994 --place 9
./build/cintel --scenario scenari/nuclei.cfg --seed 1994 --place 0
./build/cintel --scenario scenari/nuclei-controllo.cfg --seed 1999 --place 13
./build/cintel --scenario scenari/nuclei.cfg --seed 1999 --place 19
```

| Nome e giorno | Osserva | Influenza | Segnale in entrambe |
|---|---|---|---:|
| Fabio Cruz, giorno 61 dopo 60 avanzamenti | Los Verado, pagina 1 riga 2 | Santa Helena, pagina 2 riga 2 | +4 |
| Rita Rivera, giorno 26 dopo 25 avanzamenti | Matto Hanmos, pagina 1 riga 10 | Paranos, pagina 1 riga 1 | −6 |

Le posizioni dipendono da seme e ordini. Le estrazioni del [confronto in DESIGN.md](DESIGN.md#due-modi-di-leggere-il-rientro) sono verificate dal [test indipendente](../tests/qa_nuclei.cpp). La scheda rende leggibili i contributi e l'esito. Il dettaglio delle estrazioni appartiene alla prova tecnica.

## Misura delle separazioni

Con `households=1` o `households=2`, da B scegliere Separazioni e un periodo di 7, 30 o 90 giorni. Sfollamenti torna alla vista precedente. Le due viste descrivono gli stessi quattro rami indipendenti, originati dalla giornata attuale. Il ramo del giocatore rimane invariato.

Da terminale si riparte invece dallo scenario. Per verificare la figura 11 della guida e confrontare le due varianti a 90 giorni usare i comandi seguenti.

```sh
./build/cintel --scenario scenari/nuclei.cfg --days 30 --separations 1 --csv figura11.csv
./build/cintel --scenario scenari/nuclei-controllo.cfg --days 90 --separations 1 --csv controllo.csv
./build/cintel --scenario scenari/nuclei.cfg --days 90 --separations 1 --csv influenza.csv
```

`--separations N` richiede da 1 a 10.000 semi consecutivi e produce quattro righe per seme. Ogni mondo viene copiato prima di applicare le politiche Osservazione, Soccorsi, Opposizione e Pressione. Sono ammessi da 0 a 3.650 giorni con 30 come valore predefinito. Il file predefinito è separazioni.csv. Usare l'opzione separatamente da `--compare`, `--policy`, `--place`, `--gallery`, `--snapshot` e `--self-test`. Il tracciato dedicato segue la lingua del gioco.

| Colonna IT | Colonna EN | Significato |
|---|---|---|
| seme | seed | Identificatore della replica |
| politica | policy | Condotta automatica del ramo |
| nuclei | households | Gruppi osservati |
| giorni | days | Avanzamenti effettivi |
| iniziali | initial | Gruppi separati prima del primo passo |
| finali | final | Gruppi separati alla chiusura |
| inizi | starts | Passaggi a più basi |
| riuniti_casa | reunited_home | Ricongiungimenti a domicilio |
| riuniti_rifugio | reunited_shelter | Ricongiungimenti in un solo distretto di rifugio |
| giorni_separati | separated_days | Somma delle giornate separate di tutti i gruppi |
| giorni_nucleo | household_days | Numero di nuclei moltiplicato per i giorni |

Nel seme 1994 con Osservazione su 90 giorni il controllo registra 18.357 giorni separati e Influenza ne registra 18.185, su 39.690 giorni-nucleo per ciascun mondo. Sono dati del modello e del seme indicato. Per le definizioni e i limiti vedere [DESIGN.md](DESIGN.md#separazioni-e-ricongiungimenti-dei-nuclei).

### Contratto C++20

Il quarto parametro opzionale di `ci::simulate` è un puntatore a `ci::Separation`. Ogni chiamata azzera la misura. Con nuclei disattivati i valori restano zero e `ci::compareSeparations` restituisce falso. Con nuclei attivi e durata zero restano il conteggio dei gruppi e lo stato iniziale anche nella colonna finale. Tutti gli eventi e le durate sono zero. Se il calendario raggiunge il proprio limite si contano solo gli avanzamenti effettivi.

L'osservatore registra i distretti occupati come insieme di 26 bit per nucleo. Il passaggio da più basi a una sola costituisce un ricongiungimento. Il saldo deve soddisfare `final = initial + starts - home - shelter`. Ogni giorno contribuisce una sola volta per gruppo. Il controllo della quota di tempo richiede `0 <= separatedDays <= groupDays` e `groupDays = groups × days`.

Un salvataggio SAO_6 conserva lo stato da cui aprire una nuova finestra. La misura temporanea è esterna al mondo. Le due finestre contigue (A, B] e (B, C] sommano esattamente tempi e transizioni della finestra (A, C] se si prosegue lo stesso ramo con gli stessi ordini, anche dopo un caricamento. Usare lo stato iniziale della prima e quello finale della seconda. Due esecuzioni separate da terminale ripartono entrambe dal giorno 1. Le prove in [sim_tests.cpp](../tests/sim_tests.cpp) confrontano le quattro politiche, gli archivi, la ripresa, i limiti temporali e le intestazioni bilingui.

## Previsione del prossimo giorno

```sh
./build/cintel --scenario scenari/nuclei.cfg --seed 1994 --place 0
```

Al giorno 1 premere P e selezionare Juan Ferro, quinto nome della prima pagina a Santa Helena. Aprire Previsione e tornare con Profilo o Esc. Se la lista supera sette righe, le frecce permettono di scorrerla. Avanzare di un giorno senza dare ordini e verificare la presenza a Ometepe. La funzione è disponibile anche nel laboratorio classico e con i soli legami.

Il metodo `World::forecastUnit(int id) const` restituisce un valore `ci::UnitForecast`. In campagna, con indice invalido, soggetto non ammesso oppure giorno 1.000.000, `available` è falso e le liste sono vuote. Sono ammessi i soggetti con `unit` vero o `roleId == 3`. La base corrisponde a `Person::home`.

| Campo | Significato |
|---|---|
| day | Giorno previsto, quello immediatamente successivo |
| origin | Distretto prima della scelta |
| places, scores | Vettori paralleli con origine e poi collegamenti nell'ordine di valutazione |
| preferred | Centro scelto applicando il margine progressivo superiore a 5 |
| roll, drive | Tiro 0–99 dal canale 33 e soglia personale |
| reason | 0 segue la preferenza, 1 torna alla base, 2 resta |
| destination | Distretto dopo la scelta |

Il metodo copia il mondo e avanza quella copia di un giorno tramite lo stesso passo usato dalla partita. Include l'ascolto delle fonti quando previsto, gli ordini in scadenza e gli effetti differiti. In `society` un osservatore locale acquisisce i punteggi e la decisione esatta prima degli aggiornamenti successivi dei distretti. La copia viene poi scartata. La previsione non modifica lo stato casuale della partita e non aggiunge informazioni a salvataggi o CSV. Per interpretare punteggi e limiti vedere [DESIGN.md](DESIGN.md#prevedere-la-scelta-di-ununità).

Le [prove della simulazione](../tests/sim_tests.cpp) includono l'esempio di Juan, il limite del calendario, l'esclusione dei civili, i quattro ruoli, punteggi a distanza esatta di cinque, tiro pari alla soglia, tiro 90, un ordine in scadenza e il caricamento in un'altra lingua. Un confronto tra salvataggi verifica che la sola consultazione lasci invariata la partita.

## Coordinamento dei presidi

In laboratorio `coordination=1` modifica solo polizia e guarnigioni. Dopo le missioni, prima dei movimenti, si contano le presenze per distretto e ruolo. Per ogni candidato, partenza inclusa, si calcola il netto come `punteggio − 4 × min(altri, 3) − 8 × ritorno`. Si esclude sempre il soggetto. Ritorno vale uno se il candidato è la posizione di ieri e questa differisce da quella attuale. Se la tensione raggiunge 85 oppure i servizi scendono a 25 o meno, entrambe le detrazioni si annullano nel solo candidato interessato. Il confronto progressivo richiede oltre cinque punti di vantaggio. Tiro e rientro diretto alla base rimangono invariati.

Con Presidi attivi, Provenienza, Turni e Mutuo aiuto disattivati si salva in SAO_7. Dopo le 26 righe locali compare una riga `1 contacts households`. Le combinazioni ammesse degli ultimi due valori sono 0 0, 1 0, 1 1 e 1 2. Le sezioni dei legami e dei nuclei sono presenti solo se attive. Le posizioni già registrate bastano per ricostruire il calcolo. Con le quattro opzioni disattivate i formati precedenti rimangono identici.

## Continuità dei servizi

Avviare separatamente le due partite dalla radice del progetto.

```sh
./build/cintel --scenario scenari/nuclei.cfg --seed 1994 --place 6
./build/cintel --scenario scenari/presidi.cfg --seed 1994 --place 6
```

Nueva Laguana è il settimo centro nella scheda (7/26). La riga di comando numera i distretti da zero. In pausa al giorno 1 premere I e scegliere Continuità. Le frecce orizzontali scorrono i 26 centri della stessa prova. Esc o Stato locale riapre il distretto iniziale. La lingua si cambia con L. F5 salva la partita corrente. Dopo F9, se il caricamento è riuscito, riaprire la scheda dalla carta per calcolare la nuova proiezione.

Per leggere i valori ingranditi, fare clic sulla colonna desiderata o premere Su per partire da +1. Su e Giù passano al giorno successivo e al precedente, fermandosi agli estremi. Cambiando centro con Sinistra o Destra si conserva la data. Il pulsante Note o il tasto N ripristina la legenda. In presidi.cfg al giorno 1, con seme 1994 e distretto 6, la colonna +10 corrisponde al giorno 11. I servizi sono a 50, polizia e guarnigioni sono entrambe assenti.

Il laboratorio, con o senza Presidi, mostra i valori esatti. La campagna usa le stime di `World::report` per consenso, tensione, servizi, scorte, voci e danni. In campagna la proiezione è disattivata.

### Finestra di misura

`World::serviceOutlook() const` restituisce un array di 26 `ci::ServiceWindow`, allineato a `districts`. La funzione avanza una sola copia della partita, una volta per ogni giornata osservata. Segue la politica Osservazione. Risolve ordini in corso ed effetti differiti senza inviare altri ordini. I dati sono raccolti a chiusura del giorno, dopo gli spostamenti. L'anteprima non consuma estrazioni della partita attiva e non viene salvata.

Dato il giorno iniziale D, ogni distretto ha `min(30, 1000000 - D)` campioni. In campagna o al limite del calendario i vettori sono vuoti e i tre conteggi valgono zero. In una finestra non vuota, `days[0]` corrisponde al giorno D + 1 e `days[k]` al giorno D + k + 1. Il valore di oggi, mostrato separatamente, non contribuisce nemmeno alla durata della prima serie.

| Campo | Definizione |
|---|---|
| `days[k].services` | Servizi del distretto a chiusura del giorno, da 0 a 100 |
| `days[k].police`, `days[k].garrison` | Persone presenti nel distretto con ruolo 8 e 9, rispettivamente. Si usa la posizione corrente, indipendentemente da casa e lavoro |
| `lowDays` | Numero di chiusure con servizi inferiori a 40 |
| `longest` | Lunghezza massima di una sequenza consecutiva sotto 40. Vale zero se nessun giorno soddisfa la condizione |
| `uncovered` | Numero di chiusure in cui entrambi i conteggi di ruolo sono zero |

Per replicare la [tabella dei semi](DESIGN.md#confronto-tra-semi) ripetere i due comandi per i semi 1994–2001. Per ogni partita sommare `lowDays` e `uncovered` di tutti i distretti. Per l'intersezione contare ogni campione con `services < 40 && police == 0 && garrison == 0`. La serie più lunga si legge per distretto. Non si sommano le lunghezze di sequenze di centri diversi.

La prova `checkContinuity` in [sim_tests.cpp](../tests/sim_tests.cpp) verifica le 26 serie confrontandole con partite effettivamente avanzate, la distinzione tra 39 e 40, gli ordini in corso e gli ultimi giorni di calendario. Verifica anche l'identità binaria dei salvataggi prima e dopo più consultazioni e la ripresa in inglese nei formati SAO_3, SAO_5, SAO_6 e SAO_7.

## Replica su 32 coppie di partite

Il programma [sim_presidi.cpp](../tests/sim_presidi.cpp) esegue il confronto con semi 33001–33032 e verifica la proiezione a 30 giorni. L'[esperimento](ESPERIMENTO.md) riporta i risultati completi. I semi 1994–2001 rimangono separati, perché usati durante lo sviluppo.

### Esecuzione autonoma

Dalla radice del progetto, con GCC e un ambiente di comandi compatibile con Linux, usare una cartella di destinazione dedicata. Il programma crea la cartella se manca e sostituisce i due file omonimi se presenti.

```sh
mkdir -p build/studio
g++ -std=c++20 -O2 -Wall -Wextra -Wpedantic -Isim tests/sim_presidi.cpp sim/sim.cpp sim/io.cpp -o build/studio/sim_presidi
build/studio/sim_presidi build/studio/dati
wc -l build/studio/dati/*.csv
```

Per collegare una libreria già compilata dalla stessa revisione con lo stesso compilatore, sostituire `sim/sim.cpp sim/io.cpp` con `build/libmodello.a`. Il programma richiede soltanto il modello e la libreria standard C++20. I controlli restano attivi anche con `NDEBUG`.

### Verifiche svolte

Gli scenari [nuclei.cfg](../scenari/nuclei.cfg) e [presidi.cfg](../scenari/presidi.cfg) devono conservare i parametri della prova, compreso il seme predefinito 1994. Dopo la lettura, il programma sostituisce in memoria il seme con quello della coppia. Per ciascuno dei 32 semi avvia prima il controllo e poi Presidi, sempre con nuclei in Influenza. Il giorno iniziale è 1. Non emette ordini.

Per ogni partita calcola Continuità una volta, poi avanza il mondo originario fino al giorno 91. Ricostruisce le presenze dai singoli personaggi. Verifica sia i valori giornalieri sia i totali della proiezione per tutti i centri. Conta di nuovo gli sfollati giornalieri dagli individui e verifica il totale con la cronologia e con `ci::displacement`. In caso di discordanza la prova termina con errore prima dell'esportazione.

### Come leggere i CSV

`mondi.csv` ha 65 righe, intestazione compresa. `centri.csv` ne ha 1.665. Ogni riga si identifica tramite `seme`, `scenario` e, per il secondo file, `distretto` da 0 a 25. I suffissi 30 e 90 indicano i giorni 2–31 e 2–91 inclusi. Il secondo intervallo comprende il primo.

| Campo | Unità e criterio |
|---|---|
| `assenze30`, `assenze90` | Giorni in cui nel distretto mancano sia la polizia sia le guarnigioni |
| `sotto30`, `sotto90` | Giorni con servizi inferiori a 40 |
| `insieme30`, `insieme90` | Giorni in cui le due condizioni precedenti coincidono nello stesso distretto |
| `massimo30`, `massimo90` | Sequenza più lunga di giorni consecutivi con servizi inferiori a 40 |
| `sfollati90` | Giorni-persona di sfollamento, contando una persona per ogni giornata chiusa da sfollata |
| `mov8`, `mov9` | Cambi di distretto di polizia e guarnigioni, rispettivamente |
| `inv8`, `inv9` | Ritorni immediati A → B → A con A diverso da B, dal giorno 3. Sono un sottoinsieme dei movimenti |
| `incroci8`, `incroci9` | Giorni con almeno 13 delle 26 unità di un ruolo nello stesso distretto |
| `incroci` | Giorni con almeno una concentrazione. Anche se entrambi i ruoli superano o raggiungono la soglia, il giorno conta una volta |

In `mondi.csv` assenze, servizi bassi e loro intersezione sono le somme dei 26 centri, espresse in giorni-distretto. La serie massima è il massimo delle 26 durate. I campi a partire da `sfollati90` si trovano solo in `mondi.csv`.

### Esempio di controllo del calcolo

Per il seme 33001, al trentesimo avanzamento la somma di `assenze30` dei 26 centri vale 287 nel controllo e 178 con Presidi. La differenza fra le quote in punti percentuali è `100 × (178 − 287) / 780`, cioè −13,97. Per il periodo di 90 avanzamenti il denominatore per mondo è 2.340.

Per ciascuna durata conservare le 32 differenze appaiate senza arrotondare. Ordinare i valori e fare la media del sedicesimo e del diciassettesimo per la mediana. Confrontare poi le [indicazioni di lettura](DESIGN.md#verifica-di-presidi-su-32-coppie) e il [resoconto completo](ESPERIMENTO.md).

## Provenienza dei rapporti

```sh
./build/cintel --scenario scenari/provenienza.cfg --seed 1994 --place 9
```

[provenienza.cfg](../scenari/provenienza.cfg) aggiunge solo `provenance=1` a [legami.cfg](../scenari/legami.cfg). Il valore predefinito è 0. La variante attiva richiede `sandbox=1` e `contacts=1`. Ammette tutte e sei le combinazioni tra `households=0, 1, 2` e `coordination=0, 1`. Al giorno 61 senza ordini, premere P a Los Verado e scegliere Fabio Cruz, seconda riga della prima pagina. Aprire Legami, Ascolto e Provenienza. Ascolto o Esc torna alla previsione sulla stessa persona.

Al ricevimento di una nuova notizia, `Contact::origin` e `recipient` memorizzano gli indici dei distretti della fonte e del destinatario all'inizio della giornata. Per quel singolo contatto, `familiarity` varia di +1 se erano nello stesso centro e di −1 altrimenti, entro [−4, +4]. In assenza di una nuova notizia i tre campi restano immutati, anche dopo la scadenza.

La fiducia effettiva è `clamp(trust + 3 × familiarity, 5, 95)`, calcolata sui valori aggiornati. Si usa solo per i pesi del segnale di opinione, compreso il riuso. In Ascolto, oggi e domani riportano la fiducia effettiva nella variante, con un trattino in assenza di rapporti. La soglia di ricezione e la correzione di rientro continuano a usare la fiducia ordinaria. Non si aggiungono estrazioni casuali.

### Archivi SAO_8

Gli archivi SAO_8 richiedono Provenienza attiva. Dopo le 26 righe locali compare una riga di quattro interi `1 coordination 1 households`. Il primo indica Provenienza e il terzo i legami. Ogni contatto ha sette campi `person trust report lastDay origin recipient familiarity`. Seguono il registro di sfollamento e, se attiva, la sezione dei nuclei.

Prima di qualsiasi notizia, e nei formati da SAO_2 a SAO_7, i tre nuovi campi valgono −1, −1 e 0. Non si ricostruiscono luoghi di scambio da vecchi archivi. Dopo una ricezione i due indici devono essere compresi fra 0 e 25. Si verificano anche i limiti di familiarità compatibili con la data e con la direzione dell'ultimo aggiornamento. Per un rapporto ricevuto oggi i luoghi devono coincidere con le due posizioni `previous`. I rapporti più vecchi non consentono questo ultimo riscontro. Un errore lascia intatta la partita attiva.

Le versioni precedenti non leggono SAO_8. Con Provenienza, Turni e Mutuo aiuto spenti restano invariati modello e formati. La prova `checkProvenance` in [sim_tests.cpp](../tests/sim_tests.cpp) verifica la persistenza alla scadenza, i pesi, le sei combinazioni, la ripresa in inglese e il rifiuto di archivi incoerenti.

## Traccia di un rapporto

Dalla radice del progetto avviare la partita con il comando seguente.

```sh
./build/cintel --scenario scenari/provenienza.cfg --seed 1994 --place 1
```

1. Al giorno 1 controllare il consenso civile a Carrillos con **I** e annotare 48%. Tornare alla carta e avanzare di due giorni senza ordini.
2. Al giorno 3 premere **P**. Nella terza pagina scegliere Ariel Dominguez alla riga 9. Aprire **Legami → Ascolto → Provenienza → Traccia**. Il primo contatto è il vicino Andres Serra.
3. Confrontare la stima del 65% con il valore annotato al giorno della percezione. Cercare Carrillos fra i luoghi storici e Tapajos alla voce **Fonte oggi**. Le posizioni registrate allo scambio restano quelle del giorno 1 alla sera e del giorno 2 prima degli spostamenti.
4. Usare Sinistra o Destra, oppure fare clic su **Collega**. Le quattro righe per Jorge Lima hanno lo stesso numero sulla carta. I numeri distinguono i luoghi in questa vista e possono cambiare scegliendo l'altra fonte. I nomi delle località sono ripetuti in legenda.
5. Con **Provenienza** o Esc tornare alla scheda dello stesso soggetto. Avanzare dalla carta al giorno 4 senza ordini. Ariel ora è a pagina 3, riga 11. Riaprire Traccia. Il rapporto del vicino è stato sostituito da un 68% proveniente da Tapajos. Andres oggi è a Carrillos.

Il cambio di lingua con **L** conserva i dati. Per provare la ripresa, usare F5 al giorno 3 e F9 dopo il cambio di lingua. Riaprire la scheda dalla carta. I dati del rapporto sono già presenti in SAO_8 e la consultazione non aggiorna l'archivio.

### Contratto di lettura

`World::traceReport(int id, int k) const` restituisce una `ci::ReportTrace`. Per Ariel l'indice stabile è 100. Il contatto 0 è il vicino, il contatto 1 il collega. La funzione legge i campi del mondo corrente senza farlo avanzare. Alla fine del calendario si possono ancora leggere i dati dell'ultimo rapporto.

| Campo | Valore |
|---|---|
| `available` | Vero se sono attivi laboratorio, legami e Provenienza e il contatto è consultabile. Può essere vero anche senza alcun rapporto ricevuto |
| `observed`, `received` | Giorno della percezione e della ricezione. Il primo precede di un giorno il secondo. Valgono entrambi zero se manca la notizia |
| `age`, `remaining` | Età dalla ricezione e giorni residui incluso oggi. Senza ricezione valgono −1 e 0 |
| `origin`, `recipient` | Distretto della fonte all'invio e del ricevente all'ascolto, entrambi −1 se ignoti |
| `sourceNow`, `recipientNow` | Posizioni odierne, consultabili anche prima della prima ricezione |

La stima si legge dal campo `Contact::report` soltanto se `received` è positivo. Lo zero percento ricevuto è un valore valido. Una notizia nuova ha tre giorni residui, poi due e uno durante il riuso. Da tre giorni di età il rapporto scade. La stima e i luoghi restano consultabili, ma il peso nel segnale è zero. La dicitura Attivo indica la validità temporale. Anche un rapporto attivo può dare un contributo nullo se la stima coincide con l'opinione usata nel calcolo.

La prova `checkTrace` in [sim_tests.cpp](../tests/sim_tests.cpp) registra separatamente le posizioni dei 1.360 abitanti per dodici giorni e le confronta con le due tracce di ogni persona. Controlla il [caso di Ariel](DESIGN.md#ariel-dominguez-a-carrillos), l'assenza di ricezioni, il riuso, la scadenza, i limiti del calendario, gli indici invalidi, l'identità binaria dell'archivio prima e dopo la lettura e la ripresa in inglese.

## Giornata di un civile

```sh
./build/cintel --scenario scenari/provenienza.cfg --seed 1994 --place 9
```

Avanzare dal giorno 1 al giorno 61 senza ordini. A Los Verado premere P, selezionare Fabio Cruz, seconda riga della prima pagina, e aprire Giornata. Profilo o Esc torna al soggetto selezionato. Avanzando di un giorno senza ordini si può confrontare la previsione con l'attività effettiva. Ripetere per il giorno 63 e cercare Fabio a Santa Helena per il giorno 64. I valori sono descritti in [DESIGN.md](DESIGN.md#fabio-cruz-a-los-verado).

`World::forecastCivil(int id) const` restituisce una `ci::CivilForecast`. Sono ammessi in laboratorio tutti i personaggi presenti nell'elenco con indice maggiore di 1, `unit` falso e `roleId` diverso da 3. La campagna, un indice inesistente, un personaggio escluso o l'assenza di un giorno successivo valido danno `available = false`. Dal giorno 999.999 si può ancora prevedere il giorno 1.000.000. Il calcolo non richiede Legami, Nuclei, Presidi o Provenienza.

La copia esegue il passo ordinario di domani. L'osservatore legge i dati nella procedura `society`, dopo eventuali ascolti, segnali dei conviventi e missioni, prima della decisione della persona. `origin` è il centro iniziale. Danni, coprifuoco e sciopero si riferiscono a questo centro. I tre valori `homeTension`, `homeSupply` e `homeServices` riguardano il domicilio. Bisogno, paura e `displacedDays` precedono gli aggiornamenti di giornata. Il tiro intero `roll` da 0 a 99 è quello già previsto per la persona dal canale 33. `drive` è la propensione individuale. Destinazione e attività sono registrate alla fine della scelta. `activityName(activity, english)` traduce l'attività nella lingua richiesta.

### Motivi della decisione

Per una persona già sfollata si valutano solo i motivi 0–3. La correzione `bias` somma il contributo dei contatti e quello dei conviventi quando Nuclei è in Influenza. Il rientro ordinario richiede tensione a casa sotto 55, scorte sopra 30 e servizi sopra 35. L'idoneità assistita `returnAid` richiede più di sei giorni di sfollamento, aiuti a casa attivi e servizi almeno a 25. Entrambe le prove usano lo stesso tiro.

| `reason` | Prima decisione applicabile |
|---:|---|
| 0 | Rientro ordinario consentito e tiro inferiore a 25 + correzione |
| 1 | Prova ordinaria non superata, ritorno assistito consentito e tiro inferiore a 38 + correzione |
| 2 | Rimane in rifugio perché mancano entrambi i requisiti di accesso |
| 3 | Rimane in rifugio perché il tiro raggiunge o supera ogni soglia applicabile |
| 4 | Fuga verso un rifugio idoneo |
| 5 | Tentativo di fuga senza meta idonea, cerca viveri sul posto |
| 6 | Incarico per ministro, ambasciatore o delegato. Con tiro sotto 65 va al domicilio, altrimenti in un centro collegato |
| 7 | Coprifuoco. Torna a casa, salvo il medico |
| 8 | Sciopero per operai, autisti, sindacalisti e portuali |
| 9 | Bisogno sopra 68 e tiro sotto 55, cerca viveri sul posto |
| 10 | Giorno multiplo di sette, riposo a casa |
| 11 | Tiro sotto 16, destinazione casa |
| 12 | Destinazione lavoro |

I motivi 4–12 riguardano le persone non ancora sfollate. Il tentativo di fuga si attiva quando bisogno più paura supera 110 oppure i danni superano 55, e in entrambi i casi serve un tiro inferiore alla parte intera di `drive / 5`. Tra i centri collegati si escludono casa e i centri con sfollati almeno pari alla parte intera di `density / 3`. La preferenza parte dal centro corrente. Il punteggio è servizi più scorte meno tensione meno due volte gli sfollati. Occorre un vantaggio superiore a otto punti sulla preferenza provvisoria. L'ordine dei collegamenti conta.

La prova `checkCivil` in [sim_tests.cpp](../tests/sim_tests.cpp) copre i tredici motivi, i limiti del calendario, l'archivio prima e dopo la consultazione, un ordine in scadenza e la ripresa in inglese. Sulla variante Provenienza confronta le decisioni di tutti i civili con un avanzamento reale. Gli altri scenari usano un campione di personaggi.

## Mutuo aiuto

[mutuo.cfg](../scenari/mutuo.cfg) aggiunge solo `mutual=1` a [legami.cfg](../scenari/legami.cfg). Richiede laboratorio e legami personali. Ammette tutte le dodici combinazioni di Nuclei, Presidi e Provenienza. Per l'esempio eseguire dalla radice con una build locale.

```sh
./build/cintel --scenario scenari/mutuo.cfg --seed 1994 --place 9
```

Premere Invio una sola volta senza ordini. A Los Verado aprire P, prima riga della prima pagina, Mar Marin, poi Mutuo aiuto. Al giorno 2 il suo bisogno scende da 71 a 67. Il collega Luis Luiz passa da 50 a 54. I due valori finali sommano ancora 121. L'isola registra 17 scambi.

In [sim.cpp](../sim/sim.cpp) dopo `society` e prima di `government`, `mutualAid` fotografa il bisogno aggiornato di tutti. `aidPairs` considera civili gli indici maggiori di 1 con `unit=false` e `roleId!=3`. Ordina le richieste sopra 68 per bisogno decrescente. A parità precede il valore minore di `noise(seed,day,id,590)`. Il resto modulo 2 del canale 591 sceglie quale contatto verificare per primo, 0 vicino, 1 collega. Se manca un civile disponibile nello stesso distretto con bisogno al massimo 60, si prova l'altro. Una prenotazione esclude ulteriori abbinamenti. Si applicano simultaneamente +4 al bisogno di chi dona e −4 a chi riceve. Nessuna estrazione dal generatore della partita. Giornata descrive la decisione precedente, presa prima dell'aggiornamento dei bisogni.

### Archivi SAO_9

Dopo le 26 righe locali compare `1 provenance coordination 1 households`. Il primo campo indica Mutuo aiuto e il quarto identifica i legami. Alla fine delle sezioni già previste, una riga per persona conserva `aidPartner aidDelta aidBefore aidGiven aidReceived`. Al giorno 1 i valori sono −1, 0, 0, 0, 0. Poi i primi tre indicano la controparte (−1 se assente), la variazione e il bisogno prima dell'aiuto anche per gli esclusi. Gli ultimi due contano gli scambi effettuati come donatore e beneficiario.

La convalida ricostruisce gli abbinamenti del giorno, verifica saldo, soglie, reciprocità, limiti dei conteggi e parità dei totali cumulativi. I contatori da soli non permettono di ricostruire tutte le coppie passate. A opzione spenta i formati precedenti rimangono invariati. Le vecchie versioni non leggono SAO_9. La prova `checkMutual` in [sim_tests.cpp](../tests/sim_tests.cpp) copre configurazioni, ripresa in inglese e rifiuto di archivi incoerenti a somma di controllo ricalcolata.

## Richieste di aiuto

Dalla radice del progetto con la build locale eseguire il comando seguente.

```sh
./build/cintel --scenario scenari/mutuo.cfg --seed 1994 --place 9
```

Premere Invio una sola volta senza ordini, poi **I** e **Richieste**. Le frecce orizzontali cambiano distretto alla stessa data. **Esc** o **Stato locale** riporta alla scheda di partenza. I [valori di esempio](DESIGN.md#richieste-di-aiuto) si riferiscono al giorno 2. Il giorno 1 permette già il confronto futuro.

### Consuntivo locale

`World::aidSummary` in [sim.cpp](../sim/sim.cpp) accetta i distretti da 0 a 25, con Mutuo aiuto attivo e una giornata già conclusa. Conta i civili nel distretto effettivo dopo gli spostamenti. Una richiesta corrisponde a `aidBefore > 68`. Tre categorie mutuamente esclusive esauriscono le richieste.

- `served` conta gli scambi ricevuti con `aidDelta == -4`.
- `noDonor` conta chi non aveva alcun contatto civile nello stesso centro con bisogno al massimo 60 prima dello scambio.
- `contested` conta le richieste scoperte con almeno un contatto idoneo. In questo caso tutti i donatori idonei avevano già aiutato un'altra persona.

Le richieste scoperte sono la somma delle ultime due categorie. `displacedRequests` è il sottoinsieme di tutte le richieste provenienti da persone con `displacedDays > 0`. `highNeed` conta i civili con bisogno finale sopra 68, compresi quelli aiutati che restano sopra soglia.

### Proiezione dei soccorsi

`World::aidOutlook` somma le richieste scoperte e il bisogno finale sopra 68 sulle prossime sette chiusure, escludendo oggi. Se il calendario termina prima, conta soltanto i giorni disponibili. Al giorno 1.000.000 rimane disponibile il consuntivo. Ogni misura è un totale in giornate-persona.

I due rami iniziano da copie della stessa partita con tutti gli ordini in corso. Il primo non riceve nuovi ordini. Nel secondo lo specialista militare riceve subito un solo ordine Soccorsi nel centro selezionato. Il costo, la durata, il rischio e gli impedimenti sono quelli del gioco tramite `offer(2, 3, district)` e `order(2, 3, district)`. Se l'ordine è indisponibile, il costo e il ramo base rimangono leggibili. Con `canOrder == false` i campi del ramo alternativo non sono misure e vanno ignorati. Per intervenire effettivamente occorre impartire l'ordine in partita.

La prova `checkRequests` in [sim_tests.cpp](../tests/sim_tests.cpp) controlla i risultati con conteggi diretti per persona, le richieste in rifugio, gli ordini già avviati, gli ostacoli, i limiti di calendario e la ripresa in inglese. La consultazione non modifica SAO_9, il bilancio o lo stato casuale.

## Lavoro locale

Dalla radice del progetto con la build locale eseguire il comando seguente.

```sh
./build/cintel --scenario scenari/provenienza.cfg --seed 1994 --place 9
```

Per l'[esempio di Los Verado](DESIGN.md#lavoro-locale) avanzare di 60 giorni senza ordini, premere **I** e aprire **Lavoro locale**. Le frecce orizzontali cambiano distretto. Selezionare il nome di un attivo con il mouse o Tab e Invio. Dal profilo, **Giornata** mostra la scelta del civile e **Previsione** quella dell'unità. Esc ritorna prima al profilo, poi al pannello. Da lì Esc o Stato locale ripristina il centro di partenza.

In [sim.cpp](../sim/sim.cpp) la chiusura e `World::workSummary` usano le stesse funzioni di conteggio e gli stessi limiti. La scheda è disponibile nel laboratorio dal giorno 2 per i distretti da 0 a 25. Conta tutte le persone nel centro effettivo dopo gli spostamenti, inclusi gli sfollati. Nei cinque gruppi le presenze dipendono dal ruolo. Gli attivi richiedono anche `displacedDays == 0` e attività diversa da 0 (A casa) e 8 (In sciopero). Il rientro e la ricerca di viveri possono quindi contare come attività. Questo indicatore approssima la disponibilità e non misura le ore lavorate.

| Gruppo | Ruoli e indici | Termine calcolato sugli attivi |
|---|---|---|
| Alimentazione | Autisti 14, portuali 19, commercianti 16 | Scorte, +1 ciascuno fino a +5 |
| Salute | Medici 17, ingegneri 13 | Servizi, +1 ciascuno fino a +4 |
| Informazione | Reporter 12 | Voci, −2 ciascuno fino a −10 |
| Pattuglie | Polizia 8, guarnigione 9 | Con i ribelli, prodotto dei due conteggi fino a +8 |
| Ribelli | Ribelle 10 | Stesso termine congiunto di tensione, contato una sola volta |

I termini entrano negli obiettivi di scorte, servizi e voci e nel calcolo del rischio per la tensione. Il passo verso l'obiettivo è limitato rispettivamente a 2, 2, 2 e 3 punti prima degli altri effetti. Per esempio al giorno 3 a La Verde dieci pattuglie e un ribelle danno +8 al rischio. Non segue un aumento automatico di otto punti della tensione.

La scheda ricostruisce i conteggi dalla popolazione corrente. Gli aggiornamenti successivi al conteggio non cambiano posizione, attività o stato di sfollamento. Il mutuo aiuto modifica il bisogno e un cambio di governo può scambiare i due ruoli di vertice, entrambi estranei ai cinque gruppi. Gli eventi possono ancora modificare gli indici locali. Nessun campo aggiuntivo nei salvataggi. La prova `checkWork` in [sim_tests.cpp](../tests/sim_tests.cpp) copre i limiti, la ripresa in inglese, i ruoli esclusi, gli esempi e la corrispondenza con i totali dei distretti nelle 90 chiusure successive al giorno iniziale.

## Turni di assistenza

[turni.cfg](../scenari/turni.cfg) aggiunge solo `shifts=1` a [provenienza.cfg](../scenari/provenienza.cfg). Richiede laboratorio e legami personali. L'opzione è indipendente da Provenienza, Presidi, Nuclei e Mutuo aiuto. Per l'[esempio di Juan Lira](DESIGN.md#turni-di-assistenza) avviare dalla radice con una build locale.

```sh
./build/cintel --scenario scenari/turni.cfg --seed 1994 --place 18
```

Dopo 36 avanzamenti senza ordini a Marsala premere **I**, poi **Lavoro locale** e **Turni**. Le frecce scorrono i turni di oggi. Esc torna al lavoro locale. Per la previsione del primo turno, il giorno 36 consultare **Giornata** nel profilo di Juan Lira a Los Melinos. Sarà in soccorso il giorno 37.

### Sequenza di un turno

1. Dopo l'ascolto e le missioni in scadenza, ogni persona compie la scelta ordinaria. Solo il ramo lavoro 12 può offrire un medico o ingegnere civile, attivo e non sfollato. Serve un bisogno al massimo 68 alla decisione e nessun turno nei due giorni precedenti. In ciascun centro prevale il minor numero di turni, poi il valore `drive` più alto, infine l'indice personale più basso.
2. Una sola istantanea conta sfollati e attivi della salute dopo tutti gli spostamenti ordinari. Si usano i servizi prima dell'aggiornamento locale. Sciopero o coprifuoco escludono un centro in entrambi i ruoli. Richiedono sostegno i centri con servizi sotto 45, almeno uno sfollato e meno di quattro attivi della salute. Vengono prima servizi inferiori, più sfollati e indice minore.
3. Ogni richiedente sceglie fra i vicini ancora liberi con un candidato, servizi strettamente superiori e almeno tre attivi della salute. Si preferiscono più attivi, servizi superiori e indice minore. L'abbinamento impegna entrambi i centri per la giornata. Le disponibilità degli altri rimangono invariate.
4. Si trasferisce la persona nella destinazione con attività 4 e motivo di previsione 13. Il centro cedente è quello del lavoro ordinario, che può differire dalla posizione di ieri. Solo ora si calcolano i conteggi finali del lavoro, i bisogni e l'opinione. L'eventuale mutuo aiuto usa la posizione finale. I turni non consumano ulteriori estrazioni casuali.

### Archivi SAO_10

Con Turni attivi e Ospitalità spenta, dopo le 26 righe locali compare `1 mutual provenance coordination 1 households`. Seguono le sezioni delle varianti attive. In fondo si salvano per ogni persona `shiftFrom shiftDay shiftCount`. All'inizio valgono −1, 0 e 0. Nei giorni senza turno il primo torna a −1 mentre gli altri conservano giorno dell'ultimo turno e conteggio cumulativo.

Al caricamento si controllano ruolo, date, conteggi, attività, coincidenza della sede cedente con il lavoro, collegamento con la destinazione, uso unico dei due centri, presenza di sfollati e limiti dei conteggi di personale. La memoria non conserva tutti i turni passati né i servizi esatti prima della chiusura. I formati precedenti rimangono invariati a opzione spenta. Le vecchie versioni non leggono SAO_10.

La prova `checkShifts` in [sim_tests.cpp](../tests/sim_tests.cpp) copre i vincoli di scenario, la previsione, il turno del giorno 37, il riposo, la ripresa nell’altra lingua, gli archivi incongruenti e le 24 combinazioni delle altre opzioni.

## Confronto soccorsi

Riprendere il [turno di Juan Lira](#turni-di-assistenza) al giorno 37, seme 1994. Da **I → Lavoro locale → Turni** premere **Confronto soccorsi**. Il pulsante compare se c'è un turno odierno. **Turni** o Esc riporta al turno selezionato. Per i risultati completi vedere la [tabella dei sei esiti locali](DESIGN.md#confronto-soccorsi).

### Tre scelte, due centri

`World::shiftOutlook(id)` in [sim.cpp](../sim/sim.cpp) prende l'indice della persona di turno. La funzione richiede il laboratorio con legami e Turni attivi, un turno valido oggi e almeno un giorno ancora simulabile. Le due località di riferimento sono il centro cedente `shiftFrom` e la destinazione `district` alla chiusura odierna. Rimangono fisse anche se l'indomani il lavoratore si sposta.

Le tre copie partono con le stesse persone, lo stesso stato casuale e tutti gli impegni già presi, compresi i crediti già spesi. La prima non aggiunge ordini. La seconda valuta Soccorsi al centro cedente, la terza a destinazione. Ogni alternativa usa l'offerta dello specialista militare tramite `offer(2, 3, centro)` e, solo se ammessa, applica una volta `order(2, 3, centro)` sulla propria copia. Fondi insufficienti, specialista occupato o ordine uguale nello stesso centro possono escludere una o entrambe le alternative.

La simulazione osserva da domani fino a sette chiusure, fermandosi al giorno 1.000.000. Per ogni ramo disponibile e ciascuno dei due centri si leggono quattro valori.

| Campo | Definizione |
|---|---|
| `services` | Servizi dell'ultimo giorno simulato |
| `lowDays` | Giorni con servizi strettamente inferiori a 45 |
| `displacedLow` | Somma degli sfollati presenti nei soli giorni sotto 45 |
| `othersLow` | Somma di popolazione presente meno sfollati negli stessi giorni, unità comprese |

Le ultime due colonne sono giornate-persona. Una persona può contare in giorni diversi e cambiare gruppo o centro. La soglia operativa di 45 segue i Turni. La scheda Continuità usa la soglia storica di 40. Nei rami indisponibili `cost` conserva il preventivo, `available` è falso e i dati locali a zero non rappresentano osservazioni. Nessun campo nuovo in SAO_10. Per agire davvero occorre aprire gli ordini in partita.

La prova `checkShiftOutlook` in [sim_tests.cpp](../tests/sim_tests.cpp) ripete gli ordini in partite separate e somma gli sfollati e gli altri presenti persona per persona. Controlla ordini pendenti, costi, siti indisponibili, turni simultanei, cambio di lingua, identità dell'archivio e limite del calendario.

## Governo

In ogni laboratorio, aprire **D → Governo**. Esc o Dossier riporta alla scheda di partenza. Per l'[esempio della giunta al giorno 43](DESIGN.md#governo) avviare dalla radice con la build locale e lasciare passare 42 giorni senza ordini.

```sh
./build/cintel --scenario scenari/turni.cfg --seed 1994 --place 0
```

`World::governmentOutlook()` in [sim.cpp](../sim/sim.cpp) avanza di un giorno su una copia. La previsione comprende missioni in scadenza, spostamenti, aggiornamenti locali e la possibile scadenza di un accordo commerciale. Non aggiunge ordini. Non è disponibile in campagna o alla fine del calendario, giorno 1.000.000. Nuovi ordini possono modificare la previsione. La consultazione non cambia la partita, il generatore casuale, gli archivi o il CSV.

### Quando si leggono le variabili

- Il consenso civile è il valore nazionale `s.support`. Il consenso alla parte al potere è il complemento a 100 per la giunta e il consenso civile stesso per un governo civile.
- La fotografia nazionale viene presa dopo la gestione dei contratti e prima delle adesioni spontanee. Ogni decimo giorno un centro estratto dal calendario può aderire se non ha già un patto, il suo consenso civile è almeno 62, i servizi superano 28 e la tensione è sotto 72. Il patto compare nelle statistiche finali, mentre la decisione odierna mantiene il totale già letto. La fiducia aumenta subito di uno, fino a 100. Ogni quindicesimo giorno, se la fotografia mostra zero patti, la fiducia scende di due fino a un minimo di zero. Entrambe le variazioni possono avvenire nella stessa giornata.
- L'obiettivo di legittimità è `(consenso al governo + servizi + 100 − tensione) / 3 − repressione / 9` con divisioni intere e limite 0–100. La legittimità si avvicina al bersaglio di un massimo di due punti. Può aver già subito una perdita di 11 per un contratto scaduto con dipendenza assoluta almeno 60.
- Se la legittimità aggiornata è sotto 33 oppure il consenso al governo sotto 36, la serie di crisi aumenta di uno. Altrimenti si azzera. Per una transizione per crisi servono almeno otto giorni consecutivi e almeno 31 giorni dall'ultimo mandato. L'attesa residua è `max(0, 31 − (giorno − mandato))`. Con mandato iniziale −1, la prima data possibile è il giorno 30. Dopo la transizione del giorno 44 la prima data possibile è il 75.

### Condizioni e precedenza

| Motivo | Condizioni al momento della verifica |
|---|---|
| 1 Palazzo | Mandato ottenuto quel giorno dalla missione Palazzo. Occorrono la giunta al potere, uno specialista ed Estanchias Goucho. Servono almeno sei patti, consenso civile di almeno 50 e fiducia di almeno 55. La missione deve riuscire e mantenere i requisiti politici all'esecuzione, prima degli spostamenti. |
| 2 Voto anticipato | Giorno multiplo di 30, consenso alla parte al potere sotto 45, almeno otto patti e fiducia almeno 60. |
| 3 Crisi | Serie e attesa soddisfatte. Con la giunta al potere occorre inoltre consenso civile almeno 57 oppure almeno tre patti e fiducia almeno 45. Con la parte civile al governo non serve questa condizione aggiuntiva. |
| 0 Continuità | Nessun test superato. |

Le tre verifiche sono distinte e possono coincidere. Prevale il Palazzo, poi il voto, infine la crisi. Il mandato assegnato oggi porta l'attesa a 31 già durante la verifica. Né il voto né il Palazzo richiedono attesa zero. I valori mostrati per la decisione sono successivi all'esecuzione delle missioni e possono differire dai valori con cui è stato autorizzato il Palazzo.

Al passaggio di potere cambiano la parte al governo e i due ruoli di vertice. Legittimità a 58, serie di crisi e stabilità azzerate, contatore delle transizioni incrementato di uno. Al ritorno della giunta la fiducia scende di 14 con limite inferiore zero. `afterCivilian` e `afterLegitimacy` corrispondono alla chiusura. Le altre misure descrivono il momento della decisione.

La prova `checkGovernment` in [sim_tests.cpp](../tests/sim_tests.cpp) verifica 720 previsioni con i semi di sviluppo 1994–2001, adesioni, cambio di lingua, identità dell'archivio, calendario, crisi inversa e casi mirati di voto e Palazzo simultanei.

## Passaggi

Per ripetere il [confronto di Turni](DESIGN.md#passaggi) avviare dalla radice del progetto il comando seguente.

```sh
./build/cintel --scenario scenari/turni.cfg --seed 1994 --place 0
```

Avanzare 81 giorni senza ordini. D → Passaggi apre il giorno 75. Precedente o freccia sinistra mostra il 44, Successivo o freccia destra torna al 75. Esc o Dossier chiude la scheda. La consultazione rimane disponibile alla fine del calendario nel laboratorio.

[World::handovers](../sim/sim.cpp) legge solo la cronologia in ordine dal cambio più recente. In campagna restituisce un elenco vuoto. Una coppia valida richiede due date consecutive univoche, incremento unitario di `transitions` e inversione di `civilian`. Il totale cumulato può superare il numero di cambi verificabili. La cronologia conserva al massimo 7.300 giorni e scarta le 365 righe più vecchie quando supera il limite. Nessun recupero per inferenza dalla prima riga conservata.

I quattro elementi di `Handover::rows` corrispondono alle date −1, 0, +7 e +30 rispetto al passaggio. Per le ultime due date due cursori scorrono a ritroso in tempo lineare complessivo. Una data futura o mancante lascia `day == 0`. L'interfaccia distingue i casi confrontando la data richiesta col giorno attuale. Le lacune non spostano le finestre. Per rilevare ulteriori passaggi si confronta il totale delle date successive disponibili con quello del giorno 0.

[checkHandovers](../tests/sim_tests.cpp) copre i due passaggi, la maturazione delle righe, la lettura bilingue dello stesso salvataggio, i dati mancanti, i controlli di coerenza e una cronologia completa al termine del calendario.

## Risposta

Per ripetere l'[esempio di San Valpraiso](DESIGN.md#risposta), avviare dalla radice e avanzare di 43 giorni senza ordini.

```sh
./build/cintel --scenario scenari/turni.cfg --seed 1994 --place 0
```

Al giorno 44 da Santa Helena premere D → Risposta → Centro più teso. Dossier o Esc ritorna al Dossier. Prepara mediazione e Prepara soccorsi aprono la scheda Ordini con specialista, azione e centro preselezionati. Da Ordini, Esc torna alla carta senza spesa. La conferma impegna agente e crediti nella partita reale. Per provare le alternative dalla stessa situazione salvare prima della conferma e ricaricare per ciascuna scelta.

[World::responseOutlook](../sim/sim.cpp) accetta i distretti 0–25 del laboratorio dal giorno 1 al 999.999. Le tre copie conservano le missioni in scadenza. La prima prosegue senza nuovi ordini. La seconda usa l'agente 0 e l'azione 5, la terza l'agente 2 e l'azione 3. Ogni incarico passa per il preventivo e l'assegnazione normali. In caso di rifiuto resta il costo di preventivo e il ramo è indisponibile. Gli indicatori a zero del ramo escluso non sono misure. Il motivo localizzato proviene da `offer`.

La durata è il minore tra sette giorni e i giorni rimanenti fino al milionesimo. La tensione si somma in punti-giorno per ogni chiusura successiva, escludendo oggi. Un giorno a 80 seguito da uno a 70 contribuisce 150. Servizi e sfollati presenti riguardano il distretto alla fine della finestra. Fiducia del rivale e variazione del contatore cumulato dei cambi riguardano l'isola. La proiezione si arresta anche con un incarico ancora in corso. Il costo resta impegnato.

[checkResponse](../tests/sim_tests.cpp) confronta ordini reali su copie nei 26 centri, costi, missioni pendenti, un insuccesso, mancanza di fondi, ultimo giorno utile, ricarica bilingue e identità del salvataggio prima e dopo la lettura.

## Movimenti degli sfollati

Per ripetere il [caso Morelos](DESIGN.md#movimenti-degli-sfollati) avviare dalla radice e avanzare di 38 giorni senza ordini.

```sh
./build/cintel --scenario scenari/turni.cfg --seed 37030 --place 0
```

Al giorno 39 premere D → Risposta → Centro più teso → Movimenti. Risposta o Esc riapre il confronto sullo stesso centro. Per Los Verado usare il seme 1994, `--place 9` e 55 avanzamenti. Aprire Movimenti direttamente da Risposta, mantenendo il distretto iniziale.

[World::responseOutlook](../sim/sim.cpp) accompagna ogni ramo disponibile con un elemento di `flows`. Su ogni copia registra per indice di persona il distretto di rifugio alla chiusura precedente, oppure −1 se `displacedDays` è zero. Confronta le chiusure successive di una finestra di sette giorni, più breve a fine calendario. In un ramo indisponibile i campi restano a zero e non costituiscono osservazioni.

| Campo | Chiusura precedente | Nuova chiusura |
|---|---|---|
| `arrivals` | Non sfollato, ovunque | Sfollato qui |
| `transfersIn` | Sfollato altrove | Sfollato qui |
| `returns` | Sfollato qui | Non più sfollato |
| `transfersOut` | Sfollato qui | Sfollato altrove |

Il valore finale `branches[i].displaced` è uguale a `initial + arrivals + transfersIn − returns − transfersOut`. Il conteggio `unique` include le presenze alla chiusura iniziale. Ogni identità conta una volta anche se ricompare. Le transizioni non dipendono dal diario degli episodi, che può essere assente o limitato agli ultimi quattro. Un movimento che si concludesse fra due osservazioni senza modificare lo stato alle chiusure sarebbe invisibile.

Le regole civili attuali consentono a chi è già sfollato di restare nel rifugio o rientrare a casa. Perciò i trasferimenti diretti tra rifugi sono zero. Se presenti, sul totale dell’isola le entrate e le uscite per trasferimento si compenserebbero a parità di traiettoria. Sommare centri con ordini diversi mescolerebbe alternative incompatibili. [checkFlows](../tests/sim_tests.cpp) controlla il bilancio sul ramo senza ordini nei 26 centri, le persone distinte, gli episodi ripetuti e l’identità dei 16 ingressi a Morelos.

### Movements of displaced people

Advance 38 days without orders using the command above. Open D → Response → Highest tension → Movements. Response or Esc returns to the same district. The initial close and up to seven further daily closes determine distinct people. New episodes start from an undisplaced state, returns end displacement and transfers change shelters while displacement continues. Current rules only allow staying or returning once displaced, so direct transfers are zero. The initial count plus new episodes and transfers in minus returns and transfers out matches the final local count. Any movement entirely between closes would be unobserved. Unavailable branches carry no measurements.

## Ospitalità

[ospitalita.cfg](../scenari/ospitalita.cfg) aggiunge solo `hosting=1` a [nuclei.cfg](../scenari/nuclei.cfg). Il valore predefinito è 0. Per attivarlo occorrono laboratorio, legami e nuclei in Osserva o Influenza. Il comando per il [caso di Santa Helena](DESIGN.md#ospitalità) dalla radice è il seguente.

```sh
./build/cintel --scenario scenari/ospitalita.cfg --seed 1994 --place 0
```

Dopo 30 avanzamenti senza ordini premere D → Ospitalità → Più ospiti. Le frecce orizzontali scorrono i centri con coppie attive. Le verticali cambiano pagina, sei coppie per pagina. Dossier o Esc ritorna al Dossier. Il riposo conta le persone presenti nel centro selezionato, anche se il soggiorno è terminato altrove.

### Assegnazioni e riposo

La fase [hosting](../sim/sim.cpp) segue gli spostamenti e l'aggiornamento dei bisogni. Precede Mutuo aiuto, che legge il bisogno già modificato in `aidBefore`. Sono esclusi i due vertici, le unità e il ruolo 3. Nessun nuovo tiro casuale. La fase gira anche nelle copie usate dalle previsioni.

1. Decrementare i riposi preesistenti. Rinnovare prima le coppie rimaste idonee nello stesso centro, con durata precedente inferiore a tre giorni.
2. Chi ospita deve essere nel proprio centro di domicilio, appartenere a un nucleo, avere bisogno ≤55 e non essere sfollato. Chi viene accolto deve risultare sfollato nel centro con bisogno ≥45. Un rientro, il venir meno di un requisito o il raggiungimento del limite chiudono il soggiorno. I due partecipanti hanno riposo 2 alla prima chiusura senza coppia, 1 alla seguente, poi 0. Per esempio dopo un soggiorno nei giorni 2–4 riposano nei giorni 5 e 6 e tornano disponibili al 7.
3. Per le nuove assegnazioni considerare soltanto persone libere e senza riposo. Fra gli ospitanti prevale il bisogno minore, fra gli ospiti il maggiore. A parità prevale l'indice minore. L'ordine vale anche per scegliere il rappresentante di ciascun nucleo. Ogni nucleo può offrire un posto. Le coppie già rinnovate non partecipano di nuovo.
4. Ad ogni chiusura attiva registrare +2 sul bisogno dell'ospitante e −2 su quello dell'ospite. L'ospitalità non termina lo sfollamento. L'eventuale scambio di Mutuo aiuto nella stessa giornata è distinto. L'assenza di coppie attive non implica che tutti stiano riposando.

### Archivi SAO_11

Con Ospitalità attiva senza Carico né Rinvio la riga delle opzioni dopo i 26 centri è `1 shifts mutual provenance coordination 1 households`. Le sezioni delle altre opzioni attive rimangono nel loro ordine. In coda [io.cpp](../sim/io.cpp) conserva per ogni persona cinque interi.

| Campo | Valore |
|---|---|
| hostPartner | Indice reciproco nella popolazione, −1 se assente |
| hostDays | Durata corrente 1–3, zero fuori dal soggiorno |
| hostDelta | +2 per chi offre il posto, −2 per chi lo occupa, altrimenti 0 |
| hostRest | Chiusure di riposo residue, inclusa l'attuale, 0–2 |
| hostTotal | Giornate individuali accumulate in entrambi i ruoli |

Salvataggio e caricamento verificano reciprocità e durata, segni opposti, idoneità, posizione, uso singolo del nucleo, limiti temporali e parità del totale personale sommato sull'isola. Il controllo recupera il bisogno precedente allo scambio da `aidBefore` quando è attivo Mutuo aiuto, altrimenti dal bisogno finale. Lo storico non contiene l'elenco completo dei soggiorni passati e non permette di ricostruirli tutti. [checkHosting](../tests/sim_tests.cpp) prova i due tipi di nuclei, la variante combinata con le altre opzioni, il cambio di lingua e la ripresa al giorno 31 fino al 91. Le partite precedenti mantengono Ospitalità disattivata.

### Hosting

The sandbox option requires personal ties and households in Observe or Influence mode. After movement and before Mutual aid, eligible existing pairs continue for at most three days. A household may offer one place through a civilian at home with need ≤55 who is not displaced. Eligible displaced guests have need ≥45. New pairs match the lowest host need to the highest guest need in the district, breaking ties by lower index. Both rest for two daily closes after a stay. Hosting without Load or Review selects SAO_11 as the save format, including current pairs, need changes, rest and cumulative person-days. Older formats retain their previous rules.

## Soccorsi agli sfollati

Per ripetere l'[esempio di Santa Helena](DESIGN.md#soccorsi-agli-sfollati) dalla radice del progetto avviare il gioco come segue.

```sh
./build/cintel --scenario scenari/ospitalita.cfg --seed 1994 --place 0
```

Dopo 30 avanzamenti senza ordini premere D → Ospitalità → Più ospiti → Soccorsi. La selezione è quella di Ospitalità, anche quando si è aperto il Dossier da un centro diverso. Ospitalità o Esc ripristina quel centro e la pagina delle coppie. Prepara soccorsi apre Ordini con agente, incarico e centro preselezionati. Solo Conferma ordine impegna agente e crediti. Per ripetere il secondo esempio usare `--place 9` e 55 avanzamenti senza ordini, poi D → Ospitalità → Soccorsi direttamente a Los Verado.

### Gruppo e finestra

[World::hostingOutlook](../sim/sim.cpp) richiede Ospitalità attiva nel laboratorio, distretto 0–25 e giorno da 1 a 999.999. `members` conta le persone presenti nel centro con `displacedDays > 0` alla chiusura odierna. L'insieme dei loro indici resta fisso. Un centro senza sfollati restituisce una scheda disponibile con zero membri, nessuna simulazione e nessuna possibilità di preparare un ordine da qui.

Ogni alternativa parte da una copia della partita, inclusi generatore casuale e missioni in corso. Nel ramo 0 non si impartisce alcun nuovo ordine. Il ramo 1 usa il normale preventivo e una sola assegnazione di Soccorsi all'agente 2, azione 3. Se l'ordine è vietato si espone il motivo di `offer` nella lingua scelta e si conserva il costo quotato, senza mostrare misure. Un insuccesso durante la missione resta nel confronto con il suo costo. Anche un ordine ancora in corso alla fine della finestra resta nel ramo.

Si misurano le prossime `days = min(7, 1000000 − day)` chiusure, escludendo oggi. Durante il periodo ogni membro contribuisce a ogni chiusura, anche se ha lasciato il centro o è rientrato. Il denominatore indipendente dall'esito è `members × days`.

| Campo | Valore |
|---|---|
| needSum | Somma intera del bisogno finale di ogni persona a ogni chiusura, dopo ospitalità ed eventuale mutuo aiuto. Dividere per il denominatore per ottenere la media. |
| highNeedDays | Giornate-persona con bisogno strettamente superiore a 68. Il valore 68 è escluso. |
| hostedDays | Giornate-persona da ospite, con `hostDelta < 0`. L’eventuale ruolo di ospitante non conta. |
| returned | Persone distinte risultate almeno una volta non sfollate alla chiusura. |
| finalDisplaced | Membri ancora o di nuovo sfollati all'ultima chiusura, in qualsiasi centro. |

Nessuna variazione al formato SAO_11. Il confronto si ricalcola dalla partita caricata. [checkHostingOutlook](../tests/sim_tests.cpp) controlla la ripresa bilingue, l'identità dell'archivio, i rami indisponibili, gli ordini pendenti, il limite del calendario e il computo per identità su tutti i 26 centri in quattro date. Include il valore esatto 68 e rientri seguiti da nuovi episodi.

### Relief for displaced people

Advance 30 days without orders from the command above. Open D → Hosting → Most guests → Relief. The selected Hosting district determines the group, including displaced people without a host. Empty groups have no branches. Both copies retain pending orders. One copy adds a single ordinary relief order if available. The next seven closes, or fewer near the end of the calendar, follow the original group everywhere. Divide total need by members times days. Count need strictly above 68 and hosting as a guest in person-days. Count returned members once per person and final displacement at the last close, even after a return. Prepare relief opens Orders. Only Confirm order spends credits in the live game.

## Rientri

Per ripetere il [caso di Miguel Guerra](DESIGN.md#rientri) avviare dalla radice del progetto il comando seguente.

```sh
./build/cintel --scenario scenari/ospitalita.cfg --seed 38007 --place 0
```

Dopo 30 avanzamenti senza ordini premere D → Ospitalità → Più ospiti → Soccorsi → Rientri. Sinistra e destra cambiano persona nell’ordine della popolazione. Su o Cerca rientro cerca il membro successivo che rientra in almeno una delle alternative disponibili. Giù o Cerca sfollamento cerca chi ricomincia un episodio. A Los Verado la seconda ricerca torna al primo membro, Miguel. Soccorsi o Esc ripristina il confronto sullo stesso centro. Per Carrillos usare il seme 38019. Su trova Fabio Batista, decimo membro del gruppo.

### Osservazioni individuali

[World::hostingOutlook](../sim/sim.cpp) registra i percorsi nelle stesse copie e negli stessi passi che producono le [misure del gruppo](#soccorsi-agli-sfollati). Per ogni ramo disponibile, `paths` è ordinato per indice crescente. `person` è l’indice stabile nella popolazione, distinto dalla posizione nella lista del gruppo. La riga `days[0]` è lo stato comune di oggi. Le righe da 1 a `result.days` descrivono le chiusure successive. Le posizioni oltre il calendario conservano il distretto −1 e non si mostrano. Un ramo non disponibile ha vettore vuoto. Quando il preventivo vieta un nuovo ordine, il riferimento resta consultabile.

Ogni riga riporta il distretto effettivo, il bisogno alla chiusura, lo stato di sfollamento e la presenza di un ospitante. Il bisogno sopra 68 è evidenziato in oro. L’asterisco segnala `hostDelta < 0`. La prima riga non entra nelle somme di bisogno né nelle giornate da ospite.

| Ieri | Oggi | Interpretazione |
|---|---|---|
| Sfollato | Non sfollato | Primo rientro nella finestra o rientro successivo |
| Non sfollato | Sfollato | Nuovo episodio |
| Sfollato | Sfollato in altro distretto | Trasferimento nello stesso episodio |
| Non sfollato | Non sfollato in altro distretto | Movimento ordinario |

La regola civile corrente consente a chi è già sfollato di restare oppure rientrare. Un trasferimento diretto tra rifugi non compare nei due esempi. Non si può vedere un evento interamente compreso fra due chiusure. Il primo rientro si riferisce solo alla finestra. La scheda non altera ordini, crediti, cronologia o stato casuale e non aggiunge dati al formato SAO_11.

[checkHostingPaths](../tests/sim_tests.cpp) controlla tutte le 560 osservazioni nei due rami dei due esempi, ricalcola i totali a partire dalle persone, verifica un ordine non disponibile e il ripristino nella seconda lingua. [checkHostingOutlook](../tests/sim_tests.cpp) verifica anche il limite del calendario, la soglia stretta di bisogno, le missioni pendenti e l’assenza di sfollati.

### Returns

Run the command above and advance 30 days without orders. Open D → Hosting → Most guests → Relief → Returns. Left and right change person. Up finds the next member returning in either available branch. Down finds a new displacement episode. Relief or Esc restores the comparison in the same district. The initial row is common to both branches and excluded from totals. The following rows track the actual district, need, displacement and guest status at each close. The first return is the first within the forecast. A transfer changes shelter while displacement continues. The forecast does not record events entirely between closes or change the current game.

## Carico

[carico.cfg](../scenari/carico.cfg) aggiunge solo `host_load=1` a [ospitalita.cfg](../scenari/ospitalita.cfg). Sono necessari laboratorio, legami, nuclei e ospitalità. Avviare dalla radice con una build locale.

```sh
./build/cintel --scenario scenari/carico.cfg --seed 1994 --place 0
```

Dopo 30 giorni senza ordini scegliere D → Ospitalità → Carico → Più blocchi. Il massimo, a parità per indice minore, è [Iguala](DESIGN.md#carico). Il centro è il domicilio del nucleo. Sinistra e destra cambiano centro, su e giù cambiano pagina. Esc torna al registro di partenza.

[Il modello](../sim/sim.cpp) rinnova prima le coppie idonee. Per ogni nucleo conta anche un solo membro idoneo. La decisione della giornata segue questa precedenza e usa il carico di ieri, senza nuovi tiri.

| hostChoice | Condizione | Carico a fine giornata |
|---|---|---|
| 1 | Ospite presente, anche per rinnovo | +2 |
| 2 | Almeno un offerente idoneo, carico da 4 in su | −1 |
| 3 | Offerente idoneo sotto soglia, nessuna richiesta residua | −1 |
| 4 | Nessun membro idoneo | −1 |
| 0 | Primo giorno, nessuna valutazione | 0 |

Il valore resta fra 0 e 10. Un nuovo soggiorno parte al massimo da 3 e dura al massimo tre giorni, quindi il massimo raggiungibile è 9 mentre si ospita e 8 in recupero. Il riposo dei singoli rimane distinto.

### Archivi SAO_12

Con Carico attivo senza Rinvio [io.cpp](../sim/io.cpp) scrive la riga `1 1 shifts mutual provenance coordination 1 households` dopo i centri. Alla sezione di Ospitalità segue una riga `hostLoad hostChoice` per persona. I campi sono zero fuori dal capofila e il primo giorno. Le verifiche considerano durata, limiti raggiungibili, coppie ed esiti. La sola fotografia finale non ricostruisce tutte le decisioni passate. [checkHostLoad](../tests/sim_tests.cpp) copre ripresa, scelte, soglie e incoerenze. Senza Carico i formati precedenti rimangono invariati.

**Load.** With Load enabled and Review off, saves use SAO_12. Each household lead stores the latest choice and closing load. Yesterday’s load of at least four prevents new offers. Renewals still use the ordinary three-day cap. Hosting adds two points and recovery removes one down to zero. The reachable peak is nine on a scale of zero to ten.

## Sostegno

`World::loadOutlook(district)` in [sim.cpp](../sim/sim.cpp) è disponibile nel laboratorio con Carico anche in assenza di sfollati. Un indice fuori da 0–25, il giorno finale 1.000.000 o una data non valida producono una struttura vuota. Si possono osservare fino a sette chiusure future. L’orizzonte si accorcia alla fine del calendario.

- `LoadOutlook.days` è il numero di sere future. In ciascun ramo disponibile `days[0]` fotografa la giornata corrente prima di ogni ordine aggiuntivo. Le posizioni da 1 a `days` corrispondono alle chiusure da domani in poi. Totali esclude oggi.
- Le due copie mantengono gli ordini in corso. Il ramo 0 avanza senza aggiunte. Il ramo 1 chiede il preventivo ordinario e tenta `order(2, 3, district)`. Se l’invio è impossibile resta il costo del preventivo, `available` è falso e i dati giornalieri restano vuoti. Un ordine inviato rimane nel confronto anche in caso di insuccesso.
- Ogni sera, per ciascun capofila con `home == district` si sommano un nucleo e il suo carico a fine giornata. Le scelte 1, 2 e 3 alimentano rispettivamente `active`, `blocked` e `free`. Il primo giorno le decisioni sono ancora assenti. Dal secondo giorno la differenza fra `households` e le tre categorie conta i nuclei senza membri idonei.
- Per chi ha `district` uguale al centro scelto e `displacedDays > 0` si sommano una presenza e il bisogno personale. Chi ha `hostDelta >= 0` contribuisce anche a `unmet`, comprese le persone a riposo o sotto soglia. A ogni chiusura `displaced == active + unmet`. Per una media sul periodo dividere la somma di `need` per la somma di `displaced`. Con denominatore zero la media è indefinita.

Per la [replica di Iguala](DESIGN.md#sostegno) usare il comando della sezione Carico. Nella scheda Sostegno le frecce orizzontali scorrono le sere. Da Totali, destra apre il giorno 32 e sinistra il 38. Su e giù ripristinano le somme. Prepara soccorsi apre Ordini. Solo la conferma spende i 9 crediti e occupa l’agente. Esc da Ordini annulla la preparazione e torna alla stessa sera. Esc da Sostegno ripristina il centro e la pagina di Carico.

Non cambia il formato SAO_12. [checkLoadOutlook](../tests/sim_tests.cpp) ricalcola le chiusure dei 26 centri da partite effettive usando i partner per verificare la copertura. Controlla il primo giorno, l’ultima data, l’ordine pendente, il bilancio insufficiente, la ricarica bilingue e l’identità binaria dell’archivio prima e dopo la consultazione.

**Support.** Only available with Load. Day zero is the current snapshot and is excluded from totals. Both branches retain existing missions. The second adds an ordinary Relief order if possible. Each evening uses household homes and the current locations of displaced people. Divide total need by displaced person-days for a mean when the denominator is positive. Preparing the order leaves the live game unchanged until confirmation.

## Consigli

Nel laboratorio [World::councilOutlook()](../sim/sim.cpp) copia lo stato completo e avanza senza altri ordini fino a `day + 10 − day % 10`. Si osservano da uno a dieci aggiornamenti, inclusa la sera della seduta. Al giorno 999.999 è visibile la seduta del milionesimo giorno. In campagna, al termine del calendario o con data non valida la struttura ha `available = false`, distretto −1 e valori numerici a zero.

1. `initialPacts` è il totale di partenza. Ogni giorno la previsione confronta i 26 patti prima e dopo la fase missioni, compresi gli effetti differiti. `missionGains` e `missionLosses` contano rispettivamente i passaggi 0 → 1 e 1 → 0. Un acquisto annullato nella stessa fase nello stesso centro non cambia i due contatori.
2. `revoked` conta separatamente le revoche durante l’aggiornamento sociale. Per un patto in vigore serve tensione sopra 82 oppure consenso sotto 24, insieme al valore locale di crisi inferiore a 9 su 100. La revoca sottrae due punti di fiducia entro i limiti della scala. Con [Rinvio](#rinvio) la revoca è subordinata al riesame.
3. Il giorno della seduta la fotografia nazionale segue eventuali tagli alla scadenza commerciale. Il centro è determinato dal canale 411 del seme e della data, modulo 26. Il modello registra patto e indicatori locali prima dell’adesione. La verifica usa `decisionPacts = initialPacts + missionGains − missionLosses − revoked`.
4. Se tutti i requisiti sono soddisfatti, `joined` vale uno e la fiducia cresce di un punto fino al limite di 100. `trustBefore` e `trustAfter` delimitano solo questo passaggio. Altri eventi della sera possono modificare ancora la fiducia, inclusa la penalità ogni quindici giorni se la fotografia nazionale conta zero patti. La decisione del governo usa quella fotografia e la fiducia aggiornata. Alla chiusura `finalPacts = decisionPacts + joined`.

Per la [replica](DESIGN.md#una-seduta-a-matto-hanmos) partire dalla radice con una build locale.

```sh
./build/cintel --scenario scenari/turni.cfg --seed 1994 --place 0
```

[checkCouncil](../tests/sim_tests.cpp) verifica le 96 sedute, il confronto con Governo alla vigilia, i valori di soglia, il limite della fiducia, un contratto in scadenza, una smentita, un patto in missione, la ripresa bilingue e il salvataggio identico prima e dopo la lettura. I dati della previsione sono temporanei. Cronologia e formato del salvataggio rimangono invariati.

**Councils.** This sandbox forecast copies the current state and runs to the next strictly future multiple of ten. Mission gains and losses count net changes per district per daily mission phase. Local revocations are recorded separately. The national pact count is taken after trade expiry and before accession. Trust is sampled immediately before and after accession and can change again before the day ends. The close includes the new pact.

## Rinvio

`review=1` richiede soltanto `sandbox=1`. È compatibile con le altre opzioni e predefinito a zero. Il file [rinvio.cfg](../scenari/rinvio.cfg) conserva il seme 1994. Per riprodurre [le due decisioni](DESIGN.md#due-esiti-nel-seme-2001) cambiare il seme all’avvio.

```sh
./build/cintel --scenario scenari/rinvio.cfg --seed 2001 --place 0
```

Dopo 62 avanzamenti senza ordini aprire D → Governo → Consigli → Rinvio. Al giorno 63 il rinvio di Sierra Compos è già in corso. Consigli prevede quindi zero nuovi rinvii e una revoca entro il giorno 70. Al giorno 87 la stessa procedura prevede una conferma entro il 90 a Nueva Laguana.

### Calendario e contatori

1. Dopo gli aiuti locali, un centro con patto e tensione sopra 82 oppure consenso sotto 24 entra in riesame se il valore locale sul canale 51 è minore di 9 su 100. Il contatore `District::reviewDays` parte da 3. Con l’opzione spenta resta la revoca immediata.
2. Le tre chiusure successive portano il contatore a 2, 1, 0. Solo alla terza si verificano gli indicatori, dopo gli aiuti locali. È sufficiente una qualunque delle due cause, anche diversa da quella iniziale, per revocare con la normale penalità di due punti di fiducia. Tensione 82 e consenso 24 consentono la conferma. Non si aggiungono estrazioni casuali.
3. Una smentita che fa cadere il patto nella fase missioni azzera subito il contatore. Il caso figura tra le perdite per missione. Il riesame non ha più luogo.
4. Nella [previsione](#consigli), `opened` e `upheld` contano rispettivamente le aperture e le conferme da domani fino alla seduta inclusa. `revoked` conta le revoche locali effettive. `pending` conta i patti ancora in esame alla chiusura della seduta. Nel seme 1995 il rinvio aperto al giorno 89 a Estanchias Goucho resta in corso al 90 e si conclude al 92.

### Archivi SAO_13

Solo con Rinvio attivo [io.cpp](../sim/io.cpp) scrive la riga `1 hostLoad hosting shifts mutual provenance coordination contacts households` dopo i parametri locali. Alle sezioni delle opzioni attive seguono 26 righe con i giorni residui in ordine di centro. Un valore positivo richiede un patto, un intervallo 1–3 e una data di apertura coerente con il calendario e il valore locale deterministico. Alla chiusura iniziale del rinvio deve persistere una delle due cause. Nelle sere successive gli indicatori possono già essersi ripresi. L’archivio non conserva tutte le condizioni locali passate.

[checkReview](../tests/sim_tests.cpp) prova la configurazione minima e quella combinata, il caricamento di SAO_3 e SAO_12, gli archivi incoerenti, la ripresa bilingue al giorno 63, la cancellazione per missione, i limiti 82/83 e 23/24 e l’identità della partita al giorno 90 dopo ricarica. Il formato delle campagne e dei laboratori senza Rinvio resta quello precedente.

**Review.** With `review=1` in the sandbox, the ordinary local revocation trigger starts a countdown at 3. On the third subsequent evening, either tension above 82 or support below 24 ends the pact. Otherwise it stands without a reward. Losing the pact during the mission phase cancels the review immediately. SAO_13 stores the remaining days for each district. Forecast counts distinguish new reviews, pacts upheld, actual revocations and reviews still open at the next meeting.

## Durata

`World::reviewOutlook() const` è definita in [sim.cpp](../sim/sim.cpp). Il confronto è riservato al laboratorio con `review=1`. Serve almeno una sera futura e nessun distretto con `reviewDays` positivo. Fuori da queste condizioni la struttura ha `available = false` e campi a zero.

Si copiano il mondo corrente, lo stato casuale e gli ordini pendenti. Il ramo 0 disattiva il rinvio solo sulla copia, il ramo 1 conserva la regola attiva. Non vengono aggiunti ordini. Nessun ramo cambia il passato. I patti di partenza incorporano quindi gli effetti delle decisioni già concluse. Il confronto non equivale a far ripartire il mondo dal primo giorno con un’altra configurazione.

Ogni ramo osserva le prossime `min(10, 1000000 − giorno)` chiusure, escludendo oggi.

| Campo di ReviewBranch | Intervallo e significato |
|---|---|
| pactDays | Somma serale dei patti attivi nell’isola. Due patti per cinque sere contano dieci giornate |
| waitingDays | Parte delle giornate di patto con riesame in corso. Contare una volta per centro e sera, senza sommare le scadenze residue |
| opened, upheld, revoked | Avvii, conferme e revoche locali nell’intervallo. Si usano i contatori di Consigli durante l’aggiornamento sociale |
| transitions, civilianDays | Differenza tra contatore finale e iniziale dei passaggi, e numero di sere concluse con governo civile |
| pending, pacts, trust | Numero dei patti ancora in esame, totale dei patti attivi e fiducia all’ultima chiusura |

Una smentita in missione può interrompere un rinvio senza causare né conferma né revoca locale. La differenza fra aperture e conferme non rappresenta, da sola, le revoche. Per lo stesso motivo si misura direttamente quanti patti attendono ancora una decisione.

### Replica

```sh
./build/cintel --scenario scenari/rinvio.cfg --seed 2001 --place 0
```

Dopo 61 giorni senza ordini aprire D → Governo → Consigli → Rinvio → Durata. Rinvio o Esc torna al pannello precedente. Per il secondo esempio proseguire nella stessa partita per altri 24 giorni fino al giorno 86. [Lettura dei risultati](DESIGN.md#due-partenze-dallo-stesso-mondo).

[checkReviewOutlook](../tests/sim_tests.cpp) controlla i semi 1994–2001 dello scenario Rinvio senza ordini. Usa le partenze 1, 11, 21 fino a 111, aggiungendo 62 e 86. Il seme 1995 al giorno 91 e il seme 1998 al giorno 86 hanno un riesame in corso. Per le 110 coppie disponibili la prova confronta la previsione con gli stati giornalieri di due copie avanzate con l’interfaccia ordinaria. Altri casi verificano archivio invariato, ricarica bilingue, calendario finale, smentita e soglia del consenso. La previsione non aggiunge campi al formato SAO_13.

**Duration.** The two copies retain pending orders. Branch 0 switches to immediate revocation from now on, branch 1 keeps Review active. An ongoing review prevents comparison. The next ten closes exclude today and stop at the calendar limit. Sum active pacts and the subset still waiting, count local events separately from mission losses, and read pending reviews, pacts and trust at the final close. Government changes are measured over the interval.

## Fonti

`World::reportBounds(district)` in [sim.cpp](../sim/sim.cpp) usa soltanto il rapporto restituito da `World::report` e la modalità corrente. Un indice esterno a 0–25 produce una struttura vuota. In laboratorio `exact` vale vero e ogni fascia coincide col valore mostrato. Un singolo intervallo può ridursi a un punto anche in campagna, per esempio con fonti di qualità 100.

### Calcolo dei limiti

Sia Q la qualità pubblica delle fonti e V la stima pubblica delle voci. Per ciascuna intensità intera ipotetica h da 0 a 100 si calcola lo scarto massimo con la stessa divisione intera usata dal rapporto.

```text
e(h) = floor((100 − Q) × (80 + h) / 650)
H = { h in 0..100 | abs(h − V) ≤ e(h) }
M = max(e(h) per h in H)
```

L’insieme contiene sempre V. Il ritaglio di una stima fra 0 e 100 non può allontanarla dal valore di partenza. L’intensità effettiva usata per generare la stima di Voci è quindi una delle ipotesi compatibili. Il massimo M copre anche lo scarto applicato a Opposizione, Tensione, Servizi e Scorte. Per Danni la formula originaria legge la stima V già sostituita nel rapporto, quindi basta e(V).

Per una stima S e il raggio R così determinato, la fascia inclusiva è `[max(0, S − R), min(100, S + R)]`. L’ordine in `bands` è opposizione, tensione, servizi, scorte, danni e voci. Il calcolo non tenta di ricostruire il tiro, non interroga lo stato locale nascosto e non afferma che tutti i punti della fascia siano realizzabili. Il limite è prudente anche quando il rapporto tocca un estremo della scala.

Per il [caso in campagna](DESIGN.md#fonti) usare la build dalla radice.

```sh
./build/cintel --scenario scenari/sao.cfg --seed 1994 --place 6
```

[checkReportBounds](../tests/sim_tests.cpp) prova tutte le 10.201 coppie di qualità e voci da 0 a 100 in ciascuna modalità. Verifica gli estremi 0 e 100, gli indici invalidi, le stime invariate, gli archivi identici prima e dopo la consultazione e il seguito di una partita con missione in corso. Il campione di sviluppo osserva i giorni 1, 2, 3, 7, 15 e 30, semi 1994–2001, senza ordini.

**Intel.** For each possible rumour level, compute the original integer error bound. Retain the largest error compatible with the public rumour estimate. Damage alone uses the error at the published estimate because it is calculated last. Bounds are clipped to 0–100. They provide no probability distribution. In the sandbox both bounds equal the exact value.

## Bollettino e SAO_14

[bollettino.cfg](../scenari/bollettino.cfg) aggiunge solo `bulletin=1` al laboratorio di crisi. L’opzione richiede il laboratorio, può convivere con tutte le altre e resta disattivata per impostazione iniziale. Dopo la registrazione delle statistiche iniziali e di ogni sera con `(day-1)%3 == 0`, `World::issueBulletins` registra in ciascun centro giorno, qualità e sei valori di `campaignReport`, nell’ordine opposizione, tensione, servizi, scorte, danni e voci. Il normale rapporto del laboratorio rimane esatto. Le letture non avanzano il generatore casuale.

SAO_14 conserva tutti gli interruttori e in coda i 26 record. In scrittura e lettura ogni data deve essere l’ultima emissione prevista e i sette indicatori devono essere fra 0 e 100. Il giorno di emissione si richiede anche identità con il calcolo. Nei giorni intermedi manca lo stato storico completo, perciò un valore plausibile entro i limiti non è ricostruibile. I formati precedenti caricano l’opzione spenta.

**Bulletin.** SAO_14 preserves all switches and the latest 26 reports. On issue days estimates must match campaign calculations. On other days only dates and ranges can be checked against the current world.
