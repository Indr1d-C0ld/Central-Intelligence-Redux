# Sao Madrigal · Presidi / Deployment

[Italiano](#italiano) · [English](#english)

## Italiano

**In tutti e 32 i mondi, con Presidi diminuiscono i giorni in cui un distretto resta sia senza polizia sia senza guarnigione.** Nei primi 30 giorni la quota aggregata scende dal 36,71% al 25,34%. I servizi seguono un andamento diverso. A 90 giorni le giornate sotto 40 diminuiscono in 15 mondi e aumentano in altri 15. In due il totale resta uguale.

### Due partite da provare

Scegli il seme 33013. La variante riduce di 310 le giornate di distretto senza i due ruoli su 90 giorni, ma aggiunge 2.558 giorni-persona di sfollamento. Con il seme 33014 le assenze diminuiscono di 217 e lo sfollamento di 1.299. Ogni giorno fuori casa per una persona contribuisce una volta. La misura distingue gli effetti di una partenza di un giorno da quelli di un'assenza prolungata.

Per provarlo, apri prima [Nuclei](../scenari/nuclei.cfg) e poi [Presidi](../scenari/presidi.cfg) a parità di seme. Dal giorno 1 usa **I → Continuità** senza impartire ordini. Somma **Entrambi assenti** nei 26 centri per la finestra a 30 giorni. Le istruzioni per la prova completa sono a fine pagina.

### Metodo e lettura

Abbiamo fissato le regole del confronto prima di esaminare i semi 33001–33032. I semi 1994–2001, usati per sviluppare il modello, sono esclusi. Le due partite di ogni coppia partono dalla stessa situazione. Cambia solo `coordination=1`. I 30 giorni dal 2 al 31 sono inclusi nei 90 dal 2 al 91. Ogni mondo fornisce rispettivamente 780 e 2.340 giornate di distretto, con lo stesso peso per ciascun centro.

**C** e **P** riportano i totali delle 32 partite per controllo e Presidi. **Δ** è la differenza per singolo seme, P meno C. Le ultime tre colonne contano le coppie con diminuzione, parità e aumento. Le quote in punti percentuali (pp) si calcolano sulle giornate di distretto della rispettiva finestra. Per la durata massima si calcola per ogni mondo la sequenza più lunga di servizi sotto 40 in un singolo distretto. C e P sommano tali massimi. Le righe di mobilità, concentrazione e sfollamento coprono 90 giorni.

| Indicatore | C | P | Media Δ | Mediana Δ | Min Δ | Max Δ | ↓ | = | ↑ |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| Assenze, 30 g | 9163 | 6325 | −88,688 | −91 | −134 | −45 | 32 | 0 | 0 |
| Sotto 40, 30 g | 1522 | 1527 | 0,156 | 0 | −2 | 5 | 3 | 25 | 4 |
| Entrambe, 30 g | 241 | 162 | −2,469 | −2 | −10 | 3 | 20 | 11 | 1 |
| Durata massima, 30 g | 331 | 334 | 0,094 | 0 | 0 | 2 | 0 | 30 | 2 |
| Assenze, 90 g | 30626 | 25330 | −165,5 | −164 | −310 | −83 | 32 | 0 | 0 |
| Sotto 40, 90 g | 14017 | 14246 | 7,156 | 0 | −43 | 102 | 15 | 2 | 15 |
| Entrambe, 90 g | 2583 | 2167 | −13 | −14 | −42 | 16 | 27 | 0 | 5 |
| Durata massima, 90 g | 1342 | 1362 | 0,625 | 0 | −2 | 11 | 1 | 26 | 5 |
| Sfollamento | 999918 | 999288 | −19,688 | −35,5 | −1299 | 2558 | 18 | 3 | 11 |
| Spostamenti polizia | 16322 | 18094 | 55,375 | 51 | −4 | 146 | 2 | 1 | 29 |
| Inversioni polizia | 1521 | 1319 | −6,313 | −7 | −25 | 14 | 27 | 0 | 5 |
| Spostamenti guarnigioni | 16383 | 17888 | 47,031 | 50 | −29 | 114 | 2 | 0 | 30 |
| Inversioni guarnigioni | 1513 | 1341 | −5,375 | −5,5 | −30 | 18 | 23 | 1 | 8 |
| Concentrazione polizia | 16 | 38 | 0,688 | 0 | −4 | 12 | 2 | 24 | 6 |
| Concentrazione guarnigioni | 4 | 2 | −0,063 | 0 | −1 | 0 | 2 | 30 | 0 |
| Concentrazione complessiva | 18 | 39 | 0,656 | 0 | −4 | 11 | 2 | 24 | 6 |
| Assenze, 30 g (pp) | — | — | −11,37 | −11,667 | −17,179 | −5,769 | 32 | 0 | 0 |
| Assenze, 90 g (pp) | — | — | −7,073 | −7,009 | −13,248 | −3,547 | 32 | 0 | 0 |

**Entrambe** conta giorni e luoghi in cui i servizi sono sotto 40 e i due ruoli sono assenti. Un’inversione è un ritorno immediato A → B → A con A diverso da B. La concentrazione conta i giorni in cui almeno 13 dei 26 membri di un ruolo sono nello stesso distretto. La riga complessiva conta una sola volta una giornata in cui accade a entrambi i ruoli.

La convenzione scelta richiedeva diminuzioni delle assenze a 30 giorni in almeno 24 coppie e mediana negativa per descrivere il calo come frequente. Entrambe le condizioni sono soddisfatte. I centri e i giorni di uno stesso mondo sono collegati. Le 32 coppie costituiscono le unità di confronto. Non abbiamo eseguito un test di significatività. La concentrazione complessiva sale da 18 a 39 giornate su 2.880, con aumenti in sei mondi. Presidi rimane facoltativo e disattivato all’avvio. Il confronto misura le regole del gioco e non permette previsioni sulle società reali.

## English

**With Deployment on, all 32 worlds had fewer district-days with neither police nor a garrison present.** The combined share fell from 36.71% to 25.34% over the first 30 days. Services followed a different pattern. At 90 days, district-days below 40 fell in 15 worlds and rose in 15. Two totals were unchanged.

### Two games to try

Start with seed 33013. Deployment removed 310 district-days with neither role present over 90 days, yet displaced residents spent an additional 2,558 person-days away from home. With seed 33014, absences fell by 217 district-days and displacement by 1,299 person-days. Each day a displaced resident spends away counts once, so a long absence carries more weight than a single day.

Run [Households](../scenari/nuclei.cfg) and then [Deployment](../scenari/presidi.cfg) with the same seed. On day 1, open **I → Continuity** without issuing orders. Add up **Both absent** across all 26 districts for the 30-day window. Full replication instructions follow below.

### Methods and results

We fixed the comparison rules before examining seeds 33001–33032. Development seeds 1994–2001 were excluded. Each pair starts in the same world, with only `coordination=1` differing. The 30-day window covers days 2–31 and is part of the 90-day window covering days 2–91. Each world contributes 780 and 2,340 district-days respectively, weighting every district equally.

**C** and **P** total 32 runs each for control and Deployment. **Δ** is P minus C for each seed. The last three columns count pairs with a decrease, no change or an increase. Percentage points (pp) use each window’s district-days as the denominator. The longest run is the longest sequence below 40 in any single district in the world. C and P sum those maxima. Movement, concentration and displacement cover 90 days.

| Measure | C | P | Mean Δ | Median Δ | Min Δ | Max Δ | ↓ | = | ↑ |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| Absences, 30 d | 9163 | 6325 | −88.688 | −91 | −134 | −45 | 32 | 0 | 0 |
| Below 40, 30 d | 1522 | 1527 | 0.156 | 0 | −2 | 5 | 3 | 25 | 4 |
| Both, 30 d | 241 | 162 | −2.469 | −2 | −10 | 3 | 20 | 11 | 1 |
| Longest run, 30 d | 331 | 334 | 0.094 | 0 | 0 | 2 | 0 | 30 | 2 |
| Absences, 90 d | 30626 | 25330 | −165.5 | −164 | −310 | −83 | 32 | 0 | 0 |
| Below 40, 90 d | 14017 | 14246 | 7.156 | 0 | −43 | 102 | 15 | 2 | 15 |
| Both, 90 d | 2583 | 2167 | −13 | −14 | −42 | 16 | 27 | 0 | 5 |
| Longest run, 90 d | 1342 | 1362 | 0.625 | 0 | −2 | 11 | 1 | 26 | 5 |
| Displacement | 999918 | 999288 | −19.688 | −35.5 | −1299 | 2558 | 18 | 3 | 11 |
| Police moves | 16322 | 18094 | 55.375 | 51 | −4 | 146 | 2 | 1 | 29 |
| Police reversals | 1521 | 1319 | −6.313 | −7 | −25 | 14 | 27 | 0 | 5 |
| Garrison moves | 16383 | 17888 | 47.031 | 50 | −29 | 114 | 2 | 0 | 30 |
| Garrison reversals | 1513 | 1341 | −5.375 | −5.5 | −30 | 18 | 23 | 1 | 8 |
| Police concentration | 16 | 38 | 0.688 | 0 | −4 | 12 | 2 | 24 | 6 |
| Garrison concentration | 4 | 2 | −0.063 | 0 | −1 | 0 | 2 | 30 | 0 |
| Overall concentration | 18 | 39 | 0.656 | 0 | −4 | 11 | 2 | 24 | 6 |
| Absences, 30 d (pp) | — | — | −11.37 | −11.667 | −17.179 | −5.769 | 32 | 0 | 0 |
| Absences, 90 d (pp) | — | — | −7.073 | −7.009 | −13.248 | −3.547 | 32 | 0 | 0 |

**Both** counts days when services were below 40 and both roles were absent in the same district. A reversal is an immediate return A → B → A with A different from B. Concentration counts days when at least 13 of the 26 members of one role were in the same district. Overall concentration counts each day once even when both roles reached this threshold.

Our descriptive rule required fewer absences over 30 days in at least 24 pairs and a negative median difference to call the reduction frequent. Both conditions were met. Districts and days in a world interact, so the 32 pairs are the units of comparison. We did not perform a significance test. Overall concentration rose from 18 to 39 days out of 2,880, with increases in six worlds. Deployment remains optional and off by default. These findings describe the game and do not predict outcomes in real societies.

## Riproduzione / Replication

Dalla radice dei sorgenti, con un compilatore C++20, esegui le due misure indipendenti in cartelle nuove. Confronta i due CSV di ciascuna prova. Le righe di `mondi.csv` corrispondono alle 64 partite. `centri.csv` contiene una riga per ciascun distretto di ogni partita. I due programmi usano lo stesso modello.

From the source root, use a C++20 compiler and two new output directories. Run the independent measurements and compare both CSV files. Each row of `mondi.csv` represents one of 64 games. Each row of `centri.csv` represents a single district in one game. Both programs use the same simulation model.

```sh
c++ -std=c++20 -O2 -Isim tests/sim_presidi.cpp sim/sim.cpp sim/io.cpp -o sim_presidi
c++ -std=c++20 -O2 -Isim tests/qa_campione.cpp sim/sim.cpp sim/io.cpp -o qa_campione
./sim_presidi prova-a
./qa_campione prova-b
cmp prova-a/mondi.csv prova-b/mondi.csv
cmp prova-a/centri.csv prova-b/centri.csv
```

[Modello di simulazione / Simulation model](SIMULAZIONE.md) · [Misura / Measurement](../tests/sim_presidi.cpp) · [Replica / Replication](../tests/qa_campione.cpp)
