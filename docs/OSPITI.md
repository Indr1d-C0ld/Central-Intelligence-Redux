# Sao Madrigal · Soccorsi agli sfollati / Relief for displaced people

[Italiano](#italiano) · [English](#english) · [Misure / Measures](#misure--measures) · [32 mondi / 32 worlds](#32-mondi--32-worlds) · [Replica / Replication](#replica--replication)

## Italiano

**Nel distretto con più ospiti al giorno 31, ordinare soccorsi riduce il bisogno medio di chi vi si trova sfollato durante la settimana successiva?** Il bisogno cala in 22 mondi su 32, resta uguale in 10 e non aumenta in nessuno. La mediana degli scarti è −13,706349 punti. **Il criterio prestabilito non è raggiunto.** La mediana soddisfa la soglia di −2 punti, ma servivano almeno 24 cali. Manca anche il criterio opposto.

### Perché contare anche le missioni fallite

I 32 ordini sono tutti disponibili, costano 9 crediti ciascuno e scadono tra i giorni 33 e 35. Lo stato dell’agente alla scadenza conferma 22 successi e 10 insuccessi. Nei dieci casi di insuccesso, l’agente risulta ferito sette volte (stato 2) e al rifugio tre volte (stato 4). Sono proprio i dieci mondi con bisogno invariato. La diagnosi si basa sullo stato registrato. Una parità, da sola, non dimostra l’insuccesso. Limitarsi alle missioni riuscite escluderebbe un rischio della decisione che il giocatore deve prendere.

Il calo massimo è −409/21, circa **−19,476190 punti**, nel mondo 38004 a Paranos. Il massimo scarto è zero, a partire dal mondo 38001. La media semplice degli scarti è −10,073015 punti. La mediana è la media esatta dei valori al 16° e 17° posto, −871/63 (38017) e −856/63 (38002), quindi −1727/126. La differenza fra i totali su tutte le giornate, −38218/3969 = −9,629126 circa, pesa di più i gruppi numerosi. Per la decisione ogni mondo pesa uguale.

### Chi resta nel gruppo

Alla selezione 471 persone hanno un ospitante. Il gruppo comprende anche altre 96 persone sfollate nello stesso centro, per 567 membri in totale. In 27 mondi almeno una persona del gruppo è senza ospitante. I centri selezionati sono 20, le dimensioni dei gruppi vanno da 11 a 23. Le osservazioni coprono 3.969 giornate-persona per alternativa.

- **Los Verado, 38007.** In entrambi i rami, su 17 membri tre rientrano almeno una volta e uno riparte. Alla fine 14 sono sfollati nel centro e uno altrove. Il centro accoglie inoltre sei sfollati esterni al gruppo senza ordine, sette con i soccorsi. La carta mostra dunque 20 o 21 sfollati a Los Verado, mentre il confronto ne conta 15 nel gruppo in entrambi i casi.
- **Carrillos, 38019.** Il bisogno scende di 1.674 punti su 126 giornate-persona. Senza ordine tre persone rientrano e 15 rimangono sfollate. Con l’ordine nessuna rientra, tutte e 18 restano sfollate. Questa coppia spiega l’intera differenza nei conteggi finali e nei rientri fra i due rami. Un bisogno medio minore può coesistere con meno rientri.

### Protocollo fissato il 29 dicembre 2026 alle 04:16:13 di Roma

1. Verificare le impronte del piano e del modello prima di aprire il campione. Avviare [Ospitalità](../scenari/ospitalita.cfg) cambiando solo il seme da 38001 a 38032, inclusi. Nessun rimpiazzo. Escludere gli esempi di sviluppo 1994–2001. Dal giorno 1 avanzare 30 giorni senza ordini.
2. Al giorno 31 scegliere il centro con più ospiti attivi, cioè persone con `hostDelta < 0`. Tra i 26 centri a parità prevale l’indice più basso, da 0 a 25. In gioco usare **D → Ospitalità → Più ospiti → Soccorsi**. Fissare le identità di tutti gli N sfollati presenti in quel centro. Seguirli ovunque, anche dopo rientri e nuove partenze. Non aggiungere gli arrivi successivi.
3. Dallo stesso stato confrontare il ramo 0 senza ordini con il ramo 1, un invio ordinario immediato nel centro scelto, agente 2 e azione 3. Nessun altro ordine, spostamento manuale o nuovo tentativo. Conservare spesa ed esiti anche se la missione fallisce o resta in corso.
4. Per ogni seme sommare il bisogno individuale alle chiusure 32–38, escludendo il giorno 31. Sottrarre la somma del ramo 0 da quella del ramo 1 e dividere per **7 × N**. Confrontare le frazioni esatte prima di arrotondare. L’unità è un punto di bisogno per persona al giorno su una scala da 0 a 100.
5. Richiedere almeno 24 scarti negativi e mediana ≤ −2. Il criterio contrario richiede almeno 24 scarti positivi e mediana ≥ +2. La soglia richiama i due punti di beneficio giornaliero diretto per un ospite. Il team ha scelto tre quarti dei mondi come obiettivo di regolarità. Se il massimo degli ospiti è zero, il gruppo è vuoto o l’ordine è vietato, mantenere il caso senza imputazione, riportare il numero di coppie valide e dichiarare il criterio complessivo non valutabile. Qui tutte le 32 coppie sono valide.

**Limiti.** Il confronto riguarda la scelta di ordinare i soccorsi. Ospitalità è attiva in entrambi i rami e il suo effetto specifico non è isolato. Le persone e i giorni nella stessa partita possono influenzarsi. Le alternative condividono lo stato di partenza e possono poi seguire percorsi casuali diversi. I risultati secondari non modificano il criterio iniziale. Il criterio di design non è un test di significatività. Le regole del gioco non sono validate su comunità reali.

## English

**In the district with the most guests on day 31, does ordering relief reduce mean need over the following week among people displaced there that day?** Mean need falls in 22 of 32 worlds, stays unchanged in 10 and rises in none. The median paired difference is −13.706349 points. **The prespecified criterion was not met.** The median meets the −2 threshold, but at least 24 decreases were required. The opposite criterion also failed.

### Why include failed missions?

All 32 orders are available, cost 9 credits each and fall due on days 33–35. Agent status at the due date confirms 22 successes and 10 failures. The agent was wounded seven times (status 2) and at a safe house three times (status 4). These are exactly the ten worlds with unchanged mean need. The diagnosis comes from the recorded status. A tie alone cannot establish failure. Selecting successful missions would remove a risk of the player’s decision.

The largest decrease is −409/21, about **−19.476190 points**, in world 38004 at Paranos. The maximum difference is zero, first seen in world 38001. The arithmetic mean of the paired differences is −10.073015 points. The median averages the 16th and 17th values, −871/63 (38017) and −856/63 (38002), giving −1727/126. Pooling person-days gives −38218/3969, about −9.629126, which gives larger groups more weight. The criterion weights each world equally.

### Who stays in the group?

At selection, 471 people have a host. Another 96 displaced people in the selected districts are included, making 567 members in total. In 27 worlds at least one group member has no host. The worlds select 20 different districts. Group sizes range from 11 to 23, covering 3,969 person-days per alternative.

- **Los Verado, 38007.** In each branch three of 17 members return at least once and one leaves again. At the end 14 members are displaced in the district and one elsewhere. The district also contains six displaced people from outside the group without an order and seven with relief. The map therefore shows 20 or 21 displaced people in Los Verado, while the comparison counts 15 displaced group members in either branch.
- **Carrillos, 38019.** Total need falls by 1,674 over 126 person-days. Without an order three people return and 15 remain displaced. With relief nobody returns and all 18 remain displaced. This pair accounts for the entire difference in final displacement and returns between branches. Lower mean need can coincide with fewer returns.

### Protocol fixed on 29 December 2026 at 04:16:13 Rome time

1. Check the protocol and model hashes before opening the sample. Start [Hosting](../scenari/ospitalita.cfg), changing only the seed from 38001 through 38032. No replacements. Exclude development examples 1994–2001. From day 1 advance 30 days without orders.
2. On day 31 choose the district with the most active guests, identified by `hostDelta < 0`. Break ties by the lowest index among 26 districts (0–25). In the game use **D → Hosting → Most guests → Relief**. Fix the identities of all N people displaced in that district. Follow them everywhere, including after returns and new departures. Exclude later arrivals.
3. From the same state compare branch 0 without orders and branch 1 with a single ordinary relief order in the chosen district, agent 2 and action 3. No other orders, manual moves or retries. Keep costs and outcomes even on failure or if the mission is pending at the end.
4. For each seed sum individual need at the closes of days 32–38, excluding day 31. Subtract the branch 0 sum from the branch 1 sum and divide by **7 × N**. Compare exact fractions before rounding. The unit is a point of need per person per day on a 0–100 scale.
5. Require at least 24 negative differences and a median ≤ −2. The opposite criterion requires at least 24 positive differences and a median ≥ +2. The threshold reflects the direct daily benefit of two points for a guest. The team chose three quarters of worlds as the consistency target. If no district has guests, the group is empty or the order is unavailable, keep the case without imputation, report the valid pair count and mark the overall criterion unevaluable. All 32 pairs are valid here.

**Limits.** The comparison concerns ordering relief. Hosting is active in both branches, so its specific effect is not isolated. People and days in a single world can influence each other. Both branches share the starting state and may follow different random paths later. Secondary outcomes do not change the original criterion. The design criterion is not a significance test. These game rules have not been validated in real communities.

## Misure / Measures

I totali comprendono 32 mondi. La soglia esclude il valore 68. Le giornate da ospite richiedono `hostDelta < 0`. I rientri contano persone distinte che risultano almeno una sera non più sfollate. I membri sfollati alla fine possono essere rimasti fuori o essere ripartiti. / Totals span 32 worlds. The threshold excludes 68. Hosted days require `hostDelta < 0`. Returns count distinct people no longer displaced at least once at a daily close. Members displaced at the end may have stayed away or left again.

| Indicatore / Measure | Senza ordine / No order | Soccorsi / Relief | Cali / Lower | Pari / Equal | Aumenti / Higher |
|---|---:|---:|---:|---:|---:|
| Somma dei bisogni / Total need | 290577 | 252359 | 22 | 10 | 0 |
| Giornate sopra 68 / Person-days above 68 | 3349 | 1643 | 22 | 10 | 0 |
| Giornate da ospite / Hosted person-days | 1211 | 1726 | 0 | 12 | 20 |
| Rientrati / People who returned | 7 | 4 | 1 | 31 | 0 |
| Membri sfollati al giorno 38 / Members displaced on day 38 | 561 | 564 | 0 | 31 | 1 |
| Crediti spesi / Credits spent | 0 | 288 | 0 | 0 | 32 |

## 32 mondi / 32 worlds

Gli ospiti e N si riferiscono al giorno 31. Le celle doppie riportano senza ordine / con soccorsi. Tutti i rami sono disponibili per sette giorni, costo 0 / 9. Δ è lo scarto del bisogno medio a sei decimali con punto decimale. Stato indica l’esito dell’agente del ramo 1 alla scadenza, con 0 per il successo e 2 o 4 per l’insuccesso.

Guests and N refer to day 31. Paired cells show no order / relief. All branches are available for seven days, cost 0 / 9. Δ is the difference in mean need shown to six decimal places. Status is the agent’s recorded state at the due date in branch 1, with 0 for success and 2 or 4 for failure.


| Seme / Seed | Centro / District | Ospiti / Guests | N | 7N | Σ bisogno / Need | Δ | >68 | Ospitalità / Hosted | Rientri / Returned | Sfollati / Displaced | Stato / Status |
|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| 38001 | 3 | 15 | 22 | 154 | 13126 / 13126 | 0 | 154 / 154 | 0 / 0 | 0 / 0 | 22 / 22 | 2 |
| 38002 | 7 | 16 | 18 | 126 | 9412 / 7700 | −13.587302 | 112 / 38 | 28 / 53 | 0 / 0 | 18 / 18 | 0 |
| 38003 | 25 | 16 | 17 | 119 | 8808 / 7092 | −14.420168 | 94 / 9 | 33 / 73 | 0 / 0 | 17 / 17 | 0 |
| 38004 | 19 | 16 | 18 | 126 | 9280 / 6826 | −19.476190 | 114 / 6 | 22 / 71 | 0 / 0 | 18 / 18 | 0 |
| 38005 | 18 | 15 | 20 | 140 | 10709 / 10709 | 0 | 111 / 111 | 31 / 31 | 0 / 0 | 20 / 20 | 2 |
| 38006 | 12 | 17 | 17 | 119 | 8572 / 7152 | −11.932773 | 104 / 34 | 32 / 49 | 0 / 0 | 17 / 17 | 0 |
| 38007 | 9 | 14 | 17 | 119 | 8610 / 7602 | −8.470588 | 97 / 53 | 41 / 54 | 3 / 3 | 15 / 15 | 0 |
| 38008 | 6 | 12 | 19 | 133 | 9798 / 7902 | −14.255639 | 120 / 25 | 47 / 68 | 0 / 0 | 19 / 19 | 0 |
| 38009 | 8 | 16 | 17 | 119 | 8326 / 6646 | −14.117647 | 82 / 14 | 53 / 69 | 0 / 0 | 17 / 17 | 0 |
| 38010 | 24 | 17 | 19 | 133 | 9294 / 7671 | −12.203008 | 126 / 38 | 84 / 84 | 0 / 0 | 19 / 19 | 0 |
| 38011 | 24 | 11 | 13 | 91 | 6470 / 4993 | −16.230769 | 64 / 6 | 28 / 47 | 0 / 0 | 13 / 13 | 0 |
| 38012 | 8 | 15 | 23 | 161 | 12512 / 12512 | 0 | 161 / 161 | 0 / 0 | 0 / 0 | 23 / 23 | 2 |
| 38013 | 12 | 16 | 20 | 140 | 9924 / 7659 | −16.178571 | 100 / 0 | 40 / 88 | 0 / 0 | 20 / 20 | 0 |
| 38014 | 3 | 15 | 16 | 112 | 8408 / 6506 | −16.982143 | 96 / 16 | 12 / 55 | 0 / 0 | 16 / 16 | 0 |
| 38015 | 4 | 14 | 18 | 126 | 8818 / 7246 | −12.476190 | 96 / 36 | 64 / 64 | 0 / 0 | 18 / 18 | 0 |
| 38016 | 4 | 15 | 15 | 105 | 7365 / 5779 | −15.104762 | 90 / 15 | 60 / 73 | 0 / 0 | 15 / 15 | 0 |
| 38017 | 20 | 12 | 18 | 126 | 9642 / 7900 | −13.825397 | 126 / 54 | 12 / 53 | 0 / 0 | 18 / 18 | 0 |
| 38018 | 12 | 15 | 18 | 126 | 8758 / 6826 | −15.333333 | 94 / 18 | 76 / 80 | 0 / 0 | 18 / 18 | 0 |
| 38019 | 1 | 14 | 18 | 126 | 9600 / 7926 | −13.285714 | 123 / 54 | 0 / 54 | 3 / 0 | 15 / 18 | 0 |
| 38020 | 13 | 16 | 17 | 119 | 8254 / 8254 | 0 | 71 / 71 | 80 / 80 | 0 / 0 | 17 / 17 | 4 |
| 38021 | 2 | 17 | 17 | 119 | 8656 / 8656 | 0 | 85 / 85 | 31 / 31 | 0 / 0 | 17 / 17 | 2 |
| 38022 | 14 | 17 | 18 | 126 | 9097 / 9097 | 0 | 102 / 102 | 22 / 22 | 1 / 1 | 17 / 17 | 2 |
| 38023 | 16 | 15 | 18 | 126 | 9162 / 6950 | −17.555556 | 95 / 3 | 38 / 71 | 0 / 0 | 18 / 18 | 0 |
| 38024 | 23 | 16 | 20 | 140 | 10259 / 10259 | 0 | 126 / 126 | 31 / 31 | 0 / 0 | 20 / 20 | 4 |
| 38025 | 16 | 16 | 20 | 140 | 10182 / 10182 | 0 | 120 / 120 | 39 / 39 | 0 / 0 | 20 / 20 | 2 |
| 38026 | 7 | 14 | 18 | 126 | 9160 / 7154 | −15.920635 | 111 / 3 | 37 / 70 | 0 / 0 | 18 / 18 | 0 |
| 38027 | 17 | 6 | 18 | 126 | 8858 / 6905 | −15.500000 | 117 / 18 | 80 / 81 | 0 / 0 | 18 / 18 | 0 |
| 38028 | 0 | 16 | 18 | 126 | 9402 / 9402 | 0 | 126 / 126 | 34 / 34 | 0 / 0 | 18 / 18 | 4 |
| 38029 | 1 | 16 | 18 | 126 | 9498 / 9498 | 0 | 126 / 126 | 19 / 19 | 0 / 0 | 18 / 18 | 2 |
| 38030 | 23 | 14 | 14 | 98 | 6710 / 5334 | −14.040816 | 56 / 0 | 68 / 70 | 0 / 0 | 14 / 14 | 0 |
| 38031 | 2 | 16 | 17 | 119 | 8235 / 6560 | −14.075630 | 86 / 12 | 56 / 67 | 0 / 0 | 17 / 17 | 0 |
| 38032 | 18 | 11 | 11 | 77 | 5672 / 4335 | −17.363636 | 64 / 9 | 13 / 45 | 0 / 0 | 11 / 11 | 0 |

## Replica / Replication

I due programmi seguono percorsi indipendenti. Il [primo](../tests/sim_ospiti.cpp) legge la previsione su copie. Il [secondo](../tests/qa_ospiti.cpp) ricostruisce le identità iniziali, applica gli ordini e misura le singole chiusure. I due registri dei gruppi e i due dell’isola coincidono. Le 64 serie di controllo della partita comprendono entrambe le lingue per il ramo senza ordini.

The two programs use independent methods. The [first](../tests/sim_ospiti.cpp) reads the forecast from copies. The [second](../tests/qa_ospiti.cpp) reconstructs the original identities, issues the orders and measures individual daily closes. Both group files and both island files match. The 64 game histories cover both languages for the no-order branch.

Dalla radice del progetto con un compilatore C++20, in una cartella temporanea separata dai salvataggi. / Run from the project root using a C++20 compiler and a temporary directory separate from saved games.

```sh
set -eu
out=$(mktemp -d)
echo "$out"
c++ -std=c++20 -O2 -Isim tests/sim_ospiti.cpp sim/sim.cpp sim/io.cpp -o "$out/design"
c++ -std=c++20 -O2 -Isim tests/qa_ospiti.cpp sim/sim.cpp sim/io.cpp -o "$out/qa"
"$out/design" "$out/a"
"$out/qa" "$out/b"
cmp "$out/a/soccorsi.csv" "$out/b/soccorsi.csv"
cmp "$out/a/isola.csv" "$out/b/isola.csv"
sha256sum "$out/a/soccorsi.csv" "$out/a/isola.csv"
```

Per ciascun seme la colonna 9 contiene le somme nelle due righe consecutive. Usare frazioni esatte fino alla presentazione. Il codice Python 3 seguente replica il calcolo sul campione completo e si ferma se manca un confronto. / Column 9 holds the sums in consecutive rows for each seed. Keep exact fractions until display. This Python 3 example reproduces the calculation on the complete sample and stops on a missing pair.

```sh
python3 - "$out/a/soccorsi.csv" <<'PY'
import csv, sys
from fractions import Fraction
from statistics import mean, median
with open(sys.argv[1], encoding="utf-8") as f:
    rows = csv.reader(f)
    next(rows)
    values = [list(map(int, row)) for row in rows]
assert len(values) == 64
d = []
for seed, a, b in zip(range(38001, 38033), values[::2], values[1::2]):
    assert a[:5] == b[:5] and a[0] == seed and a[3] > 0 and a[4] == 7
    assert a[5:7] == [0, 1] and b[5:7] == [1, 1]
    d.append(Fraction(b[8] - a[8], 7 * a[3]))
print(sum(x < 0 for x in d), d.count(0), sum(x > 0 for x in d))
print(mean(d), median(d), min(d), max(d))
PY
```

Le colonne 1, 6, 13 e 10 dello storico del gioco corrispondono a giorno, sfollati sull’isola, fiducia e transizioni in `isola.csv`. Il controllo nazionale è separato dagli indicatori del gruppo. Eseguire il blocco seguente dopo aver compilato il gioco. / Game history columns 1, 6, 13 and 10 give the day, island-wide displacement, trust and handover count recorded in `isola.csv`. The national check is separate from group outcomes. Run the following after building the game.

```sh
echo 'seme,giorno,sfollati,fiducia,transizioni' >"$out/history.csv"
for seed in $(seq 38001 38032)
do
    for lang in it en
    do
        ./build/cintel --lang "$lang" --data "$out/profile" --scenario scenari/ospitalita.cfg \
            --seed "$seed" --days 37 --policy observe --csv "$out/$seed-$lang.csv" >/dev/null
        tail -n +2 "$out/$seed-$lang.csv" >"$out/$lang"
    done
    cmp "$out/it" "$out/en"
    awk -F, -v s="$seed" 'BEGIN {OFS=","} $1==31 || $1==38 {print s,$1,$6,$13,$10}' "$out/it"
done >>"$out/history.csv"
cmp "$out/a/isola.csv" "$out/history.csv"
```

### Impronte SHA-256 / SHA-256 hashes

Le prime due identificano il protocollo e il suo elenco degli input. Seguono cinque file pubblici e i due CSV comuni. / The first two identify the protocol and its input manifest. They are followed by five public files and the two matching CSV outputs.

```text
8a639e0a7386087c56f1b80b643535a778ee37b08a2833f13dee87d19aacd331  VALIDAZIONE.md
3ea3cb7ff7e3ba570a0bea2cb20600aeb819cb7d77cb5155e63aed3f3fadae7f  modello.sha256
482a24011b56282001f367c31a60c049eb77e6fc53f44a1c74291676faf4a693  sim/sim.cpp
4e93b5a102a853751913c225e583720ef79be6cb5ac9537e114587a0129332e5  sim/sim.hpp
86ca8941fd27a96394fa86116efca2b3c2eccdc7516e403b8df69b4a1f230d02  sim/io.cpp
2ec5f4e511cfabfad2c4ca9059f929108c4be9e2457877514eb829ed2a3235d9  sim/luoghi.inc
2dd8c1b86224ca1484891d558ccc9d20c905297110abcfc243b49f1b8883d421  scenari/ospitalita.cfg
fb3604b00143dc7a0cb45368b592cd1888cccb762ce9eb8cb810458a7570bc59  soccorsi.csv
2c3b65d3177a232383a82fd0a209e276858e2aadb6124716c015d79ddf3e96e2  isola.csv
```
