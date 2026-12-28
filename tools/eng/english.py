#!/usr/bin/env python3
"""english.py [OUT]: the English pictures. Every text of the game is a picture (TIM) in RUDATA.BIN; this draws the English words into copies of them, at the same place and size, and writes the
sectors that changed to OUT (symbian/data/eng.bin): "ENG1", count, first sectors' numbers (u16, counted from the start of RUDATA.BIN), padded to 2048; how many numbers of the program change, address (u32) and value (u16) of each, padded to 2048; then the sectors. It holds parts of the game's pictures: never publish it."""
import sys,struct
from draw import *
import font
R=[(font.A,0),(font.B,0)]; BD=None; S=[(font.C,0),(font.D,0)]
def rows(i,x,w,y0,dy,lines,al='c',top=3,fonts=BD,clearw=None,**k):
    p=Pic(i)
    for n,t in enumerate(lines):
        if t is None: continue
        p.clear(x,y0+n*dy,w,dy); p.text(x,y0+n*dy+top,w,t,al,fonts=fonts,**k)
    p.done()
# ---- title menu
rows(197,0,136,0,20,['OPTION MODE','1P CHALLENGE MODE','1P BATTLE MODE','2P BATTLE MODE','CARD GET MODE','CARD GALLERY MODE','OPTION MODE'])
# ---- the lines of help that run along the bottom: the buttons' pictures stay, the words between them are new
def strip(i,parts,dots):
    """parts: (left, right end of the button's picture, words, where the next thing begins)"""
    p=Pic(i); keep=[(a,b) for a,b,_,_ in parts]; o=p.orig
    p.clear(0,0,p.w,p.h)
    for a,b in keep:
        for y in range(p.h):
            for x in range(a,b+1): p.v[y*p.w+x]=o[y*p.w+x]
    def dot(a,b):
        for x in range(a-a%5+5,b-2,5):
            for y in (11,12): p.v[y*p.w+x]=p.white; p.v[y*p.w+x+1]=p.white
    if dots and parts: dot(0,parts[0][0]-2)
    for a,b,t,e in parts:
        _,n=p.text(b+4,2,e-b-6,t,'l',fonts=[(font.A,1),(font.A,0),(font.B,0)])
        if dots: dot(b+4+n+4,e-3)
    p.done()
strip(257,[(133,146,'OK',228),(231,245,'CANCEL',399)],0)
strip(259,[(15,45,'TITLE',399)],0); strip(260,[(15,45,'TITLE',130),(133,146,'OK',399)],0)
strip(261,[(20,50,'TITLE',142),(144,154,'START / SELECT',267),(270,280,'CARD GALLERY MODE',399)],1)
strip(278,[(20,50,'TITLE',208),(211,222,'CARD GALLERY MODE',399)],1)
strip(262,[(22,52,'TITLE',160),(163,173,'VIEW',263),(266,276,'CARD GET MODE',399)],1)
strip(370,[(0,30,'TITLE',211),(214,224,'OK',399)],1); strip(371,[(2,12,'OK',211),(214,224,'OK',399)],1)
strip(391,[(32,62,'TITLE',174),(177,187,'OK',303),(306,316,'CANCEL',399)],1)
p=Pic(207); p.clear(0,0,400,18)
for x in (0,200):
    _,n=p.text(x+2,2,190,'PRESS ANY BUTTON','l')
    for q in range(x+n+8,x+197,5): 
        for y in (11,12): p.v[y*400+q]=p.v[y*400+q+1]=p.white
