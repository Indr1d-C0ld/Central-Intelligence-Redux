"""CI-09C. Ricalcola gli indicatori di --compare da processi CLI con --policy e --csv."""
from pathlib import Path
import csv
import subprocess
from statistics import mean

prove = Path("qa/prove/ci09c")
prove.mkdir(parents=True, exist_ok=True)
esiti = Path("qa/esiti")
colonne = {
    "it": ["seme", "politica", "giorno", "consenso", "tensione", "servizi", "voci", "sfollati",
           "legittimita", "bilancio", "patti", "transizioni", "consenso_sedi", "commercio",
           "fiducia", "civile", "picco_sfollati", "giorno_picco", "giorni_persona", "giorni_osservati"],
    "en": ["seed", "policy", "day", "support", "tension", "services", "rumours", "displaced",
           "legitimacy", "budget", "pacts", "transitions", "site_support", "trade", "trust",
           "civilian", "displaced_peak", "peak_day", "person_days", "observed_days"],
}
politiche = {"it": ("osservazione", "soccorsi", "opposizione", "pressione"),
             "en": ("observation", "relief", "opposition", "pressure")}
opzioni = ("observe", "relief", "opposition", "pressure")


def esporta(lingua, seme, giorni, scenario, file, *opzione):
    subprocess.run(["qa/rilascio/cintel", "--data", str(prove / lingua), "--lang", lingua,
                    "--scenario", f"scenari/{scenario}.cfg", "--seed", str(seme), "--days", str(giorni),
                    "--csv", str(file), *opzione], stdout=subprocess.DEVNULL, check=True)
    with file.open(newline="") as stream:
        return list(csv.reader(stream))


def controlla(seme, giorni, scenario, quanti):
    coppie, parita = [], 0
    for lingua in ("it", "en"):
        righe = esporta(lingua, seme, giorni, scenario, prove/f"{lingua}-confronto.csv", "--compare", str(quanti))
        assert righe[0] == colonne[lingua] and len(righe) == quanti*4+1, righe[0]
        valori = []
        for i, riga in enumerate(righe[1:]):
            seed, p = seme+i//4, i%4
            assert len(riga) == 20 and riga[:2] == [str(seed), politiche[lingua][p]], riga
            tabella = esporta(lingua, seed, giorni, scenario, prove/f"{lingua}-serie.csv", "--policy", opzioni[p])
            assert tabella[0] == colonne[lingua][2:16] and all(len(r) == 14 for r in tabella)
            assert tabella[-1] == riga[2:16] and len(tabella) == giorni+2
            # Intestazione e giorno 1 esclusi. La funzione max restituisce la prima occorrenza.
            campione = [(int(r[0]), int(r[5])) for r in tabella[2:]]
            assert [g for g, _ in campione] == list(range(2, giorni+2))
            data, massimo = max(campione, key=lambda x: x[1], default=(0, 0))
            atteso = (massimo, data if massimo else 0, sum(n for _, n in campione), len(campione))
            ottenuto = tuple(map(int, riga[16:]))
            assert atteso == ottenuto, (lingua, seed, opzioni[p], giorni, atteso, ottenuto)
            if massimo > 0 and sum(n == massimo for _, n in campione) > 1:
                parita += 1
            valori.append(riga[2:])
        coppie.append(valori)
        if lingua == "it" and giorni == 90:
            with (esiti/"impatto-1994.csv").open("w", newline="") as f:
                csv.writer(f, lineterminator="\n").writerows(righe)
            for r in righe[1:]:
                print(f"{r[1]} | finale {r[7]} | picco {r[16]} | primo giorno {r[17]} | giorni-persona {r[18]} | osservati {r[19]}")
        if lingua == "it" and giorni == 119:
            for i, nome in enumerate(politiche["it"]):
                picco, somma = (mean(int(r[j]) for r in righe[i+1::4]) for j in (16,18))
                print(f"{nome} | picco medio {picco:.2f} | giorni-persona medi {somma:.2f}")
    assert coppie[0] == coppie[1]
    if giorni == 119:
        assert parita > 0, "Serve un caso di parità al picco"
    print(f"{scenario} | seme iniziale {seme} | {giorni} giorni | {quanti*8} serie IT/EN corrette | {parita} con picco ripetuto")


controlla(1994, 90, "crisi", 1)
controlla(1994, 0, "crisi", 1)
controlla(1994, 7, "controllo", 1)
controlla(8081, 119, "crisi", 12)
