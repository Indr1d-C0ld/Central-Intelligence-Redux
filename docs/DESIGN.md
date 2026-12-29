# Sao Madrigal · Progetto di gioco

L'edizione nativa scrive salvataggi nei formati SAO_3, SAO_5, SAO_6, SAO_7, SAO_8, SAO_9, SAO_10, SAO_11, SAO_12, SAO_13 e SAO_14. Il formato dipende dalle [opzioni attive](SIMULAZIONE.md). I dati di campagna provengono dal disco fornito. I numeri del modello sono parametri ludici. La simulazione permette di confrontare ipotesi all'interno dello stesso sistema di regole.

## Il mandato

Una giunta appena insediata gode di consenso popolare. Il petrolio e la chimica sostengono l'economia e attraggono interessi esteri. Il rivale guida l'opposizione da Nueva Laguana. Il giocatore dirige tre reparti e deve ottenere un mandato politico per il passaggio di potere. Il successo dipende anche dalle condizioni in cui lascia l'isola.

| Riscontro sul disco | Scelta per questa edizione |
|---|---|
| Manuale, pp. 2–3. Golpe, contratti, isola di Sao Madrigal, rivale e tre classi | Stessa premessa, nomi individuali sintetici, classe 1 difficile, 2 media, 3 facile. La classe modifica opinioni di partenza, legittimità e fiducia |
| Manuale, pp. 3–5. Uno specialista e otto agenti per reparto | Tre specialisti e 24 agenti. Ordini simultanei anche fra reparti. Le competenze incidono su durata e rischio. Arresto e ferite sono temporanei |
| Manuale, pp. 7–11. Civili, funzionari, truppe, studenti, ribelli, lavoro e residenza | 1.360 persone di riferimento, 26 centri collegati, memoria individuale, sfollamento, coprifuoco e servizi. Gli agenti del giocatore sono una rosa separata |
| Tabelle dei luoghi e DICT.DAT | Parlamento a Santa Helena, Consiglio regionale a Carrillos, Palazzo a Estanchias Goucho, quartier generale a Nueva Laguana. I centri sono proiettati dai centroidi storici |
| Codice DOS, aggregazione ogni sei ore per casa e lavoro | Indice alternativo per sede sul campione moderno di individui. L'orologio giocabile avanza di un giorno |
| Manuale e testi delle missioni | Ritorno del rivale al Palazzo, osservazione, incontri, propaganda e scioperi. Estensioni con voto anticipato, patti, contratti, aiuti, sostituzione del governo e prosecuzione libera |

Dal manuale e dai dati del disco DOS derivano l’ambientazione e le posizioni relative dei centri. Vedi le [coordinate della carta](../sim/luoghi.inc) e le [regole del modello](../sim/sim.cpp). Le soglie, i prezzi, il comportamento delle persone e gli eventi qui descritti sono specifici della nuova edizione.

## Dal primo rapporto al cambio di governo

1. Si parte in pausa. A livello locale il giocatore riceve stime, mentre il laboratorio espone i dati esatti. Conviene guardare i luoghi, leggere i dispacci e decidere se ottenere una fonte più affidabile.
2. Si selezionano distretto, ordine e agente. La conferma impegna subito il costo e riserva quella persona. Il tempo resta fermo finché il giocatore lo fa avanzare.
3. Al cambio del giorno si risolvono gli ordini in scadenza, poi gli effetti differiti, le decisioni delle persone, i mutamenti distrettuali e infine le istituzioni. La cronaca e lo storico conservano la giornata.
4. Si bilanciano consenso all'opposizione originaria, fiducia del rivale e benessere. Ridurre il disagio può consolidare il potere in carica. Il passaggio di governo non azzera danni, agenti, persone o contratti.
5. Il dossier registra il primo esito raggiunto. Il calendario continua dopo vittoria o scadenza. In laboratorio il mandato è sospeso e il confronto lascia intatta la partita.

### Matrice degli esiti e delle transizioni

| Evento | Condizioni | Conseguenza |
|---|---|---|
| Mandato per il Palazzo | Specialista, Estanchias Goucho, almeno 6 patti, 50% di consenso nazionale, fiducia 55. Controllo sia all'avvio sia alla risoluzione | In caso di successo il rivale entra in carica |
| Elezioni anticipate | Giorno multiplo di 30, consenso del governo sotto 45, almeno 8 patti, fiducia almeno 60 | Alternanza istituzionale. Vale anche dopo il primo cambio |
| Crisi del governo | Per 8 giorni, legittimità sotto 33 oppure consenso al potere sotto 36. Devono essere passati più di 30 giorni dal precedente cambio. Sotto la giunta occorre anche il 57% di sostegno al rivale oppure 3 patti e fiducia 45 | Alternanza. Il ritorno della giunta sottrae 14 punti alla fiducia. Il calendario elettorale e il Palazzo seguono regole proprie |
| Vittoria di campagna | Governo civile per 10 giorni consecutivi dopo l'insediamento con legittimità e servizi almeno a 35, fiducia almeno 45 e 3 patti attivi | Si registra la vittoria. Una crisi successiva può ancora cambiare il governo |
| Mandato scaduto | Alla fine del giorno di scadenza manca la vittoria. Il valore predefinito è 120 | Si registra la sconfitta. Si può proseguire senza alterare l'esito |
| Laboratorio | Senza scadenza | Nessuna vittoria o sconfitta, stesse transizioni e reazioni |

Il consenso è riferito sempre allo schieramento civile originario, anche quando governa. La legittimità è del governo in carica. Il dossier riporta presidente e rivale attuali. La fiducia misura il rapporto con il movimento civile.

## Ordini

Il costo è in crediti. I giorni sono tempi base. Si aggiunge un giorno per ciascuna condizione tra lunga distanza, reparto non indicato e coprifuoco a destinazione. L'osservazione è trasversale. Il rischio effettivo si ottiene dal rischio base, dal reparto, dalla competenza, dall'esposizione, dalla tensione, dall'intelligence, dalla repressione e dal coprifuoco. Il valore mostrato è quello usato al momento dell'ordine, limitato tra 2% e 85%. Un impegno già preso sulla stessa operazione nello stesso centro impedisce la duplicazione.

| Azione | Reparto | Crediti | Giorni | Rischio base | Requisiti particolari e conseguenze |
|---|---|---:|---:|---:|---|
| Osservazione | Tutti | 3 | 1 | 7% | Porta a 100 le informazioni distrettuali, che decadono di un punto al giorno. Aggiunge tre livelli di conoscenza sui presenti |
| Patto civico | Politica | 12 | 3 | 16% | Serve un distretto senza patto. Aumenta fiducia e sostegno locale. Le crisi possono sciogliere l'accordo |
| Radio libera | Propaganda | 8 | 2 | 16% | Favorisce l'opposizione originaria, anche nei centri adiacenti, e aumenta la tensione locale |
| Soccorsi | Militare | 9 | 2 | 10% | Rifornisce la zona e sostiene gli ospedali per nove aggiornamenti. Favorisce il rientro degli sfollati |
| Verifica fonti | Propaganda | 5 | 1 | 8% | Riduce le voci e aumenta l'informazione del distretto |
| Mediazione | Politica | 7 | 2 | 12% | Interrompe sciopero e coprifuoco, riduce la tensione. Costa un punto di fiducia |
| Sciopero | Propaganda | 7 | 3 | 24% | Ferma produzione e consegne per sette aggiornamenti. Erode il consenso al potere, danneggia i servizi |
| Voci coperte | Propaganda | 5 | 1 | 26% | La spinta iniziale al consenso civile dura da cinque a dieci giorni. Una smentita può distruggere un patto, causare sfiducia e tensione |
| Presidio | Militare | 9 | 3 | 18% | Per dodici aggiornamenti limita i danni e influenza le pattuglie. Se il consenso è sotto 45 crea attrito all'arrivo |
| Incontro | Politica | 8 | 2 | 10% | Solo a Nueva Laguana. Rafforza la fiducia del movimento civile |
| Palazzo | Militare | 18 | 4 | 22% | Solo specialisti. Servono i requisiti della matrice. Eventi concomitanti possono annullare il mandato |
| Ricostruzione | Militare | 12 | 3 | 10% | Richiede e consuma 15 di scorte locali. Se mancano alla consegna il cantiere si ferma. Riduce danni e ripristina servizi |
| Patto con la Cina | Politica | 10 | 3 | 15% | Parlamento di Santa Helena. Credito di 30, maggiori forniture, sostegno alla giunta, aumento delle voci |
| Patto occidentale | Politica | 10 | 3 | 18% | Stesso Parlamento. Credito di 20, sostegno allo schieramento civile, meno voci, maggiori costi delle forniture |

I contratti durano venti aggiornamenti e si escludono a vicenda. La dipendenza aumenta di 35 punti per contratto con lo stesso partner e diminuisce lentamente in assenza di accordo. Il cambio di partner riduce di otto punti la legittimità. Alla scadenza, se la dipendenza ha raggiunto 60, i centri perdono 18 di scorte e 9 di servizi, il governo 11 di legittimità. Il valore con segno e i giorni residui sono consultabili in Andamento.

I fondi ricevono due crediti quotidiani e nei giorni multipli di sette un'altra quota di sette più la decina intera della fiducia. Le missioni fallite causano tensione e perdita di fonti. Un agente esposto può finire in arresto per quattordici giorni. Negli altri casi riposa tre giorni al rifugio o sette per ferite. L'esposizione scende di due nei giorni senza missione.

## Popolazione, istituzioni e incertezza

- **Memoria.** Ogni persona conserva casa, lavoro, posizione, occupazione, appartenenza, iniziativa, inclinazione iniziale, bisogni, paura, opinione dell'ambiente e ricordo. Gli sfollamenti e i coprifuoco lasciano tracce positive nell'indice del torto percepito. Gli aiuti lo riducono. La memoria tende lentamente a zero.
- **Reti.** I centri sono collegati alle tre località più vicine con archi reciproci. Merci, tensione e voci usano il quadro della sera precedente. I lavoratori dei trasporti, il personale sanitario, le redazioni e gli studenti contribuiscono a indicatori distinti. I turni di lavoro e il riposo sono aggregati a giorno.
- **Decisioni.** Pattuglie e ribelli confrontano il centro con i vicini. Le prime reagiscono a scioperi e crisi, i secondi cercano rifornimenti e adesioni. Gli sfollati valutano servizi, scorte e affollamento. Il rientro dipende dalla situazione domestica e dagli aiuti. Le riserve regionali intervengono periodicamente se i servizi scendono sotto 27.
- **Politica.** La giunta emette bollettini, le amministrazioni locali possono aderire spontaneamente alla coalizione. I rapporti con le potenze estere passano per contratti e shock commerciali. Il titolare del governo si muove fra Parlamento e Palazzo.
- **Conoscenza.** Il modello distingue dato effettivo, stima del giocatore e opinione individuale. Una stima rimane coerente per più consultazioni. Il margine si amplia con le voci e diminuisce con la qualità delle fonti. I profili completi richiedono tre gradi su cinque. Il laboratorio rivela i valori effettivi. Le politiche automatiche possono consultarli per il confronto.

## Bilanciamento misurato

Tre serie di 240 campagne. Venti semi consecutivi da 1994 a 2013, tre classi e quattro politiche, 119 avanzamenti dal giorno 1. Restano invariati tutti gli altri parametri di campagna. Le vittorie sono esiti già registrati. I valori medi fotografano il giorno 120, anche quando il governo è cambiato dopo la vittoria.

| Classe | Crisi | Vittorie osservazione | Soccorsi | Opposizione | Pressione | Consenso finale con opposizione | Servizi con opposizione |
|---|---:|---:|---:|---:|---:|---:|---:|
| 1 difficile | 45 | 0 | 0 | 8 | 0 | 47,4 | 65,6 |
| 2 media | 45 | 0 | 0 | 13 | 0 | 51,8 | 68,5 |
| 3 facile | 45 | 0 | 0 | 20 | 0 | 62,9 | 69,7 |
| 1 difficile | 85 | 0 | 0 | 18 | 0 | 46,0 | 38,0 |
| 2 media | 85 | 0 | 0 | 20 | 0 | 42,2 | 38,4 |
| 3 facile | 85 | 6 | 3 | 20 | 0 | 43,2 | 39,0 |
| 1 difficile | 100 | 0 | 0 | 1 | 0 | 18,5 | 32,9 |
| 2 media | 100 | 0 | 0 | 1 | 0 | 26,1 | 32,6 |
| 3 facile | 100 | 0 | 0 | 0 | 0 | 40,8 | 33,0 |