p.done()
# ---- score
p=Pic(208)
for y,t in ((0,'MONSTERS BEATEN NOW'),(20,'BEST RECORD SO FAR')): p.clear(0,y,179,20); p.text(0,y+3,176,t,'r'); p.clear(228,y,44,20)
for y,t in ((100,'CARD POINTS EARNED'),(120,'TOTAL CARD POINTS')): p.clear(0,y,166,20); p.text(0,y+3,163,t,'r'); p.clear(230,y,42,20); p.text(233,y+3,38,'PTS','l')
p.done()
rows(210,0,136,0,20,['NEW RECORD!','NO NEW RECORD','CARD POINTS UP!','NO CARD POINTS'])
# ---- what has been won
CH='WHEN YOU CHOOSE THE STRENGTH,'
for i in range(214,249,2):
    if i in (224,226,228): l=['OUJA GAINED A NEW POWER!!',CH,{224:'HOLD ^ AND PRESS OK!',226:'HOLD _ AND PRESS OK!',228:'HOLD L1 AND PRESS OK!'}[i]]
    elif i==244: l=['RYUKI BLANK FORM UNLOCKED!!',CH,'HOLD ^ AND PRESS OK!']
    else: l=['THIS CHARACTER IS NOW PLAYABLE!!']
    rows(i,0,272,0,24,l,top=5)
# ---- memory card: the program takes each line out of the picture by a table of places and widths at 80014e5c (x, y, width, height; x 256 and more: the second picture). The widths are made to fit
POKE={}; RECT=0x80014e5c
def cardtext(first,x,y,t,col=None,p=None):
    a,n=p.text(x+1,y+3,(126 if x or y in TWO[first] else 254),t,'l',col=col)
    for k in range(37):
        q=struct.unpack_from('<4h',exe,RECT-0x80010000+8*k)
        if q[0]==first*256+x and q[1]==y: POKE[RECT+8*k+4]=n+2; break
    else: raise SystemExit('no place for '+t)
TWO=((0,100,160,180,200,220),(60,80,100,140,220))
M0=[(0,0,'MEMORY CARD SLOT 1'),(128,0,'MEMORY CARD SLOT 2'),(0,20,'NO MEMORY CARD INSERTED'),(0,40,'INSERT A MEMORY CARD IN SLOT 1'),(0,60,'INSERT A MEMORY CARD IN SLOT 2'),(0,80,'DO NOT REMOVE MEMORY CARD'),(0,100,'FORMAT CARD?'),(128,100,'FORMATTING...'),(0,120,'FORMAT COMPLETE'),(0,140,'FORMAT FAILED'),
(0,160,'LOAD DATA?'),(128,160,'LOADING...'),(0,180,'LOAD COMPLETE'),(128,180,'LOAD FAILED'),(0,200,'NO SAVE DATA'),(128,200,'SAVE DATA DAMAGED'),(0,220,'NOT ENOUGH SPACE'),(128,220,'TRY AGAIN?')]
M1=[(0,0,'NO SAVE DATA FOR THIS GAME'),(0,20,'CHECKING MEMORY CARD...'),(0,40,'OVERWRITE SAVE DATA?'),(0,60,'OVERWRITING...'),(128,60,'CREATING DATA...'),(0,80,'SAVE DATA?'),(128,80,'SAVING...'),(0,100,'SAVE COMPLETE'),(128,100,'SAVE FAILED'),(0,120,'MEMORY CARD IS NOT FORMATTED'),(0,140,'FORMAT CARD?'),(128,140,'FORMATTING...'),
(0,160,'AUTO SAVING...'),(0,180,'AUTO SAVE FAILED'),(0,200,'COULD NOT ACCESS MEMORY CARD'),(0,220,'YES'),(128,220,'NO')]
for n,(ids,l) in enumerate((((249,255),M0),((250,256),M1))):
    for i in ids:
        p=Pic(i); blk=min(set(p.v),key=lambda k:(p.p[k]==0,p.p[k]&0x7fff)); p.clear(0,0,256,240)
        if n==0: p.clear(0,0,256,20,p.white)
        for x,y,t in l: cardtext(n,x,y,t,blk if n==0 and y==0 else None,p)
        p.done()
rows(252,0,180,0,20,['MEMORY CARD','AUTO SAVE','GAME LEVEL (CPU STRENGTH)','BATTLE TIME','ROUNDS','AUTO GUARD','CARD SELECT MODE','VIBRATION','SOUND','RESET ALL SETTINGS'])
# the values: the program darkens all but the chosen one by fixed places (table at 800883a8 of the option overlay), so every word stays between its two borders
p=Pic(253); p.clear(0,0,256,160)
def val(y,l):
    for a,b,t in l: p.text(a,y+3,b-a,t)
