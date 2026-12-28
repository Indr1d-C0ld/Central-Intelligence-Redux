"""CI-10C. Contrasto con la distribuzione precedente e fra varianti CLI."""
import csv
import hashlib
from pathlib import Path
import subprocess

dati = Path("qa/prove/ci10c")
dati.mkdir(parents=True, exist_ok=True)
esiti = Path("qa/esiti")
# Impronte della build del ciclo 1, crisi.cfg, 90 avanzamenti, semi da 1994 a 2001.
attesi = {
    "it": ("c1f01c86323a7fbd5d4cc4a69d5bf7e481b06dfd496076e7cc55a54224158c3d",
           "7b4b4228f50d7425ab327572590a73ecde680ce487bdde3c11d7050dec1759bb"),
    "en": ("f9ffe70e977d5a7ae9efbd414d7d464d68f247fa053af3ced04e6c726a5e700d",
           "4c3556b98fddf0e6f88ac864cf3f98fd2e8b6afacfa7f6ea5893f253b2cd678c"),
}


def programma(lingua, file, *opzioni, valido=True):
    p = subprocess.run(["qa/rilascio/cintel", "--lang", lingua, "--data", str(dati/lingua),
                        "--scenario", str(file), *map(str, opzioni)], capture_output=True, text=True)
    if valido:
        assert p.returncode == 0, (lingua, file, p.stderr)
    else:
        assert p.returncode > 0 and p.stderr.strip(), (lingua, file, p.stderr)


def righe(path):
    with path.open(newline="") as stream:
        return list(csv.reader(stream))[1:]


controllo, variante = map(Path, ("scenari/crisi.cfg", "scenari/legami.cfg"))
spento = dati/"spento.cfg"
spento.write_text(controllo.read_text()+"\ncontacts=0\n")
chiavi = lambda f: sorted(x.strip() for x in f.read_text().splitlines() if x.strip() and not x.strip().startswith("#"))
assert chiavi(variante) == sorted(chiavi(controllo)+["contacts=1"])
serie = {}
for lingua in ("it", "en"):
    for file in (controllo, spento, variante):
        tabella = dati / f"{lingua}-{file.stem}-otto.csv"
        storico = dati / f"{lingua}-{file.stem}-storico.csv"
        programma(lingua, file, "--seed", 1994, "--days", 90, "--compare", 8, "--csv", tabella)
        programma(lingua, file, "--seed", 1994, "--days", 90, "--csv", storico)
        numeri = righe(tabella)
        giorni = righe(storico)
        assert len(numeri) == 32 and all(len(r) == 20 for r in numeri)
        assert len(giorni) == 91 and all(len(r) == 14 for r in giorni)
        assert giorni[-1] == numeri[0][2:16]
        serie[lingua,file] = [r[2:] for r in numeri], giorni
        if file != variante:
            assert tuple(hashlib.sha256(f.read_bytes()).hexdigest() for f in (tabella, storico)) == attesi[lingua]
        else:
            assert serie[lingua,file][1][0] == serie[lingua,controllo][1][0]
    for n, errore in enumerate(("contacts=1", "sandbox=0\ncontacts=1", "sandbox=1\ncontacts=2",
                               "sandbox=1\ncontacts=1\ncontacts=0", "sandbox=1\ncontacts=-1")):
        path = dati / f"errore-{n}.cfg"
        path.write_text(errore+"\n")
        programma(lingua, path, "--sandbox", "--days", 1, valido=False)
    # La quindicesima schermata deve essere prodotta dalla sessione corrente.
    (dati/lingua/"galleria"/"15-legami.bmp").unlink(missing_ok=True)
    programma(lingua, variante, "--gallery", dati/lingua/"galleria")
    tavole = list((dati/lingua/"galleria").glob("*.bmp"))
    legami = dati/lingua/"galleria"/"15-legami.bmp"
    assert len(tavole) == 15 and legami in tavole and legami.read_bytes()[:2]==b"BM"
    # Confronto con la visita indipendente via Tab e mouse, se disponibile.
    riferimento = Path("qa/prove/ci11d") / f"fabio-{lingua}.bmp"
    if riferimento.is_file():
        assert legami.read_bytes() == riferimento.read_bytes(), ("Scheda Fabio Cruz", lingua)
for file in (variante, controllo, spento):
    assert serie["it",file] == serie["en",file]
# Incrocio con la misura sui singoli abitanti, ottenuta dal programma C++ indipendente.
differenze = []
righe_c = righe(esiti/"reti.csv")
assert len(righe_c)==16
for i in range(8):
    for k,file in enumerate((controllo,variante)):
        riga = righe_c[2*i+k]
        confronto = serie["it",file][0][i*4]
        assert int(riga[0])==1994+i and int(riga[1])==k
        assert riga[2:6] == confronto[14:17]+[confronto[5]]
    differenze.append(int(righe_c[2*i+1][4])-int(righe_c[2*i][4]))
print("Reti | 2 lingue, 8 semi, 4 politiche | controlli precedenti immutati, CSV giornalieri e aggregati coerenti.")
print("Riscontri indipendenti sui singoli abitanti confermati per tutte le 16 serie in osservazione.")
print("Scenari CLI | 10 combinazioni errate respinte | gallerie della variante IT ed EN complete.")
print("Giorni-persona con legami meno controllo per i semi 1994–2001", differenze)
