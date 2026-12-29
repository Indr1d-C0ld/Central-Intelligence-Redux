"""CI-10C. Contrasto con la distribuzione precedente e fra varianti CLI."""
import csv
import hashlib
import struct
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
    # La campagna espone soltanto le stime accessibili da Stato locale.
    campagna = dati / lingua / "campagna"
    classico = dati / lingua / "classico"
    for destinazione, scenario in ((campagna, Path("scenari/sao.cfg")), (classico, controllo)):
        (destinazione / "36-fonti.bmp").unlink(missing_ok=True)
        programma(lingua, scenario, "--gallery", destinazione)
    immagini = {f.name for f in classico.glob("*.bmp")}
    assert len(immagini) == 14 and "36-fonti.bmp" not in immagini
    assert {f.name for f in campagna.glob("*.bmp")} == immagini | {"36-fonti.bmp"}
    fonti = (campagna / "36-fonti.bmp").read_bytes()
    assert struct.unpack_from("<iiHHI", fonti, 18) == (960,540,1,8,0)
    assert fonti != (campagna / "14-stato.bmp").read_bytes()
    # La variante conserva data e stime nel formato SAO_14. Il confronto
    # non usa i dati di una precedente esecuzione della galleria.
    bollettino = dati / lingua / "bollettino"
    scenario = Path("scenari/bollettino.cfg")
    assert chiavi(scenario) == sorted(chiavi(controllo) + ["bulletin=1"])
    (bollettino / "37-bollettino.bmp").unlink(missing_ok=True)
    slots = [dati / lingua / "test-ui" / f"partita{i}.sav" for i in (1, 2)]
    for slot in slots:
        slot.unlink(missing_ok=True)
    programma(lingua, scenario, "--gallery", bollettino)
    assert {f.name for f in bollettino.glob("*.bmp")} == immagini | {"37-bollettino.bmp"}
    figura = (bollettino / "37-bollettino.bmp").read_bytes()
    assert struct.unpack_from("<iiHHI", figura, 18) == (960,540,1,8,0)
    assert figura != (bollettino / "14-stato.bmp").read_bytes()
    assert all(slot.read_bytes().startswith(b"SAO_14 ") for slot in slots)
    # Le tre schede personali devono provenire dalla sessione corrente.
    ascolto = dati/lingua/"galleria"/"17-ascolto.bmp"
    ascolto.unlink(missing_ok=True)
    (dati/lingua/"galleria"/"16-percorsi.bmp").unlink(missing_ok=True)
    (dati/lingua/"galleria"/"15-legami.bmp").unlink(missing_ok=True)
    programma(lingua, variante, "--gallery", dati/lingua/"galleria")
    tavole = list((dati/lingua/"galleria").glob("*.bmp"))
    legami = dati/lingua/"galleria"/"15-legami.bmp"
    percorsi = dati/lingua/"galleria"/"16-percorsi.bmp"
    assert len(tavole) == 17 and ascolto in tavole and legami in tavole and legami.read_bytes()[:2]==b"BM"
    assert percorsi in tavole and percorsi.read_bytes()[:2] == b"BM"
    for tavola in tavole:
        assert struct.unpack_from("<iiHHI", tavola.read_bytes(), 18) == (960,540,1,8,0)
    visita = Path("qa/prove/ci11d") / f"ascolto-{lingua}.bmp"
    assert visita.read_bytes()==ascolto.read_bytes(), ("Ascolto di Fabio", lingua)
    # Confronto con la visita indipendente via Tab e mouse, se disponibile.
    riferimento = Path("qa/prove/ci11d") / f"fabio-{lingua}.bmp"
    if riferimento.is_file():
        assert legami.read_bytes() == riferimento.read_bytes(), ("Scheda Fabio Cruz", lingua)
    riferimento = Path("qa/prove/ci11d") / f"percorsi-{lingua}.bmp"
    if riferimento.is_file():
        assert percorsi.read_bytes() == riferimento.read_bytes(), ("Percorsi Fabio Cruz", lingua)
    cartella = dati / lingua / "provenienza"
    tavola = cartella / "18-provenienza.bmp"
    traccia = cartella / "19-traccia.bmp"
    giornata = cartella / "20-giornata.bmp"
    lavoro = cartella / "21-lavoro.bmp"
    lavoro.unlink(missing_ok=True)
    giornata.unlink(missing_ok=True)
    traccia.unlink(missing_ok=True)
    tavola.unlink(missing_ok=True)
    programma(lingua, Path("scenari/provenienza.cfg"), "--gallery", cartella)
    assert len(list(cartella.glob("*.bmp")))==21 and lavoro.is_file() and (cartella/"17-ascolto.bmp").is_file()
    assert struct.unpack_from("<iiHHI", tavola.read_bytes(), 18)==(960,540,1,8,0)
    visita = Path("qa/prove/ci25c") / f"fabio-{lingua}.bmp"
    assert visita.read_bytes()==tavola.read_bytes(), ("Provenienza Fabio", lingua)
    visita = Path("qa/prove/ci26c") / f"ariel-{lingua}.bmp"
    assert visita.read_bytes()==traccia.read_bytes(), ("Traccia Ariel", lingua)
    visita = Path("qa/prove/ci29c") / f"fabio-{lingua}.bmp"
    assert visita.read_bytes()==giornata.read_bytes(), ("Giornata Fabio", lingua)
    for immagine in cartella.glob("*.bmp"):
        assert struct.unpack_from("<iiHHI", immagine.read_bytes(), 18)==(960,540,1,8,0)
    turni = dati / lingua / "turni"
    quadro = turni / "22-turni.bmp"
    confronto = turni / "23-confronto.bmp"
    governo = turni / "24-governo.bmp"
    passaggi = turni / "25-passaggi.bmp"
    risposta = turni / "26-risposta.bmp"
    movimenti = turni / "27-movimenti.bmp"
    consigli = turni / "33-consigli.bmp"
    consigli.unlink(missing_ok=True)
    movimenti.unlink(missing_ok=True)
    risposta.unlink(missing_ok=True)
    passaggi.unlink(missing_ok=True)
    governo.unlink(missing_ok=True)
    confronto.unlink(missing_ok=True)
    quadro.unlink(missing_ok=True)
    programma(lingua, Path("scenari/turni.cfg"), "--gallery", turni)
    assert {f.name for f in turni.glob("*.bmp")} == {f.name for f in cartella.glob("*.bmp")} | {quadro.name, confronto.name, governo.name, passaggi.name, risposta.name, movimenti.name, consigli.name}
    assert len(list(turni.glob('*.bmp'))) == 28 and consigli.read_bytes() != governo.read_bytes()
    assert movimenti.read_bytes() != risposta.read_bytes()
    for immagine in turni.glob("*.bmp"):
        assert struct.unpack_from("<iiHHI", immagine.read_bytes(), 18)==(960,540,1,8,0)
    for n, errore in enumerate(("shifts=1", "sandbox=1\nshifts=1", "sandbox=1\ncontacts=1\nshifts=2")):
        path = dati / f"turni-errore-{n}.cfg"
        path.write_text(errore+"\n")
        programma(lingua, path, "--days", 1, valido=False)
    # Rinvio aggiunge due fotogrammi alla sequenza di Turni.
    rinvio = dati / lingua / "rinvio"
    scenario = Path("scenari/rinvio.cfg")
    assert chiavi(scenario) == sorted(chiavi(Path("scenari/turni.cfg")) + ["review=1"])
    for n in (1, 2, 3):
        (dati / lingua / "test-ui" / f"partita{n}.sav").unlink(missing_ok=True)
    (rinvio / "34-rinvio.bmp").unlink(missing_ok=True)
    (rinvio / "35-durata.bmp").unlink(missing_ok=True)
    programma(lingua, scenario, "--gallery", rinvio)
    assert {f.name for f in rinvio.glob("*.bmp")} == {f.name for f in turni.glob("*.bmp")} | {"34-rinvio.bmp", "35-durata.bmp"}
    assert len(list(rinvio.glob("*.bmp"))) == 30
    assert (rinvio / "35-durata.bmp").read_bytes() != (rinvio / "34-rinvio.bmp").read_bytes()
    assert (rinvio / "34-rinvio.bmp").read_bytes() != (rinvio / "33-consigli.bmp").read_bytes()
    for immagine in rinvio.glob("*.bmp"):
        assert struct.unpack_from("<iiHHI", immagine.read_bytes(), 18) == (960,540,1,8,0)
    for n, seme, giorno in ((1,1994,82), (2,1994,36), (3,2001,63)):
        archivio = dati / lingua / "test-ui" / f"partita{n}.sav"
        dati_slot = archivio.read_bytes().splitlines()
        assert dati_slot[0].startswith(b"SAO_13 ")
        assert int(dati_slot[1].split()[0]) == seme and int(dati_slot[29].split()[0]) == giorno
        assert list(map(int, dati_slot[28].split())) == [1,0,0,1,0,1,0,1,0]
        if n == 3:
            assert list(map(int, dati_slot[-26:])) == [0]*16 + [3] + [0]*9
    for n, errore in enumerate(("review=1", "sandbox=0\nreview=1", "sandbox=1\nreview=2")):
        path = dati / f"rinvio-errore-{n}.cfg"
        path.write_text(errore+"\n")
        programma(lingua, path, "--days", 1, valido=False)
