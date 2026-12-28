"""Incisione della carta di Sao Madrigal e caratteri bitmap per SDL3.

Eseguire da radice. Il gioco usa gli indici generati direttamente.
"""
import re
from pathlib import Path
import numpy as np
from scipy import ndimage as ndi
from PIL import Image, ImageDraw
from caratteri import genera

folder = Path("arte")
folder.mkdir(exist_ok=True)
genera(folder / 'tipi.bin')

W,H=646,379
# Palette DOS. Gli indici restano stabili fra le schermate.
pal=np.zeros((256,3),dtype=np.uint8)
def colors(start,values):
    for i,c in enumerate(values.split()):
        pal[start+i]=list(bytes.fromhex(c))
colors(0,'''060e19 0a1620 0e1e2b 132735 193341 213f4d 2d515b 426771
577883 789499 8da7a7 b1c4bd d2dbca f3e8c8 fff4d7 fffff0
352229 563033 904333 c06443 e89254 f8b857 ffda86 ffe8b7
0c3231 125047 177362 32977d 4bc4a6 6ee4c7 95eed7 d3fce8
491d28 802c33 b74744 e9614f ff8062 ff9975 ffbc8e ffddae
1e3352 2f5070 456d8c 609abc 85c8d9 a6deea bce8ef d6f3f5''')
def ramp(i,n,colors):
    anchors=np.array([list(bytes.fromhex(c)) for c in colors.split()])
    for k in range(3):
        pal[i:i+n,k]=np.interp(np.linspace(0,1,n),np.linspace(0,1,len(anchors)),anchors[:,k])
ramp(48,24,"041d2f 083349 0a4759 115d68 17757a 349392 71c3a9 d2e6c6")
ramp(72,40,"101f27 15352f 23543c 3c7344 71914b a0ab59 c7bd73 ebce90 fbecbe")
ramp(112,24,"302d2b 594238 78553c b58052 d6a567 f4d892 fef2c4")
ramp(136,16,"1e2331 393641 64534b 8b7256 b7a27b d3c8a9 fbf3d0")
ramp(152,16,"2b1721 55282a 9a4735 c46942 d78f56 f1b670 fcd696 ffe6b4")
ramp(168,16,"101821 1e2b33 3c4143 515353 6a6b60 96907a b8b08e e8dbb0")
ramp(184,16,"152733 263844 375461 51818a 7ab5ae aae2bf eaffd4")
ramp(200,20,"291e35 533449 ac5345 e37c41 f6b34c f5d883 fff2b0")
ramp(220,16,"171826 28273b 3f3950 655067 9d6562 c27f63 e0a275")
ramp(236,20,"102222 1c4132 366142 678354 99af73 cccc85 f7edbb")
(folder/"palette.rgb").write_bytes(pal.tobytes())
def save(name,array):
    array=array.astype("uint8")
    (folder/(name+".idx")).write_bytes(array.tobytes())
    im=Image.fromarray(array).convert("P")
    im.putpalette(pal.flatten().tolist())
    im.save(Path("build")/(name+".png"))

