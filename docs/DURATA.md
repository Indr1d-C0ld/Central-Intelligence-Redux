# Sao Madrigal · Durata dei patti / Pact duration

[Italiano](#italiano) · [English](#english) · [Indicatori / Measures](#indicatori--measures) · [32 mondi / 32 worlds](#32-mondi--32-worlds) · [Replica / Replication](#replica--replication)

## Italiano

**Concedere tre giorni di riesame aumenta la durata dei patti al di fuori dell’attesa?** Nei 32 mondi osservati il conteggio aumenta in 5, resta uguale in 27 e diminuisce in 0. La mediana è zero giornate. **Nessuna delle due soglie fissate prima della prova è raggiunta.** Per quella positiva servivano almeno 16 aumenti e una mediana di almeno 10 giornate.

Il gioco mantiene attivo il patto durante il riesame. Includendo l’attesa, il totale passa da 2.701 a 2.873 giornate, con 16 aumenti. Delle 172 giornate aggiuntive, 71 si trascorrono in attesa. Tolte queste ultime, rimangono **101 giornate in più**, da 2.701 a 2.802. In 11 dei 16 mondi con un aumento lordo, l’attesa spiega l’intera differenza.

### Come leggere il risultato

La media semplice degli scarti è +101/32 = **+3,15625 giornate per mondo**. Al 16° e al 17° posto della serie ordinata ci sono due zeri. I cinque aumenti sono +6 nel 40009, +39 nel 40010, +13 nel 40016, +2 nel 40025 e +41 nel 40029. I soli due aumenti maggiori rappresentano 80 giornate su 101.

Il massimo è +41 nel solo 40029. Il minimo è zero nei 27 semi seguenti, con intervalli inclusivi. **40001–40008, 40011–40015, 40017–40024, 40026–40028 e 40030–40032.** In otto mondi non si forma alcun patto e in sedici non inizia alcun riesame. Sono tutti inclusi.

### Esempio prescelto dalla regola del massimo assoluto

**Seme 40029, Compos Reynosa.** Il consiglio aderisce il giorno 20. Il giorno 77 l’isola ha tre patti e fiducia 26 in entrambi i mondi. Con la regola immediata, al giorno 78 Compos Reynosa revoca e l’isola scende a due patti e fiducia 24. Con Rinvio il patto rimane in esame le sere 78, 79 e 80. Il giorno 81 il consiglio conferma. Dal giorno 81 al 121 compresi ci sono 41 sere con un patto in più fuori attesa. Le giornate totali passano da 212 a 256. Sottraendo le 3 di attesa da 256 si ottiene 253, quindi lo scarto principale è 253 − 212 = **+41**.

Per osservare il caso, avviare separatamente i due scenari con `--seed 40029 --place 15` e avanzare senza ordini. Dal giorno 78, nella partita con Rinvio, aprire **D → Governo → Consigli → Rinvio**. Il registro delle notizie conserva gli eventi locali. La previsione Durata confronta solo le dieci sere successive a una stessa posizione e resta indisponibile durante un riesame. Lo studio segue due partite intere indipendentemente dal pannello.

### Decisioni, esiti e limiti

I 25 rinvii aperti danno 5 conferme e 18 revoche, con 2 decisioni ancora pendenti al giorno 121, nei semi 40009 e 40018. Nel ramo immediato si registrano 22 revoche. Il 40018 termina con un patto in più ancora in attesa e scarto principale zero. Il 40010 termina invece senza patti in entrambi i rami dopo avere accumulato 39 giornate in più fuori attesa.

In ciascun ramo si contano 94 passaggi di governo e 1.567 sere con governo civile su 3.840 sere simulate. Il confronto data per data trova **zero coppie con almeno una sera di governo diverso**. L’uguaglianza dei totali, da sola, non basterebbe a stabilirlo.

Il conteggio fuori attesa comprende anche nuove adesioni ed effetti indiretti. Non misura la sopravvivenza individuale di un singolo patto. Le osservazioni di uno stesso mondo sono dipendenti. Le soglie esprimono obiettivi di gioco e non hanno valore di test statistico. Il mancato raggiungimento non dimostra equivalenza. I risultati riguardano il modello e questi scenari senza ordini. Non dimostrano benefici per la popolazione né descrivono comunità reali.

### Piano fissato il 29 dicembre 2026 alle 05:27:44 di Roma

1. Verificare le impronte del piano, del modello e delle configurazioni prima di aprire il campione. Usare tutti i semi da 40001 a 40032 inclusi. Escludere quelli di sviluppo 1994–2001. Per ogni seme avviare il ramo 0 da [Turni](../scenari/turni.cfg) e il ramo 1 da [Rinvio](../scenari/rinvio.cfg). Cambia solo `review=1`. Controllare che centri, patti, governo, fiducia e stato casuale coincidano alla partenza.
2. Partire al giorno 1 e avanzare senza ordini per 120 chiusure consecutive, dal giorno 2 al 121. Nessun azzeramento, intervento o prolungamento per concludere i rinvii. Conservare anche i mondi senza patti o rinvii.
3. Ogni sera contare in tutti i 26 centri i patti attivi P e quelli in esame A. Ogni A deve essere attivo. Un patto in vigore per cinque sere di cui tre in attesa contribuisce due giornate fuori attesa. Sommare P − A su tutte le sere. Per ogni seme sottrarre il totale del ramo 0 da quello del ramo 1.
4. Dare lo stesso peso alle 32 coppie. Riportare cali, parità, aumenti, somma, media semplice, mediana esatta fra il 16° e il 17° scarto ordinato ed estremi con tutti i semi a pari merito. Soglia positiva di almeno 16 aumenti e mediana ≥ 10, o soglia negativa di almeno 16 cali e mediana ≤ −10. Dieci giornate corrispondono a un intervallo tra sedute. Se mancano coppie o i due conteggi indipendenti discordano, lasciare il criterio non valutato finché la verifica non è ripristinata. Nessuna sostituzione o imputazione.
5. Come misure secondarie registrare P, A, aperture, conferme, revoche locali e rinvii pendenti. Nel ramo 1 verificare che aperture = conferme + revoche + pendenti. Al giorno 121 registrare patti e fiducia. Contare i passaggi nel periodo e le sere con governo civile dopo la decisione nazionale. Confrontare anche il calendario delle forme di governo. Selezionare per l’esempio lo scarto principale di maggior valore assoluto, a parità il seme più basso, anche con tutti zeri.
6. Verificare l’assenza di ordini. Incrociare il conteggio dagli eventi dei consigli con una ricostruzione indipendente dagli stati giornalieri. Controllare le colonne nazionali disponibili tramite le esportazioni del gioco nelle due lingue. Tutte le coppie della prova sono valide.

## English

**Does allowing three days for review extend pact duration outside the waiting period?** Of 32 worlds, 5 show an increase, 27 are tied and none show a decrease. The median change is zero days. **Neither prespecified threshold was met.** The positive target required at least 16 increases and a median of at least 10 days.

Pacts remain active during review. Including that time, the total rises from 2,701 to 2,873 pact-days with increases in 16 worlds. Of the 172 extra days, 71 are spent waiting. Excluding them leaves **101 additional pact-days**, from 2,701 to 2,802. In 11 of the 16 worlds with a gross increase, waiting explains the entire difference.

### Reading the result

The arithmetic mean of paired differences is +101/32 = **+3.15625 days per world**. Both the 16th and 17th ordered values are zero. The five increases are +6 in 40009, +39 in 40010, +13 in 40016, +2 in 40025 and +41 in 40029. The two largest account for 80 of the 101 additional days.

The unique maximum is +41 in 40029. The minimum is zero in these 27 seeds, with ranges inclusive. **40001–40008, 40011–40015, 40017–40024, 40026–40028 and 40030–40032.** Eight worlds never form a pact and sixteen never start a review. All are included.

### Example selected by the largest absolute difference

**Seed 40029, Compos Reynosa.** The council joins on day 20. On day 77 the island has three pacts and trust of 26 under both rules. With immediate revocation, on day 78 Compos Reynosa withdraws and the island falls to two pacts and trust of 24. With Review the pact remains under consideration on evenings 78, 79 and 80. The council upholds it on day 81. From day 81 through 121 inclusive, there are 41 evenings with an extra pact outside review. Gross pact-days rise from 212 to 256. Subtracting the three waiting days from 256 gives 253. The primary difference is 253 − 212 = **+41**.

To observe the example, run each scenario separately with `--seed 40029 --place 15` and advance without orders. On day 78 in the Review game open **D → Government → Councils → Review**. The news log records local events. The Duration forecast compares only the next ten evenings from a shared current state and is unavailable while a review is open. The study follows two entire games independently of that panel.

### Decisions, outcomes and limits

Of 25 reviews opened, 5 upheld the pact, 18 ended in revocation and 2 were still pending on day 121, in seeds 40009 and 40018. The immediate branch recorded 22 revocations. In 40018 one extra pact remains under review at the close, with zero primary difference. In 40010 neither branch has a pact at the end despite an increase of 39 days outside review.

Each branch records 94 government handovers and 1,567 civilian evenings across 3,840 simulated evenings. Comparing dates directly finds **zero pairs with any evening under a different form of government**. Matching totals alone would not have established this.

Days outside review also capture new accessions and indirect changes. The count does not measure individual pact survival. Observations within a world are dependent. The thresholds are game design targets with no statistical significance interpretation. Missing a threshold does not prove equivalence. Results apply to this model and these scenarios without orders. They establish no population benefit or real-world correspondence.

### Plan fixed on 29 December 2026 at 05:27:44 Rome time

1. Verify the protocol, model and configuration hashes before opening the sample. Use all seeds from 40001 through 40032. Exclude development seeds 1994–2001. For each seed start branch 0 from [Shifts](../scenari/turni.cfg) and branch 1 from [Review](../scenari/rinvio.cfg). Only `review=1` changes. Verify equal starting districts, pacts, government, trust and random generator state.
2. Start on day 1 and advance without orders for 120 consecutive closes from day 2 through 121. No resets, interventions or extensions to finish pending reviews. Retain worlds without pacts or reviews.
3. Each evening count active pacts P and pacts under review A across all 26 districts. Every pact under review must be active. A pact active on five evenings, three of them spent waiting, contributes two days outside review. Sum P − A across all evenings. For each seed subtract the branch 0 total from branch 1.
4. Give each pair equal weight. Report decreases, ties, increases, the sum, arithmetic mean, exact median of the 16th and 17th ordered differences and all seeds tied at the extremes. The positive threshold requires at least 16 increases and a median ≥ 10. The negative threshold requires at least 16 decreases and a median ≤ −10. Ten days span one interval between meetings. If a pair is missing or independent counts disagree, leave the criterion unevaluated until verification is restored. No replacement or imputation.
5. Secondary measures include P, A, reviews opened, pacts upheld, local revocations and pending reviews. In branch 1 verify that openings equal confirmations plus revocations plus pending reviews. Record pacts and trust at day 121. Count handovers and civilian evenings after each national decision. Compare government types by date. Select the example with the largest absolute primary difference, breaking ties by lowest seed even if all differences are zero.
6. Check that no orders were issued. Compare the count from council events against an independent reconstruction from daily states. Check available national columns against game exports in both languages. All observed pairs are valid.

## Indicatori / Measures

Somme sulle 32 partite per ramo. Per la fiducia si somma il valore dell’ultima sera di ciascun mondo. / Sums across 32 games per branch. Trust sums the final reading in each world.

| Misura / Measure | Turni / Shifts | Rinvio / Review | Scarto / Change | Cali / Pari / Aumenti · Down / Tied / Up |
|---|---:|---:|---:|---:|
| Giornate di patto / Pact-days | 2701 | 2873 | +172 | 0 / 16 / 16 |
| Di cui in attesa / Waiting days | 0 | 71 | +71 | 0 / 16 / 16 |
| **Fuori attesa / Outside review** | **2701** | **2802** | **+101** | **0 / 27 / 5** |
| Rinvii aperti / Reviews opened | 0 | 25 | +25 | 0 / 16 / 16 |
| Patti confermati / Pacts upheld | 0 | 5 | +5 | 0 / 27 / 5 |
| Revoche locali / Local revocations | 22 | 18 | −4 | 4 / 28 / 0 |
| In esame al giorno 121 / Pending on day 121 | 0 | 2 | +2 | 0 / 30 / 2 |
| Patti al giorno 121 / Pacts on day 121 | 20 | 24 | +4 | 0 / 28 / 4 |
| Fiducia al giorno 121 / Trust on day 121 | 536 | 556 | +20 | 0 / 24 / 8 |
| Passaggi di governo / Handovers | 94 | 94 | 0 | 0 / 32 / 0 |
| Sere con governo civile / Civilian evenings | 1567 | 1567 | 0 | 0 / 32 / 0 |

## 32 mondi / 32 worlds

Ogni cella doppia mostra Turni / Rinvio. Le prime tre misure sono giornate di patto. Le tre colonne successive contano eventi. Pendenti, patti e fiducia sono valori finali. Δ è lo scarto fuori attesa. / Each paired cell gives Shifts / Review. The first three measures are pact-days. The next three count events. Pending, pacts and trust are final values. Δ is the difference outside review.

| Seme / Seed | Totale / All | Attesa / Waiting | Fuori / Outside | Aperture / Opened | Conferme / Upheld | Revoche / Revoked | Pendenti / Pending | Patti / Pacts | Fiducia / Trust | Passaggi / Handovers | Sere civili / Civilian evenings | Δ |
|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| 40001 | 12 / 12 | 0 / 0 | 12 / 12 | 0 / 0 | 0 / 0 | 0 / 0 | 0 / 0 | 1 / 1 | 12 / 12 | 3 / 3 | 45 / 45 | 0 |
| 40002 | 296 / 296 | 0 / 0 | 296 / 296 | 0 / 0 | 0 / 0 | 0 / 0 | 0 / 0 | 3 / 3 | 28 / 28 | 3 / 3 | 50 / 50 | 0 |
| 40003 | 0 / 0 | 0 / 0 | 0 / 0 | 0 / 0 | 0 / 0 | 0 / 0 | 0 / 0 | 0 / 0 | 9 / 9 | 2 / 2 | 31 / 31 | 0 |
| 40004 | 101 / 107 | 0 / 6 | 101 / 101 | 0 / 2 | 0 / 0 | 2 / 2 | 0 / 0 | 0 / 0 | 15 / 15 | 3 / 3 | 48 / 48 | 0 |
| 40005 | 92 / 92 | 0 / 0 | 92 / 92 | 0 / 0 | 0 / 0 | 0 / 0 | 0 / 0 | 1 / 1 | 22 / 22 | 3 / 3 | 45 / 45 | 0 |
| 40006 | 0 / 0 | 0 / 0 | 0 / 0 | 0 / 0 | 0 / 0 | 0 / 0 | 0 / 0 | 0 / 0 | 9 / 9 | 3 / 3 | 49 / 49 | 0 |
| 40007 | 127 / 130 | 0 / 3 | 127 / 127 | 0 / 1 | 0 / 0 | 1 / 1 | 0 / 0 | 1 / 1 | 23 / 23 | 3 / 3 | 61 / 61 | 0 |
| 40008 | 124 / 130 | 0 / 6 | 124 / 124 | 0 / 2 | 0 / 0 | 2 / 2 | 0 / 0 | 0 / 0 | 15 / 17 | 3 / 3 | 38 / 38 | 0 |
| 40009 | 154 / 164 | 0 / 4 | 154 / 160 | 0 / 2 | 0 / 1 | 1 / 0 | 0 / 1 | 1 / 2 | 21 / 23 | 3 / 3 | 38 / 38 | +6 |
| 40010 | 32 / 77 | 0 / 6 | 32 / 71 | 0 / 2 | 0 / 1 | 1 / 1 | 0 / 0 | 0 / 0 | 12 / 18 | 3 / 3 | 51 / 51 | +39 |
| 40011 | 84 / 87 | 0 / 3 | 84 / 84 | 0 / 1 | 0 / 0 | 1 / 1 | 0 / 0 | 0 / 0 | 18 / 18 | 3 / 3 | 59 / 59 | 0 |
| 40012 | 175 / 178 | 0 / 3 | 175 / 175 | 0 / 1 | 0 / 0 | 1 / 1 | 0 / 0 | 1 / 1 | 23 / 23 | 3 / 3 | 56 / 56 | 0 |
| 40013 | 82 / 82 | 0 / 0 | 82 / 82 | 0 / 0 | 0 / 0 | 0 / 0 | 0 / 0 | 1 / 1 | 22 / 22 | 3 / 3 | 51 / 51 | 0 |
| 40014 | 22 / 22 | 0 / 0 | 22 / 22 | 0 / 0 | 0 / 0 | 0 / 0 | 0 / 0 | 1 / 1 | 14 / 14 | 3 / 3 | 54 / 54 | 0 |
| 40015 | 12 / 12 | 0 / 0 | 12 / 12 | 0 / 0 | 0 / 0 | 0 / 0 | 0 / 0 | 1 / 1 | 12 / 12 | 3 / 3 | 45 / 45 | 0 |
| 40016 | 124 / 146 | 0 / 9 | 124 / 137 | 0 / 3 | 0 / 1 | 2 / 2 | 0 / 0 | 1 / 1 | 20 / 20 | 3 / 3 | 50 / 50 | +13 |
| 40017 | 204 / 204 | 0 / 0 | 204 / 204 | 0 / 0 | 0 / 0 | 0 / 0 | 0 / 0 | 2 / 2 | 27 / 27 | 3 / 3 | 56 / 56 | 0 |
| 40018 | 115 / 119 | 0 / 4 | 115 / 115 | 0 / 2 | 0 / 0 | 2 / 1 | 0 / 1 | 0 / 1 | 19 / 21 | 3 / 3 | 45 / 45 | 0 |
| 40019 | 0 / 0 | 0 / 0 | 0 / 0 | 0 / 0 | 0 / 0 | 0 / 0 | 0 / 0 | 0 / 0 | 9 / 9 | 3 / 3 | 61 / 61 | 0 |
| 40020 | 82 / 82 | 0 / 0 | 82 / 82 | 0 / 0 | 0 / 0 | 0 / 0 | 0 / 0 | 1 / 1 | 22 / 22 | 3 / 3 | 56 / 56 | 0 |
| 40021 | 0 / 0 | 0 / 0 | 0 / 0 | 0 / 0 | 0 / 0 | 0 / 0 | 0 / 0 | 0 / 0 | 9 / 9 | 3 / 3 | 49 / 49 | 0 |
| 40022 | 0 / 0 | 0 / 0 | 0 / 0 | 0 / 0 | 0 / 0 | 0 / 0 | 0 / 0 | 0 / 0 | 9 / 9 | 3 / 3 | 49 / 49 | 0 |
| 40023 | 71 / 74 | 0 / 3 | 71 / 71 | 0 / 1 | 0 / 0 | 1 / 1 | 0 / 0 | 0 / 0 | 18 / 18 | 3 / 3 | 44 / 44 | 0 |
| 40024 | 0 / 0 | 0 / 0 | 0 / 0 | 0 / 0 | 0 / 0 | 0 / 0 | 0 / 0 | 0 / 0 | 9 / 9 | 3 / 3 | 59 / 59 | 0 |
| 40025 | 169 / 174 | 0 / 3 | 169 / 171 | 0 / 1 | 0 / 1 | 1 / 0 | 0 / 0 | 1 / 2 | 23 / 25 | 3 / 3 | 45 / 45 | +2 |
| 40026 | 73 / 76 | 0 / 3 | 73 / 73 | 0 / 1 | 0 / 0 | 1 / 1 | 0 / 0 | 0 / 0 | 18 / 18 | 3 / 3 | 35 / 35 | 0 |
| 40027 | 0 / 0 | 0 / 0 | 0 / 0 | 0 / 0 | 0 / 0 | 0 / 0 | 0 / 0 | 0 / 0 | 9 / 9 | 3 / 3 | 59 / 59 | 0 |
| 40028 | 68 / 71 | 0 / 3 | 68 / 68 | 0 / 1 | 0 / 0 | 1 / 1 | 0 / 0 | 0 / 0 | 16 / 18 | 3 / 3 | 52 / 52 | 0 |
| 40029 | 212 / 256 | 0 / 3 | 212 / 253 | 0 / 1 | 0 / 1 | 1 / 0 | 0 / 0 | 2 / 3 | 24 / 26 | 3 / 3 | 45 / 45 | +41 |
| 40030 | 0 / 0 | 0 / 0 | 0 / 0 | 0 / 0 | 0 / 0 | 0 / 0 | 0 / 0 | 0 / 0 | 9 / 9 | 3 / 3 | 49 / 49 | 0 |
| 40031 | 72 / 78 | 0 / 6 | 72 / 72 | 0 / 2 | 0 / 0 | 2 / 2 | 0 / 0 | 1 / 1 | 16 / 18 | 2 / 2 | 31 / 31 | 0 |
| 40032 | 198 / 204 | 0 / 6 | 198 / 198 | 0 / 2 | 0 / 0 | 2 / 2 | 0 / 0 | 1 / 1 | 24 / 24 | 3 / 3 | 61 / 61 | 0 |

## Replica / Replication

I due programmi sono indipendenti. [Il primo](../tests/sim_durata.cpp) segue gli eventi dei consigli mantenendo per ciascuno il patto e la data di riesame. Li controlla a ogni chiusura contro lo stato locale. [Il secondo](../tests/qa_durata.cpp) ricostruisce le misure dalle variazioni quotidiane. I programmi concordano su tutte le 64 righe per mondo e sulle 7.680 chiusure. Il controllo nazionale del gioco riproduce le prime sette colonne in italiano e inglese.

The [first program](../tests/sim_durata.cpp) follows council events and tracks each pact and review date, checking them against local state every evening. The [second program](../tests/qa_durata.cpp) independently reconstructs outcomes from daily changes. Both agree on all 64 world summaries and 7,680 daily closes. The game reproduces the first seven daily columns in both languages.

### Due contatori / Two counters

Dalla radice del progetto, con compilatore C++20 e shell Linux. Eseguire i blocchi nella stessa shell. La cartella temporanea è separata dai salvataggi del giocatore. / From the project root using a C++20 compiler and a Linux shell. Run the blocks in the same shell. The temporary directory is separate from player saves.

```sh
set -eu
out=$(mktemp -d)
echo "$out"
c++ -std=c++20 -O2 -Isim tests/sim_durata.cpp sim/sim.cpp sim/io.cpp -o "$out/design"
c++ -std=c++20 -O2 -Isim tests/qa_durata.cpp sim/sim.cpp sim/io.cpp -o "$out/qa"
"$out/design" "$out/a"
"$out/qa" "$out/b"
cmp "$out/a/durata.csv" "$out/b/durata.csv"
cmp "$out/a/isola.csv" "$out/b/isola.csv"
sha256sum "$out/a/durata.csv" "$out/a/isola.csv"
```

Per replicare il calcolo con Python 3, usare la quinta colonna di `durata.csv`. Il programma si ferma se manca una coppia. / Use column 5 of `durata.csv` to reproduce the calculation with Python 3. The script stops if a pair is missing.

```sh
python3 - "$out/a" <<'PY'
import csv, sys
from fractions import Fraction
from pathlib import Path
from statistics import median
def read(name):
    with (Path(sys.argv[1]) / name).open(encoding="utf-8") as file:
        reader = csv.reader(file)
        next(reader)
        return [list(map(int, row)) for row in reader]
summary, daily = read("durata.csv"), read("isola.csv")
assert len(summary) == 64 and len(daily) == 7680
changes = {}
different = []
for i in range(32):
    seed = 40001 + i
    a, b = summary[2*i:2*i+2]
    assert b[5] == b[6] + b[7] + b[8]
    governments = []
    for branch, row in enumerate((a, b)):
        assert row[:2] == [seed, branch] and row[4] == row[2] - row[3]
        offset = (2*i + branch)*120
        days = daily[offset:offset+120]
        assert all(d[:3] == [seed, branch, n] and 0 <= d[7] <= d[3]
                   for n, d in enumerate(days, 2))
        for j, k in [(3, 2), (7, 3), (8, 5), (9, 6), (10, 7), (6, 12)]:
            assert sum(d[j] for d in days) == row[k]
        assert [days[-1][j] for j in (7, 3, 4, 5)] == row[8:12]
        governments.append([d[6] for d in days])
    if governments[0] != governments[1]:
        different.append(seed)
    changes[seed] = b[4] - a[4]
values = list(changes.values())
print(sum(v < 0 for v in values), values.count(0), sum(v > 0 for v in values))
print(sum(values), Fraction(sum(values), 32), median(values))
for extreme in (min(values), max(values)):
    print(extreme, [s for s in changes if changes[s] == extreme])
print(min(changes, key=lambda s: (-abs(changes[s]), s)), different)
for k in range(2, 13):
    print(k+1, sum(r[k] for r in summary[::2]), sum(r[k] for r in summary[1::2]))
PY
```

### Cronologia nazionale / National history

Dopo la compilazione del gioco, le colonne 1, 9, 13, 10 e 14 dello storico riproducono giorno, patti, fiducia, passaggi cumulativi e forma di governo. Lo storico nazionale non contiene le decisioni dei singoli consigli. / After building the game, history columns 1, 9, 13, 10 and 14 reproduce day, pacts, trust, cumulative handovers and government type. National history does not contain individual council decisions.

```sh
echo 'seed,branch,day,pacts,trust,transitions,civilian' >"$out/history.csv"
for seed in $(seq 40001 40032)
do
    for branch in 0 1
    do
        scenario=turni
        if [ "$branch" = 1 ]; then scenario=rinvio; fi
        for lang in it en
        do
            ./build/cintel --lang "$lang" --data "$out/profile" --scenario "scenari/$scenario.cfg" \
                --seed "$seed" --days 120 --policy observe --csv "$out/$lang.csv" >/dev/null
            tail -n +2 "$out/$lang.csv" >"$out/$lang"
        done
        cmp "$out/it" "$out/en"
        awk -F, -v s="$seed" -v b="$branch" 'BEGIN {OFS=","} $1>=2 && $1<=121 {print s,b,$1,$9,$13,$10,$14}' "$out/it"
    done
done >>"$out/history.csv"
cut -d, -f1-7 "$out/a/isola.csv" >"$out/national.csv"
cmp "$out/national.csv" "$out/history.csv"
```

### Impronte SHA-256 / SHA-256 hashes

Le prime due identificano il piano originale e il suo elenco degli input. Il piano operativo è riportato sopra in entrambe le lingue. Seguono i sei file del modello e i due CSV comuni. / The first two identify the original plan and input manifest. The operational protocol appears above in both languages. The next six files are the model inputs, followed by both matching CSV files.

```text
582327cf4594b6f8c7d7d6dfd1456bbc5190473541ea1739ab9b3d665fff75d4  VALIDAZIONE.md
e2c1c3bf8fede283466eff86fe0b825fdcc2d355f0158c79cd8e643ac9b34d94  modello.sha256
8a0fdea1ca54d5ed663a7e9bde4bf36249150d9716de76e31d0f8535eea29388  sim/sim.cpp
31bdb5da05463edfebf65d987a36547aae358ba8ce67cd991e13d9feb822e52c  sim/sim.hpp
0106eb959ed5bcf2223e557574b4a608c107ad3e991963f51b8e8c5d26508599  sim/io.cpp
2ec5f4e511cfabfad2c4ca9059f929108c4be9e2457877514eb829ed2a3235d9  sim/luoghi.inc
2544f84a0c2c8575a2054724380a674d4415176c5ef7208d92afb01dd8a54a4a  scenari/turni.cfg
f17cebb9418997da2efe14a37114e09227690a79298f574e521c92c696f4f18d  scenari/rinvio.cfg
31049fa23a70c3f36135e3071b3cb85e6c763244af0f2e431a11de938ad8c206  durata.csv
0086b9c278f495fc9dbad517a17f02d32e36435fc0c518b23c802867d4c5a2cc  isola.csv
```
