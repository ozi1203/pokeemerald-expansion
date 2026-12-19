"""Quellgrund: original 4bpp GBA landscape and architecture. No external bitmaps."""
from pathlib import Path
import struct,random
r=random.Random(479)
colors=[
'121c2c 203f43 28544d 346856 4d895d 6da563 8cba66 afd474 cce47c f0ed9c 995b42 d38747 ffd476 fff5d3 634153 5c9654',
'121c2c 162e39 204544 27574a 296a51 33835c 4d995e 7cb860 a3ce68 d6e987 533a37 956143 c78b52 7daf60 578847 689f54',
'121c2c 213544 32485b 475866 606e76 808887 a4a99a cac9ad e8e2c6 fff1cf c59568 d8b179 eacb88 fade9d 82b460 619452',
'121c2c 17364b 17536c 167586 188c97 22a2a3 47bfba 7ad8c4 b5eddb e3faf4 464c57 73756c a39d79 6e9a4c 95bd59 c2d770',
'121c2c 302936 503037 733b36 9d4940 c86246 e88655 f6ac68 ffcf8c ffeec2 634039 90533c b97848 d79b60 93b965 547954',
'121c2c 212a3b 303952 3b5266 426b7c 498b94 62aba6 7fcebe b8e5ca fff3d8 603c3a 985d43 b87c51 d6a16c 96ba62 517451',
'121c2c 2e2537 433448 5e4059 79546b 986576 bb8580 e9a57e f5cf90 fff0cd 533741 775043 a96d4f d49a69 90b95b 557751',
'121c2c 30273b 533138 774334 995933 c57839 e49d40 f9c357 ffe494 fff1cc 494156 63576a 87747a b99986 98bd64 5b814c',
'121c2c 27263a 48313a 654437 8c5440 b07651 ce9260 e6b979 f3d494 fff0c6 24445a 277388 41a4aa a1dcd1 80ad5f 467455',
'121c2c 1b2639 27364d 374964 4a6179 6e8694 9fb2b0 cbd8c7 edecd5 fff9e7 804439 b75639 e0793d f6af48 fdda75 a1dfda',
'121c2c 302537 53323d 77413d 9b5943 b07050 cc9264 e5b680 f6d79d fff1cb 6b273a a43b45 ce5448 f1815b 7da65c 436d4b',
'121c2c 1b3044 243e55 2c5971 35768a 4594a2 60b8bb 93d3cb c1e5d6 f2f6d8 323849 4a5566 7f9393 f6c95b 9ebc68 47746a',
'121c2c 212c40 3b3e50 545564 77757a 96938a b7b29d d9d0ad f3e0bb fff3cd 663d38 a95e43 ca784f ffbc59 fce178 fff4ae']
pal=[[tuple(bytes.fromhex(c)) for c in row.split()] for row in colors]
assert all(len(p)==16 for p in pal)
tiles=[bytes(32)]
metas=[([0]*8,0)]
def tile(arr):
    b=bytes(arr[i]+16*arr[i+1] for i in range(0,64,2))
    if b not in tiles: tiles.append(b)
    return tiles.index(b)
def meta(a,mb=0,top=False):
    item=((([0]*4+a) if top else (a+[0]*4)),mb)
    if item not in metas:metas.append(item)
    return metas.index(item)
def swap(t,p):
    a,b=metas[t]
    return meta([(i&1023)+4096*p for i in a[:4]],b)