# Carta in bassorilievo. Curve batimetriche, scarpate, boschi e coltivazioni.
np.random.seed(1994)
y,x=np.indices((H,W))
def noise(radius):
    r=np.random.randn(2+H//radius,2+W//radius)
    return ndi.map_coordinates(r,(y/radius,x/radius),order=3,mode='reflect')
grit=np.random.randn(*x.shape)
def grad(x0,y0,rx,ry):
    return 1-((x-x0)/rx)**2-((y-y0)/ry)**2
cities=[(int(u)*W//1000,int(v)*H//1000) for u,v in re.findall(r'", (\d+), (\d+)',Path('sim/luoghi.inc').read_text())]
# Profilo interpretato dai punti salienti della costa osservati in MAP_G.
outline=[(10,0),(37,1),(44,12),(48,25),(46,39),(62,34),(76,32),
 (83,40),(94,46),(88,59),(100,62),(99,87),(86,82),(68,79),(54,79),
 (29,97),(15,99),(17,91),(33,77),(16,70),(20,52),(2,43),(0,20)]
coast=Image.new("L",(W,H))
ImageDraw.Draw(coast).polygon([(round(W*(.06+i*.0088)),round(H*(.06+j*.0088))) for i,j in outline],1)
mask=np.asarray(coast,dtype=bool)
height=ndi.distance_transform_edt(mask)-ndi.distance_transform_edt(~mask)
for a,b,rx,ry in [(145,280,12,8),(68,213,10,14),(577,157,8,7),
    (164,293,8,4),(307,102,19,10),(515,112,23,9),(60,252,11,6),(375,124,11,8),
    (583,129,7,9),(461,324,9,6),(629,260,5,8),(320,76,8,5)]:
    height=np.maximum(height,grad(a,b,rx,ry)*12)
for cx,cy in cities:
    height=np.maximum(height,grad(cx,cy,21,17)*16)
height+=noise(53)*6+noise(17)*5+noise(7)*3.3+noise(3)*2.1+grit*1.35
for cx,cy in cities:
    height=np.maximum(height,grad(cx,cy,17,13)*9+grit)
shore=height<0
depth=ndi.distance_transform_edt(shore)+noise(22)*2+grit*.28
ocean=50+14*np.exp(-np.maximum(depth,0)/32)+noise(62)*.7+noise(10)*.28+grit*.38
ocean+=np.where(((depth>10)&((depth.astype(int)%13)==1)),1.6,0)
ocean+=np.where((x+1)%54==0,2,0)+np.where((y+1)%54==0,2,0)
ocean+=np.where(((x+1)%54==0)&((y+4)%54<7)|((y+1)%54==0)&((x+4)%54<7),2,0)
ocean+=np.where(ndi.distance_transform_edt(shore)<=1.2,5.75,0)
sea=ocean.clip(48,71)
# Rilievi a pieghe e illuminazione radente da nord-ovest.
ridge=(1-np.abs(noise(33)+.45*noise(13)+.18*noise(5)+.07*noise(2))).clip(0,1)
dist=ndi.distance_transform_edt(~shore)
relief=(.25+.75*ridge)*np.clip((height+noise(25)*19+noise(8)*3-22)*.019,0,1)
fields=(np.cos((y*2+x)*.94)+np.sin(y*.6-x*.3))*((noise(7)>.5)&(relief<.12))
elev=32*relief+ndi.gaussian_filter(height,2)*.13+noise(4)*.26+grit*.14
ry,rx=np.gradient(elev)
light=((.6*rx+ry+.55)/(1+rx*rx+ry*ry)**.5)
forest=np.clip((noise(32)*.55+.5)+grad(190,245,80,54).clip(0,1)*2,0,1)
grass=(88+light*10+noise(12)*2+grit*1.3+fields*2-forest*10+relief*5)
rock=(120+light*10+grit*1.4+relief*4)
land=np.where(relief>.44+noise(4)*.043,rock.clip(112,135),grass.clip(72,111))
land=np.where(dist<3.6+noise(5)*1.3,103+grit*2,land)
land=np.where(dist<=1.2,110,land)
sheet=np.where(shore,sea,land)
# Il bordo meridionale rialzato fa risaltare la costa.
for i in range(3,0,-1):
    sheet=np.where(shore&np.roll(~shore,i,axis=0),np.where(i==3,58,115+i*3+grit),sheet)
save("carta",sheet)

# Skyline. Tratteggio delle nuvole, mare, facciate coloniali, cupole e palme.
import math, random
random.seed(1994)
r=random.randint
for v in range(3):
    scene=Image.new("L",(278,70))
    d=ImageDraw.Draw(scene)
    def line(x,y,a,b,c):d.line((x,y,a,b),c)
    def box(x,y,a,b,c):d.rectangle((x,y,a,b),c)
    for y0 in range(70):
        color=201+int(16*min(y0,42)/42)
        line(0,y0,277,y0,color if y0<50 else 65-(y0-50)//3)
    for j in range(33):
        a,b=r(0,272),r(2,34)
        for k in range(4):
            h=b+r(-1,1)
            line(a-r(0,9),h,a+r(3,29),h,204+b//3+r(0,2))
    d.ellipse((185,12,212,39),219)
    for y0 in range(29,40,3):line(184,y0,216,y0,210+y0//9)
    for a,b in [(157,14),(146,10),(169,17),(151,20)]:
        d.line((a-2,b-1,a,b,a+2,b-1),221)
    for j in range(3):
        h=r(33,38)
        for a in range(278):
            h=min(42,max(23,h+r(-1,1)))
            line(a,int(h*.75+7+j*6),a,49,230-j*3)
    for j in range(50):
        a=r(0,274);b=r(38 if v!=0 else 31,45)
        box(a,b,a+r(3,10),49,r(221,227))
        if v==0: line(a,b,a,b-r(0,7),223)
    for j in range(140):
        a,b=r(0,274),r(50,69)
        line(a,b,a+r(1,11),b,r(63,68) if abs(a-200)>r(5,28) else r(211,219))
    for j in range(16):
        a,b=r(0,130),r(37,52)
        box(a,b,a+21,69,115)
        box(a,b,a+14,69,r(124,130))
        d.polygon((a-2,b,a+5,b-6,a+18,b-6,a+24,b),r(154,158))
        for k in range(a+2,a+14,5):
            for h in range(b+3,63,8):
                box(k,h,k+1,h+3,221)
    a=88
    if v!=2:
        box(a-37,34,a+37,69,117)
        box(a-37,34,a+33,69,132)
        for b in range(a-34,a+33,7):
            box(b,37,b+3,62,116);box(b+1,37,b+3,62,223)
        for b in [34,48,50,62]:
            line(a-38,b,a+36,b,135);line(a-38,b+1,a+36,b+1,117)
        box(a-11,23,a+11,34,132)
        box(a+6,23,a+11,33,119)
        for b in range(a-9,a+10,5):box(b,25,b+1,30,223)
        d.pieslice((a-12,11,a+12,35),180,360,189);d.pieslice((a-12,11,a+3,35),180,360,193)
        line(a,12,a,3,220);box(a+1,3,a+8,5,34);box(a+1,6,a+8,7,45)
        d.polygon((a-22,34,a,24,a+22,34),118);d.polygon((a-18,33,a,26,a+18,33),134)
        line(a-18,35,a+18,35,135)
        for b in range(a-17,a+18,6):box(b,36,b+2,61,132);line(b,37,b,61,135)
    for a,b in [(9,11),(30,24),(145,39),(261,9),(244,25),(220,52)]:
        h=1 if a<100 else -1
        for k in range(b,70):
            u=a+(k-b)**2*.004*h
            line(u,k,u+1+(k-b)//25,k,220);line(u-1,k,u-1,k,115)
        for q in range(9):
            theta=q*.48-.35
            dx,dy=math.cos(theta)*r(9,24),math.sin(theta)*r(-15,-6)
            for k in range(19):
                t=k/18;u=int(a+t*dx);w=int(b+t*dy+t*t*10)
                line(u,w,u+h*r(0,2),w+r(1,4),220 if q%3 else 237)
    for i in range(0,278):
        if i<167 or i>201:line(i,69-r(1,8),i,69,r(220,222))
    save("vista"+str(v),np.array(scene))

# Ritratti di reparto. Poligoni allineati alla griglia dei pixel.
for v in range(3):
    im=Image.new('L',(34,38));d=ImageDraw.Draw(im)
    for i in range(38):line(0,i,33,i,185+(i//5) - 1*(i%3==0))
    def poly(c,*coords): d.polygon(coords,c)
    if v==1:d.ellipse((5,1,29,30),154)
    poly(169,0,38,2,31,14,26,22,26,32,31,34,38)
    poly(174,1,38,3,31,13,27,17,38)
    poly(154,12,21,22,19,23,30,16,36,11,30)
    poly(159,12,23,19,26,21,27,14,31,12,28)
    poly(156,8,11,12,4,22,5,26,9,24,21,19,27,14,27,9,22)
    poly(159,9,11,12,5,21,6,21,11,19,14,20,20,17,25,13,25,9,20)
    poly(162,10,12,12,7,19,7,20,11,16,13,11,13)
    poly(163,10,17,14,17,13,20,11,20)
    poly(155,14,19,16,14,18,19,16,20)
    line(15,17,14,18,163)
    line(11,14,14,14,152);line(17,14,21,13,152)
    line(11,15,13,15,134);line(18,15,20,15,134)
    line(12,15,12,16,152);line(19,15,19,16,152)
    line(13,22,18,22,154);line(14,23,17,23,162)
    if v==0:
        poly(168,7,8,11,2,20,1,26,5,26,16,23,16,21,8,12,10,9,10,9,15)
        line(10,6,19,3,172);line(10,8,22,4,171)
        for a in [9,17]:d.rectangle((a,13,a+6,17),outline=168)
        line(15,14,17,14,169)
        poly(12,10,27,14,31,16,38,14,38,9,30);poly(11,23,26,24,30,18,38,17,34)
        poly(34,15,31,18,31,17,34,18,38,15,38,16,34)
    if v==1:
        poly(156,5,15,5,9,10,2,20,1,25,3,29,8,29,23,26,18,22,12,21,7,15,11,9,12,6,23)
        line(8,9,17,3,159);line(10,9,18,4,159);line(23,5,27,12,159)
        line(13,22,17,22,34);line(9,19,9,21,22);line(24,19,24,21,22)
        poly(25,11,27,15,33,23,28,32,32,34,38,3,38,3,31)
        line(11,28,16,33,28); line(17,33,22,28,28)
    if v==2:
        poly(237,6,9,11,3,26,2,29,5,26,12,20,9,8,11)
        poly(241,7,8,14,4,27,3,24,7)
        box(13,5,15,7,22);line(10,11,23,9,168)
        line(10,14,21,14,168);box(10,15,14,17,168);box(17,15,21,17,168)
        line(11,15,13,15,173);line(18,15,20,15,173)
        line(13,21,18,21,169)
        poly(239,1,38,2,31,10,26,16,34,23,26,32,31,33,38)
        line(5,31,10,29,247);line(23,29,29,31,247);box(6,34,10,35,20)
    save('ritratto'+str(v),np.array(im))