assert hashlib.sha256((esiti/"provenienza.csv").read_bytes()).hexdigest() == (
    "db0a32597c6066f321b6028c588bfa7c2013023d02c080343c46ddb9a09226ed"
), "Le otto coppie di partite del ciclo 17 devono rimanere invariate"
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

# CI-14C. Riferimenti prodotti dal modello della v0.2.0, seme 1994, 90 passi.
# Per ogni scenario si verificano sia l'osservazione sia i 4 rami su 3 semi.
riferimenti = {
    "sao": ("3eab9898ce2cf2b5fabe05675e392ffbc25c44078735fc149d6bfa7d1ec79ede",
            "162d87d965698179933d4bf50f0d1f808fdbe2d42dc76e2a1eb75215febf7957"),
    "crisi": ("7b4b4228f50d7425ab327572590a73ecde680ce487bdde3c11d7050dec1759bb",
              "85213df8871e48c955d9cd65fddfdf3753032d8eb750996cd77216b9f730b3b9"),
    "legami": ("12c3051827bbc7023e4145f03f4df73bceb75a7e4fe575eb337dd75db47169ad",
               "7977ce5c6192d96b173c831f949a291306677549ed4390415f53ec150d65de25"),
}
for nome, coppia in riferimenti.items():
    for indice, opzioni in enumerate(([], ["--compare",3])):
        file = dati / f"riferimento-{nome}-{indice}.csv"
        programma("it", Path("scenari")/f"{nome}.cfg", "--days", 90, "--csv", file, *opzioni)
        assert hashlib.sha256(file.read_bytes()).hexdigest() == coppia[indice], (nome, opzioni)