val(0,[(40,86,'EASY'),(94,102,'-'),(111,145,'NORMAL'),(153,161,'-'),(169,214,'HARD')])
val(20,[(23,39,'30'),(40,48,'-'),(49,67,'40'),(68,76,'-'),(77,95,'50'),(96,104,'-'),(105,123,'60'),(124,132,'-'),(134,192,'NO LIMIT'),(205,236,'SEC')])
val(40,[(70,84,'1'),(84,93,'-'),(94,102,'3'),(104,112,'-'),(114,124,'5'),(137,194,'ROUNDS')])
val(60,[(80,124,'SAVE'),(126,135,'-'),(137,180,'LOAD')]); val(80,[(80,119,'ON'),(124,132,'-'),(138,172,'OFF')])
val(100,[(70,120,'STEREO'),(124,132,'-'),(138,190,'MONO')]); val(120,[(70,120,'AUTO'),(124,132,'-'),(138,190,'MANUAL')]); val(140,[(80,114,'YES'),(124,132,'-'),(141,180,'NO')])
p.done()
# ---- card get, card gallery
p=Pic(266); p.clear(17,2,33,23); p.text(18,7,30,'LEFT','l',fonts=[(font.A,0)]); p.clear(84,2,45,23); p.text(85,7,40,'PTS','l'); p.clear(6,30,72,23); p.text(8,35,70,'OF 64 CARDS','l',fonts=[(font.A,0)]); p.clear(100,30,29,23); p.text(104,35,24,'GOT','l'); p.done()
rows(270,0,256,0,20,["DON'T LOSE SIGHT OF THE FACE-UP CARD!",'WHICH CARD WAS FACE UP?','CORRECT! YOU GOT A NEW CARD!','YOU GOT A 2P SPECIAL CARD!','TOO BAD... WRONG CARD','THIS MONSTER IS NOW PLAYABLE!','THIS RIDER IS NOW PLAYABLE!','50% OF ALL CARDS COLLECTED!','100% OF ALL CARDS COLLECTED!','NOT ENOUGH CARD POINTS','RYUKI SURVIVE IS NOW PLAYABLE!','KNIGHT SURVIVE IS NOW PLAYABLE!'],top=5)
K='KAMEN RIDER '
def riders(n,l): return [z for a,b in l for z in (K+a+(' (%d)'%n if n else ''),b)]
def mon(l): return [z for a,b in l for z in (a,b)]
def gal(i,l,**k):
    p=Pic(i)
    for n,t in enumerate(l):
        y=n*20+(16 if n>=12 else 0); h=20 if n!=11 else 20
        p.clear(0,y,256,min(h,240-y) if n==11 else 20); p.text(1,y+3,254,t)
    p.done()