La crisi può temporaneamente favorire un cambio di potere e rendere più difficile governare in seguito. Con crisi 85 e classe 2, i soccorsi riducono gli sfollati medi da 447 a 353. La pressione ne lascia 482. Le elezioni o una crisi possono portare al governo il rivale anche senza ordini. La modalità facile permette in alcuni semi una vittoria per azione autonoma dei consigli.

Le prove preliminari mostravano due difetti. In classe 1 l'opposizione non riusciva a conquistare un mandato. Nelle crisi gravi bastava alternare il governo anche quando nessun servizio funzionava. Le correzioni hanno differenziato gli effetti commerciali e la diffusione del consenso, richiesto una base politica e istituzionale stabile per dieci giorni, introdotto assistenza regionale, limiti all'accoglienza e criteri di ritorno.

I dati sono in [serie ordinaria](../tests/sim_balance_45.csv), [crisi grave](../tests/sim_balance_85.csv) e [crisi estrema](../tests/sim_balance_100.csv). Queste politiche automatiche sono confronti fra strategie con obiettivi differenti. Il successo politico favorisce la strategia che persegue quel mandato. I servizi e gli sfollati misurano il costo sociale.

### Verifica della difficoltà su 64 nuovi semi

Per valutare la tenuta dell'ordine di difficoltà abbiamo fissato in anticipo il blocco 26001–26064. Sono 384 campagne con [parametri ordinari](../scenari/sao.cfg), crisi 45. Per ogni seme e classe si duplica il mondo iniziale e si eseguono separatamente le politiche Osservazione, senza ordini, e Opposizione tramite `ci::simulate` in [sim.cpp](../sim/sim.cpp). Si avanza un giorno alla volta. Il primo esito resta registrato e le due condotte proseguono fino al giorno 120 per confrontare lo stesso periodo.

| Classe | Vittorie Opposizione | Scadenze | Giorno mediano di vittoria | Avanzamenti medi fino all'esito | Governo civile al giorno 120 |
|---|---:|---:|---:|---:|---:|
| 1 difficile | 20/64 | 44 | 88,5 | 109,23 | 25/64 |
| 2 media | 50/64 | 14 | 76 | 84,47 | 54/64 |
| 3 facile | 62/64 | 2 | 49,5 | 54,56 | 62/64 |

La mediana riguarda soltanto le vittorie. La durata media include anche le sconfitte. Dal giorno 1 alla scadenza passano 119 aggiornamenti. In Osservazione tutte le 192 campagne scadono senza cambi di governo. Il seme 26026 in classe 1 mostra che si può vincere il giorno 120. Con 26043 in classe 1 la vittoria al giorno 99 resta registrata anche dopo il ritorno della giunta.

La classe 2 aggiunge 30 vittorie rispetto alla 1 sugli stessi semi. Passando dalla 2 alla 3 si guadagnano 13 vittorie e se ne perde una. Con 26007 il governo civile si insedia il giorno 107 in classe 2 e vince il 117. In classe 3 il consenso raggiunge 59 al termine, ma il governo rimane in carica per tutta la partita. L'ordine medio delle difficoltà ammette eccezioni individuali.

Le coppie seguenti riportano le medie di **Opposizione / Osservazione**. I primi tre indicatori sono al giorno 120. L'ultima colonna somma gli sfollati presenti nei giorni 2–120 di ciascuna campagna e poi calcola la media sul gruppo.

| Classe | Consenso | Servizi | Tensione | Giorni-persona di sfollamento |
|---|---:|---:|---:|---:|
| 1 difficile | 46,59 / 26,92 | 66,19 / 69,02 | 37,00 / 35,03 | 26,50 / 29,22 |
| 2 media | 52,69 / 35,23 | 68,48 / 69,02 | 35,06 / 35,03 | 21,33 / 33,72 |
| 3 facile | 65,09 / 49,19 | 69,45 / 69,02 | 34,16 / 35,02 | 7,80 / 40,09 |

In classe 1 Opposizione lascia servizi inferiori in 51 coppie su 64. La media degli sfollamenti va interpretata con cautela. Sempre in classe 1 una sola coppia migliora, 60 restano pari e tre peggiorano. In ciascuna classe almeno 60 coppie su 64 segnano lo stesso numero di giorni-persona. Sarebbe utile ripetere la misura in scenari con sfollamenti più frequenti.

Il divario di 30 vittorie fra le prime due classi e i 62 successi in facile suggeriscono di verificare con giocatori la progressione fra livelli prima di modificare le regole. L'automa usa tre specialisti e conosce i valori effettivi. Una persona dispone di più agenti, legge stime locali e può adattare la propria strategia. Questi risultati descrivono l'automa e il campione scelto.

#### Ripetere le 384 campagne

Dalla radice dei sorgenti, su Linux, usa un compilatore C++20 e Python 3.10 o successivo con la sola libreria standard. La prova è offline. Il [simulatore di prova](../tests/sim_campagne.cpp) legge `scenari/sao.cfg`, verifica calendario ed esiti e scrive i dati nella cartella temporanea. Il [riepilogo](../tests/sim_campagne.py) controlla che siano presenti tutte le 384 campagne e confronta le coppie per seme.

```sh
prova=$(mktemp -d)
g++ -std=c++20 -O2 -Wall -Wextra -Wpedantic -Isim tests/sim_campagne.cpp sim/sim.cpp sim/io.cpp -o "$prova/sim_campagne"
"$prova/sim_campagne" > "$prova/campagne.csv"
python3 tests/sim_campagne.py "$prova/campagne.csv"
```

La colonna `giorno_esito` indica il primo verdetto e `passi_esito` gli avanzamenti fino a quel momento. Il valore `civile` descrive chi governa al giorno 120, con 1 per il movimento civile e 0 per la giunta. Nel riepilogo, i tre conteggi fra parentesi indicano quante differenze risultano negative, nulle e positive.

## Limiti e prossime verifiche

Le sedi sono sintetiche, le attività quotidiane aggregate, i percorsi a scala distrettuale. Le relazioni internazionali si riducono a concessioni, bollettini e shock. I nomi delle persone sono generati. Le formule hanno scopo ludico e i test misurano la sensibilità interna. Le prossime verifiche più utili sono separare la continuità del governo dalla qualità del mandato, confrontare più regole di campionamento delle sedi e valutare quanto la densità del campione condizioni il movimento della popolazione.

## Esempio verificato di modifica locale

La coppia [controllo](../scenari/controllo.cfg) e [crisi ospedaliera](../scenari/ospedale.cfg) cambia un solo parametro. Il valore di partenza dei servizi a Carrillos scende da 75 a 15. Tutte le altre condizioni generate sono condivise, salvo le conseguenze dirette sui bisogni. Il laboratorio rivela i valori effettivi. La seguente prova usa il seme 1994 e nessun ordine.

| Giorno | Servizi locali controllo / crisi | Tensione locale controllo / crisi | Consenso locale controllo / crisi | Servizi nazionali controllo / crisi |
|---:|---:|---:|---:|---:|
| 1 | 75 / 15 | 34 / 34 | 48 / 48 | 58 / 56 |
| 8 | 69 / 29 | 33 / 51 | 55 / 51 | 66 / 65 |
| 31 | 71 / 66 | 37 / 36 | 50 / 47 | 71 / 70 |

La differenza locale emerge più chiaramente durante la prima settimana. La media nazionale nasconde gran parte della distanza. Si può ripetere la prova a parità di seme e cambiare la politica, oppure mantenere la politica e variare il seme. Questo confronto descrive l'algoritmo di Sao Madrigal. Un ospedale reale richiederebbe parametri ed evidenze propri.

## Variante sperimentale dei legami personali

Nel laboratorio si può scegliere se ciascun individuo ascolta soltanto gli indicatori locali del modello classico oppure anche due persone precise. La domanda è se una variazione della circolazione di notizie può cambiare la durata degli sfollamenti a parità di situazione iniziale. È un'estensione del gioco. Le relazioni sono generate e i coefficienti sono ipotesi ludiche.

### Ricezione e fiducia

Ogni persona, comprese le unità, ha due contatti distinti. Un vicino condivide la zona di casa e un collega la zona di lavoro. I contatti rimangono gli stessi dopo trasferimenti e crisi. Un legame può essere unilaterale. La fiducia iniziale va da 45 a 85 per il vicino e da 35 a 75 per il collega. Dipende dal seme e dalla persona. Non coincide con la fiducia del movimento civile.

Ogni mattina il modello consulta le percezioni, le preferenze, la posizione, la paura e i bisogni registrati la sera precedente. In questo modo una persona che riceve un rapporto questa mattina può influenzare i propri contatti soltanto dal giorno successivo. La probabilità di ricezione in percentuale vale 28 più un terzo della fiducia. Aumenta di 24 se i due sono nello stesso centro e diminuisce di 13 se la fonte è sotto coprifuoco.

La stima comunicata combina due parti di percezione individuale con una parte di lealtà della fonte. Le voci locali aggiungono un errore che può arrivare a venti punti in entrambe le direzioni. L'accordo con ciò che il destinatario crede accresce la fiducia, un ampio scarto la riduce. La vicinanza amplifica l'aggiornamento. Nelle settimane senza contatto al momento della verifica la fiducia tende lentamente verso 45. Questo criterio ammette errori condivisi e può rafforzare convinzioni inesatte.

### Decisioni e limiti

Il rapporto ha peso decrescente per tre giorni. La correzione della percezione locale rimane tra -8 e +8 e agisce su un segnale che la persona assimila gradualmente. Le pattuglie attribuiscono ai luoghi abituali un aggiustamento di utilità fino a quattro punti. Una persona già sfollata che riceve notizie da casa valuta anche bisogno e paura della fonte. L'effetto sulla probabilità giornaliera di rientro resta tra -10 e +10 punti percentuali. Prima del ritorno devono comunque valere le condizioni ordinarie sui servizi, le scorte e la tensione, oppure il criterio degli aiuti.

Le identità delle fonti non cambiano nel tempo. I legami usano prossimità di distretto e occupazione territoriale. Non simulano famiglie, datori di lavoro specifici o reti osservate empiricamente. In Persone, Legami permette di seguire il vicino e il collega da cui provengono le notizie. Il distretto indicato come attuale può differire da quello della percezione.

### Riscontri su condizioni accoppiate

Con seme 1994, giorno 91 e nessun ordine in crisi.cfg e legami.cfg, 1.191 persone su 1.360 hanno una percezione diversa e 29 si trovano in un altro centro. Il totale dei giorni-persona passa da 32.680 a 32.861. L'effetto cambia segno fra i semi. La tabella usa la differenza tra la variante e il classico per 20 semi consecutivi da 1994 e 90 giorni osservati.

| Politica | Differenza minima in giorni-persona | Massima | Media | Semi con differenza positiva |
|---|---:|---:|---:|---:|
| Osservazione | -1.999 | 2.442 | 407,30 | 17 |
| Soccorsi | -5.103 | 4.287 | 287,00 | 15 |
| Opposizione | -1.427 | 2.084 | 112,45 | 10 |
| Pressione | -877 | 947 | 30,65 | 14 |

Il confronto riguarda la sensibilità del modello all'aggiunta di legami. Per ripetere l'esperimento si possono usare i due comandi della sezione Legami personali in [SIMULAZIONE.md](SIMULAZIONE.md).

## Due segnali di segno opposto per Fabio Cruz

Nel laboratorio con `scenari/legami.cfg`, seme 1994 e nessun ordine, Fabio è sfollato da Santa Helena a Los Verado. La sera del giorno 60 il consenso civile effettivo a Santa Helena è 24%. Il vicino Miguel Lemos lo stima al 35% e la collega Julia Sosa al 36%. Le due stime riflettono anche le voci locali. Arrivano il giorno 61 e sono ponderate per la fiducia personale di Fabio, rispettivamente 73 e 63 su 100.

Entrambe le stime superano la percezione iniziale della giornata di Fabio, 20. Il segnale guadagna 8 punti, ma la percezione sale solo a 24 per il limite di quattro punti al giorno. La sua lealtà personale vale 30. La paura e i bisogni delle due fonti agiscono invece in senso sfavorevole sul rientro. La tensione a casa è ancora alta, ma la durata dello sfollamento, gli aiuti e i servizi consentono un rientro assistito.

| Giorno | Base assistita | Correzione | Probabilità | Estrazione 0–99 | Decisione |
|---|---:|---:|---:|---:|---|
| 61 | 38% | −10 punti | 28% | 28 | Resta a Los Verado |
| 63 | 38% | −8 punti | 30% | 5 | Torna a Santa Helena |

