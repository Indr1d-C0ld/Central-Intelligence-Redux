# Central Intelligence Redux

[Italiano](#italiano) · [English](#english) · [Manuale PDF di 54 pagine](manuali/edizione/Sao-Madrigal-IT.pdf) · [54-page English PDF manual](manuali/edizione/Sao-Madrigal-EN.pdf)

**Sao Madrigal** · Strategia politica e simulazione sociale / Political strategy and social simulation

Windows · Debian 13 · Linux · x86-64 · C++20 · SDL3 · 960 × 540 · 256 colori / colours

**[Scarica la versione stabile / Download the latest release](https://github.com/Indr1d-C0ld/Central-Intelligence-Redux/releases/latest)** · Windows x86-64 ZIP · Debian amd64 DEB · Linux x86-64 TAR.GZ · [Note di versione](CHANGELOG.md#italiano) · [Release notes](CHANGELOG.md#english) · [GPL-3.0-only](LICENSE)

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

**Quanto è precisa la stima?** In campagna seleziona Nueva Laguana e premi **I → Fonti**. Il primo giorno la tensione stimata è 41%, proprio sulla soglia del quadrato. Il tratteggio va dal 40 al 42% e comprende anche il valore del triangolo basso. La tacca indica la stima usata sulla carta. La [pagina 53 della guida](manuali/edizione/Sao-Madrigal-IT.pdf#page=53) spiega come leggere le sei fasce.

![Fonti a Nueva Laguana. Qualità 92, tensione stimata al 41% e fascia dal 40 al 42%.](docs/FONTI-IT.png)

[Guida in testo semplice](manuali/edizione/it.txt) · [Vedute dei centri](docs/VEDUTE.png) · [Regole e bilanciamento](docs/DESIGN.md)

### Installazione

Scegli il pacchetto x86-64 nella [pagina delle versioni](https://github.com/Indr1d-C0ld/Central-Intelligence-Redux/releases/latest). Confronta l’impronta del file con la voce corrispondente in `SHA256SUMS`. Puoi usare `Get-FileHash` in PowerShell o `sha256sum` su Linux.

| Sistema | Avvio offline |
|---|---|
| Windows | Estrai lo ZIP e apri `cintel.exe`. Tieni `SDL3.dll`, `arte` e `scenari` nella cartella estratta. |
| Debian 13 | Installa il file `.deb` con il gestore dei pacchetti e avvia dal menu Giochi o con `central-intelligence-redux`. |
| Linux generico | Estrai il `.tar.gz` ed esegui `./cintel` nella cartella estratta. SDL3 è inclusa. Consulta `AVVIO.txt` per le librerie richieste. |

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

### Comandi

| Tasti | Funzione |
|---|---|
| Frecce sinistra e destra, clic | Cambia centro, anche fra i villaggi senza etichetta |
| Spazio, 1, 2, 3, Invio | Pausa o ripresa, tre velocità, un giorno alla volta |
| D, M, T, I | Dossier, livello cartografico, andamento, stato locale |
| A, P, O | Agenti, persone, ordini |
| R, C | Registro, esportazione di `cronologia.csv` |
| N, B | Nuova partita. B attiva o disattiva Bollettino nella configurazione del laboratorio e apre il confronto sulla carta |
| F, F5, F9 | Archivio, salva nella posizione attiva, carica |
| L, S, F11 | Lingua, effetti sonori, schermo intero |
| F1, Esc | Guida, ritorno alla carta o apertura dell'archivio |

**Tastiera e accessibilità.** Tab e Maiusc+Tab scorrono i comandi. Invio attiva la selezione. I pannelli fermano il tempo. I dispacci restano leggibili senza audio. Il pulsante IT/EN o il tasto L traduce anche lo storico e conserva la preferenza. L'italiano è la lingua iniziale.

**Salvataggi.** Scegli una delle tre posizioni in Archivio. F5 sovrascrive quella attiva. Salva prima di chiudere o iniziare una nuova partita. L'archivio mostra la cartella dei dati, modificabile con `--data DIR`. La campagna e il laboratorio classico usano SAO_3 per conservare scenario, ordini pendenti e stato casuale. Con i legami attivi e Nuclei Off si usa SAO_5, che conserva anche contatti, fiducia, notizie e percorsi individuali. Osserva e Influenza usano SAO_6 per conservare anche i nuclei e il loro ultimo segnale. Presidi usa SAO_7. Attivando Provenienza si passa a SAO_8, anche con Presidi o Nuclei attivi. Mutuo aiuto usa SAO_9. Turni usa SAO_10 anche insieme a Mutuo aiuto. Ospitalità usa SAO_11 anche con Turni attivi. Carico usa SAO_12 e conserva il carico e l’esito di ogni nucleo. Rinvio usa SAO_13 e conserva i giorni che mancano al riesame di ogni patto. Bollettino usa SAO_14 per conservare le stime datate dei 26 centri, anche con altre varianti attive. Il gioco legge tutti i formati da SAO_2 a SAO_14. La versione 0.11.0 legge fino a SAO_13. La versione 0.10.0 legge fino a SAO_12. La versione 0.9.0 legge fino a SAO_11. La versione 0.8.0 legge fino a SAO_10. La versione 0.6.0 legge fino a SAO_9. La versione 0.5.0 legge fino a SAO_8. La versione 0.4.0 legge fino a SAO_7. Per tenere una copia compatibile con la versione 0.2.0, salva la partita importata da SAO_4 in un’altra posizione. I salvataggi DOS sono incompatibili.

### Laboratorio

Scegli **Nuova → Laboratorio sandbox** per osservare l'isola senza scadenza, con dati locali esatti. Sulla carta premi **B** per confrontare quattro politiche sui prossimi 7, 30 o 90 giorni. Ciascuna copia eredita gli ordini in corso. Riprendendo la partita ritrovi il mondo al punto di partenza.

**Quanto è invecchiato il rapporto?** In **Nuova → Laboratorio sandbox** premi **B** prima di iniziare per attivare **Bollettino**. Per riprodurre la [pagina 54](manuali/edizione/Sao-Madrigal-IT.pdf#page=54), avvia [bollettino.cfg](scenari/bollettino.cfg) con seme 1994. Avanza due giorni senza ordini e a Nueva Laguana scegli **I → Bollettino**.

I servizi erano al 35% il giorno 1, quando le fonti li stimavano al 37%. Il giorno 3 sono al 40%. Lo scarto rispetto al bollettino è +3 punti, mentre la crescita effettiva è di 5 punti. Le stime si aggiornano il giorno 4 e poi ogni tre giorni.

![Bollettino di Nueva Laguana al giorno 3. Stime del primo giorno, dati esatti odierni e scarti in punti.](docs/BOLLETTINO-IT.png)

**Chi governerà domani?** In qualsiasi laboratorio, premi **D → Governo**. La previsione avanza un giorno su una copia con gli ordini in corso. Per osservare un passaggio di potere, avvia [turni.cfg](scenari/turni.cfg) con seme 1994 e lascia trascorrere 42 giorni senza ordini.

![Giorno 43. La previsione per il giorno 44 mostra il passaggio dalla giunta al governo civile.](docs/GOVERNO-IT.png)

Alla decisione la giunta ha il 34% di consenso e la legittimità è 28. La crisi dura da otto giorni. La parte civile ha il 66% di consenso e l’attesa è terminata, quindi il governo cambia anche con un solo patto. Alla chiusura la legittimità riparte da 58. Torna alla carta e avanza di un giorno per confrontare la previsione con il Registro. Vedi la [guida a pagina 37](manuali/edizione/Sao-Madrigal-IT.pdf#page=37).

**Quando si forma un nuovo patto?** Riparti da [Turni](scenari/turni.cfg) con seme 1994 e avanza di 38 giorni senza ordini. Al giorno 39 scegli **D → Governo → Consigli**. Al giorno 40 il consiglio di Matto Hanmos può aderire spontaneamente. Non ha un patto e soddisfa tutti e tre i requisiti numerici.

![Giorno 40 a Matto Hanmos. Consenso civile 69%, servizi 61, tensione 69.](docs/CONSIGLI-IT.png)

Il governo conta i patti prima della seduta. Perciò alla verifica nazionale il totale è ancora zero. Dopo l’adesione la fiducia sale da 35 a 36 e la giornata si chiude con un patto. Premi **Esc** per tornare alla previsione di domani. Dal giorno 40 **Consigli** mostrerà la seduta del 50. Vedi [pagina 49](manuali/edizione/Sao-Madrigal-IT.pdf#page=49).

**Un patto può sopravvivere a una crisi?** Attiva **Nuova → Laboratorio sandbox → Rinvio**. Per provare due esiti nella stessa partita, avvia [rinvio.cfg](scenari/rinvio.cfg) con seme 2001 e avanza di 62 giorni senza ordini. Scegli **D → Governo → Consigli → Rinvio**.

![Sierra Compos al giorno 63. Il consiglio riesaminerà il patto al giorno 66.](docs/RINVIO-IT.png)

A Sierra Compos la tensione sale da 83 a 89 e il giorno 66 il consiglio revoca il patto. Prosegui senza ordini fino al giorno 87. A Nueva Laguana la tensione è 92 ma scende a 72 entro il giorno 90. Con l’81% di consenso civile, il patto è confermato. Vedi [pagina 50](manuali/edizione/Sao-Madrigal-IT.pdf#page=50).

**Il rinvio fa durare i patti?** Nello stesso [scenario](scenari/rinvio.cfg) con seme 2001 fermati al giorno 86, dopo 85 avanzamenti senza ordini. Scegli **D → Governo → Consigli → Rinvio → Durata**. Se un riesame è già in corso, attendi che si concluda prima di confrontare le regole.

![Giorni 87–96. Con Rinvio si contano dieci giornate di patto, di cui tre in attesa.](docs/DURATA-IT.png)

Le due copie mantengono le missioni in corso. Con revoca immediata il giorno 96 chiude senza patti e con fiducia 21. Con Rinvio resta un patto e la fiducia è 25. Prova anche dal giorno 62. Le tre giornate in più sono tutte in attesa e alla fine entrambe le copie hanno un patto. Vedi [pagina 51](manuali/edizione/Sao-Madrigal-IT.pdf#page=51).

**Quanto resta oltre le tre sere di attesa?** Lo [studio su 32 coppie di partite](docs/DURATA.md) segue 120 sere consecutive senza ordini. Con Rinvio si contano 172 giornate di patto in più. Tolte le 71 in attesa, ne restano 101. Il guadagno si concentra in cinque coppie. Nelle altre 27 il conteggio fuori attesa è identico.

Il criterio di gioco richiedeva almeno 16 aumenti e una mediana di almeno 10 giornate. Con cinque aumenti e mediana zero, l’obiettivo resta irraggiunto. Le due regole danno la stessa forma di governo ogni sera in tutte le coppie. Vedi [pagina 52](manuali/edizione/Sao-Madrigal-IT.pdf#page=52), il [conteggio](tests/sim_durata.cpp) e la [verifica indipendente](tests/qa_durata.cpp).

**Che cosa cambia dopo il passaggio?** Riparti da [Turni](scenari/turni.cfg) con il seme 1994 e arriva al giorno 82 senza ordini. Con **D → Passaggi** apri il ritorno della giunta al giorno 75. Scegli **Precedente** per confrontare le condizioni dell’isola prima e dopo il passaggio al governo civile del giorno 44.

![Giorni 43, 44, 51 e 74. La tabella riporta governo, servizi, tensione, sfollati e legittimità.](docs/PASSAGGI-IT.png)

Dal giorno 43 al giorno 44 la legittimità passa da 29 a 58 e i servizi restano a 47. Trenta giorni dopo i servizi sono a 41 e gli sfollati sono 496. La [cronologia a pagina 38](manuali/edizione/Sao-Madrigal-IT.pdf#page=38) mostra come cambiano questi valori nel tempo. Da sola non permette di attribuire i cambiamenti al nuovo governo.

**Come rispondere alla tensione?** In laboratorio, premi **D → Risposta** sul distretto scelto. Per provare le alternative dopo il primo cambio di governo, avvia [turni.cfg](scenari/turni.cfg) con seme 1994 e avanza di 43 giorni senza ordini. Al giorno 44 scegli **Centro più teso**. San Valpraiso ha tensione 87.

![La previsione dal giorno 45 al 51 confronta tre piani a San Valpraiso.](docs/RISPOSTA-IT.png)

Senza nuovi ordini la tensione cumulata nei sette giorni è 588. Con **Mediazione** scende a 504, ma la fiducia finale passa da 36 a 35. Con **Soccorsi** la tensione totalizza 546 e i servizi finali raggiungono 52. Scegli **Prepara mediazione** o **Prepara soccorsi** per controllare i dettagli in Ordini. Solo **Conferma ordine** impegna agente e crediti. Con **Esc** puoi rinunciare. Vedi la [guida a pagina 39](manuali/edizione/Sao-Madrigal-IT.pdf#page=39).

**La mediazione riduce sempre la tensione?** Dopo il primo cambio di governo, nel centro più teso, la somma settimanale è scesa in 23 partite su 32, è rimasta uguale in tre ed è salita in sei. Lo scarto mediano è −58,5 punti-giorno. Il criterio fissato richiedeva almeno 24 cali e una mediana pari o inferiore a −35. Il primo requisito manca per una partita.

A [pagina 40](manuali/edizione/Sao-Madrigal-IT.pdf#page=40) puoi ripetere un caso in cui la tensione scende l’ultima sera ma aumenta nel totale della settimana. Lo [studio sulla mediazione](docs/MEDIAZIONE.md) riporta le 96 alternative. Il [programma delle previsioni](tests/sim_mediazione.cpp) e la [verifica giorno per giorno](tests/qa_mediazione.cpp) danno gli stessi risultati.

**Come si passa da 8 a 24 sfollati?** Avvia [Turni](scenari/turni.cfg) con il seme 37030 e avanza di 38 giorni senza ordini. Al giorno 39 scegli **D → Risposta → Centro più teso → Movimenti**. A Morelos ci sono otto sfollati.

![Il bilancio degli sfollati a Morelos dal giorno 39 al giorno 46.](docs/MOVIMENTI-IT.png)

Senza nuovi ordini la previsione resta a otto. Con Mediazione o Soccorsi cominciano 16 nuovi episodi nel distretto e il totale finale sale a 24. Qui non ci sono trasferimenti né rientri. [Pagina 41](manuali/edizione/Sao-Madrigal-IT.pdf#page=41) spiega come distinguere il numero di movimenti dalle persone coinvolte. Premi **Esc** per tornare al confronto sullo stesso centro.

**Legami personali.** Nella nuova partita puoi attivare questa opzione con un clic o con Tab e Invio. Il modello classico è quello iniziale. Con i legami attivi ogni abitante e ogni unità ha due contatti stabili, un vicino e un collega. I loro resoconti imperfetti e la fiducia nelle fonti possono cambiare le opinioni e la decisione di tornare a casa dopo uno sfollamento. La carta indica il modello attivo. **Valori iniziali** e **Campagna** disattivano i legami. Esc annulla le modifiche.

Ci sono quindici scenari. `sao.cfg` avvia la campagna. `crisi.cfg` e `legami.cfg` differiscono soltanto per i legami personali. `controllo.cfg` e `ospedale.cfg` isolano l'effetto dei servizi a Carrillos. Per esplorare la variante a legami attivi esegui `./build/cintel --scenario scenari/legami.cfg`. Nei file personalizzati `contacts=1` richiede `sandbox=1`.

**Chi accoglie gli sfollati?** Nel laboratorio scegli Legami personali, attiva Nuclei e poi Ospitalità. Per replicare [pagina 42](manuali/edizione/Sao-Madrigal-IT.pdf#page=42) avvia [ospitalita.cfg](scenari/ospitalita.cfg) con seme 1994 e avanza di 30 giorni senza ordini. Al giorno 31 premi **D → Ospitalità → Più ospiti**.

![Il registro di Santa Helena mostra sei delle quindici coppie attive.](docs/OSPITALITA-IT.png)

Joao Bravo accoglie Mario Ramos. Il bisogno di Joao aumenta di due punti, quello di Mario cala di due. Un nucleo può offrire un posto per un massimo di tre giorni. A fine soggiorno entrambi riposano per due giorni. Usa **← →** per scorrere i centri attivi, **↑ ↓** per le altre coppie ed **Esc** per tornare al Dossier.

**A chi arrivano i soccorsi?** Al giorno 31 a Santa Helena ci sono 15 ospiti e 16 sfollati. Seleziona **Soccorsi** in Ospitalità. La scheda segue tutti e 16 gli sfollati per sette giorni, anche se cambiano centro o tornano a casa.

![Confronto fra nessun nuovo ordine e un invio di soccorsi per le stesse 16 persone.](docs/SOCCORSI-OSPITI-IT.png)

In questa partita, su 112 giornate-persona, quelle con bisogno oltre 68 passano da 112 a 64 con un invio. Il bisogno medio scende da 83,0 a 68,5. **Prepara soccorsi** apre Ordini. Solo **Conferma ordine** impegna lo specialista e 9 crediti. Vedi [pagina 43](manuali/edizione/Sao-Madrigal-IT.pdf#page=43) per rischio, durata e rientri.

**Quanto spesso cala il bisogno?** In 32 partite con Ospitalità attiva, abbiamo confrontato un invio di soccorsi e nessun ordine nel centro con più ospiti al giorno 31. Per sette giorni abbiamo seguito le stesse persone sfollate, anche quelle senza un ospitante. Il bisogno medio è sceso in 22 partite, è rimasto uguale in dieci e non è mai salito. Lo scarto mediano è −13,71 punti. Il criterio richiedeva una mediana pari o inferiore a −2 e almeno 24 cali. Ne sono mancati due.

A [pagina 44](manuali/edizione/Sao-Madrigal-IT.pdf#page=44) il caso di Carrillos mostra come possano diminuire sia il bisogno sia i rientri. Lo [studio sui soccorsi](docs/OSPITI.md) raccoglie i risultati del [programma delle previsioni](tests/sim_ospiti.cpp) e della [verifica giorno per giorno](tests/qa_ospiti.cpp). Le 32 coppie di partite descrivono il comportamento del gioco.

**Chi torna a casa e poi riparte?** Avvia [ospitalita.cfg](scenari/ospitalita.cfg) con seme 38007. Avanza di 30 giorni senza ordini e scegli **D → Ospitalità → Più ospiti → Soccorsi → Rientri**. A Los Verado, Miguel Guerra è il primo dei 17 sfollati. Entrambe le previsioni lo vedono a casa a Ometepe al giorno 34. Al giorno 36 è di nuovo sfollato, a Santa Helena senza un nuovo ordine o a Estanchias Goucho con i soccorsi.

![Le due alternative per Miguel Guerra dal giorno 31 al 38. Il rientro e il successivo sfollamento compaiono su righe diverse.](docs/RIENTRI-IT.png)

**Sinistra e destra** cambiano persona. **Su** cerca un rientro e **Giù** un nuovo sfollamento in almeno una delle due alternative. **Esc** torna al confronto sullo stesso centro. La differenza fra destinazioni non prova che l’ordine sia la causa. Vedi [pagina 45](manuali/edizione/Sao-Madrigal-IT.pdf#page=45).

**Quando può tornare a ospitare un nucleo?** In **Nuova → Laboratorio sandbox** attiva **Legami personali**, scegli **Nuclei** in Osserva o Influenza e abilita **Ospitalità → Carico**. Per ripetere [pagina 46](manuali/edizione/Sao-Madrigal-IT.pdf#page=46) avvia [carico.cfg](scenari/carico.cfg) con seme 1994 e avanza di 30 giorni senza ordini. Scegli **D → Ospitalità → Carico → Più blocchi**.

![A Iguala 12 dei 15 nuclei hanno un’offerta bloccata. La barra mostra il carico per domani.](docs/CARICO-IT.png)

Al giorno 31 a Iguala due nuclei ospitano, 12 hanno un’offerta bloccata dal carico e uno non ha membri idonei. Il carico di ieri blocca le nuove offerte da 4 in su. Un soggiorno già in corso può proseguire. Il valore per domani aumenta di 2 se il nucleo ospita e diminuisce di 1 altrimenti. Sono ipotesi del gioco. Confronta [ospitalita.cfg](scenari/ospitalita.cfg) a parità di seme e ordini per disattivare questa regola.

**Più blocchi significano più persone senza ospitante?** A Iguala al giorno 31 scegli **Sostegno** dalla scheda **Carico**. Dal giorno 32 al 38 la previsione con un invio di soccorsi mostra 56 giornate di blocco dei nuclei, contro 43 senza un nuovo ordine. Nello stesso periodo, su 120 giornate di sfollamento, quelle senza ospitante scendono da 80 a 78. Si contano ogni sera le persone presenti nel centro.

![Previsione a Iguala. Con i soccorsi il bisogno totale degli sfollati passa da 8.504 a 6.627 punti.](docs/SOSTEGNO-IT.png)

Da **Totali**, premi **Destra** per la prima sera o **Sinistra** per l’ultima. **Prepara soccorsi** apre Ordini. Solo **Conferma ordine** impegna Mar Matos e 9 crediti. I risultati riguardano questa partita. Il caso del giorno 36 è a [pagina 47](manuali/edizione/Sao-Madrigal-IT.pdf#page=47).

**I soccorsi riducono le giornate senza ospitante?** In [32 coppie di partite](docs/SOSTEGNO.md) abbiamo confrontato un invio e nessun nuovo ordine nel centro con più offerte bloccate al giorno 31. Per sette sere abbiamo ricontato gli sfollati presenti. Le giornate senza ospitante sono diminuite in 17 coppie, rimaste uguali in 10 e aumentate in 5. Lo scarto mediano è di −1 giornata. Il criterio richiedeva almeno 24 cali e una mediana di −7 o meno. Anche la soglia opposta è rimasta fuori portata.

Il totale scende da 2.903 a 2.612 giornate, ma a Carrillos sale da 26 a 66. Le presenze cambiano e il dato non misura richieste respinte. Vedi [pagina 48](manuali/edizione/Sao-Madrigal-IT.pdf#page=48) e i programmi che confrontano [le previsioni](tests/sim_sostegno.cpp) con [le partite giocate](tests/qa_sostegno.cpp).

**Nuclei.** Attiva **Legami personali** per vedere il selettore. Con un clic o Tab e Invio passa da **Off** a **Osserva**, poi a **Influenza** e di nuovo a **Off**. I nuclei sono gruppi sintetici di due, tre o quattro civili che abitano nello stesso distretto. Il gioco non attribuisce rapporti di parentela.

Confronta [nuclei-controllo.cfg](scenari/nuclei-controllo.cfg) e [nuclei.cfg](scenari/nuclei.cfg) a parità di seme e ordini. In **Persone → Legami** la riga Nuclei mostra il segnale dei conviventi per l’ultima decisione di rientro, separato dal contributo dei contatti. **Osserva** lo misura soltanto. **Influenza** lo applica in punti percentuali alla probabilità di tornare a casa, se le condizioni consentono il rientro.

**Chi ha influito sul rientro di Fabio?** Avvia `nuclei.cfg` con il seme 1994 e lascia trascorrere 60 giorni senza ordini. A Santa Helena premi **P**, cerca Fabio Cruz nella seconda riga della seconda pagina e apri **Nucleo**. Ieri Fabio era sfollato a Los Verado. Eva, a casa, contribuisce con +4 punti percentuali. Carmen è in un altro rifugio e contribuisce con zero. Oggi Fabio è rientrato. In `nuclei-controllo.cfg` ritrovi lo stesso segnale, ma al giorno 61 Fabio è ancora a Los Verado. Avanza altri due giorni in entrambe le partite. Al giorno 63 nel controllo Fabio torna a casa. Con Influenza fugge di nuovo a Los Verado. In **Percorsi** puoi distinguere i due episodi.

![Il nucleo di Fabio. La scheda confronta i giorni 60 e 61 e distingue il distretto di ciascuno dallo stato di sfollamento.](docs/NUCLEO-IT.png)

**Nucleo** è disponibile nel profilo di chi fa parte di un gruppo. **Profilo**, Esc e il tasto destro tornano alla stessa persona. F5 salva nella posizione attiva. F9 carica e riapre la carta.

**Il ritorno di Fabio riunisce il nucleo?** Al giorno 61, Carmen è ancora a Ometepe. Il nucleo resta separato. Per misurare il fenomeno sull’intera isola, avvia `nuclei.cfg` e al giorno 1 premi **B → Separazioni**. Usa **Sfollamenti** per tornare alla prima tabella. Entrambe mostrano gli esiti delle stesse quattro simulazioni.

![Separazioni dal giorno 2 al 31. Con Osservazione, 441 nuclei trascorrono 2.751 giorni separati su 13.230 giorni-nucleo.](docs/SEPARAZIONI-IT.png)

Un nucleo conta una volta per sera. È separato se i suoi membri vivono in distretti diversi. Chi lavora altrove senza essere sfollato conta a casa. Un ricongiungimento in un rifugio comune chiude la separazione anche se lo sfollamento continua.

Per esportare il confronto a 90 giorni esegui `./build/cintel --lang it --scenario scenari/nuclei.cfg --days 90 --separations 1 --csv risultato.csv`. Il numero dopo `--separations` indica quanti semi consecutivi provare. Questa opzione richiede **Nuclei** attivi e si usa in alternativa a `--compare`.

**Quanto conta il seme?** Nei primi otto mondi di prova (1994–2001) senza ordini, l’influenza dei conviventi ha sempre ridotto il tempo di separazione. Abbiamo poi fissato altri 32 semi prima di guardare i risultati. In 16 mondi la quota di tempo è diminuita, in quattro è rimasta uguale e in 12 è aumentata. La differenza mediana è stata di −0,0013 punti percentuali, con valori da −1,27 a +0,73. Il risultato del primo campione dipendeva molto dalle condizioni di partenza.

Per ripetere la prova a 90 giorni su entrambi gli scenari, usa `--seed 32001 --separations 32` e scegli due nomi diversi per i CSV. Confronta le righe della politica Osservazione a parità di seme. Dividi `giorni_separati` per `giorni_nucleo` in ogni mondo, poi sottrai la quota di Osserva da quella di Influenza.

**Dove andrà Juan Ferro?** Avvia `nuclei.cfg` con il seme 1994. Al giorno 1 seleziona Santa Helena e premi **P → Juan Ferro → Previsione**. La pattuglia preferisce Ometepe. Il tiro di 64 è inferiore alla soglia di 93, quindi segue la preferenza. Torna alla carta e avanza di un giorno senza nuovi ordini. A Ometepe troverai Juan.

![Previsione del giorno 2 per Juan Ferro. Ometepe supera Santa Helena di 9 punti.](docs/PREVISIONE-IT.png)

La scheda è disponibile in ogni laboratorio, anche con legami e nuclei disattivati. Esegue un giorno su una copia con gli ordini in corso. Il personaggio non riceve queste informazioni. Nuovi ordini possono cambiare il risultato.

**Che cosa cambia con i Presidi?** Ripeti la prova con [presidi.cfg](scenari/presidi.cfg), lo stesso seme e gli stessi ordini. A Ometepe c’è già un’altra unità di polizia. Il punteggio scende da 55 a 51. Il vantaggio di cinque punti esatti su Santa Helena non basta a cambiare preferenza. Il tiro resta 64 e Juan rimane a Santa Helena.

![Con Presidi attivi la previsione distingue le presenze, le penalità e il punteggio netto.](docs/PRESIDI-IT.png)

Attiva **Presidi** in **Nuova → Laboratorio sandbox** anche senza legami e nuclei. L’opzione modifica la scelta delle destinazioni di polizia e guarnigioni. In emergenza le penalità si annullano. **Campagna** e **Valori iniziali** disattivano l’opzione.

**Quando scendono i servizi?** Avvia `presidi.cfg` con il seme 1994. Al giorno 1 seleziona Nueva Laguana e premi **I → Continuità**. La prima colonna indica domani. Nei 30 giorni della proiezione i servizi scendono sotto 40 due volte, al giorno 2 e al giorno 31. Al giorno 3 valgono esattamente 40 e interrompono la serie.

![Continuità dei servizi a Nueva Laguana. I riquadri distinguono i due giorni sotto soglia dai tre senza polizia né guarnigioni.](docs/CONTINUITA-IT.png)

La scheda è disponibile in ogni laboratorio. Le frecce orizzontali mostrano gli altri distretti della stessa simulazione, con gli ordini in corso e senza nuovi interventi. Esc torna al distretto di partenza. La presenza di unità non misura la qualità dei servizi.

**Leggi un giorno in grande.** Fai clic sulla decima colonna o premi dieci volte Su. Al giorno 11, dieci giorni dopo la data di partenza, i servizi valgono 50 anche se polizia e guarnigioni sono entrambe assenti. Su avanza di un giorno e Giù arretra. Sinistra e Destra cambiano distretto mantenendo la data. Scegli **Note** o premi **N** per tornare alla legenda.

![Lettura ingrandita a Nueva Laguana. Una cornice e un triangolo indicano la colonna del giorno 11.](docs/LETTURA-IT.png)

Leggi il [resoconto completo dello studio sui Presidi](docs/ESPERIMENTO.md) per conoscere il metodo, i risultati e i limiti del confronto fra 32 coppie di partite.

**Segui una notizia.** Avvia `legami.cfg` e lascia passare 60 giorni senza impartire ordini. Al giorno 61 seleziona Los Verado, apri **Persone** con **P** e scegli **Fabio Cruz → Legami**. Il vicino e la collega, entrambi a Santa Helena, riferiscono oggi le loro impressioni di ieri. Stimano il consenso al movimento civile al 35% e al 36%. Il segnale che Fabio usa per formarsi un'opinione aumenta di 8 punti. La probabilità di tornare a casa, se le condizioni lo consentono, scende di 10 punti percentuali.

![La scheda di Fabio Cruz a Los Verado mostra i rapporti di Miguel Lemos e Julia Sosa e la fiducia in ciascuna fonte.](docs/LEGAMI-IT.png)

Seleziona il nome di una fonte per seguirne i legami anche in un altro distretto. **Profilo** mostra i suoi dati. **Indietro**, Esc o il tasto destro ti riportano alla persona e alla pagina di provenienza. Un rapporto scade tre giorni dopo la ricezione. Puoi ancora leggerlo, ma smette di contribuire al segnale di opinione.

**Che cosa sentirà Fabio domani?** Al giorno 61 apri **Legami → Ascolto**. Il laboratorio simula la ricezione del giorno 62 su una copia. Miguel invia una nuova stima del 34%. Di Julia resta in uso il 36% ricevuto il giorno 61. La somma dei pesi vale +3.732 e il segnale di opinione vale +5. I contatti riducono di 6 punti percentuali la probabilità di rientro, se il rientro è possibile.

![Ascolto di Fabio Cruz. La data di ricezione distingue il nuovo rapporto di Miguel da quello riutilizzato di Julia.](docs/ASCOLTO-IT.png)

Le fonti riferiscono le proprie percezioni. La fiducia di Fabio non misura la precisione delle stime. I distretti mostrati sono quelli attuali. **Legami** o Esc riapre la scheda di partenza.

**Da dove arrivano i rapporti?** Ripeti la prova con [provenienza.cfg](scenari/provenienza.cfg) e il seme 1994. Dopo 60 giorni senza ordini scegli Los Verado e apri **P → Fabio Cruz → Legami → Ascolto → Provenienza**. La scheda mostra gli ultimi rapporti già ricevuti al giorno 61. Entrambe le fonti erano a Santa Helena e Fabio era a Los Verado. La familiarità è −4 per entrambe. Per il segnale di opinione, la fiducia in Miguel passa da 72 a 60 e quella in Julia da 63 a 51.

![Provenienza al giorno 61. La scheda distingue il distretto di ciascuna fonte all’invio da quello attuale.](docs/PROVENIENZA-IT.png)

**Ascolto** o Esc riapre la previsione del giorno 62. Il segnale previsto è +4. La vicinanza ricordata modifica il peso dato alle notizie, senza garantirne la precisione. Puoi attivare **Provenienza** in **Nuova → Laboratorio sandbox** dopo aver abilitato **Legami personali**.

**Chi paga il costo dell’aiuto?** Nel laboratorio, attiva **Legami personali** e **Mutuo aiuto** oppure avvia [mutuo.cfg](scenari/mutuo.cfg) con seme 1994. Lascia passare un giorno senza ordini. Al giorno 2 seleziona Los Verado, premi **P** e apri **Mar Marin → Mutuo aiuto**.

![A Los Verado il bisogno di Mar Marin scende da 71 a 67 e quello di Luis Luiz sale da 50 a 54.](docs/MUTUO-IT.png)

Dopo gli spostamenti, Mar ha bisogno 71. Il vicino Pedro è a Santa Helena, quindi non può intervenire. Il collega Luis è con lei a Los Verado. Donando, il suo bisogno sale da 50 a 54 e quello di Mar scende a 67. La somma resta 121. Confronta la stessa giornata in [legami.cfg](scenari/legami.cfg), dove lo scambio è disattivato.

**Chi mantiene i servizi?** Dal giorno 2 nel laboratorio, scegli un distretto e apri **I → Lavoro locale**. Con [provenienza.cfg](scenari/provenienza.cfg), seme 1994 e 60 giorni senza ordini, a Los Verado trovi sette persone nel settore sanitario. Tre contribuiscono al calcolo dei servizi. Il termine +3 entra nella formula insieme ad altri fattori.

![Los Verado al giorno 61. Luisa Prado è tra i tre attivi della salute e Teresa Bravo è in presidio.](docs/LAVORO-IT.png)

Seleziona Luisa e apri **Giornata** per seguire la sua prossima scelta. Premi due volte **Esc** per tornare alla tabella. Con le frecce orizzontali puoi confrontare tutti i distretti.

**Chi copre un turno di assistenza?** Nel laboratorio, attiva **Legami personali → Turni**. Per replicare l’esempio avvia [turni.cfg](scenari/turni.cfg) con seme 1994 e avanza di 36 giorni senza ordini. Seleziona Marsala e apri **I → Lavoro locale → Turni**.

![Il medico Juan Lira da Los Melinos a Marsala al giorno 37.](docs/TURNI-IT.png)

A Los Melinos restano sei attivi nella salute invece di sette. Marsala passa da uno a due. Il contributo ai servizi è limitato a quattro punti per centro, quindi a Los Melinos rimane +4. Juan può svolgere un altro turno dal giorno 40. Confronta la stessa giornata in [provenienza.cfg](scenari/provenienza.cfg), con i turni disattivati.

**A quale centro inviare i soccorsi?** Dal turno di Juan Lira scegli **Confronto soccorsi**. Dal giorno 38 al 44 tre copie della partita simulano gli stessi impegni iniziali. La prima prosegue senza nuovi ordini. Le altre aggiungono un ordine di Soccorsi da 9 crediti a Los Melinos o a Marsala. Puoi leggere l’effetto in entrambi i centri senza spendere i tuoi crediti.

![Tre scelte al giorno 37. Le due tabelle mostrano i servizi finali e le giornate sotto soglia dei due gruppi.](docs/SOCCORSI-IT.png)

A Marsala l’ordine sul posto porta i servizi finali da 46 a 53 rispetto allo scenario senza nuovi ordini. I giorni sotto 45 restano due. In questi giorni si contano 28 giornate-persona di sfollati invece di 26 e 45 degli altri presenti invece di 33. Le giornate-persona contano ogni presenza giornaliera, anche quando torna la stessa persona.

**I turni riducono le giornate degli sfollati con servizi sotto 45?** In 32 coppie di partite senza ordini per 90 giorni, la quota scende in 18 coppie, resta uguale in una e aumenta in 13. Il calo mediano è di 0,083787 punti percentuali. **Il criterio prestabilito resta insoddisfatto.** Servivano almeno 24 cali e una riduzione mediana di almeno 0,10 punti.

Sommando le partite, la quota passa dal 38,77265% al 38,76469%. Le giornate sotto soglia salgono però da 369.501 su 952.994 a 369.793 su 953.943. La [pagina 36 della guida](manuali/edizione/Sao-Madrigal-IT.pdf#page=36) spiega perché cambia il denominatore. Consulta lo [studio sui 64 mondi](docs/ASSISTENZA.md), il [conteggio per distretto](tests/sim_assistenza.cpp) e la [verifica per persona](tests/qa_assistenza.cpp).

**Quante richieste restano scoperte?** Sempre al giorno 2 di [mutuo.cfg](scenari/mutuo.cfg), torna sulla carta, scegli Los Verado e apri **I → Richieste**. L’unica richiesta del giorno è stata soddisfatta. Sotto il consuntivo puoi confrontare i prossimi sette giorni con e senza un nuovo ordine di Soccorsi.

![A Los Verado dal giorno 3 al 9 le richieste scoperte passano da 10 giorni-persona a zero nella copia con Soccorsi.](docs/RICHIESTE-IT.png)

Con il seme 1994, senza nuovi ordini si prevedono 10 giorni-persona di richieste scoperte e 10 di bisogno finale sopra 68. Nella copia con un ordine da 9 crediti entrambi i valori scendono a zero. Il confronto lascia intatti fondi e agenti. Cambia distretto con le frecce e premi **Esc** per tornare allo Stato locale di Los Verado.

**Il mutuo aiuto riduce le giornate di forte bisogno?** Abbiamo confrontato 32 coppie di partite senza ordini per 90 giorni, con i semi da 35001 a 35032. Ogni sera abbiamo contato i civili con bisogno sopra 68 dopo gli scambi. Su 3.744.000 giornate civili per variante, il totale passa da 1.107.707 con Legami a 1.096.587 con Mutuo aiuto, **11.120 in meno**.

La quota scende in 23 coppie e sale in 9. Il calo mediano di 0,210 punti percentuali supera la soglia fissata di 0,10, ma servivano almeno 24 cali. **Il criterio prestabilito resta quindi insoddisfatto.** Per vedere due esiti opposti, confronta i semi 35017 e 35006 nella [guida a pagina 32](manuali/edizione/Sao-Madrigal-IT.pdf#page=32). Lo [studio completo sul mutuo aiuto](docs/SOLIDARIETA.md) spiega come ripetere il conteggio e distinguere gli 8.635 passaggi immediati a 68 o meno dagli effetti sui giorni successivi.

**Che cosa farà Fabio domani?** Al giorno 61 di `provenienza.cfg` con seme 1994, senza ordini, scegli Los Verado e apri **P → Fabio Cruz → Giornata**. La scheda simula il giorno successivo su una copia con gli ordini in corso. Il panorama mostra la destinazione prevista.

![Giornata di Fabio Cruz. Il giorno 62 resta a Los Verado in rifugio. Il tiro di 87 supera la soglia di rientro assistito di 32.](docs/GIORNATA-IT.png)

Dopo 41 giorni in rifugio Fabio può ricevere aiuto per tornare a casa, ma il tiro di 87 supera la soglia di 32. Per il giorno 62 la previsione è quindi **In rifugio**. Premi **Esc** per tornare al profilo. Avanza di un giorno senza ordini e riapri la scheda. Per il giorno 63 il tiro è 5, sotto la nuova soglia di 30. Questa volta Fabio torna a Santa Helena.

**La fonte si è spostata?** Riavvia `provenienza.cfg` con il seme 1994 e avanza di due giorni senza ordini. A Carrillos premi **P**, cerca **Ariel Dominguez** nella terza pagina alla nona riga e scegli **Legami → Ascolto → Provenienza → Traccia**. Il vicino Andres Serra stimava il consenso al 65% il giorno 1. Il rapporto ricevuto il giorno 2 a Carrillos resta in uso il giorno 3. Ora Andres si trova a Tapajos.

![Traccia al giorno 3. Il numero 1 indica Carrillos, il 2 Tapajos.](docs/TRACCIA-IT.png)

Premi **Destra** per passare al collega Jorge Lima. Le quattro posizioni coincidono a Carrillos. **Esc** riapre Provenienza. La carta mostra i luoghi registrati. I tragitti intermedi restano ignoti.

**Quanto conta la familiarità?** Lo [studio su familiarità e opinione](docs/NOTIZIE.md) confronta **Legami** e **Provenienza** in 32 coppie di partite. Per 90 giorni misura quanto l’opinione di ciascuno dei 1.300 civili si discosta dal consenso del distretto in cui si trova. Segui i [comandi di replica](docs/AVVIO.md#replica-notizie) per produrre i file, poi verifica che coincidano.

```sh
cmp build/notizie/design/notizie.csv build/notizie/qa/notizie.csv
```

**Quanto dura lo sfollamento?** Da **Profilo → Percorsi** puoi seguire gli ultimi quattro episodi di ogni civile. Fabio parte da Santa Helena il giorno 21. Al giorno 61 ha trascorso 41 giorni a Los Verado. Fai avanzare il gioco di due giorni senza ordini e cercalo a Santa Helena, nella seconda pagina di **Persone**. Rientra al giorno 63 dopo 42 giorni fuori casa. Il conteggio esclude il giorno del rientro.

![Percorsi di Fabio Cruz al giorno 61. La partenza da Santa Helena è registrata al giorno 21 e il rifugio è Los Verado.](docs/PERCORSI-IT.png)

**Profilo**, Esc o il tasto destro ti riportano alla stessa persona senza perdere le fonti visitate. Se carichi un archivio SAO_4, il registro inizia al giorno del caricamento. Di un episodio ancora in corso si recuperano la data di partenza e il rifugio. Il luogo di partenza rimane ignoto.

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

**How precise is the estimate?** In the campaign select Nueva Laguana and press **I → Intel**. On day one the reported tension of 41% is exactly where the square starts. The hatched range runs from 40 to 42%, including a value in the downward triangle category. The marker shows the estimate used on the map. [Page 53 of the guide](manuali/edizione/Sao-Madrigal-EN.pdf#page=53) explains how to read all six ranges.

![Intel in Nueva Laguana. Quality 92, estimated tension 41% and a range from 40 to 42%.](docs/FONTI-EN.png)

[Plain text guide](manuali/edizione/en.txt) · [Settlement views](docs/VEDUTE.png) · [Rules and balance, in Italian](docs/DESIGN.md)

### Installation

Choose the x86-64 package on the [releases page](https://github.com/Indr1d-C0ld/Central-Intelligence-Redux/releases/latest). Compare its digest with the corresponding entry in `SHA256SUMS`. Use `Get-FileHash` in PowerShell or `sha256sum` on Linux.

| System | Running offline |
|---|---|
| Windows | Extract the ZIP and open `cintel.exe`. Keep `SDL3.dll`, `arte` and `scenari` in the extracted folder. |
| Debian 13 | Install the `.deb` with your package manager and start the game from the Games menu or with `central-intelligence-redux --lang en`. |
| Generic Linux | Extract the `.tar.gz` and run `./cintel --lang en` in the extracted folder. SDL3 is included. See `AVVIO.txt` for system libraries. |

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

### Controls

| Keys | Action |
|---|---|
| Left and right arrows, click | Select another settlement, including unlabelled hamlets |
| Space, 1, 2, 3, Enter | Pause or resume, set one of three speeds, advance one day |
| D, M, T, I | Briefing, map layer, trends, local status |
| A, P, O | Agents, people, orders |
| R, C | Dispatch log, export `cronologia.csv` |
| N, B | New game. B toggles Bulletin in sandbox setup and compares policies on the sandbox map |
| F, F5, F9 | Files, save to the active slot, load |
| L, S, F11 | Language, sound effects, fullscreen |
| F1, Esc | Help, return to the map or open files |

**Keyboard and accessibility.** Tab and Shift+Tab cycle through controls. Enter activates the selection. Panels pause the clock. Dispatches remain readable with sound off. IT/EN or L translates past reports and saves your language preference. The default language is Italian.

**Saving.** Select one of three slots in Files. F5 overwrites the active slot. Save before quitting or starting a new game. Files shows the data directory. Override it with `--data DIR`. The campaign and classic sandbox use SAO_3 to preserve the scenario, pending orders and random state. With personal ties enabled and Households Off, SAO_5 also stores contacts, trust, past reports and individual journeys. Observe and Influence use SAO_6 to preserve households and their latest signal. Deployment uses SAO_7. Enabling Origins switches to SAO_8, even with Deployment or Households active. Mutual aid uses SAO_9. Shifts uses SAO_10 even with Mutual aid enabled. Hosting uses SAO_11 even with Shifts enabled. Load uses SAO_12 to preserve household loads and outcomes. Review uses SAO_13 and stores the number of days until each pact is reviewed. Bulletin uses SAO_14 to store dated estimates for all 26 settlements, including games with other variants enabled. The game reads all formats from SAO_2 through SAO_14. Version 0.11.0 reads up to SAO_13. Version 0.10.0 reads up to SAO_12. Version 0.9.0 reads up to SAO_11. Version 0.8.0 reads up to SAO_10. Version 0.6.0 reads up to SAO_9. Version 0.5.0 reads up to SAO_8. Version 0.4.0 reads up to SAO_7. To keep a copy compatible with version 0.2.0, save an imported SAO_4 game in a different slot. DOS saves are incompatible.

### Sandbox

Select **New → Sandbox laboratory** to observe the island with exact local data and no deadline. On the map press **B** to compare four policies over the next 7, 30 or 90 days. Each copy inherits pending orders. Your original game stays at its starting point.

**How old is the report?** In **New → Sandbox laboratory**, press **B** before starting to enable **Bulletin**. To reproduce [page 54](manuali/edizione/Sao-Madrigal-EN.pdf#page=54), start [bollettino.cfg](scenari/bollettino.cfg) with seed 1994. Advance two days without orders and select **I → Bulletin** in Nueva Laguana.

Services stood at 35% on day 1, when sources estimated 37%. By day 3 services reach 40%. The gap from the bulletin is +3 points, while services actually rose by 5 points. Estimates update on day 4 and every three days thereafter.

![Nueva Laguana bulletin on day 3. Day one estimates, exact current figures and gaps in points.](docs/BOLLETTINO-EN.png)

**Who will govern tomorrow?** In any sandbox press **D → Government**. The forecast advances a copy of the game by one day, keeping pending orders. To see a handover, start [turni.cfg](scenari/turni.cfg) with seed 1994 and advance 42 days without orders.

![Day 43. The day 44 forecast shows the transition from military junta to civilian government.](docs/GOVERNO-EN.png)

At decision time the junta has 34% support and legitimacy stands at 28. The crisis has lasted eight days. With 66% civil support and the waiting period over, power changes hands even with a single pact. Legitimacy resets to 58 at the end of the day. Return to the map and advance one day to check the forecast against the Log. See [page 37 of the guide](manuali/edizione/Sao-Madrigal-EN.pdf#page=37).

**When does a council join?** Restart [Shifts](scenari/turni.cfg) with seed 1994 and advance 38 days without orders. On day 39 choose **D → Government → Councils**. On day 40 the council of Matto Hanmos can join voluntarily. It has no pact and meets all three numerical requirements.

![Day 40 in Matto Hanmos. Civil support 69%, services 61, tension 69.](docs/CONSIGLI-EN.png)

The government counts pacts before the meeting, so the national decision still uses zero. When the council joins, trust rises from 35 to 36. The day ends with one pact. Press **Esc** to return to tomorrow’s forecast. On day 40 **Councils** will show the day 50 meeting. See [page 49](manuali/edizione/Sao-Madrigal-EN.pdf#page=49).

**Can a pact survive a crisis?** Enable **New → Sandbox laboratory → Review**. To see two outcomes in one game, run [rinvio.cfg](scenari/rinvio.cfg) with seed 2001 and advance 62 days without orders. Choose **D → Government → Councils → Review**.

![Sierra Compos on day 63. The council will review the pact on day 66.](docs/RINVIO-EN.png)

In Sierra Compos tension rises from 83 to 89 and the council revokes the pact on day 66. Continue without orders until day 87. In Nueva Laguana tension is 92 but falls to 72 by day 90. With 81% civil support the council upholds the pact. See [page 50](manuali/edizione/Sao-Madrigal-EN.pdf#page=50).

**Does review keep pacts in force?** Use the same [scenario](scenari/rinvio.cfg) with seed 2001. Stop on day 86 after advancing 85 days without orders. Choose **D → Government → Councils → Review → Duration**. If a review is already open, wait until it ends before comparing rules.

![Days 87–96. Review gives ten pact-days, including three under review.](docs/DURATA-EN.png)

Both copies keep pending missions. With immediate revocation, day 96 ends with no pacts and 21 trust. With review, one pact survives and trust is 25. Try starting on day 62 as well. All three extra pact-days are spent waiting and both copies end with one pact. See [page 51](manuali/edizione/Sao-Madrigal-EN.pdf#page=51).

**How much of the gain survives the wait?** The [study of 32 paired games](docs/DURATA.md) follows 120 consecutive evenings without orders. Review adds 172 pact-days. After deducting 71 days under review, 101 remain. Five pairs account for the entire increase. In the other 27, pact-days outside review are unchanged.

The design target required at least 16 increases and a median gain of at least 10 days. Five increases and a median of zero fell short. Both rules produced the same form of government every evening in every pair. See [page 52](manuali/edizione/Sao-Madrigal-EN.pdf#page=52), the [counter](tests/sim_durata.cpp) and the [independent check](tests/qa_durata.cpp).

**What changes after a handover?** Restart [Shifts](scenari/turni.cfg) with seed 1994 and advance to day 82 without issuing orders. **D → Handovers** opens the junta’s return on day 75. Select **Older** to compare conditions before and after the shift to civilian government on day 44.

![Days 43, 44, 51 and 74. The table shows government, services, tension, displaced people and legitimacy.](docs/PASSAGGI-EN.png)

From day 43 to day 44, legitimacy rises from 29 to 58 while services stay at 47. Thirty days later, services stand at 41 and 496 people are displaced. The [history on page 38](manuali/edizione/Sao-Madrigal-EN.pdf#page=38) records these changes over time. The figures alone cannot establish whether the new government caused them.

**How can you respond to tension?** In the sandbox press **D → Response** for the selected district. To compare plans after the first handover, start [turni.cfg](scenari/turni.cfg) with seed 1994 and advance 43 days without orders. On day 44 choose **Highest tension**. San Valpraiso has a tension score of 87.

![The forecast for days 45 through 51 compares three plans in San Valpraiso.](docs/RISPOSTA-EN.png)

With no new orders, daily tension scores add up to 588. With **Mediation** the sum falls to 504, but final trust drops from 36 to 35. With **Relief** tension totals 546 and final services reach 52. Choose **Prepare mediation** or **Prepare relief** to inspect the details in Orders. Only **Confirm order** commits the agent and credits. Press **Esc** to cancel. See [page 39 of the guide](manuali/edizione/Sao-Madrigal-EN.pdf#page=39).

**Does mediation always ease tension?** In the district with the highest tension at the first handover, weekly tension fell in 23 of 32 games, stayed level in three and rose in six. The median difference was −58.5 point-days. The rule set in advance required at least 24 decreases and a median of −35 or less. The count fell one short.

On [page 40](manuali/edizione/Sao-Madrigal-EN.pdf#page=40) you can replay a case where tension falls on the final evening but rises over the week. The [mediation study](docs/MEDIAZIONE.md) lists all 96 alternatives. The [forecast program](tests/sim_mediazione.cpp) and [day-by-day check](tests/qa_mediazione.cpp) agree.

**Why does the displaced population rise from 8 to 24?** Start [Shifts](scenari/turni.cfg) with seed 37030 and advance 38 days without orders. On day 39 choose **D → Response → Highest tension → Movements**. Eight displaced people are in Morelos.

![Displaced people in Morelos from day 39 through day 46.](docs/MOVIMENTI-EN.png)

With no new orders the forecast stays at eight. With Mediation or Relief, 16 new displacement episodes begin in the district and the final count rises to 24. There are no transfers or returns in this case. [Page 41](manuali/edizione/Sao-Madrigal-EN.pdf#page=41) explains how to distinguish moves from the people involved. Press **Esc** to return to the comparison for the same district.

**Personal ties.** Click this option in New Game or use Tab and Enter. Classic mode is the default. With ties enabled, each resident and unit has two persistent contacts, a neighbour and a co-worker. Their imperfect reports and the trust placed in each source can shape opinions and decisions to return home after displacement. The map shows the active model. **Defaults** and **Campaign** turn ties off. Esc discards changes.

There are fifteen scenarios. `sao.cfg` starts the campaign. `crisi.cfg` and `legami.cfg` differ only in personal ties. `controllo.cfg` and `ospedale.cfg` isolate the effect of services in Carrillos. Run `./build/cintel --scenario scenari/legami.cfg` to explore personal ties. In custom files, `contacts=1` requires `sandbox=1`.

**Who hosts displaced people?** In the sandbox enable Personal ties, Households and Hosting. To replay [page 42](manuali/edizione/Sao-Madrigal-EN.pdf#page=42), start [ospitalita.cfg](scenari/ospitalita.cfg) with seed 1994 and advance 30 days without orders. On day 31 press **D → Hosting → Most guests**.

![The Santa Helena register shows six of fifteen active pairs.](docs/OSPITALITA-EN.png)

Joao Bravo hosts Mario Ramos. Joao’s need rises by two points and Mario’s falls by two. A household can offer one place for up to three days. Both people rest for two days after the stay. Use **← →** to browse active districts, **↑ ↓** to see more pairs and **Esc** to return to the Briefing.

**Who receives relief?** On day 31 Santa Helena has 15 guests and 16 displaced people. Select **Relief** in Hosting. The forecast tracks all 16 displaced people for seven days, even if they move elsewhere or return home.

![The forecast compares no new order with one relief mission for the same 16 people.](docs/SOCCORSI-OSPITI-EN.png)

In this game relief cuts the number of person-days with need above 68 from 112 to 64 out of 112. Mean need falls from 83.0 to 68.5. **Prepare relief** opens Orders. Only **Confirm order** commits the specialist and 9 credits. See [page 43](manuali/edizione/Sao-Madrigal-EN.pdf#page=43) for risk, duration and returns.

**How often does need fall?** In 32 games with Hosting enabled, we compared one relief order with no order in the district with the most guests on day 31. We followed the same displaced people for seven days, including those without a host. Mean need fell in 22 games, stayed level in ten and never rose. The median difference was −13.71 points. The rule required a median of −2 or less and at least 24 decreases. The count fell two short.

On [page 44](manuali/edizione/Sao-Madrigal-EN.pdf#page=44), the example from Carrillos shows how both need and returns can fall. The [relief study](docs/OSPITI.md) reports results from the [forecast program](tests/sim_ospiti.cpp) and [day-by-day check](tests/qa_ospiti.cpp). These 32 pairs of games describe how the simulation behaves.

**Who returns home and leaves again?** Start [ospitalita.cfg](scenari/ospitalita.cfg) with seed 38007. Advance 30 days without orders and select **D → Hosting → Most guests → Relief → Returns**. Miguel Guerra is the first of 17 displaced people in Los Verado. Both forecasts show him back home in Ometepe on day 34. On day 36 he is displaced again, in Santa Helena without a new order or in Estanchias Goucho with relief.

![Two forecasts for Miguel Guerra from day 31 to day 38. His return and renewed displacement appear on separate rows.](docs/RIENTRI-EN.png)

**Left and Right** change person. **Up** finds a return and **Down** finds a new displacement in either forecast. **Esc** returns to the comparison for the same district. Different destinations do not prove that the order caused the change. See [page 45](manuali/edizione/Sao-Madrigal-EN.pdf#page=45).

**When can a household host again?** In **New → Sandbox laboratory**, enable **Personal ties**, set **Households** to Observe or Influence and enable **Hosting → Load**. To replay [page 46](manuali/edizione/Sao-Madrigal-EN.pdf#page=46), start [carico.cfg](scenari/carico.cfg) with seed 1994 and advance 30 days without orders. Choose **D → Hosting → Load → Most blocked**.

![In Iguala load blocks 12 of 15 households from making an offer. The bar shows tomorrow’s load.](docs/CARICO-EN.png)

On day 31 two households in Iguala host guests, 12 have an offer blocked by load and one has no eligible member. A load of 4 or more yesterday blocks new offers today. Eligible stays can continue. Hosting adds 2 to tomorrow’s load. A day without a guest removes 1. These are game assumptions. Compare [ospitalita.cfg](scenari/ospitalita.cfg) at the same seed and orders to see what happens with this rule disabled.

**Do more blocked offers mean more people without hosts?** In Iguala on day 31, choose **Support** from **Load**. The forecast for days 32 to 38 shows 56 blocked household-days with one relief order, up from 43 with no new order. Over the same period, 78 out of 120 displaced person-days are spent without a host, down from 80. The forecast counts the people present in the district each evening.

![Forecast for Iguala. With relief, the total need of displaced people falls from 8,504 to 6,627 points.](docs/SOSTEGNO-EN.png)

From **Totals**, press **Right** for the first evening or **Left** for the last. **Prepare relief** opens Orders. Only **Confirm order** commits Mar Matos and 9 credits. These results apply to this game. See the day 36 example on [page 47](manuali/edizione/Sao-Madrigal-EN.pdf#page=47).

**Does relief reduce days without a host?** In [32 pairs of games](docs/SOSTEGNO.md) we compared one relief order with no new order in the district with the most blocked offers on day 31. We counted the displaced people present each evening for seven days. Person-days without a host fell in 17 pairs, stayed level in 10 and rose in 5. The median difference was −1 day. The rule required at least 24 decreases and a median of −7 or less. Neither direction met its threshold.

The total fell from 2,903 to 2,612 person-days, yet in Carrillos the count rose from 26 to 66. The population changes and the measure does not count refused requests. See [page 48](manuali/edizione/Sao-Madrigal-EN.pdf#page=48) and the programs comparing [forecasts](tests/sim_sostegno.cpp) with [played games](tests/qa_sostegno.cpp).

**Households.** Enable **Personal ties** to reveal the selector. Click it or use Tab and Enter to cycle from **Off** to **Observe**, **Influence** and back to **Off**. Each simulated household groups two to four civilians with the same home district. The model assumes no family relationship.

Compare [nuclei-controllo.cfg](scenari/nuclei-controllo.cfg) and [nuclei.cfg](scenari/nuclei.cfg) with the same seed and orders. In **People → Ties**, the Households row shows the signal for the latest return decision, separate from the contacts’ contribution. **Observe** only measures it. **Influence** applies it in percentage points to the chance of returning home when local conditions allow.

**Who influenced Fabio’s return?** Run `nuclei.cfg` with seed 1994 and let 60 days pass without orders. In Santa Helena press **P**, select Fabio Cruz in the second row on page two and open **Household**. Yesterday Fabio was displaced in Los Verado. Eva was home and contributed +4 percentage points. Carmen was in another shelter and contributed zero. Today Fabio is back home. In `nuclei-controllo.cfg` the signal is the same, but on day 61 Fabio is still in Los Verado. Advance two more days in both games. On day 63 Fabio returns home in the control run. Under Influence he flees to Los Verado again. **Journeys** shows the two separate episodes.

![Fabio’s household. The panel compares days 60 and 61 and shows each person’s location and displacement status separately.](docs/NUCLEO-EN.png)

**Household** appears in a member’s profile. **Profile**, Esc or a right-click returns you to the same person. F5 saves in the active slot. F9 loads the game and reopens the map.

**Does Fabio’s return reunite his household?** On day 61 Carmen is still in Ometepe. The household remains separated. To measure this across the island, start `nuclei.cfg` and choose **B → Separations** on day 1. Select **Displacement** to return to the first table. Both views use the same four simulations.

![Separations from day 2 to day 31. Under Observe, 441 households spend 2,751 of 13,230 household-days apart.](docs/SEPARAZIONI-EN.png)

Each household counts once per evening. Members living in different districts count as separated. Commuters count at home unless displaced. Reuniting in a shared shelter ends the separation even when displacement continues.

To export a 90-day comparison run `./build/cintel --lang en --scenario scenari/nuclei.cfg --days 90 --separations 1 --csv results.csv`. The number after `--separations` selects how many consecutive seeds to run. This option requires **Households** to be enabled and is an alternative to `--compare`.

**How much does the seed matter?** In our first eight test worlds (1994–2001), with no orders, household influence always reduced the time spent apart. We then selected 32 more seeds before looking at their results. The share of time spent apart fell in 16 worlds, stayed the same in four and rose in 12. The median difference was −0.0013 percentage points, ranging from −1.27 to +0.73. The initial result depended heavily on the starting conditions.

To repeat the 90-day test with both scenarios, use `--seed 32001 --separations 32` and give each CSV a different name. Match the observation policy rows by seed. Divide `separated_days` by `household_days` in each world, then subtract the Observe share from the Influence share.

**Where will Juan Ferro go?** Start `nuclei.cfg` with seed 1994. On day 1 select Santa Helena and choose **P → Juan Ferro → Forecast**. The patrol prefers Ometepe. Its roll of 64 falls below the threshold of 93, so Juan follows that preference. Return to the map and advance one day without issuing new orders. You will find Juan in Ometepe.

![Day 2 forecast for Juan Ferro. Ometepe scores 9 points more than Santa Helena.](docs/PREVISIONE-EN.png)

The panel works in every sandbox, even with ties and households disabled. It runs one day on a copy with pending orders included. The character receives none of this information. New orders may change the outcome.

**What changes with Deployment?** Repeat the test with [presidi.cfg](scenari/presidi.cfg), keeping the seed and orders the same. Another police unit is already in Ometepe. Its score falls from 55 to 51. A lead of exactly five points over Santa Helena is too small to change the preference. The roll stays at 64 and Juan remains in Santa Helena.

![With Deployment enabled the forecast shows other units, penalties and net scores separately.](docs/PRESIDI-EN.png)

Enable **Deployment** in **New → Sandbox laboratory**, even with ties and households disabled. It changes how police and garrisons choose their destinations. Emergencies waive the penalties. Selecting **Campaign** or **Defaults** switches it off.

**When do services fall below 40?** Start `presidi.cfg` with seed 1994. On day 1 select Nueva Laguana and press **I → Continuity**. The first column represents tomorrow. Over the next 30 days, services fall below 40 twice, on days 2 and 31. Day 3 scores exactly 40 and breaks the run.

![Service continuity in Nueva Laguana. Boxes distinguish the two days below the threshold from the three without police or garrisons.](docs/CONTINUITA-EN.png)

The panel works in every sandbox. Use the left and right arrows to inspect other districts in the same simulation with pending orders included and no new interventions. Esc returns to the original district. Unit presence does not measure service quality.

**Read one day in large print.** Click the tenth column or press Up ten times. On day 11, ten days after the starting date, services score 50 even though both police and garrisons are absent. Up moves forward one day and Down moves back. Left and Right change districts while keeping the date. Choose **Notes** or press **N** to return to the legend.

![Large-print view of Nueva Laguana. A border and triangle mark the column for day 11.](docs/LETTURA-EN.png)

Read the [full Deployment study](docs/ESPERIMENTO.md) for the methods, results and limitations of the comparison across 32 pairs of games.

**Trace a report.** Start `legami.cfg` and let 60 days pass without issuing orders. On day 61, select Los Verado, press **P** to open **People** and choose **Fabio Cruz → Ties**. His neighbour and co-worker, both in Santa Helena, report yesterday's impressions today. They estimate support for the civilian movement at 35% and 36%. The signal shaping Fabio's opinion rises by 8 points. His chance of returning home, if local conditions allow, falls by 10 percentage points.

![Fabio Cruz in Los Verado sees reports from Miguel Lemos and Julia Sosa along with his trust in each source.](docs/LEGAMI-EN.png)

Select a source's name to follow their ties, even in another district. **Profile** shows their details. **Back**, Esc or a right-click returns you to the previous person and page. Three days after receipt a report expires. It remains visible and stops contributing to the opinion signal.

**What will Fabio hear tomorrow?** On day 61 open **Ties → Listening**. The sandbox simulates the next update on a copy of the game. On day 62 Miguel sends a new estimate of 34%. Fabio still uses Julia’s 36% estimate received on day 61. The weights sum to +3,732 and the opinion signal is +5. Contacts reduce the chance of returning home by 6 percentage points when a return is possible.

![Fabio Cruz’s Listening panel. The dates distinguish Miguel’s new report from Julia’s earlier message.](docs/ASCOLTO-EN.png)

Sources report their perceptions. Fabio’s trust does not measure accuracy. Districts show each source’s current location. Choose **Ties** or press Esc to return.

**Where did the reports come from?** Repeat the test with [provenienza.cfg](scenari/provenienza.cfg) and seed 1994. After 60 days without orders select Los Verado and open **P → Fabio Cruz → Ties → Listening → Origins**. The panel shows the latest reports received by day 61. Both sources were in Santa Helena while Fabio was in Los Verado. Familiarity is −4 for both. When calculating the opinion signal, trust in Miguel is adjusted from 72 to 60 and trust in Julia from 63 to 51.

![Origins on day 61. The panel distinguishes each source’s location at dispatch from their current district.](docs/PROVENIENZA-EN.png)

Choose **Listening** or press Esc to return to the forecast for day 62. The projected signal is +4. Remembered proximity affects how much weight reports carry without guaranteeing accuracy. Turn on **Origins** in **New → Sandbox laboratory** after enabling **Personal ties**.

**Who bears the cost of helping?** In the sandbox enable **Personal ties** and **Mutual aid**, or start [mutuo.cfg](scenari/mutuo.cfg) with seed 1994. Advance one day without orders. On day 2 select Los Verado, press **P** and open **Mar Marin → Mutual aid**.

![In Los Verado, Mar Marin’s need falls from 71 to 67 and Luis Luiz’s need rises from 50 to 54.](docs/MUTUO-EN.png)

After movement, Mar’s need stands at 71. Her neighbour Pedro is in Santa Helena, so he cannot help. Her co-worker Luis is in Los Verado with her. Giving raises his need from 50 to 54 and lowers Mar’s to 67. Their total stays at 121. Compare the same day in [legami.cfg](scenari/legami.cfg), where exchanges are disabled.

**Who keeps services running?** From day 2 in the sandbox, select a district and open **I → Local work**. With [provenienza.cfg](scenari/provenienza.cfg), seed 1994 and 60 days without orders, seven health workers are in Los Verado. Three contribute to services. The +3 term enters the formula alongside other factors.

![Los Verado on day 61. Luisa Prado is one of three active health workers and Teresa Bravo is on guard.](docs/LAVORO-EN.png)

Select Luisa and open **Day plan** to follow her next decision. Press **Esc** twice to return to the table. Use the left and right arrow keys to compare all districts.

**Who covers a relief shift?** In the sandbox enable **Personal ties → Shifts**. To reproduce the example, start [turni.cfg](scenari/turni.cfg) with seed 1994 and advance 36 days without orders. Select Marsala and open **I → Local work → Shifts**.

![Doctor Juan Lira moves from Los Melinos to Marsala on day 37.](docs/TURNI-EN.png)

Los Melinos has six active health workers left out of seven. Marsala goes from one to two. The services contribution is capped at four points per district, so Los Melinos keeps its +4. Juan is eligible for another shift from day 40. Compare the same day in [provenienza.cfg](scenari/provenienza.cfg) with shifts disabled.

**Which district should get relief?** From Juan Lira’s shift select **Compare relief**. Three copies of the game retain the same commitments and run through days 38–44. The first adds no new orders. The others each add one 9-credit Relief order, either in Los Melinos or in Marsala. You can inspect the impact on both districts without spending your credits.

![Three choices on day 37. Both tables show final services and person-days below the threshold for each group.](docs/SOCCORSI-EN.png)

Sending relief to Marsala brings its final services score to 53, up from 46 with no new order. Both scenarios have two days below 45. On those days, displaced people account for 28 person-days instead of 26 and everyone else for 45 instead of 33. A person present on both days counts twice.

**Do shifts reduce the share of days displaced people spend with services below 45?** Across 32 pairs of games played for 90 days without orders, the share fell in 18 pairs, stayed level in one and rose in 13. The median drop was 0.083787 percentage points. **The result missed the preset criterion** of at least 24 decreases and a median drop of at least 0.10 points.

Pooling all games gives a small decrease from 38.77265% to 38.76469%. Yet displaced person-days below the threshold rose from 369,501 out of 952,994 to 369,793 out of 953,943. [Page 36 of the guide](manuali/edizione/Sao-Madrigal-EN.pdf#page=36) explains the changing denominator. See the [64-world study](docs/ASSISTENZA.md), the [district count](tests/sim_assistenza.cpp) and the [person-by-person check](tests/qa_assistenza.cpp).

**How many requests go unmet?** Still on day 2 of [mutuo.cfg](scenari/mutuo.cfg), return to the map, select Los Verado and open **I → Requests**. The only request today was met. Below the daily totals, compare the next seven days with and without a new Relief order.

![In Los Verado from day 3 to day 9, unmet requests fall from 10 person-days to zero in the copy with Relief.](docs/RICHIESTE-EN.png)

With seed 1994 and no new orders, the forecast shows 10 person-days with unmet requests and 10 with final need above 68. Both drop to zero in the copy with a 9-credit order. The comparison leaves your funds and agents untouched. Browse districts with the arrow keys and press **Esc** to return to Local status for Los Verado.

**Does mutual aid reduce days of high need?** We compared 32 pairs of games over 90 days without orders, using seeds 35001 through 35032. Each evening we counted civilians whose need remained above 68 after exchanges. Out of 3,744,000 civilian person-days per scenario, the total fell from 1,107,707 with Ties to 1,096,587 with Mutual aid, **a decrease of 11,120**.

The share fell in 23 pairs and rose in 9. The median drop of 0.210 percentage points cleared the preset threshold of 0.10, but the rule required at least 24 decreases. **The result missed the criterion by one pair.** Compare seeds 35017 and 35006 on [page 32 of the guide](manuali/edizione/Sao-Madrigal-EN.pdf#page=32) for two contrasting outcomes. The [full mutual aid study](docs/SOLIDARIETA.md) explains how to repeat the counts and distinguish the 8,635 immediate drops to 68 or below from effects on later days.

**What will Fabio do tomorrow?** On day 61 of `provenienza.cfg` with seed 1994 and no orders, select Los Verado and open **P → Fabio Cruz → Day plan**. The panel simulates the next day on a copy of the game with pending orders included. The picture shows the projected destination.

![Fabio Cruz’s day plan. He stays in shelter in Los Verado on day 62. His roll of 87 exceeds the assisted return threshold of 32.](docs/GIORNATA-EN.png)

After 41 days in shelter Fabio qualifies for help returning home, but his roll of 87 exceeds the threshold of 32. The forecast for day 62 is **In shelter**. Press **Esc** to return to the profile. Advance one day without orders and reopen the panel. For day 63 the roll is 5, below the new threshold of 30. This time Fabio returns to Santa Helena.

**Has the source moved?** Restart `provenienza.cfg` with seed 1994 and advance two days without orders. In Carrillos press **P**, find **Ariel Dominguez** on page three, row nine and choose **Ties → Listening → Origins → Trace**. Ariel’s neighbour Andres Serra estimated support at 65% on day 1. His report, received in Carrillos on day 2, is still in use on day 3. Andres is now in Tapajos.

![Trace on day 3. Marker 1 shows Carrillos and marker 2 shows Tapajos.](docs/TRACCIA-EN.png)

Press **Right** to switch to co-worker Jorge Lima. All four locations coincide in Carrillos. **Esc** returns to Origins. The map shows recorded locations. Routes between them remain unknown.

**How much does familiarity matter?** The [study of familiarity and opinion](docs/NOTIZIE.md) compares **Ties** and **Origins** across 32 pairs of games. For 90 days it measures the gap between individual opinion and support in the current district for each of 1,300 civilians. Use the [replication commands](docs/AVVIO.md#replica-notizie) to produce the files, then check whether they match.

```sh
cmp build/notizie/design/notizie.csv build/notizie/qa/notizie.csv
```

**How long does displacement last?** Choose **Profile → Journeys** to view each civilian’s last four episodes. Fabio leaves Santa Helena on day 21. By day 61 he has spent 41 days in Los Verado. Advance two more days without orders and find him on the second page of **People** in Santa Helena. He returns on day 63 after 42 days away. The count excludes the day of return.

![Fabio Cruz on day 61. Journeys shows his departure from Santa Helena on day 21 and his shelter in Los Verado.](docs/PERCORSI-EN.png)

Choose **Profile**, press Esc or right-click to go back to the same person and keep your history of visited sources. When you load an SAO_4 save, records start on the day of loading. For an ongoing episode the game can recover the departure date and shelter. The place of departure remains unknown.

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