P='GAINED THE POWER OF THE '
gal(287,riders(1,[('KNIGHT',P+'BAT'),('RYUKI',P+'DRAGON'),('SCISSORS',P+'CRAB'),('ZOLDA',P+'BUFFALO'),('RAIA',P+'STINGRAY'),('GAI',P+'RHINO'),('OUJA',P+'COBRA'),('VERDE',P+'CHAMELEON')]))
gal(296,riders(1,[('TIGER',P+'TIGER'),('IMPERER',P+'ANTELOPE'),('FEMME',P+'SWAN'),('RYUGA','A MYSTERIOUS RIDER'),('ODIN',P+'PHOENIX'),('KNIGHT SURVIVE','KNIGHT CHANGED BY THE SURVIVE CARD "GALE"'),('RYUKI SURVIVE','RYUKI CHANGED BY THE SURVIVE CARD "RAGING FIRE"'),('RYUKI BLANK FORM','RYUKI BEFORE HIS MONSTER CONTRACT')]))
gal(305,riders(2,[('KNIGHT',"BECAME A RIDER TO SAVE HIS LOVER'S LIFE"),('RYUKI','TRIES TO STOP THE RIDERS FROM FIGHTING'),('SCISSORS','A DETECTIVE WHO USES HIS POWERS FOR CRIME'),('ZOLDA','BECAME A RIDER TO WIN ETERNAL LIFE'),('RAIA',"BECAME A RIDER TO CHANGE THE RIDERS' FATE"),('GAI','A COCKY RIDER WHO TREATS THE FIGHT AS A GAME'),('OUJA','A BRUTE WHO HURTS PEOPLE WHEN IRRITATED'),('VERDE','BELIEVES POWER IS EVERYTHING, EVEN FOR HUMANS')]))
gal(314,riders(2,[('TIGER','BECAME A RIDER TO CLOSE THE MIRROR WORLD'),('IMPERER','AN AGILE RIDER WHO LEADS MANY GIGAZELLES'),('FEMME','FIGHTS TO REVIVE HER SISTER, SLAIN BY ASAKURA'),('RYUGA','A MYSTERIOUS RIDER'),('ODIN','THE 13TH RIDER, WHO CONTROLS TIME'),('KNIGHT SURVIVE','POWERED UP BY THE SURVIVE CARD RAIA LEFT HIM'),('RYUKI SURVIVE','POWERED UP BY THE CARD FROM SHIRO KANZAKI'),('RYUKI BLANK FORM','HE ALSO TURNS BLANK IF HIS CONTRACT IS STOLEN')]))
C="'S CONTRACT MONSTER"
gal(323,mon([(m,K+r+(C[:1]+C[2:] if r[-1]=='S' else C)) for m,r in (('DARKWING','KNIGHT'),('DRAGREDER','RYUKI'),('VOLCANCER','SCISSORS'),('MAGNUGIGA','ZOLDA'),('EVILDIVER','RAIA'),('METALGELAS','GAI'),('VENOSNAKER','OUJA'),('BIOGREEZA','VERDE'))]))
MZ=("MEGAZELLE (ANTELOPE MONSTER)","BLOWN UP BY KNIGHT'S HISHOZAN"); ZI=('ZEBRASKULL IRON (ZEBRA MONSTER)',"BLOWN UP BY RYUKI'S DRAGON RIDER KICK"); ZB=('ZEBRASKULL BRONZE (ZEBRA MONSTER)',"BLOWN UP BY ZOLDA'S GIGA LAUNCHER"); RS=('RIDE SHOOTER','CARRIES RIDERS TO THE MIRROR WORLD AND BACK')
gal(332,mon([('DESTWILDER',K+'TIGER'+C),('GIGAZELLE (ANTELOPE MONSTER)',K+'IMPERER'+C),MZ,('DRAGBLACKER',K+'RYUGA'+C),ZI,ZB,('DARK RAIDER','KNIGHT SURVIVE'+C),('DRAGRANZER','RYUKI SURVIVE'+C)]))
gal(341,mon([('REN AKIYAMA (AGE 24)','THE FIRST RIDER TO APPEAR (KNIGHT)'),('SHINJI KIDO (AGE 23)','ROOKIE JOURNALIST (RYUKI)'),('MASASHI SUDO (AGE 25)','POLICE DETECTIVE (SCISSORS)'),('SHUICHI KITAOKA (AGE 30)','SUPER LAWYER (ZOLDA)'),('MIYUKI TEZUKA (AGE 24)','FORTUNE TELLER (RAIA)'),('JUN SHIBAURA (AGE 21)','GENIUS HACKER (GAI)'),('TAKESHI ASAKURA (AGE 25)','VICIOUS CRIMINAL (OUJA)'),('ITSURO TAKAMIZAWA (AGE 38)','BUSINESSMAN (VERDE)')]))
gal(350,mon([('MIHO KIRISHIMA (AGE 18)','MARRIAGE SWINDLER (FEMME)'),('SHIRO KANZAKI (AGE 25)',"MADE THE CARD DECKS AND RUNS THE RIDERS' WAR"),('YUI KANZAKI (AGE 19)','SEEKS HER BROTHER AND WANTS THE WAR TO END'),('A PICTURE YUI DREW AS A CHILD',"SHE AND SHIRO WERE PARTED BY A FAMILY ACCIDENT"),('GENOCIDER','VENOSNAKER, METALGELAS AND EVILDIVER IN ONE'),RS,('POWER UP WITH THE SURVIVE CARDS!','POWER TO SURVIVE? OR POWER TO STOP THE WAR?'),('ALL RIDERS ASSEMBLE!','WHO WILL BE THE LAST ONE STANDING?')]))
gal(359,mon([('DRAGRANZER BIKE MODE','THE FORM IT TAKES FOR ITS FINAL VENT'),('DARK RAIDER BIKE MODE','ITS FORM FOR THE FINAL VENT "SHIPPUDAN"'),('DRAG VISOR-ZWEI',"RYUKI SURVIVE'S SUMMONING DEVICE"),('DARK VISOR-ZWEI',"KNIGHT SURVIVE'S SUMMONING DEVICE"),RS,MZ,ZI,ZB]))
gal(368,['SHINJI KIDO (23)','ROOKIE JOURNALIST','REN AKIYAMA (24)','KAMEN RIDER (KNIGHT)'])
for i in (351,360):
    p=Pic(i); p.clear(20,4,50,247); y=80
    for t in ('DRAG-','RANZER','BIKE','MODE'): p.text(3,y,80,t,dbl=3); y+=26
    p.done()