Il rientro richiede un valore strettamente inferiore alla soglia. A parità di situazione ed estrazione, il giorno 61 togliere la correzione avrebbe permesso il rientro. Il giorno 63 entrambe le soglie lo permettono. Il secondo esito quindi non dimostra che la rete abbia provocato il ritorno. Il confronto isola una decisione, mentre disattivare i legami dall'inizio cambia anche le condizioni precedenti. Il [test ripetibile](SIMULAZIONE.md#seguire-fabio-cruz) controlla questi passaggi.

### Il prossimo ascolto

Alla fine del giorno 61 Fabio si trova ancora a Los Verado. Aprendo Ascolto il giocatore può distinguere una notizia nuova da un ricordo ancora in uso. Nel gioco le fonti leggono il mondo di oggi e il destinatario riceve domani. Il luogo mostrato accanto al nome è la posizione di oggi. La data di una vecchia notizia registra la ricezione, senza conservare la posizione passata della fonte.

Fabio stima il consenso al 24%. Entrambe le fonti si trovano oggi a Santa Helena, dove il consenso civile del distretto è 23%. Con [legami.cfg](../scenari/legami.cfg), seme 1994 e nessun ordine, per il giorno 62 si ottiene questa previsione.

| Fonte | Ricezione al giorno 62 | Fiducia di Fabio | Peso grezzo |
|---|---|---:|---:|
| Miguel Lemos | Nuovo rapporto al 34%, sostituisce quello al 35% | 73 → 74 | (34 − 24) × 74 × 3 = 2.220 |
| Julia Sosa | Si riutilizza il 36% ricevuto il giorno 61 | 63 → 63 | (36 − 24) × 63 × 2 = 1.512 |

Il nuovo messaggio di Miguel riflette la sua percezione di 36, la lealtà di 26 e le voci. Lo scarto fra 34 e l'opinione di Fabio è di 10 punti. Questo accordo relativo aumenta la fiducia anche se la stima dista 11 punti dal consenso del distretto. La fiducia esprime quanto il destinatario dà credito a una fonte. Il modello non la calibra rispetto al valore effettivo del consenso.

La somma dei pesi vale 3.732. Dividendo per 700 e troncando verso zero si ottiene +5. Il segnale corregge il valore verso cui l'opinione si muove. In questo caso Los Verado pesa due volte, casa e lavoro a Santa Helena una volta ciascuno. La media intera vale (2 × 13 + 23 + 23) / 4 = 18. La distorsione locale del passo è zero. Con la correzione di +5 il bersaglio diventa 23. Avanzando al giorno 62 senza ordini si vede quindi che la stima di Fabio scende da 24 a 23, pur in presenza di un segnale positivo.

Per il rientro contano le nuove notizie dal distretto di casa. La notizia riutilizzata di Julia incide sull'opinione, mentre solo il nuovo rapporto di Miguel contribuisce alla correzione di −6 punti percentuali. Fabio rimane a Los Verado per un altro giorno. La previsione si ferma prima della scelta di spostamento. Le regole di [Ascolto](SIMULAZIONE.md#ascolto) precisano quali valori si possono verificare dopo l'avanzamento.

## Memoria dei percorsi

Nel laboratorio con Legami personali il pannello Percorsi registra per ogni civile gli ultimi quattro sfollamenti, dal più antico al più recente. Il centro di partenza è la posizione effettiva immediatamente prima della fuga. Chi è al lavoro può partire da un distretto diverso dal domicilio. Il registro conserva l'informazione anche dopo il ritorno. La lettura non influenza le decisioni, i rapporti o il generatore casuale.

Fabio parte da Santa Helena il giorno 21 e raggiunge Los Verado nella stessa giornata. Al giorno 61 conta 41 giorni-persona, al 62 ne conta 42. Al giorno 63 rientra a casa e il totale dell'episodio rimane 42. Ogni giorno in rifugio contribuisce una volta alla serie nazionale, compreso quello della partenza. Il giorno del ritorno è escluso. Una quinta fuga sostituisce la più antica, con un avviso sulla copertura. Anche importando un archivio SAO_4 la copertura può essere parziale. Per i totali nazionali usare la serie giornaliera nel suo intervallo disponibile.

## Nuclei di convivenza

L'esperimento chiede se la presenza di altri conviventi a casa oppure nel rifugio cambi il momento del rientro. Il laboratorio raggruppa da due a quattro civili nello stesso distretto di residenza, escludendo presidente, rivale, generali e unità. Ogni nucleo è sintetico e rimane stabile. Non deduciamo parentele da cognomi, indirizzi o occupazioni.

Solo chi era sfollato la sera precedente riceve un segnale. Per ogni altro convivente si sommano 4 punti percentuali se era nel distretto di casa senza essere sfollato e si sottraggono 3 punti se era sfollato nello stesso rifugio. Altrove il contributo è zero. La somma viene limitata a un minimo di −8 e un massimo di +8. Il segnale dipende dalla fotografia della sera precedente anche quando qualcuno torna a casa oggi.

In Osserva il segnale viene calcolato e visualizzato. In Influenza modifica entrambe le probabilità di rientro, ordinario e assistito, dopo la correzione delle fonti. I requisiti di servizi, scorte, tensione e aiuti restano invariati. Un esempio ipotetico con un convivente a casa e uno nello stesso rifugio dà +1 punto. Una probabilità del 28% passa al 29%. La stessa estrazione può consentire il rientro in entrambi i casi.

Con seme 1994, 90 avanzamenti e nessun ordine, i 441 nuclei di Osserva lasciano invariati gli 82 rientri, i 495 sfollati finali e i 32.861 giorni-persona dello scenario con soli legami. In Influenza si osservano 85 rientri, 486 sfollati e 32.695 giorni-persona. L'effetto cumulato include le conseguenze delle decisioni precedenti. È un confronto interno al gioco. Composizione dei gruppi, pesi e probabilità sono ipotesi ludiche prive di calibrazione su famiglie reali.

### Due modi di leggere il rientro

Nella scheda Nucleo, la colonna di ieri spiega il segnale odierno e quella di oggi descrive l'esito. Ogni riga riporta un convivente simulato. Il nome o il cognome di una persona non consente di dedurne la parentela. Un civile fuori dal proprio distretto di residenza può essere al lavoro. Per distinguere un trasferimento ordinario dallo sfollamento occorre leggere anche lo stato. I dati della scheda sono esatti nel laboratorio. Le notizie di Legami, invece, contengono le stime delle fonti.

Due prove senza ordini isolano la prima scelta divergente fra Osserva e Influenza. Nel giorno indicato la situazione della sera prima è ancora la stessa nelle due partite. La prova tiene fissi i requisiti del rientro assistito e l'estrazione. Per rientrare il numero estratto deve essere strettamente inferiore alla soglia.

| Caso | Situazione della sera precedente | Soglia con le fonti | Segnale | Soglia con Influenza | Estrazione | Rientro in quel giorno |
|---|---|---:|---:|---:|---:|---|
| Fabio Cruz, seme 1994, giorno 61 | Eva Roca a casa, Carmen Cruz in un altro rifugio | 38 − 10 = 28 | +4 | 32 | 28 | Solo con Influenza |
| Rita Rivera, seme 1999, giorno 26 | Tony Garcia e Joao Lemos nello stesso rifugio di Rita | 38 + 0 = 38 | −6 | 32 | 32 | Solo con Osserva |

Il giorno 26 Tony Garcia torna a Matto Hanmos in entrambi gli scenari. La sua presenza a Paranos il giorno 25 continua a valere −3 per Rita. La posizione odierna incide sul segnale successivo se Rita è ancora fuori casa. Dopo la prima divergenza mutano anche le condizioni del mondo. Il confronto dei giorni successivi include quindi gli effetti indiretti.

Le prove su otto semi consecutivi, da 1994 a 2001, hanno contato 691 rientri in Osserva e 713 in Influenza fra i giorni 2 e 91. Il totale degli sfollati finali sui rispettivi otto mondi è 3.924 in entrambi i casi. I giorni-persona scendono da 225.907 a 225.508. Sei coppie di partite mostrano una riduzione, due un aumento. Il conteggio dei rientri può comprendere più episodi della stessa persona. Il ritorno di un individuo non implica che l'intero nucleo sia riunito.

## Separazioni e ricongiungimenti dei nuclei

Il confronto distingue due conseguenze di uno sfollamento. Un gruppo intero può trovare riparo nello stesso distretto. Tutti sono sfollati, ma il gruppo mantiene una sola base. Se in seguito un membro torna a casa da solo, gli sfollati diminuiscono e nel gruppo inizia una separazione.

Per chi è sfollato la base è il distretto di rifugio. Per gli altri è quello di residenza, anche quando il lavoro richiede uno spostamento. Un nucleo è separato quando ha almeno due basi distinte. L'osservazione ha risoluzione distrettuale. La vicinanza fisica, la condivisione di una stanza e i contatti effettivi restano ignoti.

### Contare una volta per giornata

- Prima dell'avanzamento si contano i nuclei già separati. Alla fine di ogni giornata si osservano tutti i membri dopo le decisioni individuali.
- Da una sola base a più basi si conta un inizio. Tornando a una sola base si conta un ricongiungimento, a casa oppure in un rifugio comune. Una variazione da tre a due basi lascia aperto lo stesso episodio.
- La giornata d'inizio contribuisce al tempo separato. Il giorno del ricongiungimento è escluso. Un episodio aperto alla fine resta tale. Un gruppo può iniziare più episodi nella stessa finestra.

Con Influenza, seme 1994, il giorno 60 il nucleo di Fabio ha tre basi. Il giorno 61 Fabio torna a Santa Helena, ma Carmen è ancora a Ometepe. Il nucleo conserva due basi. Al giorno 63 Fabio è sfollato di nuovo a Los Verado. Si tratta di una seconda fuga individuale, senza un nuovo inizio di separazione del gruppo.

Con seme 1999, al giorno 25 i tre membri del nucleo di Rita sono in rifugio a Paranos. Il giorno 26 Tony rientra a casa e Joao resta a Paranos. Il gruppo apre un'unica separazione sia in Osserva sia in Influenza, anche se Rita prende due decisioni diverse.

### Quale denominatore usare

Con [nuclei.cfg](../scenari/nuclei.cfg), seme 1994 e politica Osservazione, i primi 30 avanzamenti coprono le giornate 2–31. I 441 gruppi inizialmente riuniti registrano 205 inizi e tre ricongiungimenti in rifugio. Alla chiusura risultano separati 202 gruppi.

| Domanda | Calcolo | Risultato |
|---|---|---:|
| Quale quota di tempo è trascorsa in separazione? | 2.751 giornate separate / (441 nuclei × 30 giorni) | 20,8% |
| Quanti nuclei sono separati alla fine, in proporzione al totale? | 202 nuclei separati / 441 nuclei | 45,8% |

Ogni gruppo pesa allo stesso modo, indipendentemente dal numero di membri. I giorni-persona di sfollamento rispondono a un'altra domanda. I conteggi finali non descrivono l'intero intervallo. Confrontando scenari, abbinare la stessa politica, il seme e la durata, e verificare la popolazione e la composizione dei nuclei. Se le numerosità variano tra semi, calcolare prima le quote di ciascun mondo. Una media tra mondi pesa ciascun seme allo stesso modo, mentre il rapporto tra somme assegna un peso maggiore ai mondi con più giorni-nucleo. Con zero giornate osservate la quota di tempo è indefinita.

## Prevedere la scelta di un'unità

Il laboratorio permette di leggere la decisione del giorno successivo per generali, polizia, guarnigioni e ribelli. Lo strumento serve a controllare le regole del modello. L'unità continua a scegliere fra il distretto di partenza e i suoi vicini con le informazioni del giorno simulato. Il giocatore vede il risultato del calcolo su una copia. Le informazioni della previsione non vengono trasmesse ai personaggi.

### Due criteri di valutazione

Per generali, polizia e guarnigioni il punteggio somma la tensione, il doppio dei giorni di sciopero, 15 punti in caso di coprifuoco e un terzo dei danni. Sottrae quattro volte i giorni di presidio. Per i ribelli conta il consenso civile più metà delle scorte, meno cinque volte i giorni di coprifuoco, più quattro volte i giorni di aiuto e meno i giorni di presidio. Entrambi aggiungono metà dell'influenza ricevuta dai contatti solo nei distretti di casa o lavoro. La divisione intera tronca verso zero. I punteggi sono valori di confronto e possono uscire dall'intervallo 0–100.

La preferenza parte dal centro corrente. Il modello esamina i collegamenti nell'ordine della rete. Per cambiare preferenza serve un vantaggio superiore a 5 sul candidato scelto finora. Nell'esempio sintetico 10, 15, 16, 21, il primo 15 guadagna solo 5. Il 16 guadagna 6 e sostituisce il 10. Il 21 resta a 5 punti dal 16. Vince quindi il terzo centro con 16. Cambiando l'ordine dei collegamenti può cambiare la scelta.

