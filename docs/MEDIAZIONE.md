# Sao Madrigal · Mediazione dopo il cambio di governo / Mediation after a handover

[Italiano](#italiano) · [English](#english) · [Misure / Measures](#misure--measures) · [32 mondi / 32 worlds](#32-mondi--32-worlds) · [Replica / Replication](#replica--replication)

## Italiano

**Una mediazione immediata nel centro più teso alla prima successione riduce la tensione locale nella settimana successiva?** Con la mediazione la somma scende in 23 partite su 32, resta uguale in 3 e sale in 6. La mediana degli scarti è −58,5 punti-giorno. **Il criterio prestabilito non è raggiunto.** La mediana supera la riduzione richiesta, ma servivano almeno 24 cali. Manca anche il criterio opposto.

### Leggere insieme tensione e conseguenze

Il caso con il calo maggiore, **37030**, parte da Morelos al giorno 39. La tensione cumulata passa da 593 a 445, uno scarto di −148. Alla settima chiusura i servizi salgono da 29 a 32 e nel centro si trovano 24 sfollati contro 8 senza ordine. Le 16 persone in più descrivono una presenza locale. Il conteggio da solo non rivela quante persone abbiano appena lasciato casa nell’intera isola. Nel mondo **37017** si osserva l’aumento maggiore, +24. Le parità riguardano 37002, 37013 e 37021.

La mediazione costa 7 crediti anche quando fallisce. In 23 mondi la fiducia del rivale sull’isola chiude un punto sotto il riferimento, negli altri 9 rimane uguale. I soccorsi, confronto secondario, costano 9 crediti e producono gli stessi conteggi per segno della tensione con una mediana diversa, −21. Il loro massimo calo è −87 nel mondo 37015, il massimo aumento è +24 nel 37017. Rispetto all’assenza di nuovi ordini, i servizi finali migliorano in 22 mondi con i soccorsi e in 13 con la mediazione. Nessuna delle 96 alternative registra un ulteriore passaggio di governo.

### Protocollo fissato il 29 dicembre 2026 alle 03:37:11 di Roma

1. Prima di aprire il campione abbiamo verificato le impronte del piano e del modello. Partire al giorno 1 con [Turni](../scenari/turni.cfg), cambiando solo il seme da 37001 a 37032 inclusi. Nessun rimpiazzo. I semi di sviluppo 1994–2001 rimangono esclusi.
2. Avanzare senza ordini. Cercare il primo cambio di governo **T** tra le chiusure 2 e 121 incluse. A T scegliere la massima tensione attuale fra i 26 centri, a parità l’indice più basso (0–25). Tenere fisso quel centro. In gioco usare **D → Risposta → Centro più teso**. La [scheda](SIMULAZIONE.md#risposta) confronta scelte dal presente.
3. Dallo stesso stato confrontare N, nessun nuovo ordine (ramo 0), M, una mediazione (1, agente 0, azione 5), e S, un invio di soccorsi (2, agente 2, azione 3). Seguire le regole ordinarie. Nessun altro ordine, spostamento manuale o secondo tentativo. Conservare gli insuccessi. Sommare la tensione locale delle sette chiusure da T+1 a T+7, anche oltre il giorno 121 e in presenza di altri passaggi. La scala è 0–700 punti-giorno. Escludere la tensione del giorno T.
4. Per ciascun seme sottrarre N da M. Il criterio richiede almeno 24 scarti negativi e mediana ≤ −35. Il criterio opposto richiede almeno 24 scarti positivi e mediana ≥ +35. La soglia di progetto equivale a cinque punti medi al giorno su cento. Calcolare senza arrotondare la media del 16° e 17° scarto ordinato. Qui sono −60 e −57. La media di tutti i 32 scarti è −54,65625.
5. Se manca il passaggio o un ordine è indisponibile, conservare il caso senza sostituire l’agente né imputare valori. Riportare i denominatori effettivi. Se manca un confronto M−N il criterio complessivo non è valutabile. La sola assenza di S non lo invalida. Qui tutte le misure sono disponibili. Le successioni cadono fra i giorni 30 e 63, mediana 40, in partite che selezionano 18 centri diversi.

**Limiti.** Si confronta l’ordine dopo il passaggio. Tutti i rami condividono il passaggio stesso. La singola partita è l’unità di confronto. Le sette chiusure sono collegate e il percorso casuale può divergere tra copie. Il segno dello scarto non classifica il successo della missione. Il criterio è una scelta di design senza test di significatività. Questi risultati riguardano una simulazione e non dimostrano efficacia in comunità reali.

## English

**Does immediate mediation in the most tense district at the first handover reduce local tension over the following week?** Cumulative tension is lower in 23 of 32 worlds, unchanged in 3 and higher in 6. The median paired difference is −58.5 point-days. **The prespecified criterion was not met.** The median reduction was large enough, but at least 24 decreases were required. The opposite criterion also failed.

### Reading tension alongside consequences

The largest decrease, seed **37030**, starts in Morelos on day 39. Cumulative tension falls from 593 to 445, a difference of −148. At the seventh close services rise from 29 to 32 and 24 displaced people are present in the district compared with 8 without an order. Those 16 additional people are a local count. It cannot tell us how many people have just left home across the island. Seed **37017** shows the largest increase, +24. The ties are 37002, 37013 and 37021.

Mediation costs 7 credits even if it fails. Island-wide trust from the rival ends one point below baseline in 23 worlds and remains unchanged in 9. Relief, a secondary comparison, costs 9 credits and has the same counts by sign of the tension difference with a different median, −21. Its largest decrease is −87 in world 37015 and its largest increase is +24 in 37017. Compared with no new order, final services improve in 22 worlds with relief and 13 with mediation. No further handover occurs in any of the 96 alternatives.

### Protocol fixed on 29 December 2026 at 03:37:11 Rome time

1. We checked the protocol and model hashes before opening the sample. Begin on day 1 with [Shifts](../scenari/turni.cfg), changing only the seed from 37001 through 37032. No replacements. Development seeds 1994–2001 are excluded.
2. Advance without orders. Find the first change of government **T** at a daily close from day 2 through 121. At T select the highest current tension among the 26 districts, taking the lowest index (0–25) in a tie. Keep this district throughout. In the game use **D → Response → Highest tension**. The forecast starts today.
3. Starting from the same state compare N, no new order (branch 0), M, one mediation (1, agent 0, action 5), and S, one relief order (2, agent 2, action 3). Use ordinary rules with no other orders, manual moves or retries. Keep failed missions. Sum local tension at the seven closes from T+1 through T+7 even beyond day 121 or after a further handover. The range is 0–700 point-days. Exclude tension on day T.
4. Subtract N from M in each world. The criterion requires at least 24 negative differences and a median ≤ −35. The opposite criterion requires at least 24 positive differences and a median ≥ +35. The design threshold corresponds to five points per day on average out of 100. Average the 16th and 17th sorted differences without rounding. Here they are −60 and −57. The mean across all 32 differences is −54.65625.
5. If there is no handover or an order is unavailable, retain the case without substituting agents or imputing values. Report the actual denominators. A missing M−N comparison leaves the full criterion unevaluable. Missing S alone does not affect it. All observations are available here. Handovers occur on days 30 to 63 with a median of 40. The selected districts span 18 locations.

**Limits.** The comparison concerns an order after a handover. The handover itself is common to all branches. Each world is one comparison. Its seven closes are related and random paths can diverge across copies. The sign of a difference cannot identify mission success. The criterion is a design choice without a statistical significance test. These simulation results do not establish effectiveness in real communities.

## Misure / Measures

Scarti rispetto a N. Ogni riga riassume 32 coppie. Per i servizi e gli sfollati si osserva il centro alla settima chiusura. Fiducia del rivale e cambi riguardano l’isola. La tabella usa il punto decimale.

Differences from N. Each row summarises 32 pairs. Services and displaced residents present refer to the district at the seventh close. Trust and handovers are island-wide. The table uses decimal points.

| Indicatore / Measure | Ramo / Branch | Cali / Lower | Pari / Equal | Aumenti / Higher | Somma / Sum | Media / Mean | Mediana / Median |
|---|---|---:|---:|---:|---:|---:|---:|
| Tensione / Tension | M | 23 | 3 | 6 | -1749 | -54.65625 | -58.5 |
| Tensione / Tension | S | 23 | 3 | 6 | -755 | -23.59375 | -21 |
| Crediti / Credits | M | 0 | 0 | 32 | 224 | 7 | 7 |
| Crediti / Credits | S | 0 | 0 | 32 | 288 | 9 | 9 |
| Servizi / Services | M | 0 | 19 | 13 | 40 | 1.25 | 0 |
| Servizi / Services | S | 0 | 10 | 22 | 156 | 4.875 | 3 |
| Sfollati / Displaced | M | 0 | 27 | 5 | 31 | 0.96875 | 0 |
| Sfollati / Displaced | S | 1 | 28 | 3 | 23 | 0.71875 | 0 |
| Fiducia / Trust | M | 23 | 9 | 0 | -23 | -0.71875 | -1 |
| Fiducia / Trust | S | 0 | 32 | 0 | 0 | 0 | 0 |
| Cambi / Handovers | M | 0 | 32 | 0 | 0 | 0 | 0 |
| Cambi / Handovers | S | 0 | 32 | 0 | 0 | 0 | 0 |

## 32 mondi / 32 worlds

T è il giorno del passaggio. Σ indica punti-giorno di tensione. Gli ultimi tre campi riportano N / M / S in ordine. Per ogni seme i tre costi sono 0 / 7 / 9 crediti e i cambi successivi 0 / 0 / 0. Le somme di tensione sui 32 mondi sono 19.223 / 17.474 / 18.468.

T is the handover day. Σ denotes tension point-days. The final three fields list N / M / S in that order. For every seed costs are 0 / 7 / 9 credits and further handovers 0 / 0 / 0. Tension totals across the 32 worlds are 19,223 / 17,474 / 18,468.

| Seme / Seed | T | Centro / District | Tensione / Tension T | Σ N | Σ M | Σ S | M−N | S−N | Servizi / Services N M S | Sfollati / Displaced N M S | Fiducia / Trust N M S |
|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| 37001 | 40 | 3 | 90 | 553 | 502 | 547 | -51 | -6 | 49 / 49 / 59 | 20 / 20 / 20 | 33 / 32 / 33 |
| 37002 | 45 | 3 | 99 | 620 | 620 | 620 | 0 | 0 | 37 / 37 / 37 | 24 / 24 / 24 | 36 / 36 / 36 |
| 37003 | 32 | 6 | 89 | 583 | 594 | 594 | +11 | +11 | 33 / 33 / 33 | 15 / 15 / 15 | 35 / 35 / 35 |
| 37004 | 45 | 22 | 88 | 587 | 519 | 551 | -68 | -36 | 36 / 36 / 43 | 18 / 18 / 18 | 33 / 32 / 33 |
| 37005 | 35 | 7 | 85 | 646 | 658 | 658 | +12 | +12 | 25 / 25 / 25 | 12 / 12 / 12 | 41 / 41 / 41 |
| 37006 | 47 | 16 | 90 | 561 | 481 | 503 | -80 | -58 | 42 / 44 / 47 | 17 / 17 / 17 | 36 / 35 / 36 |
| 37007 | 59 | 19 | 80 | 646 | 565 | 628 | -81 | -18 | 32 / 35 / 35 | 14 / 14 / 14 | 37 / 36 / 37 |
| 37008 | 37 | 5 | 90 | 526 | 435 | 457 | -91 | -69 | 47 / 49 / 53 | 17 / 17 / 17 | 35 / 34 / 35 |
| 37009 | 63 | 20 | 92 | 644 | 557 | 620 | -87 | -24 | 45 / 46 / 48 | 25 / 25 / 25 | 34 / 33 / 34 |
| 37010 | 41 | 4 | 96 | 644 | 544 | 594 | -100 | -50 | 28 / 30 / 31 | 12 / 12 / 12 | 37 / 36 / 37 |
| 37011 | 30 | 25 | 85 | 602 | 545 | 575 | -57 | -27 | 37 / 37 / 46 | 21 / 21 / 21 | 36 / 35 / 36 |
| 37012 | 51 | 15 | 100 | 627 | 590 | 626 | -37 | -1 | 44 / 44 / 47 | 21 / 21 / 21 | 38 / 37 / 38 |
| 37013 | 45 | 5 | 95 | 681 | 681 | 681 | 0 | 0 | 19 / 19 / 19 | 20 / 20 / 20 | 33 / 33 / 33 |
| 37014 | 35 | 18 | 91 | 584 | 467 | 535 | -117 | -49 | 37 / 38 / 39 | 13 / 18 / 18 | 38 / 37 / 38 |
| 37015 | 41 | 16 | 79 | 540 | 462 | 453 | -78 | -87 | 39 / 47 / 53 | 23 / 23 / 23 | 38 / 37 / 38 |
| 37016 | 38 | 13 | 94 | 614 | 625 | 625 | +11 | +11 | 34 / 34 / 34 | 18 / 18 / 18 | 40 / 40 / 40 |
| 37017 | 40 | 16 | 86 | 595 | 619 | 619 | +24 | +24 | 28 / 28 / 28 | 17 / 17 / 17 | 39 / 39 / 39 |
| 37018 | 35 | 22 | 82 | 641 | 542 | 598 | -99 | -43 | 27 / 32 / 39 | 14 / 16 / 14 | 37 / 36 / 37 |
| 37019 | 38 | 10 | 89 | 639 | 554 | 597 | -85 | -42 | 37 / 44 / 45 | 18 / 18 / 18 | 40 / 39 / 40 |
| 37020 | 42 | 22 | 89 | 610 | 486 | 549 | -124 | -61 | 33 / 33 / 42 | 18 / 18 / 18 | 39 / 38 / 39 |
| 37021 | 47 | 10 | 88 | 627 | 627 | 627 | 0 | 0 | 39 / 39 / 39 | 18 / 18 / 18 | 37 / 37 / 37 |
| 37022 | 41 | 24 | 89 | 608 | 511 | 555 | -97 | -53 | 30 / 30 / 36 | 9 / 14 / 7 | 39 / 38 / 39 |
| 37023 | 30 | 9 | 89 | 597 | 609 | 609 | +12 | +12 | 32 / 32 / 32 | 19 / 19 / 19 | 35 / 35 / 35 |
| 37024 | 42 | 4 | 80 | 508 | 448 | 458 | -60 | -50 | 44 / 45 / 57 | 20 / 20 / 20 | 36 / 35 / 36 |
| 37025 | 37 | 6 | 87 | 565 | 573 | 573 | +8 | +8 | 45 / 45 / 45 | 18 / 18 / 18 | 35 / 35 / 35 |
| 37026 | 34 | 9 | 86 | 568 | 514 | 550 | -54 | -18 | 40 / 40 / 41 | 18 / 18 / 18 | 40 / 39 / 40 |
| 37027 | 63 | 7 | 100 | 641 | 594 | 640 | -47 | -1 | 38 / 38 / 38 | 20 / 20 / 20 | 31 / 30 / 31 |
| 37028 | 35 | 3 | 99 | 647 | 605 | 631 | -42 | -16 | 37 / 37 / 43 | 36 / 36 / 36 | 38 / 37 / 38 |
| 37029 | 30 | 1 | 95 | 603 | 567 | 595 | -36 | -8 | 42 / 42 / 43 | 20 / 20 / 20 | 35 / 34 / 35 |
| 37030 | 39 | 3 | 85 | 593 | 445 | 567 | -148 | -26 | 29 / 32 / 46 | 8 / 24 / 24 | 36 / 35 / 36 |
| 37031 | 46 | 7 | 82 | 560 | 465 | 523 | -95 | -37 | 35 / 38 / 47 | 13 / 16 / 17 | 38 / 37 / 38 |
| 37032 | 38 | 21 | 85 | 563 | 470 | 510 | -93 | -53 | 45 / 47 / 51 | 19 / 19 / 19 | 36 / 35 / 36 |

## Replica / Replication

I due programmi hanno prodotto CSV identici su tutte le 96 alternative. Il [primo](../tests/sim_mediazione.cpp) usa il contatore dei passaggi e l’anteprima del laboratorio. Il [secondo](../tests/qa_mediazione.cpp) osserva chi governa, esegue davvero ciascun ordine su una copia e conta le chiusure. Le 64 serie della partita senza ordini in italiano e inglese confermano il giorno del cambio e, per N a T+7, fiducia e variazione dei cambi.

Both programs produced identical CSVs for all 96 alternatives. The [first](../tests/sim_mediazione.cpp) uses the handover counter and sandbox forecast. The [second](../tests/qa_mediazione.cpp) observes who governs, issues the actual orders on separate copies and counts daily closes. The 64 histories of the game without orders in English and Italian confirm the handover date and, for N at T+7, trust and the change in the handover counter.

Dalla radice del progetto con un compilatore C++20. La cartella è temporanea e separata dai salvataggi. / Run from the project root with a C++20 compiler. The output directory is temporary and separate from saved games.

```sh
set -eu
out=$(mktemp -d)
echo "$out"
c++ -std=c++20 -O2 -Isim tests/sim_mediazione.cpp sim/sim.cpp sim/io.cpp -o "$out/design"
c++ -std=c++20 -O2 -Isim tests/qa_mediazione.cpp sim/sim.cpp sim/io.cpp -o "$out/qa"
"$out/design" "$out/a"
"$out/qa" "$out/b" >"$out/series"
cmp "$out/a/risposta.csv" "$out/b/risposta.csv"
sha256sum "$out/a/risposta.csv"
```

Per ogni seme leggere nell’ordine le righe 0, 1, 2. La colonna 8 contiene la somma. Sottrarre il valore della prima riga dai due successivi. La colonna 6 varrebbe zero per le righe indisponibili, con −1 nelle colonne 7–12 e anche 2–4 in assenza del passaggio. Per verificare la partita con il gioco compilato si può ripetere l’esportazione per ciascun seme e lingua. Il giorno T è la prima riga con colonna 10 positiva. A T+7 leggere la fiducia in colonna 13 e sottrarre dal contatore in colonna 10 il valore a T. La tensione esportata dal gioco è nazionale, quindi non consente di ricostruire la somma del centro.

For each seed read branches 0, 1, 2 in order. Column 8 holds the sum. Subtract the first row’s value from the next two. For unavailable rows column 6 would be zero, columns 7–12 would be −1 and so would columns 2–4 if no handover occurred. For a check with the compiled game repeat the export for every seed and language. T is the first row where column 10 is positive. At T+7 read trust in column 13 and subtract the count at T from column 10. The game exports national tension, so this check cannot reconstruct the local sum.

```sh
for seed in $(seq 37001 37032)
do
    for lang in it en
    do
        ./build/cintel --lang "$lang" --data "$out/profile" --scenario scenari/turni.cfg \
            --seed "$seed" --days 127 --policy observe --csv "$out/$seed-$lang.csv" >/dev/null
        tail -n +2 "$out/$seed-$lang.csv" >"$out/$lang"
    done
    cmp "$out/it" "$out/en"
    awk -F, -v s="$seed" '!t && $10>0 {t=$1;c=$10} t && $1==t+7 {print s,t,$13,$10-c}' "$out/it"
done >"$out/worlds"
awk -F, 'NR>1 && $5==0 && $6==1 {print $1,$2,$11,$12}' "$out/a/risposta.csv" >"$out/expected"
cmp "$out/expected" "$out/worlds"
```

### Diagnostica e limiti / Diagnostics and limits

Ogni riga `Serie` del secondo programma indica seme, ramo, stato dell’agente alla scadenza e le sette tensioni. Lo stato vale −1 senza ordine, 0 per il successo e almeno 2 per il fallimento. **Entrambi gli ordini riescono 23 volte e falliscono 9 volte ciascuno.** Nei nove mondi con insuccesso, gli stessi per M e S, le sette tensioni coincidono tra M e S. La diagnosi usa lo stato dell’agente, indipendentemente dal segno dello scarto. Le due alternative nello stesso mondo non sono prove casuali indipendenti.

Each `Serie` line from the second program lists seed, branch, agent status at the due date and seven tension readings. Status is −1 without an order, 0 on success and at least 2 on failure. **Each order succeeds 23 times and fails 9 times.** Both fail in the same nine worlds, with matching daily tension between M and S throughout the week. The diagnosis uses agent status independently of the sign of the difference. The two alternatives in the same world are not independent random trials.

### Impronte SHA-256 / SHA-256 hashes

Le prime due identificano il protocollo e l’elenco degli input fissati prima della misura. Seguono i cinque file pubblici e l’uscita comune. / The first two identify the protocol and the input manifest fixed before measurement. The remaining hashes cover five public inputs and the shared output.

```text
ee7163bb387e5061567b23ff9e9acdecd39b55a188023570803205566e0c9ea1  VALIDAZIONE.md
7ccb223cd18d54b02942e04345c7e890d6d2a93cfce9663e5ca4b4dbde806aac  modello.sha256
e3671da06a36b60b8553be34ad501fddfdaaba82d20622cea6f9732bc8e8ac84  sim/sim.cpp
19f0c5da3238b1231075aec2f382b460efbc75e55d0fa1b7857b8b116dfdf6d1  sim/sim.hpp
5fca0b63d4622cc0cc432f7c24a9611eb4cc9281052a1104c52b8ee281e0451f  sim/io.cpp
2ec5f4e511cfabfad2c4ca9059f929108c4be9e2457877514eb829ed2a3235d9  sim/luoghi.inc
2544f84a0c2c8575a2054724380a674d4415176c5ef7208d92afb01dd8a54a4a  scenari/turni.cfg
e9852c7004b00c5ae8d545f9c4e9d8f1e365bb1b59677a086e7d8ceaa1c572c4  risposta.csv
```
