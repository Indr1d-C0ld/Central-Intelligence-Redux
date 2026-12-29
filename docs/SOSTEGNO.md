# Sao Madrigal · Sostegno nei centri con offerte bloccate / Support in districts with blocked offers

[Italiano](#italiano) · [English](#english) · [Indicatori / Measures](#indicatori--measures) · [32 mondi / 32 worlds](#32-mondi--32-worlds) · [Replica / Replication](#replica--replication)

## Italiano

**Nel centro con più offerte di ospitalità bloccate al giorno 31, un ordine di soccorsi riduce le giornate trascorse dagli sfollati senza un ospitante nelle successive sette sere?** In 17 mondi su 32 le giornate diminuiscono, in 10 restano uguali e in 5 aumentano. La mediana è −1 giornata-persona. **Nessuna delle due soglie prestabilite è raggiunta.**

La riduzione complessiva di 291 giornate, da 2.903 a 2.612, dà una media di −291/32 = −9,09375 per mondo. I cali più grandi incidono sulla media. Solo 11 mondi registrano un calo di almeno sette giornate. Al 16° e 17° posto della serie ordinata lo scarto è −1. Il criterio richiedeva insieme almeno 24 cali e una mediana di −7 o meno.

### Analisi aggiuntive sulla popolazione del centro

I 524 sfollati presenti alla selezione restano nel conteggio locale per tutte e sette le sere in entrambe le alternative, per 3.668 giornate-persona. Altre persone entrano dopo il giorno 31 e aggiungono 170 giornate senza ordine o 220 con i soccorsi. Sono presenze serali ripetibili. La differenza fra i totali si ricompone con 50 giornate di sfollamento in più e 341 giornate ospitate in più, quindi 50 − 341 = −291 giornate senza ospitante.

- **Paranos, 39026.** Il calo massimo, unico, è −48. Su 119 giornate di sfollamento in entrambi i rami, le giornate ospitate passano da 0 a 48.
- **Carrillos, 39029.** L’aumento massimo, unico, è +40. I cinque sfollati iniziali contribuiscono 35 giornate per parte. I nuovi arrivi ne aggiungono 34 oppure 82. Le presenze salgono così da 69 a 117, le giornate ospitate da 43 a 51 e quelle senza ospitante da 26 a 66. L’aumento di 48 giornate di sfollamento meno le 8 giornate ospitate in più dà 40 giornate in più senza ospitante. Anche il bisogno totale sale, da 4.456 a 5.437, mentre il bisogno medio per giornata di sfollamento scende da 64,58 a 46,47 punti.
- **Marsala, 39007.** Le giornate senza ospitante diminuiscono di 6 anche se l’ospitalità cala di 2. Le presenze diminuiscono di 8. Un calo può accompagnarsi a meno accoglienza.

### Il rischio della decisione

Tutti i 32 ordini erano disponibili, al costo di 9 crediti ciascuno, 288 in totale. Il controllo dello stato dell’agente alla scadenza, fra i giorni 33 e 35, registra 21 successi, 6 feriti e 5 agenti al rifugio. Dieci insuccessi coincidono con parità. Nel mondo 39016, a Estanchias Goucho, l’agente è ferito ma le giornate senza ospitante aumentano di 2, da 65 a 67. Le presenze passano da 120 a 122 con 55 giornate ospitate in entrambi i rami. Il risultato della missione da solo non determina lo scarto fra due simulazioni.

### Protocollo fissato il 29 dicembre 2026 alle 04:53:41 di Roma

1. Verificare le impronte del piano e del modello. Avviare [Carico](../scenari/carico.cfg) cambiando solo il seme da 39001 a 39032 inclusi. Escludere i semi di sviluppo 1994–2001. Dal giorno 1 avanzare 30 giorni senza ordini.
2. Al giorno 31 contare una sola volta per nucleo l’esito di blocco del capofila, `hostChoice == 2`, nel centro di domicilio. Il carico serale include già il recupero. Selezionare il primo massimo fra i centri 0–25 anche se nullo. In gioco usare **D → Ospitalità → Carico → Più blocchi → Sostegno**. Il massimo va da 5 a 18, senza zeri. Si selezionano 19 centri diversi. Lo spareggio serve nei mondi 39007, 39024 e 39032.
3. Dallo stesso stato, nel centro fissato, confrontare il ramo 0 senza altri ordini con il ramo 1 che invia subito i soccorsi, agente 2 e azione 3. Nessun altro intervento o nuovo tentativo. Conservare costi, fallimenti ed eventuali ordini ancora in corso.
4. Sommare le chiusure 32–38 senza includere la selezione. Ogni sera ricontare gli sfollati **presenti**. Includere chi arriva, escludere chi rientra o si sposta altrove. Fra gli sfollati contare chiunque sia senza ospitante, anche a riposo o con bisogno sotto soglia. Sottrarre il totale del ramo 0 da quello del ramo 1 per ogni seme.
5. Richiedere almeno 24 scarti negativi e mediana ≤ −7 per la riduzione oppure almeno 24 positivi e mediana ≥ +7 per il criterio opposto. Ordinare i 32 scarti interi e fare la media esatta del 16° e 17°. Sette giornate equivalgono a una presenza per sera. Tre quarti dei mondi è un obiettivo di regolarità scelto dal team. Se manca una coppia, registrare il motivo, mantenere le osservazioni valide e dichiarare il criterio non valutabile, senza imputazioni o sostituzioni. Qui tutte le coppie sono valide.

**Limiti.** Una giornata senza ospitante può riguardare una persona che non può accedere all’accoglienza. Il dato non documenta un rifiuto né la mancanza di riparo. Un blocco riguarda un nucleo altrimenti idoneo e può verificarsi anche senza domanda. Carico è attivo in entrambi i rami. Si valuta l’ordine di soccorsi, senza isolare l’effetto dell’introduzione del carico. Le sequenze casuali possono divergere. Ogni seme pesa una volta. Sere, centri e persone dello stesso mondo dipendono tra loro. Le soglie progettuali non costituiscono un test statistico. Le regole non sono validate su comunità reali.

## English

**In the district with the most blocked hosting offers on day 31, does ordering relief reduce the number of displaced person-days without a host over the next seven evenings?** This count falls in 17 of 32 worlds, stays level in 10 and rises in 5. The median change is −1 person-day. **Neither prespecified criterion is met.**

The total falls by 291 days, from 2,903 to 2,612. The mean paired change is −291/32 = −9.09375 days per world. Large decreases pull the mean down. Only 11 worlds show a decrease of at least seven days. The 16th and 17th ordered changes are both −1. The target required at least 24 decreases and a median of −7 or less.

### Additional analysis of who is present

All 524 initially displaced people remain in the local count for seven evenings under both plans, contributing 3,668 person-days. People entering the count after day 31 add 170 days without an order and 220 with relief. Individuals can appear repeatedly. The change in days without a host is 50 extra displaced person-days minus 341 extra hosted days, giving −291.

- **Paranos, 39026.** The unique largest decrease is −48. Of 119 displaced person-days under each plan, hosted days rise from 0 to 48.
- **Carrillos, 39029.** The unique largest increase is +40. Five initially displaced people contribute 35 days under each plan. New arrivals add 34 or 82 days. Total displaced person-days rise from 69 to 117, hosted days from 43 to 51 and days without a host from 26 to 66. The extra 48 displaced days minus 8 additional hosted days give 40 more days without a host. Total need rises from 4,456 to 5,437 while mean need per displaced person-day falls from 64.58 to 46.47 points.
- **Marsala, 39007.** Days without hosts fall by 6 even though hosted days fall by 2. Total displaced person-days fall by 8. A decrease can accompany less hosting.

### Risk of ordering relief

All 32 orders were available and cost 9 credits each, 288 in total. Agent status at the due date between days 33 and 35 shows 21 successes, 6 wounded agents and 5 agents at a safe house. Ten failures coincide with ties. In world 39016 at Estanchias Goucho the agent is wounded but days without a host rise by 2, from 65 to 67. Displaced person-days rise from 120 to 122 with 55 hosted days in both branches. Mission status alone does not determine the difference between simulations.

### Protocol fixed on 29 December 2026 at 04:53:41 Rome time

1. Check the protocol and model hashes. Run [Load](../scenari/carico.cfg) changing only the seed from 39001 through 39032. Exclude the development seeds 1994–2001. Advance 30 days from day 1 without orders.
2. On day 31 count each household lead with `hostChoice == 2` once in the home district. Closing load already includes recovery. Select the first maximum across districts 0–25 even if zero. In the game choose **D → Hosting → Load → Most blocked → Support**. Maxima range from 5 to 18 with no zeros. Nineteen different districts are selected. Ties occur in worlds 39007, 39024 and 39032.
3. From the same state compare branch 0 without new orders to branch 1 with one immediate Relief order in the same district, agent 2 and action 3. No retries or other interventions. Retain costs, failures and pending orders.
4. Sum evenings 32–38, excluding day 31. Count displaced people **currently present** each evening. Include new arrivals and exclude those returning home or moving away. Count everyone without a host, including those resting or below the need threshold. For each seed subtract the branch 0 total from branch 1.
5. Require at least 24 negative differences and a median ≤ −7 for a decrease, or at least 24 positive differences and a median ≥ +7 for the reverse criterion. Average the 16th and 17th ordered integers exactly. Seven days represent one person per evening. Three quarters of worlds is a consistency target chosen by the team. If any pair is missing, record why, keep valid observations and declare the criterion unevaluable without imputation or replacement. All 32 pairs are valid here.

**Limits.** People without hosts can be ineligible for hosting. This measure establishes neither refusal nor lack of shelter. A blocked offer concerns an otherwise eligible household even if no demand remains. Both branches use Load. This comparison evaluates ordering relief and cannot isolate the effect of introducing Load. Random sequences can diverge. Each seed has equal weight. Evenings, districts and people in the same world are interdependent. These thresholds have no statistical significance interpretation. The rules have not been validated against real communities.

## Indicatori / Measures

Somme delle sette sere nei 32 centri selezionati, uno per mondo. Ogni nucleo può offrire un posto. Le giornate di ospitalità e quelle senza ospitante ricompongono le presenze a ogni chiusura. / Seven-evening sums over one selected district per world. Each household can offer one place. Hosted days plus days without a host equal displaced person-days at every close.

| Misura / Measure | Nessun nuovo ordine / No new order | Soccorsi / Relief | Scarto / Change | Cali / Pari / Aumenti · Down / Tied / Up |
|---|---:|---:|---:|---:|
| Crediti / Credits | 0 | 288 | +288 | 0 / 0 / 32 |
| Nuclei residenti / Resident household-days | 3808 | 3808 | 0 | 0 / 32 / 0 |
| Carico, punti-giorno / Load point-days | 16392 | 19041 | +2649 | 5 / 11 / 16 |
| Ospitalità / Hosted days | 935 | 1276 | +341 | 4 / 11 / 17 |
| Blocchi / Blocked household-days | 1316 | 1750 | +434 | 2 / 12 / 18 |
| Idonei liberi / Eligible free household-days | 99 | 91 | −8 | 2 / 28 / 2 |
| Sfollati / Displaced person-days | 3838 | 3888 | +50 | 1 / 28 / 3 |
| **Senza ospitante / Without a host** | **2903** | **2612** | **−291** | **17 / 10 / 5** |
| Bisogno, punti-giorno / Need point-days | 277640 | 243393 | −34247 | 20 / 10 / 2 |

La percentuale aggregata senza ospitante scende dal 75,64% al 67,18%. Le proporzioni aggregate pesano di più i mondi con molte presenze. Nessuna misura secondaria cambia il criterio. / The pooled share without hosts falls from 75.64% to 67.18%. Pooled shares weight worlds with more displaced person-days more heavily. Secondary measures do not change the criterion.

## 32 mondi / 32 worlds

Ogni cella doppia mostra ramo 0 / ramo 1. B31 indica le offerte bloccate alla selezione. Lo scarto finale confronta le giornate senza ospitante. / Each paired cell gives branch 0 / branch 1. B31 counts blocked offers at selection. The last column compares days without a host.

| Seme / Seed | Centro / District | B31 | Crediti / Credits | Nuclei / Households | Carico / Load | Ospitati / Hosted | Blocchi / Blocked | Liberi / Free | Sfollati / Displaced | Senza / Unhosted | Bisogno / Need | Δ |
|---:|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| 39001 | 13 Matto Hanmos | 11 | 0 / 9 | 126 / 126 | 724 / 724 | 40 / 40 | 80 / 80 | 0 / 0 | 113 / 113 | 73 / 73 | 7782 / 7782 | 0 |
| 39002 | 1 Carrillos | 14 | 0 / 9 | 126 / 126 | 746 / 746 | 42 / 42 | 80 / 80 | 0 / 0 | 118 / 118 | 76 / 76 | 8031 / 8031 | 0 |
| 39003 | 5 Diablo Domingo | 13 | 0 / 9 | 112 / 112 | 143 / 424 | 10 / 41 | 3 / 19 | 0 / 0 | 119 / 119 | 109 / 78 | 9007 / 7066 | −31 |
| 39004 | 18 Marsala | 12 | 0 / 9 | 112 / 112 | 163 / 163 | 0 / 0 | 0 / 0 | 0 / 0 | 119 / 119 | 119 / 119 | 9894 / 9894 | 0 |
| 39005 | 2 Iguala | 17 | 0 / 9 | 133 / 133 | 608 / 608 | 23 / 23 | 32 / 32 | 0 / 0 | 119 / 119 | 96 / 96 | 8726 / 8726 | 0 |
| 39006 | 18 Marsala | 12 | 0 / 9 | 126 / 126 | 551 / 755 | 23 / 45 | 31 / 79 | 0 / 0 | 133 / 133 | 110 / 88 | 9682 / 7806 | −22 |
| 39007 | 18 Marsala | 10 | 0 / 9 | 119 / 119 | 698 / 674 | 46 / 44 | 72 / 74 | 0 / 0 | 129 / 121 | 83 / 77 | 8785 / 6280 | −6 |
| 39008 | 4 San Reynosa | 13 | 0 / 9 | 119 / 119 | 674 / 695 | 32 / 39 | 68 / 78 | 0 / 0 | 119 / 119 | 87 / 80 | 8351 / 6685 | −7 |
| 39009 | 0 Santa Helena | 14 | 0 / 9 | 112 / 112 | 665 / 695 | 42 / 47 | 38 / 65 | 0 / 0 | 119 / 119 | 77 / 72 | 8654 / 6928 | −5 |
| 39010 | 23 San Jerez | 15 | 0 / 9 | 105 / 105 | 125 / 331 | 0 / 45 | 0 / 0 | 0 / 0 | 182 / 182 | 182 / 137 | 14586 / 13028 | −45 |
| 39011 | 15 Compos Reynosa | 10 | 0 / 9 | 119 / 119 | 695 / 707 | 41 / 42 | 72 / 71 | 0 / 0 | 119 / 119 | 78 / 77 | 8265 / 6845 | −1 |
| 39012 | 10 Mesa Grande | 15 | 0 / 9 | 119 / 119 | 723 / 723 | 44 / 44 | 74 / 74 | 0 / 0 | 105 / 105 | 61 / 61 | 7217 / 7217 | 0 |
| 39013 | 0 Santa Helena | 10 | 0 / 9 | 126 / 126 | 701 / 701 | 36 / 36 | 87 / 87 | 0 / 0 | 119 / 119 | 83 / 83 | 8190 / 8190 | 0 |
| 39014 | 3 Morelos | 9 | 0 / 9 | 126 / 126 | 320 / 656 | 0 / 38 | 0 / 45 | 0 / 0 | 119 / 119 | 119 / 81 | 9154 / 7675 | −38 |
| 39015 | 15 Compos Reynosa | 13 | 0 / 9 | 112 / 112 | 585 / 585 | 45 / 45 | 56 / 56 | 10 / 10 | 77 / 77 | 32 / 32 | 5158 / 5158 | 0 |
| 39016 | 24 Estanchias Goucho | 11 | 0 / 9 | 119 / 119 | 712 / 712 | 55 / 55 | 60 / 60 | 3 / 3 | 120 / 122 | 65 / 67 | 8227 / 8370 | +2 |
| 39017 | 18 Marsala | 18 | 0 / 9 | 126 / 126 | 218 / 218 | 2 / 2 | 17 / 17 | 0 / 0 | 161 / 161 | 159 / 159 | 12255 / 12255 | 0 |
| 39018 | 24 Estanchias Goucho | 11 | 0 / 9 | 133 / 133 | 451 / 754 | 19 / 54 | 17 / 75 | 2 / 2 | 129 / 129 | 110 / 75 | 9646 / 7657 | −35 |
| 39019 | 18 Marsala | 12 | 0 / 9 | 112 / 112 | 388 / 628 | 15 / 38 | 21 / 57 | 0 / 0 | 119 / 119 | 104 / 81 | 8742 / 7041 | −23 |
| 39020 | 25 Cape Paulo | 13 | 0 / 9 | 119 / 119 | 521 / 638 | 37 / 41 | 30 / 59 | 0 / 0 | 140 / 140 | 103 / 99 | 10146 / 8746 | −4 |
| 39021 | 9 Los Verado | 13 | 0 / 9 | 91 / 91 | 348 / 495 | 2 / 30 | 37 / 61 | 0 / 0 | 133 / 133 | 131 / 103 | 10046 / 8098 | −28 |
| 39022 | 11 Tapajos | 11 | 0 / 9 | 119 / 119 | 733 / 721 | 47 / 48 | 53 / 66 | 0 / 0 | 161 / 161 | 114 / 113 | 11475 / 8857 | −1 |
| 39023 | 20 Mesa Caldera | 13 | 0 / 9 | 126 / 126 | 712 / 673 | 48 / 43 | 76 / 80 | 0 / 0 | 119 / 119 | 71 / 76 | 8047 / 6078 | +5 |
| 39024 | 10 Mesa Grande | 5 | 0 / 9 | 119 / 119 | 556 / 478 | 56 / 44 | 49 / 55 | 5 / 9 | 113 / 113 | 57 / 69 | 7626 / 5917 | +12 |
| 39025 | 21 La Verde | 11 | 0 / 9 | 119 / 119 | 614 / 587 | 47 / 45 | 56 / 63 | 5 / 3 | 91 / 99 | 44 / 54 | 6159 / 5409 | +10 |
| 39026 | 19 Paranos | 14 | 0 / 9 | 126 / 126 | 290 / 655 | 0 / 48 | 0 / 40 | 0 / 1 | 119 / 119 | 119 / 71 | 9435 / 7200 | −48 |
| 39027 | 9 Los Verado | 14 | 0 / 9 | 126 / 126 | 444 / 733 | 25 / 48 | 23 / 68 | 0 / 0 | 140 / 140 | 115 / 92 | 10270 / 8354 | −23 |
| 39028 | 4 San Reynosa | 14 | 0 / 9 | 112 / 112 | 631 / 634 | 40 / 41 | 71 / 70 | 0 / 0 | 119 / 119 | 79 / 78 | 8097 / 6521 | −1 |
| 39029 | 1 Carrillos | 6 | 0 / 9 | 112 / 112 | 380 / 406 | 43 / 51 | 31 / 35 | 36 / 25 | 69 / 117 | 26 / 66 | 4456 / 5437 | +40 |
| 39030 | 20 Mesa Caldera | 11 | 0 / 9 | 119 / 119 | 515 / 515 | 38 / 38 | 30 / 30 | 0 / 0 | 107 / 107 | 69 / 69 | 7708 / 7708 | 0 |
| 39031 | 2 Iguala | 12 | 0 / 9 | 112 / 112 | 316 / 565 | 5 / 47 | 10 / 32 | 0 / 0 | 133 / 133 | 128 / 86 | 10079 / 8690 | −42 |
| 39032 | 6 Nueva Laguana | 9 | 0 / 9 | 126 / 126 | 442 / 442 | 32 / 32 | 42 / 42 | 38 / 38 | 56 / 56 | 24 / 24 | 3744 / 3744 | 0 |

## Replica / Replication

I due programmi seguono percorsi indipendenti. Il [primo](../tests/sim_sostegno.cpp) legge la previsione su copie. Il [secondo](../tests/qa_sostegno.cpp) esegue i due rami e verifica i partner alle singole chiusure. Il suo file esiti.csv permette di controllare stato alla scadenza, ingressi e uscite. I due registri dei centri e i due dell’isola coincidono. Le 64 serie di controllo della partita comprendono entrambe le lingue per il ramo senza ordini.

The two programs use independent methods. The [first](../tests/sim_sostegno.cpp) reads the forecast from copies. The [second](../tests/qa_sostegno.cpp) plays both branches and checks partners at each daily close. Its esiti.csv records agent status at the due date and movements into and out of the count. Both district files and both island files match. The 64 game histories cover both languages for the no-order branch.

Dalla radice del progetto con un compilatore C++20, in una cartella temporanea separata dai salvataggi. / Run from the project root using a C++20 compiler and a temporary directory separate from saved games.

```sh
set -eu
out=$(mktemp -d)
echo "$out"
c++ -std=c++20 -O2 -Isim tests/sim_sostegno.cpp sim/sim.cpp sim/io.cpp -o "$out/design"
c++ -std=c++20 -O2 -Isim tests/qa_sostegno.cpp sim/sim.cpp sim/io.cpp -o "$out/qa"
"$out/design" "$out/a"
"$out/qa" "$out/b"
cmp "$out/a/sostegno.csv" "$out/b/sostegno.csv"
cmp "$out/a/isola.csv" "$out/b/isola.csv"
sha256sum "$out/a/sostegno.csv" "$out/a/isola.csv"
```

Per ciascun seme la colonna 13 contiene le somme nelle due righe consecutive. Usare frazioni esatte fino alla presentazione. Il codice Python 3 seguente replica il calcolo sul campione completo e si ferma se manca un confronto. / Column 13 holds the sums in consecutive rows for each seed. Keep exact fractions until display. This Python 3 example reproduces the calculation on the complete sample and stops on a missing pair.

```sh
python3 - "$out/a/sostegno.csv" <<'PY'
import csv, sys
from fractions import Fraction
from statistics import mean, median
with open(sys.argv[1], encoding="utf-8") as f:
    rows = csv.reader(f)
    next(rows)
    values = [list(map(int, row)) for row in rows]
assert len(values) == 64
d = []
for seed, a, b in zip(range(39001, 39033), values[::2], values[1::2]):
    assert a[:3] == b[:3] and a[0] == seed
    assert a[3:5] == [0, 1] and b[3:5] == [1, 1]
    d.append(Fraction(b[12] - a[12]))
print(sum(x < 0 for x in d), d.count(0), sum(x > 0 for x in d))
print(mean(d), median(d), min(d), max(d))
PY
```

Le colonne 1, 6, 13 e 10 dello storico del gioco corrispondono a giorno, sfollati sull’isola, fiducia e transizioni in `isola.csv`. Il controllo nazionale è separato dagli indicatori del centro. Eseguire il blocco seguente dopo aver compilato il gioco. / Game history columns 1, 6, 13 and 10 give the day, island-wide displacement, trust and handover count recorded in `isola.csv`. The national check is separate from district outcomes. Run the following after building the game.

```sh
echo 'seme,giorno,sfollati,fiducia,transizioni' >"$out/history.csv"
for seed in $(seq 39001 39032)
do
    for lang in it en
    do
        ./build/cintel --lang "$lang" --data "$out/profile" --scenario scenari/carico.cfg \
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
b5ce2ba85488ff144a3f99e95d98ecedac7924960a79c8b3f16ea65b7d52a97f  VALIDAZIONE.md
5a54e2055546a95aabcc328ef15fd6b566efaf61b4bb3b9775f17c84c68f78e5  modello.sha256
68db5220aa132908dcc291559a1487f9ba6e3297c98143e866208438b15cec73  sim/sim.cpp
03eedf1070497e49fa0502294ba53779f9893476fc7097d3fd10349136c86e87  sim/sim.hpp
fe0130c23c5163bab98a165eb65bf707323a5b9937b29ce955989b1c65843159  sim/io.cpp
2ec5f4e511cfabfad2c4ca9059f929108c4be9e2457877514eb829ed2a3235d9  sim/luoghi.inc
8f641e179631002f28720e1f7192c175797dd0307a94756cc5f9a297238ab83c  scenari/carico.cfg
656991f87f705e75c638490e39b30dd6a1c9908fe3da45abcfddbeaff4aeca6f  sostegno.csv
1b8d149b3180544f83b4901383974ec158acc691516fc75ddc583e66ccfbe221  isola.csv
```