print("v0.2.0 | sei CSV identici su campagna, laboratorio classico e con legami personali.")

# CI-16C. Il fotogramma generato dalla galleria deve corrispondere alla
# navigazione indipendente del collaudo, anche dopo il rientro di Fabio.
base = Path("qa/prove/ci16c")
for lingua in ("it","en"):
    for nome in ("nuclei-controllo","nuclei","presidi"):
        destinazione = base / f"galleria-{nome}-{lingua}"
        scheda = destinazione / "17-nucleo.bmp"
        confronto = destinazione / "18-separazioni.bmp"
        previsione = destinazione / "19-previsione.bmp"
        continuita = destinazione / "20-continuita.bmp"
        lettura = destinazione / "21-lettura.bmp"
        lettura.unlink(missing_ok=True)
        continuita.unlink(missing_ok=True)
        previsione.unlink(missing_ok=True)
        confronto.unlink(missing_ok=True)
        scheda.unlink(missing_ok=True)
        programma(lingua, Path("scenari")/f"{nome}.cfg", "--gallery", destinazione)
        tavole = list(destinazione.glob("*.bmp"))
        assert len(tavole)==(21 if nome=="presidi" else 19) and previsione in tavole and scheda in tavole and confronto in tavole
        for tavola in tavole:
            assert struct.unpack_from("<iiHHI", tavola.read_bytes(), 18)==(960,540,1,8,0)
        assert (continuita in tavole)==(nome=="presidi")
        assert (lettura in tavole)==(nome=="presidi")
        if nome=="presidi":
            estesa = Path("qa/prove/ci21c") / f"lettura-{lingua}.bmp"
            assert estesa.read_bytes()==lettura.read_bytes(), (nome, lingua, "Lettura G11")
            diretta = Path("qa/prove/ci21c") / f"continuita-{lingua}.bmp"
            assert diretta.read_bytes()==continuita.read_bytes(), (nome, lingua, "Continuità")
            visita = Path("qa/prove/ci19c") / f"{nome}-{lingua}.bmp"
            assert visita.read_bytes()==previsione.read_bytes(), (nome, lingua, "Presidi")
            continue
        visita = base / f"{nome}-fabio-{lingua}.bmp"
        assert visita.read_bytes()==scheda.read_bytes(), (nome, lingua, "Nucleo di Fabio")
        visita = Path("qa/prove/ci17c") / f"{nome}-{lingua}.bmp"
        assert visita.read_bytes()==confronto.read_bytes(), (nome, lingua, "Separazioni")
        visita = Path("qa/prove/ci19c") / f"{nome}-{lingua}.bmp"
        assert visita.read_bytes()==previsione.read_bytes(), (nome, lingua, "Previsione")
