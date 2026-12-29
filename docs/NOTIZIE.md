# Sao Madrigal · Familiarità e opinione / Familiarity and opinion

[Italiano](#italiano) · [English](#english) · [Replica / Replication](#replica--replication)

## Italiano

**In 27 coppie su 32 la familiarità riduce lo scarto fra opinione e consenso locale. La riduzione mediana è di 0,01527 punti, inferiore alla soglia prestabilita di 0,10.** In cinque coppie lo scarto aumenta. Il campione mostra quindi una direzione frequente e una variazione tipica piccola. Il criterio scelto per descrivere un cambiamento consistente non è soddisfatto.

### Due partite da confrontare

Avvia [Legami](../scenari/legami.cfg) e [Provenienza](../scenari/provenienza.cfg) con lo stesso seme. Nella variante, ogni messaggio ricevuto dallo stesso distretto aumenta di uno la familiarità con la fonte. La distanza la riduce di uno. La scala va da −4 a +4. Per il solo segnale di opinione, alla fiducia si somma tre volte la familiarità e si limita il risultato fra 5 e 95. In **P → Legami → Ascolto** confronta i pesi delle fonti. Con Provenienza puoi anche aprire **Traccia** per distinguere il luogo dello scambio dalla posizione odierna.

Il seme 34018 mostra la riduzione maggiore dello scarto medio (−0,05160 punti). Il 34020 mostra l'aumento maggiore (+0,14087). Nel secondo caso il tempo in rifugio cresce da 28.251 a 29.353 giorni-persona, mentre gli sfollati presenti al giorno 91 scendono da 500 a 497. La durata cumulata e il totale finale rispondono a domande diverse. Questi due esempi sono stati scelti dopo la raccolta per mostrare gli estremi. I risultati includono tutte le coppie.

### Protocollo fissato prima della raccolta

L'ipotesi era che dare più peso alle persone con cui si è condiviso il distretto riducesse lo scarto medio. Il piano del 29 dicembre 2026 prevedeva anche di segnalare aumenti e cambiamenti trascurabili. Abbiamo verificato le impronte del protocollo, del modello e delle configurazioni prima di usare i semi e mantenuto invariata la taratura.

- **Campione.** Esclusi i semi di sviluppo 1994–2001. Per ogni seme da 34001 a 34032 inclusi, due partite con la stessa popolazione e le stesse condizioni iniziali. Cambia solo `provenance=1`. Nessun ordine, 90 avanzamenti dalla sera del giorno 1 alla sera del 91.
- **Destinatari.** Tutti i 1.300 civili con indice maggiore di uno, `unit` falso e `roleId` diverso da 3. Inclusi gli sfollati e chi non riceve notizie. Si considerano entrambe le fonti di ogni civile, qualunque sia il loro ruolo.
- **Esito primario.** Dopo ogni aggiornamento dal giorno 2 al 91, calcolare per ciascun civile il valore assoluto della differenza fra `opinion` e `support` nel distretto in cui si trova a fine giornata. Sommare gli interi e dividere per 117.000 solo per presentare la media di una partita.
- **Criterio.** Per ogni seme sottrarre Legami da Provenienza. Calcolare le direzioni prima di arrotondare e la mediana come media delle differenze ordinate in posizione 16 e 17. Per descrivere un cambiamento consistente servivano almeno 24 coppie nella stessa direzione e una mediana in quella direzione di almeno 0,10 punti in valore assoluto. Questa convenzione descrittiva non misura la significatività statistica.

### Risultati per coppia

Gli scarti medi di opinione sono **6,56891 punti con Legami** e **6,56030 con Provenienza**. Le somme sono 24.594.005 e 24.561.747 su 3.744.000 giornate civili per scenario. Le ultime tre colonne contano le coppie in calo, in parità e in aumento.

| Differenza per seme | Media | Mediana | Minimo | Massimo | ↓ | = | ↑ |
|---|---:|---:|---:|---:|---:|---:|---:|
| Scarto medio di opinione, punti | −0,00862 | −0,01527 | −0,05160 | +0,14087 | 27 | 0 | 5 |
| Giorni-persona in rifugio | +64,875 | 0 | −530 | +1.102 | 2 | 19 | 11 |
| Sfollati al giorno 91 | +0,84375 | 0 | −14 | +17 | 3 | 21 | 8 |

### Notizie e sfollamento

| Misura aggregata sulle 32 partite | Legami | Provenienza |
|---|---:|---:|
| Nuove ricezioni | 4.722.599 | 4.723.182 |
| Somma degli scarti assoluti delle nuove notizie | 50.280.961 | 50.263.333 |
| Scarto medio per nuova notizia, punti | 10,64688 | 10,64184 |
| Riusi attivi | 2.205.643 | 2.205.534 |
| Riusi con almeno una posizione cambiata | 396.213 | 396.279 |
| Quota dei riusi con spostamento | 17,96361% | 17,96749% |
| Giorni-persona in rifugio | 961.233 | 963.309 |
| Sfollati al giorno 91, somma delle partite | 15.882 | 15.909 |

Per ogni nuova ricezione confrontare la stima `report` con il consenso nel distretto della fonte alla sera precedente. Per i riusi contare solo i rapporti di età uno o due all'ascolto. Confrontare le posizioni di fonte e destinatario prima degli spostamenti con quelle dello scambio originario. Il contatto conta una sola volta anche se entrambi hanno cambiato centro. Nel controllo le posizioni storiche sono conservate fuori dal modello. Le due medie relative alle notizie e ai riusi usano rapporti tra somme. Se il denominatore è zero, la misura è assente.

Per lo sfollamento contare a ogni chiusura tutte le persone con `displacedDays > 0`. L'esito a 90 giorni somma le 90 chiusure, il dato finale usa l'ultima. Le misure secondarie non cambiano la decisione sull'ipotesi primaria.

**Limiti.** L'unità del confronto è la coppia di mondi. Giorni, fonti, persone e centri nello stesso mondo possono dipendere gli uni dagli altri. Il seme comune non garantisce estrazioni allineate dopo scelte diverse. Le opinioni dipendono anche da casa, lavoro e segnali passati. Una stima personale può essere lontana dal consenso simulato anche se la fonte gode di fiducia. Mancano osservazioni esterne per estendere i risultati a società reali.

## English

**Familiarity reduced the gap between opinion and local support in 27 of 32 pairs. The median reduction of 0.01527 points fell short of the preset 0.10 threshold.** The gap increased in five pairs. The direction was frequent but the typical change was small. The sample did not meet the criterion for a consistent change.

### Two games to try

Start [Ties](../scenari/legami.cfg) and [Origins](../scenari/provenienza.cfg) with the same seed. In Origins a message from the same district raises familiarity by one. A message from another district lowers it by one. Familiarity ranges from −4 to +4. For the opinion signal alone, the game adds three times familiarity to trust, then limits the result to 5–95. Open **P → Ties → Listening** to compare weights. With Origins, **Trace** also separates the recorded exchange locations from current positions.

Seed 34018 produced the largest decline in the mean gap (−0.05160 points). Seed 34020 produced the largest increase (+0.14087). In the second pair, time in shelter rose from 28,251 to 29,353 person-days, while the number displaced on day 91 fell from 500 to 497. Cumulative duration and the final count answer different questions. These examples were selected after measurement to illustrate the extremes. All pairs contribute to the results.

### Protocol fixed before data collection

The hypothesis was that giving more weight to contacts who shared a district would reduce the mean gap. The plan dated 29 December 2026 also required reporting increases and negligible changes. We checked the recorded hashes of the protocol, simulation and scenarios before using the seeds and kept the parameters fixed.

- **Sample.** Exclude development seeds 1994–2001. For each seed from 34001 to 34032 inclusive, run two games with matching population and starting conditions. Only `provenance=1` differs. Give no orders and advance 90 times from the evening of day 1 through day 91.
- **Recipients.** Include all 1,300 civilians with index above one, `unit` false and `roleId` other than 3. Include displaced residents and those receiving no news. Keep both sources per civilian regardless of source role.
- **Primary outcome.** After the full update on each day from 2 through 91, take each civilian’s absolute difference between `opinion` and `support` in the district they occupy at day’s end. Sum the integer gaps and divide by 117,000 only when presenting each game’s mean.
- **Decision.** For each seed subtract Ties from Origins. Count directions before rounding. Average the 16th and 17th sorted differences for the median. A consistent change required at least 24 pairs in one direction and a median of at least 0.10 points in the same direction in absolute terms. This descriptive convention does not measure statistical significance.

### Paired results

Mean opinion gaps were **6.56891 points with Ties** and **6.56030 with Origins**. The totals were 24,594,005 and 24,561,747 over 3,744,000 civilian-days per scenario. The last three columns count pairs with a decrease, no change or an increase.

| Difference per seed | Mean | Median | Minimum | Maximum | ↓ | = | ↑ |
|---|---:|---:|---:|---:|---:|---:|---:|
| Mean opinion gap, points | −0.00862 | −0.01527 | −0.05160 | +0.14087 | 27 | 0 | 5 |
| Displaced person-days | +64.875 | 0 | −530 | +1,102 | 2 | 19 | 11 |
| Displaced on day 91 | +0.84375 | 0 | −14 | +17 | 3 | 21 | 8 |

### Reports and displacement

| Measure pooled across 32 games | Ties | Origins |
|---|---:|---:|
| New reports received | 4,722,599 | 4,723,182 |
| Sum of absolute gaps for new reports | 50,280,961 | 50,263,333 |
| Mean gap per new report, points | 10.64688 | 10.64184 |
| Active reuses | 2,205,643 | 2,205,534 |
| Reuses with at least one changed location | 396,213 | 396,279 |
| Share of reuses with a location change | 17.96361% | 17.96749% |
| Displaced person-days | 961,233 | 963,309 |
| Displaced on day 91, summed across games | 15,882 | 15,909 |

For each new report compare `report` to support in the source’s district on the previous evening. Count only reuses aged one or two days at listening time. Compare source and recipient locations before movement against their locations at the original exchange. Count a contact once even when both moved. The control tracks past locations outside the model. Mean report gap and share of reuses with movement are ratios of sums. A zero denominator means no result.

Count everyone with `displacedDays > 0` at each daily close. The cumulative outcome sums all 90 closes. The final count uses just the last one. Secondary measures do not change the primary decision.

**Limits.** The unit of comparison is the matched pair of worlds. Days, sources, people and districts in a world may be dependent. A common seed does not guarantee aligned draws after choices diverge. Opinions also reflect home, work and previous signals. A trusted source can still give an estimate far from simulated support. No external observations validate these findings for real societies.

## Replica / Replication

Dalla radice del progetto, con un compilatore C++20, eseguire le due misure in cartelle distinte. Confrontare i risultati byte per byte.

From the project root, use a C++20 compiler and separate output directories for the two measurements. Compare the results byte for byte.

```sh
c++ -std=c++20 -O2 -Isim tests/sim_notizie.cpp sim/sim.cpp sim/io.cpp -o sim_notizie
c++ -std=c++20 -O2 -Isim tests/qa_notizie.cpp sim/sim.cpp sim/io.cpp -o qa_notizie
./sim_notizie prova-a
./qa_notizie prova-b
cmp prova-a/notizie.csv prova-b/notizie.csv
sha256sum prova-a/notizie.csv
```

Le due implementazioni [del modello di misura](../tests/sim_notizie.cpp) e [del controllo indipendente](../tests/qa_notizie.cpp) hanno prodotto file identici di 65 righe, intestazione compresa. Usano la stessa simulazione e osservatori diversi. Le verifiche hanno confrontato sia il totale sia il conteggio finale dello sfollamento con 128 serie del gioco, una per lingua per ciascuna partita. La replica con il seme 34001 controlla anche la ripresa al giorno 46 da un salvataggio SAO_8 e una partita interamente in inglese.

The [measurement program](../tests/sim_notizie.cpp) and [independent check](../tests/qa_notizie.cpp) produced identical 65-line files including the header. They use the same simulation with separate observers. Checks covered both cumulative and final displacement in 128 game histories, one per language for each game. Seed 34001 also tests resuming an SAO_8 save on day 46 and running an entire game in English.

### Colonne / Columns

Per ogni seme crescente compare prima `legami`, poi `provenienza`. Le colonne quantitative contengono interi. Per ripetere i calcoli usare i totali originali.

Seeds appear in ascending order, with `legami` first and `provenienza` second. Numeric values are integers. Repeat calculations from the original totals.

| CSV | Italiano | English |
|---|---|---|
| `seme`, `scenario` | Identificano la partita | Identify the game |
| `giornate_civili` | Denominatore della misura primaria | Primary denominator |
| `scarto_opinione` | Somma degli scarti assoluti a fine giornata | Sum of absolute end-of-day opinion gaps |
| `nuovi`, `scarto_rapporti` | Numero e somma degli scarti assoluti dei nuovi rapporti | Count and sum of absolute gaps for new reports |
| `riusi`, `riusi_spostati` | Riusi totali e sottoinsieme con almeno un luogo diverso | All reuses and subset with at least one changed location |
| `sfollati90`, `sfollati_finali` | Giorni-persona in rifugio e persone ancora sfollate al giorno 91 | Displaced person-days and people still displaced on day 91 |

### Controllo delle versioni / Version check

Le impronte SHA-256 identificano gli input confrontati prima della raccolta e il risultato condiviso. I due documenti di controllo interni sono identificati dalle prime due impronte. Il protocollo bilingue e le impronte dei sei file della simulazione sono riportati qui per chi usa i sorgenti pubblici.

The SHA-256 hashes identify the inputs checked before data collection and the common output. The first two identify internal records. The bilingual protocol and six input hashes are included here for readers using the public source files.

```text
036e923d6d39ac8fb9c90fdd0fa8bab631ff3ad06b7d85323c1ceac38bb39ce1  VALIDAZIONE.md
242e57156b9d0241c66e90fb1bbc842be77dd413339333e572a999169c075f99  modello.sha256
50a810c6906d180d5cf1e839d513240f7eb727d49c612dbea2918fdb64c59303  sim/sim.cpp
744db278086b041fa934648f54f488117b90f92be122e4d81baa6dba400827a5  sim/sim.hpp
4ccb763c6b4853da589224333f43b4753e8c991d59e66c9f35effb53533dc159  sim/io.cpp
2ec5f4e511cfabfad2c4ca9059f929108c4be9e2457877514eb829ed2a3235d9  sim/luoghi.inc
aa02ad026b0c2d8d2574c6543524f6a81059cd54f00eb13b8edd8aa9ed7ff7a2  scenari/legami.cfg
763a995c3880a16a282329ef46bcbd0ad74ce654c74b3e80a97bebde2474940c  scenari/provenienza.cfg
11a5861952f0fa5e8b00ba8f7e4ba00971a0d3680694df258f70e88edb4c8842  notizie.csv
```
