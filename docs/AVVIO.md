# Central Intelligence Redux · Avvio e riferimento tecnico

Edizione nativa sperimentale dello studio Melchior per Debian x86-64. Dirigi tre reparti, segui la vita dei distretti e osserva cosa accade dopo un passaggio di governo. La campagna si apre in pausa. Il laboratorio consente di confrontare le conseguenze di diverse decisioni nella stessa situazione.

**Avvio del pacchetto** — Entra nella cartella estratta ed esegui `./cintel`. Per l'inglese usa `./cintel --lang en` oppure il pulsante IT/EN. Conserva accanto al programma la cartella `arte/` e la libreria `libSDL3.so.0` se inclusa. Puoi lanciare il binario anche da un'altra directory. Se il pacchetto è compilato con SDL3 di sistema, occorre la libreria di sistema `libsdl3-0`. Gli argomenti relativi, ad esempio un file di scenario, si riferiscono alla directory di lavoro.

**English** — Run `./cintel --lang en` in the extracted folder. The game starts paused. Open **Briefing** for the campaign objective or **New** for the sandbox. Press **F1** for controls. Press **L** to switch languages and save your preference. See the [54-page player’s guide](../manuali/edizione/Sao-Madrigal-EN.pdf) and the [relief shifts study](ASSISTENZA.md).

## Prima missione

1. Apri **Dossier** per conoscere l'obiettivo politico. Con **Prosegui** torni alla carta.
2. Scegli un centro e leggi **Stato**. La voce Fonti indica l’affidabilità delle stime locali. Un confronto con il livello **Servizi** aiuta a individuare i centri in difficoltà.
3. Scegli un reparto o uno dei 27 operativi in **Agenti**. In **Assegna missione** seleziona **Osservazione**. Controlla destinazione, costo, durata e rischio, poi conferma.
4. Avanza con **+1**. I dispacci locali portano al centro interessato. Il registro conserva anche gli eventi meno recenti.
5. Le conseguenze di un cambio di governo continuano dopo l'esito. In **Nuova** puoi scegliere fra campagna e laboratorio. Salva prima di iniziare una nuova partita.

## Comandi

| Tasto | Azione |
|---|---|
| Frecce sinistra e destra | Seleziona un altro centro. Anche i villaggi senza etichetta sono selezionabili sulla carta |
| Spazio, 1, 2, 3 | Pausa o ripresa, poi tre velocità di circa 2,1 s, 850 ms e 240 ms per giorno |
| Invio | Avanza di un giorno sulla carta oppure attiva il comando evidenziato da Tab |
| D, M, T, I | Dossier, livello cartografico, andamento nazionale, stato locale |
| A, P, O | Agenti, persone, ordini |
| R, C | Registro dei dispacci, esportazione di `cronologia.csv` |
| N, B | Nuova partita. Nel laboratorio B commuta Bollettino durante la configurazione e apre il confronto sulla carta |
| F, F5, F9 | Archivio, salva, carica. F5 sostituisce la posizione attiva delle tre disponibili |
| L, S, F11 | Lingua, effetti sonori, schermo intero |
| F1, Esc, tasto destro | Guida. Esc e tasto destro tornano alla carta o aprono l'archivio |
| Tab, Maiusc+Tab | Scorri i comandi in avanti o indietro |

I pannelli mettono in pausa la simulazione. Salva prima di chiudere il programma. Non è previsto il salvataggio automatico. Il pulsante della lingua e il tasto L agiscono anche sui dispacci storici e sugli esiti. La preferenza è scritta in `lingua.txt`. Il parametro `--lang` agisce sulla singola esecuzione. Italiano predefinito.

Il percorso di salvataggio, indicato in Archivio, proviene da `SDL_GetPrefPath("Melchior", "Cintel")`, di solito `~/.local/share/Melchior/Cintel/`. Si può specificare `--data DIR`. Le partite `partita1.sav`, `partita2.sav` e `partita3.sav` contengono il mondo, le decisioni pendenti e la configurazione dello scenario. Campagna e laboratorio classico salvano in SAO_3. Il laboratorio con legami personali e Nuclei Off usa SAO_5, anche a registro vuoto. Memorizza i due contatti di ciascuna persona, la fiducia, i resoconti con data di ricezione, gli effetti locali e i percorsi individuali. Osserva e Influenza salvano in SAO_6, che conserva anche il gruppo di ciascuna persona e il segnale dei conviventi. Presidi usa SAO_7. Provenienza usa SAO_8, anche con Presidi e Nuclei. Mutuo aiuto usa SAO_9. Turni salva in SAO_10. Ospitalità usa SAO_11 anche con Turni attivi. Carico usa SAO_12 e conserva il carico e l’esito di ogni nucleo. Puoi riaprire SAO_2 e SAO_3 nel modello classico, SAO_4 e SAO_5 con i legami, SAO_6 con i nuclei, SAO_7 con i Presidi, SAO_8 con Provenienza, SAO_9 con Mutuo aiuto, SAO_10 con Turni, SAO_11 con Ospitalità, SAO_12 con Carico, SAO_13 con Rinvio e SAO_14 con Bollettino. La versione 0.11.0 legge fino a SAO_13. La versione 0.10.0 legge fino a SAO_12. La versione 0.9.0 legge fino a SAO_11. La versione 0.8.0 legge fino a SAO_10. La versione 0.6.0 legge fino a SAO_9. La versione 0.5.0 legge fino a SAO_8. La versione 0.4.0 legge fino a SAO_7. La versione 0.3.0 legge fino a SAO_6. La versione 0.2.0 legge SAO_4. Per conservare la compatibilità con quella versione usa una posizione diversa quando salvi in SAO_5, SAO_6, SAO_7, SAO_8, SAO_9, SAO_10, SAO_11, SAO_12, SAO_13 o SAO_14. Il caricamento conserva la lingua attiva e non richiede il file di scenario originario. La selezione corrente dell'interfaccia torna al Parlamento dopo il caricamento.

Effetti sonori PCM originali. Il tasto S o il pulsante in Archivio scrive `audio.txt`. Il volume si imposta all'avvio, ad esempio `CINTEL_VOLUME=35 ./cintel`. L'intervallo è 0–100 e il valore normale è 70. Zero disattiva l'audio per la sessione. In assenza di periferica la simulazione resta giocabile.

## Leggere la carta anche senza colore

In **Carta**, i rombi indicano i centri abitati. Due lettere distinguono il Palazzo di Estanchias Goucho (**P**) e il quartier generale del rivale a Nueva Laguana (**Q**). Premi **M** per cambiare livello o scegli un pulsante in alto a destra sulla carta. I 26 simboli dei livelli tematici mantengono lo stesso significato anche nei villaggi. Le soglie sono inclusive.

| Livello | Triangolo verso il basso | Quadrato | Triangolo verso l'alto |
|---|---|---|---|
| Consenso al movimento civile | 0–39%, rosso | 40–54%, grigio | 55–100%, azzurro |
| Tensione | 0–40%, verde | 41–60%, oro | 61–100%, rosso |
| Servizi | 0–39%, rosso | 40–59%, oro | 60–100%, verde |

La legenda riporta gli intervalli del livello attivo e distingue **stime locali** in campagna e **dati esatti** nel laboratorio. Per leggere la percentuale di un villaggio senza targhetta, selezionalo con le frecce o portaci sopra il puntatore. Un triangolo rivolto in alto è un segnale di pericolo nel livello Tensione e un indice di buona copertura nel livello Servizi.

## Fonti in campagna

Avvia `./cintel --lang it --scenario scenari/sao.cfg --seed 1994 --place 6`. A Nueva Laguana premi **I** e scegli **Fonti** con il mouse o con **Tab** e **Invio**. **L** cambia lingua mantenendo aperta la scheda. **Stato locale** o **Esc** riporta alla stessa località, senza far trascorrere tempo.

