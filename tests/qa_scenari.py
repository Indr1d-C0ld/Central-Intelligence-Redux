"""Verifica di CI-06 sul programma installato in qa/rilascio, senza moduli esterni."""
from pathlib import Path
import os
import time
import struct
import subprocess
import csv
from statistics import mean

prove = Path('qa/prove')
esiti = Path('qa/esiti')
arte = Path('qa/rilascio/arte')
pal = (arte / 'palette.rgb').read_bytes()

def programma(lingua, *argomenti, valido=True):
    esecuzione = subprocess.run(['qa/rilascio/cintel','--data',prove/lingua,'--lang',lingua,
                                *map(str,argomenti)], capture_output=True, text=True)
    assert (esecuzione.returncode == 0) == valido, (argomenti, esecuzione)
    if not valido:
        assert esecuzione.returncode > 0 and esecuzione.stderr.strip()

def bmp(file):
    b = file.read_bytes()
    assert b[:2] == b'BM' and struct.unpack_from('<iiHHI', b, 18) == (960,540,1,8,0), file
    offset = struct.unpack_from('<I', b, 10)[0]
    assert b''.join(b[i:i+3][::-1] for i in range(54, offset, 4)) == pal
    assert len(b) == offset + 960 * 540
    return b[offset:]

def csv_dati(nome):
    with open(nome, newline='') as f:
        return list(csv.reader(f))

vedute = set()
campagna = {
    '01-carta.bmp', '02-dossier.bmp', '03-consenso.bmp', '04-persone.bmp',
    '05-agenti.bmp', '06-ordini.bmp', '07-registro.bmp', '08-andamento.bmp',
    '09-archivio.bmp', '10-guida.bmp', '11-laboratorio.bmp', '12-confronto.bmp',
    '13-esito.bmp', '14-stato.bmp', '36-fonti.bmp',
}
for l in ('it','en'):
    cartella = prove/l/'galleria'
    # Una cattura precedente non deve nascondere una mancata esportazione.
    for nome in campagna:
        (cartella/nome).unlink(missing_ok=True)
    programma(l,'--gallery',cartella)
    tavole = list(cartella.glob('*.bmp'))
    assert len(tavole)==15 and {t.name for t in tavole}==campagna, (l,tavole)
    for t in tavole:
        bmp(t)
    for i in range(26):
        scatto = prove/l/f'pan{i}.bmp'
        programma(l,'--place',i,'--snapshot',scatto)
        px = bmp(scatto)
        scena = b''.join(px[j:j+278] for j in ((539-y)*960+669 for y in range(62,132)))
        assert scena == (arte/f'luogo{i}.idx').read_bytes(), (l,i)
        vedute.add(scena)
    programma(l,'--compare',12,'--days',119,'--scenario','scenari/crisi.cfg','--seed',8081,
              '--csv',esiti/f'crisi-{l}.csv')
assert len(vedute)==26
print('30 pannelli e 52 carte 960 × 540 INDEX8 corretti. 26 vedute distinte, pixel e palette coincidenti.')
it,en=(csv_dati(esiti/f'crisi-{l}.csv') for l in ('it','en'))
assert len(it)==len(en)==49
for i,(a,b) in enumerate(zip(it[1:],en[1:])):
    assert len(a)==len(b)==20 and a[2:]==b[2:] and int(a[0])==int(b[0])==8081+i//4 and a[2]=='120'
    assert a[1]==['osservazione','soccorsi','opposizione','pressione'][i%4]
    assert b[1]==['observation','relief','opposition','pressure'][i%4]
print('48 coppie CSV in lingua italiana e inglese con risultati numerici uguali.')
print('Scenario crisi | consenso | tensione | servizi | sfollati | transizioni | bilancio')
for p in range(4):
    print(it[1+p][1],*(round(mean(int(r[i]) for r in it[1+p::4]),2) for i in (3,4,5,7,11,9)),sep=' | ')
for s in ('controllo','ospedale'):
    programma('it','--scenario',f'scenari/{s}.cfg','--place',1,'--days',7,'--snapshot',prove/f'{s}.bmp',
            '--csv',esiti/f'{s}.csv')
    assert len(csv_dati(esiti/f'{s}.csv'))==9
programma('it','--scenario','scenari/ospedale.cfg','--compare',20,'--days',30,
          '--csv',esiti/'ospedale-20.csv')