# ---- challenge
rows(374,0,256,0,20,['FROM THE MOMENT YOU GOT THE CARD DECK','YOUR BATTLE BEGINS...','BECOME A RIDER AND FIGHT!','MAKE A CONTRACT... WITH A MONSTER!','DEFEAT KNIGHT WITH YOUR SWORD VENT!','DEFEAT THE MONSTER WITH STRIKE VENT!','DEFEAT THE MONSTER WITH FINAL VENT!','USE YOUR GUARD VENT! DEFEAT ZOLDA!','SHOW ME YOUR STRENGTH!','YOUR BATTLE IS NOT OVER YET...','TAKE ON EVERY MODE AND BE THE LAST ONE!'])
p=Pic(375); p.clear(0,0,256,120); p.text(0,3,256,'STAGE FAILED!')
for n,t in enumerate(['SWORD VENT','STRIKE VENT','FINAL VENT','GUARD VENT','ALL YOUR CARDS']):
    y=20+20*n; a='PRESS @ AND USE '; wa=len(font.layout(a,font.A,0)[0]); wt=len(font.layout(t,font.A,1)[0]); x=(256-wa-wt-14)//2
    p.text(x,y+3,wa,a,'l',fonts=R); q=x+wa+3; p.clear(q,y,wt+7,20 if n<4 else 19,p.white); p.text(q+4,y+3,wt,t,'l',col=p.bg); p.text(q+wt+10,y+3,6,'!','l')
p.done()
p=Pic(395); p.clear(3,3,62,15); p.text(3,3,62,'POWER',col=3); p.clear(3,33,62,15); p.text(3,34,20,'LOW','l',fonts=R,col=4); p.text(40,34,25,'HIGH','r',fonts=R,col=5); p.done()
# ---- names
N1=['RYUKI','KNIGHT','SCISSORS','ZOLDA','RAIA','GAI','OUJA','RYUGA','FEMME','VERDE','TIGER','IMPERER','ODIN','RYUKI SURVIVE','KNIGHT SURVIVE','GIGAZELLE','MEGAZELLE','ZEBRA IRON','ZEBRA BRONZE','WILDBOARDER','GENOCIDER']
N2=['VOLCANCER','METALGELAS','BIOGREEZA','DESTWILDER',None,'OUJA METAL','OUJA EVIL']
p=Pic(396); p.clear(0,0,128,252)
for n,t in enumerate(N1): p.text(0,n*12+1,64,t,fonts=S)
for n,t in enumerate(N2):
    if t: p.text(64,n*12+1,64,t,fonts=S)
p.done()
for i,t in zip(range(516,760,9),['RYUKI','KNIGHT','SCISSORS','ZOLDA','RAIA','GAI','OUJA','OUJA','OUJA','OUJA','RYUGA','KNIGHT SURVIVE','RYUKI SURVIVE','FEMME','VERDE','TIGER','IMPERER','ODIN','RYUKI BLANK','RYUKI BLANK','VOLCANCER','METALGELAS','MEGAZELLE','GIGAZELLE','DESTWILDER','ZEBRA BRONZE','ZEBRA IRON','BIOGREEZA']):
    p=Pic(i); p.clear(0,0,60,6); p.text(0,0,60,t,dbl=1,fonts=S); p.done()
