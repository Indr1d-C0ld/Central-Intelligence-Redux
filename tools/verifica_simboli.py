"""Esegui dalla radice del progetto per ripetere il provino delle tre maschere."""
import re
from pathlib import Path
import numpy as np
from PIL import Image,ImageDraw,ImageFont

dest = Path('build/prova-simboli')
dest.mkdir(parents=True, exist_ok=True)
mask = np.array([int(x) for x in re.findall(r'([0-3])\s*,', Path('src/simboli_carta.hpp').read_text(encoding='utf-8'))],dtype=np.uint8).reshape((3,11,11))
palette = np.fromfile("arte/palette.rgb",dtype=np.uint8).reshape(256,3)
atlas = np.fromfile("arte/carta.idx",dtype=np.uint8).reshape(379,646)
levels=[("CONSENSO",[36,11,44]),("TENSIONE",[29,21,36]),("SERVIZI",[36,21,29])]
regions=[("RILIEVI",93,51),("FORESTA",133,204),("COSTA",365,75),("MARE",15,323)]
ttf = Path('/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf')
font = ImageFont.truetype(str(ttf) if ttf.is_file() else ttf.name, 13)
for gray in [False, True]:
    rgb=palette if not gray else np.repeat(np.rint(palette @ [.299,.587,.114]).astype(np.uint8)[:,None],3,axis=1)
    sheet = Image.new("RGB",(850,438),tuple(rgb[2]))
    draw = ImageDraw.Draw(sheet)
    def label(x,y,t,col=14):draw.text((x,y),t,fill=tuple(rgb[col]),font=font)
    label(18,9,"SAO MADRIGAL    /    SIMBOLI DELLA CARTA    /    "+("MONOCROMIA" if gray else "COLORE"),21)
    label(18,42,"SCALA 1×")
    for i,(name,colors) in enumerate(levels):
        label(18,75+36*i,name)
    for k,(name,x,y) in enumerate(regions):
        label(148+177*k,42,name)
        for i,(_,colors) in enumerate(levels):
            crop=atlas[y:y+33,x:x+165].copy()
            for j,c in enumerate(colors):
                target=crop[11:22,22+55*j:33+55*j]
                target[:]=np.where(mask[j],np.array([0,0,c,14])[mask[j]],target)
            sheet.paste(Image.fromarray(rgb[crop]),(148+177*k,65+36*i))
    label(18,197,"SCALA 6×")
    for j,n in enumerate(("BASSO","MEDIO","ALTO")):label(175+j*203,197,n,21)
    for i,(_,colors) in enumerate(levels):
        label(18,241+70*i,levels[i][0])
        for j,c in enumerate(colors):
            block=np.array([2,0,c,14])[mask[j]]
            sheet.paste(Image.fromarray(rgb[block]).resize((66,66),Image.Resampling.NEAREST),(168+203*j,221+i*70))
    sheet.save(dest/('monocromia.png' if gray else 'colore.png'))
for j,m in enumerate(mask):
    assert m[5,5]==2
    print(j,np.bincount(m.ravel()))
assert np.array_equal(mask[0]>0,np.flipud(mask[2]>0))
for i,j in [(0,1),(1,2),(0,2)]:
    print('differenza sagome',i,j,np.count_nonzero((mask[i]>0)!=(mask[j]>0)))
print("luminanza 8 bit Rec.601", [(i,int(rgb[i,0])) for i in [0,36,11,44,29,21,14]])
