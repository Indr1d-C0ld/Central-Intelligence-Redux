"""Verifica di corrispondenza tra le scene indicizzate e l'uscita SDL3."""
from pathlib import Path
import re
import subprocess
import sys
from PIL import Image

cartella = Path(sys.argv[1] if len(sys.argv)>1 else 'build')
out = cartella / 'controllo-ci07'
out.mkdir(parents=True, exist_ok=True)
pal = Path('arte/palette.rgb').read_bytes()
atlante = Path('arte/carta.idx').read_bytes()
percorso_font = Path('arte/tipi.bin')
if not percorso_font.is_file():
    percorso_font = cartella / 'arte/tipi.bin'
font = percorso_font.read_bytes()
centri = re.findall(r'"([^"]+)", (\d+), (\d+)', Path('sim/luoghi.inc').read_text())
assert len(centri)==26
for taglia in range(5):
    for lettera in "àèéìòùÀÈÉÌÒÙ":
        start = (256*taglia+ord(lettera))*105
        assert any(font[start+1:start+105]), (taglia,lettera)
dati = set()
for i,(nome,x,y) in enumerate(centri):
    assert atlante[int(x)*646//1000+(int(y)*379//1000)*646]>=72, nome
    raw = Path(f'arte/luogo{i}.idx').read_bytes()
    assert len(raw) == 278*70 and raw not in dati, nome
    dati.add(raw)
    for lingua in ('it','en'):
        foto=out/f'{i}-{lingua}.bmp'
        subprocess.run([str(cartella/'cintel'),'--lang',lingua,'--place',str(i),
                        '--data',str(out/'partite'),'--snapshot',str(foto)],check=True)
        with Image.open(foto) as im:
            assert im.mode=='P' and im.size==(960,540)
            assert bytes(im.getpalette())==pal
            assert im.crop((669,62,947,132)).tobytes()==raw, (nome, lingua)
        foto.unlink()
print('26 vedute distinte, 26 centri sulla terraferma, 60 glifi accentati e 52 catture IT/EN verificati.')

# Il confronto della costa è opzionale e solo locale. Non si esportano i dati.
originale = Path('analisi/privato/iso/CEN_INTL/MAP_G')
if originale.exists():
    with originale.open('rb') as f:
        mappa = f.read(128*128)
    accordo = totale = 0
    for y in range(23,356):
        for x in range(39,607):
            u,v = int((x/646-.06)*128/.88),int((y/379-.06)*128/.88)
            accordo += (mappa[v*128+u]==65)==(atlante[y*646+x]<72)
            totale += 1
    print(f'Maschere terra/mare concordi su {accordo}/{totale} campioni ({accordo/totale:.2%}).')
