"""Incisioni locali per Sao Madrigal. Dalla radice eseguire python3 tools/vedute.py.
I poligoni, i contorni e le trame usano esclusivamente gli indici dell'atlante VGA.
"""
from pathlib import Path
from math import sin, cos, pi
from random import Random
import re
from PIL import Image, ImageDraw, ImageFont

W,H=278,70
arte=Path('arte')
pal=(arte/'palette.rgb').read_bytes()
assert len(pal)==768
centri=re.findall(r'"([^"]+)"', Path('sim/luoghi.inc').read_text())
assert len(centri)==26

def L(c,*xy,w=1): pen.line(xy,c,width=w)
def P(c,*xy): pen.polygon(xy,c)
def R(c,x,y,u,v): pen.rectangle((min(x,u),min(y,v),max(x,u),max(y,v)),c)
def E(c,x,y,rx,ry): pen.ellipse((x-rx,y-ry,x+rx,y+ry),c)
def dot(c,x,y): pen.point((x,y),c)
def streaks(x,y,w,h,n,cols,extent=6):
    for _ in range(n):
        a,b=r(x,x+w),r(y,y+h)
        L(choice(cols),a,b,a+r(0,extent),b)

# Luce alta, orizzonte, ombra delle nuvole, bordi, sole, piano lontano,
# medio e vicino. La stessa palette è usata da tutti i fotogrammi.
giorno=([58,61,64,66,68,69,70,71,219],67,14,15,194,190,84)
alba=([223,225,227,229,231,233,165,166,218],228,167,15,228,224,185)
sera=([202,204,205,207,209,211,213,215,217],203,216,219,206,225,221)
notte=([0,40,41,42,43,188,190,192],41,188,46,187,186,169)
verde=([186,189,191,193,195,197,199,254],193,199,255,194,85,78)
oro=([189,192,194,196,233,234,216,217,218],193,219,15,232,189,224)

