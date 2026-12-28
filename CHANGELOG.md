# Central Intelligence Redux

[Italiano](#italiano) · [English](#english)

## Italiano

### v0.2.0 · 29 dicembre 2026

La campagna di Sao Madrigal e il laboratorio condividono una simulazione a giorni. Il profilo classico resta quello iniziale. Puoi attivare i legami personali nel laboratorio.

- **Carta.** Premi **M** per scegliere Consenso, Tensione o Servizi. Il triangolo rivolto in basso, il quadrato e il triangolo verso l’alto indicano valori bassi, medi e alti. La legenda riporta gli intervalli del livello attivo.
- **Legami personali.** Ogni abitante e unità ha un vicino e un collega. La fiducia cambia nel tempo. I rapporti possono arrivare in ritardo o mancare, contenere un errore o influenzare il rientro di uno sfollato. Confronta [la crisi classica](scenari/crisi.cfg) e [quella con legami](scenari/legami.cfg) a parità di seme.
- **Persone.** Apri la scheda Legami per vedere chi ha informato una persona, quale stima le è arrivata e quando. Puoi seguire la fonte in un altro distretto e tornare al profilo di partenza.
- **Sfollamento.** Il confronto su 7, 30 o 90 giorni distingue gli sfollati presenti alla fine del periodo dal picco simultaneo e dal totale dei giorni-persona. Il giorno iniziale è escluso.
- **Archivi.** Campagna e laboratorio classico continuano a salvare in SAO_3. Le partite con legami usano SAO_4 e richiedono una versione che riconosca questo formato. Il gioco legge anche SAO_2.
- **Dati.** Il CSV di confronto aggiunge quattro colonne dopo le sedici esistenti. La cronologia giornaliera conserva le quattordici colonne originali. Il saldo giornaliero include anche gli ordini confermati in pausa.
- **Compilazione.** La versione pubblica usa SDL3 di sistema. Durante la compilazione Pillow ricava i glifi da DejaVu Sans Bold. Le partite restano offline.
- **Verifiche.** La prova [Fabio Cruz](tests/sim_legami.cpp) segue una decisione di rientro nella stessa situazione descritta nella [guida italiana](manuali/edizione/Sao-Madrigal-IT.pdf). Il [protocollo del modello](docs/SIMULAZIONE.md) descrive i limiti degli esperimenti.

## English

### v0.2.0 · 29 December 2026

The Sao Madrigal campaign and the sandbox share a simulation that advances one day at a time. Classic mode remains the default. Personal ties are optional and available in the sandbox only.

- **Map.** Press **M** to select Support, Tension or Services. A downward triangle, a square and an upward triangle mark low, medium and high values. The legend shows the ranges for the active layer.
- **Personal ties.** Each resident and unit has a neighbour and a co-worker. Trust shifts over time. Reports can arrive late, fail to arrive, contain errors or affect a displaced person's decision to return home. Compare [the classic crisis](scenari/crisi.cfg) and [the same crisis with ties](scenari/legami.cfg) using the same seed.
- **People.** Open Ties to see who sent a report, the estimate that reached the recipient and when it arrived. Follow a source in another district and return to the original profile.
- **Displacement.** Compare 7, 30 or 90 days. The final count, peak number displaced at once and total person-days measure different effects. Calculations exclude the starting day.
- **Saves.** The campaign and classic sandbox still write SAO_3. Games with ties use SAO_4 and require a build that supports that format. The game also reads SAO_2.
- **Data.** The comparison export appends four columns after the original sixteen. Daily history retains its fourteen columns. The daily balance includes orders confirmed while paused.
- **Build.** The public source tree uses system SDL3. Pillow generates the bitmap glyphs from DejaVu Sans Bold at build time. The game runs offline.
- **Tests.** The [Fabio Cruz test](tests/sim_legami.cpp) follows the same decision to return home as the [English guide](manuali/edizione/Sao-Madrigal-EN.pdf). The [model reference in Italian](docs/SIMULAZIONE.md) explains the limits of these experiments.