La [scheda](FONTI-IT.png) riporta le stime di opposizione, tensione, servizi, scorte, danni e voci. Sulla scala 0–100 la tacca indica la stima e il tratteggio mostra la fascia, estremi inclusi. Al giorno 1 la tensione stimata è 41%, fra il 40 e il 42%. La qualità 92 e la stima delle voci servono a delimitare l’incertezza del rapporto. La fascia non assegna probabilità ai valori. Nel laboratorio le misure sono esatte e il pulsante è assente. Vedi [pagina 53](../manuali/edizione/Sao-Madrigal-IT.pdf#page=53).

**English** · Start `./cintel --lang en --scenario scenari/sao.cfg --seed 1994 --place 6`. In Nueva Laguana press **I** and select **Intel** with the mouse or with **Tab** and **Enter**. **L** switches language in place. **Local status** or **Esc** returns to the same settlement without advancing time.

The [panel](FONTI-EN.png) shows estimates for opposition, tension, services, supplies, damage and rumours. On the 0–100 scale the marker shows the estimate and hatching shows the range, including both endpoints. On day one tension is estimated at 41%, between 40 and 42%. Intel quality of 92 and estimated rumours help set the bounds. The range assigns no probabilities to individual values. The sandbox shows exact figures and omits the button. See [page 53](../manuali/edizione/Sao-Madrigal-EN.pdf#page=53).

## Scegliere la variante del laboratorio

Apri **Nuova → Laboratorio sandbox** e usa **Legami personali** con un clic oppure Tab e Invio. Alla prima apertura i legami sono disattivati. La scelta vale soltanto per la partita che avvii con **Inizia partita**. Esc o la chiusura del pannello lasciano intatto il mondo corrente. Se apri Nuova durante una partita, il pannello riprende la configurazione attiva. **Valori iniziali** ripristina i parametri e spegne i legami. Selezionare **Campagna** li disattiva e ripristina il controllo della scadenza.

La testata della carta indica **LAB / CLASSICO**, **BOLLETTINO**, **LAB / LEGAMI**, **Nuclei Osserva** o **Nuclei Influenza**. Il Dossier e il pannello di confronto mostrano anche il nome del modello. Nel modello a legami personali ogni residente e unità ha due fonti stabili, un vicino e un collega. Resoconti del giorno precedente possono modificare la percezione del consenso. Per chi è sfollato, contatti nel centro di origine possono modificare anche la probabilità di rientro. L'effetto può avere segni diversi.

### Bollettino del laboratorio

In **Nuova → Laboratorio sandbox** premi **B** prima di iniziare. Quando la variante è attiva puoi spegnerla con lo stesso tasto o con il pulsante **B Bollettino Sì**. La scelta vale dalla conferma con **Inizia partita**. **Valori iniziali** e **Campagna** la disattivano. Sulla carta del laboratorio **B** continua ad aprire il confronto delle politiche.

Nello scenario usa `bulletin=1` insieme a `sandbox=1`. Il valore predefinito è 0. La variante funziona anche senza legami e si può combinare con Rinvio e Carico. Quando è attiva, **F5** salva in SAO_14 data, qualità delle fonti e sei stime per ciascuno dei 26 centri. **F9** le ripristina. I bollettini escono ai giorni 1, 4, 7 e poi ogni tre giorni. Gli ordini non anticipano l’uscita.

Per ripetere la [figura di pagina 54](../manuali/edizione/Sao-Madrigal-IT.pdf#page=54) avvia `./cintel --lang it --scenario scenari/bollettino.cfg --seed 1994 --place 6`. Avanza due giorni senza ordini. A Nueva Laguana premi **I** e apri [Bollettino](BOLLETTINO-IT.png) con il mouse o **Tab** e **Invio**. **L** cambia lingua. **Stato locale** o **Esc** torna al centro. La lettura non fa avanzare il calendario.

Al giorno 3 le stime risalgono al giorno 1, con qualità 92. I servizi erano al 35%, le fonti stimavano 37% e oggi il valore esatto è 40%. Il grafico mostra lo scarto di +3 punti rispetto alla stima, che combina la crescita effettiva di 5 punti e la sovrastima iniziale di 2 punti. Al giorno 4 il nuovo bollettino sostituisce il precedente.

**English** · In **New → Sandbox laboratory**, press **B** before starting. The same key or **B Bulletin On** disables the option. **Start game** applies the selection. **Defaults** and **Campaign** clear it. On the sandbox map **B** still opens the policy comparison. Set `bulletin=1` with `sandbox=1` in a scenario. The option defaults to 0 and works independently of personal ties, Review and Load. **F5** saves the issue date, intel quality and six estimates for each of the 26 settlements in SAO_14. **F9** restores them.

For the [page 54 example](../manuali/edizione/Sao-Madrigal-EN.pdf#page=54), run `./cintel --lang en --scenario scenari/bollettino.cfg --seed 1994 --place 6`. Advance two days without orders. In Nueva Laguana press **I** and select [Bulletin](BOLLETTINO-EN.png) with the mouse or **Tab** and **Enter**. **L** switches language. **Local status** or **Esc** returns to the settlement without advancing time.

On day 3 the estimates are two days old, with intel quality 92 at issue. Services stood at 35% on day 1. Sources estimated 37%. Today’s exact figure is 40%. The displayed gap of +3 points combines a 5-point increase with the original 2-point overestimate. Each issue replaces the last on days 4, 7 and every three days thereafter, regardless of orders.

### Prevedere un passaggio di governo

In laboratorio, dalla carta premi **D** e scegli **Governo** con il mouse o **Tab** e **Invio**. Il comando è disponibile fino al giorno 999.999. All’apertura, il gioco esegue il giorno successivo su una copia con le missioni in scadenza. **L** traduce i dati già calcolati. **Esc** o **Dossier** riportano alla scheda precedente. **F5** salva la partita attiva, **F9** la riapre sulla carta. Per ricalcolare la previsione dopo un ordine, torna su **D → Governo**.

La colonna sinistra mostra chi governa e la legittimità alla decisione di domani. Quella destra indica la situazione alla chiusura. I patti sono quelli già contati prima di un’eventuale adesione spontanea del giorno. La fiducia può invece rifletterla subito. Se si verificano più condizioni, il Palazzo ha precedenza sul voto e il voto sulla crisi.

- **Palazzo.** Con la giunta al potere deve riuscire la missione. Alla risoluzione servono almeno sei patti, il 50% di consenso civile e fiducia 55. La missione precede la verifica politica di fine giornata.
- **Voto anticipato.** Nei giorni multipli di 30 richiede consenso a chi governa sotto il 45%, almeno otto patti e fiducia di almeno 60.
- **Crisi.** La legittimità sotto 33 o il consenso di chi governa sotto il 36% alimentano il contatore. In assenza di entrambi gli indizi il contatore torna a zero. Il passaggio richiede almeno otto giorni consecutivi e attesa esaurita. Con un governo civile queste condizioni bastano. Con la giunta servono anche almeno il 57% di consenso civile oppure almeno tre patti e fiducia 45 o più.

Per il caso a [pagina 37](../manuali/edizione/Sao-Madrigal-IT.pdf#page=37) avvia `./cintel --scenario scenari/turni.cfg --seed 1994 --place 0` e avanza di 42 giorni senza assegnare ordini. La previsione del giorno 44 indica una crisi con un patto e fiducia 36. La legittimità passa da 28 alla decisione a 58 alla chiusura.

**English** · In the sandbox open **D → Government** to forecast the next day on a copy with current orders. **L** changes language, **Esc** returns to the briefing. For the [page 37 example](../manuali/edizione/Sao-Madrigal-EN.pdf#page=37), start `./cintel --lang en --scenario scenari/turni.cfg --seed 1994 --place 0` and advance 42 days without orders. On day 44 the junta loses power after eight days of crisis. The panel distinguishes legitimacy at decision time (28) from the end of the day (58).

### Prevedere la prossima seduta

Nel laboratorio scegli **D → Governo → Consigli** con il mouse oppure con **Tab** e **Invio**. **Governo** guarda a domani. **Consigli** mostra il primo giorno multiplo di dieci successivo a oggi. La previsione include le missioni in corso sulla copia e lascia ferma la partita. **L** traduce la scheda. **Esc** o **Governo** ripristinano la previsione di domani.

Per [pagina 49](../manuali/edizione/Sao-Madrigal-IT.pdf#page=49) avvia `./cintel --scenario scenari/turni.cfg --seed 1994 --place 0` e avanza di 38 giorni senza ordini. Al giorno 40 Matto Hanmos soddisfa tutti i requisiti per aderire. Il centro non ha un patto, il consenso civile è almeno al 62%, i servizi superano 28 e la tensione è sotto 72. Avanza al giorno 40 e riapri **Consigli**. Alla seduta del 50 a Santa Helena mancano due requisiti. Leggi i due **No** accanto a consenso e tensione.

I guadagni e le perdite per missioni contano i cambi netti di stato dei singoli distretti durante la fase missioni di ogni giorno. Le revoche locali coprono lo stesso intervallo. Il governo usa il conteggio dei patti precedente alla seduta. La scheda mostra la fiducia subito prima e subito dopo l’eventuale adesione. Altri eventi possono ancora cambiarla.

**English** · In the sandbox choose **D → Government → Councils** with the mouse or **Tab** and **Enter**. Government forecasts tomorrow. Councils shows the next day divisible by ten. The copy keeps pending missions. **L** switches language and **Esc** or **Government** restores tomorrow’s forecast.

For [page 49](../manuali/edizione/Sao-Madrigal-EN.pdf#page=49), run `./cintel --lang en --scenario scenari/turni.cfg --seed 1994 --place 0` and advance 38 days without orders. At the day 40 meeting Matto Hanmos meets every condition. It has no pact, civil support is at least 62%, services exceed 28 and tension is below 72. Advance to day 40 and reopen **Councils**. At the day 50 meeting in Santa Helena, both civil support and tension fail their tests.

Mission gains and losses count net changes in each district during each day’s mission phase. Local revocations cover the same period. The government uses the pact count from before the meeting. Trust is shown immediately before and after the council’s choice. Later events can still change it.

### Riesaminare un patto in crisi

Attiva **Nuova → Laboratorio sandbox → Rinvio** oppure aggiungi `review=1` al file di scenario con `sandbox=1`. L’opzione è disattivata per impostazione iniziale, funziona anche senza legami e si combina con gli altri modelli. **Campagna** e **Valori iniziali** la azzerano. Solo Rinvio usa SAO_13 per registrare i giorni che mancano a ogni riesame.

Scegli **D → Governo → Consigli → Rinvio**. Leggi i patti in esame per data di scadenza, cinque per pagina. Usa le frecce sinistra e destra per scorrere. **L** traduce e **Esc** o **Consigli** torna alla previsione. I primi tre conteggi della previsione riguardano tutta l’isola da domani al giorno della seduta compreso. Il quarto conta i patti ancora in esame alla chiusura di quel giorno.

Per [pagina 50](../manuali/edizione/Sao-Madrigal-IT.pdf#page=50), esegui `./cintel --scenario scenari/rinvio.cfg --seed 2001 --place 0` e avanza di 62 giorni senza ordini. A Sierra Compos il patto resta valido al giorno 63. Alla terza chiusura successiva basta tensione sopra 82 o consenso sotto il 24% per revocarlo. Al giorno 66 la tensione è 89. Una missione può sciogliere il patto anche prima del riesame. Nella stessa partita, a Nueva Laguana il rinvio del giorno 87 termina con una conferma al giorno 90.

**English** · Enable **New → Sandbox laboratory → Review** or set `review=1` with `sandbox=1`. Review is off by default, works with or without personal ties and uses SAO_13 to retain deadlines. Campaign and Defaults switch it off. Open **D → Government → Councils → Review**. Use Left and Right for groups of five, **L** to switch languages and **Esc** or **Councils** to return. The first three forecast counts cover the island from tomorrow through the meeting. The fourth counts pacts still under review at the end of that day.

For [page 50](../manuali/edizione/Sao-Madrigal-EN.pdf#page=50), run `./cintel --lang en --scenario scenari/rinvio.cfg --seed 2001 --place 0` and advance 62 days without orders. The Sierra Compos pact remains in force on day 63. On the third subsequent evening tension above 82 or support below 24% triggers revocation. Tension reaches 89 on day 66. A mission can end a pact before review. In the same game the Nueva Laguana review begins on day 87 and the council upholds the pact on day 90.

### Confrontare la durata dei patti

Avvia `./cintel --scenario scenari/rinvio.cfg --seed 2001 --place 0`. Dopo 85 avanzamenti senza ordini, scegli **D → Governo → Consigli → Rinvio → Durata**. Si può usare il mouse oppure **Tab** e **Invio**. **L** traduce la schermata. **Esc** o **Rinvio** torna all’elenco. Se un patto è in esame, il comando lascia posto a un avviso. Occorre chiudere tutti i riesami perché una revoca immediata non potrebbe più partire dalle stesse condizioni.

Il confronto esamina le dieci sere successive, o quelle che restano prima della fine del calendario. Oggi è escluso. Ogni patto attivo conta una giornata per sera, anche durante l’attesa. Le revoche locali escludono le perdite per missione. **Differenza** sottrae i valori della revoca immediata da quelli di Rinvio. Leggi separatamente i totali dell’intero periodo e lo stato dell’ultima sera.

Nel caso di [pagina 51](../manuali/edizione/Sao-Madrigal-IT.pdf#page=51), dal giorno 87 al 96 Rinvio aggiunge dieci giornate di patto, di cui tre in attesa. Alla fine resta un patto in più e la fiducia passa da 21 a 25. Ripeti il confronto al giorno 62, dopo 61 avanzamenti. Dal 63 al 72 le giornate passano da 10 a 13. Le tre in più sono tutte in attesa e alla fine entrambe le copie hanno un patto e fiducia 25.

**English** · Start `./cintel --lang en --scenario scenari/rinvio.cfg --seed 2001 --place 0`. Advance 85 days without orders, then open **D → Government → Councils → Review → Duration** with the mouse or **Tab** and **Enter**. Press **L** to switch languages and **Esc** or **Review** to return. An open review would prevent the two rules from starting on equal terms. The button becomes available when all pending reviews end.

Both copies keep current orders for the next ten evenings or until the calendar ends. Today is excluded. Each active pact counts once per evening, including those under review. Local revocations exclude mission losses. **Difference** subtracts immediate revocation from review. Check the final evening separately from the totals.

On [page 51](../manuali/edizione/Sao-Madrigal-EN.pdf#page=51), days 87–96 give ten extra pact-days with review, including three under review. One more pact remains and trust rises from 21 to 25. Try day 62 after advancing 61 days. From day 63 to 72, pact-days rise from 10 to 13. All three extra days are spent waiting. Both copies end with one pact and 25 trust.

### Durata in 32 coppie

Per verificare [pagina 52](../manuali/edizione/Sao-Madrigal-IT.pdf#page=52) segui lo [studio](DURATA.md). Per ogni seme da 40001 a 40032 avvia due partite, una con `turni.cfg` e una con `rinvio.cfg`. Cambia soltanto `review=1`. Avanza dal giorno 1 al 121 senza ordini. La scheda **D → Governo → Consigli → Rinvio → Durata** confronta al massimo dieci sere. Durante un riesame resta bloccata. Per misurare tutte le 120 sere usa le due partite continue.

Il [conteggio](../tests/sim_durata.cpp) e il [controllo indipendente](../tests/qa_durata.cpp) ricevono ciascuno una cartella di uscita distinta. Entrambi producono `durata.csv` con 64 righe e `isola.csv` con 7.680 righe, escluse le intestazioni. Controlla che i file corrispondenti siano identici. Per ciascun ramo sottrai le giornate in attesa dalle giornate di patto. Per ogni seme sottrai il valore di Turni da quello di Rinvio. Gli scarti sono 32, uno per coppia di partite.

Per vedere lo scarto maggiore avvia `./cintel --scenario scenari/rinvio.cfg --seed 40029 --place 15` e avanza di 76 giorni senza ordini. Apri **Durata** al giorno 77. Dal 78 all’87 leggi 20 giornate di patto con revoca immediata e 30 con Rinvio, di cui tre in attesa. Avanza di un giorno e apri **Rinvio**. Il consiglio di Compos Reynosa riesamina il patto al giorno 81 e lo conferma. Sulle 120 sere l’aumento è di 44 giornate, di cui 41 fuori attesa.

Fuori attesa si contano 2.701 giornate con Turni e 2.802 con Rinvio. Gli aumenti sono cinque e le parità 27. I due scarti centrali sono zero. La media è +3,15625 giornate, la mediana zero. Nessuna direzione soddisfa il criterio di almeno 16 variazioni dello stesso segno e una mediana di almeno 10 giornate in quella direzione. La soglia è un obiettivo di gioco. Il mancato raggiungimento non dimostra che le due regole siano equivalenti.

**English** · For [Duration in 32 pairs, page 52](../manuali/edizione/Sao-Madrigal-EN.pdf#page=52), follow the [study](DURATA.md). Start one game with `turni.cfg` and another with `rinvio.cfg` for each seed from 40001 to 40032. Only `review=1` differs. Advance from day 1 to 121 without orders. **D → Government → Councils → Review → Duration** compares at most ten evenings and is unavailable during an open review. Use two uninterrupted runs to measure all 120 evenings.

Give the [counter](../tests/sim_durata.cpp) and the [independent check](../tests/qa_durata.cpp) separate output directories. Both write `durata.csv` with 64 rows and `isola.csv` with 7,680 rows, excluding headers. Check that corresponding files match. Deduct waiting days from pact-days in each run. Subtract the Shifts result from the Review result for each seed. This yields 32 differences, one per pair of games.

To see the largest difference, run `./cintel --lang en --scenario scenari/rinvio.cfg --seed 40029 --place 15` and advance 76 days without orders. Open **Duration** on day 77. From day 78 through day 87 there are 20 pact-days with immediate revocation and 30 with Review, including three under review. Advance one day and open **Review**. The Compos Reynosa council upholds the pact on day 81. Across all 120 evenings the increase is 44 pact-days, of which 41 fall outside review.

Pact-days outside review total 2,701 with Shifts and 2,802 with Review. There are five increases and 27 ties. The two central differences are both zero. The mean is +3.15625 days and the median is zero. Neither direction meets the design target of 16 changes of the same sign and a median of at least 10 days in that direction. Missing this target does not establish equivalence.

### Consultare i passaggi di governo

Nel laboratorio premi **D → Passaggi**. La scheda rimane disponibile anche al giorno 1.000.000. Si apre sul passaggio più recente. Usa **Precedente** o la freccia sinistra per risalire nel tempo, **Successivo** o la freccia destra per tornare verso il presente. **L** traduce la schermata conservando la selezione. **Esc** o **Dossier** riportano alla scheda di partenza. **F5** salva e **F9** riapre la partita sulla carta.

Il **Totale** comprende tutti i passaggi della partita. **Consultabili** conta solo quelli verificabili in due giornate consecutive registrate, con un incremento di uno nel totale e l’alternanza fra giunta e governo civile. La cronologia conserva al massimo 7.300 giorni. Al superamento del limite rimuove i 365 più vecchi. Una data mancante o ripetuta può impedire il confronto.

Le quattro righe riportano la chiusura del giorno precedente al cambio, del giorno stesso e delle date a 7 e 30 giorni di distanza. Un **+** con un numero accanto al governo conta ulteriori passaggi dalla data scelta, anche se al potere è tornata la stessa parte. **Giorno futuro** significa che la partita non ha raggiunto la data. **Dato assente** indica che manca una registrazione univoca per una data già trascorsa. La scheda legge la cronologia senza simulare giorni aggiuntivi.

Per il caso a [pagina 38](../manuali/edizione/Sao-Madrigal-IT.pdf#page=38), avvia `./cintel --scenario scenari/turni.cfg --seed 1994 --place 0` e avanza di 81 giorni senza ordini. Al giorno 82 il passaggio del giorno 75 mostra la settimana successiva, mentre il giorno 105 è ancora futuro. Scegli **Precedente** per leggere le chiusure dei giorni 43, 44, 51 e 74. La legittimità di 29 alla sera del 43, di 28 alla decisione del 44 e di 58 alla sera del 44 corrisponde a tre momenti diversi. Il valore della decisione si legge nella previsione **Governo** al giorno 43.

**English** · In the sandbox choose **D → Handovers**. **Older** or Left goes back in time, **Newer** or Right returns towards the present. The panel reads saved end-of-day records. **Future day** marks a date the game has yet to reach. **Missing record** marks a past date without a unique entry. The number after a plus sign indicates subsequent handovers. For [page 38](../manuali/edizione/Sao-Madrigal-EN.pdf#page=38), advance 81 days without orders in `turni.cfg` with seed 1994. Select **Older** to move from the day 75 handover to the one on day 44.

### Confrontare le risposte locali

Nel laboratorio scegli un distretto sulla carta e premi **D → Risposta**. Puoi usare la scheda prima di qualsiasi passaggio e fino al giorno 999.999. **Centro più teso** seleziona il massimo della tensione odierna. In caso di parità prevale il primo centro per indice. **L** traduce i dati. **Esc** o **Dossier** tornano alla scheda di partenza.

Tre copie della partita mantengono gli impegni attuali. La prima prosegue senza nuovi ordini. La seconda aggiunge Mediazione con lo specialista politico. La terza aggiunge Soccorsi con lo specialista militare. L’orizzonte comprende le sette chiusure successive a oggi, fino al giorno 1.000.000. Il rischio di fallimento e la durata restano quelli della missione ordinaria. Al termine della finestra una missione può essere ancora in corso. Se un ordine è indisponibile la scheda ne mostra il motivo.

La tensione è la somma dei punteggi giornalieri del distretto. Servizi e sfollati sono i valori locali alla fine del periodo. La fiducia finale e il numero di cambi di governo nella finestra riguardano l’intera isola. Il confronto parte sempre dal presente.

**Prepara mediazione** e **Prepara soccorsi** aprono Ordini con agente, azione e centro preselezionati. Una modifica può cambiare l’esito previsto. **Esc** torna alla carta senza impartire ordini. **Conferma ordine** impegna i crediti e lo specialista.

Per il caso a [pagina 39](../manuali/edizione/Sao-Madrigal-IT.pdf#page=39) avvia `./cintel --scenario scenari/turni.cfg --seed 1994 --place 0` e avanza di 43 giorni senza ordini. Al giorno 44 San Valpraiso è il centro più teso. Le due missioni costano 7 e 9 crediti e durano due giorni con un rischio rispettivamente del 35% e del 33%.

**English** · In the sandbox choose **D → Response**. **Highest tension** selects the district with the highest current tension, choosing the lowest index in a tie. The forecast covers up to seven days starting tomorrow. Tension adds up daily district scores. Services, displaced people and island trust are final values. Changes counts handovers during the period. Select **Prepare mediation** or **Prepare relief** and review the order. Press **Esc** to cancel or **Confirm order** to send. See [page 39](../manuali/edizione/Sao-Madrigal-EN.pdf#page=39).

### Mediazione dopo il cambio di governo

Per replicare il caso di [pagina 40](../manuali/edizione/Sao-Madrigal-IT.pdf#page=40) avvia `./cintel --scenario scenari/turni.cfg --seed 37003`. Lascia passare 31 giorni senza ordini. Al giorno 32 scegli **D → Risposta → Centro più teso**. A Nueva Laguana leggi 583 punti-giorno senza ordini e 594 con Mediazione. Per confrontare anche l’ultima sera salva al giorno 32 e prova separatamente le due scelte fino al 39. La tensione finale è 78 senza ordini e 77 con Mediazione.

Lo [studio completo](MEDIAZIONE.md) considera i semi da 37001 a 37032. Per ogni partita si cerca il primo cambio entro il giorno 121 e si sommano le sette chiusure successive nello stesso distretto. Il [programma delle previsioni](../tests/sim_mediazione.cpp) e la [verifica sulle partite](../tests/qa_mediazione.cpp) producono file `risposta.csv` identici, con intestazione e 96 righe. Mediazione meno nessun ordine dà 23 cali, tre parità e sei aumenti. La mediana di −58,5 punti-giorno soddisfa la soglia di −35. I 23 cali non raggiungono i 24 richiesti.

**English** · To replay [page 40](../manuali/edizione/Sao-Madrigal-EN.pdf#page=40), run `./cintel --lang en --scenario scenari/turni.cfg --seed 37003`. Advance 31 days without orders. On day 32 select **D → Response → Highest tension**. In Nueva Laguana mediation raises the weekly sum from 583 to 594 but lowers the score on day 39 from 78 to 77. Save on day 32 to try each choice separately.

The [full study](MEDIAZIONE.md) covers seeds 37001–37032. The [forecast program](../tests/sim_mediazione.cpp) and [independent check](../tests/qa_mediazione.cpp) agree on all 96 rows of `risposta.csv`. The median difference of −58.5 point-days clears the threshold of −35. With 23 decreases, three ties and six increases, the count falls one short of the required 24.

### Movimenti degli sfollati

Nel laboratorio scegli un distretto sulla carta e premi **D → Risposta → Movimenti**. Per controllare il distretto con la tensione più alta usa **Centro più teso** prima di aprire Movimenti. **Risposta** o **Esc** riapre lo stesso confronto. La scheda condivide la previsione, gli ordini in corso e l’orizzonte di Risposta. Se un ramo è indisponibile vedi trattini e puoi tornare al confronto per leggerne la ragione.

Parti dagli sfollati presenti oggi. Aggiungi i nuovi episodi nel centro e i trasferimenti in entrata di persone già sfollate altrove. Sottrai i rientri e i trasferimenti in uscita di chi resta sfollato. Ottieni il numero di sfollati presenti nel centro all’ultima chiusura. **Persone distinte** conta una sola volta chi è stato sfollato qui in almeno una chiusura, compresa quella iniziale. I passaggi intermedi fra due chiusure restano invisibili.

Per [l’esempio di pagina 41](../manuali/edizione/Sao-Madrigal-IT.pdf#page=41) avvia `./cintel --scenario scenari/turni.cfg --seed 37030`. Avanza 38 giorni senza ordini. Al giorno 39 scegli **D → Risposta → Centro più teso → Movimenti**. A Morelos partono tutti da 8 sfollati. Senza nuovi ordini il totale finale è 8. Con Mediazione o Soccorsi i 16 nuovi episodi portano il totale a 24, senza rientri o trasferimenti. Questi conteggi riguardano il distretto.

**English** · For [the example on page 41](../manuali/edizione/Sao-Madrigal-EN.pdf#page=41) run `./cintel --lang en --scenario scenari/turni.cfg --seed 37030` and advance 38 days without orders. On day 39 choose **D → Response → Highest tension → Movements**. In Morelos the count stays at 8 without new orders. Mediation or Relief adds 16 new episodes, bringing the district total to 24 by day 46. Choose **Response** or **Esc** to return to the same comparison and check why any plan marked with dashes is unavailable.

Start with displaced people in the district today. Add new episodes and transfers in. Subtract returns and transfers out. A transfer continues an existing episode. **Distinct people** counts each person displaced here at any daily close once, including today. Moves between two daily observations are invisible.

### Ospitalità

In **Nuova → Laboratorio sandbox** attiva **Legami personali**, scegli **Nuclei** in Osserva o Influenza e abilita **Ospitalità**. Nel file di scenario `hosting=1` richiede `sandbox=1`, `contacts=1` e `households=1` oppure `households=2`. Se disattivi nuclei o legami, oppure scegli la campagna, Ospitalità si spegne.

Avvia `./cintel --scenario scenari/ospitalita.cfg --seed 1994` e avanza di 30 giorni senza ordini. **D → Ospitalità** apre il centro scelto sulla carta. Con **Più ospiti** selezioni Santa Helena, che ospita 15 persone sulle 219 dell’isola. A riposo ci sono due persone nel distretto e 162 nell’isola. Usa sinistra e destra per scorrere i centri con coppie attive e su e giù per cambiare pagina. **Esc** torna al Dossier. **L** traduce la scheda, **F5** salva e **F9** ricarica sulla carta.

Il bisogno cambia di +2 per chi offre il posto e di −2 per chi lo accetta, prima del Mutuo aiuto. Dopo un soggiorno di massimo tre giorni entrambi riposano per due giorni. Vedi [pagina 42](../manuali/edizione/Sao-Madrigal-IT.pdf#page=42) per i requisiti e le priorità.

**English** · In the sandbox enable Personal ties, set Households to Observe or Influence and enable Hosting. Run `./cintel --lang en --scenario scenari/ospitalita.cfg --seed 1994`. Advance 30 days without orders. **D → Hosting → Most guests** selects Santa Helena. Use Left and Right for active districts, Up and Down for pages and Esc to return to the Briefing. Hosting saves in SAO_11 even with Shifts enabled. [Page 42](../manuali/edizione/Sao-Madrigal-EN.pdf#page=42) explains the daily cost, eligibility and two days of rest.

### Soccorsi agli sfollati

Avvia `./cintel --scenario scenari/ospitalita.cfg --seed 1994 --place 0` e avanza di 30 giorni senza ordini. Premi **D → Ospitalità → Più ospiti → Soccorsi**. La destinazione è il centro del registro, anche se sulla carta è selezionato un altro distretto. **Ospitalità** o **Esc** torna al centro e alla pagina consultati.

Il confronto di [pagina 43](../manuali/edizione/Sao-Madrigal-IT.pdf#page=43) segue le stesse 16 persone sfollate a Santa Helena al giorno 31. Comprende chi non ha un ospitante. Dal giorno 32 al 38 ogni alternativa conta 112 giornate-persona. Con un invio il bisogno medio passa da 83,0 a 68,5, le giornate con bisogno oltre 68 da 112 a 64 e quelle da ospite da 1 a 44. Nessuno rientra. **Rientri** conta ciascuna persona una sola volta. Se riparte, può risultare anche fra gli sfollati finali.

Le missioni in corso proseguono e la previsione si ferma al giorno 1.000.000. Senza sfollati non si può preparare un ordine da questa scheda. Se lo specialista è impegnato, i trattini indicano che l’alternativa è indisponibile. Qui l’invio dura quattro giorni e il rischio di insuccesso è del 35%. **Prepara soccorsi** apre Ordini. **Esc** annulla. **Conferma ordine** impegna l’agente e addebita 9 crediti anche se la missione fallisce.

**English** · Start `./cintel --lang en --scenario scenari/ospitalita.cfg --seed 1994 --place 0` and advance 30 days without orders. Choose **D → Hosting → Most guests → Relief**. The forecast follows everyone displaced in the selected district today, including people without hosts, even if they later move or return home. In [the example on page 43](../manuali/edizione/Sao-Madrigal-EN.pdf#page=43), 16 people over seven days give 112 person-days per plan. Relief cuts days with need above 68 from 112 to 64 and raises hosted days from 1 to 44. Nobody returns.

**Hosting** or **Esc** restores the same district and page. With no displaced people there is no order to prepare here. Dashes mark an unavailable mission. Pending orders continue. **Prepare relief** opens Orders for the district in the register. Press **Esc** to cancel. **Confirm order** commits the specialist and 9 credits even if the mission fails.

### Soccorsi in 32 partite

Per ripetere il caso di Carrillos a [pagina 44](../manuali/edizione/Sao-Madrigal-IT.pdf#page=44), esegui `./cintel --scenario scenari/ospitalita.cfg --seed 38019` e avanza di 30 giorni senza ordini. Al giorno 31 premi **D → Ospitalità → Più ospiti → Soccorsi**. A Carrillos ci sono 16 ospiti e 18 sfollati. Da domani fino al giorno 38 il confronto segue tutti e 18 per 126 giornate-persona. Con un invio le giornate oltre 68 passano da 123 a 54, ma i rientri scendono da tre a zero.

Lo [studio completo](OSPITI.md) confronta i semi 38001–38032. Il [programma delle previsioni](../tests/sim_ospiti.cpp) e la [verifica sulle persone](../tests/qa_ospiti.cpp) concordano su 64 alternative. Ogni seme pesa allo stesso modo. Usa le somme esatte di `soccorsi.csv` e dividi lo scarto fra soccorsi e nessun ordine per le giornate-persona dello stesso gruppo. I dati di `isola.csv` riguardano il controllo nazionale senza ordini.

La mediana di −13,706349 punti supera la riduzione richiesta di due punti, ma i cali sono 22 su 32 anziché almeno 24. Le dieci parità corrispondono ai dieci insuccessi osservati alla scadenza delle missioni. In entrambe le alternative Ospitalità è attiva. Si misura l’effetto dell’ordine nel gioco.

**English** · To replay Carrillos on [page 44](../manuali/edizione/Sao-Madrigal-EN.pdf#page=44), run `./cintel --lang en --scenario scenari/ospitalita.cfg --seed 38019`. Advance 30 days without orders. On day 31 choose **D → Hosting → Most guests → Relief**. There are 16 guests and 18 displaced people. Over the next 126 person-days, a relief order cuts days above 68 from 123 to 54 while the number of people returning home falls from three to zero.

The [full study](OSPITI.md) covers seeds 38001–38032. The [forecast program](../tests/sim_ospiti.cpp) and [independent check](../tests/qa_ospiti.cpp) agree on all 64 alternatives. Use exact need totals in `soccorsi.csv` and give each seed equal weight. The separate `isola.csv` checks island totals without orders. The median difference was −13.706349 points. The count of 22 decreases fell two short of the required 24. All ten ties matched failed missions. Hosting was enabled in both alternatives, so the comparison concerns the relief order in the game.

### Rientri e nuovi sfollamenti

Avvia `./cintel --scenario scenari/ospitalita.cfg --seed 38007`. Avanza 30 giorni senza ordini e premi **D → Ospitalità → Più ospiti → Soccorsi → Rientri**. A Los Verado, Miguel Guerra (ID 434) è il primo dei 17 sfollati. La prima riga mostra oggi. Seguono fino a sette chiusure, entro il giorno 1.000.000. L’asterisco segnala un ospite. Il bisogno sopra 68 è in oro. Quando i soccorsi sono indisponibili puoi comunque seguire il percorso senza ordine.

Sinistra e destra scorrono il gruppo iniziale. **Su** o **Cerca rientro** cerca la prossima persona che passa da sfollata a non sfollata. **Giù** o **Cerca sfollamento** cerca chi riparte. La ricerca considera le due alternative e ricomincia dal primo nome dopo l’ultimo. Se trova soltanto la persona selezionata, la scheda lo segnala. **Esc** o **Soccorsi** torna allo stesso confronto senza impegnare l’agente.

A [pagina 45](../manuali/edizione/Sao-Madrigal-IT.pdf#page=45) Miguel torna a Ometepe al giorno 34. Al giorno 36 è sfollato di nuovo, a Santa Helena senza un nuovo ordine o a Estanchias Goucho con i soccorsi. Cambiare centro restando sfollati conta come trasferimento. La previsione distingue gli eventi osservabili tra chiusure. Non dimostra che l’ordine abbia causato il cambio di destinazione.

**English** · Run `./cintel --lang en --scenario scenari/ospitalita.cfg --seed 38007`. Advance 30 days without orders. Choose **D → Hosting → Most guests → Relief → Returns**. Left and Right cycle through the original group. **Up** or **Find return** finds the next person who ceases to be displaced. **Down** or **Find displacement** finds someone displaced again in either forecast. **Esc** or **Relief** reopens the same comparison. If relief is unavailable, you can still inspect the forecast without an order.

The table shows today and up to seven daily closes through day 1,000,000. An asterisk marks a guest. Gold highlights need above 68. On [page 45](../manuali/edizione/Sao-Madrigal-EN.pdf#page=45) Miguel Guerra returns home on day 34 and is displaced again on day 36. A change of district while still displaced counts as a transfer. Differences between forecasts do not establish cause.

### Carico del nucleo

In **Nuova → Laboratorio sandbox** attiva **Legami personali**, imposta **Nuclei** su Osserva o Influenza e scegli **Ospitalità → Carico**. Disattivare Ospitalità, Nuclei o Legami personali azzera la scelta, come tornare alla campagna o premere **Valori iniziali**. Il file di scenario richiede `hosting=1` per usare `host_load=1`. I salvataggi con Carico attivo usano SAO_12.

Per ripetere [pagina 46](../manuali/edizione/Sao-Madrigal-IT.pdf#page=46) avvia `./cintel --scenario scenari/carico.cfg --seed 1994 --place 0` e avanza 30 giorni senza ordini. Seleziona **D → Ospitalità → Carico → Più blocchi**. A Iguala 12 nuclei su 15 hanno un’offerta bloccata. Due ospitano e uno non ha membri idonei. A parità di blocchi il gioco sceglie il centro di indice minore. Sinistra e destra cambiano centro, Su e Giù pagina. **Esc** o **Ospitalità** riapre il registro di partenza allo stesso centro e pagina.

Il capofila identifica il nucleo nel centro di domicilio. Può ospitare anche un altro membro idoneo. Da 4 punti il carico di ieri blocca le nuove offerte di oggi. I rinnovi restano possibili. Un nucleo idoneo può restare senza ospite se la domanda è già soddisfatta. Il giorno 1 la valutazione è ancora da fare.

La barra mostra il carico per domani su una scala da 0 a 10. Ogni giorno con ospite aggiunge 2 punti, senza ospite si recupera 1 punto. Il riposo personale è separato. A pagina 2 il nucleo 134 scende da 4 a 3 dopo il blocco odierno. Le soglie sono ipotesi di gioco. Per confrontarle usa `ospitalita.cfg` con lo stesso seme e gli stessi ordini.

**English** · Enable **Personal ties**, **Households**, **Hosting** and **Load** in the sandbox. The option `host_load=1` requires `hosting=1`. Load uses SAO_12 saves. Run `./cintel --lang en --scenario scenari/carico.cfg --seed 1994 --place 0` and advance 30 days without orders. **D → Hosting → Load → Most blocked** selects Iguala on [page 46](../manuali/edizione/Sao-Madrigal-EN.pdf#page=46). Left and Right change district, Up and Down change page. **Esc** returns to the original district and page.

The household lead identifies the group by home district. Any eligible member can host. Yesterday’s load of 4 or more blocks new offers today. Eligible stays can continue. A household may have no guest if all requests have been met. The bar shows tomorrow’s load, from 0 to 10. Each day hosting adds 2, each day without a guest removes 1. Personal rest is separate. These thresholds are game assumptions. Compare `ospitalita.cfg` with the same seed and orders.

### Sostegno ai nuclei

Avvia `./cintel --scenario scenari/carico.cfg --seed 1994 --place 0` e avanza di 30 giorni senza ordini. Seleziona **D → Ospitalità → Carico → Più blocchi → Sostegno**. A Iguala, [pagina 47](../manuali/edizione/Sao-Madrigal-IT.pdf#page=47), confronti gli impegni in corso con gli stessi impegni più un ordine di soccorsi. La scheda è disponibile anche quando non ci sono sfollati.

**Oggi** resta fuori dai totali. Le altre colonne sommano fino a sette chiusure future, entro il giorno 1.000.000. **Destra** parte dalla prima sera, **Sinistra** dall’ultima. Continua con le frecce o con i pulsanti **Sera** per scorrerle. **Su**, **Giù** e **Totali** tornano alla somma. **Esc** o **Carico** riapre il registro allo stesso centro e pagina.

Le prime cinque righe riguardano i nuclei domiciliati nel centro. Quindici nuclei per sette sere danno 105 giornate-nucleo. A ogni chiusura si sommano carico e nuclei ospitanti, bloccati o idonei rimasti liberi. Le ultime tre righe seguono gli sfollati presenti ogni sera, inclusi i nuovi arrivi. Il bisogno somma i punti di tutti gli sfollati presenti, anche quelli con un posto. Il confronto da **Ospitalità → Soccorsi** segue invece il gruppo iniziale ovunque si sposti.

A Iguala le giornate di blocco salgono da 43 a 56. Su 120 giornate di sfollamento quelle senza ospitante scendono da 80 a 78. Il giorno 36 con i soccorsi resta un posto libero, ma nessuno dei 15 sfollati senza ospitante può occuparlo. Per dieci è in corso il riposo personale, per cinque il bisogno è sotto 45.

**Prepara soccorsi** apre Ordini con lo specialista militare e il centro del confronto. In questo esempio la durata è di tre giorni, il rischio di insuccesso del 27%. **Esc** annulla e torna alla stessa sera. **Conferma ordine** impegna l’agente e addebita 9 crediti. Se l’invio è indisponibile la scheda indica il motivo e mostra solo i dati della previsione senza nuovi ordini.

**English** · Start `./cintel --lang en --scenario scenari/carico.cfg --seed 1994 --place 0`. Advance 30 days without orders. **D → Hosting → Load → Most blocked → Support** selects Iguala on [page 47](../manuali/edizione/Sao-Madrigal-EN.pdf#page=47). Both plans keep current commitments. One adds a relief order. The panel works even if no displaced people are present.

**Today** is separate from totals for the next seven evenings or fewer at the calendar limit. Household counts use home districts. Each evening the last three rows count displaced people present, those without hosts and total need among all displaced people present. Arrivals and departures change the group. In Iguala blocked household-days rise from 43 to 56 while displaced person-days without a host fall from 80 to 78.

From **Totals**, **Right** selects the first evening and **Left** the last. **Up** or **Down** restores totals. **Prepare relief** opens Orders. In this example the mission takes three days with a 27% risk of failure. **Confirm order** commits the specialist and 9 credits. **Esc** cancels preparation and restores the selected evening. Press **Esc** again to return to the same district and page in Load. If relief is unavailable, the panel explains why and shows only the forecast without a new order.

### Sostegno in 32 partite

Per verificare [pagina 48](../manuali/edizione/Sao-Madrigal-IT.pdf#page=48), avvia `./cintel --scenario scenari/carico.cfg --seed 39029`. Avanza 30 giorni senza ordini. Seleziona **D → Ospitalità → Carico → Più blocchi → Sostegno** e lascia **Totali**. A Carrillos, dal giorno 32 al 38, i soccorsi portano le giornate di sfollamento da 69 a 117. Quelle con un ospitante salgono da 43 a 51, quelle senza da 26 a 66. Le presenze cambiano ogni sera. Una giornata senza ospitante può dipendere dal riposo o dal bisogno basso e non equivale a una richiesta respinta.

Lo [studio](SOSTEGNO.md) confronta i semi 39001–39032 e mantiene il centro scelto al giorno 31. Il [programma delle previsioni](../tests/sim_sostegno.cpp) e la [verifica indipendente](../tests/qa_sostegno.cpp) producono ciascuno `sostegno.csv` e `isola.csv` in cartelle separate. Il primo file contiene le somme locali per seme e alternativa, il secondo i dati nazionali senza ordini ai giorni 31 e 38. Questi ultimi non bastano a ricostruire gli esiti locali.

Per ogni seme sottrai le giornate senza ospitante del riferimento da quelle con l’ordine. Le 32 differenze comprendono 17 cali, 10 parità e 5 aumenti. La mediana è −1 giornata, la media −9,09375. Nessuna direzione soddisfa il criterio di almeno 24 differenze dello stesso segno e mediana di almeno 7 giornate nella stessa direzione. La soglia è una scelta del gruppo di sviluppo. Carico resta attivo nelle due copie.

**English** · To replay [page 48](../manuali/edizione/Sao-Madrigal-EN.pdf#page=48), start `./cintel --lang en --scenario scenari/carico.cfg --seed 39029`. Advance 30 days without orders. Choose **D → Hosting → Load → Most blocked → Support** and keep **Totals** selected. In Carrillos, displaced person-days rise from 69 to 117, days with a host from 43 to 51 and days without from 26 to 66. The population changes each evening. Days without a host do not count refused requests.

The [study](SOSTEGNO.md) compares seeds 39001–39032 in the district chosen on day 31. Run the [forecast](../tests/sim_sostegno.cpp) and [independent check](../tests/qa_sostegno.cpp) in separate directories. Each generates `sostegno.csv` for local totals and `isola.csv` for national checks on days 31 and 38 without orders. Load stays active in both plans.

Subtract the no-order count of person-days without a host from the count with relief for each seed. The 32 differences show 17 decreases, 10 ties and 5 increases. The median is −1 day and the mean is −9.09375. Neither direction met the design target of 24 changes in the same direction and a median of at least seven days in that direction.

### Seguire i turni di assistenza

Scegli **Nuova → Laboratorio sandbox → Legami personali → Turni**. In un file di scenario, `shifts=1` richiede `sandbox=1` e `contacts=1`. I turni sono disattivati all’avvio e quando disattivi i legami, torni alla campagna o ripristini i valori iniziali. Puoi combinarli con le altre varianti.

Per osservare il primo turno, avvia `./cintel --scenario scenari/turni.cfg --seed 1994 --place 18` e avanza senza ordini di 36 giorni. A Marsala apri **I → Lavoro locale → Turni**. Al giorno 37 il medico Juan Lira presta servizio a Marsala al posto del lavoro ordinario a Los Melinos. I due centri hanno rispettivamente 2 e 6 attivi nella salute dopo lo spostamento. Confronta lo scenario `provenienza.cfg` allo stesso giorno.

La scheda apre il turno del centro scelto, se presente, oppure il primo dell’isola in ordine di indice della persona. Con più turni apri gli altri con le frecce o **<** e **>**. Se nessuno è in turno appare un riepilogo vuoto. **L** traduce la schermata. **Esc** e **Lavoro locale** tornano alla tabella del centro consultato.

Il turno dura un giorno. Seguono due giorni senza turni, durante i quali rimangono possibili le normali attività. SAO_10 conserva la sede di lavoro cedente per la giornata corrente, il giorno dell’ultimo turno e il totale individuale. Nel profilo civile **Giornata** segnala anche un eventuale turno previsto per domani.

### Confrontare i soccorsi alle due sedi di un turno

Da **Turni** scegli **Confronto soccorsi** con il mouse o **Tab** e **Invio**. Il pulsante compare solo se c’è un turno nella giornata e resta tempo nel calendario. **L** traduce i risultati già calcolati. **Esc** o **Turni** riaprono lo stesso turno. Per visitare un altro turno, torna prima all’elenco.

La previsione copre i sette giorni successivi a oggi e si ferma al giorno 1.000.000. Le tre copie conservano gli ordini e i crediti già impegnati. La prima prosegue senza nuovi ordini. Nelle altre lo specialista militare prova un singolo ordine di Soccorsi nella sede di lavoro cedente o a destinazione. Ogni riga compare in entrambe le tabelle perché riporta lo stesso piano da due punti di vista. Il costo in crediti si conta una volta sola. Per un ordine non disponibile compare il preventivo senza risultati. Il confronto lascia la partita in pausa, con ordini e fondi invariati.

**Servizi finali** indica il livello alla fine dell’ultimo giorno simulato. **Giorni <45** conta le chiusure con servizi inferiori a 45. Soltanto in quelle chiusure si sommano le persone presenti. **Sfollati** e **Altri** contano giornate-persona. Una persona presente per due giorni pesa due volte. Gli altri presenti comprendono anche le unità. La soglia di questa scheda è 45, quella della Continuità dei servizi è 40.

Per il turno di Juan Lira al giorno 37 in `turni.cfg`, seme 1994, i tre piani producono nell’ordine servizi finali di 53, 63 e 54 a Los Melinos e 46, 47 e 53 a Marsala. A Marsala si contano sempre due giorni sotto soglia, ma le presenze cambiano.

### Verificare i turni in 32 coppie di partite

La [guida di 54 pagine](../manuali/edizione/Sao-Madrigal-IT.pdf#page=36) e lo [studio completo](ASSISTENZA.md) distinguono il confronto dei soccorsi dalla verifica di Turni. In gioco, al giorno 37 dell’esempio precedente, apri **I → Lavoro locale → Turni → Confronto soccorsi**. La previsione dura sette giorni. Lo studio sulla variante copre l’isola intera per 90 giorni, senza ordini.

Per ciascuno dei semi da 36001 a 36032 si confrontano `provenienza.cfg` e `turni.cfg`. Soltanto il secondo scenario abilita i turni. Il [primo programma](../tests/sim_assistenza.cpp) usa le sintesi del modello e il [controllo indipendente](../tests/qa_assistenza.cpp) riconta le persone. Verifica che i due file `assistenza.csv` abbiano la stessa intestazione e le stesse 64 righe, due per seme. Nella colonna `giornate_sfollati` si sommano le presenze da fine giorno 2 a fine giorno 91. Le colonne `sfollati90` e `sfollati91` riportano le sole presenze nei rispettivi giorni.

**English** · On [page 36](../manuali/edizione/Sao-Madrigal-EN.pdf#page=36) see how Shifts compares with Origins over 90 days without orders. To inspect Juan’s seven-day forecast instead, use **I → Local work → Shifts → Compare relief** on day 37 in Marsala. The [full study](ASSISTENZA.md) explains how to run the [model summary count](../tests/sim_assistenza.cpp) and the [independent person-by-person count](../tests/qa_assistenza.cpp). Both CSV files should contain a header and 64 matching rows. The total in `giornate_sfollati` adds daily counts from day 2 through day 91. Columns `sfollati90` and `sfollati91` each refer to a single day.

### Controllare uno scambio di mutuo aiuto

Scegli **Nuova → Laboratorio sandbox → Legami personali → Mutuo aiuto**. Il selettore appare soltanto con i legami attivi. Disattivare i legami, passare alla campagna o ripristinare i valori iniziali annulla la scelta. In uno scenario personalizzato `mutual=1` richiede `sandbox=1` e `contacts=1`. Il valore predefinito è 0.

Avvia `./cintel --scenario scenari/mutuo.cfg --seed 1994` e avanza di un giorno senza ordini. Al giorno 2 scegli Los Verado e premi **P**. Nella prima riga della prima pagina seleziona Mar Marin e apri **Mutuo aiuto** con il mouse o con Tab e Invio. **Profilo** ed **Esc** tornano alla stessa persona. **F5** salva la partita, **L** cambia lingua e **F9** riapre la partita sulla carta. SAO_9 conserva l’ultimo scambio e i conteggi cumulativi. Il primo giorno la tabella mostra trattini perché non si è ancora conclusa una giornata di scambi.

**Giornata** prevede l’attività prima dello spostamento. **Mutuo aiuto** mostra il giorno appena concluso, dopo gli spostamenti e l’aggiornamento dei bisogni. Per Mar il bisogno passa da 78 a 71 prima dello scambio, poi scende a 67 grazie al collega Luis Luiz. Per Luis sale da 50 a 54. Pedro Cruz, il vicino, è in un altro distretto.

Ogni civile con bisogno oltre 68 può ricevere aiuto da uno dei propri due contatti civili se presente nello stesso distretto e con bisogno fino a 60. Conta la posizione effettiva anche per chi è in rifugio. Le richieste con bisogno maggiore hanno precedenza. A parità di bisogno la simulazione usa uno spareggio riproducibile. Ogni partecipante può intervenire una sola volta nella giornata. Il costo di 4 punti a carico del donatore compensa il beneficio per il ricevente. La tabella dei contatti distingue il ruolo escluso, la distanza, il bisogno sopra 60 e l’aiuto già dato ad altri.

### Confrontare le richieste di aiuto per distretto

Dal giorno 2 nel laboratorio, apri **I → Lavoro locale**. I presenti sono contati nel distretto effettivo dopo gli spostamenti. Gli attivi escludono gli sfollati, chi è a casa e chi sciopera. I contributi di alimentazione e salute sono limitati rispettivamente a +5 per le scorte e +4 per i servizi. Ogni attivo dell’informazione sottrae due punti alle voci fino a −10. Il prodotto fra ribelli e pattuglie attivi entra nella tensione fino a +8. Altri fattori determinano la variazione finale.

Usa **<** e **>** o le frecce per visitare i 26 centri. Seleziona un nome con il mouse o **Tab** e **Invio** per aprire il profilo e leggere la **Giornata** di un civile o la **Previsione** di un’unità. Con **Esc** torna al profilo, poi alla tabella e infine allo Stato locale di partenza. **L** traduce la schermata.

Con **Mutuo aiuto** attivo, seleziona un distretto sulla carta e premi **I → Richieste**. Usa i pulsanti **<** e **>** o le frecce sinistra e destra per consultare i 26 distretti. **Stato locale**, **Esc** o il tasto destro tornano al distretto di partenza. **L** traduce i dati già calcolati. **F5** salva la partita e **F9** la riapre sulla carta.

Il giorno 1 i trattini indicano che manca un consuntivo. Dal giorno 2 il conteggio comprende i civili presenti dopo gli spostamenti, inclusi gli sfollati. Ogni civile con bisogno oltre 68 prima dello scambio genera una richiesta. Le richieste scoperte si dividono fra chi non aveva alcun contatto idoneo e chi aveva almeno un donatore idoneo, ma tutti i donatori disponibili erano già impegnati. **Bisogno finale > 68** misura invece il bisogno dopo gli scambi. Anche chi ha ricevuto aiuto può restare sopra la soglia.

Il confronto considera fino a sette chiusure successive, fermandosi al limite di un milione di giorni. Ogni ramo eredita gli ordini in corso. Il primo non aggiunge ordini. Il secondo incarica una sola volta lo specialista militare di inviare Soccorsi al distretto visualizzato. Se manca il denaro o l’agente è occupato, la scheda mostra il costo e i trattini nella seconda riga. I totali sono giorni-persona. Una stessa persona può ricomparire in più giorni. La previsione non modifica la partita e si ricalcola aprendo la scheda o cambiando distretto.

Per replicare il caso avvia `./cintel --scenario scenari/mutuo.cfg --seed 1994 --place 9` e premi Invio una volta senza dare ordini. A Los Verado l’unica richiesta del giorno 2 è soddisfatta. Dal giorno 3 al 9, i due indicatori valgono 10 senza nuovi ordini e zero con un ordine di Soccorsi da 9 crediti. Le cifre descrivono questa partita. Con altri semi o in altri centri l’esito può cambiare.

### Prevedere la giornata di un civile

Nel laboratorio scegli il distretto e premi **P**. Seleziona un civile, poi **Giornata** con un clic o con Tab e Invio. La scheda esegue un giorno su una copia della partita, tenendo conto degli ordini in corso. Il tempo resta fermo nella partita attiva. Le unità e i generali dispongono della scheda **Previsione**. Giornata è assente nella campagna, per i due leader e al limite di un milione di giorni.

Il panorama raffigura il distretto di destinazione. L’attività è indicata separatamente perché casa e lavoro possono trovarsi nello stesso distretto. Bisogno, timore e dati locali sono quelli che il civile trova al momento di decidere, dopo le missioni in scadenza e prima dello spostamento. Il tiro varia da 0 a 99. La scheda mostra la prima condizione che ha deciso l’attività. Una soglia scritta come `tiro < 32` ammette i valori da 0 a 31.

- Per chi è già in rifugio si controllano prima il rientro ordinario e poi quello assistito. Una soglia compare soltanto se esistono i requisiti. La correzione in punti percentuali (pp) comprende i contatti e, se i nuclei sono in modalità Influenza, anche i conviventi.
- Altrimenti la ricerca di un rifugio richiede bisogno e timore per oltre 110 punti complessivi oppure danni locali sopra 55. Occorre anche un tiro inferiore alla parte intera di iniziativa divisa per cinque. Senza una meta idonea il civile cerca viveri sul posto.
- Seguono gli incarichi legati al ruolo, il coprifuoco, lo sciopero, il bisogno di viveri e la routine domestica o lavorativa.

Avvia `./cintel --scenario scenari/provenienza.cfg --seed 1994` e avanza di 60 giorni senza ordini. A Los Verado apri il profilo di Fabio Cruz, seconda riga della prima pagina. Al giorno 61 il tiro previsto di 87 supera la soglia di rientro assistito di 32. Fabio resta in rifugio. Il giorno dopo, senza nuovi ordini, il tiro previsto è 5 e la soglia 30. Il rientro avviene al giorno 63.

**Profilo** ed **Esc** tornano alla stessa persona. **L** traduce la schermata. **F5** salva la partita attiva e **F9** la ricarica sulla carta. La previsione viene ricalcolata ogni volta che riapri Giornata. Se impartisci nuovi ordini può cambiare.

### Prevedere il prossimo spostamento

In ogni laboratorio, premi **P** e apri il profilo di un membro della polizia, di una guarnigione, dei ribelli o di un generale. Scegli **Previsione** con il mouse o con Tab e Invio. Il gioco esegue il giorno successivo su una copia con le missioni in corso. La partita resta in pausa e il personaggio non acquisisce queste informazioni. La funzione è assente nella campagna e al limite di un milione di giorni.

Il primo punteggio è quello di partenza. Ogni centro vicino sostituisce la preferenza corrente solo se la supera di oltre cinque punti. Leggi dall’alto al basso, usando **<** e **>** se ci sono più di sette righe. La riga in oro indica la preferenza finale. Il tiro da 0 a 99 decide lo spostamento.

- Sotto la soglia, l’unità segue la preferenza anche se coincide con la partenza.
- Se raggiunge o supera la soglia e il tiro supera 90, torna alla base.
- Negli altri casi resta sul posto.

**Profilo**, Esc e il tasto destro tornano alla stessa persona conservando la pagina e le visite. **L** traduce la scheda. **F5** salva la partita attiva e **F9** la ricarica tornando alla carta. La previsione non viene salvata. Se assegni nuovi ordini, riapri la scheda per conoscere l’esito aggiornato.

### Coordinare i presidi

In **Nuova → Laboratorio sandbox** scegli **Presidi** con il mouse o Tab e Invio. Il selettore indica **Sì** oppure **No** e rimane indipendente dai legami e dai nuclei. **Campagna** e **Valori iniziali** lo disattivano. La carta, il dossier e il confronto indicano quando è attivo. Nei file di scenario `coordination=1` richiede `sandbox=1`. Ometti la chiave o imposta `coordination=0` per disattivarla.

La scheda **Previsione** mostra altri dettagli per polizia e guarnigioni. Ogni riga descrive un centro, compreso quello di partenza. I conteggi precedono tutti gli spostamenti.

| Colonna | Interpretazione |
|---|---|
| Altri | Altre unità dello stesso ruolo già presenti. Si perdono 4 punti per ciascuna fino a 12 |
| Ritorno | Tornare subito nel distretto lasciato ieri costa altri 8 punti |
| Emergenza | Con tensione almeno 85 o servizi al massimo 25 dopo le missioni, entrambe le penalità si annullano |
| Penalità | Correzione totale applicata al punteggio, da −20 a 0 |
| Netto | Punteggio usato nel confronto progressivo |

Il rientro diretto alla base con tiro alto conserva la regola ordinaria. Il selettore non modifica il tiro. Generali, ribelli e civili mantengono le proprie regole.

Per ripetere l’esempio avvia `./cintel --scenario scenari/presidi.cfg`. Al giorno 1 seleziona Santa Helena e scegli **P → Juan Ferro → Previsione**. Ometepe ottiene 51 punti contro 46 di Santa Helena. La differenza è esattamente cinque e Juan resta a Santa Helena. Con `nuclei.cfg` Ometepe ottiene 55 punti e Juan vi si trasferisce.

### Seguire la continuità dei servizi

In ogni laboratorio, anche senza Presidi, seleziona un distretto sulla carta. Premi **I** e apri **Continuità** con il mouse o con Tab e Invio. Il gioco simula una sola volta i prossimi 30 giorni su una copia con gli ordini pendenti e senza nuovi interventi. In prossimità del giorno 1.000.000 il periodo si accorcia. A quel limite e in campagna il pulsante è assente.

La riga **Oggi** mostra lo stato iniziale, escluso dai conteggi. Leggi nella riga **Giorno +** la distanza dalla data corrente. Ogni colonna registra i valori dopo gli spostamenti di fine giornata. Il grafico usa una scala da 0 a 100 per i servizi. Le cifre sotto ogni barra riportano servizi e numero di unità presenti per ruolo.

- **Sotto 40** conta i giorni con servizi inferiori a 40. Li riconosci dal riquadro attorno al valore.
- **Serie più lunga** indica i giorni consecutivi sotto soglia. Un valore di 40 interrompe la serie.
- **Entrambi assenti** conta i giorni in cui polizia e guarnigioni sono entrambe a zero. Il riquadro verticale comprende i due zeri. La presenza di unità non misura la qualità dei servizi.

Per leggere un singolo giorno in caratteri grandi fai clic sulla colonna o premi **Su** o **Giù**. La prima pressione di una freccia verticale seleziona il giorno +1. Poi **Su** avanza e **Giù** arretra di un giorno, fermandosi agli estremi della proiezione. Puoi anche scegliere la colonna con Tab e Invio. Il triangolo e la cornice segnalano la selezione. Il testo in basso indica la data, la distanza da oggi, il rapporto con la soglia e i ruoli presenti. **Note** o **N** ripristina la legenda.

Passa da un distretto all’altro con **<**, **>** o le frecce orizzontali. La data selezionata rimane la stessa. **Stato locale**, Esc o il tasto destro tornano al distretto iniziale. Il cambio di lingua con **L** conserva i dati. **F5** salva la partita attiva, **F9** la carica e riapre la carta. La proiezione viene ricalcolata alla prossima apertura.

Avvia `./cintel --scenario scenari/presidi.cfg --seed 1994 --place 6`. A Nueva Laguana i servizi valgono 35 al giorno 1. Dal giorno 2 al 31 il valore scende sotto 40 solo al giorno 2 e al giorno 31. La serie massima dura un giorno. Polizia e guarnigioni mancano insieme nei giorni 11, 12 e 24.

### Confrontare i nuclei di conviventi

Con **Legami personali** attivi seleziona **Nuclei** con un clic o con Tab e Invio. Il pulsante passa da **Off** a **Osserva**, poi a **Influenza** e torna a **Off**. Spegnere i legami, scegliere la campagna o premere **Valori iniziali** riporta i nuclei su Off. Esc annulla le modifiche. Carta, Dossier e Confronto riportano la modalità della partita.

I gruppi sintetici comprendono da due a quattro civili con lo stesso distretto di residenza, senza dedurre parentele. **Persone → Legami** distingue la correzione dei contatti dalla riga dei nuclei. Le persone escluse hanno una dicitura dedicata. Il primo giorno non ci sono ancora dati di ieri.

Per chi ieri era sfollato, ogni altro convivente a casa e non sfollato vale +4 punti percentuali. Ogni altro convivente sfollato nello stesso rifugio vale −3. Gli altri casi valgono zero. Il segnale complessivo resta fra −8 e +8. **Osserva** lo registra soltanto. **Influenza** lo somma alla correzione dei contatti sia nel rientro ordinario sia in quello assistito. I requisiti di rientro restano gli stessi. Il giorno del ritorno la scheda conserva il segnale dell’ultima decisione, calcolato prima degli spostamenti di oggi.

### Leggere la scheda Nucleo

Se il laboratorio usa Osserva o Influenza, premi **P**, seleziona un membro e scegli **Nucleo** con il mouse o con Tab e Invio. Il pulsante compare solo per le persone che appartengono a un gruppo. La riga evidenziata identifica il soggetto.

- **Ieri** e **Oggi** indicano la data, il distretto e lo stato di sfollamento di ciascuno. Un civile fuori dal proprio distretto può essere al lavoro. L’indicazione **Sfollato** segnala invece un episodio di fuga. Al giorno 1 manca lo storico e i trattini indicano dati assenti.
- **Contributo** riguarda gli altri membri. Un valore di zero è distinto dal trattino sulla riga del soggetto. La somma può superare il limite. Il segnale riportato accanto è quello conservato dal gioco dopo il limite a ±8 punti percentuali.
- **Profilo**, Esc e il tasto destro ripristinano selezione, pagina e percorso di visita. **L** traduce la schermata. **F5** salva nella posizione attiva senza uscire. **F9** carica la posizione attiva e torna alla carta. Le scelte di navigazione del pannello non vengono salvate.

Per confrontare i due esiti di Fabio Cruz, usa il seme 1994 con `nuclei-controllo.cfg` e `nuclei.cfg`. Lascia passare 60 giorni senza ordini. Nel primo scenario Fabio si trova ancora a Los Verado, prima pagina, seconda riga. Nel secondo è tornato a Santa Helena, seconda pagina, seconda riga. Il segnale vale +4 in entrambi i casi. Con il seme 1999, al giorno 26 Rita Rivera riceve invece −6 da due conviventi che il giorno prima erano nel suo stesso rifugio.

### Separazioni e ricongiungimenti

Apri **B → Separazioni** in un laboratorio con Nuclei attivi. Scegli 7, 30 o 90 giorni con il mouse o con Tab e Invio. **Sfollamenti** riporta alla tabella precedente. Il cambio di vista o lingua conserva i risultati delle stesse quattro copie. Ogni confronto parte dalla data corrente, anche dopo aver ricaricato una partita. Esc chiude il pannello.

Per ogni membro sfollato conta il distretto di rifugio. Per gli altri vale la residenza, anche in caso di pendolarismo. Il nucleo è separato quando i distretti così individuati sono almeno due.

| Colonna | Interpretazione |
|---|---|
| Iniziali, Finali | Nuclei separati alla data di partenza e al termine del periodo |
| Inizi | Passaggi da riuniti a separati, compresi eventuali nuovi episodi dello stesso gruppo |
| A casa, Rifugio | Ricongiungimenti nel distretto di residenza o in uno stesso distretto di rifugio |
| Giorni separati / Giorni-nucleo | Somma delle sere in cui ciascun nucleo è separato, divisa per il numero dei nuclei moltiplicato per i giorni osservati |

Il giorno iniziale è il riferimento. Il conteggio parte dal giorno successivo e comprende l’ultimo. Un gruppo separato prima della finestra non produce un nuovo inizio. Ogni ricongiungimento chiude un episodio. Il saldo finale equivale agli iniziali più gli inizi meno i ricongiungimenti a casa e in rifugio. Una permanenza comune in rifugio può quindi ridurre il numero di nuclei separati senza ridurre il numero degli sfollati.

### Leggere i legami di una persona

Seleziona un centro sulla carta e premi **P**. Scegli un nome e apri **Legami**. Questa scheda compare soltanto nella variante attiva. Le frecce sotto l'elenco cambiano pagina e selezionano la prima persona visibile. Puoi usare il mouse o raggiungere i pulsanti con Tab e confermare con Invio.

- I tetti indicano il vicino e la valigetta il collega. Per ogni fonte trovi il distretto attuale, la fiducia personale su 100 e l'ultima stima del consenso al movimento civile.
- La percezione risale alla sera precedente il giorno di ricezione. Un rapporto ricevuto il giorno 61 resta attivo nei giorni 61, 62 e 63 con peso decrescente. Dal giorno 64 risulta scaduto. Se la fonte non ha ancora riferito nulla, la scheda lascia la stima assente. Uno 0% esplicito è una stima ricevuta.
- Il segnale di opinione può cambiare fino a 8 punti in ciascun senso. La persona lo assimila gradualmente. Per uno sfollato la correzione rientro varia la probabilità giornaliera di tornare a casa fino a 10 punti percentuali in più o in meno, se le condizioni locali o gli aiuti consentono il rientro.

Premi sul nome di una fonte per entrare nella sua scheda anche fuori dal distretto. **Profilo** mostra i dati individuali. **Indietro** nella scheda Legami, Esc o il tasto destro ripercorrono le fonti una alla volta, ripristinando ogni volta persona, centro e pagina. Dalla scheda iniziale Esc torna al profilo. La **X** chiude il pannello e lascia selezionato sulla carta il distretto corrente. Il cambio di lingua con **L** conserva il percorso. Aprire altre finestre o tornare alla carta lo azzera.

### Prevedere il prossimo ascolto

Nel laboratorio con Legami personali apri **Legami → Ascolto** con il mouse o con Tab e Invio. Il gioco simula su una copia la ricezione dei rapporti all’inizio di domani. Il pannello è disponibile anche durante la visita a una fonte, fino al penultimo giorno del calendario.

- **Posizione oggi** indica dove si trova ora la fonte. La data accanto a una stima è quella di ricezione. Per conoscere il luogo d’invio attiva Provenienza all’inizio della partita.
- **Domani** distingue un rapporto nuovo, uno riutilizzato con la data originaria, uno scaduto e l’assenza di notizie. I due ultimi casi danno peso zero.
- **Peso grezzo** si ottiene sottraendo dalla stima della fonte quella del destinatario e moltiplicando la differenza per la fiducia aggiornata e per i giorni di validità residui, da tre a uno. La fiducia esprime un rapporto personale. Non garantisce l’esattezza delle stime.
- Per ricavare il **segnale di opinione** dividi la somma dei due pesi per 700, scarta i decimali verso zero e applica il limite di ±8. **Rientro, contatti** indica in punti percentuali la sola correzione dei contatti. I contributi dei conviventi sono separati.

Con `legami.cfg`, seme 1994 e 60 giorni senza ordini, seleziona Los Verado e apri il profilo di Fabio Cruz. La sua stima personale è 24%. Per il giorno 62 Miguel contribuisce (34 − 24) × 74 × 3 = 2.220 e Julia (36 − 24) × 63 × 2 = 1.512. Il segnale vale +5 e la correzione di rientro −6 punti percentuali.

**Legami**, Esc o il tasto destro tornano alla stessa persona senza perdere le visite precedenti. **L** traduce la schermata. **F5** salva la partita attiva e **F9** la carica tornando alla carta. Alla riapertura il laboratorio calcola di nuovo la previsione.

### Leggere la provenienza dei rapporti

In **Nuova → Laboratorio sandbox** abilita **Legami personali**, poi **Provenienza** con un clic o con Tab e Invio. L’opzione è indipendente da Nuclei e Presidi. Si disattiva quando spegni i legami, scegli Campagna o ripristini i valori iniziali.

Apri **P → Legami → Ascolto → Provenienza**. Per ciascuna fonte trovi l’ultimo rapporto già ricevuto. Il luogo di invio e quello del destinatario si riferiscono all’inizio dell’ascolto, prima degli spostamenti di quella giornata. La scheda indica separatamente le posizioni attuali. Alla scadenza il rapporto perde il suo peso e i distretti registrati restano visibili. Prima della prima ricezione i trattini indicano dati mancanti.

La familiarità cresce di un punto per ogni rapporto ricevuto nello stesso distretto e cala di uno se i due si trovano in distretti diversi. Resta entro ±4 e non cambia quando un rapporto viene riutilizzato. Per il solo segnale di opinione somma alla fiducia il triplo della familiarità, limitando il risultato tra 5 e 95. Questa **fiducia effettiva** sostituisce la fiducia nel calcolo del peso grezzo. La formula del rientro rimane invariata.

**Ascolto**, Esc o il tasto destro tornano alla previsione di domani. **L** traduce la scheda. **F5** salva la partita e **F9** la ricarica tornando alla carta. Con `provenienza.cfg`, seme 1994 e 60 giorni senza ordini, Fabio Cruz si trova a Los Verado. Al giorno 61 le fiducie effettive sono 60 e 51. Per il giorno 62 la previsione indica 61 e 51, con pesi +1.830 e +1.224 e segnale +4.

### Seguire la traccia di un rapporto

In **Provenienza** apri **Traccia**. Seleziona **Vicino** o **Collega** con un clic o con le frecce sinistra e destra. Premi **Esc** per tornare a Provenienza sullo stesso soggetto. **L** cambia lingua. F5 e F9 conservano le consuete funzioni di salvataggio e caricamento.

La fonte percepisce il consenso il giorno precedente la ricezione. La stima può essere riutilizzata per altri due giorni. La scheda distingue il rapporto scaduto dal rapporto assente e segnala l’eventuale peso nullo. Senza ricezione restano visibili solo le posizioni odierne. Numeri uguali sulla carta e nella tabella indicano lo stesso distretto. Le posizioni registrate all’invio e alla ricezione precedono gli spostamenti di quel giorno. La carta non ricostruisce i tragitti né verifica l’accuratezza delle stime.

Per ripetere la prova avvia `./cintel --scenario scenari/provenienza.cfg --seed 1994` e lascia trascorrere due giorni senza ordini. A Carrillos apri **P** e seleziona Ariel Dominguez, pagina 3 riga 9. Segui **Legami → Ascolto → Provenienza → Traccia**. Il vicino Andres Serra ha inviato da Carrillos la stima del 65% percepita il giorno 1. Ariel l’ha ricevuta il giorno 2 a Carrillos e la riutilizza il giorno 3, quando Andres si trova già a Tapajos. Seleziona il collega Jorge Lima per vedere un rapporto nuovo del 51% con tutte le posizioni a Carrillos.

### Consultare i percorsi individuali

Con i legami personali attivi apri **Persone** con **P** e seleziona **Percorsi** nel profilo, con il mouse o con Tab e Invio. Il registro segue gli sfollamenti dei civili. Se selezioni un’unità compare una spiegazione del limite. **Profilo**, Esc e il tasto destro tornano al profilo corrente conservando sia la pagina sia le visite alle fonti. La lingua si può cambiare anche durante la lettura con **L**.

- Il registro conserva al massimo quattro episodi per persona, dal meno recente al più recente. Una dicitura segnala quando episodi precedenti sono stati rimossi. Una nuova partita inizia a raccogliere i dati dal giorno 1.
- Ogni riga indica il centro di partenza effettivo, che può differire da casa, e il rifugio. Il conteggio include la partenza e, per gli episodi aperti, la data odierna. Per gli episodi conclusi esclude il giorno del rientro.
- Se carichi un archivio SAO_4, i dati sono parziali. Il registro continuo parte dalla data di gioco del caricamento. Un episodio in corso conserva il rifugio e la data di partenza dedotta dai giorni già trascorsi fuori casa. L’origine resta ignota e gli episodi già conclusi non si possono ricostruire.

## Scenari e prove sperimentali

I quindici file inclusi permettono di giocare la campagna e confrontare varianti del laboratorio.

| Scenario | Uso |
|---|---|
| `sao.cfg` | Campagna iniziale |
| `crisi.cfg` | Crisi nel laboratorio classico |
| `bollettino.cfg` | Come `crisi.cfg` con `bulletin=1` |
| `legami.cfg` | Stessa crisi, con `contacts=1` |
| `mutuo.cfg` | Come `legami.cfg` con `mutual=1` |
| `turni.cfg` | Come `provenienza.cfg` con `shifts=1` |
| `rinvio.cfg` | Come `turni.cfg` con `review=1` |
| `provenienza.cfg` | Come `legami.cfg` con `provenance=1` |
| `nuclei-controllo.cfg` | Legami e nuclei in Osserva, `households=1` |
| `nuclei.cfg` | Legami e nuclei in Influenza, `households=2` |
| `ospitalita.cfg` | Come `nuclei.cfg` con `hosting=1` |
| `carico.cfg` | Come `ospitalita.cfg` con `host_load=1` |
| `presidi.cfg` | Come `nuclei.cfg` con `coordination=1` |
| `controllo.cfg` | Carrillos con servizi iniziali a 75 |
| `ospedale.cfg` | Carrillos con servizi iniziali a 15 |

La chiave `provenance` accetta 0 oppure 1. Se omessa vale 0. Per attivarla servono `sandbox=1` e `contacts=1`. La chiave `households` vale 0 se omessa. I valori 1 e 2 richiedono `sandbox=1` e `contacts=1`. La chiave `contacts` accetta 0 oppure 1. Se assente, vale 0. Per attivarla, nello stesso file indica `sandbox=1`. Il programma convalida il file prima di applicare `--sandbox`, quindi rifiuta una configurazione incoerente anche con quell'opzione. Indica un solo `--scenario` per esecuzione. Per confrontare due modelli mantieni uguali seme, durata e parametri e usa file di output distinti.

Dal pacchetto usa i comandi qui sotto. Nei sorgenti sostituisci `./cintel` con `./build/cintel`.

```sh
./cintel --scenario scenari/sao.cfg
./cintel --sandbox --seed 1994
./cintel --scenario scenari/legami.cfg
./cintel --lang it --scenario scenari/crisi.cfg --seed 1994 --days 90 --compare 1 --csv classico.csv
./cintel --lang it --scenario scenari/legami.cfg --seed 1994 --days 90 --compare 1 --csv legami.csv
./cintel --scenario scenari/ospedale.cfg --place 1
./cintel --scenario scenari/controllo.cfg --place 1
./cintel --lang it --days 119 --policy opposition --csv campagna.csv
./cintel --lang en --scenario scenari/crisi.cfg --days 90 --compare 20 --csv branches.csv
./cintel --lang it --scenario scenari/nuclei.cfg --days 90 --separations 1 --csv risultato.csv
```

- `--place N` sceglie il centro iniziale da 0 a 25. Il Palazzo è nel centro 24, il Parlamento nello 0, il Consiglio regionale nell'1 e il quartier generale del rivale nel 6.
- `--scenario FILE` legge parametri testuali. I casi ospedale e controllo cambiano soltanto `district.1.services`, da 15 a 75. Il pulsante **Valori iniziali** in Nuova rimuove le variazioni locali. Per gli altri parametri consulta [SIMULAZIONE.md](SIMULAZIONE.md).
- `--days N` avanza di N giorni dal giorno 1, senza grafica. Ammessi 0–3650 avanzamenti. Le politiche automatiche disponibili con `--policy` sono `observe`, `relief`, `opposition` e `pressure`. Senza politica si osserva.
- `--csv FILE` esporta la cronologia della sessione calcolata. Con `--compare N` esporta un esito aggregato per ciascuna delle quattro politiche, per N semi consecutivi a partire dal seme dello scenario o da `--seed`. Da 1 a 10.000 semi. Senza durata il confronto usa 30 giorni. Le prove più estese richiedono tempo.
- `--separations N` esporta quattro righe per seme in `separazioni.csv` o nel file scelto con `--csv`. Accetta da 1 a 10.000 semi consecutivi e da 0 a 3.650 giorni, con 30 giorni predefiniti. A durata zero iniziali e finali coincidono, gli eventi e i giorni-nucleo sono zero e la quota non è definita. Richiede `households=1` o `households=2`. Non si combina con `--compare`, `--policy`, `--place`, `--gallery`, `--snapshot` o `--self-test`. Il CSV ordinario conserva le colonne esistenti.
- In gioco **Confronta politiche** parte da quattro copie del mondo corrente e usa orizzonti di 7, 30 o 90 giorni. Come nel CSV di confronto, il picco degli sfollati, la prima data del massimo e i giorni-persona escludono il giorno iniziale. Il calendario degli eventi esogeni è condiviso. L'ordine delle missioni può differenziare l'estrazione degli esiti.

<a id="replica-notizie"></a>

### Familiarità e opinione / Familiarity and opinion

**Italiano** · Per ripetere lo [studio sulle notizie](NOTIZIE.md), esegui i comandi seguenti dalla radice dei sorgenti su Linux. Servono un compilatore C++20 e `cmp`. Due programmi misurano separatamente gli stessi mondi simulati. Ciascuno confronta [Legami](../scenari/legami.cfg) e [Provenienza](../scenari/provenienza.cfg) per i semi da 34001 a 34032, senza ordini dal giorno 1 al giorno 91. I file di uscita contengono le somme intere prima dell’arrotondamento.

**English** · To repeat the [study of reports](NOTIZIE.md), run these commands from the source root on Linux. You need a C++20 compiler and `cmp`. Two programs measure the same simulated worlds independently. Each compares [Ties](../scenari/legami.cfg) and [Origins](../scenari/provenienza.cfg) for seeds 34001 through 34032, without issuing orders from day 1 to day 91. Both files contain integer totals before rounding.

```sh
mkdir -p build/notizie/design build/notizie/qa
c++ -std=c++20 -O2 -Isim tests/sim_notizie.cpp sim/sim.cpp sim/io.cpp -o build/notizie/sim_notizie
c++ -std=c++20 -O2 -Isim tests/qa_notizie.cpp sim/sim.cpp sim/io.cpp -o build/notizie/qa_notizie
./build/notizie/sim_notizie build/notizie/design
./build/notizie/qa_notizie build/notizie/qa
cmp build/notizie/design/notizie.csv build/notizie/qa/notizie.csv
```

**Italiano** · Ogni CSV contiene l’intestazione e 64 righe, due per seme. Se `cmp` termina in silenzio con codice 0, i file coincidono byte per byte. Per calcolare lo scarto medio in ciascun mondo dividi `scarto_opinione` per `giornate_civili` (117.000). Per ogni seme sottrai la media di Legami da quella di Provenienza. Un valore negativo indica un minore scarto medio nel modello con familiarità.

**English** · Each CSV contains a header and 64 rows, two per seed. When `cmp` exits silently with code 0 the files are byte-for-byte identical. To calculate the mean gap in one world divide `scarto_opinione` by `giornate_civili` (117,000). For each seed subtract the Ties mean from the Origins mean. A negative difference indicates a smaller mean gap in the model with familiarity.

## Compilazione dai sorgenti

Servono un compilatore C++20, CMake 3.20 o superiore e uno strumento di build. Prove effettuate su Debian 13 x86-64 con GCC 14, CMake 4 e Ninja. Nel repository pubblico CMake trova SDL3 tramite `find_package`. Su Debian 13 servono `build-essential`, `ninja-build`, `cmake` e `libsdl3-dev`. Per compilare i sorgenti pubblici aggiungi `python3-pil` e `fonts-dejavu-core`. Con le dipendenze presenti la compilazione funziona offline.

Se manca `arte/tipi.bin`, CMake usa `tools/caratteri.py` per generare solo `build/arte/tipi.bin` dal carattere di sistema DejaVu Sans Bold con Pillow. Il generatore dei caratteri funziona senza NumPy né SciPy. Dopo la compilazione, `cmake --install build --prefix build/pacchetto` include il file generato. La prova `python3 tools/verifica_vedute.py build` usa lo stesso file quando manca quello nei sorgenti. Una copia locale che contiene già `arte/tipi.bin` salta la generazione. Giocare dal pacchetto installato non richiede Python o caratteri di sistema.

Su Linux x86-64 è supportata anche una copia locale facoltativa, provata con SDL 3.2.10, con intestazioni in `dipendenze/SDL3/include/SDL3/` e libreria in `dipendenze/SDL3/lib/libSDL3.so.0`. Per ignorarla e scegliere la versione di sistema aggiungi `-DCINTEL_SYSTEM_SDL=ON` alla configurazione.

```sh
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build -j4
ctest --test-dir build --output-on-failure
cmake --install build --prefix build/pacchetto
./build/cintel
```

La build con libreria locale cerca SDL nella propria directory tramite `$ORIGIN`. Il caricamento dei dati parte da `SDL_GetBasePath()`. Restano necessarie le normali librerie di sistema della distribuzione, incluse quelle grafiche e audio collegate da SDL. Verifica con `ldd ./build/cintel`. Le note di licenza sono in `dipendenze/SDL3/COPYRIGHT` e `dipendenze/DEJAVU-COPYRIGHT`, copiate nella radice del pacchetto. Il gioco usa caratteri bitmap prodotti a partire da DejaVu Sans Bold. Le risorse pronte all'uso non richiedono Python.

## Prove senza schermo e localizzazione

```sh
./build/cintel --data build/prova-it --lang it --gallery build/catture/it
./build/cintel --data build/prova-en --lang en --gallery build/catture/en
./build/cintel --data build/prova-legami --lang it --scenario scenari/legami.cfg --gallery build/catture/legami
./build/cintel --data build/prova-nuclei --lang it --scenario scenari/nuclei.cfg --gallery build/catture/nuclei
./build/cintel --data build/prova-presidi --lang it --scenario scenari/presidi.cfg --gallery build/catture/presidi
./build/cintel --place 24 --snapshot build/palazzo.bmp
./build/cintel --sandbox --days 35 --policy relief --snapshot build/isola.bmp
CINTEL_VOLUME=0 ./build/cintel --data build/prova-muta --self-test
```

Le catture sono BMP indicizzati 960 × 540. La galleria della campagna genera 15 viste, incluse `14-stato.bmp` e `36-fonti.bmp`. Il laboratorio classico di `crisi.cfg` ne genera 14. Lo scenario `bollettino.cfg` aggiunge `37-bollettino.bmp` per un totale di 15. Con `rinvio.cfg` si ottengono 30 immagini. Alle viste di Turni si aggiungono `34-rinvio.bmp` al giorno 63 e `35-durata.bmp` al giorno 86, nella stessa partita separata con seme 2001. La terza posizione SAO_13 conserva il patto sotto esame di Sierra Compos. Con `carico.cfg` si ottengono 24 viste, tra cui `31-carico.bmp` e `32-sostegno.bmp` a Iguala al giorno 31. Le tre posizioni di prova usano SAO_12. Con `ospitalita.cfg` e seme 1994 si ottengono 22 viste. Alle 19 dei nuclei si aggiungono `28-ospitalita.bmp` e `29-soccorsi.bmp` a Santa Helena al giorno 31. Per `30-rientri.bmp` si usa una partita separata con il seme 38007 a Los Verado al giorno 31. I tre salvataggi del collaudo restano invariati. Con `--scenario scenari/legami.cfg` si aggiungono `15-legami.bmp` e `16-percorsi.bmp`. Entrambe mostrano Fabio Cruz al giorno 61 a Los Verado dopo 60 giorni senza ordini. La partenza da Santa Helena al giorno 21 porta il totale provvisorio a 41 giorni-persona. Con i soli legami si aggiunge anche `17-ascolto.bmp`, la ricezione prevista per Fabio al giorno 62. Con `mutuo.cfg` si arriva a 19 immagini. Per `18-mutuo.bmp` si cerca il primo ricevente in ordine di elenco del primo giorno con scambi fra il giorno 2 e il giorno 91. Se nessuno riceve aiuto viene mostrato un civile senza scambio. In `19-richieste.bmp` si vede il consuntivo di Los Verado al giorno 2 e la proiezione dal giorno 3 al 9. Con `turni.cfg` e seme 1994 si ottengono 28 immagini. In `33-consigli.bmp` la partita è al giorno 39 e la scheda mostra la seduta del giorno 40 a Matto Hanmos. Per `27-movimenti.bmp` la galleria avvia una partita separata con il seme 37030, seleziona Morelos al giorno 39 e ripristina lo scenario iniziale per le prove successive. In `26-risposta.bmp` la partita riparte dal giorno 1 e dopo 43 avanzamenti senza ordini si seleziona San Valpraiso, il centro più teso. In `25-passaggi.bmp` la partita è al giorno 82 e la scheda mostra il passaggio del giorno 44. In `24-governo.bmp` la partita riparte dal giorno 1 e dopo 42 giorni senza ordini la scheda mostra la decisione del giorno 44. In `22-turni.bmp` si vede il primo turno fra i giorni 2 e 91 oppure il riepilogo vuoto del giorno 91. Se si trova un turno, `23-confronto.bmp` mostra la previsione per le sue due sedi. Con `provenienza.cfg` si arriva a 21 immagini. In `21-lavoro.bmp` si vedono i contributi di Los Verado al giorno 61 prima di scegliere Fabio. In `18-provenienza.bmp` si leggono i rapporti di Fabio al giorno 61. Per `19-traccia.bmp` la prova riparte dal giorno 1 e mostra il vicino di Ariel al giorno 3. In `20-giornata.bmp` si torna al profilo di Fabio al giorno 61 per leggere la previsione del giorno 62. Gli scenari dei nuclei aggiungono `17-nucleo.bmp`, `18-separazioni.bmp` e `19-previsione.bmp` alle 16 schermate. Il primo scatto segue Fabio nel distretto effettivo. Il secondo mostra il confronto di 30 giorni dal giorno 1. Il terzo mostra la previsione del giorno 2 per Juan Ferro, quinto profilo di Santa Helena con il seme 1994. Con `presidi.cfg` la stessa schermata mostra le penalità e i punteggi netti. Con Presidi e nuclei attivi la galleria raggiunge 21 schermate. In `20-continuita.bmp` la proiezione per Nueva Laguana parte dal giorno 1, prima di assegnare ordini. In `21-lettura.bmp` si vede il giorno 11 della stessa partita, colonna +10, con servizi a 50 e nessuna unità dei due ruoli presente. In `legami.cfg` Fabio rientra a Santa Helena al giorno 63 con 42 giorni-persona complessivi. La prova verifica la navigazione fra le due fonti e il ritorno alla pagina iniziale senza far avanzare il generatore casuale. Controlla anche il selettore con mouse e tastiera, l’annullamento, il reset, il passaggio alla campagna e la ripresa in un’altra lingua dopo 35 giorni simulati. `--gallery` percorre le viste applicative con gli stessi comandi della prova `--self-test`. Il collaudo usa una sottocartella `test-ui/` separata dai salvataggi del giocatore. Prova le aree cliccabili dei 26 centri sui quattro livelli, un incarico, la ricarica in altra lingua, i pannelli, gli esiti e la tastiera. Esegui le prove di navigazione con la partita iniziale, senza avanzamenti da riga di comando e con fondi sufficienti per l'osservazione. I quattro test CTest comprendono l’interfaccia nelle due lingue, la simulazione generale e la verifica numerica di Fabio Cruz (`sim_legami`). Le asserzioni dei test restano attive anche in Release.

Per aggiungere una voce dell'interfaccia usa `UI::t` con testo italiano e inglese negli stessi punti di disegno. Mantieni i caratteri accentati in UTF-8 nell'intervallo latino occidentale. I profili e le azioni dipendono dagli identificativi del modello. Ogni dispaccio ed esito conserva le due traduzioni. Dopo aver modificato il testo genera entrambe le gallerie e verifica i pannelli più densi.

## Architettura e limiti

- `sim/` contiene il modello deterministico, indipendente dal rendering e da SDL. Un giorno è un passo di simulazione. Il cambio di velocità varia l'intervallo di presentazione. Le pause e la frequenza dei fotogrammi non generano estrazioni casuali.
- `src/pixel.hpp` gestisce indici a 8 bit e palette RGB di 256 colori. Solo nell'ultimo passaggio `src/main.cpp` espande gli indici in ARGB per SDL3. Lo schermo conserva il 16:9 e il filtro a pixel nitidi. La finestra può mostrare bande laterali o superiori.
- `src/ui.cpp` e `src/panels.cpp` registrano gli stessi bersagli per mouse e tastiera. Le etichette della carta cercano spazio libero intorno ai centri. Le vedute opzionali `arte/luogo0.idx` fino a `arte/luogo25.idx` usano 278 × 70 indici ciascuna. In assenza di una veduta valida appare il panorama generico del tipo di centro.
- La nuova edizione interpreta l'ambientazione e i risultati dell'analisi DOS. Riprende luoghi, reparti e istituzioni, introduce dinamiche proprie e non importa i salvataggi DOS. I siti di casa e lavoro sono sintetici. Le destinazioni degli ordini operano a livello distrettuale. La cronologia conserva al massimo 7.300 giorni e il registro fino a 512 dispacci.
- Le formule sono ipotesi ludiche. I confronti misurano il comportamento del modello. Per regole, condizioni di vittoria, bilanciamento e limiti vedi [DESIGN.md](DESIGN.md). Le verifiche automatiche senza schermo non misurano la qualità su un monitor fisico o sulle casse del giocatore.