print("Gallerie 15/14/15/17/21/19/21/28/22/24/30 | Giornata, Traccia, Provenienza, Ascolto, Nucleo, Separazioni, Previsione, Continuità e Lettura identiche alle visite indipendenti.")

# CI-45C. Ospitalità si aggiunge alla galleria dei Nuclei.
assert chiavi(Path("scenari/ospitalita.cfg")) == sorted(chiavi(Path("scenari/nuclei.cfg")) + ["hosting=1"])
for lingua in ("it","en"):
    destinazione = Path("qa/prove/ci45c") / f"galleria-{lingua}"
    ospitalita = destinazione / "28-ospitalita.bmp"
    soccorsi = destinazione / "29-soccorsi.bmp"
    rientri = destinazione / "30-rientri.bmp"
    rientri.unlink(missing_ok=True)
    soccorsi.unlink(missing_ok=True)
    ospitalita.unlink(missing_ok=True)
    programma(lingua, Path("scenari/ospitalita.cfg"), "--gallery", destinazione)
    nucleo = base / f"galleria-nuclei-{lingua}"
    assert {p.name for p in destinazione.glob("*.bmp")} == {p.name for p in nucleo.glob("*.bmp")} | {ospitalita.name, soccorsi.name, rientri.name}
    assert len(list(destinazione.glob("*.bmp"))) == 22
    assert len({p.read_bytes() for p in (ospitalita, soccorsi, rientri)}) == 3
    for immagine in destinazione.glob("*.bmp"):
        assert struct.unpack_from("<iiHHI", immagine.read_bytes(), 18)==(960,540,1,8,0)
    for slot in (1,2,3):
        archivio = dati / lingua / "test-ui" / f"partita{slot}.sav"
        assert archivio.read_bytes().startswith(b"SAO_11 "), (lingua, slot)
    for n, errore in enumerate(("hosting=1","sandbox=1\ncontacts=1\nhosting=1",
                               "sandbox=1\ncontacts=1\nhouseholds=2\nhosting=2")):
        path = dati / f"ospitalita-errore-{n}.cfg"
        path.write_text(errore+"\n")
        programma(lingua, path, "--days", 1, valido=False)
print("Ospitalità, Soccorsi e Rientri | 22 immagini e tre archivi SAO_11 in ogni lingua.")

