# Sao Madrigal · Mutuo aiuto e bisogno civile / Mutual aid and civilian need

[Italiano](#italiano) · [English](#english) · [32 coppie / 32 pairs](#32-coppie--32-pairs) · [Replica / Replication](#replica--replication)

## Italiano

**L’aiuto tra contatti riduce con regolarità le giornate di forte bisogno?** Su 32 coppie di partite il bisogno sopra 68 diminuisce in 23 e aumenta in 9. La mediana scende di 0,20983 punti percentuali. L’entità del calo supera la soglia prevista, ma servivano almeno 24 diminuzioni. **Il criterio prestabilito resta quindi insoddisfatto.**

### Come leggere il confronto

In [Legami](../scenari/legami.cfg) i civili si scambiano informazioni. [Mutuo aiuto](../scenari/mutuo.cfg) aggiunge solo `mutual=1`. Dopo gli spostamenti e l’aggiornamento dei bisogni, un civile sopra 68 può ricevere aiuto da un vicino o collega civile presente nello stesso distretto con bisogno al massimo 60. Il bisogno di chi riceve scende di quattro punti, quello di chi dona sale di quattro. Si dà priorità alle richieste più gravi e si risolvono le parità con un sorteggio ripetibile. Ogni persona può partecipare una volta al giorno.

In **I → Richieste** confronta i conteggi locali. In **P → Profilo → Mutuo aiuto** puoi controllare chi ha pagato il costo di uno scambio. Per le regole del modello vedi [Mutuo aiuto](SIMULAZIONE.md#mutuo-aiuto). La previsione di Soccorsi della scheda locale rappresenta una scelta distinta. Lo studio non impartisce ordini.

### Protocollo fissato prima della raccolta

Il 29 dicembre 2026 abbiamo fissato campione, indicatore e criterio. Prima di aprire il campione abbiamo controllato le impronte del protocollo, della simulazione e degli scenari. La taratura è rimasta invariata.

1. Per ogni seme da 35001 a 35032, due mondi con stesso generatore casuale iniziale, persone, contatti, agenti e condizioni locali. Esclusi i semi di sviluppo 1994–2001. Partenza al giorno 1, con 90 avanzamenti singoli e osservazioni dal giorno 2 al 91 incluso.
2. Tutti i 1.300 civili con indice maggiore di 1, `unit` falso e `roleId` diverso da 3 contribuiscono ogni giorno. Una giornata civile equivale a una persona osservata a fine giorno. Il denominatore è 117.000 per mondo, 3.744.000 per variante.
3. Per ogni coppia sottrarre le giornate con bisogno finale sopra 68 di Legami da quelle di Mutuo aiuto, dividere per 117.000 e moltiplicare per 100. Usare i valori interi prima dell’arrotondamento e la media degli scarti ordinati al 16° e 17° posto per la mediana.
4. La regola per una riduzione consistente richiede almeno 24 scarti negativi e mediana ≤ −0,10 punti percentuali. Per l’esito opposto richiede almeno 24 scarti positivi e mediana ≥ +0,10. Un decimo di punto corrisponde a 117 giornate in un mondo. Negli altri casi il criterio non è raggiunto. Le misure secondarie non modificano la decisione.

### Risultati nelle 32 coppie

| Differenza per seme, Mutuo aiuto meno Legami | Media | Mediana | Minimo | Massimo | ↓ | = | ↑ |
|---|---:|---:|---:|---:|---:|---:|---:|
| Giornate sopra 68 | −347,5 | −245,5 | −4.092 | +894 | 23 | 0 | 9 |
| Quota sopra 68, punti percentuali | −0,29701 | −0,20983 | −3,49744 | +0,76410 | 23 | 0 | 9 |
| Richieste scoperte | −768,15625 | −632,5 | −4.557 | +499 | 28 | 0 | 4 |
| Quota sopra 68 tra sfollati, punti percentuali | −0,73696 | −0,66307 | −1,63768 | −0,27116 | 32 | 0 | 0 |
| Quota sopra 68 tra non sfollati, punti percentuali | −0,15545 | −0,08445 | −3,18776 | +1,14483 | 23 | 0 | 9 |
| Giornate in rifugio | +3,9375 | +28 | −1.228 | +631 | 13 | 1 | 18 |
| Sfollati al giorno 91 | −1,5 | +1 | −34 | +18 | 13 | 2 | 17 |

I due scarti centrali sono −246 e −245 giornate. Il seme **35017** mostra la maggiore riduzione. Il seme **35006** mostra l’aumento maggiore, pur registrando 254 passaggi immediati sotto o alla soglia. In quel mondo le richieste prima degli scambi sono 1.148 in più del controllo. Sottraendo i 254 passaggi restano 894 giornate gravi in più. Questi esempi illustrano gli estremi osservati. La tabella per seme conserva tutte le coppie.

### Che cosa accade durante lo scambio

| Totali sulle 32 partite | Legami | Mutuo aiuto |
|---|---:|---:|
| Giornate civili | 3.744.000 | 3.744.000 |
| Bisogno finale sopra 68 | 1.107.707 | 1.096.587 |
| Quota sopra 68 | 29,58619% | 29,28918% |
| Richieste prima dello scambio | 1.107.707 | 1.105.222 |
| Scambi completati | 0 | 22.096 |
| Quota delle richieste servite | 0% | 1,99924% |
| Richieste scoperte | 1.107.707 | 1.083.126 |
| Senza donatore idoneo | — | 1.081.595 |
| Tutti i donatori idonei già impegnati | — | 1.531 |
| Passaggi immediati da sopra 68 a 68 o meno | 0 | 8.635 |
| Donatori distinti, somma dei conteggi per mondo | 0 | 4.051 |
| Riceventi distinti, somma dei conteggi per mondo | 0 | 4.368 |
| Punti trasferiti, contando una sola direzione | 0 | 88.384 |

Una richiesta corrisponde a un bisogno superiore a 68 prima dello scambio. Per Legami si usa il bisogno finale come riferimento e tutte le richieste restano scoperte. Le due cause di esclusione non si applicano. Nel ramo attivo ogni consuntivo locale coincide con il conteggio dei civili nel distretto effettivo. Gli scambi rispettano reciprocità e saldo zero. La somma dei bisogni resta invariata durante la fase di aiuto.

**Il 39,07947% degli scambi porta il ricevente a 68 o meno.** La riduzione complessiva di 11.120 giornate deriva da 2.485 richieste in meno prima degli scambi e 8.635 passaggi immediati. I due mondi possono avere già seguito traiettorie diverse. Il primo termine comprende gli effetti accumulati e non identifica una singola causa.

### Chi riceve e chi dona

| Totali per condizione a fine giorno | Legami, sfollati | Mutuo aiuto, sfollati | Legami, non sfollati | Mutuo aiuto, non sfollati |
|---|---:|---:|---:|---:|
| Giornate civili | 960.337 | 960.463 | 2.783.663 | 2.783.537 |
| Bisogno finale sopra 68 | 858.955 | 852.038 | 248.752 | 244.549 |
| Quota sopra 68 nel gruppo | 89,44308% | 88,71117% | 8,93614% | 8,78555% |
| Richieste | 858.955 | 859.157 | 248.752 | 246.065 |
| Aiuti ricevuti | 0 | 18.974 | 0 | 3.122 |
| Copertura delle richieste del gruppo | 0% | 2,20844% | 0% | 1,26877% |
| Donazioni | 0 | 74 | 0 | 22.022 |
| Passaggi a 68 o meno | 0 | 7.119 | 0 | 1.516 |

Chi ha `displacedDays > 0` quel giorno contribuisce al gruppo degli sfollati. La stessa persona può comparire nell’altro gruppo in date diverse. Le quote aggregate sono rapporti tra somme. Gli scarti per seme usano i denominatori dei rispettivi mondi. Nessun denominatore di gruppo è nullo in queste partite. Con un gruppo vuoto la sua quota sarebbe assente.

Gli sfollati ricevono l’85,87075% degli aiuti e fanno 74 donazioni. La quota di bisogno elevato fra le loro giornate diminuisce in ogni coppia, pur restando sopra l’88% nell’aggregato. In sette coppie le giornate degli sfollati sopra 68 aumentano in valore assoluto. Con il seme 35025 passano da 25.146 su 28.845 (87,18%) a 25.438 su 29.271 (86,91%). Il denominatore cresce più rapidamente del numeratore. Anche la composizione dei gruppi può cambiare. Questa osservazione secondaria non dimostra lo stesso beneficio per ciascun individuo.

### Sfollamento, servizi e limiti

Le statistiche dell’intera popolazione coincidono qui con il conteggio degli sfollati civili. La somma passa da 960.337 a 960.463 giornate, mentre il totale delle persone ancora sfollate al giorno 91 scende da 15.720 a 15.672. La media dell’indice giornaliero dei servizi, su 2.880 chiusure per variante, passa da 46,1139 a 46,1441. Si osservano 12 cali, 8 pareggi e 12 aumenti.

L’unità di confronto è la coppia di mondi. Le persone, i luoghi e i giorni di una partita possono dipendere gli uni dagli altri. Il seme comune non garantisce estrazioni allineate quando le traiettorie divergono. Il modello usa un indice di bisogno senza inventari familiari e non misura gli effetti di lungo periodo sui singoli donatori. Il criterio descrive il gioco e non consente inferenze su società reali.

## English

**Does aid between personal contacts consistently reduce days of high need?** The number of days ending above 68 fell in 23 of 32 matched pairs and rose in nine. The median fell by 0.20983 percentage points. The size of the decline cleared the preset threshold, but the rule required at least 24 declines. **The study therefore fell short of the preset criterion.**

### Reading the comparison

In [Ties](../scenari/legami.cfg) civilians share information. [Mutual aid](../scenari/mutuo.cfg) adds only `mutual=1`. After movement and the daily needs update, a civilian above 68 can receive help from a civilian neighbour or co-worker whose need is at most 60 in the same district. The recipient’s need falls by four points and the donor’s rises by four. More severe requests take priority and a repeatable draw breaks ties. Each person can take part once per day.

Check local counts in **I → Requests**. In **P → Profile → Mutual aid** you can see who bore the cost of an exchange. The [model notes in Italian](SIMULAZIONE.md#mutuo-aiuto) explain the rules. The Relief forecast on the local screen represents a separate choice. This study issues no orders.

### Protocol fixed before data collection

On 29 December 2026 we fixed the sample, outcome and decision rule. We checked the recorded hashes of the protocol, simulation and scenarios before opening the sample. Parameters remained unchanged.

1. For each seed from 35001 to 35032, start two worlds with identical initial random state, people, contacts, agents and local conditions. Exclude development seeds 1994–2001. Start on day 1, advance one day at a time for 90 days and observe days 2–91 inclusive.
2. Count all 1,300 civilians with index above 1, `unit` false and `roleId` other than 3 every day. One civilian-day is one person observed at the end of one day. The denominator is 117,000 per world and 3,744,000 per variant.
3. For each pair subtract days with final need above 68 under Ties from the corresponding count under Mutual aid. Divide by 117,000 and multiply by 100. Use raw integer counts before rounding. Take the average of the 16th and 17th sorted differences for the median.
4. A consistent reduction requires at least 24 negative differences and a median ≤ −0.10 percentage points. The opposite outcome requires at least 24 positive differences and a median ≥ +0.10. One tenth of a point amounts to 117 civilian-days per world. In all other cases the criterion is unmet. Secondary outcomes do not change this decision.

### Results across 32 pairs

| Difference per seed, Mutual aid minus Ties | Mean | Median | Minimum | Maximum | ↓ | = | ↑ |
|---|---:|---:|---:|---:|---:|---:|---:|
| Days above 68 | −347.5 | −245.5 | −4,092 | +894 | 23 | 0 | 9 |
| Share above 68, percentage points | −0.29701 | −0.20983 | −3.49744 | +0.76410 | 23 | 0 | 9 |
| Unmet requests | −768.15625 | −632.5 | −4,557 | +499 | 28 | 0 | 4 |
| Share above 68 while displaced, percentage points | −0.73696 | −0.66307 | −1.63768 | −0.27116 | 32 | 0 | 0 |
| Share above 68 while not displaced, percentage points | −0.15545 | −0.08445 | −3.18776 | +1.14483 | 23 | 0 | 9 |
| Displaced person-days | +3.9375 | +28 | −1,228 | +631 | 13 | 1 | 18 |
| Displaced on day 91 | −1.5 | +1 | −34 | +18 | 13 | 2 | 17 |

The two central differences were −246 and −245 days. Seed **35017** showed the largest decline. Seed **35006** showed the largest increase despite 254 immediate shifts to or below the threshold. In that world there were 1,148 more requests before exchanges than in the control. Subtracting the 254 shifts leaves 894 extra days of high need. These examples illustrate the observed extremes. The table by seed includes every pair.

### What changes during the exchange

| Totals over 32 games | Ties | Mutual aid |
|---|---:|---:|
| Civilian-days | 3,744,000 | 3,744,000 |
| Final need above 68 | 1,107,707 | 1,096,587 |
| Share above 68 | 29.58619% | 29.28918% |
| Requests before exchange | 1,107,707 | 1,105,222 |
| Completed exchanges | 0 | 22,096 |
| Share of requests met | 0% | 1.99924% |
| Unmet requests | 1,107,707 | 1,083,126 |
| No eligible donor | — | 1,081,595 |
| All eligible donors already committed | — | 1,531 |
| Immediate shifts from above 68 to 68 or below | 0 | 8,635 |
| Distinct donors, summed across worlds | 0 | 4,051 |
| Distinct recipients, summed across worlds | 0 | 4,368 |
| Points transferred, counted in one direction | 0 | 88,384 |

A request is one civilian-day above 68 before the exchange. For Ties we use final need as the reference and count all requests as unmet. The two reasons for exclusion do not apply. Under Mutual aid each local summary matches the civilian counts in the district people actually occupy. Exchanges have reciprocal records and zero net cost across both parties. Total need remains constant during this phase.

**In 39.07947% of exchanges the recipient reaches 68 or below.** The overall decline of 11,120 days consists of 2,485 fewer requests before exchanges and 8,635 immediate shifts across the threshold. The two worlds may already have followed different paths. The first term includes accumulated effects and cannot identify a single cause.

### Who receives and who gives

| Totals by end-of-day status | Ties, displaced | Mutual aid, displaced | Ties, not displaced | Mutual aid, not displaced |
|---|---:|---:|---:|---:|
| Civilian-days | 960,337 | 960,463 | 2,783,663 | 2,783,537 |
| Final need above 68 | 858,955 | 852,038 | 248,752 | 244,549 |
| Share above 68 in group | 89.44308% | 88.71117% | 8.93614% | 8.78555% |
| Requests | 858,955 | 859,157 | 248,752 | 246,065 |
| Aid received | 0 | 18,974 | 0 | 3,122 |
| Share of group requests met | 0% | 2.20844% | 0% | 1.26877% |
| Donations | 0 | 74 | 0 | 22,022 |
| Shifts to 68 or below | 0 | 7,119 | 0 | 1,516 |

Civilians with `displacedDays > 0` contribute to the displaced group that day. The same person can appear in the other group on different dates. Pooled rates use ratios of sums. Differences by seed use each world’s own denominators. No group denominator was zero in these games. A rate would be undefined for an empty group.

Displaced people received 85.87075% of aid and made 74 donations. The share of their days with high need fell in every pair but remained above 88% overall. In seven pairs the absolute number of displaced days above 68 rose. With seed 35025 it went from 25,146 out of 28,845 (87.18%) to 25,438 out of 29,271 (86.91%). The denominator grew faster than the numerator. The composition of both groups can also change. This secondary observation cannot establish an equal benefit for each individual.

### Displacement, services and limits

Whole-population displacement statistics matched the displaced civilian counts in these runs. Total displacement rose from 960,337 to 960,463 person-days while the total number still displaced on day 91 fell from 15,720 to 15,672. The daily services index averaged 46.1139 and 46.1441 respectively across 2,880 observations per variant. Twelve pairs showed decreases, eight were tied and twelve showed increases.

The unit of comparison is the matched pair of worlds. People, locations and days in a game may depend on one another. A common seed cannot guarantee aligned random draws once paths diverge. The model uses a need index without household inventories and does not measure long-term effects on individual donors. The criterion describes the game and cannot support conclusions about real societies.

## 32 coppie / 32 pairs

Ogni riga riporta le giornate civili sopra 68 su 117.000, lo scarto in giornate e punti percentuali, i passaggi immediati a 68 o meno in Mutuo aiuto e lo scarto nelle giornate di sfollamento. Il segno indica Mutuo aiuto meno Legami. In questa tabella il punto separa i decimali.

Each row gives civilian-days above 68 out of 117,000, the difference in days and percentage points, immediate shifts to 68 or below under Mutual aid and the difference in displaced person-days. Signs indicate Mutual aid minus Ties. This table uses a decimal point.

| Seme / Seed | Legami / Ties | Mutuo / Mutual aid | Δ giorni / days | Δ pp | Passaggi / Shifts | Δ rifugio / displaced days |
|---:|---:|---:|---:|---:|---:|---:|
| 35001 | 46110 | 45865 | -245 | -0.20940 | 279 | +63 |
| 35002 | 27609 | 27209 | -400 | -0.34188 | 416 | +35 |
| 35003 | 21758 | 21736 | -22 | -0.01880 | 200 | +43 |
| 35004 | 37073 | 37155 | +82 | +0.07009 | 252 | +125 |
| 35005 | 27924 | 27692 | -232 | -0.19829 | 316 | +21 |
| 35006 | 44254 | 45148 | +894 | +0.76410 | 254 | +146 |
| 35007 | 33713 | 33519 | -194 | -0.16581 | 230 | +135 |
| 35008 | 38690 | 39408 | +718 | +0.61368 | 191 | +631 |
| 35009 | 30826 | 29449 | -1377 | -1.17692 | 341 | -217 |
| 35010 | 37364 | 36009 | -1355 | -1.15812 | 227 | -448 |
| 35011 | 23539 | 23293 | -246 | -0.21026 | 243 | -6 |
| 35012 | 41302 | 40819 | -483 | -0.41282 | 385 | -78 |
| 35013 | 23257 | 22596 | -661 | -0.56496 | 302 | -168 |
| 35014 | 36889 | 36208 | -681 | -0.58205 | 301 | -114 |
| 35015 | 41731 | 41599 | -132 | -0.11282 | 261 | +50 |
| 35016 | 38898 | 38785 | -113 | -0.09658 | 206 | +364 |
| 35017 | 44976 | 40884 | -4092 | -3.49744 | 280 | -1228 |
| 35018 | 31716 | 31410 | -306 | -0.26154 | 206 | -48 |
| 35019 | 39185 | 38538 | -647 | -0.55299 | 241 | -280 |
| 35020 | 32609 | 32473 | -136 | -0.11624 | 243 | +88 |
| 35021 | 27585 | 27920 | +335 | +0.28632 | 158 | +256 |
| 35022 | 33813 | 33182 | -631 | -0.53932 | 300 | -152 |
| 35023 | 35908 | 35470 | -438 | -0.37436 | 267 | -33 |
| 35024 | 37663 | 37067 | -596 | -0.50940 | 233 | +133 |
| 35025 | 30813 | 31452 | +639 | +0.54615 | 226 | +426 |
| 35026 | 37167 | 37221 | +54 | +0.04615 | 330 | +206 |
| 35027 | 33720 | 33802 | +82 | +0.07009 | 403 | +542 |
| 35028 | 32129 | 31806 | -323 | -0.27607 | 288 | +14 |
| 35029 | 36021 | 35754 | -267 | -0.22821 | 264 | +0 |
| 35030 | 33406 | 32672 | -734 | -0.62735 | 234 | -429 |
| 35031 | 38810 | 39085 | +275 | +0.23504 | 301 | -21 |
| 35032 | 31249 | 31361 | +112 | +0.09573 | 257 | +70 |

## Replica / Replication

I programmi del [Game Designer](../tests/sim_solidarieta.cpp) e del [QA](../tests/qa_solidarieta.cpp) misurano indipendentemente la stessa simulazione. Dalla radice del progetto, su Linux con C++20, eseguire i comandi nella stessa sessione di shell. Le due repliche hanno prodotto CSV identici di 65 righe, intestazione compresa. Il percorso temporaneo di uscita viene stampato dal primo blocco.

The [designer’s program](../tests/sim_solidarieta.cpp) and [QA program](../tests/qa_solidarieta.cpp) independently measure the same simulation. From the project root on Linux with C++20, run these commands in the same shell session. Both runs produced byte-identical CSV files of 65 lines including the header. The first block prints the temporary output directory.

```sh
set -eu
out=$(mktemp -d)
echo "$out"
c++ -std=c++20 -O2 -Isim tests/sim_solidarieta.cpp sim/sim.cpp sim/io.cpp -o "$out/design"
c++ -std=c++20 -O2 -Isim tests/qa_solidarieta.cpp sim/sim.cpp sim/io.cpp -o "$out/qa"
"$out/design" "$out/a"
"$out/qa" "$out/b"
cmp "$out/a/solidarieta.csv" "$out/b/solidarieta.csv"
sha256sum "$out/a/solidarieta.csv"
```

Per ogni seme compare prima `legami`, poi `mutuo`. Le colonne quantitative contengono interi. Per il confronto principale sottrarre la nona colonna del controllo dalla nona della variante e dividere per 1.170 per ottenere punti percentuali. Nelle righe di controllo −1 significa che la causa di esclusione non si applica.

Each seed lists `legami` first and `mutuo` second. Numeric values are integers. For the primary comparison subtract column 9 of the control from column 9 of the variant and divide by 1,170 for percentage points. In control rows −1 means the exclusion category does not apply.

| CSV | Italiano | English |
|---|---|---|
| `seme`, `scenario` | Identificano la partita | Identify the game |
| `giornate_civili`, `oltre_68` | Giornate osservate e sottoinsieme sopra 68 alla chiusura | Observed civilian-days and subset ending above 68 |
| `richieste`, `scambi`, `scoperte` | Richieste totali, servite e rimaste scoperte | All requests, met and unmet |
| `senza_donatore`, `contese` | Nessun donatore idoneo oppure tutti già impegnati | No eligible donor or all already committed |
| `rientri_soglia` | Passaggi immediati a 68 o meno | Immediate shifts to 68 or below |
| `donatori_distinti`, `riceventi_distinti` | Persone diverse per ruolo in quel mondo | Different individuals in each role in this world |
| `punti_trasferiti` | Quattro volte gli scambi | Four times the number of exchanges |
| `giornate_sfollati_civili`, `oltre_68_sfollati` | Giornate di sfollati civili e sottoinsieme sopra 68 | Displaced civilian-days and subset above 68 |
| `richieste_sfollati`, `ricezioni_sfollati`, `doni_sfollati` | Richieste, aiuti ricevuti e donazioni degli sfollati | Requests, receipts and donations by displaced people |
| `sfollati90`, `sfollati_finali` | Tutti gli sfollati cumulati e presenti al giorno 91 | All displaced person-days and number displaced on day 91 |

### Servizi e sfollati / Services and displacement

La verifica ha confrontato 128 serie del gioco, una per lingua e partita. Il blocco seguente usa la build locale. Se il programma si trova nella radice del pacchetto Linux, usare `game=./cintel`. Per ogni partita si ottengono seme, variante, somma dell’indice dei servizi, giornate in rifugio e sfollati finali. Confrontare gli ultimi due campi di `worlds.txt` con le ultime due colonne di `solidarieta.csv`. Per la media dei servizi dividere i totali 132.808 e 132.895 per 2.880.

The check covered 128 game histories, one per language per game. The following block uses a local build. For a Linux package with the executable at its root, use `game=./cintel`. Each game yields seed, variant, sum of the services index, displaced person-days and final displaced count. Compare the last two fields of `worlds.txt` to the last two columns of `solidarieta.csv`. Divide the totals 132,808 and 132,895 by 2,880 for the mean services index.

```sh
game=./build/cintel
for s in $(seq 35001 35032)
do
    for v in legami mutuo
    do
        for lang in it en
        do
            "$game" --lang "$lang" --data "$out/profile" --scenario "scenari/$v.cfg" \
                --seed "$s" --days 90 --policy observe --csv "$out/$v-$s-$lang.csv" >/dev/null
        done
        tail -n +2 "$out/$v-$s-it.csv" >"$out/it"
        tail -n +2 "$out/$v-$s-en.csv" >"$out/en"
        cmp "$out/it" "$out/en"
        awk -F, -v s="$s" -v v="$v" '($1>=2 && $1<=91) {k++; t+=$4; d+=$6; f=$6}
            END {if(k!=90) exit 1; print s,v,t,d,f}' "$out/it"
    done
done >"$out/worlds.txt"
awk '{services[$2]+=$3; displaced[$2]+=$4; final[$2]+=$5}
     END {for(v in services) print v,services[v],displaced[v],final[v]}' "$out/worlds.txt"
```

### Impronte / Hashes

Le prime due impronte identificano il protocollo e l’elenco degli input fissati prima della misura. Seguono i sei file pubblici esaminati e il CSV comune.

The first two hashes identify the protocol and input manifest fixed before measurement. The remaining hashes cover the six public inputs and the shared CSV result.

```text
4c6a233f01d69d8ec43769c74dd5bf30e256c72bfbecfcfea10e48947796afcc  VALIDAZIONE.md
a6649925ad7eecf802f33d0f2db8ba4326ee15d7f478f0249bc16daf6203ae1e  modello.sha256
751cb72bd5073dfae4175a999d615fb6b9fe4f85a8665b23cde514a39378966c  sim/sim.cpp
6294d96157276a0cb289ff8bf44ebcc2661416980d07d39f237ddbb22b2d2234  sim/sim.hpp
aa85f54c63d1ca9e0f09bc54f9972e287e25e8ea7966d08cd3253298279ca491  sim/io.cpp
2ec5f4e511cfabfad2c4ca9059f929108c4be9e2457877514eb829ed2a3235d9  sim/luoghi.inc
aa02ad026b0c2d8d2574c6543524f6a81059cd54f00eb13b8edd8aa9ed7ff7a2  scenari/legami.cfg
fa7dac82ed0250dae5894659c6ac5686b08b1719d58c03cf67174ce8d5829880  scenari/mutuo.cfg
189548edd263875c9f4980d9c347d53280f7494726303a4414859393084e1d41  solidarieta.csv
```