| Condizione, valutata in ordine | Decisione |
|---|---|
| Tiro inferiore alla soglia personale | Segue la preferenza, anche quando coincide con la partenza |
| Soglia raggiunta o superata e tiro maggiore di 90 | Ritorna direttamente alla base, anche se esterna alla lista dei vicini |
| Soglia raggiunta o superata e tiro fino a 90 incluso | Rimane nel centro corrente |

Il tiro è un intero da 0 a 99. Una soglia molto alta può far seguire la preferenza anche con un tiro maggiore di 90. Restare nella stessa località può corrispondere a decisioni diverse. La motivazione è registrata al momento della scelta.

### Juan Ferro al giorno 1

In [nuclei.cfg](../scenari/nuclei.cfg), seme 1994, Juan Ferro è un poliziotto a Santa Helena. La previsione del giorno 2 esamina Santa Helena, Iguala, Los Verado e Ometepe con punteggi 46, 40, 42 e 55. Il vantaggio di Ometepe è 9. Il tiro 64 è inferiore alla soglia 93. La destinazione è Ometepe anche nella partita effettiva avanzata senza ulteriori interventi. Una missione in scadenza può cambiare i valori rispetto alla carta del giorno di partenza.

## Presidi

La variante cerca di limitare gli spostamenti ripetuti e l’accumulo di unità dello stesso ruolo. Quattro punti per collega lasciano passare un vantaggio iniziale di dieci punti, mentre otto punti per il ritorno immediato lo bloccano. L’esenzione nelle emergenze consente la convergenza. Le unità osservano la stessa distribuzione iniziale e possono ancora scegliere insieme una meta vuota. Nessuna garanzia di copertura uniforme o beneficio sociale.

Ripetere la prova di Juan Ferro con [presidi.cfg](../scenari/presidi.cfg), identico a nuclei.cfg salvo `coordination=1`. I netti diventano 46, 36, 38 e 51. I cinque punti di vantaggio di Ometepe non bastano. Il tiro resta 64 e al giorno 2 Juan rimane a Santa Helena.

## Continuità dei servizi

Una presenza più regolare di polizia o guarnigioni coincide con meno giornate di servizi bassi? La scheda distingue il livello dei servizi, la durata delle difficoltà e la presenza di unità statali sul posto. La soglia è quella del livello basso della carta, da 0 a 39 inclusi. Un giorno a 40 chiude una sequenza sotto soglia. Se una crisi è iniziata prima della finestra, si conta soltanto la parte osservata.

### Nueva Laguana dal giorno 2 al 31

Avviare prima [nuclei.cfg](../scenari/nuclei.cfg) e poi [presidi.cfg](../scenari/presidi.cfg), seme 1994, senza inviare ordini. Entrambi i mondi iniziano il giorno 1 a Nueva Laguana con servizi a 35, un poliziotto e una guarnigione. Il giorno iniziale resta fuori dai totali.

| Indicatore nel distretto 6 | Nuclei | Nuclei con Presidi |
|---|---:|---:|
| Giorni con servizi sotto 40 | 1 | 2 |
| Serie più lunga sotto 40, in giorni | 1 | 1 |
| Giorni senza polizia né guarnigioni | 6 | 3 |
| Giorni che soddisfano insieme le due condizioni | 0 | 0 |
| Servizi il giorno 31 | 52 | 38 |

Con Presidi, il giorno 2 i servizi sono a 37 e il giorno 3 raggiungono 40. Tornano sotto soglia il giorno 31, quando il centro ospita 13 poliziotti e 3 guarnigioni. Le tre giornate senza entrambe le unità sono invece l'11, il 12 e il 24, con servizi a 50, 50 e 52. La selezione delle mete dipende anche dalle condizioni locali. Una crisi può richiamare unità mentre i servizi sono già in difficoltà.

### Confronto tra semi

Per ciascuno dei semi da 1994 a 2001 ripetere la stessa coppia e sommare, nei 26 distretti, i giorni sotto 40 e i giorni con assenza simultanea dei due ruoli. Ogni seme offre 26 × 30 = 780 giorni-distretto per scenario. La colonna finale conta l'intersezione nello stesso distretto e nella stessa giornata. Ogni coppia di numeri riporta prima Nuclei, poi Nuclei con Presidi.

| Seme | Servizi sotto 40 | Entrambi assenti | Entrambe le condizioni |
|---|---:|---:|---:|
| 1994 | 42 / 44 | 315 / 222 | 11 / 9 |
| 1995 | 35 / 35 | 322 / 196 | 11 / 6 |
| 1996 | 23 / 23 | 323 / 193 | 3 / 3 |
| 1997 | 34 / 34 | 242 / 122 | 10 / 8 |
| 1998 | 60 / 60 | 323 / 214 | 11 / 9 |
| 1999 | 46 / 46 | 278 / 207 | 8 / 8 |
| 2000 | 36 / 36 | 285 / 140 | 14 / 7 |
| 2001 | 36 / 36 | 359 / 264 | 0 / 0 |
| Totale su 6.240 per scenario | 312 / 314 | 2.447 / 1.558 | 68 / 50 |

In queste otto coppie i giorni senza polizia né guarnigioni diminuiscono ogni volta. I giorni con servizi sotto 40 restano invariati in sette coppie e aumentano di due nel seme 1994. L'uguaglianza dei totali può nascondere differenze di calendario o di distretto. Ogni distretto pesa allo stesso modo, qualunque sia la sua popolazione. I giorni successivi di un distretto e i centri collegati si influenzano reciprocamente. Le 6.240 osservazioni per scenario dipendono da otto mondi iniziali. Il confronto riguarda queste partite e questo periodo. Non identifica un effetto causale della presenza locale sui servizi.