def sky(style,sx,sy,radius,hill=30,rough=6,city=False):
    global dusk,night,near,medium,far,sunx
    sunx=sx
    ramp,cloud,rim,sun,far,medium,near=style
    dusk=style in (sera,notte,alba)
    night=style==notte
    for y in range(H):
        f=y*(len(ramp)-1)/40
        k=min(len(ramp)-1,int(f))
        L(ramp[k],0,y,W,y)
        if k+1<len(ramp) and f-k>.67:
            for x in range(y%2,W,2): dot(ramp[k+1],x,y)
    if night:
        for i in range(60): dot(choice([194,197,43,11]),r(0,277),r(0,30))
    E(sun,sx,sy,radius,radius)
    if night: E(41,sx-4,sy-3,radius-1,radius-1)
    for i in range(12):
        x,y=r(-18,W),r(2,31)
        if abs(x-sx)<radius+8 and y<sy+4: continue
        scale=r(2,7)
        for j in range(5):
            a=x+r(-scale*2,scale*2)
            E(cloud,a,y-r(0,2),r(4,scale*3),r(1,scale//2+1))
        L(rim,x-3*scale,y+1,x+scale*3,y+1)
        L(rim if i%2 else cloud,x+scale,y+3,x+scale*4,y+3)
    for j in range(3):
        y=sy+radius//2+j*3
        L(ramp[min(len(ramp)-1,int(y*(len(ramp)-1)/40))],sx-radius+4,y,sx+radius+7,y)
    # Tre piani con profili indipendenti e striature sui versanti.
    for j,c in enumerate([far,medium,near]):
        phi=r(0,10)
        h=0
        for x in range(W):
            h=max(-3,min(3,h+r(-1,1)*.52))
            y=int(hill+j*6+h+rough*(sin(.028*x+phi)+.46*sin(.082*x+2*j)))
            L(c,x,y,x,69)
            if j==2 and r(0,2)==0: L(c+1,x,y-r(0,2),x,y+1)
        if j==1 and city:
            for _ in range(74):
                x=r(0,277);y=r(23,43);w=r(3,10)
                R(medium-1,x,y,x+w,47)
                R(medium,x,y,x+w//3,47)
                if r(0,4)==0:L(medium-1,x+2,y-5,x+2,y)
                for u in range(x+1,x+w,3):
                    for v in range(y+2,46,4):
                        if r(0,2)==1: L(213 if dusk else far,u,v,u+1,v)
    for t in range(r(2,6)):
        x=(sx+52+t*8)%260;y=11+r(-5,5)
        L(220 if not night else 194,x-2,y-1,x,y,x+2,y-1)

def sea(y=45):
    for h in range(y,H):
        L((184 if dusk else 53)+max(0,(67-h)//3),0,h,277,h)
        for _ in range(13):
            x=r(0,277)
            c=choice(([210,214,216,219] if not night else [193,198,45]) if abs(x-sunx)<r(3,22) else ([189,193,187] if dusk else [60,64,66]))
            L(c,x,h,x+r(1,10),h)

def forest(y=48):
    for g in range(2):
        for x in range(0,282,3):
            tree(x,y+g*6,r(3,10),238-g*2 if dusk else 76-g*2)
def tree(x,y,size,c=75):
    L(112,x,y,x,y-size*2,w=2)
    for i in range(6):
        u=x+r(-size,size);v=y-r(size,2*size)
        E(c,u,v,size,size*3//4)
        E(c+3,u-1,v-size//3,size-1,size//3)
        for _ in range(6):dot(c+7,u+r(-size,0),v-r(0,size//2))
def palm(x,y,lean=5,span=21,base=73,c=0):
    # Le fronde sono filamenti singoli disposti su un fusto arcuato.
    for b in range(y,base):
        a=x+int(lean*((b-y)/(base-y))**2)
        L(c,a,b,a+max(1,(b-y)//12),b)
        dot(117 if b%3==0 else 112,a-1,b)
    for s in [-1,1]:
        for q in range(5):
            dx=s*r(span*2//3,span+1)*(1-q*.14)
            dy=(q*-.32+.2)*span
            for i in range(19):
                t=i/18
                u=int(x+t*dx);v=int(y+t*dy+span*(.66*t*t-.40*t))
                L(c if q%2 else 236,u,v,u+s*r(0,2),v+r(1,max(2,span//5)))
                if i%3==0:dot(80,u,v)
def grass(y=61,left=0,right=278):
    for x in range(left,right):
        top=y+r(0,5)
        R(236,x,top,x,74)
        for _ in range(2):
            h=r(2,8)
            L(choice([73,75,78,239,243]),x,top+h,x+r(-4,4),top-h)
def flag(x,y,c=34):
    L(1,x,y,x,y+12)
    P(c,x+1,y,x+8,y+1,x+13,y,x+13,y+6,x+6,y+7,x+1,y+6)
    L(14,x+1,y+4,x+8,y+5,x+13,y+4)
    dot(21,x,y-1)
def road(y):
    R(139,0,y,278,70);L(152,0,y,278,y);L(149,0,y+1,278,y+1)
    streaks(0,y+2,274,67-y,75,[140,141,137],8)
    for i in range(-5,278,28):L(150,i,(y+70)//2,i+15,(y+70)//2)
def van(x,y,c=34):
    R(0,x,y-6,x+25,y-1);R(c,x,y-12,x+16,y-3)
    P(c,x+16,y-9,x+22,y-9,x+25,y-5,x+25,y-2,x+16,y-2)
    P(2,x+18,y-8,x+21,y-8,x+23,y-5,x+18,y-5)
    L(14,x,y-12,x+16,y-12);L(12,x,y-5,x+14,y-5)
    R(22,x+24,y-5,x+25,y-4)
    for k in [4,20]:E(0,x+k,y-1,2,2);dot(11,x+k,y-1)

def house(x,y,w,h,c=131,roof=157,arch=False):
    # Frontale illuminato, fianco in ombra e tetto con coppi.
    t=y-h;s=x+w//4
    R(114,x,t,x+w,y);R(c,x,t,x+w-(s-x),y)
    P(roof,x-3,t,x+3,t-6,x+w-5,t-6,x+w+3,t)
    P(roof-4,x+w-(s-x),t,x+w-5,t-6,x+w+3,t)
    for u in range(x+3,x+w-5,3):L(roof+1,u,t-5,u-2,t-1)
    L(112,x-2,t+1,x+w+1,t+1)
    for v in range(t+3,y-3,10):
        for u in range(x+2,x+w-5,6):
            if arch: E(113,u+1,v+2,2,2)
            R(113,u,v+2,u+3,min(y,v+7))
            R(22 if dusk and r(0,3)==1 else 185,u,v+2,u+2,min(y,v+6))
            L(133,u-1,v+7,u+3,v+7)
    R(112,x+3,y-6,x+6,y)
def village(x1,x2,y=52):
    for x in range(x1,x2,14): house(x,y+r(-3,4),r(15,27),r(8,15),choice([121,144,191,127,162]),choice([153,154,157]))
def railing(x1,x2,y,c=1):
    for k in range(x1,x2,6):L(c,k,y,k,y+13)
    for k in (0,5):L(c,x1,y+k,x2,y+k)
def steps(x,y,w):
    for i in range(4):
        L(147,x-i*2,y+2*i,x+w+i*2,y+2*i)
        L(115,x-i*2,y+2*i+1,x+w+i*2,y+2*i+1)
def pillars(x,y,n,h):
    R(115,x,y-h,x+n*7,y)
    for i in range(n):
        a=x+i*7
        R(130,a,y-h,a+3,y);L(135,a,y-h,a,y)
        R(132,a-1,y-h,a+4,y-h+2);R(128,a-1,y-2,a+4,y)
    for k in range(3):L([134,118,132][k],x-3,y-h-k-1,x+n*7,y-h-k-1)
def dome(x,y,a):
    pen.pieslice((x-a,y-a,x+a,y+a),180,360,185)
    for j in [a-3,a-6,a-8]:
        pen.pieslice((x-a,y-a,x+j,y+a),180,360,200-j//2)
    for k in [-8,-3,3,8]:L(187,x+k//2,y-a+1,x+k,y)
    R(133,x-2,y-a-3,x+2,y-a)
def tower(x,y,h):
    for k in range(h):
        w=int(1+k/h*7)
        L(168,x-w,y-h+k,x+w,y-h+k) if k%10==0 else None
        for j in (-1,1):dot(0,x+w*j,y-h+k)
    for k in range(0,h-8,8):
        w=int(1+(k+4)/h*7)
        L(171,x-w,y-h+k,x+w,y-h+k+8)
        L(171,x+w,y-h+k,x-w,y-h+k+8)
    L(0,x,y-h-5,x,y-h+1);dot(36,x,y-h-5)
def skiff(x,y,s,c=132):
    P(1,x-s,y,x+s,y,x+s-4,y+4,x-s+4,y+4)
    L(35,x-s+2,y+1,x+s-2,y+1)
    L(1,x,y-2*s,x,y)
    P(c,x-1,y-2*s+3,x-1,y-2,x-s+1,y-2)
    P(c-6,x+2,y-s-3,x+s-2,y-2,x+2,y-2)
    L(190,x-s+1,y+6,x+s-4,y+6)
def ship(x,y):
    P(1,x,y,x+86,y,x+77,y+10,x+12,y+10)
    L(34,x+10,y+8,x+77,y+8,w=2); R(133,x+12,y-11,x+26,y)
    R(187,x+10,y-10,x+26,y-8)
    R(167,x+15,y-16,x+18,y-12);R(34,x+15,y-16,x+18,y-15)
    for i in range(4):
        for j in range(2):
            a=x+29+i*12;b=y-j*6
            R([154,44,124,186,35][(i+j)%5],a,b-5,a+10,b-1)
            for k in range(1,11,3):L(113,a+k,b-5,a+k,b-2)
def cable(x,y,end,v):
    for t in [0,4]:
        points=[]
        for i in range(33):
            f=i/32;points.extend([int(x+f*(end-x)),int(y+t+f*(v-y)+sin(pi*f)*8)])
        L(0,*points)
def church(x,y,double=True):
    house(x-25,y,54,23,131,157,True)
    P(132,x-17,y-23,x,y-34,x+17,y-23)
    E(113,x,y-26,3,3);E(46,x,y-26,2,2)
    E(115,x,y-11,6,6);R(114,x-6,y-11,x+6,y)
    for u in ([x-25,x+24] if double else [x-25]):
        R(127,u-6,y-37,u+6,y)
        R(134,u-5,y-37,u+2,y)
        E(113,u,y-34,2,3);R(115,u-2,y-34,u+2,y-31)
        L(112,u-6,y-29,u+6,y-29)
        P(155,u-7,y-38,u,y-49,u+7,y-38)
        L(1,u,y-53,u,y-48);L(1,u-2,y-51,u+2,y-51)
def mill(x,y):
    P(126,x-8,y,x-4,y-24,x+4,y-24,x+9,y)
    P(115,x+3,y-24,x+4,y-24,x+9,y,x+2,y)
    P(154,x-6,y-24,x,y-31,x+6,y-24)
    R(1,x-2,y-8,x+1,y)
    for i in range(4):
        a=.48+i*pi*.5
        u,v=int(21*cos(a)),int(21*sin(a))
        L(112,x,y-23,x+u,y-23+v,w=2)
        L(132,x+u//3,y-23+v//3,x+u,y-23+v,w=3)
    E(113,x,y-23,2,2)

def fields(y,focus,muted=False):
    for k in range(y,70):
        L((91 if muted else 244)+(68-k)//5,0,k,277,k)
    for i in range(-400,600,26):
        a=(i-focus)//6+focus
        P(79 if muted else 239,a,y,i,69,i+12,69)
        L(107 if muted else 251,a+1,y,i+13,69)
    streaks(0,y,276,68-y,100,[242,247,251],2)
def pylons(x1,x2,y=17):
    for x in (x1,x2):
        R(113,x-1,y-3,x+1,70)
        for k in (0,5): L(0,x-6,y+k,x+6,y+k)
    cable(x1,y,x2,y)
def mast(x,y,h):
    R(1,x,y-h,x+2,y)
    for k in range(y-h,y,9):R(33,x,k,x+2,min(y,k+4))
    dot(21,x+1,y-h-1)
def plant(x,y,h):
    R(169,x,y-h,x+11,y)
    R(175,x+2,y-h,x+5,y)
    for i in range(y-h,y,7):L(137,x-2,i,x+13,i)
    L(168,x-2,y-h,x-2,y);L(168,x+11,y-h,x+11,y)
    for k in [3,6,9]:L(0,x+k,y-h-3,x+k,y-h)
    L(178,x-2,y-h-3,x+11,y-h-3)
    for i in range(3):dot(213,x+1,y-i*8-2)
def quay(x1,x2,y):
    R(112,x1,y,x2,y+4);L(147,x1,y,x2,y)
    for k in range(x1,x2,16):R(0,k,y-3,k+3,y+10)
def truck(x,y):
    R(113,x,y-10,x+43,y-3)
    R(21,x+32,y-15,x+43,y-4);R(156,x+30,y-4,x+46,y)
    for i in range(3):
        for j in range(2):
            R(119,x+i*10,y-10-j*7,x+i*10+8,y-5-j*7)
            L(130,x+i*10,y-10-j*7,x+i*10+8,y-10-j*7)
    R(184,x+34,y-13,x+42,y-10);R(0,x,y-3,x+46,y)
    for i in [3,10,37]:E(1,x+i,y,3,3);dot(12,x+i,y)

def scena(id):
    if id==0:  # Santa Helena, portico nazionale sul lungomare.
        sky(sera,203,22,17,34,4,True); sea(46)
        village(-9,57,51)
        R(114,24,53,169,61);L(135,24,54,170,54)
        pillars(44,55,14,20)
        R(130,78,24,109,32)
        for a in range(80,109,4):R(114,a,25,a+1,29)
        dome(93,24,14);flag(93,1)
        P(116,64,33,93,20,122,33);P(134,69,32,93,22,117,32)
        E(21,93,28,3,3)
        steps(41,55,102);skiff(228,54,7)
        palm(15,9,10,25);palm(261,15,-9,22);palm(244,35,-4,14)
        grass(65,0,178);grass(61,241,278);railing(0,177,62)
    elif id==1:  # Carrillos, Consiglio, ospedale e piazza.
        sky(giorno,84,21,13,28,5,True)
        village(0,278,56)
        house(96,55,103,23,129,156,True);house(119,54,45,34,133,156,True)
        E(116,136,25,5,5);E(14,136,25,4,4);L(116,136,22,136,25,138,26)
        steps(97,53,88);flag(136,4,34)
        house(19,55,43,20,134,188);R(14,28,28,39,39);R(34,30,32,37,34);R(34,33,29,35,37)
        road(60);van(51,64,133);R(35,58,53,60,59);L(35,56,56,62,56,w=2)
        for x in (10,83,205,256): tree(x,57,10)
        palm(232,7,9,25);grass(66)
    elif id==2:  # Viadotto di Iguala
        sky(alba,210,29,16,24,9);forest(54)
        R(112,0,36,278,70)
        for x in range(0,289,34):
            E(78,x+15,54,13,15);R(77,x+2,54,x+28,70)
            pen.arc((x,38,x+30,70),180,360,127)
        L(148,0,36,278,36);L(138,0,34,278,34)
        for x in (54,88,122,156):
            R(154,x,25,x+32,33);R(204,x,24,x+31,25)
            for u in range(x+2,x+31,5):R(216,u,27,u+2,30)
            L(0,x,33,x+33,33)
        for x in range(5,280,53):L(169,x,19,x,36)
        L(0,0,19,278,19);tree(4,66,23);tree(262,76,15);grass(66)
    elif id==3:  # Morelos, invaso e cinque paratoie.
        sky(verde,49,12,10,18,8);forest(45);sea(42)
        P(139,53,31,230,31,249,58,38,58)
        L(151,50,30,232,30,w=2);railing(52,229,26,137)
        for x in range(63,225,32):
            R(137,x,34,x+22,54);R(177,x+1,34,x+20,39)
            P(66,x+2,39,x+19,39,x+26,57,x-4,57)
            for k in range(3,19,4):L(71,x+k,39,x+k+r(-6,6),59)
            streaks(x-4,55,27,6,25,[69,70,71,198])
        house(182,29,40,9,149,154);tower(34,50,41);cable(34,14,112,25)
        grass(60,0,49);grass(58,228,278)
    elif id in (4,5):  # Polo chimico e terminale di carico.
        sky(oro if id==4 else notte,202 if id==4 else 54,16,11,34,4,True);sea(48)
        if id==4:
            for x in (7,44,81):
                R(174,x,27,x+32,49);R(180,x+5,28,x+16,49);E(182,x+16,27,16,3)
                for k in (32,43):L(156,x,k,x+32,k)
            for x in (132,141,177):mast(x,43,r(25,36))
            plant(119,48,30);plant(148,48,37);plant(163,48,18)
            quay(0,190,49);ship(191,55);grass(60,0,126)
        else:
            for x in (169,201,240,217,190,255):plant(x,51,r(15,37))
            for x in (110,133):tower(x,54,37)
            for x in (110,133):
                P(206,x-5,10,x-14,4,x-2,6,x+2,10,x,13)
                L(215,x-9,6,x-3,9,x,12,w=2);dot(219,x,12)
            for k in (26,34,42):L(137,105,k,274,k,w=2)
            streaks(114,33,141,16,85,[21,36,15,66],1)
            quay(75,278,51);ship(-9,53);railing(160,278,60)
    elif id==6:  # Sede del rivale con insegne blu e antenna.
        sky(alba,55,20,15,26,5);forest(50)
        house(115,56,96,23,125,155,True)
        house(130,55,56,32,130,158,True)
        for a in [120,140,159,187]:
            R(42,a,34,a+7,49);L(46,a,35,a+7,35);dot(15,a+4,41)
        flag(149,6,44);tower(88,56,48);cable(88,18,119,30)
        road(56);van(75,61,44);van(170,64,133)
        tree(228,61,17);tree(33,59,13);palm(246,15,-6);palm(12,9,9,24)
        grass(67);railing(196,278,60)
    elif id==7:
        sky(sera,79,25,17,39,3,True);sea(43)
        for x in (164,205,250):
            P(112,x-13,48,x-3,28,x-3,12,x+6,12,x+6,29,x+17,48,x+10,48,x,33,x-7,48)
            R(154,x-43,17,x+13,20)
            L(0,x-42,17,x+1,10,x+16,17);L(0,x-37,20,x-37,32)
            R(221,x-40,31,x-34,34)
        ship(40,47);quay(143,278,50)
        for x in range(149,270,16):R(choice([124,34,43,175]),x,42,x+14,48)
        palm(10,12,8);grass(60,0,58);railing(200,277,61)
    elif id in (8,14):
        sky(oro if id==8 else notte,188 if id==8 else 67,14,12,32,6,True)
        village(-8,278,59);road(58)
        church(86 if id==8 else 187,57,id==8)
        if id==8:
            tree(138,62,9);tree(29,60,13);van(174,65,21)
            for x in [220,258]:palm(x,14,8)
        else:
            for x in [53,99,240]:
                E(118,x,31,6,6);E(214,x,31,4,4);L(1,x,32,x,62,w=2);R(15,x-1,29,x+1,33)
                L(121,x-3,64,x+6,64)
            tree(11,54,22);railing(0,144,61)
    elif id==9:
        sky(giorno,141,18,11,33,4);sea(44)
        for x in (20,64,107,225):skiff(x,r(47,54),r(8,15),r(130,134))
        quay(139,278,55);house(160,54,51,17,128,157)
        for x in (116,210):
            for k in range(7):
                a=x+k*6
                P(35 if k%2 else 135,a,42,a+6,42,a+10,50,a+4,50)
            L(112,x+4,50,x+4,63);L(112,x+44,50,x+44,64)
            R(121,x+1,57,x+46,64)
        palm(258,7,-7,26);railing(0,80,62)
    elif id in (10,15,18):
        sky([giorno,sera,oro][[10,15,18].index(id)],197,23,14,28,9)
        fields(43,74 if id==10 else 196,id==15)
        if id==10:
            P(119,10,39,62,11,106,11,136,40);P(125,20,38,62,11,85,11,65,18,61,30)
            L(131,61,11,104,11);forest(51)
            for x in (148,167):
                R(176,x,26,x+15,52);E(181,x+7,26,8,4)
                L(140,x+9,29,x+9,52,w=3)
            house(177,52,43,12,158,152);grass(64)
        elif id==15:
            house(13,50,68,17,190,154);house(97,49,52,18,122,152)
            pylons(51,177);road(54);truck(121,62);palm(253,10,-7,26);grass(65)
        else:
            house(116,43,41,20,128,155,True);house(150,43,25,12,130,157)
            for x in [103,111,183,187]:
                E(77,x,29,3,15);L(112,x,36,x,46)
            for x in range(0,290,27):L(114,x,57,x+1,69,w=2)
            L(113,0,60,278,60);grass(68);tree(4,63,23)
    elif id==11:
        sky(verde,51,14,12,28,7);forest(47);sea(41)
        for x in range(-5,300,42):
            R(138,x,39,x+5,53)
            L(154,x,38,x+21,13,x+42,38,w=2)
            L(118,x+21,14,x+21,38,w=2)
        L(118,0,13,278,13,w=2);L(1,0,39,278,39,w=3)
        van(138,36,34);skiff(75,59,8);palm(19,23,7);grass(62,0,65);grass(61,203,278)
    elif id==12:
        sky(giorno,234,15,12,30,5);forest(54)
        house(9,53,150,26,132,156,True);house(144,54,54,14,125,155)
        R(123,0,54,277,69);L(133,0,58,277,58);pen.ellipse((140,57,197,67),outline=134)
        R(1,218,23,220,60);R(12,205,19,224,31);R(35,208,23,219,28)
        L(1,205,32,216,32);L(14,207,33,209,38,213,38,215,33)
        E(158,174,60,3,3);tree(257,61,15);flag(81,8);grass(67)
    elif id==13:
        sky(verde,112,28,15,25,9);forest(42);sea(41)
        for k in range(5):L(82,0,43+k*6,110+k*25,41+k*5,278,44+k*5,w=2)
        for x in (139,176,206):
            for f in [5,14,24]:L(113,x+f,42,x+f,53,w=2)
            house(x,45,30,14,124,119)
        palm(230,19,-6,16);palm(39,7,6,25);grass(60,0,66);grass(65)
    elif id in (16,21):
        sky(verde if id==16 else oro,135,18,12,24,8)
        forest(46);sea(45)
        if id==16:
            for x in [79,102,118,141]:
                R(66,x,22,x+18,51)
                for _ in range(14):
                    u=x+r(0,18);L(choice([67,69,70,199]),u,r(20,37),u,53)
                streaks(x-5,50,20,7,28,[15,69,70,71,199])
        else:
            P(0,89,55,153,55,143,60,100,60);L(127,96,56,148,56)
            for x in (108,124,140):
                E(112,x,46,2,2);R(153,x-2,49,x+2,54);L(116,x-5,48,x+8,63,w=2)
        for x in (0,24,45,195,220,238,270):tree(x,60,r(10,21))
        palm(16,3,11,33);palm(251,10,-7,32)
        for x in range(0,278,4):
            if x<81 or x>170: L(236,x,0,x+r(-2,3),r(0,19))
        grass(64)
    elif id==17:
        sky(alba,159,21,16,31,5);fields(41,155)
        village(120,184,47)
        for x,y in [(56,54),(103,49),(218,61)]:mill(x,y)
        grass(64);railing(7,157,60,113)
    elif id==19:
        sky(notte,227,14,10,32,4,True);village(0,278,56);road(55)
        R(222,28,20,126,56);R(137,45,15,108,52);R(220,51,36,103,54)
        for k in [0,5,10]:
            L(36,46,17+k,107,17+k);L(214,32,22+k,43,22+k);L(214,110,22+k,124,22+k)
        R(208,19,32,133,39);R(215,20,33,132,37)
        for x in range(24,130,6):dot(15,x,35)
        for x in range(53,99,12):R(118,x,41,x+7,52);L(22,x,41,x+7,41)
        R(43,139,39,214,58);L(15,140,39,211,39);R(36,139,51,214,54)
        for x in range(142,213,8):R(215,x,41,x+5,48)
        for x in (152,200):E(0,x,58,4,4);dot(12,x,58)
        palm(251,6,-6,23);railing(0,101,61)
    elif id in (20,22):
        sky(sera if id==20 else notte,60,13,12,32,7)
        if id==20:
            P(222,26,58,81,39,133,10,153,10,208,40,265,54)
            P(204,45,56,133,10,151,10,129,19,119,28,107,29,96,39)
            L(214,130,11,153,11);L(210,144,11,164,29,190,40)
            for k in range(4):E(225,144+4*k,7-k*3,5+k,3)
            forest(67);grass(62)
        else:
            P(169,0,70,100,45,193,35,277,57,277,70)
            E(175,168,34,21,21);E(181,163,32,16,18)
            P(1,173,12,180,16,164,36,156,36)
            R(142,144,34,192,50);R(177,145,35,180,48)
            L(167,142,36,195,36);R(113,156,42,161,49)
            tower(226,49,34);house(87,51,42,9,143,140)
            for x in (67,82,94,105,117):dot(216,x,r(53,57))
            grass(64)
    elif id==23:
        sky(alba,182,24,15,36,4);sea(44)
        for x in (0,39,76):
            for i in range(4):R(113,x+i*10,44,x+i*10+2,59)
            house(x,48,37,14,choice([191,159,126]),156)
        for x,s in [(146,11),(201,18),(239,8)]:skiff(x,r(53,61),s)
        quay(0,107,57);palm(17,5,10,28);grass(62,0,45)
    elif id==24:  # Palazzo. Alte mura, torri, salone sopraelevato e vessilli.
        sky(oro,52,17,15,30,5,True);forest(58)
        house(60,55,166,23,125,154,True)
        for x in (62,191):
            house(x,55,25,34,129,155,True);flag(x+10,3)
            R(34,x+6,30,x+12,48);E(21,x+9,36,2,2)
        R(118,101,21,174,50);R(132,106,16,170,24)
        for x in range(110,166,8):R(112,x,17,x+3,23)
        P(117,101,16,138,6,175,16);P(134,105,15,138,8,171,15)
        E(21,138,12,2,2);pillars(109,52,9,24);steps(104,52,65)
        for x in (100,169):R(34,x,26,x+6,47);E(22,x+3,32,2,2)
        road(61);van(180,63,171)
        palm(33,17,12,22);palm(253,8,-11,28)
        railing(0,104,59);railing(167,278,59)
        grass(64,0,83);grass(65,220,278)
    else:
        sky(sera,181,23,17,41,3);sea(42)
        P(221,0,44,70,31,89,34,158,65,0,70)
        house(14,42,44,11,129,156)
        P(135,54,42,59,13,69,13,76,42);P(118,68,14,70,14,76,42,68,42)
        for y in (18,29):R(35,58,y,70,y+4)
        R(1,54,11,74,14);R(216,59,5,69,10);P(112,56,5,64,0,72,5)
        for x in (58,63,69):L(0,x,5,x,11)
        skiff(223,53,10);grass(54,0,121)
        for x in range(98,147,7):E(137,x,r(57,66),r(2,7),r(2,5))

# Ogni centro ha un generatore casuale separato. Ridisegnarne uno non altera gli altri.
board=Image.new("P",(882,834),1)
board.putpalette(pal); bp=ImageDraw.Draw(board)
font=ImageFont.truetype('/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf',11)
bp.fontmode="1"
for id,name in enumerate(centri):
    gen=Random(1994+id*4181)
    r,choice=gen.randint,gen.choice
    frame=Image.new("P",(W,H));frame.putpalette(pal);pen=ImageDraw.Draw(frame)
    scena(id)
    (arte/f'luogo{id}.idx').write_bytes(frame.tobytes())
    x,y=12+(id%3)*290,7+(id//3)*92
    bp.text((x,y),f'{id:02d}   {name}',font=font,fill=14)
    board.paste(frame,(x,y+15))
bp.text((592,759),'SAO MADRIGAL',font=font,fill=21)
bp.text((592,779),'26 CENTRI   /   278 × 70 PX',font=font,fill=11)
bp.text((592,799),'MELCHIOR    ·    CI-07',font=font,fill=27)
Path('docs').mkdir(exist_ok=True)
board.save('docs/VEDUTE.png')
