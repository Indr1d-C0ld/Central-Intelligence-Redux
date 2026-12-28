# Sao Madrigal · Progetto di gioco

Edizione nativa, modelli SAO_3, SAO_5 e SAO_6. I dati di campagna provengono dal disco fornito. I numeri del modello sono parametri ludici. La simulazione permette di confrontare ipotesi all'interno dello stesso sistema di regole.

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