Le [istruzioni di replica](SIMULAZIONE.md#continuità-dei-servizi) descrivono i comandi e il calcolo giornaliero.

## Verifica di Presidi su 32 coppie

La domanda fissata prima della raccolta era se, con Presidi attivo, diminuisse la quota di giornate in cui un distretto non ospita né polizia né guarnigioni. Il campione comprende 32 coppie di partite, semi da 33001 a 33032, distinte dalle otto usate per lo sviluppo. Ogni coppia condivide il seme e tutte le impostazioni salvo Presidi. Le partite procedono senza ordini. La finestra principale va dal giorno 2 al 31, quella di 90 giorni comprende i primi 30 e arriva al giorno 91.

Il criterio fissato per parlare di riduzione frequente a 30 giorni richiedeva almeno 24 diminuzioni su 32 coppie e una mediana negativa per la differenza Presidi meno controllo. È una convenzione descrittiva del progetto. Ogni coppia contribuisce una differenza. Le giornate e i centri di uno stesso mondo sono collegati.

| Giorni senza entrambi i ruoli | Controllo | Presidi | Mediana delle differenze |
|---|---:|---:|---:|
| 30 giorni, 24.960 giorni-distretto per scenario | 9.163 (36,71%) | 6.325 (25,34%) | −11,67 punti percentuali |
| 90 giorni, 74.880 giorni-distretto per scenario | 30.626 (40,90%) | 25.330 (33,83%) | −7,01 punti percentuali |

Le assenze diminuiscono in tutte le 32 coppie per entrambe le durate. Le concentrazioni locali restano possibili. Su 2.880 giornate di partita per scenario, i giorni in cui almeno metà di un ruolo si trova nello stesso centro passano da 18 a 39. La mobilità aumenta nel totale per entrambi i ruoli, mentre le inversioni immediate diminuiscono.

### Due controlli sugli esiti civili

A 90 giorni i giorni-distretto con servizi sotto 40 aumentano di 229 in totale. Calano in 15 coppie, rimangono stabili in 2 e crescono in 15. Il seme 33001 mostra come la copertura e i servizi possano muoversi in direzioni diverse. Le assenze scendono da 938 a 732 giorni-distretto e i servizi bassi passano da 339 a 441 giorni-distretto.

I giorni-persona di sfollamento diminuiscono di 630 nel totale, con una riduzione in 18 coppie, parità in 3 e aumento in 11. Due casi illustrano l'ampiezza delle variazioni. Il seme 33013 passa da 21.133 a 23.691 giorni-persona, il seme 33014 da 31.936 a 30.637. Le differenze riguardano il tempo trascorso fuori casa. Una stessa persona può contribuire in molte giornate.

Presidi rimane un'opzione sperimentale, disattivata per impostazione predefinita. Il criterio sulle assenze è soddisfatto in queste partite. I due indicatori civili richiedono una valutazione separata e non mostrano un miglioramento uniforme. Cambiando i costi della variante occorrerà selezionare un nuovo campione prima della prova.

Per le distribuzioni complete vedere [Esperimento](ESPERIMENTO.md). I comandi per ripetere la verifica e le definizioni delle colonne sono nella [procedura di replica](SIMULAZIONE.md#replica-su-32-coppie-di-partite).

## Provenienza dei rapporti

La variante sperimentale chiede come cambierebbe il segnale di opinione se una persona attribuisse più peso a chi incontra nello stesso distretto. La familiarità riassume gli ultimi scambi con una memoria limitata. Un rapporto da vicino aumenta il valore di uno, uno a distanza lo riduce di uno. La memoria si ferma a ±4. Una lunga pausa non lo azzera. La prossimità geografica è un'ipotesi sul destinatario. Non misura precisione, legame affettivo o frequenza reale di contatti diretti.

Con [provenienza.cfg](../scenari/provenienza.cfg), seme 1994, al giorno 61 senza ordini, Fabio è a Los Verado. Nel suo ultimo scambio con ciascuna fonte, avvenuto quel giorno prima degli spostamenti, Miguel e Julia erano a Santa Helena. I distretti odierni coincidono per caso con i due luoghi registrati. La scheda conserva solo l'ultimo rapporto di ciascuna fonte.

| Fonte | Stima ricevuta | Fiducia di Fabio | Familiarità | Fiducia effettiva |
|---|---:|---:|---:|---:|
| Miguel Lemos | 34% | 72 | −4 | 60 |
| Julia Sosa | 36% | 63 | −4 | 51 |

Tornando ad Ascolto si esamina il giorno 62. Miguel invia un altro 34% e la sua fiducia ordinaria sale a 73. Il peso usa 61 e vale (34 − 24) × 61 × 3 = 1.830. Julia conserva il rapporto del giorno 61 e contribuisce (36 − 24) × 51 × 2 = 1.224. Il segnale complessivo è +4 e la correzione di rientro −6 punti percentuali.

Nel [caso senza Provenienza](#il-prossimo-ascolto) il segnale vale +5. I due scenari sono partiti dal giorno 1. Le percezioni possono già essere diverse e modificare indirettamente anche la fiducia ordinaria. Il confronto non isola l'effetto di un singolo messaggio. Per regole, combinazioni con Nuclei e Presidi e compatibilità di SAO_8 vedere la [procedura di replica](SIMULAZIONE.md#provenienza-dei-rapporti).

## Traccia di un rapporto

Un abitante può ricordare una notizia anche dopo che la fonte si è trasferita. Per capire che cosa descriva il rapporto occorre tenere distinti il luogo in cui la fonte ha formato la sua percezione, il luogo della ricezione e le posizioni odierne. Il modello registra l'ultimo scambio di ogni contatto e la posizione corrente delle persone. La scheda non ricostruisce tappe intermedie.

### Ariel Dominguez a Carrillos

Nel [laboratorio con Provenienza](../scenari/provenienza.cfg), seme 1994 e nessun ordine, Ariel ha come vicino Andres Serra e come collega Jorge Lima. Al giorno 1 si può controllare il consenso civile con **I** a Carrillos. È il 48%. La stima che Andres comunica ad Ariel per quella stessa giornata è il 65%. Lo scarto è di 17 punti percentuali. La posizione della fonte è registrata con precisione nel modello, mentre la notizia esprime una valutazione individuale influenzata anche dalla lealtà e dalle voci.

| Giorno della consultazione | Fonte e ultima stima | Percezione | Ricezione | Fonte oggi | Destinatario oggi |
|---|---|---|---|---|---|
| 2 | Andres Serra, 65% | Giorno 1, Carrillos | Giorno 2, Carrillos | Tapajos | Carrillos |
| 3 | Andres Serra, 65% | Giorno 1, Carrillos | Giorno 2, Carrillos | Tapajos | Carrillos |
| 3 | Jorge Lima, 51% | Giorno 2, Carrillos | Giorno 3, Carrillos | Carrillos | Carrillos |
| 4 | Andres Serra, 68% | Giorno 3, Tapajos | Giorno 4, Carrillos | Carrillos | Carrillos |

Il giorno 3 il rapporto del vicino è ancora in uso. L'età è un giorno e i giorni residui sono due, contando anche oggi. Il giorno 4 arriva un nuovo rapporto che lo sostituisce. Andres è già tornato a Carrillos e la nuova notizia proviene da Tapajos. Attribuire la stima al distretto in cui si trova oggi Andres darebbe il luogo sbagliato in entrambe le consultazioni.

La tabella confronta più aperture della scheda in giorni diversi. La partita non conserva una cronologia completa dei messaggi. Se due posizioni coincidono, la carta mostra un solo punto per quel distretto. La coincidenza non dimostra che le persone si siano incontrate fisicamente o che siano rimaste lì tutto il giorno. La [prova ripetibile](SIMULAZIONE.md#traccia-di-un-rapporto) permette di confrontare le date, il contenuto e le quattro posizioni.

## La giornata di un civile

La scheda **Giornata** mostra la prima decisione presa per il civile selezionato al passo successivo. Si apre dal profilo nel laboratorio. Per chi si trova in rifugio si decide prima di tutto se tornare a casa. Per gli altri si verifica anzitutto la possibilità di lasciare una zona in difficoltà. Solo quando questo tentativo non si attiva si passa ai compiti speciali, alle limitazioni di movimento e alla routine. Se il tentativo parte ma manca una meta adatta, il personaggio cerca viveri sul posto.

La destinazione da sola può trarre in inganno. Se casa e lavoro sono nello stesso centro, restare nello stesso distretto può corrispondere al turno di lavoro, al riposo o al coprifuoco. Il motivo indica la regola effettivamente applicata. Il giorno è aggregato in una singola scelta di destinazione e attività. Una strada percorsa, l'orario e le intenzioni del civile non sono dati osservati.

### Fabio Cruz a Los Verado

Avviare [provenienza.cfg](../scenari/provenienza.cfg), seme 1994, senza ordini. La sera del giorno 61 Fabio si trova da 41 giorni in rifugio a Los Verado. La tensione a Santa Helena supera la soglia per il ritorno ordinario. La durata dello sfollamento, gli aiuti attivi e i servizi consentono la verifica del rientro assistito.

| Giorno previsto | Condizioni alla scelta | Esito |
|---|---|---|
| 62 | Tensione a casa 75, scorte 54, servizi 38. Soglia assistita 38 − 6 = 32, tiro 87 | Rimane a Los Verado. Alla chiusura conta 42 giorni in rifugio |
| 63 | Tensione a casa 73, scorte 56, servizi 40. Soglia assistita 38 − 8 = 30, tiro 5 | Torna a Santa Helena. Il giorno del rientro è escluso dai giorni di sfollamento |
| 64 | Bisogno 73, paura 57, danni 6, tiro 45 e propensione 64 | Cerca viveri a Santa Helena |

Per il giorno 64 la somma di bisogno e paura supera 110. Per tentare la fuga il tiro dovrebbe anche essere inferiore a 12, la parte intera di 64/5. Il 45 osservato porta invece alla regola del bisogno, perché è inferiore a 55 e il bisogno supera 68. Il cambio di attività avviene senza lasciare il centro.

La previsione è condizionata alla partita corrente. Gli ordini in scadenza vengono eseguiti sulla copia. Nuovi incarichi possono modificare i presupposti della decisione. La [procedura di replica](SIMULAZIONE.md#giornata-di-un-civile) descrive i controlli e le condizioni in ordine di valutazione.

## Mutuo aiuto tra civili

L'esperimento chiede se i contatti possano alleviare il bisogno grave senza creare risorse. Un vicino o un collega può aiutare anche in un rifugio, purché si trovi nello stesso distretto. Il bisogno di chi dona passa al massimo da 60 a 64, sotto la soglia critica di 68. Il trasferimento di quattro punti permette a chi parte da 69–72 di uscire dalla fascia critica. Chi è sopra 72 mantiene la precedenza anche se rimarrà in quella fascia. La regola privilegia il bisogno più grave e può lasciare scoperte richieste che un diverso abbinamento avrebbe soddisfatto.

La [procedura di replica](SIMULAZIONE.md#mutuo-aiuto) illustra uno scambio. La somma dei bisogni resta costante durante questa fase. Nei giorni successivi attività e sfollamento possono cambiare. Il bisogno è un indice astratto, senza un inventario domestico o un prezzo dei viveri.

Misurare a fine giornata, escluso il giorno iniziale, la quota di giornate civili sopra 68. Confrontare mondi appaiati per seme. Controllare anche richieste rimaste scoperte su richieste totali, variazione immediata per chi dona, saldo e frequenza di ricezione per individuo. Separare le giornate in rifugio dalle altre usando la condizione del giorno. Chi cambia gruppo può contribuire a entrambi i denominatori in date diverse.

## Richieste di aiuto

Dove mandare i soccorsi se poche persone ricevono aiuto? Il numero di richieste scoperte misura l'accesso alla rete nel distretto. Il bisogno finale sopra 68 misura la gravità residua per chi si trova lì. Sono indicatori distinti. Un civile con bisogno 80 che riceve aiuto scende a 76 ed entra ancora nel secondo conteggio. Le persone in rifugio appartengono alla popolazione presente, anche quando il domicilio è lontano.

In [mutuo.cfg](../scenari/mutuo.cfg), seme 1994, al giorno 2 senza ordini, si possono osservare queste differenze.

| Distretto | Richieste | Servite | Senza donatore | Contese | Bisogno finale sopra 68 |
|---|---:|---:|---:|---:|---:|
| Los Verado | 1 | 1 | 0 | 0 | 0 |
| San Reynosa | 50 | 5 | 43 | 2 | 50 |
| Tapajos | 48 | 4 | 42 | 2 | 48 |

In quel momento l'ordine Soccorsi costa 9 crediti. A San Reynosa i sette giorni successivi presentano 44 giornate di richieste scoperte e 48 di bisogno grave in entrambi i rami. A Los Verado una situazione inizialmente meno critica diventa più fragile. Senza nuovi ordini compaiono cinque richieste scoperte al giorno 8 e altre cinque al giorno 9. Con l'ordine impartito al giorno 2 la proiezione scende a zero per entrambi gli indicatori.

La [procedura di replica](SIMULAZIONE.md#richieste-di-aiuto) consente di ripetere il confronto da qualsiasi stato ammissibile. Si osserva un solo futuro per ramo. Cambiamenti negli arrivi e nei rientri possono modificare la popolazione del distretto. Un totale minore in un centro non garantisce benefici per l'intera isola o per le stesse persone. Per confrontare politiche sull'intera isola occorre seguire altri distretti, orizzonti e semi.

## Lavoro locale

Un centro può avere sette addetti alla salute e contare sul contributo di tre. Il laboratorio distingue chi è presente da chi contribuisce al calcolo di fine giornata. I cinque gruppi seguono i ruoli della simulazione e coprono solo una parte della popolazione. Si può aprire il profilo del primo attivo in ordine di indice per seguirne la decisione. L'ordine di visualizzazione non conferisce precedenza nel modello.

Con [Provenienza](../scenari/provenienza.cfg), seme 1994, senza ordini, osservare Los Verado. La coppia di numeri di ogni gruppo indica presenti e attivi.

| Giorno | Popolazione | Sfollati | Alimentazione | Salute | Informazione | Pattuglie | Ribelli | Termine salute | Servizi |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| 60 | 48 | 19 | 15 / 2 | 10 / 3 | 3 / 0 | 1 / 1 | 0 / 0 | +3 | 48 |
| 61 | 40 | 10 | 13 / 0 | 7 / 3 | 3 / 0 | 1 / 1 | 0 / 0 | +3 | 45 |
| 62 | 35 | 11 | 11 / 5 | 6 / 5 | 2 / 2 | 0 / 0 | 0 / 0 | +4 | 46 |

Al giorno 61 Luisa Prado cura i feriti. La previsione la colloca ancora qui il giorno dopo. Teresa Bravo, della guarnigione, preferisce Ometepe e il tiro di 50 è sotto la sua soglia di 73. Si sposta lì il giorno 62. A Los Verado mancano pattuglie, mentre le persone attive nella salute salgono a cinque. La coincidenza non dimostra un nesso causale.

Il contributo della salute ha un limite di +4 e riguarda il valore obiettivo. Anche con tre attivi i servizi possono diminuire per effetto di scorte, danni e altri fattori. Vedere [formule e limiti](SIMULAZIONE.md#lavoro-locale).

## Turni di assistenza

Il laboratorio [Turni](../scenari/turni.cfg) aggiunge solo `shifts=1` al controllo [Provenienza](../scenari/provenienza.cfg). Dopo le scelte ordinarie, un centro con servizi sotto 45, almeno uno sfollato e meno di quattro attivi nella salute chiede una persona per un giorno. Precedenza a servizi inferiori, più sfollati, poi indice minore. Fra i vicini con servizi superiori, almeno tre attivi nella salute e un candidato, precedenza a più attivi, servizi superiori e indice minore. Nessun centro partecipa due volte, in sciopero o sotto coprifuoco.

Può partire solo un medico o ingegnere civile diretto al lavoro nella routine ordinaria, non sfollato, con bisogno al massimo 68 e senza turni nei due giorni precedenti. Si preferiscono meno turni passati, poi iniziativa maggiore e indice minore. Il centro cedente perde il contributo di una persona, quello ricevente lo acquisisce. Il turno dura un giorno. Restano memorizzati l'ultimo giorno di turno e il numero di turni, oltre al centro cedente nella sola giornata di assistenza. Nei due giorni successivi sono ammesse le normali attività, senza altri turni.

Con il seme 1994 senza ordini, il primo turno avviene al giorno 37. Juan Lira, medico di Los Melinos, è diretto al lavoro con bisogno 52. Marsala ha tredici sfollati. Nel quadro di decisione i servizi sono a 52 a Los Melinos e a 37 a Marsala. Dopo gli spostamenti ordinari gli attivi della salute sono rispettivamente sette e uno. Il turno li porta a sei e due. A Los Melinos il termine dei servizi resta al tetto di +4. La perdita di una persona può costare un punto di contributo se il centro parte da tre o quattro attivi.

Il giorno 38 subentra Isabel Costa. Juan può tornare alla routine e non può fare altri turni il 38 e il 39. La sua disponibilità dal giorno 40 dipende comunque dalle condizioni del giorno. Il modello non misura tempi di percorrenza, qualità delle cure, retribuzione o preferenze cliniche. L'indice di iniziativa è uno spareggio. Non si può dedurre l'efficacia generale dei turni da questo episodio. Per ripetere il caso vedere [regole e salvataggi](SIMULAZIONE.md#turni-di-assistenza).

## Confronto soccorsi

Al giorno 37 Juan Lira ha già raggiunto Marsala. Il giocatore deve decidere se inviare altri aiuti, e dove. Dal turno di Juan si possono confrontare tre scelte mantenendo visibili sia il luogo che ha ceduto il medico sia quello che lo ha accolto. Le due alternative di intervento si escludono a vicenda. La consultazione è gratuita.

### Dal giorno 38 al giorno 44

Nello [scenario Turni](../scenari/turni.cfg), seme 1994, senza ordini fino alla sera del giorno 37, restano 287 crediti. I servizi sono a 51 a Los Melinos e a 39 a Marsala. Lo specialista militare Mar Matos può partire per una delle due località. Entrambi gli ordini durano due giorni e costano nove crediti. Il rischio indicato è del 28% all'origine e del 31% a destinazione.

| Centro osservato | Nuovo ordine | Costo | Servizi al giorno 44 | Giorni sotto 45 | Giornate degli sfollati sotto 45 | Giornate degli altri sotto 45 |
|---|---|---:|---:|---:|---:|---:|
| Los Melinos | Nessuno | 0 | 53 | 0 | 0 | 0 |
| Los Melinos | Soccorsi a Los Melinos | 9 | 63 | 0 | 0 | 0 |
| Los Melinos | Soccorsi a Marsala | 9 | 54 | 0 | 0 | 0 |
| Marsala | Nessuno | 0 | 46 | 2 | 26 | 33 |
| Marsala | Soccorsi a Los Melinos | 9 | 47 | 2 | 26 | 33 |
| Marsala | Soccorsi a Marsala | 9 | 53 | 2 | 28 | 45 |

Le due righe relative allo stesso ordine osservano un'unica partita e comportano una sola spesa. A Los Melinos i conteggi sono zero perché il livello dei servizi non scende sotto 45. Al giorno 38 in tutti i rami sono presenti anche 15 sfollati in quel distretto.

A Marsala il valore finale più alto si ottiene mandando i soccorsi lì. Nei tre rami i servizi sono a 42 il giorno 38 e a 43 il giorno 39. Il giorno 40 arrivano a 45, già fuori dal conteggio. Le persone presenti possono però variare. Il 38 a Marsala si contano 13 sfollati e 18 altri presenti. Il 39, senza nuovi ordini, si contano 13 sfollati e 15 altri presenti. Con aiuti a destinazione diventano 15 e 27. Così, a parità di giorni sotto soglia, le giornate degli sfollati passano da 13 + 13 a 13 + 15.

Il confronto è locale e riguarda un solo futuro per scelta. Non tiene fissa la popolazione e non misura un beneficio individuale. Una scelta può modificare anche la circolazione delle persone o le estrazioni successive. La [procedura di replica](SIMULAZIONE.md#confronto-soccorsi) parte dallo stesso stato in tutti e tre i casi.

## Governo

La sera del giorno 43, dopo sette giornate di crisi, la giunta è ancora al potere. Nel laboratorio [Turni](../scenari/turni.cfg), con seme 1994 e senza ordini, si può osservare che cosa cambia il giorno 44. La scheda distingue il consenso alla parte civile da quello al governo. Finché comanda la giunta le due quote sono complementari. Con un governo civile coincidono.

| Giorno della decisione | Governo in carica | Consenso civile | Consenso al governo | Legittimità alla verifica | Giorni di crisi | Attesa | Patti alla verifica | Fiducia alla verifica | Esito e legittimità finale |
|---|---|---:|---:|---:|---:|---:|---:|---:|---|
| 40 | Giunta | 62 | 38 | 30 | 4 | 0 | 0 | 36 | Giunta, 30 |
| 43 | Giunta | 65 | 35 | 29 | 7 | 0 | 1 | 36 | Giunta, 29 |
| 44 | Giunta | 66 | 34 | 28 | 8 | 0 | 1 | 36 | Civile, 58 |
| 45 | Civile | 64 | 64 | 56 | 0 | 30 | 1 | 36 | Civile, 56 |
| 75 | Civile | 17 | 17 | 17 | 19 | 0 | 1 | 36 | Giunta, 58 |

Il giorno 40 un consiglio aderisce spontaneamente. L'adesione porta la fiducia da 35 a 36. Il nuovo patto entra nel totale finale di quella giornata. Alla verifica del giorno 40, che usa il conteggio precedente, i patti sono ancora zero.

Al giorno 44 entrambe le condizioni di malessere sono presenti. Il conteggio raggiunge otto e l'attesa è nulla. Il consenso civile di 66 supera la soglia di 57 e permette il passaggio anche con un solo patto e fiducia 36. La legittimità riparte da 58 per regola. Gli indicatori della popolazione conservano il loro stato. Alla chiusura si contano 478 sfollati rispetto ai 477 della sera precedente, con servizi a 47 e tensione a 71. Il giorno 45 gli sfollati sono 484. La sequenza da sola non attribuisce al nuovo governo la variazione degli sfollati.

Al giorno 75 la crisi riporta la giunta al governo. Nella verifica la fiducia è ancora 36, poi scende a 22. L'esempio distingue un valore usato dalla decisione dal valore successivo al cambio di governo. Per i criteri e le modalità di replica vedere [Governo](SIMULAZIONE.md#governo).

## Passaggi

La scheda permette di seguire la condizione della popolazione prima e dopo un cambio. Le quattro date si riferiscono alla chiusura del giorno precedente, del giorno del passaggio e delle giornate a distanza di 7 e 30 giorni. L'intervallo resta fisso anche quando si insedia un altro governo. Il contatore cumulativo segnala ulteriori cambi anche se la parte al potere è tornata la stessa.

Nell'[esempio riproducibile](SIMULAZIONE.md#passaggi) di Turni al giorno 82, il giorno 74 compare due volte. Chiude il confronto per il primo passaggio e apre quello per il secondo.

| Giorno | Al potere | Servizi | Tensione | Sfollati | Legittimità | Cambi cumulati |
|---:|---|---:|---:|---:|---:|---:|
| 43 | Giunta | 47 | 71 | 477 | 29 | 0 |
| 44 | Civile | 47 | 71 | 478 | 58 | 1 |
| 51 | Civile | 44 | 76 | 484 | 44 | 1 |
| 74 | Civile | 41 | 80 | 496 | 18 | 1 |
| 75 | Giunta | 40 | 81 | 497 | 58 | 2 |
| 82 | Giunta | 40 | 79 | 501 | 44 | 2 |

Il giorno 44 la legittimità valeva 28 alla decisione, come mostra la scheda Governo alla vigilia. Il valore 58 registrato alla chiusura deriva dalla regola di insediamento. I dati storici da soli non permettono di risalire al motivo della decisione o di attribuire al cambio le variazioni di servizi, tensione e sfollamento. Il giorno 105 è ancora futuro.

## Risposta

Nel laboratorio si può intervenire anche prima del primo passaggio di governo. Passaggi descrive la storia registrata dell'isola. Risposta confronta che cosa potrebbe accadere, partendo **da oggi** e dal distretto scelto. L'alternativa Centro più teso prende il massimo della tensione attuale, con precedenza al primo centro nell'ordine della carta a parità di valore. La scelta precede ogni confronto. Le proiezioni usano gli stessi ordini pendenti e lo stesso stato casuale iniziale.

L'[esempio di Turni](SIMULAZIONE.md#risposta) parte dal giorno 44, appena avvenuto il passaggio civile. San Valpraiso, indice 12, ha tensione 87, servizi 43 e 17 sfollati. La fiducia del rivale è 36. Entrambe le missioni durano due giorni, con rischio del 35% per Mediazione e del 33% per Soccorsi. In questa partita riescono entrambe.

| Nuovo ordine | Crediti | Tensione locale, giorni 45–51 | Somma in punti-giorno | Servizi finali | Sfollati presenti | Fiducia finale | Nuovi cambi |
|---|---:|---|---:|---:|---:|---:|---:|
| Nessuno | 0 | 90, 92, 89, 88, 83, 71, 75 | 588 | 44 | 17 | 36 | 0 |
| Mediazione | 7 | 90, 68, 71, 74, 71, 63, 67 | 504 | 49 | 17 | 35 | 0 |
| Soccorsi | 9 | 90, 86, 83, 82, 77, 65, 63 | 546 | 52 | 17 | 36 | 0 |

La tensione dell'ultimo giorno è più bassa con i soccorsi (63 contro 67). Sull'intera settimana la mediazione riduce invece la somma di 84 punti-giorno rispetto al riferimento, pari a 12 punti in media al giorno. La mediazione riuscita abbassa la fiducia del rivale di un punto. I soccorsi qui preservano quel punto e portano i servizi tre punti sopra la mediazione, per due crediti in più. Il conteggio degli sfollati riguarda le persone presenti alla chiusura e può restare uguale anche se cambiano le persone. L'unico cambio di governo già avvenuto resta fuori dalla finestra.

Un ordine costa anche se fallisce. Durante la simulazione gli esiti e le estrazioni successive possono divergere tra le copie. I valori sono una singola proiezione per alternativa, senza stima di efficacia generale. Altri ordini impartiti in seguito possono cambiare la traiettoria.

## Movimenti degli sfollati

La [prova sulla mediazione](MEDIAZIONE.md) lascia una domanda aperta. Nel mondo 37030, come si passa da 8 a 24 sfollati a Morelos? Le [transizioni individuali](SIMULAZIONE.md#movimenti-degli-sfollati) mostrano che nei due rami con ordini si tratta delle **stesse 16 persone**. Al giorno 41 iniziano un episodio ciascuna. Partono da Mesa Grande (8), Monte Atacama (4), Porta Loreto (3) e Mesa Caldera (1). Il luogo di partenza può essere diverso dal domicilio. Senza nuovi ordini nessuna di queste 16 persone è sfollata alla chiusura del 41 o del 46.

| Turni, seme 37030 | Nessun nuovo ordine | Mediazione | Soccorsi |
|---|---:|---:|---:|
| Morelos, giorno 39 | 8 | 8 | 8 |
| Nuovi episodi, giorni 40–46 | 0 | 16 | 16 |
| Rientri o trasferimenti, giorni 40–46 | 0 | 0 | 0 |
| Morelos, giorno 41 | 8 | 24 | 24 |
| Isola, giorno 41 | 458 | 474 | 452 |
| Morelos, giorno 46 | 8 | 24 | 24 |
| Isola, giorno 46 | 464 | 480 | 481 |
| Persone distinte sfollate a Morelos, giorni 39–46 | 8 | 24 | 24 |

### Perché le due alternative attirano gli stessi ingressi

Alla chiusura del giorno 40 Morelos ha servizi 33, scorte 40, tensione 78 e otto sfollati. La valutazione del rifugio è 33 + 40 − 78 − 2 × 8 = −21. I due ordini riescono al giorno 41, prima delle scelte civili. La mediazione riduce la tensione di 26 punti. I soccorsi aumentano le scorte di 26. Nelle rispettive copie il valore passa così a +5 prima degli spostamenti.

Chi valuta la fuga cerca un centro vicino che superi di oltre otto punti la migliore opzione già esaminata. Il centro deve essere diverso dal domicilio e avere meno di 17 sfollati con la densità di questa prova. Il confronto usa le presenze della sera precedente per tutte le scelte del giorno. Per questo 16 ingressi simultanei possono portare il conteggio a 24. La soglia è un criterio di scelta, senza prenotazione dei posti.

Nel ramo Soccorsi al giorno 41 si contano 16 sfollati in più a Morelos ma sei in meno sull’isola rispetto al riferimento. Negli altri distretti insieme la differenza è −22. Al giorno 46 lo scarto sull’isola è invece +17. La disponibilità degli altri centri, gli spostamenti e il percorso casuale possono divergere. L’esempio non isola una sola causa delle variazioni nazionali.

### Un rientro seguito da un nuovo episodio

Con Turni, seme 1994, Los Verado conta 19 sfollati al giorno 56. Nei sette giorni successivi si registrano sei episodi e undici rientri. Restano 14 sfollati al giorno 63. Le persone distinte sono 23 perché Jorge Nunes e Rui Ferro erano già nel centro, rientrano al giorno 61 e ricominciano un episodio a Los Verado al 63.

### Reading the two examples

In Morelos, seed 37030, both successful orders improve the shelter score by 26 before the day 41 moves. Mediation reduces tension and relief increases supplies. All decisions use the previous count of eight displaced people. The admission check does not reserve places. The same 16 people begin new episodes in both alternatives. With relief, the local count is 16 higher while the island count is six lower than baseline that day. Local movements cannot identify a single cause for the island total. In Los Verado, seed 1994, 19 initial residents in shelter plus six new episodes minus eleven returns leave 14 at the final close. Two people return and then seek shelter there again, so 23 distinct people appear across the window.

## Ospitalità

L'[opzione del laboratorio](SIMULAZIONE.md#ospitalità) permette a un nucleo di accogliere uno sfollato già presente nel centro. Il costo è misurato nel bisogno personale. Chi ospita assume due punti e l'ospite ne risparmia due, prima dell'eventuale Mutuo aiuto. Non si aggiungono scorte e nessuno cambia distretto per trovare un posto. Nel giorno successivo il bisogno aggiornato entra nelle normali decisioni. Gli sfollati continuano a scegliere se rientrare.

Per evitare che ogni mattina un nuovo candidato sostituisca chi è già accolto, il soggiorno ha precedenza fino a tre giorni, finché entrambi sono idonei. Poi ciascuno riposa per due chiusure. Un diverso convivente può offrire il posto libero. Questo riposo limita il carico individuale. Il vincolo di una sola coppia per nucleo limita quello simultaneo. La persona meno bisognosa rappresenta il nucleo per ridurre il costo su chi ha già necessità elevate. I casi a parità si risolvono per indice. Ciò rende la scelta replicabile ma favorisce gli indici bassi in caso di parità ripetute.

### Santa Helena, giorno 31

Nel mondo 1994, dopo 30 avanzamenti senza ordini, si contano 219 coppie attive sull'isola e 162 persone a riposo. Il massimo locale è 15 a Santa Helena. Joao Bravo accoglie Mario Ramos per il primo giorno. Il bisogno di Joao passa da 50 a 52, quello di Mario da 68 a 66. La somma resta 118. Dall'inizio si sono accumulate 2.498 giornate di coppia, quindi 4.996 giornate individuali. Questi conteggi non misurano il numero di persone diverse né dimostrano un beneficio complessivo. La disponibilità è una regola di gioco sintetica, senza dati empirici sulle abitazioni o sul consenso dei conviventi.

### Hosting

One place per household is available to a displaced person already in the district. Existing eligible pairs take priority for up to three days. Each partner then rests for two closes, leaving other household members free to offer the place. Hosts take two points of need and guests save two before Mutual aid. On day 31, seed 1994, the island has 219 pairs and 162 people resting. The cumulative 2,498 pair-days count repeated days, not distinct people. The model describes a local exchange with no direct change of shelter or return decision.

## Soccorsi agli sfollati

**Che cosa accade alle persone che oggi sono sfollate in questo centro?** Il confronto dal pannello Ospitalità segue le stesse persone nei due futuri. Se si contassero ogni sera soltanto gli ospiti, la composizione del gruppo dipenderebbe dalla disponibilità dei posti e dal bisogno stesso. Qui una persona rimane nel confronto anche quando trova posto, lo perde o rientra a casa. La [scheda Movimenti](#movimenti-degli-sfollati) risponde a una domanda diversa, relativa alle presenze nel distretto.

### Santa Helena dal giorno 31 al 38

Per la [replica](SIMULAZIONE.md#soccorsi-agli-sfollati) usare Ospitalità e seme 1994. Dei 16 sfollati presenti al giorno 31, 15 hanno un ospitante. Ogni ramo segue tutti e 16 per sette chiusure successive, per un totale di 112 giornate-persona. Gli ordini già impartiti, se presenti, proseguono. Il nuovo invio di soccorsi qui richiede quattro giorni e costa nove crediti, con un rischio di insuccesso del 35%. La missione riesce al giorno 35.

| Giorno | Bisogno totale senza nuovo ordine | Con soccorsi | Persone sopra 68 senza / con | Ospiti senza / con |
|---:|---:|---:|---:|---:|
| 32 | 1.169 | 1.169 | 16 / 16 | 0 / 0 |
| 33 | 1.166 | 1.166 | 16 / 16 | 1 / 1 |
| 34 | 1.278 | 1.278 | 16 / 16 | 0 / 0 |
| 35 | 1.390 | 1.136 | 16 / 16 | 0 / 15 |
| 36 | 1.440 | 1.000 | 16 / 0 | 0 / 12 |
| 37 | 1.440 | 936 | 16 / 0 | 0 / 12 |
| 38 | 1.408 | 984 | 16 / 0 | 0 / 4 |
| Totali | 9.291 | 7.669 | 112 / 64 | 1 / 44 |

Il bisogno medio per persona e per giorno è 9.291 / 112 = 83,0 nel riferimento e 7.669 / 112 = 68,5 con l’invio, arrotondando solo a video. Al giorno 35, quando arrivano gli aiuti, il bisogno totale è già più basso e 15 persone del gruppo hanno un ospitante. Tutte e 16 superano ancora 68. Solo dal giorno 36 nessuna supera più la soglia nella copia con soccorsi. Nessuno rientra durante la settimana. Il confronto non separa l’azione delle scorte, del sostegno locale e degli altri meccanismi della simulazione e non misura il costo per gli ospitanti.

### Quando rientri e sfollati finali si sovrappongono

A Los Verado, con lo stesso scenario e seme al giorno 56, il gruppo comprende 18 persone. Senza nuovi ordini, al giorno 63 si contano 10 persone rientrate almeno una volta e 11 sfollate alla fine. Le 8 mai rientrate sono ancora sfollate. Altre 3 sono rientrate e poi ripartite. Per questo la somma delle ultime due righe relative alle persone può superare la dimensione iniziale del gruppo.

### Relief for displaced people

In the Hosting scenario, seed 1994, 15 of the 16 displaced people at Santa Helena have a host on day 31. Both projections follow all 16 through days 32–38, wherever they go. Across 112 person-days, total need is 9,291 without a new order and 7,669 with relief. On day 35, when aid arrives, all 16 still exceed 68 even though 15 now have a host. From day 36 onward no member exceeds 68 in the relief branch. This example does not isolate a single mechanism or measure the hosts’ burden. In Los Verado on day 56, the group of 18 includes ten people who return home during the following week without new orders. Eleven are displaced at the end, including three who returned and left again.

## Rientri

Una persona può essere fra i rientrati della settimana e risultare nuovamente sfollata all’ultima chiusura. La scheda confronta i due percorsi della stessa persona nel [gruppo degli sfollati](#soccorsi-agli-sfollati). Il giorno iniziale serve per leggere la prima transizione. Le sette sere successive alimentano i totali della previsione.

### Miguel Guerra, Los Verado

Nel [caso 38007](SIMULAZIONE.md#rientri), Miguel Guerra, ID 434, è il primo dei 17 sfollati di Los Verado al giorno 31. Le due colonne riportano il distretto e il bisogno alla chiusura. Un asterisco indica un soggiorno come ospite.

| Giorno | Nessun nuovo ordine | Soccorsi | Stato o evento in entrambi i rami |
|---:|---|---|---|
| 31 | Los Verado 72 | Los Verado 72 | Sfollato alla partenza del confronto |
| 32 | Los Verado 69 * | Los Verado 69 * | Sfollato |
| 33 | Los Verado 76 | Los Verado 76 | Sfollato |
| 34 | Ometepe 69 | Ometepe 69 | Primo rientro |
| 35 | Ometepe 62 | Ometepe 62 | Non sfollato |
| 36 | Santa Helena 67 * | Estanchias Goucho 67 * | Nuovo sfollamento |
| 37 | Santa Helena 74 | Estanchias Goucho 67 * | Sfollato |
| 38 | Santa Helena 75 | Estanchias Goucho 74 | Sfollato alla fine |

Teresa Guerra rientra al giorno 35 e Rosa Sosa al 36. Dei 17 membri tre rientrano almeno una volta. Quattordici non rientrano e Miguel riparte. Alla fine si contano quindi quindici sfollati del gruppo in entrambi i rami. Il totale nel distretto è invece 20 senza ordine e 21 con i soccorsi, inclusi gli arrivi che non appartengono al gruppo. I dati sono descritti anche nello [studio sui soccorsi](OSPITI.md).

### Il confronto di Carrillos

Nel seme 38019 al giorno 31 il gruppo di Carrillos comprende 18 membri. Senza un nuovo ordine Fabio Batista (690), Luisa Mesa (708) e Miguel Serra (718) rientrano a Matto Hanmos il giorno 38. Con i soccorsi nessuno rientra nella finestra. Fabio al giorno 38 ha bisogno 67 a Matto Hanmos nel riferimento e 52 a Carrillos nel ramo con soccorsi. Un bisogno inferiore può accompagnarsi a un rientro più tardivo o assente nella settimana. Il confronto non isola una causa né prevede oltre la data finale.

### Returns

In world 38007, Miguel Guerra returns to Ometepe on day 34 and starts a new displacement episode on day 36. He is among the three returnees and the fifteen displaced members at the end in both branches. A transfer would have kept him displaced throughout. In world 38019 three people return to Matto Hanmos on day 38 without an order and none with relief. The forecasts describe alternative outcomes, without establishing why an individual returned.

## Carico

Un nucleo può cambiare offerente quando il primo membro è a riposo. In [Carico](../scenari/carico.cfg) l’intero nucleo conserva anche una memoria dell’ospitalità recente. Chi accoglie per tre giorni di seguito partendo da zero chiude a 2, 4 e 6. Il rinnovo può superare la soglia per rispettare un soggiorno in corso. Tre giorni senza ospite riportano il carico a 5, 4 e 3. Solo dal mattino successivo si può offrire un nuovo posto. Il riposo personale continua a valere. Soglia e tempi sono ipotesi di gioco.

Al giorno 31, seme 1994 senza ordini, sull’isola 185 nuclei ospitano, 107 hanno un’offerta bloccata dal carico, 44 sono idonei senza ospite e 105 non hanno membri idonei. A Iguala i conteggi sono 2, 12, 0 e 1. Il capofila dà il nome al nucleo anche se offre un altro membro. Il nucleo 134 parte da 4 e scende a 3 dopo il blocco.

Nella [partita di confronto](../scenari/ospitalita.cfg) si osservano 219 coppie attive. Lo scarto è di 34 coppie. I 107 blocchi contano anche offerte per cui poteva mancare la domanda. Le scelte dei giorni precedenti possono aver cambiato le condizioni dei due mondi. Questa singola giornata non permette di stimare un effetto generale. [Regole e replica](SIMULAZIONE.md#carico).

**Load.** Personal rest applies to individuals. The optional household rule also remembers hosting by other members. Continuing stays take priority over new offers. On day 31 of seed 1994 there are 185 active pairs with Load and 219 without it. The 107 blocked households include potential offers for which there may have been no demand.

## Sostegno

Come cambia l’accoglienza di un centro se il giocatore invia i soccorsi? La scheda [Soccorsi](../scenari/ospitalita.cfg) segue nel tempo chi era sfollato sul posto alla partenza. **Sostegno** conta invece ogni sera le persone sfollate che si trovano nel centro in quel momento. Chi rientra esce dal conteggio e i nuovi arrivi vi entrano. L’offerta dipende dai nuclei domiciliati nel centro. Il capofila conserva il carico anche quando ospita un altro membro.

Da [carico.cfg](../scenari/carico.cfg), seme 1994, lasciare trascorrere 30 giorni senza ordini. D → Ospitalità → Carico → Più blocchi → Sostegno seleziona Iguala. La giornata corrente compare a parte. Ognuna delle altre colonne somma sette chiusure, dal giorno 32 al 38. I 15 nuclei residenti danno quindi 105 giornate-nucleo.

| Misura | Giorno 31 | Nessun nuovo ordine | Soccorsi |
|---|---:|---:|---:|
| Nuclei residenti | 15 | 105 | 105 |
| Carico totale | 64 | 572 | 562 |
| Nuclei che ospitano | 2 | 40 | 42 |
| Offerte bloccate | 12 | 43 | 56 |
| Nuclei idonei liberi | 0 | 0 | 1 |
| Sfollati presenti | 12 | 120 | 120 |
| Sfollati senza ospitante | 10 | 80 | 78 |
| Bisogno di tutti gli sfollati | 788 | 8.504 | 6.627 |

Per entrambe le alternative gli sfollati passano da 12 a 18 al giorno 33. A parità di giorni-persona il bisogno medio scende da 8.504 / 120 = 70,87 a 6.627 / 120 = 55,23. Le giornate senza ospitante calano di due mentre le offerte bloccate aumentano di 13. Un blocco richiede che esista un offerente altrimenti idoneo. Al giorno 38, senza il nuovo ordine, nessuno dei 15 nuclei ha un membro idoneo. I blocchi sono zero e tutti i 18 sfollati rimangono senza ospitante.

Al giorno 36 con i soccorsi il nucleo 122 di Ana Carro è libero. Dei 15 sfollati senza ospitante, 14 hanno bisogno 44. Il quindicesimo, Pedro Pena, ha bisogno 46 ma è a riposo. Anche 9 dei primi 14 sono a riposo. La classificazione per bisogno e quella per riposo si sovrappongono. Contare le persone senza ospitante non misura quante richieste ammissibili rimangono in attesa.

[La previsione](SIMULAZIONE.md#sostegno) confronta due copie dello stesso mondo per una decisione nel gioco. L’ordine può fallire. La composizione della popolazione e la sequenza successiva degli eventi possono cambiare. Il risultato di una partita non misura l’efficacia dei soccorsi in generale.

**Support.** Count resident households and the displaced people actually present each evening. In Iguala, seed 1994, days 32–38, relief raises blocked offers from 43 to 56 household-days. Days without a host fall from 80 to 78 of 120 displaced person-days. On day 36 one eligible household is free. Ten of the 15 displaced people without hosts are resting. Each of the remaining five has need below 45. On day 38 without relief, zero offers are blocked because no household has an eligible member.

## Consigli

Un consiglio può unirsi autonomamente alla coalizione. Ogni dieci giorni viene esaminato un solo centro dell’isola. La scelta del centro dipende dal giorno e dal seme. Un centro idoneo può quindi attendere a lungo prima di essere esaminato. La seduta richiede insieme quattro condizioni.

| Requisito | Ammissione | Esempio di esclusione |
|---|---|---|
| Patto locale | Assente | Patto già in vigore |
| Consenso civile | Almeno 62% | 61% |
| Servizi | Da 29 in su | 28 |
| Tensione | Fino a 71 | 72 |

### Una seduta a Matto Hanmos

Avviare [Turni](../scenari/turni.cfg), seme 1994, e lasciare passare 38 giorni senza ordini. Nel laboratorio scegliere **D → Governo → Consigli**. Al giorno 39 le due previsioni guardano entrambe al 40. Il centro selezionato, Matto Hanmos, ha consenso civile al 69%, servizi a 61, tensione a 69 e nessun patto. Il consiglio aderisce. La fiducia sale da 35 a 36. La verifica nazionale usa la fotografia dei patti scattata poco prima e ne conta zero. Alla chiusura risulta un patto.

Avanzando di un giorno, Governo guarda al 41 e Consigli al 50. A Santa Helena i servizi a 33 superano la soglia ma il consenso è al 40% e la tensione a 80. Anche portando una sola di queste due grandezze entro i limiti, a parità di tutto il resto l’altra impedirebbe l’adesione. Un ordine può cambiare anche altri indicatori. Tornare a Consigli dopo la conferma per leggere la nuova previsione.

### Controllo di sviluppo

Per i semi 1994–2001 dello stesso scenario, senza nuovi ordini, le prime dodici sedute di ciascun mondo danno 96 osservazioni. Si registrano 11 adesioni e 47 sedute con almeno due condizioni sfavorevoli. Le esclusioni per requisito sono sovrapposte. Due centri hanno già un patto alla seduta, 76 hanno consenso troppo basso, 7 servizi insufficienti e 55 tensione troppo alta. Gli intervalli osservati partono dai giorni 1, 11, 21 fino a 111. In questi intervalli si verificano anche sei revoche locali nell’isola. Il conteggio esclude i passaggi tra la seduta e l’avvio della finestra successiva.

La [previsione](SIMULAZIONE.md#consigli) conserva gli impegni presi. La lettura non fa avanzare il gioco e i dati completi restano riservati al laboratorio. La frequenza nei mondi di sviluppo descrive soltanto questi casi.

**Councils.** One district is considered every ten days. It can join if there is no pact, civil support is at least 62%, services exceed 28 and tension is below 72. At Matto Hanmos on day 40 the new pact counts at the close. The national snapshot still has zero pacts while trust increases from 35 to 36. On day 50 Santa Helena misses both the support and tension requirements. In 96 development meetings there are 11 accessions and 47 cases with multiple unmet conditions.

## Rinvio

**Ipotesi di gioco.** Una crisi passeggera può lasciare intatta un’alleanza se il consiglio dispone di tempo per riesaminarla. Tre chiusure consentono di osservare un cambiamento prima della verifica e sono meno di un ciclo di dieci giorni fra sedute. Il patto continua a valere nel frattempo. Il rinvio è automatico. Se la crisi persiste, il consiglio revoca senza estrarre una seconda volta la probabilità di crisi. Una conferma conserva il patto senza dare punti di fiducia.

[Rinvio](../scenari/rinvio.cfg) aggiunge solo `review=1` al controllo [Turni](../scenari/turni.cfg). In Nuova partita l’opzione richiede il laboratorio. La consultazione passa da **D → Governo → Consigli → Rinvio**. Il pannello mostra cause attuali e data del riesame. Consigli o Esc torna alla previsione fino alla prossima seduta. [Regole e salvataggi](SIMULAZIONE.md#rinvio).

### Due esiti nel seme 2001

- Al giorno 63 Sierra Compos ha tensione 83 e consenso 36%. Il patto rimane in vigore per le chiusure 63, 64 e 65. Al giorno 66 la tensione è ancora 89 e il consiglio revoca. La fiducia passa da 41 a 25. Due punti dipendono dalla revoca e altri quattordici dal ritorno della giunta nella stessa giornata.
- A Nueva Laguana la tensione passa da 92 al giorno 87 a 72 al giorno 90. Il consenso al riesame è 81%. Il consiglio conferma e la fiducia rimane a 25. Per conservare un patto valgono i requisiti del riesame. L’adesione spontanea richiederebbe tensione strettamente inferiore a 72.

### Misure di sviluppo

Senza ordini, sommare i patti attivi alla fine di ogni giorno dal 2 al 121. Un patto in vigore per dieci sere conta dieci giornate. Il conteggio include quelle in attesa di riesame. La seconda misura è il totale dei patti alla sola chiusura del giorno 121.

| Seme | Giornate Turni | Giornate Rinvio | Nuovi rinvii | Conferme | Patti finali Turni / Rinvio |
|---|---:|---:|---:|---:|---:|
| 1994 | 82 | 82 | 0 | 0 | 1 / 1 |
| 1995 | 131 | 134 | 1 | 0 | 1 / 1 |
| 1996 | 0 | 0 | 0 | 0 | 0 / 0 |
| 1997 | 97 | 100 | 1 | 0 | 1 / 1 |
| 1998 | 58 | 61 | 1 | 0 | 1 / 1 |
| 1999 | 46 | 49 | 1 | 0 | 0 / 0 |
| 2000 | 92 | 92 | 0 | 0 | 1 / 1 |
| 2001 | 120 | 158 | 2 | 1 | 0 / 1 |
| Totale | 626 | 676 | 6 | 1 | 5 / 6 |

Cinque rinvii su sei si concludono con una revoca. In quattro mondi il conteggio cresce di tre giornate senza differenze nei patti finali. Il seme 2001 spiega 38 delle 50 giornate aggiuntive e l’unico scarto finale. Il numero di cambi di governo coincide in ciascuna coppia. Una durata maggiore incorpora direttamente l’attesa prevista dalle regole. Queste otto coppie di sviluppo non dimostrano un rafforzamento generalizzato delle alleanze.

**Review.** The design hypothesis is that waiting three days can let a temporary crisis pass while the pact remains active. A persistent crisis triggers revocation without another draw. Across eight development seeds without orders, counts over days 2–121 rise from 626 to 676 active pact-days. Five of six reviews end in revocation. Seed 2001 alone accounts for 38 extra pact-days and the only difference at day 121. Counting the waiting period increases duration by construction. These examples do not establish a general improvement.

## Durata

**Il patto supera la crisi o resta attivo soltanto durante l’attesa?** Nel laboratorio con Rinvio la scheda Durata confronta la revoca immediata con il riesame dopo tre giorni. Si parte dalla stessa partita. Un rinvio già aperto impedisce il confronto, perché la scelta immediata avrebbe dovuto avvenire in passato. Una volta concluso il riesame si può confrontare di nuovo il futuro.

La finestra di dieci sere copre una seduta ordinaria dei consigli e lascia spazio per un riesame iniziato abbastanza presto. Una finestra avviata a ridosso del limite del calendario può essere più breve. I patti in esame contano fra quelli attivi. Per capire se una differenza dura oltre il riesame, leggere anche i patti attivi all’ultima chiusura e quanti di questi sono ancora in esame.

### Due partenze dallo stesso mondo

Avviare [Rinvio](../scenari/rinvio.cfg) con seme 2001 e avanzare senza ordini. Scegliere **D → Governo → Consigli → Rinvio → Durata**. Le celle indicano prima la revoca immediata, poi il rinvio. La differenza nell’interfaccia sottrae la prima dalla seconda.

| Misura | Dal giorno 62, sere 63–72 | Dal giorno 86, sere 87–96 |
|---|---:|---:|
| Giornate di patto | 10 / 13 | 0 / 10 |
| Di cui in attesa | 0 / 3 | 0 / 3 |
| Rinvii aperti | 0 / 1 | 0 / 1 |
| Patti confermati | 0 / 0 | 0 / 1 |
| Revoche locali | 1 / 1 | 1 / 0 |
| Passaggi di governo | 1 / 1 | 0 / 0 |
| Sere con governo civile | 3 / 3 | 0 / 0 |
| Patti all’ultima chiusura | 1 / 1 | 0 / 1 |
| Di cui in esame | 0 / 0 | 0 / 0 |
| Fiducia all’ultima chiusura | 25 / 25 | 21 / 25 |

Al giorno 62 le tre giornate aggiuntive sono esattamente quelle di attesa a Sierra Compos. La revoca slitta dal giorno 63 al 66. La finestra contiene lo stesso numero di passaggi di governo e finisce con lo stesso numero di patti.

Al giorno 86 il patto di Nueva Laguana resta attivo nelle tre sere di attesa, dal giorno 87 all’89, e in altre sette dopo la conferma, dal 90 al 96. La fiducia finale differisce di quattro punti. Due derivano dalla revoca immediata e altri due dalla penalità al giorno 90 per l’assenza di patti alla verifica nazionale. La conferma da sola non assegna fiducia.

### Verifiche di sviluppo

Fra 112 partenze programmate su otto semi, due cadono durante un’attesa. In 101 delle 110 coppie valide le giornate di patto coincidono. In nove aumentano con il rinvio. Solo tre mostrano anche un patto in più alla fine. In una di queste il riesame è ancora aperto. Le altre due osservano la medesima conferma di Nueva Laguana da date diverse. Le finestre sovrapposte possono quindi duplicare un episodio. Sono [prove funzionali](SIMULAZIONE.md#durata), senza una stima generale dell’efficacia del rinvio.

**Duration.** The ten-evening horizon covers one regular council meeting unless the calendar ends earlier. Waiting days already count towards active pact-days. In seed 2001 starting on day 62 all three extra pact-days are waiting days, with one pact left under either rule. Starting on day 86, the pact remains active for three waiting days and seven days after confirmation. The closing difference in trust also includes the day 90 penalty for having no pacts. Overlapping windows can count the same episode twice.

## Fonti

La campagna affida sei indicatori alle fonti locali. La scheda Fonti aggiunge limiti prudenti per chi deve decidere se fidarsi di una stima. I limiti dipendono dalla qualità delle fonti e dalla possibile intensità delle voci. Una fonte migliore riduce lo scarto massimo a parità di voci. Il modello non assegna probabilità ai valori interni alla fascia.

Dal primo giorno di [campagna](../scenari/sao.cfg), seme 1994, selezionare Nueva Laguana e premere **I → Fonti**. Il rapporto indica qualità 92. L’opposizione è stimata al 69% con estremi inclusi 68 e 70. Il limite di un punto per lato vale qui anche per gli altri indicatori. Danni mostra 1 fra 0 e 2. Il rapporto è consultabile senza spesa né avanzamento del tempo. Stato locale o Esc torna al distretto. Il laboratorio conserva gli indicatori esatti.

### Perché considerare più intensità di voci

Una stima bassa delle voci può sottovalutare anche quanto siano distorte le altre informazioni. La fascia prudente ammette tutte le intensità compatibili col rapporto. La [formula dei danni](SIMULAZIONE.md#fonti) usa invece le voci già stimate. Per questo la sua fascia può essere più stretta.

Nel controllo di sviluppo su otto semi, 26 centri, sei date e sei indicatori, tutte le 7.488 letture hanno incluso il corrispondente valore del modello. Usando direttamente la stima delle voci come se fosse esatta per tutti i canali, 159 letture lo avrebbero escluso. L’ampiezza media, differenza tra limite superiore e inferiore, cresce da 22,19 a 24,63 punti. Queste misure controllano la coerenza delle regole. Non rappresentano frequenze previste per la prossima partita.

**Intel.** Campaign reports show inclusive bounds for six estimates. At Nueva Laguana on day 1 of seed 1994, opposition is estimated at 69% with bounds of 68% and 70%. All 7,488 development readings covered the model value. Treating the rumour estimate as exact for every channel missed 159 readings. These are bounds under the game rules. They assign no probabilities to individual values.

## Bollettino

[Il laboratorio di crisi con bollettino](../scenari/bollettino.cfg) permette di distinguere l’imprecisione di una fonte dall’invecchiamento del dato. Seleziona un centro e apri **I → Bollettino**. Per altri scenari premi B in Nuova partita nel laboratorio. Ai giorni 1, 4, 7 e successivi ogni centro sostituisce le stime con quelle che produrrebbe il metodo di campagna sul suo stato attuale.

A Nueva Laguana, seme 1994 senza ordini, i servizi valgono 35 al giorno 1. La stima è 37. Al giorno 3 il valore è 40. Il divario di +3 somma una crescita di 5 e uno scarto iniziale di −2. La qualità 92 riguarda il giorno 1. La lettura non aggiorna le stime.

Nei semi di sviluppo 1994–2001, giorni 1–30 senza ordini, le somme degli scarti assoluti fra dato attuale e stima sono 99.036, 101.410 e 102.998 per età di zero, uno e due giorni. Ogni gruppo include 12.480 letture, sei indicatori per centro. L’aumento aggregato può nascondere singoli scarti che si restringono. Le osservazioni condividono mondi ed emissioni.

**Bulletin.** In the sandbox, press B during setup and open I → Bulletin on the map. Every third day from day 1 the game records campaign estimates alongside exact sandbox readings. The gap combines change since publication and the initial estimation error. Orders do not refresh it.