p=Pic(472); p.clear(0,0,52,134)
VW=[0]*22
for n,t in enumerate(['ADVENT','SWORD VENT','STRIKE VENT','GUARD VENT','SHOOT VENT','SWING VENT','TRICK VENT','NASTY VENT','STEAL VENT','UNITE VENT','CONFINE VENT','RETURN VENT','COPY VENT','FINAL VENT','SPIN VENT','CONTRACT','CLEAR VENT','FREEZE VENT','TIME VENT','HOLD VENT','BLAST VENT','SHOOT VENT']): VW[n]=min(52,p.text(0,n*6,52,t,'l',dbl=1,fonts=S)[1]+1)
for n in range(0,22,2): POKE[0x80015898+n]=VW[n]|VW[n+1]<<8      # the names' widths, a byte each
p.done()
# ---- in the fight
p=Pic(456); p.clear(0,0,88,24); p.text(1,2,86,'CONTINUE','l',dbl=1,fonts=[(font.A,1)]); p.text(1,14,86,'TITLE SCREEN','l',dbl=1,fonts=[(font.A,1)]); p.done()
for i in (481,482):
    p=Pic(i)
    for y in (0,17): p.clear(36,y+1,122,15); p.text(38,y+2,118,'TAP REPEATEDLY!')
    p.done()
def box(i,l):
    p=Pic(i)
    for n,t in enumerate(l): p.clear(1,n*17+1,158,15); p.text(2,n*17+2,156,t)
    p.done()
box(483,['USE A CARD WITH @!','USE SWORD VENT!','USE STRIKE VENT!','USE GUARD VENT!','USE FINAL VENT!','USE ALL YOUR CARDS!'])
box(484,['CONTRACT DRAGREDER!','DEFEAT KNIGHT!','DEFEAT MEGAZELLE!','DEFEAT ZOLDA!','DEFEAT ZEBRASKULL IRON!','DEFEAT OUJA!']); box(486,["CAN'T THROW WHILE ARMED!"])
rows(488,0,128,0,20,['STAGE CLEAR!!','STAGE FAILED!'])
# ---- staff: what they did, the firms and the well known cast in English. The other people's names stay as written: how they are read cannot be told from the signs
from seg import seg
L={71:'*VOICE CAST',72:'SHINJI KIDO (KAMEN RIDER RYUKI)',73:'REN AKIYAMA (KAMEN RIDER KNIGHT)',74:'MASASHI SUDO (KAMEN RIDER SCISSORS)',75:'SHUICHI KITAOKA (KAMEN RIDER ZOLDA)',76:'MIYUKI TEZUKA (KAMEN RIDER RAIA)',77:'JUN SHIBAURA (KAMEN RIDER GAI)',78:'TAKESHI ASAKURA (KAMEN RIDER OUJA)',79:'KAMEN RIDER ODIN',80:'MIHO KIRISHIMA (KAMEN RIDER FEMME)',81:'???? (KAMEN RIDER RYUGA)',82:'ITSURO TAKAMIZAWA (KAMEN RIDER VERDE)',83:'SATORU TOJO (KAMEN RIDER TIGER)',84:'KAMEN RIDER IMPERER',85:'SHIRO KANZAKI',86:'NARRATION',87:'MONSTERS',90:'*MUSIC',
97:'EXECUTIVE PRODUCERS',98:'CHIEF PRODUCER',100:'PRODUCER',101:'*GAME PRODUCTION',102:'PLANNING',103:'PRODUCER',104:'DIRECTOR',105:'PROGRAMMERS',107:'3D DESIGNERS',109:'MOTION DESIGNERS',112:'BG DESIGNER',113:'ACTION COORDINATORS',114:'ACTORS',117:'ACTION ASSISTANT',119:'MOTION PRODUCER',120:'MOTION TECHNICAL SUPERVISOR',121:'MOTION CAPTURE DIRECTORS',122:'MOTION DESIGNER',126:'SOUND SUPERVISOR',127:'SOUND PRODUCERS',128:'COMPOSERS',133:'SOUND EFFECTS',135:'RECORDING ENGINEER',136:'CG PRODUCER',137:'CG DIRECTION',138:'CG ANIMATION',139:'CG MODELING',140:'*SUPERVISOR',141:None}
N={72:'TAKAMASA SUGA',73:'SATOSHI MATSUDA',74:'TSUYOSHI KIMURA',75:'RYOHEI',76:'HASSEI TAKANO',77:'SATOSHI ICHIJO',78:'TAKASHI HAGINO',79:'TSUYOSHI KOYAMA',80:'NATSUKI KATO',82:'ARTHUR KURODA',83:'JUN TAKATSUKI',102:'DIGIFLOYD'}
X0={71:25,90:25,101:25,140:25}
def line(i,parts):
    p=Pic(i)
    for a,b,x,t in parts: p.clear(a,0,b-a,12); p.text(x,2,b-x,t,'l',dbl=1,fonts=R)
    p.done()