serie=csv_dati(esiti/'ospedale-20.csv')
assert len(serie)==81 and all(len(row)==20 and row[2]=='31' and row[-1]=='30' for row in serie[1:])
# Le chiavi sono condivise tra le lingue. Si controllano anche gli estremi ammessi.
prova = prove/'mod.cfg'
prova.write_text('sandbox=1\nseed=4294967295\nbudget=0\ndensity=8\ndistrict.6.support=62\ndistrict.1.services=15\n')
programma('it','--scenario',prova,'--days',7,'--policy','relief','--csv',prove/'mod.csv')
dati = csv_dati(prove/'mod.csv')
assert len(dati)==9 and dati[1][7]=='0' and min(int(row[7]) for row in dati[1:])>=0
for err in ('density=7','budget=-1','district.26.support=66','district.01.services=15',
            'seme=999','seed=1\nseed=2'):
    (prove/'err.cfg').write_text(err+'\n')
    programma('it','--scenario',prove/'err.cfg','--days',1,valido=False)
print('Carrillos, confronto su venti semi, scenario modificato e sei configurazioni non valide superati.')


# Avvio completo, senza --self-test. Il driver video fittizio evita finestre sul desktop.
for driver,volume in [('dummy','0'),('assenza_test','70')]:
    env = dict(os.environ, SDL_VIDEO_DRIVER='dummy', SDL_AUDIO_DRIVER=driver, CINTEL_VOLUME=volume)
    proc = subprocess.Popen(['qa/rilascio/cintel','--data',prove/('avvio_'+driver)],env=env)
    try:
        time.sleep(0.6)
        assert proc.poll() is None
        proc.terminate()
        assert proc.wait(timeout=5)==0
    finally:
        if proc.poll() is None:
            proc.kill()
            proc.wait()
print('Avvio e uscita pulita del gioco a volume zero e con driver audio inesistente.')
# Il driver SDL disk consegna a un file il segnale di uscita dopo la conversione.
segnali=set()
for indice in range(-1,7):
    file=prove/f'effetto-{indice}.raw'
    file.unlink(missing_ok=True)
    env=dict(os.environ,SDL_AUDIO_DRIVER='disk',SDL_AUDIO_DISK_OUTPUT_FILE=str(file))
    subprocess.run(['qa/indipendente','effetto',str(indice)],env=env,capture_output=True,check=True)
    dati=file.read_bytes()
    assert dati
    if indice<0:
        assert not any(dati)
    else:
        segnale=dati.strip(bytes([0]))
        assert segnale
        segnali.add(segnale)
assert len(segnali)==7
print('Sette effetti distinti sul driver SDL disk. Silenzio completo dopo disattivazione.')
# CI-12D. I glifi provengono dall'installazione, inclusa la build pubblica
# che li genera in fase di compilazione.
font = (arte/'tipi.bin').read_bytes()

def legenda(disegno, parola, y, colore, x=None, centro=None):
    punti=[]
    dx=0
    for lettera in parola:
        glifo = font[105*ord(lettera):105*(ord(lettera)+1)]
        for riga in range(26):
            for col in range(glifo[0]):
                if glifo[1+4*riga+col//8] & (128>>(col%8)):
                    punti.append((dx+col,riga))
        dx+=glifo[0]
    if centro is not None:
        x=centro-dx//2
    assert 379<=x and x+dx<=645, parola
    assert all(disegno[(539-y-riga)*960+x+col]==colore for col,riga in punti), parola

intervalli = ((),("0-39%","40-54%","55-100%"),("0-40%","41-60%","61-100%"),("0-39%","40-59%","60-100%"))
for lingua in ("it","en"):
    it=lingua=="it"
    titoli=("","CONSENSO CIVILE","TENSIONE","SERVIZI") if it else ("","CIVILIAN SUPPORT","TENSION","SERVICES")
    for modello in ("campagna","lab"):
        esatti=modello=="lab"
        fonte=("DATI ESATTI" if esatti else "STIME LOCALI") if it else ("EXACT DATA" if esatti else "LOCAL ESTIMATES")
        for livello in range(4):
            px=bmp(prove/"ci12d"/f"{lingua}-{modello}-{livello}.bmp")
            if livello==0:
                legenda(px,"P",96,0,centro=394)
                legenda(px,"Q",96,0,centro=491)
                legenda(px,"PALAZZO" if it else "PALACE",96,14,x=408)
                legenda(px,"QUARTIER GENERALE" if it else "HEADQUARTERS",96,14,x=505)
            else:
                for k,s in enumerate(intervalli[livello]):
                    legenda(px,s,96,14,x=403+87*k)
                legenda(px,titoli[livello]+"   /   "+fonte,112,44,centro=512)
print("Legende IT/EN | 16 carte | P e Q, 36 intervalli e 12 indicazioni stime/dati esatti verificati.")