# CI-50C. Variante Carico, isolata dal precedente profilo SAO_11.
assert chiavi(Path("scenari/carico.cfg")) == sorted(chiavi(Path("scenari/ospitalita.cfg")) + ["host_load=1"])
for lingua in ("it","en"):
    destinazione = Path("qa/prove/ci50c") / f"galleria-{lingua}"
    carico = destinazione / "31-carico.bmp"
    sostegno = destinazione / "32-sostegno.bmp"
    sostegno.unlink(missing_ok=True)
    carico.unlink(missing_ok=True)
    for slot in (1,2,3):
        (dati / lingua / "test-ui" / f"partita{slot}.sav").unlink(missing_ok=True)
    programma(lingua, Path("scenari/carico.cfg"), "--gallery", destinazione)
    precedente = Path("qa/prove/ci45c") / f"galleria-{lingua}"
    assert {p.name for p in destinazione.glob("*.bmp")} == {p.name for p in precedente.glob("*.bmp")} | {carico.name, sostegno.name}
    assert len(list(destinazione.glob("*.bmp")))==24 and sostegno.read_bytes()!=carico.read_bytes()
    assert carico.read_bytes()!=(destinazione/"28-ospitalita.bmp").read_bytes()
    for immagine in destinazione.glob("*.bmp"):
        assert struct.unpack_from("<iiHHI", immagine.read_bytes(), 18)==(960,540,1,8,0)
    for slot in (1,2,3):
        archivio = dati / lingua / "test-ui" / f"partita{slot}.sav"
        assert archivio.read_bytes().startswith(b"SAO_12 "), (lingua,slot)
    for n, errore in enumerate(("host_load=1", "sandbox=1\ncontacts=1\nhouseholds=2\nhost_load=1",
                               "sandbox=1\ncontacts=1\nhouseholds=1\nhosting=1\nhost_load=2")):
        path = dati / f"carico-errore-{n}.cfg"
        path.write_text(errore+"\n")
        programma(lingua, path, "--days", 1, valido=False)
print("Carico e Sostegno | 24 immagini e tre archivi SAO_12 in ogni lingua.")

# CI-17C. Le nove misure dopo seme e politica derivano dalle chiusure
# giornaliere di qa_separazioni.cpp. Il file esportato è controllato per intero.
base = Path("qa/prove/ci17c")
attese = righe(esiti/"separazioni.csv")
assert len(attese)==64
intestazioni = {
    "it": "seme,politica,nuclei,giorni,iniziali,finali,inizi,riuniti_casa,riuniti_rifugio,giorni_separati,giorni_nucleo",
    "en": "seed,policy,households,days,initial,final,starts,reunited_home,reunited_shelter,separated_days,household_days",
}
politiche = {"it": ["osservazione","soccorsi","opposizione","pressione"],
             "en": ["observation","relief","opposition","pressure"]}
for lingua in ("it","en"):
    for modo,nome in enumerate(("nuclei-controllo","nuclei"),1):
        scenario=Path("scenari")/f"{nome}.cfg"
        file=base/f"{nome}-{lingua}.csv"
        programma(lingua,scenario,"--days",90,"--separations",8,"--csv",file)
        rows=righe(file)
        assert file.read_text().splitlines()[0]==intestazioni[lingua]
        assert len(rows)==32
        for i,r in enumerate(rows):
            m,seme,politica,*valori=attese[32*(modo-1)+i]
            assert [int(m),int(seme),int(politica)]==[modo,1994+i//4,i%4]
            assert r==[seme,politiche[lingua][i%4],*valori],(lingua,nome,i,r,valori)
        for giorni in (0,30):
            prova=base/f"finestra-{modo}-{lingua}-{giorni}.csv"
            durata=[] if giorni else ["--days",0]
            programma(lingua,scenario,*durata,"--separations",1,"--csv",prova)
            serie=righe(prova)
            assert len(serie)==4
            for r in serie:
                assert r[2]==rows[0][2] and int(r[3])==giorni and int(r[-1])==int(r[2])*giorni
                if giorni==0:
                    assert r[4:]==["0"]*7
    intatto=base/f"non-sostituire-{lingua}.csv"
    intatto.write_text("invariato\n")
    for nome in ("sao","crisi","legami"):
        programma(lingua,Path("scenari")/f"{nome}.cfg","--separations",1,"--csv",intatto,valido=False)
    for extra in (["--compare",1],["--policy","observe"],["--separations",1],["--self-test"],
                  ["--gallery",base],["--snapshot",base/"prova.bmp"],["--place",0],["--days",3651]):
        programma(lingua,scenario,"--separations",1,*extra,"--csv",intatto,valido=False)
    for numero in (0,-1,10001):
        programma(lingua,scenario,"--separations",numero,"--csv",intatto,valido=False)
    assert intatto.read_text()=="invariato\n"
print("Separazioni | 64 righe per lingua allineate alle fotografie, 0 e 30 giorni, 28 esclusioni corrette.")
