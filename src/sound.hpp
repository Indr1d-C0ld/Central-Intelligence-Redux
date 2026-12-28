#pragma once

// Interfaccia sincrona per il solo thread della UI. Il backend SDL riproduce
// in autonomia. Tutte le operazioni sono lecite anche in assenza di audio.
void soundInit();
void soundPlay(int effect); // 0 carta, 1 ordine, 2 conferma, 3 errore, 4 telex, 5 allerta, 6 salvataggio
void soundToggle();
bool soundEnabled();
void soundClose();
