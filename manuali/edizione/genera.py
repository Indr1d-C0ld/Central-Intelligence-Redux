"""Impaginazione e controllo delle guide dal testo e dalle schermate della build."""
import sys, subprocess, tempfile
from pathlib import Path
from html import escape
from reportlab.pdfgen.canvas import Canvas
from reportlab.lib.colors import HexColor
from reportlab.lib.utils import ImageReader
from reportlab.lib.pagesizes import A4
from reportlab.pdfbase import pdfmetrics
from reportlab.lib.styles import ParagraphStyle
from reportlab.platypus import Paragraph
from pypdf import PdfReader

ROOT=Path(__file__).resolve().parent
EXE=Path(sys.argv[1]).resolve() if len(sys.argv)>1 else ROOT.parents[1]/'build/cintel'
# Caratteri PDF Base 14. Il lettore sceglie i disegni locali dei glifi.
W,H=A4
ink='#102E39'; teal='#096659'; gold='#F3BB63'; clay='#8A4B18'; white='#FFFDF6'; light='#E3ECE6'
def color(s):return HexColor(s)

def produce(lang,tmp):
    en=lang=='en'
    path=ROOT/f'Sao-Madrigal-{lang.upper()}.pdf'
    pages=(ROOT/f'{lang}.txt').read_text(encoding='UTF-8').replace('−','-').strip().split('\n---\n')
    if len(pages)!=54:raise ValueError('Attese 54 pagine')
    for number in (18, 22, 24, 28, 32, 36, 40, 44, 48, 52):
        lines=pages[number-1].splitlines()
        table=[s for s in lines if s.startswith('|')]
        if not table or any(s.startswith('@') for s in lines):
            raise ValueError(f'A pagina {number} sono richiesti testo e tabella senza immagini')
        if number in (28, 32, 36, 40, 44, 48, 52) and any(row.count('|')!=3 for row in table):
            raise ValueError(f'Attese tre colonne per la tabella di pagina {number}')
    if 'docs/SOLIDARIETA.md' not in pages[31]:
        raise ValueError('Riferimento allo studio sul mutuo aiuto mancante a pagina 32')
    if 'docs/ASSISTENZA.md' not in pages[35]:
        raise ValueError('Riferimento allo studio sui turni mancante a pagina 36')
    if 'docs/MEDIAZIONE.md' not in pages[39]:
        raise ValueError('Riferimento allo studio sulla mediazione mancante a pagina 40')
    if 'docs/OSPITI.md' not in pages[43]:
        raise ValueError('Riferimento allo studio sui soccorsi mancante a pagina 44')
    if 'docs/SOSTEGNO.md' not in pages[47]:
        raise ValueError('Riferimento allo studio sul sostegno mancante a pagina 48')
    if 'docs/DURATA.md' not in pages[51]:
        raise ValueError('Riferimento allo studio sulla durata mancante a pagina 52')
    # Le pagine 47 e 51 collegano la regola e lo studio sui 32 semi.
    related={34:[35], 35:[36], 36:[35], 39:[40], 40:[39], 42:[43], 43:[44],
             44:[43], 45:[43], 46:[42], 47:[46,48], 48:[47], 49:[37], 50:[49,51], 51:[50,52], 52:[51], 53:[5,54], 54:[53]}
    captures={16:'15-legami',17:'16-percorsi',19:'17-nucleo',20:'18-separazioni',21:'19-previsione',23:'20-continuita',25:'17-ascolto',26:'18-provenienza',27:'19-traccia',29:'20-giornata',30:'18-mutuo',31:'19-richieste',33:'21-lavoro',34:'22-turni',35:'23-confronto',37:'24-governo',38:'25-passaggi',39:'26-risposta',41:'27-movimenti',42:'28-ospitalita',43:'29-soccorsi',45:'30-rientri',46:'31-carico',47:'32-sostegno',49:'33-consigli',50:'34-rinvio',51:'35-durata',53:'36-fonti',54:'37-bollettino'}
    for number,name in captures.items():
        images=[line[1:].split('|',1)[0] for line in pages[number-1].splitlines() if line.startswith('@')]
        if images!=[name]:raise ValueError(f'Attesa {name} a pagina {number}')
    for key in ('SAO_2','SAO_3','SAO_4','SAO_5','SAO_6','SAO_7','SAO_8','SAO_9','SAO_10','SAO_11','SAO_12','SAO_13','SAO_14','bulletin=1','review=1','host_load=1','contacts=1','scenari/legami.cfg','scenari/crisi.cfg'):
        if not any(key in p for p in pages):raise ValueError('Riferimento mancante '+key)
    titles=[p.splitlines()[0] for p in pages]
    gallery=tmp/lang
    bulletin=tmp/f'{lang}-bollettino'
    ties=tmp/f'{lang}-legami'
    households=tmp/f'{lang}-nuclei'
    deployment=tmp/f'{lang}-presidi'
    mutual=tmp/f'{lang}-mutuo'
    shifts=tmp/f'{lang}-turni'
    review=tmp/f'{lang}-rinvio'
    hosting=tmp/f'{lang}-ospitalita'
    load=tmp/f'{lang}-carico'
    origins=tmp/f'{lang}-provenienza'
    def scenario(file):
        source=ROOT.parents[1]/'scenari'/file
        return source if source.is_file() else EXE.parent/'scenari'/file
    sources={'15-legami':ties,'16-percorsi':ties,'17-ascolto':ties,'18-provenienza':origins,'19-traccia':origins,'20-giornata':origins,'21-lavoro':origins,'22-turni':shifts,'23-confronto':shifts,'24-governo':shifts,'33-consigli':shifts,'34-rinvio':review,'35-durata':review,'36-fonti':gallery,'37-bollettino':bulletin,'25-passaggi':shifts,'26-risposta':shifts,'27-movimenti':shifts,'28-ospitalita':hosting,'29-soccorsi':hosting,'30-rientri':hosting,'31-carico':load,'32-sostegno':load,'18-mutuo':mutual,'19-richieste':mutual,'17-nucleo':households,'18-separazioni':households,'19-previsione':households,'20-continuita':deployment}
    for target,options,expected in [(gallery,[],15),
                                    (bulletin,['--scenario',scenario('bollettino.cfg'),'--seed','1994'],15),
                                    (ties,['--scenario',scenario('legami.cfg')],17),
                                    (mutual,['--scenario',scenario('mutuo.cfg')],19),
                                    (shifts,['--scenario',scenario('turni.cfg')],28),
                                    (review,['--scenario',scenario('rinvio.cfg')],30),
                                    (load,['--scenario',scenario('carico.cfg'),'--seed','1994'],24),
                                    (hosting,['--scenario',scenario('ospitalita.cfg'),'--seed','1994'],22),
                                    (origins,['--scenario',scenario('provenienza.cfg')],21),
                                    (households,['--scenario',scenario('nuclei.cfg')],19),
                                    (deployment,['--scenario',scenario('presidi.cfg'),'--seed','1994'],21)]:
        subprocess.run([EXE,'--lang',lang,'--gallery',target,'--data',f'data-{target.name}',*options],cwd=tmp,check=True)
        if len(list(target.glob('*.bmp')))!=expected:
            raise ValueError(f'Numero di schermate inatteso in {target}')
    if not (deployment/'21-lettura.bmp').is_file():raise ValueError('Schermata assente 21-lettura')
    for name in captures.values():
        if not (sources[name]/(name+'.bmp')).is_file():raise ValueError('Schermata assente '+name)
    c=Canvas(str(path),pagesize=A4,invariant=1,lang='en-GB' if en else 'it-IT')
    c.setTitle('Central Intelligence Redux | Sao Madrigal | '+titles[0])
    c.setAuthor('Melchior')
    def rect(x,y,w,h,fill):
        c.setFillColor(color(fill));c.rect(x,y,w,h,fill=1,stroke=0)
    def label(x,y,s,font='Helvetica',size=11,fill=ink,align=False):
        c.setFillColor(color(fill));c.setFont(font,size)
        (c.drawRightString if align else c.drawString)(x,y,s)
    def para(s,width,font='Helvetica',size=10.95,leading=14.7,fill=ink):
        p=Paragraph(escape(s),ParagraphStyle('copy',fontName=font,fontSize=size,leading=leading,textColor=color(fill)))
        _,height=p.wrap(width,H);return p,height
    def screenshot(name,x,y,width):
        h=width*9/16
        rect(x-3,y-h-3,width+6,h+6,ink)
        source=sources.get(name,gallery)
        c.drawImage(ImageReader(str(source/(name+'.bmp'))),x,y-h,width,h)
        return y-h
    def dest(i):return f'page-{i}'
    for n,page in enumerate(pages,1):
        content=page.splitlines()
        title=content[0];lines=content[1:]
        c.bookmarkPage(dest(n));c.addOutlineEntry(title,dest(n),0)
        if n==1:
            rect(0,0,W,H,ink)
            rect(44,H-66,61,6,gold)
            label(44,H-100,'M E L C H I O R    /    '+lang.upper(),'Courier',12,gold)
            label(42,H-164,'CENTRAL INTELLIGENCE','Helvetica-Bold',36,white)
            label(44,H-201,'SAO MADRIGAL','Helvetica-Bold',24,gold)
            bottom=screenshot('01-carta',44,H-249,W-88)
            label(44,bottom-62,title,'Helvetica-Bold',25,white)
            p,h=para(lines[0],W-117,'Helvetica',14,20,white);p.drawOn(c,44,bottom-85-h)
            label(44,61,lines[1],'Courier',9.4,gold)
            c.showPage();continue
        rect(0,0,W,H,white)
        rect(0,H-15,W,15,ink)
        label(44,H-48,'CENTRAL INTELLIGENCE     /     SAO MADRIGAL','Courier',9,teal)
        label(W-44,H-48,lang.upper()+'    /    '+str(n).zfill(2),'Courier',9,teal,True)
        label(43,H-93,title,'Helvetica-Bold',26)
        assert pdfmetrics.stringWidth(title,'Helvetica-Bold',26)<W-86,title
        rect(44,47,W-88,1,light)
        label(44,28,titles[0]+'    /    SAO_3 + SAO_5–SAO_14','Courier',8,teal)
        label(W-44,28,('Contents' if en else 'Indice')+'    '+str(n).zfill(2)+' / '+str(len(pages)),'Courier',8.4,teal,True)
        c.linkRect('',dest(2),(W-190,20,W-39,45),relative=0,thickness=0)
        y=H-118
        if n==2:
            # Due colonne di 26 voci. Il lettore percorre prima la colonna
            # di sinistra e poi quella di destra, anche seguendo i link con Tab.
            rows=(len(titles)-1)//2
            gutter=10
            width=(W-88-gutter)/2
            step=19.8
            for i,t in enumerate(titles[2:],3):
                col,row=divmod(i-3,rows)
                left=44+col*(width+gutter)
                bottom=y-(row+1)*step
                rect(left,bottom,width,step,light if row%2==0 else '#F4F4ED')
                label(left+8,bottom+8.6,str(i).zfill(2),'Courier',9.8,teal)
                assert pdfmetrics.stringWidth(t,'Helvetica-Bold',10.9)<=width-36,t
                label(left+29,bottom+8.6,t,'Helvetica-Bold',10.9)
                c.linkRect('',dest(i),(left,bottom,left+width,bottom+step),relative=0,thickness=0)
            y-=rows*step+6
        bands=0
        for line in lines:
            if not line:continue
            if line.startswith('@'):
                name,caption=line[1:].split('|',1)
                y=screenshot(name,56,y,W-112)
                label(56,y-18,caption,'Helvetica-Bold',9,teal)
                assert pdfmetrics.stringWidth(caption,'Helvetica-Bold',9)<W-112,caption
                y-=34
            elif line.startswith('#'):
                y-=22;label(44,y,line[1:],'Helvetica-Bold',14,teal);y-=8
            elif line.startswith('$'):
                size=9
                while pdfmetrics.stringWidth(line[1:],'Courier',size)>W-108:size-=.2
                assert size>7
                rect(44,y-21,W-88,21,ink);label(53,y-14,line[1:],'Courier',size,white);y-=23
            elif line.startswith('|'):
                cells=line[1:].split('|')
                widths={2:[141,W-229],3:[139,89,W-316],4:[56,196,56,W-396]}[len(cells)]
                # Negli studi finali entrambi i piani occupano una colonna
                # numerica. Le unità restano nella prima, accanto alla misura.
                if n in (48,52):
                    widths=[246,127,W-461]
                assert abs(sum(widths)-(W-88))<.1
                row=[para(s,w-16,'Helvetica-Bold' if i==0 or len(cells)==4 and i==2 else 'Helvetica',10.0,12.7,teal if not i else ink)
                    for i,(w,s) in enumerate(zip(widths,cells))]
                height=max(h for _,h in row)+10
                rect(44,y-height,W-88,height,light if bands%2==0 else '#F4F4ED')
                bands+=1;x=44
                for (p,h),w in zip(row,widths):p.drawOn(c,x+8,y-h-5);x+=w
                y-=height+1
            elif line.startswith('!'):
                p,h=para(line[1:],W-119,'Helvetica-Bold',10.8,14.4,ink)
                rect(44,y-h-21,W-88,h+15,'#F9E8C9');rect(44,y-h-21,4,h+15,clay)
                p.drawOn(c,57,y-h-13);y-=h+29
            else:
                p,h=para(line,W-88);p.drawOn(c,44,y-h);y-=h+8
        # Destinazioni PDF interne, disponibili anche senza rete e senza altri file.
        if n in related:
            y-=19
            x=44
            for target in related[n]:
                caption=('See page ' if en else 'Vedi pagina ')+str(target)+'    /    '+titles[target-1]
                size=pdfmetrics.stringWidth(caption,'Helvetica-Bold',10)
                assert x+size<W-44,caption
                label(x,y,caption,'Helvetica-Bold',10,teal)
                c.linkRect('',dest(target),(x,y-3,x+size,y+10),relative=0,thickness=0)
                x+=size+30
        print(lang,n,'bottom',round(y),title)
        if y<50:raise RuntimeError('overflow '+title)
        c.showPage()
    c.save()
    doc=PdfReader(path)
    if len(doc.pages)!=len(pages) or len(doc.outline)!=len(pages):
        raise ValueError('Numero di pagine o segnalibri errato')
    if doc.root_object.get('/Lang') != ('en-GB' if en else 'it-IT'):
        raise ValueError('Lingua del documento errata')
    ids=[p.indirect_reference.idnum for p in doc.pages]
    for i,p in enumerate(doc.pages):
        for ref in p['/Resources']['/Font'].values():
            font=ref.get_object()
            if font['/BaseFont'] not in ('/Helvetica','/Helvetica-Bold','/Courier') or '/FontDescriptor' in font:
                raise ValueError('Carattere esterno alle famiglie standard PDF')
        if titles[i] not in p.extract_text() or doc.get_destination_page_number(doc.outline[i])!=i:
            raise ValueError(f'Titolo o segnalibro errato a pagina {i+1}')
        links=[a.get_object()['/Dest'][0].idnum for a in p.get('/Annots',[])]
        expected=[] if i==0 else [ids[1]]
        if i==1:expected.extend(ids[2:])
        expected.extend(ids[target-1] for target in related.get(i+1, []))
        if links!=expected:raise ValueError(f'Collegamenti errati a pagina {i+1}')
    return len(pages)

with tempfile.TemporaryDirectory() as d:
    italian=produce('it',Path(d))
    english=produce('en',Path(d))
    if italian!=english:raise RuntimeError('Guide non allineate')
