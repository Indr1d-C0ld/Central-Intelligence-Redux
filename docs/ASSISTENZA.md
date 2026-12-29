# Sao Madrigal · Turni di assistenza / Relief shifts

[Italiano](#italiano) · [English](#english) · [Misure / Measures](#misure-complementari--secondary-outcomes) · [32 coppie / 32 pairs](#32-coppie--32-pairs) · [Concentrazione / Concentration](#concentrazione--concentration) · [Replica / Replication](#replica--replication)

## Italiano

**Se medici e ingegneri possono aiutare un centro vicino per un giorno, diminuisce la quota delle giornate che gli sfollati trascorrono in centri con servizi sotto 45?** La quota cala in 18 coppie, resta uguale in una e aumenta in 13. La differenza mediana è di −0,083787 punti percentuali. Il criterio prestabilito richiedeva 24 diminuzioni e una mediana pari o inferiore a −0,10. **Nessuna delle due condizioni è soddisfatta.** Manca anche il criterio opposto.

### Perché la quota scende mentre le giornate aumentano

| Totali di 32 partite | Provenienza | Turni |
|---|---:|---:|
| Giornate degli sfollati con servizi sotto 45 | 369.501 | 369.793 |
| Tutte le giornate degli sfollati | 952.994 | 953.943 |
| Quota aggregata | 38,77265% | 38,76469% |
| Giornate degli sfollati con servizi sotto 40 | 214.944 | 213.335 |
| Quota sotto 40 | 22,55460% | 22,36350% |
| Giornate degli altri presenti sotto 45, unità comprese | 762.375 | 763.062 |

Sommando le partite, il numeratore cresce di 292 giornate, il denominatore di 949. Il secondo cresce un po’ più rapidamente in proporzione. La quota aggregata scende di 0,007962 punti. La singola coppia racconta un’altra parte della storia. **In nessuna coppia conteggio e quota cambiano in direzioni diverse.** Il solo pareggio, seme 36002, riguarda entrambi. Non ci sono pareggi limitati a uno dei due indicatori.

La quota aggregata pesa ogni mondo in base alle sue giornate di sfollamento. La media degli scarti, −0,032418 punti, attribuisce pari peso a ogni coppia. La mediana usa i due scarti centrali, circa −0,085647 e −0,081926. È la mediana a entrare nel criterio con il numero di cali.

### Casi sfavorevoli ed estremi

Due peggioramenti raggiungono almeno +1,00 punti. Il seme **36007** mostra l’aumento maggiore, +1,570759 punti e 580 giornate sotto soglia in più. Il **36024** registra +1,436001 punti e 551 giornate in più. La diminuzione maggiore compare con **36008**, −3,454760 punti e 888 giornate sotto soglia in meno, mentre le giornate di sfollamento complessive aumentano di 493. Tutti i semi sono inclusi nelle tabelle.

### Protocollo fissato il 29 dicembre 2026

1. Prima di aprire il campione abbiamo verificato le impronte del piano, del modello e delle configurazioni. Per ognuno dei 32 semi consecutivi da 36001 a 36032 abbiamo avviato [Provenienza](../scenari/provenienza.cfg) e [Turni](../scenari/turni.cfg). Cambia solo `shifts=1`. Le due partite iniziano con persone, contatti, condizioni locali e stato casuale uguali. I semi di sviluppo 1994–2001 rimangono esclusi. Nessun ordine, sostituzione di semi o modifica della taratura.
2. Partenza al giorno 1. Osservare una chiusura dopo ogni avanzamento dal giorno 2 al 91 incluso. Si contano 26 centri per 90 giorni, quindi 2.340 giornate di distretto per partita. Uno sfollato presente per tre giorni conta tre giornate. Conta il luogo effettivo alla chiusura. I giorni 90 e 91 forniscono anche due conteggi separati degli sfollati presenti in quelle date.
3. Per ogni mondo dividere la somma delle presenze degli sfollati nei centri con servizi strettamente sotto 45 per la somma di tutte le presenze degli sfollati. Moltiplicare per 100. Il valore 45 è escluso dal numeratore. La misura sotto 40 resta secondaria per confronto con la scheda Continuità.
4. Per ogni coppia sottrarre la quota di Provenienza da quella di Turni. Decidere il segno confrontando i prodotti incrociati di interi. Per la mediana prendere la media degli scarti ordinati al 16° e 17° posto senza arrotondare le quote. Il criterio opposto alla riduzione richiede almeno 24 aumenti e mediana ≥ +0,10 punti. Un decimo di punto equivale a una giornata ogni mille a parità di denominatore. Con denominatore nullo si conserva la partita, si lascia la quota mancante e si dichiara il criterio non valutabile sull’intero campione. Qui tutti i denominatori sono positivi.

### Quanto lavoro si sposta

In **I → Lavoro locale → Turni** si osserva il passaggio di una persona per un giorno. Il centro cedente perde un attivo della salute e quello di arrivo ne guadagna uno. Il termine sanitario vale al massimo quattro. Se alla partenza restano meno di quattro attivi si perde un punto del termine. Se dopo l’arrivo ce ne sono al massimo quattro si guadagna un punto. Il livello finale dei servizi dipende anche da altri fattori. Vedi le [regole dei turni](SIMULAZIONE.md#turni-di-assistenza).

In 394 dei 2.210 turni (17,82805%) la partenza costa un punto del termine. Tutti i 2.210 arrivi ne aggiungono uno. Sommando le persone distinte in ciascun mondo si contano 1.722 lavoratori. I turni successivi al primo sono 488 (22,08145%). I dieci più impegnati di ciascuna partita, ordinati per turni decrescenti e poi indice crescente, svolgono in totale 643 turni (29,09502%). In assenza di turni i conteggi sono zero e la quota dei primi dieci non si applica. Abbiamo verificato sia l’unicità di persone e sedi sia i due giorni senza nuovi turni dopo ogni invio.

**Limiti.** L’unità di confronto è la coppia di mondi. Giorni, luoghi e persone nella stessa partita possono dipendere gli uni dagli altri. Anche la composizione del gruppo degli sfollati può cambiare. Il seme comune non garantisce percorsi casuali allineati dopo scelte diverse. Gli esiti secondari non sostituiscono il criterio iniziale. Questo studio descrive una simulazione senza calibrazione storica o sociale e non dimostra efficacia in comunità reali.

## English

**When doctors and engineers can help a neighbouring district for one day, does the share of displaced person-days spent in districts with services below 45 fall?** The share fell in 18 pairs, stayed unchanged in one and rose in 13. The median difference was −0.083787 percentage points. The preset rule required 24 decreases and a median of −0.10 or less. **Neither condition was met.** The opposite criterion also failed.

### Why the share fell while the count rose

| Totals across 32 games | Origins | Shifts |
|---|---:|---:|
| Displaced person-days with services below 45 | 369,501 | 369,793 |
| All displaced person-days | 952,994 | 953,943 |
| Pooled share | 38.77265% | 38.76469% |
| Displaced person-days with services below 40 | 214,944 | 213,335 |
| Share below 40 | 22.55460% | 22.36350% |
| Other person-days below 45, including units | 762,375 | 763,062 |

Across games the numerator rose by 292 days and the denominator by 949. The denominator grew slightly faster in relative terms. The pooled share fell by 0.007962 points. Within individual pairs, **no count and share moved in different directions**. The only tie, seed 36002, applied to both measures. There were no ties limited to one measure.

The pooled share weights each world by displaced person-days. The mean paired difference of −0.032418 points gives each pair equal weight. The median uses the two central differences, approximately −0.085647 and −0.081926. The decision rule uses the median and the number of declines.

### Adverse cases and extremes

Two increases reached at least +1.00 points. Seed **36007** had the largest increase, +1.570759 points and 580 extra days below the threshold. Seed **36024** recorded +1.436001 points and 551 extra days. Seed **36008** had the largest fall, −3.454760 points and 888 fewer days below the threshold, while total displaced person-days increased by 493. The tables include all seeds.

### Protocol fixed on 29 December 2026

1. We checked the recorded hashes of the plan, model and configurations before opening the sample. For each of the 32 consecutive seeds from 36001 to 36032, run [Origins](../scenari/provenienza.cfg) then [Shifts](../scenari/turni.cfg). Only `shifts=1` differs. People, contacts, district conditions and random state initially match. Exclude development seeds 1994–2001. Issue no orders, substitute no seeds and leave tuning unchanged.
2. Start on day 1. Observe each daily close from day 2 through 91 inclusive. The 26 districts over 90 days provide 2,340 district-days per game. One displaced person present for three days counts for three person-days. Use the actual location at day’s end. Record separate counts of people displaced on days 90 and 91.
3. For each world divide displaced person-days in districts with services strictly below 45 by all displaced person-days and multiply by 100. A score of 45 is excluded from the numerator. The measure below 40 remains secondary for comparison with the Continuity panel.
4. Subtract the Origins share from the Shifts share in each pair. Determine signs by integer cross multiplication. Average the 16th and 17th sorted differences without rounding shares to calculate the median. The opposite criterion requires at least 24 increases and a median ≥ +0.10 points. One tenth of a point amounts to one day per thousand for equal denominators. A zero denominator would retain the game, leave its share missing and make the full-sample criterion unevaluable. All denominators here are positive.

### How much work moves

**I → Local work → Shifts** shows one person moving for one day. The origin loses one active health worker and the destination gains one. The health term is capped at four. If fewer than four active workers remain at the origin it loses one point of that term. If at most four are active after arrival the destination gains one point. Other factors also affect final services. See the [shift rules in Italian](SIMULAZIONE.md#turni-di-assistenza).

In 394 of 2,210 shifts (17.82805%) the origin lost one point of the term. All 2,210 arrivals added one. Summing distinct workers within each game gives 1,722 workers. There were 488 repeat shifts (22.08145%). The ten busiest workers in each game, ranked by descending shift count then ascending personal index, worked 643 shifts in total (29.09502%). If nobody works a shift the counts are zero and the top ten share does not apply. We checked that staff and locations were counted only once per day and that each shift was followed by two days without further shifts.

**Limits.** The matched pair of worlds is the unit of comparison. Days, places and people in a game can be interdependent. The displaced group can change in composition. A shared seed does not guarantee aligned random draws after choices diverge. Secondary outcomes do not replace the original rule. This study describes a simulation without historical or social calibration and cannot establish effectiveness in real communities.

## Misure complementari / Secondary outcomes

Le colonne delle differenze riportano scarti tra partite con lo stesso seme. Gli estremi includono il seme più basso in caso di parità. Le ultime tre colonne danno il numero di cali, pareggi e aumenti.

Differences compare games with the same seed. Extremes include the lowest seed in case of a tie. The final three columns count decreases, ties and increases.

| Misura / Measure | Provenienza / Origins | Turni / Shifts | Δ media / mean | Δ mediana / median | Min (seme / seed) | Max (seme / seed) | ↓ | = | ↑ |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| `giornate_centri` / District-days | 74880 | 74880 | +0.000000 | +0.000000 | +0.000000 (36001) | +0.000000 (36001) | 0 | 32 | 0 |
| `centri_sotto45` / District-days below 45 | 22826 | 22815 | -0.343750 | -1.000000 | -46.000000 (36008) | +27.000000 (36024) | 17 | 3 | 12 |
| `centri_sotto40` / District-days below 40 | 13267 | 13165 | -3.187500 | -3.000000 | -30.000000 (36008) | +18.000000 (36012) | 23 | 4 | 5 |
| `giornate_sfollati` / Displaced person-days | 952994 | 953943 | +29.656250 | +6.000000 | -242.000000 (36015) | +493.000000 (36008) | 6 | 9 | 17 |
| `sfollati_sotto45` / Displaced days below 45 | 369501 | 369793 | +9.125000 | -12.000000 | -888.000000 (36008) | +580.000000 (36007) | 18 | 1 | 13 |
| `sfollati_sotto40` / Displaced days below 40 | 214944 | 213335 | -50.281250 | -49.500000 | -675.000000 (36008) | +387.000000 (36024) | 24 | 0 | 8 |
| `altri_sotto45` / Other person-days below 45 | 762375 | 763062 | +21.468750 | +2.000000 | -2073.000000 (36008) | +1068.000000 (36024) | 14 | 0 | 18 |
| `turni` / Shifts | 0 | 2210 | +69.062500 | +68.000000 | +33.000000 (36031) | +129.000000 (36011) | 0 | 0 | 32 |
| `costo` / Origins losing a point | 0 | 394 | +12.312500 | +10.500000 | +2.000000 (36002) | +26.000000 (36009) | 0 | 0 | 32 |
| `beneficio` / Destinations gaining a point | 0 | 2210 | +69.062500 | +68.000000 | +33.000000 (36031) | +129.000000 (36011) | 0 | 0 | 32 |
| `lavoratori` / Distinct workers | 0 | 1722 | +53.812500 | +50.500000 | +28.000000 (36003) | +92.000000 (36011) | 0 | 0 | 32 |
| `ripetuti` / Repeat shifts | 0 | 488 | +15.250000 | +11.500000 | +0.000000 (36031) | +38.000000 (36001) | 0 | 1 | 31 |
| `primi10` / Shifts by top ten | 0 | 643 | +20.093750 | +20.000000 | +10.000000 (36031) | +35.000000 (36014) | 0 | 0 | 32 |
| `sfollati90` / Displaced on day 90 | 15753 | 15750 | -0.093750 | +0.000000 | -17.000000 (36024) | +16.000000 (36007) | 12 | 10 | 10 |
| `sfollati91` / Displaced on day 91 | 15730 | 15763 | +1.031250 | +0.000000 | -15.000000 (36001) | +19.000000 (36011) | 9 | 10 | 13 |

Il massimo individuale fra tutte le partite della variante è cinque turni, seme 36014. Il massimo per mondo varia da uno a cinque, ha media 2,53125 e mediana 2. Nel controllo vale sempre zero.

The highest individual count across Shifts games is five shifts, seed 36014. Per-world maxima range from one to five, with mean 2.53125 and median 2. The control maximum is always zero.

## 32 coppie / 32 pairs

Per ogni seme compaiono le giornate degli sfollati sotto 45 divise per tutte le giornate di sfollamento. Δ indica Turni meno Provenienza. Le ultime due colonne riportano gli sfollati nei singoli giorni 90 e 91 in ciascun mondo, in quest’ordine. Le tabelle condivise usano il punto decimale e interi senza separatore delle migliaia.

Each seed shows displaced person-days below 45 divided by all displaced person-days. Δ means Shifts minus Origins. The last two columns give counts of displaced people on days 90 and 91 in each world, in that order. Shared tables use decimal points and ungrouped integers.

| Seme / Seed | Provenienza / Origins | % | Turni / Shifts | % | Δ giorni / days | Δ pp | G90 / G91 Orig. | G90 / G91 Turni |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| 36001 | 13506 / 33945 | 39.78789 | 13672 / 34005 | 40.20585 | +166 | +0.417960 | 532 / 533 | 516 / 518 |
| 36002 | 6206 / 27317 | 22.71845 | 6206 / 27317 | 22.71845 | +0 | +0.000000 | 487 / 487 | 487 / 487 |
| 36003 | 6028 / 21567 | 27.95011 | 6042 / 21454 | 28.16258 | +14 | +0.212471 | 493 / 487 | 490 / 484 |
| 36004 | 12099 / 32299 | 37.45936 | 11928 / 32090 | 37.17046 | -171 | -0.288906 | 505 / 505 | 494 / 494 |
| 36005 | 8229 / 27503 | 29.92037 | 8157 / 27503 | 29.65858 | -72 | -0.261790 | 473 / 472 | 473 / 472 |
| 36006 | 9443 / 30357 | 31.10650 | 9417 / 30357 | 31.02085 | -26 | -0.085647 | 495 / 498 | 495 / 498 |
| 36007 | 15039 / 33427 | 44.99058 | 15619 / 33545 | 46.56134 | +580 | +1.570759 | 497 / 508 | 513 / 525 |
| 36008 | 12102 / 30815 | 39.27308 | 11214 / 31308 | 35.81832 | -888 | -3.454760 | 485 / 469 | 484 / 472 |
| 36009 | 15722 / 34072 | 46.14346 | 15673 / 34091 | 45.97401 | -49 | -0.169450 | 515 / 525 | 519 / 529 |
| 36010 | 13064 / 27941 | 46.75566 | 13129 / 27991 | 46.90436 | +65 | +0.148698 | 507 / 509 | 506 / 508 |
| 36011 | 14154 / 31420 | 45.04774 | 14135 / 31520 | 44.84454 | -19 | -0.203197 | 476 / 477 | 490 / 496 |
| 36012 | 10028 / 28313 | 35.41836 | 10368 / 28495 | 36.38533 | +340 | +0.966972 | 501 / 500 | 500 / 499 |
| 36013 | 16465 / 34664 | 47.49885 | 16460 / 34720 | 47.40783 | -5 | -0.091012 | 524 / 524 | 526 / 526 |
| 36014 | 16638 / 33112 | 50.24764 | 16703 / 33135 | 50.40893 | +65 | +0.161289 | 479 / 473 | 479 / 473 |
| 36015 | 5917 / 21021 | 28.14804 | 5801 / 20779 | 27.91761 | -116 | -0.230433 | 505 / 505 | 496 / 496 |
| 36016 | 15843 / 32232 | 49.15302 | 15864 / 32232 | 49.21817 | +21 | +0.065153 | 479 / 479 | 479 / 479 |
| 36017 | 11750 / 31166 | 37.70134 | 11689 / 31166 | 37.50562 | -61 | -0.195726 | 477 / 473 | 477 / 473 |
| 36018 | 10030 / 30879 | 32.48162 | 9970 / 30879 | 32.28732 | -60 | -0.194307 | 498 / 498 | 498 / 498 |
| 36019 | 13880 / 35160 | 39.47668 | 13827 / 35236 | 39.24112 | -53 | -0.235561 | 505 / 520 | 512 / 522 |
| 36020 | 10313 / 31352 | 32.89423 | 10512 / 31537 | 33.33228 | +199 | +0.438043 | 497 / 495 | 506 / 504 |
| 36021 | 5873 / 19288 | 30.44898 | 5794 / 19289 | 30.03785 | -79 | -0.411138 | 448 / 461 | 445 / 462 |
| 36022 | 15319 / 36782 | 41.64809 | 15639 / 36736 | 42.57132 | +320 | +0.923231 | 483 / 487 | 479 / 481 |
| 36023 | 17116 / 33889 | 50.50606 | 16977 / 33943 | 50.01620 | -139 | -0.489860 | 531 / 531 | 533 / 533 |
| 36024 | 17797 / 36482 | 48.78296 | 18348 / 36536 | 50.21896 | +551 | +1.436001 | 479 / 462 | 462 / 448 |
| 36025 | 8137 / 24143 | 33.70335 | 8175 / 24143 | 33.86075 | +38 | +0.157396 | 489 / 482 | 489 / 482 |
| 36026 | 5282 / 21204 | 24.91039 | 5280 / 21225 | 24.87633 | -2 | -0.034069 | 477 / 455 | 469 / 468 |
| 36027 | 10647 / 28424 | 37.45778 | 10662 / 28435 | 37.49604 | +15 | +0.038261 | 476 / 470 | 482 / 475 |
| 36028 | 12543 / 28074 | 44.67835 | 12520 / 28074 | 44.59642 | -23 | -0.081926 | 495 / 485 | 495 / 485 |
| 36029 | 11581 / 30347 | 38.16193 | 11407 / 30346 | 37.58980 | -174 | -0.572129 | 497 / 497 | 504 / 509 |
| 36030 | 8596 / 27114 | 31.70318 | 8496 / 27111 | 31.33783 | -100 | -0.365346 | 471 / 472 | 476 / 477 |
| 36031 | 9042 / 28353 | 31.89081 | 9075 / 28413 | 31.93961 | +33 | +0.048800 | 475 / 482 | 474 / 481 |
| 36032 | 11112 / 30332 | 36.63458 | 11034 / 30332 | 36.37742 | -78 | -0.257154 | 502 / 509 | 502 / 509 |

## Concentrazione / Concentration

Turni per partita. In Provenienza tutti i conteggi sono zero e la quota dei primi dieci non si applica. La colonna del massimo indica il numero di turni della persona più impegnata. I conteggi dei lavoratori distinti si riferiscono a un solo mondo.

Shifts per game. All counts in Origins are zero and the top ten share does not apply. The maximum is the highest number of shifts worked by one person. Distinct workers are counted within each world.

| Seme / Seed | Turni / Shifts | Costo / Cost | Beneficio / Gain | Persone / Workers | Ripetuti / Repeats | Max | Primi 10 / Top 10 | % |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| 36001 | 108 | 23 | 108 | 70 | 38 | 3 | 24 | 22.22222% |
| 36002 | 48 | 2 | 48 | 37 | 11 | 3 | 21 | 43.75000% |
| 36003 | 34 | 10 | 34 | 28 | 6 | 2 | 16 | 47.05882% |
| 36004 | 63 | 16 | 63 | 49 | 14 | 2 | 20 | 31.74603% |
| 36005 | 73 | 15 | 73 | 51 | 22 | 3 | 23 | 31.50685% |
| 36006 | 68 | 23 | 68 | 49 | 19 | 3 | 23 | 33.82353% |
| 36007 | 97 | 19 | 97 | 61 | 36 | 4 | 34 | 35.05155% |
| 36008 | 42 | 9 | 42 | 41 | 1 | 2 | 11 | 26.19048% |
| 36009 | 98 | 26 | 98 | 73 | 25 | 4 | 27 | 27.55102% |
| 36010 | 71 | 19 | 71 | 64 | 7 | 2 | 17 | 23.94366% |
| 36011 | 129 | 8 | 129 | 92 | 37 | 3 | 30 | 23.25581% |
| 36012 | 46 | 11 | 46 | 43 | 3 | 2 | 13 | 28.26087% |
| 36013 | 63 | 8 | 63 | 60 | 3 | 2 | 13 | 20.63492% |
| 36014 | 99 | 6 | 99 | 63 | 36 | 5 | 35 | 35.35354% |
| 36015 | 39 | 5 | 39 | 38 | 1 | 2 | 11 | 28.20513% |
| 36016 | 80 | 8 | 80 | 69 | 11 | 2 | 20 | 25.00000% |
| 36017 | 53 | 6 | 53 | 48 | 5 | 2 | 15 | 28.30189% |
| 36018 | 34 | 6 | 34 | 32 | 2 | 2 | 12 | 35.29412% |
| 36019 | 89 | 8 | 89 | 77 | 12 | 2 | 20 | 22.47191% |
| 36020 | 68 | 14 | 68 | 60 | 8 | 2 | 18 | 26.47059% |
| 36021 | 50 | 10 | 50 | 44 | 6 | 2 | 16 | 32.00000% |
| 36022 | 80 | 23 | 80 | 61 | 19 | 2 | 20 | 25.00000% |
| 36023 | 103 | 9 | 103 | 76 | 27 | 2 | 20 | 19.41748% |
| 36024 | 108 | 19 | 108 | 70 | 38 | 3 | 30 | 27.77778% |
| 36025 | 41 | 19 | 41 | 30 | 11 | 2 | 20 | 48.78049% |
| 36026 | 45 | 11 | 45 | 37 | 8 | 2 | 18 | 40.00000% |
| 36027 | 82 | 13 | 82 | 63 | 19 | 3 | 21 | 25.60976% |
| 36028 | 47 | 4 | 47 | 43 | 4 | 2 | 14 | 29.78723% |
| 36029 | 91 | 16 | 91 | 69 | 22 | 3 | 26 | 28.57143% |
| 36030 | 55 | 20 | 55 | 41 | 14 | 4 | 24 | 43.63636% |
| 36031 | 33 | 2 | 33 | 33 | 0 | 1 | 10 | 30.30303% |
| 36032 | 73 | 6 | 73 | 50 | 23 | 3 | 21 | 28.76712% |

## Replica / Replication

I programmi del [Game Designer](../tests/sim_assistenza.cpp) e del [QA](../tests/qa_assistenza.cpp) leggono indipendentemente lo stesso modello. Il primo usa i totali dei distretti e la scheda Lavoro locale. Il secondo osserva direttamente le persone. Dalla radice del progetto con un compilatore C++20 su Linux eseguire i comandi nella stessa sessione. Le due uscite coincidono byte per byte, 64 righe oltre all’intestazione.

The [designer’s program](../tests/sim_assistenza.cpp) and [QA program](../tests/qa_assistenza.cpp) independently measure the same model. The first uses district totals and Local work summaries. The second observes individuals directly. From the project root on Linux with C++20, run these commands in the same shell session. Outputs matched byte for byte, with 64 rows plus the header.

```sh
set -eu
out=$(mktemp -d)
echo "$out"
c++ -std=c++20 -O2 -Isim tests/sim_assistenza.cpp sim/sim.cpp sim/io.cpp -o "$out/design"
c++ -std=c++20 -O2 -Isim tests/qa_assistenza.cpp sim/sim.cpp sim/io.cpp -o "$out/qa"
"$out/design" "$out/a"
"$out/qa" "$out/b"
cmp "$out/a/assistenza.csv" "$out/b/assistenza.csv"
sha256sum "$out/a/assistenza.csv"
```

Per ogni seme compaiono prima Provenienza e poi Turni. Dividere la colonna 7 per la 6 e moltiplicare per 100. La verifica aggiuntiva ha confrontato 128 serie della partita nelle due lingue. La somma della colonna 6 del gioco dal giorno 2 al 91 corrisponde a `giornate_sfollati` nello studio. I valori ai giorni 90 e 91 corrispondono alle ultime due colonne.

Each seed lists Origins first and Shifts second. Divide column 7 by column 6 and multiply by 100. Further checks compared 128 game histories across both languages. The sum of game column 6 over days 2–91 matches `giornate_sfollati` in the study. Counts on days 90 and 91 match the final two columns.

```sh
game=./build/cintel
for s in $(seq 36001 36032)
do
    for v in provenienza turni
    do
        for lang in it en
        do
            "$game" --lang "$lang" --data "$out/profile" --scenario "scenari/$v.cfg" \
                --seed "$s" --days 90 --policy observe --csv "$out/$lang.csv" >/dev/null
            tail -n +2 "$out/$lang.csv" >"$out/$lang"
        done
        cmp "$out/it" "$out/en"
        awk -F, -v s="$s" -v v="$v" '$1>=2 && $1<=91 {sum+=$6}
            $1==90 {a=$6} $1==91 {b=$6} END {print s,v,sum,a,b}' "$out/it"
    done
done >"$out/worlds"
awk -F, 'NR>1 {print $1,$2,$6,$17,$18}' "$out/a/assistenza.csv" >"$out/expected"
cmp "$out/expected" "$out/worlds"
```

### Impronte / Hashes

Le prime due impronte identificano il protocollo e l’elenco degli input congelati prima della misura. Seguono i sei file pubblici e l’uscita comune.

The first two hashes identify the protocol and input manifest fixed before measurement. The remaining hashes cover six public inputs and the shared output.

```text
ff123912f5c5c2674a12bb293b7ecabc622405f89eb3fca39bc65a1f43f9038e  VALIDAZIONE.md
dfcf227b8074da2a3a9b0977caf9282706e30ecf4f5b2589fa540412e74af298  modello.sha256
f8d0b1aad01dd1b61a3e1658087a53202cfc2fdfa5c084ce481c3124c3c20f09  sim/sim.cpp
b90b4cfa0c86197a4cf105328e96cd2b5979ed266ca5d1bcd265fcaf032cfb8b  sim/sim.hpp
5fca0b63d4622cc0cc432f7c24a9611eb4cc9281052a1104c52b8ee281e0451f  sim/io.cpp
2ec5f4e511cfabfad2c4ca9059f929108c4be9e2457877514eb829ed2a3235d9  sim/luoghi.inc
763a995c3880a16a282329ef46bcbd0ad74ce654c74b3e80a97bebde2474940c  scenari/provenienza.cfg
2544f84a0c2c8575a2054724380a674d4415176c5ef7208d92afb01dd8a54a4a  scenari/turni.cfg
a9ec4f1011603bdf8320273b6eb3839c440d5fb7c11ffb98247518c86437516e  assistenza.csv
```
