# Central Intelligence Redux

[Italiano](#italiano) · [English](#english)

## Italiano

### v0.3.0 · 29 dicembre 2026

[Scarica il gioco](https://github.com/Indr1d-C0ld/Central-Intelligence-Redux/releases/tag/v0.3.0) per Windows, Debian 13 o Linux generico x86-64. Le [guide](manuali/edizione/Sao-Madrigal-IT.pdf) illustrano la nuova prova alle pagine 17–20.

- **Percorsi.** Nel laboratorio con Legami personali, apri Persone, scegli un civile e premi Percorsi. Per ciascuno degli ultimi quattro sfollamenti puoi vedere partenza, rifugio, eventuale rientro e durata. Il giorno del rientro è escluso dal conteggio.
- **Nuclei.** Nel laboratorio con Legami personali puoi raggruppare i civili che abitano nello stesso distretto. [Osserva](scenari/nuclei-controllo.cfg) registra l’effetto ipotetico dei conviventi. [Influenza](scenari/nuclei.cfg) lo applica alla probabilità di rientro soltanto quando il rientro è già possibile. I gruppi sono sintetici.
- **Ieri e oggi.** In Persone, scegli un civile e apri [Nucleo](docs/NUCLEO-IT.png). Confronta la posizione di ciascun convivente nelle due giornate e leggi come la situazione di ieri ha contribuito al segnale di rientro. Il laboratorio mostra anche i dati che il civile non conosce.
- **Separazioni.** Nel confronto delle politiche puoi seguire i nuclei che si dividono e si ricongiungono a casa o in un rifugio. I tragitti di lavoro lasciano invariato il conteggio. Il comando `--separations` esporta i risultati per seme e politica in un CSV separato.
- **Compatibilità.** Le partite con nuclei si salvano in SAO_6. I legami senza nuclei usano SAO_5. Per riaprire una partita con v0.2.0 conserva anche il vecchio archivio in una posizione distinta. Da SAO_4 si può ricostruire la data di inizio dello sfollamento in corso. Il luogo di partenza e gli episodi già conclusi restano ignoti. Campagna e laboratorio classico continuano a usare SAO_3.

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

### v0.3.0 · 29 December 2026

[Download the game](https://github.com/Indr1d-C0ld/Central-Intelligence-Redux/releases/tag/v0.3.0) for Windows, Debian 13 or generic Linux x86-64. The [player’s guide](manuali/edizione/Sao-Madrigal-EN.pdf) walks through the new experiment on pages 17–20.

- **Journeys.** In a sandbox with personal ties, open People, choose a civilian and select Journeys. The last four episodes of displacement show departure, shelter, return if applicable and days away. The day of return is excluded.
- **Households.** In a sandbox with personal ties, group civilians who live in the same district. [Observe](scenari/nuclei-controllo.cfg) records the potential effect of other household members. [Influence](scenari/nuclei.cfg) applies it to the probability of going home only when return is already possible. Households are synthetic.
- **Yesterday and today.** Under People, choose a civilian and open [Household](docs/NUCLEO-EN.png). Compare each member’s location over two days and see how yesterday’s situation contributed to the signal to return home. The lab also shows information unavailable to the civilian.
- **Separations.** The policy comparison tracks households that split up and reunite at home or in a shared shelter. Commuting leaves these counts unchanged. Use `--separations` to export results by seed and policy to a separate CSV file.
- **Compatibility.** Games with households use SAO_6. Personal ties without households use SAO_5. Keep the previous save in a separate slot to reopen it in v0.2.0. When importing SAO_4 the game can recover the start date of an ongoing displacement. The departure district and earlier completed episodes remain unknown. The campaign and classic sandbox still use SAO_3.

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
