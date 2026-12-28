# Central Intelligence Redux

[Italiano](#italiano) · [English](#english) · [Manuale PDF](manuali/edizione/Sao-Madrigal-IT.pdf) · [English PDF manual](manuali/edizione/Sao-Madrigal-EN.pdf)

**Sao Madrigal** · Strategia politica e simulazione sociale / Political strategy and social simulation

Linux x86-64 · C++20 · SDL3 · 960 × 540 · 256 colori / colours

**v0.2.0** · [Note di versione](CHANGELOG.md#italiano) · [Release notes](CHANGELOG.md#english) · [GPL-3.0-only](LICENSE)

![Carta di Sao Madrigal con Santa Helena selezionata e due dispacci del primo giorno. Map of Sao Madrigal on day one, with Santa Helena selected.](docs/CARTA.png)

## Italiano

[Primo giorno](#primo-giorno) · [Installazione](#installazione) · [Comandi](#comandi) · [Laboratorio](#laboratorio) · [Progetto e licenza](#progetto-e-licenza)

**La giunta ha preso il potere. Il rivale chiede un mandato per governare.** Dirigi i tre reparti, politica, propaganda e militare, sull'isola di Sao Madrigal. Hai 27 operativi e un bilancio limitato. Le concessioni petrolifere, i rapporti con le amministrazioni locali e le notizie che circolano fra i centri influenzano le sorti della campagna.

Le tue fonti possono sbagliare. Mentre valuti un rapporto, i residenti decidono se andare al lavoro, partecipare a uno sciopero, lasciare casa o rientrare. Pattuglie e ribelli si muovono fra i 26 centri. La popolazione iniziale standard comprende 1.360 persone. Bisogni, paure e memoria delle crisi continuano a pesare anche dopo un cambio di governo.

### Primo giorno

1. La carta si apre in pausa. Leggi **Dossier** per conoscere il mandato. A Santa Helena ha sede il Parlamento. Il Palazzo presidenziale si trova a Estanchias Goucho.
2. Seleziona **Nueva Laguana**, sede del rivale. Apri **Stato** per controllare servizi, scorte e qualità delle fonti. In **Persone** puoi vedere dove si trovano gli abitanti e cosa stanno facendo.
3. In **Agenti** scegli un operativo disponibile. Apri **Ordini**, seleziona **Osservazione** e valuta il costo, il rischio e la durata prima di confermare. Avanza di un giorno con **+1**. Controlla il **Registro** alla data prevista.
4. Scegli come ottenere il mandato. Puoi cercare patti locali, perseguire una vittoria elettorale o assistere alla caduta della giunta in una crisi. Per vincere devi sostenere il governo civile per dieci giorni consecutivi con almeno tre patti, fiducia 45, servizi 35 e legittimità 35. Puoi continuare dopo l'esito.

**Leggere la carta.** Sulla carta di base **P** indica il Palazzo e **Q** il quartier generale del rivale. Premi **M** per passare a Consenso, Tensione e Servizi. Il triangolo con la punta in basso indica un valore basso, il quadrato un valore intermedio e il triangolo con la punta in alto un valore alto. Leggi le soglie in legenda. In campagna i valori sono stime locali. Nel laboratorio sono esatti.

![Livello Tensione. Carrillos al 40% ha un triangolo verso il basso, Nueva Laguana al 41% un quadrato. Dal 61% il triangolo punta in alto.](docs/TENSIONE-IT.png)

[Guida in testo semplice](manuali/edizione/it.txt) · [Vedute dei centri](docs/VEDUTE.png) · [Regole e bilanciamento](docs/DESIGN.md)

### Installazione

**Dai sorgenti su Debian 13 x86-64.** Installa i pacchetti indicati. Le intestazioni e la libreria di SDL3 provengono dal sistema. Solo la compilazione dei sorgenti pubblici richiede `python3-pil` e `fonts-dejavu-core` per generare i caratteri bitmap. Il gioco installato funziona senza Python.

```sh
sudo apt install git build-essential cmake ninja-build libsdl3-dev python3-pil fonts-dejavu-core
git clone https://github.com/Indr1d-C0ld/Central-Intelligence-Redux.git
cd Central-Intelligence-Redux
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel 4
ctest --test-dir build --output-on-failure
./build/cintel --lang it
```

Per le prove estese servono anche `python3` e `pkg-config`. Lo [script di collaudo](tests/qa_verifica.sh) usa la directory `qa/` e sostituisce i risultati precedenti. Il [riferimento tecnico](docs/AVVIO.md) descrive installazione locale, prove senza schermo, catture e struttura del codice.

**Da un pacchetto Linux già disponibile in locale.** Estrai tutta la cartella, entra nella directory che contiene il programma ed esegui `./cintel`. Conserva `arte/` e la libreria `libSDL3.so.0` se inclusa. Per una build con SDL3 di sistema serve `libsdl3-0`. Il gioco funziona offline.

### Comandi

| Tasti | Funzione |
|---|---|
| Frecce sinistra e destra, clic | Cambia centro, anche fra i villaggi senza etichetta |
| Spazio, 1, 2, 3, Invio | Pausa o ripresa, tre velocità, un giorno alla volta |
| D, M, T, I | Dossier, livello cartografico, andamento, stato locale |
| A, P, O | Agenti, persone, ordini |
| R, C | Registro, esportazione di `cronologia.csv` |
| N, B | Nuova partita, confronto nel laboratorio |
| F, F5, F9 | Archivio, salva nella posizione attiva, carica |
| L, S, F11 | Lingua, effetti sonori, schermo intero |
| F1, Esc | Guida, ritorno alla carta o apertura dell'archivio |

**Tastiera e accessibilità.** Tab e Maiusc+Tab scorrono i comandi. Invio attiva la selezione. I pannelli fermano il tempo. I dispacci restano leggibili senza audio. Il pulsante IT/EN o il tasto L traduce anche lo storico e conserva la preferenza. L'italiano è la lingua iniziale.

**Salvataggi.** Scegli una delle tre posizioni in Archivio. F5 sovrascrive quella attiva. Salva prima di chiudere o iniziare una nuova partita. L'archivio mostra la cartella dei dati, modificabile con `--data DIR`. La campagna e il laboratorio classico usano SAO_3 per conservare scenario, ordini pendenti e stato casuale. Con i legami attivi si usa SAO_4, che conserva anche contatti, fiducia e notizie ricevute. Il gioco legge SAO_2, SAO_3 e SAO_4. Le versioni precedenti del gioco non aprono SAO_4. I salvataggi DOS sono incompatibili.

### Laboratorio

Scegli **Nuova → Laboratorio sandbox** per osservare l'isola senza scadenza, con dati locali esatti. Premi **B** per confrontare quattro politiche sui prossimi 7, 30 o 90 giorni. Ciascuna copia eredita gli ordini in corso. Riprendendo la partita ritrovi il mondo al punto di partenza.

**Legami personali.** Nella nuova partita puoi attivare questa opzione con un clic o con Tab e Invio. Il modello classico è quello iniziale. Con i legami attivi ogni abitante e ogni unità ha due contatti stabili, un vicino e un collega. I loro resoconti imperfetti e la fiducia nelle fonti possono cambiare le opinioni e la decisione di tornare a casa dopo uno sfollamento. La carta indica il modello attivo. **Valori iniziali** e **Campagna** disattivano i legami. Esc annulla le modifiche.

Ci sono cinque scenari. `sao.cfg` avvia la campagna. `crisi.cfg` e `legami.cfg` differiscono soltanto per i legami personali. `controllo.cfg` e `ospedale.cfg` isolano l'effetto dei servizi a Carrillos. Per esplorare la variante a legami attivi esegui `./build/cintel --scenario scenari/legami.cfg`. Nei file personalizzati `contacts=1` richiede `sandbox=1`.

**Segui una notizia.** Avvia `legami.cfg` e lascia passare 60 giorni senza impartire ordini. Al giorno 61 seleziona Los Verado, apri **Persone** con **P** e scegli **Fabio Cruz → Legami**. Il vicino e la collega, entrambi a Santa Helena, riferiscono oggi le loro impressioni di ieri. Stimano il consenso al movimento civile al 35% e al 36%. Il segnale che Fabio usa per formarsi un'opinione aumenta di 8 punti. La probabilità di tornare a casa, se le condizioni lo consentono, scende di 10 punti percentuali.

![La scheda di Fabio Cruz a Los Verado mostra i rapporti di Miguel Lemos e Julia Sosa e la fiducia in ciascuna fonte.](docs/LEGAMI-IT.png)

Seleziona il nome di una fonte per seguirne i legami anche in un altro distretto. **Profilo** mostra i suoi dati. **Indietro**, Esc o il tasto destro ti riportano alla persona e alla pagina di provenienza. Un rapporto scade tre giorni dopo la ricezione. Puoi ancora leggerlo, ma smette di contribuire al segnale di opinione.

![Confronto di trenta giorni nello scenario di crisi. Per ogni politica sono visibili gli sfollati finali, il picco, il primo giorno del picco e i giorni-persona.](docs/CONFRONTO-IT.png)

**Quanto pesa la durata di una crisi?** Dalla radice dei sorgenti puoi ripetere questo esperimento di 90 giorni.

```sh
./build/cintel --lang it --scenario scenari/crisi.cfg --seed 1994 --days 90 --compare 1 --csv crisi.csv
```

| Politica | Sfollati al giorno 91 | Picco | Primo giorno del picco | Giorni-persona |
|---|---:|---:|---:|---:|
| Osservazione | 482 | 496 | 66 | 32.680 |
| Soccorsi | 478 | 493 | 80 | 28.083 |
| Opposizione | 517 | 522 | 88 | 33.716 |
| Pressione | 486 | 499 | 88 | 32.209 |

Fra osservazione e soccorsi la differenza finale è di appena quattro sfollati. Nel corso dell'esperimento il ramo dei soccorsi accumula **4.597 giorni-persona in meno**. Una persona sfollata per tre giorni ne genera tre. Il conteggio parte dal giorno successivo all'avvio, qui dal 2 al 91 inclusi.

Per confrontare i modelli, ripeti il comando con `scenari/legami.cfg` e indica un CSV diverso. Con `--compare 20` ottieni quattro risultati per ciascuno dei venti semi consecutivi a partire da 1994. Per la cronologia giornaliera di una singola politica sostituisci `--compare 1` con `--policy relief`. Lo stesso seme condivide il calendario degli eventi esterni. Le scelte possono cambiare la sequenza degli esiti delle missioni.

**Modificare uno scenario.** Duplica [controllo.cfg](scenari/controllo.cfg) come `prova.cfg` nella radice e cambia solo `district.1.services=75` in `district.1.services=15`. Avvia `./build/cintel --scenario prova.cfg --place 1` e osserva Carrillos. [ospedale.cfg](scenari/ospedale.cfg) contiene già questa variazione. La [specifica del modello](docs/SIMULAZIONE.md) elenca identificatori, intervalli e limiti.

**Quanto conta la difficoltà?** Su 64 semi il giocatore automatico che sostiene l’opposizione vince 20 campagne in classe difficile, 50 in media e 62 in facile. Con il seme 26007 vince in media e perde in facile. Puoi [ripetere le 384 campagne](docs/DESIGN.md#ripetere-le-384-campagne) e confrontare ciascuna con una partita senza ordini. Questi risultati descrivono una strategia automatica. La difficoltà percepita dai giocatori resta da misurare.

### Progetto e licenza

Rielaborazione indipendente e non ufficiale del gioco DOS *Central Intelligence*. I personaggi, i luoghi di lavoro e le relazioni causali del modello sono simulati. Le prove misurano il comportamento delle regole di gioco. Non permettono di prevedere l'esito di crisi reali.

Il lavoro originale di Redux è distribuito con [GNU GPL versione 3 soltanto](LICENSE), SPDX `GPL-3.0-only`. Per il materiale preesistente valgono i rispettivi termini, compresi quelli di [SDL](dipendenze/SDL3/COPYRIGHT) e [DejaVu](dipendenze/DEJAVU-COPYRIGHT). I file originali del CD, i rapporti privati e la traduzione del manuale storico restano fuori dal repository.

[Simulazione e prove](tests/sim_tests.cpp) · [Grafica](docs/GRAFICA.md) · [Audio](docs/AUDIO.md) · [Aggiornare le guide](manuali/edizione/AGGIORNAMENTO.md)

---

## English

[Day one](#day-one) · [Installation](#installation) · [Controls](#controls) · [Sandbox](#sandbox) · [Project and licence](#project-and-licence)

**The junta has seized power. The rival needs a mandate to govern.** You direct the political, propaganda and military departments on the island of Sao Madrigal. You have 27 operatives and a limited budget. Oil concessions, relations with local councils and news travelling between settlements shape the campaign.

Your sources can be wrong. As you evaluate a report, residents decide whether to go to work, join a strike, leave home or return. Patrols and rebels travel between 26 settlements. The default population is 1,360 people. Needs, fears and memories of past crises survive changes of government.

### Day one

1. The map opens paused. Read **Briefing** for your mandate. Parliament sits in Santa Helena. The presidential Palace is in Estanchias Goucho.
2. Select **Nueva Laguana**, the rival's headquarters. Open **Local** to check services, supplies and the quality of your intelligence. **People** shows where residents are and what they are doing.
3. Choose an available operative under **Agents**. Open **Orders**, select **Observation** and review the cost, risk and duration before confirming. Advance one day with **+1**. Check **Log** on the expected completion date.
4. Choose how to secure a mandate. Seek local pacts, pursue an election victory or witness the junta collapse in a crisis. To win, sustain civilian rule for ten consecutive days with at least three pacts, 45 trust, 35 services and 35 legitimacy. Play can continue after the outcome.

**Reading the map.** On the base map **P** marks the Palace and **Q** marks the rival's headquarters. Press **M** to cycle through Support, Tension and Services. A downward triangle means low, a square means medium and an upward triangle means high. Check the legend for each layer’s ranges. The campaign shows local estimates. The sandbox shows exact values.

![Tension layer. Carrillos at 40% has a downward triangle and Nueva Laguana at 41% has a square. From 61% the triangle points up.](docs/TENSIONE-EN.png)

[Plain text guide](manuali/edizione/en.txt) · [Settlement views](docs/VEDUTE.png) · [Rules and balance, in Italian](docs/DESIGN.md)

### Installation

**From source on Debian 13 x86-64.** Install the packages below. The build uses system SDL3 headers and libraries. Only the public source build needs `python3-pil` and `fonts-dejavu-core` to generate the bitmap fonts. The installed game runs without Python.

```sh
sudo apt install git build-essential cmake ninja-build libsdl3-dev python3-pil fonts-dejavu-core
git clone https://github.com/Indr1d-C0ld/Central-Intelligence-Redux.git
cd Central-Intelligence-Redux
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel 4
ctest --test-dir build --output-on-failure
./build/cintel --lang en
```

Extended testing also requires `python3` and `pkg-config`. The [test script](tests/qa_verifica.sh) runs in `qa/` and replaces previous results. The [technical reference, in Italian](docs/AVVIO.md) covers local installation, headless testing, screenshots and code structure.

**From an existing local Linux package.** Extract the whole directory, enter the folder containing the executable and run `./cintel --lang en`. Keep `arte/` and the bundled `libSDL3.so.0` if present. A build linked against system SDL3 needs `libsdl3-0`. The game runs offline.

### Controls

| Keys | Action |
|---|---|
| Left and right arrows, click | Select another settlement, including unlabelled hamlets |
| Space, 1, 2, 3, Enter | Pause or resume, set one of three speeds, advance one day |
| D, M, T, I | Briefing, map layer, trends, local status |
| A, P, O | Agents, people, orders |
| R, C | Dispatch log, export `cronologia.csv` |
| N, B | New game, compare sandbox policies |
| F, F5, F9 | Files, save to the active slot, load |
| L, S, F11 | Language, sound effects, fullscreen |
| F1, Esc | Help, return to the map or open files |

**Keyboard and accessibility.** Tab and Shift+Tab cycle through controls. Enter activates the selection. Panels pause the clock. Dispatches remain readable with sound off. IT/EN or L translates past reports and saves your language preference. The default language is Italian.

**Saving.** Select one of three slots in Files. F5 overwrites the active slot. Save before quitting or starting a new game. Files shows the data directory. Override it with `--data DIR`. The campaign and classic sandbox use SAO_3 to preserve the scenario, pending orders and random state. With personal ties enabled, SAO_4 also stores contacts, trust and past reports. The game reads SAO_2, SAO_3 and SAO_4. Older builds cannot open SAO_4. DOS saves are incompatible.

### Sandbox

Select **New → Sandbox laboratory** to observe the island with exact local data and no deadline. Press **B** to compare four policies over the next 7, 30 or 90 days. Each copy inherits pending orders. Your original game stays at its starting point.

**Personal ties.** Click this option in New Game or use Tab and Enter. Classic mode is the default. With ties enabled, each resident and unit has two persistent contacts, a neighbour and a co-worker. Their imperfect reports and the trust placed in each source can shape opinions and decisions to return home after displacement. The map shows the active model. **Defaults** and **Campaign** turn ties off. Esc discards changes.

There are five scenarios. `sao.cfg` starts the campaign. `crisi.cfg` and `legami.cfg` differ only in personal ties. `controllo.cfg` and `ospedale.cfg` isolate the effect of services in Carrillos. Run `./build/cintel --scenario scenari/legami.cfg` to explore personal ties. In custom files, `contacts=1` requires `sandbox=1`.

**Trace a report.** Start `legami.cfg` and let 60 days pass without issuing orders. On day 61, select Los Verado, press **P** to open **People** and choose **Fabio Cruz → Ties**. His neighbour and co-worker, both in Santa Helena, report yesterday's impressions today. They estimate support for the civilian movement at 35% and 36%. The signal shaping Fabio's opinion rises by 8 points. His chance of returning home, if local conditions allow, falls by 10 percentage points.

![Fabio Cruz in Los Verado sees reports from Miguel Lemos and Julia Sosa along with his trust in each source.](docs/LEGAMI-EN.png)

Select a source's name to follow their ties, even in another district. **Profile** shows their details. **Back**, Esc or a right-click returns you to the previous person and page. Three days after receipt a report expires. It remains visible and stops contributing to the opinion signal.

![Thirty-day crisis simulation showing the final displaced population, peak, first peak day and person-days for each policy.](docs/CONFRONTO-EN.png)

**How much does the duration of a crisis matter?** Reproduce this 90-day experiment from the source directory.

```sh
./build/cintel --lang en --scenario scenari/crisi.cfg --seed 1994 --days 90 --compare 1 --csv crisis.csv
```

| Policy | Displaced on day 91 | Peak | First peak day | Person-days |
|---|---:|---:|---:|---:|
| Observation | 482 | 496 | 66 | 32,680 |
| Relief | 478 | 493 | 80 | 28,083 |
| Opposition | 517 | 522 | 88 | 33,716 |
| Pressure | 486 | 499 | 88 | 32,209 |

Observation and relief finish just four displaced people apart. Over the whole experiment the relief branch records **4,597 fewer person-days**. A person displaced for three days contributes three person-days. Counting starts the day after the initial state, here from day 2 through day 91 inclusive.

To compare models, repeat the command with `scenari/legami.cfg` and a different CSV filename. Use `--compare 20` for four outcomes per seed over twenty consecutive seeds starting at 1994. For one policy's daily history, replace `--compare 1` with `--policy relief`. The same seed gives branches a common schedule of external events. Decisions can change the sequence of mission outcomes.

**Editing a scenario.** Copy [controllo.cfg](scenari/controllo.cfg) to `prova.cfg` in the project root and change only `district.1.services=75` to `district.1.services=15`. Run `./build/cintel --scenario prova.cfg --place 1` and inspect Carrillos. [ospedale.cfg](scenari/ospedale.cfg) already contains that change. The [model specification, in Italian](docs/SIMULAZIONE.md) lists identifiers, ranges and limits.

**How much does difficulty matter?** Across 64 seeds, the automated opposition player wins 20 campaigns on hard, 50 on medium and 62 on easy. On seed 26007 it wins on medium and loses on easy. [Replay all 384 campaigns](docs/DESIGN.md#ripetere-le-384-campagne) and compare each run against the same starting conditions without orders. These results measure the performance of one automated policy. How difficult the game feels to human players remains an open question.

### Project and licence

An independent, unofficial reimagining of the DOS game *Central Intelligence*. The people, workplaces and causal relationships are simulated. Experiments measure the behaviour of game rules. They cannot predict real political crises.

Original Redux work is distributed under [GNU GPL version 3 only](LICENSE), SPDX `GPL-3.0-only`. Pre-existing materials retain their own terms, including [SDL](dipendenze/SDL3/COPYRIGHT) and [DejaVu](dipendenze/DEJAVU-COPYRIGHT). The original CD files, private reports and translated historical manual are excluded from this repository.

[Simulation tests](tests/sim_tests.cpp) · [Graphics](docs/GRAFICA.md) · [Audio](docs/AUDIO.md) · [Updating the guides](manuali/edizione/AGGIORNAMENTO.md)