for i in range(71,140):
    if i in (91,92,93,94,95,96): continue
    xs=[a for q in seg(i,14)[1] for a,b in q[1]]; nx=320 if i in (71,90,101) else 235 if i<90 else 196; parts=[]
    if L.get(i): parts.append((0,nx-2,min(xs),L[i]))
    if i in N: parts=[(0,nx-2,min(xs),L[i]),(nx-2,320,nx,N[i])]
    if parts: line(i,parts)
line(91,[(0,320,26,'"ALIVE A LIFE"')]); line(93,[(0,320,26,'VOCALS: RICA MATSUMOTO')]); line(94,[(0,320,26,'"HATENAKI KIBO"')]); line(96,[(0,320,26,'VOCALS: HIROSHI KITADANI')]) if ':' in font.A else None
def cut(i,l): line(i,l)
cut(140,[(0,96,26,'*SUPERVISOR')]); cut(142,[(0,96,26,'*EDITING')]) if 0 else cut(142,[(0,96,26,'*SUPERVISION')]); cut(144,[(0,320,26,'*SPECIAL THANKS')])
for i,t in {173:'TOEI COMPANY, LTD.',174:'AVEX INC.',175:'TV ASAHI MUSIC CO., LTD.',176:'PLEX CO., LTD.',177:'RAINBOW ZOKEI KIKAKU CO., LTD.',178:'KODANSHA LTD.',179:'SHOGAKUKAN INC.',180:'TARGET ENTERTAINMENT INC.',181:'HIBRITE CO., LTD.',182:'ACTION TEAM AAC',183:'STUDIO IBUKI CO., LTD.',184:'SASAHARA-GUMI LTD.',185:'AZABU PLAZA CO., LTD.',186:'MIZUNO PRODUCTION CO., LTD.'}.items(): cut(i,[(0,320,98,t)])
cut(172,[(0,96,26,'*COOPERATION'),(96,320,98,'ISHIMORI PRODUCTIONS INC.')]); cut(187,[(0,96,26,'*DEVELOPED'),(96,320,98,'DIGIFLOYD LTD.')]); cut(188,[(0,96,26,'*PUBLISHED'),(96,320,98,'BANDAI CO., LTD.')])
# ---- out
if __name__=='__main__':
    sec={}
    for i,n in PATCH.items():
        o=data(i); assert len(o)==len(n),i
        for k in range(0,len(o),2048):
            if o[k:k+2048]!=n[k:k+2048]: sec[T[i][0]+k//2048]=n[k:k+2048]
    l=sorted(sec); h=b'ENG1'+struct.pack('<I',len(l))+b''.join(struct.pack('<H',s) for s in l); assert len(l)<=1020; h+=bytes(2048-len(h)); h+=struct.pack('<I',len(POKE))+b''.join(struct.pack('<IH',a,v) for a,v in sorted(POKE.items())); h+=bytes(4096-len(h))
    f=sys.argv[1] if len(sys.argv)>1 else os.path.join(os.path.dirname(os.path.abspath(__file__)),'../../symbian/data/eng.bin'); open(f,'wb').write(h+b''.join(sec[s] for s in l)); print(len(PATCH),'pictures,',len(l),'sectors,',os.path.getsize(f),'bytes')
