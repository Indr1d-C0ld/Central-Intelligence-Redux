# CI-08 · Segnali della sala operativa

Sette effetti originali richiamano una console dei primi anni Novanta. Un tocco breve accompagna la carta. Una leva che scatta identifica la partenza di un ordine. Il telex segnala un dispaccio, mentre il doppio impulso del ricevitore dà la precedenza agli avvisi urgenti. Ogni evento ha anche un riscontro visivo. L'edizione usa solo effetti, senza musica né materiale sonoro del CD.

## Ascolto e preferenze

Premere **S** oppure usare **Archivio → Audio**. La preferenza resta in `audio.txt` nella cartella dati della partita. L'interfaccia inglese offre lo stesso comando in **Files → Sound**.

La variabile di ambiente `CINTEL_VOLUME` accetta un intero da 0 a 100. Il valore predefinito è 70 e si applica anche a un parametro errato. Il valore 0 esclude completamente il dispositivo per l'intera esecuzione. Per riabilitarlo riavviare con un valore positivo. Se l'apertura del dispositivo fallisce il gioco resta silenzioso e si può continuare a giocare.

```bash
CINTEL_VOLUME=35 ./build/cintel
CINTEL_VOLUME=0 ./build/cintel
```

## Inventario e misure

Un solo canale PCM mono, 22.050 campioni al secondo, campioni interi a 8 bit senza segno. Il silenzio corrisponde a 128. L'intervallo indica il tempo minimo fra due ripetizioni dello stesso suono. Gli estremi e il livello efficace sono misurati sui campioni originali a volume 100, prima della conversione per il dispositivo. Il riferimento RMS è l'ampiezza digitale 127.

| ID | Evento | Durata | Intervallo | Campioni | Min–max | RMS, dBFS |
|---:|---|---:|---:|---:|---:|---:|
| 0 | Scelta sulla carta | 39 ms | 65 ms | 860 | 92–160 | −26,8 |
| 1 | Ordine inviato | 139 ms | 160 ms | 3.065 | 70–177 | −22,4 |
| 2 | Conferma | 79 ms | 110 ms | 1.742 | 81–171 | −21,9 |
| 3 | Ordine o operazione rifiutata | 141 ms | 210 ms | 3.109 | 77–170 | −20,8 |
| 4 | Telex | 190 ms | 850 ms | 4.190 | 86–171 | −24,7 |
| 5 | Allerta | 232 ms | 1.200 ms | 5.116 | 68–194 | −17,5 |
| 6 | Accesso al disco | 177 ms | 240 ms | 3.903 | 74–184 | −20,4 |

## Costruzione dei timbri

La sintesi avviene una sola volta all'apertura. Ogni transitorio combina una sinusoide a frequenza lineare variabile, un parziale a 2,37 volte la frequenza e rumore filtrato con coefficiente 0,43. Il rumore ha un generatore indipendente per effetto e non consuma il seme della simulazione. Un attacco di 13 campioni, il decadimento esponenziale e un rilascio lineare di 67 campioni portano gli estremi al silenzio. Il livello di ogni effetto viene normalizzato separatamente, poi SDL applica il guadagno utente.

| Segnale | Sequenza |
|---|---|
| Carta | Contatto da 2.010 a 860 Hz e coda da 525 a 360 Hz dopo 8 ms |
| Ordine | Leva da 630 a 290 Hz, fruscio radio dopo 12 ms e scatto da 1.580 a 690 Hz dopo 88 ms |
| Conferma | Impulso da 1.080 a 1.520 Hz a decadimento rapido |
| Rifiuto | Due risonanze discendenti da 248 e 262 Hz fino a 112 e 123 Hz |
| Telex | Cinque coppie di battuta e rimbalzo a 0, 37, 63, 112 e 151 ms |
| Allerta | Due impulsi da 99 ms, separati da 34 ms di pausa. Oscillatori da 790 a 1.040 Hz e da 1.550 a 1.780 Hz |
| Disco | Rotazione da 124 a 96 Hz e sette passi della testina a 0, 16, 33, 51, 73, 98 e 130 ms. Arresto a 140 ms |

## Integrazione e collaudo

Il modulo [sound.cpp](../src/sound.cpp) e la sua [interfaccia](../src/sound.hpp) dipendono solo da C++20 e SDL3. CMake rileva il sorgente durante la configurazione e abilita `CINTEL_AUDIO`. Il programma chiama `soundInit()` una volta aperta la finestra, `soundPlay(id)` per gli eventi, `soundEnabled()` e `soundToggle()` per i comandi e `soundClose()` prima della chiusura di SDL. La riproduzione è asincrona. L'allerta prevale sui comandi, che prevalgono su telex e selezione. Un effetto di priorità uguale o superiore sostituisce i campioni ancora in coda. La disattivazione la svuota.

Verificati con il driver fittizio di SDL i livelli 1 e 100, il ripristino a 70 per un valore errato, gli estremi delle sette forme d'onda, la durata, il blocco delle ripetizioni, la priorità dell'allerta, il silenziamento e due cicli di apertura e chiusura. Verificato anche il funzionamento senza audio con livello 0 e con driver inesistente. La build integrata ha superato le prove di interfaccia in italiano e inglese. La prova automatica misura i campioni e la coda del dispositivo, senza valutare la resa acustica su altoparlanti fisici.

```bash
SDL_AUDIO_DRIVER=dummy CINTEL_VOLUME=70 ./build/cintel --self-test --lang it
SDL_AUDIO_DRIVER=nessuno CINTEL_VOLUME=100 ./build/cintel --self-test --lang en
CINTEL_VOLUME=0 ./build/cintel --self-test --lang it
```
