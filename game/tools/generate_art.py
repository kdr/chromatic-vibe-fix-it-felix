from pathlib import Path
from PIL import Image,ImageDraw
import ast,json
from brand_art import make_brand
R=Path(__file__).resolve().parents[1];E=R/'plugins/fix-it-felix/engine'
FONT={'A': ['01110', '10001', '10001', '11111', '10001', '10001', '10001'], 'B': ['11110', '10001', '10001', '11110', '10001', '10001', '11110'], 'C': ['01111', '10000', '10000', '10000', '10000', '10000', '01111'], 'D': ['11110', '10001', '10001', '10001', '10001', '10001', '11110'], 'E': ['11111', '10000', '10000', '11110', '10000', '10000', '11111'], 'F': ['11111', '10000', '10000', '11110', '10000', '10000', '10000'], 'G': ['01111', '10000', '10000', '10111', '10001', '10001', '01110'], 'H': ['10001', '10001', '10001', '11111', '10001', '10001', '10001'], 'I': ['111', '010', '010', '010', '010', '010', '111'], 'J': ['00111', '00010', '00010', '00010', '10010', '10010', '01100'], 'K': ['10001', '10010', '10100', '11000', '10100', '10010', '10001'], 'L': ['10000', '10000', '10000', '10000', '10000', '10000', '11111'], 'M': ['10001', '11011', '10101', '10101', '10001', '10001', '10001'], 'N': ['10001', '11001', '10101', '10011', '10001', '10001', '10001'], 'O': ['01110', '10001', '10001', '10001', '10001', '10001', '01110'], 'P': ['11110', '10001', '10001', '11110', '10000', '10000', '10000'], 'Q': ['01110', '10001', '10001', '10001', '10101', '10010', '01101'], 'R': ['11110', '10001', '10001', '11110', '10100', '10010', '10001'], 'S': ['01111', '10000', '10000', '01110', '00001', '00001', '11110'], 'T': ['11111', '00100', '00100', '00100', '00100', '00100', '00100'], 'U': ['10001', '10001', '10001', '10001', '10001', '10001', '01110'], 'V': ['10001', '10001', '10001', '10001', '10001', '01010', '00100'], 'W': ['10001', '10001', '10001', '10101', '10101', '11011', '10001'], 'X': ['10001', '10001', '01010', '00100', '01010', '10001', '10001'], 'Y': ['10001', '10001', '01010', '00100', '00100', '00100', '00100'], 'Z': ['11111', '00001', '00010', '00100', '01000', '10000', '11111'], '0': ['01110', '10001', '10011', '10101', '11001', '10001', '01110'], '1': ['00100', '01100', '00100', '00100', '00100', '00100', '01110'], '2': ['01110', '10001', '00001', '00010', '00100', '01000', '11111'], '3': ['11110', '00001', '00001', '01110', '00001', '00001', '11110'], '4': ['00010', '00110', '01010', '10010', '11111', '00010', '00010'], '5': ['11111', '10000', '10000', '11110', '00001', '00001', '11110'], '6': ['01110', '10000', '10000', '11110', '10001', '10001', '01110'], '7': ['11111', '00001', '00010', '00100', '01000', '01000', '01000'], '8': ['01110', '10001', '10001', '01110', '10001', '10001', '01110'], '9': ['01110', '10001', '10001', '01111', '00001', '00001', '01110'], '!': ['1', '1', '1', '1', '1', '0', '1'], '?': ['01110', '10001', '00001', '00010', '00100', '00000', '00100'], '+': ['00000', '00100', '00100', '11111', '00100', '00100', '00000'], '-': ['00000', '00000', '00000', '11111', '00000', '00000', '00000'], ':': ['0', '1', '1', '0', '1', '1', '0'], '/': ['00001', '00001', '00010', '00100', '01000', '10000', '10000'], '<': ['00010', '00100', '01000', '10000', '01000', '00100', '00010'], '>': ['01000', '00100', '00010', '00001', '00010', '00100', '01000'], '.': ['0', '0', '0', '0', '0', '1', '1'], ' ': ['000', '000', '000', '000', '000', '000', '000']}
FONT.update({'@':['0110110','1111111','1111111','0111110','0011100','0001000','0000000'],'~':['0110110','1001001','1000001','0100010','0010100','0001000','0000000'],'^':['1111110','1111110','0011000','0011000','0011000','0011000','0011000'],'#':['1111111','1001001','1001001','1111111','1001001','1001001','1111111']})
FONT.update({
 '↑':['0001000','0011100','0111110','0001000','0001000','0001000','0001000'],
 '↓':['0001000','0001000','0001000','0001000','0111110','0011100','0001000'],
 '←':['0001000','0011000','0111000','1111111','0111000','0011000','0001000'],
 '→':['0001000','0001100','0001110','1111111','0001110','0001100','0001000'],
 ',':['00','00','00','00','01','01','10'],
})
FONT['&']=['0011100','0100010','1001001','1001101','1000001','0100010','0011100']
CHARS=' ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789!?+-:/<>.@~^#&'
P=[['17263F','FFF0CB','557A92','99D7E5'],['281B18','623627','A9542D','DA874D'],['081624','CDBF9D','91CADE','F6F9E8'],['17263F','FFF0CB','D5665F','883F4D'],['17263F','FFF0CB','F4CD70','A67D66'],['17263F','254333','4D8751','9BCB62'],['A9542D','CDBF9D','623627','F6F9E8'],['17263F','402E3A','EFB382','C64132']]
SP=[['17263F','17263F','FFD49C','398DE0'],['17263F','402E3A','EFB382','C64132'],['17263F','17263F','F4C75B','FFF0CB'],['17263F','472C3C','C86B59','F0A277'],['17263F','17263F','FFF0CB','86CAD2'],['17263F','17263F','B3D99A','FFF0CB'],['17263F','17263F','FFD49C','FFF0CB'],['17263F','17263F','D9946D','FFF0CB']]
RGB=[[tuple(bytes.fromhex(c)) for c in p] for p in P]
SP[5]=['17263F','26354B','FFD49C','55BCAC']
SP[6]=['17263F','4B2844','FFD49C','D789D8']
SP[7]=['17263F','A83A29','FF873F','FFF0A0']
class C:
 def __init__(self,height=144):self.im=Image.new('L',(160,height));self.d=ImageDraw.Draw(self.im);self.a=[[0]*20 for _ in range(height//8)]
 def pal(self,x,y,w,h,p):
  for yy in range(y//8,(y+h+7)//8):
   for xx in range(x//8,(x+w+7)//8):self.a[yy][xx]=p
 def box(self,b,c):self.d.rectangle(b,fill=c)
 def text(self,s,x,y,c=1,z=1):
  for ch in s:
   for yy,row in enumerate(FONT[ch]):
    for xx,v in enumerate(row):
     if v=='1':self.box((x+xx*z,y+yy*z,x+(xx+1)*z-1,y+(yy+1)*z-1),c)
   x+=(len(FONT[ch][0])+1)*z
 def center(self,s,y,c=1,z=1):self.text(s,(160-(sum(len(FONT[ch][0])+1 for ch in s)-1)*z)//2,y,c,z)
 def save(self,name):
  im=Image.new('RGB',self.im.size)
  for y in range(self.im.height):
   for x in range(160):im.putpixel((x,y),RGB[self.a[y//8][x//8]][self.im.getpixel((x,y))])
  im.save(R/'art/felix'/f'{name}.png');return im
# Felix: native 24x24, hand-authored outline, cap, cheek, overalls and boots.
def hero(hammer=False,walk=False):
 im=Image.new('L',(24,32));d=ImageDraw.Draw(im)
 d.rectangle((7,2,16,3),fill=1);d.rectangle((5,4,18,8),fill=1);d.rectangle((6,4,17,7),fill=3);d.rectangle((8,3,15,4),fill=3)
 d.rectangle((5,8,20,9),fill=1);d.rectangle((6,8,19,8),fill=3);d.rectangle((7,10,17,16),fill=1)
 d.rectangle((8,10,16,15),fill=2);d.rectangle((17,12,19,13),fill=2);d.point((15,11),fill=1);d.rectangle((7,10,8,12),fill=1)
 d.rectangle((10,16,16,16),fill=1);d.rectangle((7,17,17,22),fill=1);d.rectangle((8,17,16,21),fill=3)
 d.rectangle((5,18,7,21),fill=2);d.rectangle((17,18,19,21),fill=2)
 d.rectangle((9,17,10,20),fill=2);d.rectangle((14,17,15,20),fill=2);d.point((10,19),fill=1);d.point((14,19),fill=1)
 d.rectangle((8,22,11,25),fill=1);d.rectangle((14,22,17,25),fill=1);d.rectangle((9,22,11,24),fill=3);d.rectangle((14,22,16,24),fill=3)
 d.rectangle((6,25,11,26),fill=1);d.rectangle((14,25,19,26),fill=1)
 if hammer:
  d.rectangle((17,18,21,20),fill=2);d.rectangle((20,14,22,19),fill=2)
 if walk:
  d.rectangle((6,25,11,26),fill=0);d.rectangle((5,23,10,25),fill=1)
 return im
H=[hero(),hero(True),hero(False,True)]
def ralph(raised=False):
 im=Image.new('L',(32,32));d=ImageDraw.Draw(im)
 d.polygon([(9,3),(12,1),(17,2),(20,1),(23,4),(25,7),(24,12),(8,12),(7,7)],fill=1)
 d.rectangle((10,6,22,16),fill=2);d.rectangle((9,7,11,10),fill=1);d.rectangle((21,6,23,8),fill=1)
 d.rectangle((12,9,14,10),fill=1);d.rectangle((19,9,21,10),fill=1);d.line((12,12,20,13),fill=1)
 d.polygon([(10,16),(21,16),(26,19),(25,26),(7,26),(5,19)],fill=1)
 d.polygon([(11,16),(15,19),(18,16),(23,18),(24,24),(8,24),(8,18)],fill=3)
 d.line((16,18,16,24),fill=1);d.rectangle((7,25,24,28),fill=1);d.rectangle((6,29,14,31),fill=1);d.rectangle((19,29,27,31),fill=1)
 d.rectangle((1,18,7,25),fill=1);d.rectangle((2,18,6,23),fill=2);d.rectangle((0,23,8,27),fill=1);d.rectangle((1,23,7,26),fill=2)
 if raised:
  d.rectangle((25,9,30,20),fill=1);d.rectangle((26,10,29,19),fill=2);d.rectangle((23,5,31,12),fill=1);d.rectangle((24,6,30,11),fill=2)
 else:
  d.rectangle((24,18,30,25),fill=1);d.rectangle((25,18,29,23),fill=2);d.rectangle((23,23,31,27),fill=1);d.rectangle((24,23,30,26),fill=2)
 return im
RA=[ralph(),ralph(True)]
# Hammer / brick / sparkle all one 8x16 OAM object.
hm=Image.new('L',(8,16));d=ImageDraw.Draw(hm);d.rectangle((3,5,4,14),fill=1);d.rectangle((3,5,3,13),fill=2);d.rectangle((0,1,7,6),fill=1);d.rectangle((1,2,6,5),fill=2);d.line((1,2,5,2),fill=3)
br=Image.new('L',(8,16));d=ImageDraw.Draw(br);d.rectangle((0,2,7,8),fill=1);d.rectangle((1,3,6,7),fill=2);d.line((1,3,6,3),fill=3);d.line((4,4,4,6),fill=3)
st=Image.new('L',(8,16));d=ImageDraw.Draw(st);d.line((3,0,3,6),fill=2);d.line((0,3,6,3),fill=2);d.point((2,2),fill=3);d.point((4,4),fill=3)
# Static background: brickwork, cornice, windows and planters.
WORLD_H=368
g=C(WORLD_H);g.pal(16,40,128,WORLD_H-40,1)
g.box((16,40,143,WORLD_H-1),2)
for y in range(40,WORLD_H,8):
 g.box((16,y,143,y),1)
 for x in range(16+(8 if (y//8)%2 else 0),144,16):g.box((x,y,x,y+7),1)
for x in (16,136):
 g.pal(x,40,8,WORLD_H-40,4);g.box((x,40,x+7,WORLD_H-1),3);g.box((x,40,x+1,WORLD_H-1),1)
g.pal(16,40,128,8,4);g.box((12,40,147,42),1);g.box((16,43,143,45),2);g.box((16,46,143,47),3)
for y in range(72,WORLD_H,32):
 g.pal(16,y,128,8,4);g.box((16,y+1,143,y+3),1);g.box((16,y+4,143,y+5),2);g.box((16,y+6,143,y+7),3)
# Fire escapes: paired rails, frequent rungs, and projecting landing cages.
for x in (0,148):
 g.box((x+3,8,x+3,WORLD_H-1),2);g.box((x+9,8,x+9,WORLD_H-1),2)
 for y in range(10,WORLD_H,5):g.box((x+3,y,x+9,y),2)
 for y in range(40,WORLD_H,32):
  g.box((x,y-13,x+11,y-12),2);g.box((x,y,x+11,y+1),2)
  for xx in range(x,x+12,3):g.box((xx,y-12,xx,y),2)
# The rooftop is open sky; the runtime chooses the sun or moon tile group.
# Native window tiles: 32x24, palette changes light up the repaired panes.
WINDOWS=[]
for damage in range(3):
 im=Image.new('L',(32,24),0);d=ImageDraw.Draw(im)
 for yy in (0,8,16):
  d.line((0,yy,4,yy),fill=2);d.line((27,yy,31,yy),fill=2)
 d.line((2,1,2,7),fill=2);d.line((29,9,29,15),fill=2)
 # Narrow stone sash frame with two stacked panes and a projecting sill.
 d.rectangle((5,0,26,22),fill=1);d.rectangle((7,2,24,20),fill=0)
 d.rectangle((9,3,22,9),fill=2);d.rectangle((9,12,22,19),fill=2)
 d.rectangle((7,10,24,11),fill=1);d.rectangle((3,22,28,23),fill=1)
 d.line((10,8,15,3),fill=3);d.line((15,8,20,3),fill=3)
 d.line((10,18,16,12),fill=3);d.line((15,18,21,12),fill=3)
 if damage:
  d.rectangle((9,12,22,19),fill=0)
  d.polygon([(9,12),(19,12),(16,14),(17,16),(12,19),(9,19)],fill=2)
  d.line((10,17,14,13),fill=3)
  if damage==2:
   d.rectangle((9,3,22,9),fill=0)
   d.polygon([(9,3),(15,3),(13,5),(14,6),(10,9),(9,9)],fill=2)
 WINDOWS.append(im)
for r in range(10):
 for c in range(3):g.im.paste(WINDOWS[2],(24+c*40,48+r*32));g.pal(24+c*40,48+r*32,32,24,2)
# Title artwork uses the same native visual language and large portraits.
t=C();t.pal(0,0,160,144,1);t.box((0,0,159,143),0)
for y in range(0,144,8):
 t.box((0,y,159,y),1)
 for x in range((y//8%2)*8,160,16):t.box((x,y,x,y+7),1)
t.box((8,4,151,143),0)
t.pal(8,0,144,80,4);t.box((8,4,151,77),2);t.box((10,6,149,75),1);t.box((12,8,147,73),0)
t.pal(16,8,128,64,1);t.center('FIX IT',10,2,4);t.center('FELIX',42,2,4)
for yy in range(11,70,4):
 for xx in range(16,144):
  if t.im.getpixel((xx,yy))==2:t.im.putpixel((xx,yy),0)
 for xx in range(16+(4 if (yy//4)&1 else 0),144,8):
  for ry in range(yy+1,min(yy+4,70)):
   if t.im.getpixel((xx,ry))==2:t.im.putpixel((xx,ry),0)
t.pal(128,64,16,16,0);t.text('JR.',127,67,3)
t.pal(8,80,144,64,0)
t.pal(32,96,96,32,0)
t.d.rounded_rectangle((36,120,123,140),radius=10,fill=2)
t.d.rounded_rectangle((37,118,122,137),radius=10,fill=1)
t.center('START',124,0)
res=C();res.pal(0,0,160,144,0);res.center('GAME',12,1,2);res.center('OVER',32,3,2);res.center('SCORE',112,1)
# Tile packing reserves a shared readable native UI font.
def bt(im):
 z=[]
 for y in range(8):
  a=b=0
  for x in range(8):v=im.getpixel((x,y));a=(a<<1)|(v&1);b=(b<<1)|(v>>1)
  z.extend((a,b))
 return tuple(z)
ft=[]
for ch in CHARS:
 im=Image.new('L',(8,8));d=ImageDraw.Draw(im)
 for y,row in enumerate(FONT[ch]):
  for x,v in enumerate(row):
   if v=='1':d.point((x+(0 if ch in '@~^#' else 1),y),fill=2 if ch in '@^' else 1)
 ft.append(bt(im))
def resident(wave=False,woman=False):
 im=Image.new('L',(16,32));d=ImageDraw.Draw(im)
 # Eight-pixel silhouettes, 20 pixels tall, anchored with feet on the roof.
 d.rectangle((2,12,5,12),fill=1);d.rectangle((1,13,6,18),fill=1)
 d.rectangle((2,14,5,17),fill=2);d.point((3,15),fill=1);d.point((5,15),fill=1)
 d.rectangle((2,19,5,25),fill=3);d.rectangle((3,18,4,19),fill=2)
 if woman:
  d.rectangle((1,16,1,21),fill=1);d.rectangle((6,16,6,21),fill=1)
  d.polygon([(2,21),(5,21),(6,27),(1,27)],fill=3)
  d.rectangle((2,28,2,30),fill=2);d.rectangle((5,28,5,30),fill=2)
  d.point((5,13),fill=3)
 else:
  d.line((3,20,3,24),fill=1);d.point((4,20),fill=2)
  d.rectangle((2,26,3,30),fill=1);d.rectangle((5,26,5,30),fill=1)
 d.line((1,31,3,31),fill=1);d.line((5,31,6,31),fill=1)
 if wave:
  d.line((0,15,0,21),fill=2);d.line((7,15,7,21),fill=2)
 else:
  d.line((1,21,1,24),fill=2);d.line((6,21,6,24),fill=2)
 return im
NPC=[resident(),resident(True)]
WOMEN=[resident(False,True),resident(True,True)]

def pack(c,windows=False):
 tiles=ft.copy();m=[]
 def add(tile):
  if tile not in tiles:tiles.append(tile)
  return tiles.index(tile)
 for y in range(0,c.im.height,8):
  for x in range(0,160,8):m.append(add(bt(c.im.crop((x,y,x+8,y+8)))))
 ws=[]
 if windows:
  for im in WINDOWS:ws.extend(add(bt(im.crop((x,y,x+8,y+8)))) for y in range(0,24,8) for x in range(0,32,8))
  for im in NPC:ws.extend(add(bt(im.crop((x,y,x+8,y+8)))) for y in range(0,32,8) for x in range(0,16,8))
  for y in range(0,40,8):
   for x in range(0,160,8):ws.append(add(bt(ground.im.crop((x,y,x+8,y+8)))))
  for im in sky_icons:
   ws.extend(add(bt(im.crop((x,y,x+8,y+8)))) for y in (0,8) for x in (0,8))
 assert len(tiles)<256,len(tiles)
 return tiles,m,sum(c.a,[]),ws
# Residents are transparent sprites, allowing distinct clothes in day and night.
card=C();card.pal(0,0,160,144,0)
# Stone ground floor: arched entrance, blue awning, glass doors and planters.
ground=C(40);ground.pal(16,0,128,40,4);ground.box((16,0,143,39),3)
for x in (3,151):
 ground.box((x,0,x,39),2);ground.box((x+6,0,x+6,39),2)
 for y in range(0,40,5):ground.box((x,y,x+6,y),2)
for x in (16,56,96,136):
 ground.box((x,0,x+5,39),1);ground.box((x+5,0,x+6,39),2)
ground.box((16,0,143,2),1);ground.box((16,37,143,39),1)
ground.pal(64,0,32,40,2);ground.box((64,0,95,39),1)
ground.d.pieslice((65,0,94,23),180,360,fill=3)
ground.box((67,11,92,36),0);ground.box((69,15,78,34),2);ground.box((81,15,90,34),2)
ground.d.line((70,22,76,16),fill=3);ground.d.line((82,33,89,26),fill=3)
ground.box((66,10,93,14),0);ground.box((66,14,93,15),3)
for x in range(67,93,5):ground.box((x,10,x+1,13),2)
ground.box((77,25,78,26),3);ground.box((81,25,82,26),3)
ground.pal(24,0,24,24,2);ground.pal(112,0,24,24,2)
for x in (24,112):
 ground.box((x,0,x+23,23),1);ground.box((x+3,3,x+20,19),0);ground.box((x+5,4,x+18,18),2)
 ground.d.line((x+6,12,x+13,5),fill=3);ground.box((x+2,20,x+21,22),3)
for x in (24,112):
 ground.pal(x,24,24,16,5);ground.box((x,24,x+23,39),0)
 for xx in (x+3,x+10,x+17):ground.d.ellipse((xx,24,xx+6,31),fill=2)
 ground.box((x+1,32,x+22,36),1);ground.box((x+3,37,x+20,38),1)
 ground.d.line((x+1,32,x+22,32),fill=3)
moon=Image.new('L',(16,16));d=ImageDraw.Draw(moon);d.ellipse((2,1,13,12),fill=1);d.ellipse((6,0,15,9),fill=0)
sun=Image.new('L',(16,16));d=ImageDraw.Draw(sun);d.ellipse((4,4,11,11),fill=3)
for points in ((7,0,7,2),(7,13,7,15),(0,7,2,7),(13,7,15,7),(2,2,3,3),(12,12,13,13),(12,3,13,2),(2,13,3,12)):d.line(points,fill=3)
sky_icons=[moon,sun]
brand,brand_palettes=make_brand(C,R)
packs=[pack(t),pack(g,True),pack(res),pack(card),pack(brand)]
warn=Image.new('L',(8,16));d=ImageDraw.Draw(warn);d.rectangle((2,0,5,7),fill=1);d.rectangle((3,1,4,6),fill=2);d.rectangle((2,9,5,11),fill=1);d.rectangle((3,9,4,10),fill=2)
tumble=RA[0].rotate(90)
heavy=Image.new('L',(8,16));d=ImageDraw.Draw(heavy)
d.rectangle((0,0,7,12),fill=1);d.rectangle((1,1,6,11),fill=2);d.line((1,1,6,1),fill=3);d.line((1,2,1,10),fill=3)
d.line((3,3,5,5,2,8,4,10),fill=1)
arrow=Image.new('L',(8,16));d=ImageDraw.Draw(arrow);d.polygon([(3,1),(0,5),(2,5),(2,12),(5,12),(5,5),(7,5)],fill=2)
# Slumped crying pose, with raised hands and squeezed-shut eyes.
cry=hero();d=ImageDraw.Draw(cry)
d.rectangle((8,10,16,15),fill=2)
d.line((9,11,11,12,9,13),fill=1);d.line((16,11,14,12,16,13),fill=1)
d.line((11,15,12,14,14,15),fill=1)
d.rectangle((5,18,7,21),fill=0);d.rectangle((17,18,19,21),fill=0)
d.rectangle((5,15,8,19),fill=1);d.rectangle((6,14,9,17),fill=2)
d.rectangle((17,15,20,19),fill=1);d.rectangle((16,14,19,17),fill=2)
tear=Image.new('L',(8,16));d=ImageDraw.Draw(tear)
d.polygon([(3,0),(1,4),(1,6),(3,8),(5,6),(5,4)],fill=3);d.line((2,4,2,6),fill=2)
hammer_side=Image.new('L',(8,16));d=ImageDraw.Draw(hammer_side)
d.rectangle((0,5,6,7),fill=1);d.rectangle((0,5,5,6),fill=2)
d.rectangle((4,1,7,11),fill=1);d.rectangle((5,2,7,10),fill=2);d.line((5,2,5,9),fill=3)
medal=Image.new('L',(8,16));d=ImageDraw.Draw(medal)
d.line((0,0,3,6,6,0),fill=1,width=2)
d.polygon([(3,6),(6,8),(6,11),(3,13),(0,11),(0,8)],fill=2)
d.line((2,8,4,8),fill=3);d.point((1,9),fill=3)
cloud=Image.new('L',(16,16));d=ImageDraw.Draw(cloud)
d.ellipse((1,5,9,11),fill=2);d.ellipse((5,2,13,11),fill=2);d.ellipse((10,6,15,11),fill=2);d.line((2,11,14,11),fill=3)
heart=Image.new('L',(8,16));d=ImageDraw.Draw(heart)
d.polygon([(0,3),(1,1),(2,1),(4,3),(5,1),(6,1),(7,3),(7,6),(4,10),(0,6)],fill=1)
d.polygon([(1,3),(2,2),(4,4),(6,2),(6,6),(4,8),(1,5)],fill=3);d.point((2,3),fill=2)
flames=[]
for frame in range(2):
 im=Image.new('L',(8,16));d=ImageDraw.Draw(im)
 d.polygon([(0,10),(0,6),(2,8),(2,1+frame*2),(4,5),(6,frame),(6,7),(7,5),(7,13),(1,13)],fill=2)
 d.polygon([(2,11),(2,7),(4,9),(5,5),(6,11)],fill=3)
 d.rectangle((0,10,7,15),fill=1);d.rectangle((1,11,6,14),fill=2)
 d.line((1,11,6,11),fill=3);d.line((4,12,4,14),fill=1)
 flames.append(im)
ow=Image.new('L',(16,16));d=ImageDraw.Draw(ow)
d.rounded_rectangle((0,0,15,11),radius=2,fill=1);d.rounded_rectangle((1,1,14,10),radius=1,fill=2)
d.polygon([(9,10),(12,14),(12,10)],fill=1)
for xx,rows in [(2,['111','101','101','101','111']),(6,['10101','10101','10101','10101','01110']),(12,['1','1','1','0','1'])]:
 for yy,row in enumerate(rows):
  for x,v in enumerate(row):
   if v=='1':d.point((xx+x,3+yy),fill=1)

sprites=[];offsets=[]
for im in H+RA+[hm,br,st,warn,tumble]+NPC+[heavy,arrow,cry,tear,hammer_side]:
 offsets.append(len(sprites))
 for y in range(0,im.height,16):
  for x in range(0,im.width,8):
   for yy in (y,y+8):sprites.append(bt(im.crop((x,yy,x+8,yy+8))))
assert len(sprites)<=128

def arr(name,a,typ='uint8_t'):
 return f'static const {typ} {name}[]={{\n'+',\n'.join(','.join(str(x) for x in a[i:i+24]) for i in range(0,len(a),24))+'\n};\n'
s='#pragma bank 255\n#include <gb/gb.h>\n#include <gb/cgb.h>\n#include "felix_assets.h"\n'
for i,(ts,mp,at,ws) in enumerate(packs[:4]):
 s+=arr('ff_tiles'+str(i),[v for t in ts for v in t])+arr('ff_map'+str(i),mp)+arr('ff_attr'+str(i),at)
 if ws:s+=arr('ff_windows',ws)
s+=arr('ff_sprites',[v for t in sprites for v in t])
s+=arr('ff_medal',[v for y in (0,8) for v in bt(medal.crop((0,y,8,y+8)))])
s+=arr('ff_cloud',[v for x in (0,8) for y in (0,8) for v in bt(cloud.crop((x,y,x+8,y+8)))]+[v for y in (0,8) for v in bt(heart.crop((0,y,8,y+8)))])
s+=arr('ff_extra',[v for im in WOMEN for y in (0,8,16,24) for v in bt(im.crop((0,y,8,y+8)))]+[v for im in flames for y in (0,8) for v in bt(im.crop((0,y,8,y+8)))]+[v for x in (0,8) for y in (0,8) for v in bt(ow.crop((x,y,x+8,y+8)))])
s+=arr('ff_ground_attr',sum(ground.a,[]))
s+='void ff_party_art(void) BANKED {static const uint16_t p[4]={0,1082,10079,28671};set_sprite_data(112,2,ff_medal);set_sprite_palette(7,1,p);}\n'
for name,pals in [('ff_bgpal',P),('ff_objpal',SP)]:
 vals=[]
 for p in pals:
  for h in p:r,gc,b=bytes.fromhex(h);vals.append((r>>3)|((gc>>3)<<5)|((b>>3)<<10))
 s+=arr(name,vals,'uint16_t')
s+='static uint8_t ff_panes[30],ff_view_top=255,ff_cheer,ff_roof_warn=255,ff_ground_row=26,ff_day;\n'
brand_source='#pragma bank 255\n#include <gb/gb.h>\n#include <gb/cgb.h>\n#include "felix_assets.h"\n'
ts,mp,at,ws=packs[4]
brand_source+=arr('ff_brand_tiles',[v for t in ts for v in t])+arr('ff_brand_map',mp)+arr('ff_brand_attr',at)
brand_source+=arr('ff_brand_palette',[(r>>3)|((gc>>3)<<5)|((b>>3)<<10) for pal in brand_palettes for r,gc,b in pal],'uint16_t')
brand_source+=f'void ff_load_brand(void) BANKED {{VBK_REG=0;set_bkg_data(0,{len(ts)},ff_brand_tiles);set_bkg_tiles(0,0,20,18,ff_brand_map);VBK_REG=1;set_bkg_tiles(0,0,20,18,ff_brand_attr);VBK_REG=0;}}\n'
brand_source+='void ff_splash_fade(uint8_t level) BANKED {uint16_t colors[32],v;uint8_t i;for(i=0;i<32;i++){v=ff_brand_palette[i];colors[i]=(((v&31)*level)>>2)|(((((v>>5)&31)*level)>>2)<<5)|(((((v>>10)&31)*level)>>2)<<10);}set_bkg_palette(0,8,colors);}\n'
(E/'src/felix_brand.c').write_text(brand_source)
s+='void ff_load_screen(uint8_t n) BANKED { uint8_t i;VBK_REG=0;switch(n){\n'
for i,(ts,mp,at,ws) in enumerate(packs[:4]):s+=f'case {i}:set_bkg_data(0,{len(ts)},ff_tiles{i});set_bkg_tiles(0,0,20,{min(32,len(mp)//20)},ff_map{i});VBK_REG=1;set_bkg_tiles(0,0,20,{min(32,len(at)//20)},ff_attr{i});break;\n'
s+=f'}}VBK_REG=0;set_bkg_palette(0,8,ff_bgpal);set_sprite_palette(0,8,ff_objpal);set_sprite_data(0,{len(sprites)},ff_sprites);VBK_REG=1;set_sprite_data(0,6,ff_cloud);set_sprite_data(6,16,ff_extra);VBK_REG=0;if(n==1){{for(i=0;i<30;i++)ff_panes[i]=2;ff_view_top=255;ff_cheer=0;ff_roof_warn=255;ff_scroll_map(0);}}}}\n'
s+='''/* Stream virtual building rows into the hardware's 32-row circular map. */
static void ff_stream_row(uint8_t row){
 uint8_t t[20],a[20],i,col,x,floor,part,damage;uint16_t offset=(uint16_t)row*20;
 for(i=0;i<20;i++){t[i]=row<46?ff_map1[offset+i]:0;a[i]=row<46?ff_attr1[offset+i]:0;}
 if(row==1 || row==2){for(i=0;i<2;i++){t[13+i]=ff_windows[152+ff_day*4+(row-1)*2+i];a[13+i]=0;}}
 if(row>=ff_ground_row && row<ff_ground_row+5){for(i=0;i<20;i++){t[i]=ff_windows[52+(row-ff_ground_row)*20+i];a[i]=ff_ground_attr[(row-ff_ground_row)*20+i];}}
 if(row>=6 && row<ff_ground_row){
  floor=(row-6)/4;part=(row-6)%4;
  if(part<3)for(col=0;col<3;col++){
   x=3+col*5;damage=ff_panes[floor*3+col];
   for(i=0;i<4;i++){t[x+i]=ff_windows[damage*12+part*4+i];a[x+i]=(i==0 || i==3)?6:2;}
  }
 }
 if(row==5 && ff_roof_warn<3){x=3+ff_roof_warn*5;t[x]=t[x+3]=0;t[x+1]=t[x+2]=37;for(i=0;i<4;i++)a[x+i]=3;}
 VBK_REG=1;set_bkg_tiles(0,row&31,20,1,a);VBK_REG=0;set_bkg_tiles(0,row&31,20,1,t);
}
void ff_scroll_map(uint16_t camera) BANKED {
 uint8_t top=camera>>3,i;
 if(top==ff_view_top)return;
 if(ff_view_top!=255 && top==ff_view_top+1)ff_stream_row(top+16);
 else if(ff_view_top!=255 && top+1==ff_view_top)ff_stream_row(top);
 else for(i=0;i<17;i++)ff_stream_row(top+i);
 ff_view_top=top;
}
void ff_ground_floor(uint8_t floors) BANKED {ff_ground_row=6+floors*4;ff_view_top=255;}
void ff_sky_style(uint8_t day) BANKED {
 uint16_t sky[4],people[4];uint8_t i;
 ff_day=day&1;for(i=0;i<4;i++){sky[i]=ff_bgpal[i];people[i]=ff_bgpal[28+i];}
 if(ff_day){sky[0]=27474;sky[2]=14725;sky[3]=10239;}
 people[0]=sky[0];set_bkg_palette(0,1,sky);set_bkg_palette(7,1,people);ff_view_top=255;
}
static uint8_t ff_visible_row(uint8_t row){return row>=ff_view_top && row<=ff_view_top+16;}
void ff_roof_people(uint8_t cheer) BANKED {
 ff_cheer=cheer;
}
uint8_t ff_people_pose(void) BANKED {return ff_cheer;}
void ff_roof_warning(uint8_t col) BANKED {ff_roof_warn=col;if(ff_visible_row(5))ff_stream_row(5);}
void ff_roof_restore(uint8_t col) BANKED {if(ff_roof_warn==col)ff_roof_warn=255;if(ff_visible_row(5))ff_stream_row(5);}
void ff_window(uint8_t col,uint8_t row,uint8_t damage) BANKED {
 uint8_t i,y=6+row*4;ff_panes[row*3+col]=damage;
 for(i=0;i<3;i++)if(ff_visible_row(y+i))ff_stream_row(y+i);
}
'''
styles=[P[1],['183B42','2F6670','4E9895','8CC7AF'],['252F4A','3E557F','6A83B5','B2C8E2'],['302842','5D477D','956CA5','D3A1C3'],['3E3028','806344','B89B61','E6CB8B']]
vals=[]
for pal in styles:
 for h in pal:
  red,green,blue=bytes.fromhex(h);vals.append((red>>3)|((green>>3)<<5)|((blue>>3)<<10))
s+=arr('ff_building_palettes',vals,'uint16_t')
s+='void ff_building_style(uint8_t building) BANKED {uint16_t border[4];const uint16_t *p=ff_building_palettes+(building%5)*4;set_bkg_palette(1,1,p);border[0]=p[2];border[1]=ff_bgpal[25];border[2]=p[1];border[3]=ff_bgpal[27];set_bkg_palette(6,1,border);}\n'
s+='void ff_black_card(void) BANKED { static const uint16_t p[4]={0,32735,15855,22300};set_bkg_palette(0,1,p); }\n'
s+='void ff_title_style(void) BANKED {static const uint16_t brick[4]={0,4199,1151,10815};static const uint16_t trim[4]={0,32735,13182,10997};set_bkg_palette(1,1,brick);set_bkg_palette(4,1,trim);}\n'
(E/'src/felix_assets.c').write_text(s)
(E/'include/felix_assets.h').write_text('#ifndef FELIX_ASSETS_H\n#define FELIX_ASSETS_H\n#include <gb/gb.h>\nvoid ff_load_screen(uint8_t n) BANKED;\nvoid ff_splash_fade(uint8_t level) BANKED;\nvoid ff_load_brand(void) BANKED;\nvoid ff_ground_floor(uint8_t floors) BANKED;\nvoid ff_sky_style(uint8_t day) BANKED;\nvoid ff_party_art(void) BANKED;\nvoid ff_title_style(void) BANKED;\nvoid ff_scroll_map(uint16_t camera) BANKED;\nvoid ff_building_style(uint8_t building) BANKED;\nvoid ff_roof_warning(uint8_t col) BANKED;\nvoid ff_window(uint8_t col,uint8_t row,uint8_t damage) BANKED;\nvoid ff_roof_restore(uint8_t col) BANKED;\nvoid ff_black_card(void) BANKED;\nvoid ff_roof_people(uint8_t cheer) BANKED;\nuint8_t ff_people_pose(void) BANKED;\n#endif\n')
for name,c in [('title',t),('building',g),('results',res),('ground-floor',ground)]:c.save(name)
# Authored preview, not claimed to be emulator evidence.
preview=g.save('building')
for im,xy,pal in [(H[0],(68,173),0),(RA[1],(64,10),1)]:
 for y in range(im.height):
  for x in range(im.width):
   v=im.getpixel((x,y))
   if v:preview.putpixel((xy[0]+x,xy[1]+y),tuple(bytes.fromhex(SP[pal][v])))
preview.save(R/'art/felix/game-concept.png')
print(json.dumps({'background_tiles':[len(p[0]) for p in packs],'sprite_tiles':len(sprites),'sprite_offsets':offsets}))

# Editable native-size sprite references with explicit transparent pixels.
for name,frames,pals,width in [('residents',NPC+WOMEN,[5,5,6,6],8),('flaming-bricks',flames,[7,7],8)]:
 sheet=Image.new('RGBA',(width*len(frames),frames[0].height))
 for n,(im,pal) in enumerate(zip(frames,pals)):
  for y in range(im.height):
   for x in range(width):
    value=im.getpixel((x,y))
    if value:sheet.putpixel((n*width+x,y),(*bytes.fromhex(SP[pal][value]),255))
 sheet.save(R/'art/felix'/f'{name}.png')