class Canvas:
    def __init__(self,w=1,h=1,c=1):
        self.w=w*16;self.h=h*16;self.a=[[c]*self.w for _ in range(self.h)]
    def dot(self,x,y,c):
        if 0<=x<self.w and 0<=y<self.h:self.a[y][x]=c
    def box(self,x,y,w,h,c):
        for j in range(max(y,0),min(y+h,self.h)):
            for i in range(max(x,0),min(x+w,self.w)):self.a[j][i]=c
    def ln(self,x,y,X,Y,c):
        n=max(abs(x-X),abs(y-Y),1)
        for i in range(n+1):self.dot(round(x+(X-x)*i/n),round(y+(Y-y)*i/n),c)
    def get(self,p=0,x=0,y=0,b=0):
        return meta([4096*p+tile([self.a[j+y*16+v][i+x*16+u] for j in range(8) for i in range(8)]) for v in (0,8) for u in (0,8)],b)
    def grid(self,p):
        return [[self.get(p,x,y) for x in range(self.w//16)] for y in range(self.h//16)]
def field():
    a=Canvas(c=6)
    for i in range(13):
        x,y=r.randrange(16),r.randrange(16)
        a.box(x,y,r.choice([1,2,3]),1,r.choice([5,7,6,6]))
    return a
grass=[field().get() for i in range(4)]
a=field()
for x,y in [(2,9),(5,5),(11,11),(13,3)]:
    a.box(x-1,y,4,2,4);a.box(x,y-2,2,3,7);a.dot(x-1,y-2,8);a.dot(x+2,y-3,8)
grass.append(a.get())
flowers=[]
for col in [9,12]:
    a=field()
    for x,y in [(2,6),(8,11),(12,4)]:
        a.box(x-2,y+2,5,2,4);a.box(x,y+1,1,3,3);a.dot(x-1,y+1,8)
        a.box(x-1,y-1,3,3,col);a.box(x-2,y,5,1,col);a.dot(x,y,10 if col==12 else 11)
    flowers.append(a.get())
a=field()
for yy in [3,8,13]:
    for x in range(-2,19,5):
        y=yy+r.randrange(-1,2);a.box(x-2,y,6,3,3)
        for dx in [-2,0,2]:
            a.ln(x,y+1,x+dx,y-4,4);a.ln(x+1,y,x+dx+1,y-3,7);a.dot(x+dx+1,y-4,8)
tall=a.get(b=2)
def terrain(kind):
    a=Canvas(c=12 if kind=='road' else 6)
    for i in range(12):
        x,y=r.randrange(16),r.randrange(16)
        a.box(x,y,r.randrange(1,4),1,r.choice([11,13,12]) if kind=='road' else r.choice([5,7]))
    return a
roads=[]
for mask in range(16):
    a=Canvas(c=12)
    for x,y in [(4,9),(5,9),(14,6),(9,14),(1,3)]:a.dot(x,y,11);a.dot(x,y-1,13)
    for k in range(4):
        if mask&(1<<k):
            for x in range(16):
                n=[4,4,3,3,3,2,2,3,2,2,3,3,3,3,4,4][x]
                for y in range(n+1):
                    i,j=[(x,y),(15-y,x),(x,15-y),(y,x)][k]
                    a.dot(i,j,14 if y<n-1 else 15 if y<n else 11)
    roads.append(a.get(2))
a=Canvas(c=4)
for y in range(0,16,8):
    for x in range(-4 if y else 0,16,8):
        a.box(x,y,7,7,6);a.box(x,y,7,1,7);a.box(x,y,1,6,7);a.dot(x,y,5);a.dot(x+6,y+6,5)
paving=a.get(2)
a=Canvas(c=3)
for y in range(0,16,4):
    a.box(0,y,16,3,5);a.box(0,y,16,1,6);a.dot(y,y,3)
plank=a.get(8)
water=[]
for k in range(2):
    a=Canvas(c=4)
    for x,y,w in [(1,3,5),(8,12,6),(13,6,4),(3,10,3),(7,1,3),(1,15,2)]:
        a.box(x,y,w,1,5);a.box(x+2,y-1,3,1,6 if k else 5)
    if k:a.box(4,4,5,1,8);a.box(6,2,1,5,8);a.dot(6,4,9)
    water.append(a.get(3))
banks=[]
for side in range(4):
    a=Canvas(c=4)
    for i in range(16):
        edge=[5,5,6,6,6,7,7,8,8,7,7,5,5,4,4,5][i]
        for j in range(edge+5):
            x,y=[(j,i),(15-j,i),(i,j),(i,15-j)][side]
            a.dot(x,y,([14,14,13,13,12,11,10,2,5,7,5,4,4][max(0,min(12,j-edge+4))] if j!=edge+3 or i%6>1 else 8))
    banks.append(a.get(3))
def tree():
    a=Canvas(2,2,13)
    a.box(5,25,24,5,14);a.box(8,28,17,3,14);a.box(13,20,7,10,1);a.box(14,22,3,7,10);a.box(14,24,1,5,11)
    for y,h,ww in [(12,15,16),(7,14,14),(3,12,11),(0,10,7)]:
        for dy in range(h):
            span=int((dy/(h-1))**1.25*(ww-1))+1
            for dx in range(-span,span):
                i=15+dx;j=y+dy-abs(dx)//5
                t=dy*3//h
                a.dot(i,j,1 if abs(dx)>=span-1 or dy==h-1 else [7,6,5][t] if dx<0 else [5,4,3][t])
        for dx in range(-ww+3,ww-1,4):
            q=y+h-4-abs(dx)//5
            a.box(15+dx,q,3,3,4 if dx<0 else 2);a.box(15+dx,q,2,1,7 if dx<0 else 5)
            a.dot(16+dx,q-1,8 if dx<0 else 6);a.dot(16+dx,q+3,1)
    return a.grid(1)
pine=tree()
a=Canvas(c=13);a.box(1,6,14,8,1);a.box(3,3,10,12,2);a.box(2,5,12,7,4);a.box(4,2,8,6,6)
for x,y in [(3,6),(7,3),(10,7),(6,9),(11,10)]:
    a.box(x,y,3,2,7);a.dot(x+1,y-1,8)
shrub=a.get(1)
a=Canvas(c=14);a.box(0,4,16,12,4);a.box(1,5,14,10,5)
for y in (6,11):
    for x in (-5 if y==6 else 0,16,8):
        a.box(x,y,7,4,3);a.box(x+1,y,5,2,5);a.box(x+1,y,4,1,6)
a.box(0,3,16,2,15);a.box(0,0,16,2,14)
for i in [3,7,9,10,14]:a.box(i,2,1,3,15)
cliff=a.get(2)
a=Canvas(c=14);a.box(1,6,14,8,3);a.box(3,3,10,12,4);a.box(2,6,11,6,5);a.box(4,3,7,3,7);a.box(5,2,6,2,6);a.box(4,7,3,2,6);a.ln(10,4,8,7,4);a.box(0,14,16,2,15)
rock=a.get(2)
def signpost(kind):
    a=Canvas(c=14);a.box(3,13,11,2,15)
    for x in [4,10]:a.box(x,6,3,9,1);a.box(x,8,1,6,6)
    a.box(0,1,16,10,1);a.box(1,2,14,8,5);a.box(1,2,14,1,8);a.box(2,4,12,5,7)
    if kind=='sign':
        for y in [5,7]:a.box(4,y,8 if y==5 else 5,1,3)
    else:a.box(2,3,12,6,10);a.box(4,4,8,3,12);a.box(6,3,4,5,12);a.box(7,5,2,2,9)
    return a.get(8)
sign=signpost('sign');marker=signpost('marker')
a=Canvas(c=14)
for y in (5,10):a.box(0,y,16,4,2);a.box(0,y,16,2,6)
a.box(5,2,5,13,1);a.box(6,2,3,12,4);a.box(6,2,3,2,8);a.dot(7,7,7)
fence=a.get(8)
a=Canvas(c=14);a.box(4,13,10,2,15);a.box(6,0,4,15,1);a.box(7,1,1,13,6);a.box(4,2,8,7,1);a.box(5,3,6,5,8);a.box(6,3,3,4,9);a.box(3,1,10,2,2)
lamp=a.get(8)
a=Canvas(c=5)
for x in [0,5,10,15]:a.box(x,0,1,16,2);a.box(x+1,0,1,16,7)
for y in (1,13):a.box(0,y,16,2,1);a.box(0,y,16,1,4)
for x in (2,12):a.dot(x,2,8);a.dot(x,14,8)
bridge=a.get(8)
def chalet():
    a=Canvas(5,5,14)
    # stone plinth, timber framing and warm plaster
    a.box(3,30,74,49,1);a.box(5,34,70,37,8);a.box(5,45,70,23,9)
    for x in [5,26,51,72]:
        a.box(x,40,4,30,2);a.box(x+1,41,1,29,11)
        a.ln(x+2,58,x+13,45,2);a.ln(x+3,58,x+14,45,3)
        a.ln(x,58,x-10,45,2);a.ln(x+1,58,x-9,45,3)
    a.box(4,67,72,3,2)
    for y in (70,74):
        for x in range(5,73,10):a.box(x,y,9,3,11);a.box(x,y,9,1,12)
    for x in (9,55):
        a.box(x-1,47,18,18,2);a.box(x+1,49,14,13,1)
        for i in [x+2,x+8]:
            a.box(i,50,5,11,7);a.box(i,51,5,4,9);a.box(i,55,5,1,3)
        a.box(x-2,62,20,5,2);a.box(x-1,63,18,2,12)
        for j in range(0,16,3):
            a.box(x+j,60,3,3,15);a.dot(x+j+1,60,14);a.dot(x+j,61,6 if j%2 else 9)
    a.box(29,48,22,32,1);a.box(31,49,18,31,10);a.box(32,51,16,29,2);a.box(33,51,14,25,11)
    for x in (34,38,42,46):a.box(x,52,1,24,12)
    a.box(35,52,10,9,1);a.box(36,53,8,7,8);a.box(39,53,2,7,3);a.box(36,56,8,1,3);a.box(44,66,2,3,8);a.box(32,77,16,3,13)
    # tiled roof, chimney, eaves, central dormer
    a.box(56,1,10,23,1);a.box(57,2,8,19,10);a.box(55,0,12,4,2);a.box(56,0,10,2,12)
    for y in range(7,42):
        w=30+(y-7)*10//34
        a.box(40-w,y,w*2,1,1);a.box(42-w,y,w*2-4,1,[3,5,5,4,4,3][y%6])
        for x in range(7 if y//6%2 else 3,80,8):
            if abs(40-x)<w-3:a.dot(x,y,3);a.dot(x+1,y,6 if y%6==1 else 4)
    a.box(0,40,80,5,1);a.box(0,40,80,2,10);a.box(1,40,78,1,13)
    a.box(10,6,60,4,2);a.box(10,6,60,2,6)
    for y in range(18):
        a.box(40-y,17+y,y*2,1,1);a.box(43-y,17+y,y*2-6,1,8)
    a.box(25,34,30,11,2);a.box(27,34,26,7,8);a.box(34,28,12,14,2)
    a.box(36,30,8,10,7);a.box(37,30,6,5,9);a.box(39,30,2,10,3);a.box(36,34,8,1,3)
    for x in (24,52):a.box(x,34,4,10,2)
    a.ln(21,35,39,17,6);a.ln(40,17,58,35,5)
    a.box(28,44,24,5,2);a.box(28,44,24,2,12)
    return a
def hall():
    a=Canvas(7,5,14)
    a.box(2,14,108,65,1);a.box(4,15,104,61,4)
    for i in range(5):
        a.box(13-2*i,4+2*i,86+4*i,3,2);a.box(15-2*i,4+2*i,82+4*i,2,5)
    for y in (19,45):
        for x in (6,22,38,54,70,86):
            a.box(x,y,15,21,1);a.box(x+1,y+1,13,19,6);a.box(x+1,y+1,13,8,7)
            for i in range(4):a.ln(x+9+i,y+2,x+2+i,y+9,8)
            a.box(x+6,y,2,20,3);a.box(x,y+9,15,2,3)
    for x in [3,20,40,68,88,104]:
        a.box(x,13,5,65,2);a.box(x+1,14,2,62,5);a.box(x,69,6,8,3)
        for y in (17,45,69):a.dot(x+1,y,8)
    for y in (13,39,65):
        a.box(0,y,112,5,1);a.box(0,y,112,2,6);a.box(0,y,112,1,8)
    a.box(43,14,26,66,1);a.box(45,15,22,62,3);a.box(47,17,18,20,1)
    a.box(48,18,16,18,4);a.box(49,20,14,13,10);a.box(53,21,6,11,9);a.box(51,24,10,5,9)
    a.box(48,48,16,32,1);a.box(49,50,14,26,5);a.box(50,51,12,15,7)
    a.box(55,50,2,26,1);a.box(50,62,12,2,3);a.box(48,76,16,4,8)
    a.box(39,41,34,6,1);a.box(40,41,32,3,13)
    return a
def building(base,p,kind):
    g=base.grid(p);x=len(g[0])//2
    g[-1][x]=base.get(p,x,4,96)
    if kind:
        a=Canvas(c=2);a.box(1,1,14,14,4)
        if kind=='arena':
            for j in range(6):a.ln(2+j,6+j,8+j,12-j,13)
            a.box(7,3,2,9,8);a.box(4,5,8,2,9)
        elif kind=='lab':
            a.box(7,2,2,11,9);a.ln(2,4,7,9,9);a.ln(8,10,13,5,9);a.box(2,3,4,3,8);a.box(10,3,4,3,8)
        elif kind=='mart':
            a.box(3,6,10,7,8);a.box(5,4,6,4,1);a.box(6,5,4,2,8);a.box(5,9,6,1,12)
        elif kind=='center':
            a.box(2,2,12,12,11);a.box(6,3,4,10,9);a.box(3,6,10,4,9)
        elif kind=='mill':
            for i in (0,1,2):a.ln(3+i,3,11+i,12,9);a.ln(3+i,12,11+i,3,9)
        g[1][x]=a.get(p)
    return g
c=chalet();h=hall()
houses={p:building(c,p,None) for p in (4,5,6,7,8,9,10,11,12)}
halls={k:building(h,p,k) for k,p in [('lab',11),('arena',9),('center',10),('mart',5),('mill',7)]}
# Rooms, machinery, textiles, furniture
a=Canvas(c=2)
for y in range(0,16,4):a.box(0,y,16,3,6);a.box(0,y,16,1,7);a.dot(y,y,4)
floor=a.get(8);steel=a.get(9)
a=Canvas(c=7);a.box(0,0,16,3,1);a.box(0,3,16,2,4);a.box(0,12,16,4,2);a.box(0,12,16,1,5);a.box(0,4,2,9,3)
wall=a.get(8);iron=a.get(9)
a.box(3,1,12,12,1);a.box(4,2,10,9,12);a.box(5,2,8,5,13);a.box(8,2,2,10,2);a.box(4,7,10,1,2)
window=a.get(8)
a=Canvas(c=3);a.box(1,1,14,13,1);a.box(2,2,12,11,6);a.box(2,2,12,1,8);a.box(2,11,12,1,4)
table=a.get(8);crate=a.get(9)
a=Canvas(c=1)
for y in [1,8]:
    a.box(1,y+5,14,2,5)
    for i in range(2,15,3):a.box(i,y+1,2,4,[12,5,8,13,4][(i-2)//3]);a.dot(i,y+2,9)
shelf=a.get(10)
a=Canvas(c=4);a.box(1,0,14,16,1);a.box(2,1,12,9,6);a.box(3,2,10,7,11);a.box(4,3,8,3,13);a.box(2,11,12,4,4);a.box(3,12,7,1,8);a.dot(12,12,9)
terminal=a.get(8)
a=Canvas(c=2)
for y in range(1,16,4):a.box(2,y,12,3,5);a.box(2,y,12,1,8)
stairs=a.get(8,b=97)
a=Canvas(c=11);a.box(1,1,14,14,12);a.box(2,2,12,12,10);a.box(3,3,10,10,11);a.box(6,6,4,4,7)
rug=a.get(10);mat=a.get(10,b=101)
a=Canvas(c=3);a.box(3,1,10,14,1);a.box(5,3,6,10,4)
for y,col in [(3,9),(6,13),(9,12)]:a.box(5,y,6,2,col)
switch=a.get(9)
a=Canvas(c=1);a.box(3,1,10,14,4);a.box(5,2,6,12,6);a.box(6,3,4,10,8)
rail=a.get(9)
black=Canvas().get(9)
# Furniture and masonry
a=Canvas(2,3,6)
for y in range(0,48,4):a.box(0,y,32,1,7);a.box(0,y+3,32,1,2)
a.box(1,1,30,46,1);a.box(2,2,28,43,4);a.box(3,3,26,3,7);a.box(4,6,24,35,8)
a.box(6,7,20,8,7);a.box(7,7,18,6,9);a.box(6,8,20,4,9)
a.box(3,15,26,26,10);a.box(4,15,23,24,11);a.box(5,15,20,22,12)
for i in [6,16]:
    for j in [20,30]:
        for d in range(4):a.box(i+3-d,j+d-3,1+2*d,7-2*d,13)
a.box(3,15,26,3,9);a.box(3,18,26,1,8);a.box(2,40,28,3,6);a.box(2,39,28,1,8)
for x in [1,26]:
    for y in [0,38]:
        a.box(x,y,5,7,2);a.box(x+1,y+1,3,5,5);a.box(x+1,y+1,3,2,8)
bed=a.grid(8)
a=Canvas(3,2,6)
for y in range(0,32,4):a.box(0,y,48,1,7);a.box(0,y+3,48,1,2)
a.box(3,3,42,27,2);a.box(1,1,46,25,1);a.box(2,2,44,23,4);a.box(3,2,42,21,7)
for y in range(3,23,5):a.box(3,y,42,3,6);a.box(3,y+3,42,1,5)
a.box(18,2,12,22,10);a.box(19,2,10,21,12)
for x in [5,33]:
    a.box(x,9,10,6,8);a.box(x+1,8,8,8,9);a.box(x+2,10,6,4,7)
a.box(22,9,5,6,3);a.box(22,8,5,5,8);a.box(23,5,3,6,14);a.box(20,4,8,3,15);a.box(22,3,4,4,14)
dining=a.grid(8)
a=Canvas(c=6)
for y in range(0,16,4):a.box(0,y,16,1,7);a.box(0,y+3,16,1,2)
a.box(4,7,8,9,2);a.box(5,7,6,7,4);a.box(3,7,10,3,5);a.box(5,7,6,1,8)
for x,y in [(0,3),(4,1),(9,2),(6,4)]:
    a.box(x,y,6,3,15);a.box(x+1,y-1,4,3,14);a.dot(x+2,y,9)
pot=a.get(8)
a=Canvas(c=3)
for y in [0,8]:
    a.box(0,y,16,1,1);a.box(0,y+1,16,1,7);a.box(0,y+2,16,1,6)
    for x in range(1,16,5):a.box(x,y+3,4,4,4);a.box(x+1,y+3,2,4,5)
wallstone=a.get(2)
a=Canvas(c=4)
for x in [0,4,9,13]:
    a.box(x,0,2,16,6);a.box(x+1,3,1,10,7);a.box(x,13,3,2,8)
a.box(1,1,14,2,2);a.box(2,2,12,2,5)
cascade=a.get(3)
a=Canvas(c=4)
for y in (0,8):
    a.box(0,y+1,16,6,5);a.box(0,y+1,16,1,7)
    for x in (2,11):a.dot(x,y+2,6)
darkstone=a.get(9)

def canopy(golden):
    a=Canvas(2,2,13)
    a.box(3,23,26,6,14);a.box(7,28,18,3,14);a.box(12,14,9,16,1)
    a.box(13,17,5,12,10);a.box(14,18,2,10,11)
    for dx in [-1,1]:
        a.ln(16,25,16+dx*8,17,1);a.ln(16,26,16+dx*8,18,10)
        a.ln(16,26,16+dx*7,29,1);a.ln(16,26,16+dx*6,28,10)
    for x,y,w,h,t in [(16,15,12,10,0),(7,17,7,6,0),(24,17,7,6,0),(9,10,7,7,1),(23,11,7,7,0),(16,7,9,7,1),(14,15,9,7,1)]:
        for dy in range(-h,h+1):
            n=int((1-(dy/(h+.35))**2)**.5*w)
            for dx in range(-n,n+1):
                k=1 if abs(dx)>=n or dy==h else 3+t+max(0,min(3,1-(dy+dx//2)//4))
                a.dot(x+dx,y+dy, k if not golden else {1:1,3:3,4:4,5:6,6:7,7:8}[k])
        for dx,dy in [(-4,-2),(0,-4),(-3,1),(1,2),(4,0)]:
            k=8 if dy<0 else 6
            a.box(x+dx,y+dy,3,2,k-1);a.box(x+dx,y+dy-1,2,1,k);a.dot(x+dx+2,y+dy+2,4)
        if golden:
            for dx,dy in [(-2,-2),(3,2)]:
                a.box(x+dx,y+dy,2,2,11);a.dot(x+dx,y+dy,12)
    return a.grid(1)
broad=canopy(False)
orchard=canopy(True)

def export(root):
    print('GBA graphics:',len(tiles),'tiles,',len(metas),'metatiles')
    assert len(tiles)<=1024 and len(metas)<1023
    d=root/'data/tilesets/quellgrund';d.mkdir(parents=True,exist_ok=True)
    colors16=[(u>>3)+((v>>3)<<5)+((w>>3)<<10) for row in pal for u,v,w in row]
    (d/'palette.bin').write_bytes(struct.pack('<208H',*colors16))
    for k,i in [('base',0),('detail',512)]:
        (d/(k+'.bin')).write_bytes(b''.join(tiles[i:i+512]).ljust(16384,b'\0'))
        (d/(k+'_blocks.bin')).write_bytes(b''.join(struct.pack('<8H',*a) for a,b in metas[i:i+512]).ljust(8192,b'\0'))
        (d/(k+'_behavior.bin')).write_bytes(b''.join(struct.pack('<H',b) for a,b in metas[i:i+512]).ljust(1024,b'\0'))
if __name__ == "__main__":
    import subprocess
    from shutil import which
    if not which("node"):
        raise SystemExit("Install Node.js before regenerating architecture and tiles.")
    export(Path(__file__).resolve().parents[2])
    subprocess.run(["node", str(Path(__file__).with_name("architecture.mjs"))], check=True)
