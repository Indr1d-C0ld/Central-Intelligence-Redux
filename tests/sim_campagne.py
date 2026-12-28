"""Riepilogo delle 384 campagne descritte in docs/DESIGN.md. Solo libreria standard."""
import csv
import sys
from statistics import mean, median

if len(sys.argv) != 2:
    raise SystemExit("Uso: python3 tests/sim_campagne.py campagne.csv")

# Le chiavi identificano le campagne anche se il CSV viene riordinato.
semi = range(26001, 26065)
classi = range(1, 4)
condotte = ["osservazione", "opposizione"]
campagne = {}
with open(sys.argv[1], encoding="utf-8", newline="") as file:
    for row in csv.DictReader(file):
        key = (int(row["seme"]), int(row["classe"]), row.pop("condotta"))
        if key in campagne:
            raise ValueError(f"Doppione {key}")
        campagne[key] = {k: int(v) for k, v in row.items()}
if set(campagne) != {(s, c, p) for s in semi for c in classi for p in condotte}:
    raise ValueError("Griglia incompleta o inattesa")

def valori(gruppo, nome):
    return [r[nome] for r in gruppo]

def confronta(a, b):
    # Ciascun elemento occupa la posizione determinata dal seme.
    delta = [x-y for x, y in zip(a, b, strict=True)]
    return (f"{mean(delta):+.3f} ({sum(x<0 for x in delta)}/"
            f"{delta.count(0)}/{sum(x>0 for x in delta)})")

misure = ["consenso", "servizi", "tensione", "sfollati", "giorni_persona"]
for c in classi:
    print(f"Classe {c}")
    gruppi = [[campagne[s, c, p] for s in semi] for p in condotte]
    for p, gruppo in zip(condotte, gruppi):
        # Il giorno mediano riguarda i successi. La durata media include le scadenze.
        giorni = [r["giorno_esito"] for r in gruppo if r["vittoria"]]
        giorni.sort()
        giornata = f"{min(giorni)}/{median(giorni)}/{max(giorni)}" if giorni else "n.d."
        scadute = [r for r in gruppo if not r["vittoria"]]
        print(f"  {p}, N={len(gruppo)}, vittorie={len(giorni)}, scadenze={len(scadute)},"
              f" vittorie al termine={giorni.count(120)}, giorno vittoria min/mediana/max={giornata},"
              f" passi medi fino all'esito={mean(valori(gruppo,'passi_esito')):.3f}.")
        print(f"  Governo civile G120={sum(valori(gruppo,'civile'))},"
              f" vittorie con giunta G120={sum(r['vittoria'] and not r['civile'] for r in gruppo)},"
              f" scadenze con almeno un governo civile={sum(r['primo_governo_civile']>0 for r in scadute)}.")
        print("  Medie " + ", ".join(f"{m}={mean(valori(gruppo,m)):.3f}" for m in misure))
    print("  Differenza media opposizione meno osservazione (negative/pari/positive)")
    for m in ["vittoria", *misure]:
        print("  ", m, confronta(valori(gruppi[1], m), valori(gruppi[0], m)))
print("Differenze di vittoria per classe, in ordine di facilità crescente (negative/pari/positive)")
for p in condotte:
    for c in (1, 2):
        esiti = [[campagne[s, i, p]["vittoria"] for s in semi] for i in [c+1, c]]
        print(f"  {p}, {c+1} meno {c}, {confronta(*esiti)}")
        print("  Semi con vittoria solo nella classe più difficile fra le due",
              [s for s, a, b in zip(semi, *esiti) if a < b])
