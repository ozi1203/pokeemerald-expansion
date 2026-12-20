// GBA metatiles for the buildings of the valley. No external bitmaps.
// Each bank has at most 512 8x8 4bpp tiles. Layer 1 keeps the player in front.
import fs from 'node:fs';
import {fileURLToPath} from 'node:url';
import assert from 'node:assert/strict';
process.chdir(fileURLToPath(new URL('../..',import.meta.url)));
const dir='data/tilesets/quellgrund/';
const read=f=>fs.readFileSync(dir+f+'.bin');
const write=(f,v)=>fs.writeFileSync(dir+f+'.bin',v);
const json=p=>JSON.parse(fs.readFileSync(p,'utf8'));
const flat=(buf,id)=>Array.from({length:4},(_,i)=>buf.readUInt16LE(id*16+i*2));
const base=read('base_blocks');
const layouts=json('data/layouts/layouts.json');
function world(name){
  const entry=layouts.layouts.find(l=>l.name===name+'_Layout');
  const bytes=fs.readFileSync(entry.blockdata_filepath);
  return {set(x,y,id,flags){
    assert(x>=0&&y>=0&&x<entry.width&&y<entry.height);
    const p=(y*entry.width+x)*2;
    bytes.writeUInt16LE(id|(flags??(bytes.readUInt16LE(p)&0xfc00)),p);
  },save(){fs.writeFileSync(entry.blockdata_filepath,bytes)}};
}
class Bank{
  constructor(name){
    this.name=name; this.palette=read('palette');
    this.tiles=Buffer.alloc(16384); this.blocks=Buffer.alloc(8192);
    this.behaviors=Buffer.alloc(1024);
    this.ids=new Map(); this.metas=new Map();
  }
  colors(p,hex){
    const row=('101824 '+hex).split(' ');
    assert.equal(row.length,16);
    row.forEach((v,i)=>{
      const [r,g,b]=Buffer.from(v,'hex');
      this.palette.writeUInt16LE((r>>3)|((g>>3)<<5)|((b>>3)<<10),32*p+2*i);
    });
  }
  tile(s,x,y,p){
    const data=Buffer.alloc(32);
    for(let i=0;i<64;i++){
      const c=s.pixels[(y+(i>>3))*s.w+x+(i&7)];
      data[i>>1]|=c<<(4*(i&1));
    }
    const key=data.toString('hex');
    if(!this.ids.has(key)){
      const n=this.ids.size;
      for(let f=0;f<4;f++){
        let flipped=Buffer.alloc(32);
        for(let i=0;i<64;i++){
          const src=i^((f&1)?7:0)^((f&2)?56:0);
          flipped[i>>1]|=((data[src>>1]>>(4*(src&1)))&15)<<(4*(i&1));
        }
        const id=this.ids.get(flipped.toString('hex'));
        if(id!==undefined)return (p<<12)|(f<<10)|id;
      }
      this.ids.set(key,n+512); data.copy(this.tiles,n*32);
    }
    return (p<<12)|this.ids.get(key);
  }
  cell(s,x,y,p=6){return [0,1,2,3].map(i=>this.tile(s,16*x+(i%2)*8,16*y+(i>>1)*8,p));}
  block(under,over=[0,0,0,0],behavior=0){
    const arr=under.concat(over),key=arr.join('.')+'@'+behavior;
    if(!this.metas.has(key)){
      const n=this.metas.size;
      assert(n<511);
      this.metas.set(key,n+512);
      arr.forEach((v,i)=>this.blocks.writeUInt16LE(v,n*16+i*2));
      this.behaviors.writeUInt16LE(0x1000|behavior,n*2);
    }
    return this.metas.get(key);
  }
  save(){
    console.log(this.name,this.ids.size,'tiles,',this.metas.size,'blocks');
    assert(this.ids.size<=512);
    write(this.name,this.tiles);write(this.name+'_blocks',this.blocks);
    write(this.name+'_behavior',this.behaviors);
    write(this.name==='room'?'room_palette':'palette',this.palette);
  }
}
class Sheet{
  constructor(w=1,h=1,c=0){
    this.w=w*16;this.h=h*16;this.pixels=new Uint8Array(this.w*this.h).fill(c);
  }
  dot(x,y,c){if(x>=0&&y>=0&&x<this.w&&y<this.h)this.pixels[y*this.w+x]=c;}
  box(x,y,w,h,c){for(let j=y;j<y+h;j++)for(let i=x;i<x+w;i++)this.dot(i,j,c);}
  oval(x,y,rx,ry,c){
    for(let v=-ry;v<=ry;v++){
      const dx=Math.round(rx*Math.sqrt(1-v*v/((ry+.1)*(ry+.1))));
      this.box(x-dx,y+v,2*dx+1,1,c);
    }
  }
  line(x,y,u,v,c){
    const n=Math.max(Math.abs(x-u),Math.abs(y-v),1);
    for(let i=0;i<=n;i++)this.dot(Math.round(x+(u-x)*i/n),Math.round(y+(v-y)*i/n),c);
  }
  panel(x,y,w,h,color,edge=1){
    this.box(x,y,w,h,edge); this.box(x+1,y+1,w-2,h-2,color);
  }
  round(x,y,w,h,r,c){
    for(let j=0;j<h;j++){
      const d=Math.max(0,r-Math.min(j,h-1-j));
      const q=r-Math.round(Math.sqrt(r*r-d*d));
      this.box(x+q,y+j,w-2*q,1,c);
    }
  }
}
const out=new Bank('detail');
// Outline, walnut, oak, amber, 4 roof tones, plaster, cream, white, glass, reflection, foliage.
for(const [id,ramp] of [
  [6,'843e39 b9533a df7241 ffaa5c'],[7,'255867 287e86 45a6a4 85d3bc'],
  [11,'32466e 40689a 548fbd 8ac6e0'],[12,'912b46 c44152 ef6059 ff9980']
])out.colors(id,'252336 563642 98604b e8a968 '+ramp+' d0a684 ffdda5 fff6da 326181 89d4e5 306056 89bb50');

function panes(s,x,y,w,h){
  s.panel(x-1,y-1,w+2,h+2,2);
  s.panel(x,y,w,h,12);
  for(let i=0;i<w-3;i++)s.box(x+2+i,y+3,1,h-5,13);
  for(let i=0;i<3;i++)s.line(x+3+i,y+h-4,x+w-4+i,y+4, i===1?13:11);
  s.box(x+w/2-1,y+1,2,h-2,2);s.box(x+1,y+5,w-2,1,2);
  s.box(x-2,y+h,w+4,2,2);s.box(x-1,y+h,w+2,1,4);
}
function planter(s,x,y,w){
  s.panel(x,y,w,6,3);s.box(x+1,y+1,w-2,1,4);
  for(let i=0;i<w-3;i+=3){
    s.oval(x+2+i,y-1,2,2,14);s.box(x+1+i,y-2,2,2,15);
    s.dot(x+2+i,y-3,i%2?11:8);s.dot(x+3+i,y-2,i%2?4:11);
  }
}
function stoop(s,x,glass){
  s.round(x-12,44,24,36,5,1);s.round(x-10,46,20,33,4,3);
  s.panel(x-9,48,18,30,glass?12:2);
  if(glass){
    for(const i of [x-7,x+1]){
      s.box(i,50,6,21,12);s.box(i,52,6,10,13);
      s.line(i,60,i+5,55,11);s.line(i,61,i+5,56,11);s.box(i,65,6,1,11);
      s.box(i,73,6,1,13);
    }
  }else{
    for(let i=x-7;i<x+8;i+=4){s.box(i,51,3,24,3);s.box(i,52,1,20,4);}
    s.panel(x-6,50,12,11,12);s.box(x-4,52,8,7,13);s.box(x-1,51,2,9,2);
    s.box(x-5,55,10,1,2);s.panel(x+3,64,4,5,4);s.dot(x+4,65,11);
  }
  s.box(x-10,76,20,4,2);s.box(x-9,76,18,1,11);s.box(x-9,77,18,2,9);
}
function cottage(gable){
  const s=new Sheet(5,5);
  s.round(2,34,77,46,6,1);s.box(5,40,70,37,9);s.box(6,47,68,22,10);
  for(let x of [4,27,50,72]){s.panel(x,42,4,29,3);s.box(x+1,45,1,21,4);}
  for(let y of [70,74])for(let x=5;x<73;x+=10){
    s.box(x,y,9,4,2);s.box(x,y,9,3,3);s.box(x,y,8,1,9);
  }
  for(const x of [10,54]){panes(s,x,48,16,14);planter(s,x-2,63,20);}
  stoop(s,40,false);
  const c=gable?57:15;
  s.panel(c,1,9,20,3);s.box(c+2,3,3,10,9);s.panel(c-2,0,13,5,3);s.box(c-1,1,11,1,10);
  for(let y=7;y<=41;y++){
    const d=Math.max(0,Math.floor((42-y)/3));
    s.box(d,y,80-2*d,1,1);
    s.box(d+2,y,76-2*d,1,[5,7,7,6,6,5][y%6]);
    for(let x=(Math.floor(y/6)%2?2:6);x<78;x+=8)if(x>d+2&&x<76-d){
      s.dot(x,y,5);if(y%6===1)s.box(x+1,y,4,1,8);
      if(y%6===4)s.dot(x+1,y,5);
    }
    s.dot(d+1,y,8);s.dot(78-d,y,5);
  }
  s.panel(10,6,60,5,6);s.box(12,7,55,1,8);
  s.panel(0,40,80,5,2);s.box(1,40,78,1,4);
  if(gable){
    for(let j=0;j<21;j++){
      s.box(39-j,15+j,2*j+2,1,1);s.box(42-j,15+j,2*j-4,1,3);
      s.box(44-j,15+j,2*j-8,1,10);
      s.dot(40-j,15+j,4);s.dot(39+j,15+j,4);
    }
    s.panel(22,35,36,10,9);s.box(25,36,30,6,10);
    s.oval(40,34,8,8,1);s.oval(40,34,6,6,12);s.oval(40,33,5,5,13);
    s.box(39,28,2,13,2);s.box(34,33,13,2,2);s.box(41,30,2,2,11);
  }else for(const x of [16,49]){
    s.panel(x,19,16,17,2);s.box(x+1,21,14,14,10);
    panes(s,x+3,22,10,11);s.panel(x-2,17,20,5,3);s.box(x-1,18,18,1,8);
  }
  s.panel(25,43,30,5,3);s.box(26,44,28,1,4);
  return s;
}
function hall(kind){
  const s=new Sheet(7,5);
  const care=kind==='care',shop=kind==='shop';
  s.round(3,25,106,55,8,1);s.round(5,27,102,50,6,9);
  s.box(6,40,100,28,11);s.box(5,68,102,4,2);s.box(6,68,100,2,4);
  for(const x of [7,35,73,101]){s.box(x,40,4,30,9);s.box(x,40,1,30,2);}
  for(const x of [13,77]){panes(s,x,44,22,19);planter(s,x,65,22);}
  stoop(s,56,true);
  if(care){
    s.round(1,7,110,37,15,1);s.round(3,9,106,33,13,5);
    s.round(4,10,104,27,12,6);s.round(6,11,100,20,11,7);
    s.round(9,12,94,10,5,8);s.box(15,13,80,1,11);
    for(let x of [19,26,84,91]){s.box(x,13,2,19,6);s.box(x+2,14,1,15,8);}
    s.round(1,32,110,11,5,1);s.round(3,33,106,7,3,9);s.box(5,33,102,4,11);
    s.round(37,8,38,38,8,1);s.round(39,10,34,34,7,5);s.round(40,10,32,32,7,11);
    s.oval(56,26,13,13,6);s.oval(56,25,12,12,7);
    s.oval(52,23,4,4,11);s.oval(60,23,4,4,11);
    for(let i=0;i<=8;i++)s.box(48+i,25+i,17-2*i,1,11);
  }else{
    s.round(2,9,108,31,6,1);s.round(4,10,104,28,6,5);
    for(let i=0;i<3;i++){
      s.box(5,13+6*i,102,5,6);s.box(5,13+6*i,102,2,7);
      for(let x=7;x<105;x+=8)s.box(x,13+6*i,1,5,5);
    }
    s.panel(4,8,104,6,7);s.box(5,9,102,2,8);
    if(shop){
      for(let i=0;i<14;i++){
        const x=i*8,k=i%2;
        s.round(x,33,8,12,3,1);s.round(x+1,33,6,10,2,k?9:5);
        s.box(x,29,8,9,k?11:7);s.box(x,29,8,2,k?10:8);
        s.box(x,37,8,2,k?10:6);
      }
    }else{
      s.panel(1,31,110,10,5);s.box(2,32,108,5,7);s.box(3,32,106,2,8);
      for(const x of [8,74])for(let j=0;j<4;j++)s.panel(x+8*j,16,8,14,12);
    }
    s.round(40,0,32,31,7,1);s.round(42,1,28,28,6,4);s.round(43,2,26,25,6,5);
    if(shop){
      s.round(50,6,12,13,5,11);s.round(52,8,8,9,4,5);
      s.panel(47,12,18,12,10);s.box(48,13,16,3,11);s.box(54,16,4,6,4);
    }else{
      s.box(55,7,3,16,11);s.line(55,17,48,10,11);s.line(57,21,64,13,11);
      s.oval(50,10,3,3,15);s.oval(62,13,3,3,15);
    }
  }
  return s;
}

function landmark(arena){
  const s=hall('lab');
  s.round(39,0,34,32,5,1);s.round(41,1,30,29,5,4);s.round(42,2,28,26,4,5);
  if(arena){
    s.oval(56,24,3,3,4);
    s.oval(56,9,2,3,4);s.oval(56,16,8,8,4);
    s.box(48,16,17,5,4);s.box(46,20,21,3,10);s.box(47,22,19,1,3);
    s.box(50,13,2,6,10);s.box(51,11,2,2,11);
    for(const x of [6,33,73,100]){
      s.panel(x,40,6,35,5);s.box(x+1,41,2,30,8);
      for(const y of [41,68])s.panel(x-1,y,8,6,7);
    }
    for(const x of [12,74]){
      s.panel(x,15,26,16,5);
      for(let i=0;i<5;i++)s.box(x+2+5*i,17,2,12,8);
    }
  }else{
    s.oval(56,15,10,10,3);s.oval(56,15,8,8,2);
    for(let i=0;i<8;i++){
      const a=i*Math.PI/4;
      s.line(56,15,56+Math.round(11*Math.cos(a)),15+Math.round(11*Math.sin(a)),10);
    }
    s.oval(56,15,3,3,4);
    for(let x of [7,75]){s.panel(x,15,30,16,3);s.box(x+1,16,28,3,4);s.box(x+1,24,28,2,4);}
    for(let r=17;r>11;r--)s.oval(20,61,r,r,[3,1,4,3,2,1][r-12]);
    s.oval(20,61,11,11,2);
    for(let j=0;j<12;j++){
      const a=j*Math.PI/6;
      const x=Math.round(15*Math.cos(a)),y=Math.round(15*Math.sin(a));
      s.line(20,61,20+x,61+y,4);s.panel(18+x,59+y,5,5,4);
    }
    s.oval(20,61,5,5,1);s.oval(20,61,4,4,3);s.oval(20,61,2,2,4);
  }
  return s;
}
// The central brass hub and crossed paddles identify the lock keeper.
const lockHouse=hall('lab');
{
  const s=lockHouse;
  s.round(39,0,34,32,7,1);s.round(41,1,30,29,6,8);s.round(42,2,28,26,6,5);
  s.oval(56,15,12,12,1);s.oval(56,15,11,11,4);s.oval(56,15,9,9,5);
  for(const [x,y] of [[10,0],[0,10],[7,7],[7,-7]]){
    s.line(56-x,15-y,56+x,15+y,10);
    for(const k of [-1,1])s.round(54+x*k,13+y*k,5,5,1,4);
  }
  s.oval(56,15,4,4,1);s.oval(56,15,3,3,10);s.dot(55,14,11);
  for(const x of [6,33,73,100]){
    s.panel(x,40,6,35,5);s.box(x+1,41,2,30,8);
    for(const y of [41,68])s.panel(x-1,y,8,6,7);
  }
  for(const x of [8,76])for(let i=0;i<5;i++){
    s.box(x+i*6,22-i%2*2,6,2,8);s.box(x+i*6,26-i%2*2,6,1,11);
  }
}
const homes=[cottage(true),cottage(false)];
const publicHalls={arena:landmark(true),mill:landmark(false),shop:hall('shop'),care:hall('care'),lab:hall('lab')};
for(const name of ['Quellgrund','Muehlsteg','Hohenfels','Doppelwehr','Eichfurt']){
  const map=world(name);
  for(const [i,d] of json('data/maps/'+name+'/map.json').warp_events.entries()){
    const dest=d.dest_map;
    const type=/HEILHAUS|MUEHLSTEG_HAUS/.test(dest)?'care':/MARKT|LADEN/.test(dest)?'shop':
      /STATION|ARCHIV/.test(dest)?'lab':/ARENA/.test(dest)?'arena':/MUEHLE/.test(dest)?'mill':'home';

    const img=name==='Eichfurt'&&type==='arena'?lockHouse:type==='home'?homes[i%2]:publicHalls[type];
    const pal=(name==='Eichfurt'&&type==='arena'?7:undefined)??({care:12,shop:11,lab:7,arena:11,mill:6})[type]??[6,11,7,6,12,7,11,6][i];
    const center=Math.floor(img.w/32);
    for(let j=0;j<5;j++)for(let k=0;k<img.w/16;k++){
      const back=flat(base,name==='Hohenfels'?25:1);
      const door=j===4&&k===center;
      map.set(d.x-center+k,d.y-4+j,out.block(back,out.cell(img,k,j,pal),door?96:0));
    }
  }
  map.save();
}
// Closed controls stand out against wood and earth. Open controls become lamps.
const wheel=new Sheet();
wheel.oval(8,13,7,2,2);
wheel.panel(3,9,10,6,5);wheel.box(4,12,8,1,13);
wheel.oval(8,6,7,6,1);wheel.oval(8,6,6,5,7);wheel.oval(8,6,4,3,2);
wheel.box(2,5,13,2,7);wheel.box(7,1,2,10,7);wheel.box(5,1,6,1,8);
wheel.oval(8,6,2,2,4);wheel.box(7,5,2,1,11);
const drain=new Sheet();
drain.pixels.set(wheel.pixels);
drain.box(7,3,2,6,11);
drain.line(4,6,8,10,11);drain.line(11,6,7,10,11);
for(const [name,ground,sites] of [
  ['Eichfurt_Arena',26,[[6,18],[6,11,true],[13,10],[3,11],[16,10,true]]],
  ['Doppelwehr',1,[[12,21],[14,12]]]
]){
  const m=world(name);
  for(const [x,y,blue] of sites)m.set(x,y,out.block(flat(base,ground),out.cell(blue?drain:wheel,0,0,blue?11:12)),0x3400);
  m.save();
}
// The front rim casts a shadow on the water. Use a separate tile below
// the timber so the walk surface and the collision edge stay aligned.
{
  const a=world('Eichfurt_Arena'), port=world('Eichfurt');
  const edge=new Sheet();
  edge.box(0,0,16,6,1);edge.box(0,0,16,3,2);edge.box(0,0,16,1,3);
  edge.box(2,7,9,1,5);edge.box(9,8,6,1,6);edge.box(0,10,5,1,7);
  const post=new Sheet();
  post.pixels.set(edge.pixels);
  post.panel(4,0,8,11,2);post.box(6,0,2,9,3);post.box(4,4,8,3,1);
  post.box(5,5,6,1,9);post.box(3,10,11,1,8);post.box(2,12,5,1,13);
  function wet(m,x,y,p){
    m.set(x,y,out.block(flat(base,27),out.cell(p?post:edge,0,0,7)),0x3400);
  }
  for(const [x0,x1,y] of [[6,13,7],[2,7,15],[12,17,15]]){
    for(let x=x0;x<=x1;x++)wet(a,x,y,x===x0||x===x1);
  }
  const cap=new Sheet();
  cap.oval(8,12,7,3,2);cap.panel(2,4,12,9,3);cap.box(4,4,2,8,4);
  cap.box(2,8,12,2,1);cap.box(2,8,12,1,9);
  for(const [r,c] of [[6,1],[5,4],[4,10],[3,3],[2,4]])cap.oval(8,4,r,Math.max(1,r-2),c);
  for(const [x,y,w,h] of [[1,17,18,4],[2,9,6,6],[12,9,6,6],[6,2,8,5]]){
    for(const i of [x,x+w-1])for(const j of [y,y+h-1])
      a.set(i,j,out.block(flat(base,26),out.cell(cap,0,0,6)),0x3400);
  }
  const rule=new Sheet();
  rule.panel(3,0,10,14,10);rule.box(4,1,2,12,5);
  for(let n=0;n<6;n++)rule.box(6,2*n+2,n%2?3:5,1,1);
  for(const [x,y,level] of [[1,11,4],[18,10,10]]){
    const gauge=new Sheet();
    gauge.pixels.set(rule.pixels);
    gauge.box(2,level,13,2,7);gauge.box(1,level+2,14,1,11);
    gauge.box(4,15,7,1,13);
    a.set(x,y,out.block(flat(base,27),out.cell(gauge,0,0,12)),0x3400);
  }
  // Moorings stop before the buildings. Both banks have a through crossing.
  for(const x of [8,9,26,27]){
    port.set(x,15,31,0x3400);
    port.set(x,16,28,0x3400);
    port.set(x,17,27,0x3400);
  }
  for(const x of [21,22])for(let y=15;y<=18;y++)port.set(x,y,26,0x3000);
  for(const x of [21,22])for(let y=19;y<=22;y++)port.set(x,y,26,0x3000);
  for(const x of [6,9,21,24,28])for(const dx of [0,1])wet(port,x+dx,29,dx===0);
  for(const x of [6,21,28])port.set(x+1,28,out.block(flat(base,26),out.cell(cap,0,0,6)),0x3400);
  a.save();port.save();
}
out.save();

// Indoor bank. Color positions shared by wood, ceramics and textiles let us
// recolor the same geometry in different rooms without duplicating tile data.
const room=new Bank('room');
for(const [id,ramp] of [
  [6,'894936 bb7043 e79655 f8bc73'], [7,'963044 c64051 f45d58 ff9b76'],
  [8,'2a4667 396699 498bb3 7fc4d8'], [9,'256065 307c78 53a190 97ccb0'],
  [10,'703d42 9b5942 bc7b48 dc9e5e'],[11,'455572 567b97 809eb4 b3c9cc'],
  [12,'584069 865681 b07487 f9aca0']
])room.colors(id,'25233a 543447 99584c e9a44c '+ramp+' bfa38a ebcd9a fff1cf 27617d 88dbdc 29735d 8ebc45');
room.colors(7,'292638 613541 ad6047 ffa24e 87344b bf4657 e96966 ffad92 b9b7b2 e0e1da fff9e7 27617d 88dbdc 29735d 8ebc45');
room.colors(8,'292638 523449 9b624d e5a84e 2a4667 396699 498bb3 7fc4d8 9eb3bd d6dfe2 f2f6ec 27617d 88dbdc 29735d 8ebc45');
const sheet=(w,h,fn)=>{const s=new Sheet(w,h);fn(s);return s;};
const voidTile=room.block(room.cell(new Sheet(1,1,1),0,0));
const boards=sheet(2,2,s=>{
  s.box(0,0,32,32,8);
  for(let i=0;i<4;i++){
    s.box(0,i*8,32,1,7);s.box(0,i*8+1,32,1,10);
    s.box([6,19,3,26][i],i*8,1,8,7);
    s.box(6*i+1,i*8+4,5,1,10);s.box(6*i+8,i*8+5,3,1,10);
  }
});
const ceramic=sheet(1,1,s=>{
  s.box(0,0,16,16,11);s.box(0,0,16,1,9);s.box(0,0,1,16,9);
  s.box(0,0,2,2,7);s.box(15,15,1,1,7);s.box(15,0,1,1,7);s.box(0,15,1,1,7);
  s.box(1,14,14,2,10);s.box(14,1,2,13,10);
  s.box(2,2,1,1,10);s.box(12,2,1,1,10);
});
const panel=sheet(1,2,s=>{
  s.box(0,0,16,32,11);s.box(0,0,16,2,1);s.box(0,2,16,3,5);s.box(0,5,16,1,8);
  s.box(0,6,16,3,9);s.box(0,9,16,1,10);s.box(0,22,16,10,5);s.box(0,22,16,1,1);
  s.box(0,23,16,2,8);s.box(0,25,16,1,6);
  for(let x=0;x<16;x+=4)s.box(x,26,3,4,7);
  s.box(0,31,16,1,1);
});
const windowFrame=sheet(2,2,s=>{
  s.panel(1,5,30,20,9);s.panel(3,6,26,17,12);s.box(4,8,24,12,13);
  for(let x of [6,18]){
    s.line(x,15,x+5,10,11);s.line(x,16,x+5,11,11);
    s.box(x-2,18,11,3,15);s.box(x+3,17,6,2,14);
  }
  s.box(15,7,2,15,2);s.box(4,13,24,1,2);
  s.panel(0,22,32,4,9);s.box(2,23,28,1,11);
  s.box(1,4,30,2,2);
  for(let i=0;i<13;i++){
    const d=Math.floor((13-i)*.54)+2;
    for(const x of [1,31-d]){
      s.box(x,6+i,d,1,5);s.box(x+1,6+i,d-2,1,7);s.dot(x+1,6+i,8);
    }
  }
});
const side=sheet(1,1,s=>{
  s.box(0,0,16,16,1);s.box(10,0,4,16,5);s.box(11,0,2,16,7);s.dot(12,2,8);
});
const bench=sheet(3,2,s=>{
  s.round(1,9,46,22,4,1);s.round(2,9,44,19,4,5);
  for(let x=4;x<44;x+=14){
    s.round(x,9,13,12,2,6);s.box(x+1,10,11,2,8);
    s.round(x,19,13,8,2,7);s.box(x+1,19,11,2,8);s.box(x+1,25,11,1,6);
  }
  for(const x of [0,42]){s.round(x,17,6,12,2,1);s.box(x+1,18,4,8,6);s.box(x+1,18,4,2,8);}
  s.box(3,27,42,1,5);
});
const flowers=sheet(1,2,s=>{
  s.oval(8,29,7,2,2);s.round(3,18,10,12,3,2);s.box(4,20,8,7,3);s.box(5,21,2,6,4);
  s.panel(1,18,14,5,4);s.box(3,19,9,1,11);
  for(let [x,y] of [[4,15],[11,13],[8,7],[3,10],[9,16],[13,17]]){
    s.oval(x,y,3,4,1);s.oval(x,y-1,3,3,14);s.box(x-2,y-2,3,2,15);
  }
  for(let [x,y] of [[6,13],[10,8],[12,16],[4,7]]){
    s.oval(x,y,2,2,7);s.box(x-1,y-1,2,2,11);s.dot(x,y,4);
  }
});
const counter=sheet(3,1,s=>{
  s.round(0,0,48,16,4,1);s.round(1,2,46,12,3,5);s.round(2,3,44,10,2,7);
  s.box(4,11,40,1,8);s.round(0,0,48,10,4,2);s.round(1,1,46,7,3,9);
  s.round(1,1,46,5,2,11);s.box(4,4,40,1,10);
});
const device=sheet(3,2,s=>{
  s.round(1,1,46,30,6,1);s.round(2,2,44,27,5,5);s.round(3,2,42,24,5,8);
  s.round(4,4,40,20,4,11);s.round(5,5,38,18,4,12);
  for(let x of [13,24,35])for(let y of [10,18]){
    s.oval(x,y,4,3,1);s.oval(x,y-1,3,3,13);s.box(x-2,y-3,5,2,11);s.dot(x,y-1,7);
  }
  s.box(7,25,34,2,5);s.box(10,25,8,1,11);s.box(33,25,5,2,15);
});
const terminal=sheet(1,2,s=>{
  s.panel(1,6,14,25,5);s.box(2,20,12,8,8);s.box(3,24,10,2,5);
  s.round(0,4,16,16,3,1);s.round(1,5,14,13,2,11);s.panel(2,6,12,10,12);
  s.box(3,7,10,4,13);s.line(3,12,8,7,11);s.box(4,13,6,1,13);s.dot(12,17,15);
  s.panel(0,19,16,5,9);s.box(2,20,9,1,11);
});
const till=sheet(1,1,s=>{
  s.panel(2,3,12,11,8);s.panel(3,1,10,7,12);s.box(5,3,6,2,13);
  s.panel(0,8,16,7,11);for(let x=3;x<13;x+=3)s.box(x,10,2,2,5);
});
function goods(books){
  return sheet(2,2,s=>{
    s.panel(0,1,32,31,2);s.box(1,2,30,29,3);s.box(2,3,28,26,1);s.box(1,2,30,1,10);
    for(let i=0;i<3;i++){
      const y=10+i*9;
      s.box(1,y,30,3,3);s.box(1,y,30,1,4);
      if(books){
        for(let x=3;x<29;x+=3){
          const h=4+(x+i)%3;
          s.box(x,y-h,2,h,[7,13,4,10,15][(x+i)%5]);s.dot(x,y-2,11);
        }
      }else for(let j=0;j<5;j++){
        const x=3+5*j,c=[7,4,15,13,10][(j+2*i)%5];
        s.box(x,y-5,4,5,c);s.box(x+1,y-7,2,3,c);
        s.box(x+1,y-7,2,1,10);s.box(x,y-3,4,1,11);s.dot(x,y-4,11);
      }
    }
  });
}
const shelf=goods(false),books=goods(true);
const sign=sheet(2,2,s=>{
  s.round(2,3,28,26,6,1);s.round(3,4,26,23,5,5);s.round(4,4,24,21,5,7);
  s.box(13,7,6,15,11);s.box(8,12,16,5,11);s.box(8,22,16,1,8);
});
const clock=sheet(1,2,s=>{
  s.panel(4,11,8,17,2);s.box(7,16,2,9,4);s.oval(8,24,2,2,4);
  s.oval(8,12,7,7,1);s.oval(8,12,6,6,3);s.oval(8,12,5,5,11);
  s.box(8,8,1,5,1);s.line(8,12,11,13,1);s.dot(8,12,6);
});
const table=sheet(3,2,s=>{
  s.round(2,5,44,26,5,2);s.round(1,1,46,26,6,1);s.round(2,2,44,24,5,3);
  s.round(3,2,42,21,5,4);s.round(4,3,40,19,4,10);
  s.box(17,2,14,24,5);s.box(18,2,12,23,7);s.box(20,2,1,23,8);s.box(27,2,1,23,8);
  for(const x of [10,37]){
    s.oval(x,14,5,4,9);s.oval(x,13,5,4,11);s.oval(x,13,3,2,4);
    s.oval(x-1,8,2,2,3);s.oval(x-1,7,2,2,11);s.dot(x-1,7,2);
  }
  s.oval(24,16,6,3,2);s.oval(24,14,6,3,11);
  for(let x of [21,25,23]){s.oval(x,x===23?10:13,2,2,6);s.dot(x-1,12,8);s.dot(x,9,15);}
});
const hearth=sheet(2,2,s=>{
  s.panel(1,0,30,32,2);s.box(3,1,26,29,9);
  for(let j=3;j<30;j+=5)for(let i=3;i<29;i+=9){s.box(i,j,8,4,3);s.box(i,j,8,1,4);}
  s.panel(0,8,32,5,3);s.box(1,9,30,1,10);
  s.round(6,14,20,16,6,2);s.box(8,18,16,12,1);
  for(let x of [11,16,20]){s.oval(x,25,3,4,6);s.oval(x,26,2,3,4);s.dot(x,26,11);s.dot(x,19,4);}
});
const stair=sheet(1,1,s=>{
  s.panel(0,0,16,16,2);
  for(let i=2;i<16;i+=4){s.box(2,i,12,3,3);s.box(2,i,12,1,10);s.box(3,i+1,10,1,4);}
});
const bed=sheet(2,3,s=>{
  s.round(1,0,30,47,3,1);s.box(2,2,28,42,3);s.box(3,3,26,39,10);
  s.round(5,4,22,13,4,9);s.round(5,4,22,11,4,11);s.box(3,17,26,24,5);
  s.box(4,17,24,22,7);s.box(4,17,24,3,11);s.box(4,20,24,1,8);
  for(let j=0;j<3;j++)for(let i=0;i<3;i++){s.oval(8+8*i,24+6*j,2,2,8);}
  s.panel(2,40,28,5,3);s.box(3,41,26,1,4);
});
function carpet(w,h){
  return sheet(w,h,s=>{
    for(const [a,t] of [[0,5],[1,8],[2,6],[4,10],[5,7]])s.round(a,a,16*w-2*a,16*h-2*a,Math.max(1,5-a),t);
    for(let x=8;x<w*16;x+=8)for(let y=8;y<h*16;y+=8){
      if(x===8||x===w*16-8||y===8||y===h*16-8)s.oval(x,y,2,2,8);
    }
  });
}
const rug=carpet(5,4),entryRug=carpet(2,1);
const threshold=sheet(2,1,s=>{
  s.box(0,0,32,16,5);s.box(2,0,28,14,6);s.box(3,0,26,13,7);
  for(let i=0;i<6;i++)s.box(10+i,4+i,12-i*2,1,11);
});
const sacks=sheet(2,2,s=>{
  for(const [x,y,t] of [[15,13,9],[8,22,10],[23,21,11]]){
    s.oval(x,y,7,9,2);s.oval(x,y,6,8,t);s.oval(x+1,y+1,4,7,9);
    s.oval(x-2,y,3,6,t);s.box(x-3,y-9,7,1,2);s.box(x-2,y-11,4,2,10);
    s.oval(x,y,3,3,5);s.dot(x,y,11);
  }
});
const desk=sheet(3,2,s=>{
  s.panel(1,8,46,22,2);s.box(2,9,44,19,3);
  for(let j=0;j<2;j++){s.panel(4,17+5*j,12,6,3);s.box(8,19+5*j,4,1,4);}
  s.box(17,17,13,13,1);s.box(18,18,11,12,2);
  s.panel(0,3,48,16,3);s.box(1,4,46,12,4);s.box(1,4,46,2,10);
  s.panel(17,6,14,10,9);s.box(18,6,12,8,11);s.box(24,6,1,8,9);
  for(let i=0;i<3;i++){s.box(19,8+2*i,4,1,9);s.box(26,8+2*i,3,1,9);}
  for(let i=0;i<3;i++)s.panel(3+i,10-3*i,11,4,[7,9,14][i]);
  s.box(36,13,8,2,1);s.box(39,7,2,6,2);s.oval(40,6,5,4,5);s.oval(40,5,4,3,8);s.box(35,8,11,1,11);
});
const poster=sheet(2,2,s=>{
  s.panel(0,5,32,21,3);s.panel(1,6,30,19,4);s.box(2,7,28,17,13);
  s.oval(22,12,3,3,11);
  for(let i=0;i<12;i++){
    s.box(11-i,10+i,1+2*i,1,i<3?11:12);
    s.box(21-i,15+i,Math.min(1+2*i,9+i),1,14);
    if(i>7)s.box(2,11+i,24,1,15);
  }
  s.box(1,24,30,1,4);s.box(0,25,32,2,2);
});
const shortDesk=sheet(2,1,s=>{
  s.round(0,0,32,16,4,1);s.round(1,1,30,13,3,5);s.round(2,3,28,10,2,7);
  s.box(4,11,24,1,8);s.round(0,0,32,10,4,2);s.round(1,1,30,7,3,9);
  s.round(1,1,30,5,2,11);s.box(4,4,24,1,10);
});
const bins=sheet(2,2,s=>{
  s.panel(0,2,32,30,2);s.box(1,3,30,28,4);
  for(let y of [5,17])for(let x of [3,17]){
    s.panel(x-1,y-1,14,12,2);
    for(let i=0;i<6;i++){
      const u=x+2+i%3*4,v=y+2+Math.floor(i/3)*5;
      s.oval(u,v,2,2,[7,15,4,13][(x>3?1:0)+(y>5?2:0)]);s.dot(u-1,v-1,11);s.dot(u+1,v-2,14);
    }
    s.box(x,y+9,12,1,4);s.box(x+4,y+9,4,2,11);
  }
});
const trim=sheet(1,1,s=>{s.box(0,0,16,16,1);s.box(0,1,16,1,5);});

for(const l of layouts.layouts){
  if(l.primary_tileset!=='gTileset_TalBase'||l.width!==12||l.height!==10)continue;
  const name=l.name.replace(/_Layout$/,'');
  const map=world(name);
  const care=/Heilhaus|Muehlsteg_Haus/.test(name), shop=/Markt|Laden/.test(name);
  const office=/Archiv|Station/.test(name), bedroom=name.endsWith('_2F'), home=name==='Quellgrund_Home';
  const theme=care?7:shop?8:office?9:home?9:[9,7,8,6,12][name.charCodeAt(name.length-1)%5];
  l.secondary_tileset='gTileset_TalRoom';
  const cells=new Map();
  function place(x,y,art,p=theme,block=true,mb=0){
    for(let i=0;i<art.w/16;i++)for(let j=0;j<art.h/16;j++){
      const index=(y+j)*12+x+i;
      const under=cells.get(index);
      const over=room.cell(art,i,j,p);
      const v=room.block(under??over,under?over:undefined,mb);
      map.set(x+i,y+j,v,mb?0:0x3000|(block?1024:0));
    }
  }
  for(let y=0;y<10;y++)for(let x=0;x<12;x++){
    map.set(x,y,voidTile,1024);
    if(!x||x===11||!y||y===9)continue;
    const floor=y<=2?room.cell(panel,0,y-1,theme):
      (care||shop)?room.cell(ceramic,0,0,theme):room.cell(boards,x%2,y%2,6);
    cells.set(y*12+x,floor);
    map.set(x,y,room.block(floor),y<=2?0x3400:0x3000);
  }
  for(let y=1;y<=8;y++){
    const left=room.cell(side,0,0,theme);
    map.set(0,y,room.block(left),1024);
    map.set(11,y,room.block([left[1],left[0],left[3],left[2]].map(n=>n^1024)),1024);
  }
  for(let x=1;x<11;x++)place(x,9,trim);
  if(!bedroom)place(5,9,threshold,theme,false,101);
  if(care||shop||office){

    place(5,1,care?sign:windowFrame);
    if(!office)place(1,2,flowers,9);
    place(10,2,flowers,9);
    if(!office)place(3,4,counter);
    place(7,4,care?shortDesk:counter);
    if(care){
      place(8,1,clock,11);
      place(9,2,terminal,11);
      place(2,5,bench,7);
      place(8,6,bench,7);
      place(1,6,flowers,7);
      place(2,2,device);
    }else if(shop){
      place(2,1,shelf,7);place(8,1,shelf,8);place(5,3,till,11);
      place(1,5,shelf,8);place(3,5,shelf,7);
      place(8,5,bins,7);place(9,7,sacks,6);
      place(1,7,flowers,9);
    }else{
      place(1,1,books,6);place(3,1,books,7);
      place(2,5,desk);place(8,1,terminal,11);place(8,6,books,9);
      place(1,7,flowers,9);
    }
    // Leave the customer side of the counters clear.
    place(5,8,entryRug,theme,false);
  }else{
    place(3,1,windowFrame);place(5,1,windowFrame);
    if(bedroom){
      place(3,3,rug,9,false);place(1,5,bed,8);place(1,1,books,7);place(7,1,terminal,11);
      place(3,1,poster);place(8,6,desk,9);place(10,2,flowers,7);
    }else{
      const trade=name.endsWith('Muehle')||name.endsWith('Werkstatt');
      if(!trade)place(3,3,rug,theme,false);
      place(4,4,trade?desk:table,theme);
      place(1,1,books,theme);place(5,1,hearth,7);
      place(1,7,flowers,theme);place(home?10:9,5,flowers,9);
      if(name.endsWith('7'))place(1,1,clock,6);
      if(!home)place(8,1,trade?shelf:books,6);
      if(trade)place(8,6,sacks,6);
      else if(!home&&!name.endsWith('7'))place(8,7,bench,theme);
      if(name.endsWith('Haus1')||name.endsWith('Muehle'))place(1,3,bins,7);
      if(name.endsWith('Haus4'))place(1,5,bed,12);
      if(name.endsWith('Haus6'))place(8,1,poster,11);
      if(name.endsWith('Haus3'))place(1,5,desk,theme);
      if(home){place(1,3,bench,9);place(10,7,flowers,7);}
    }
    if(home||bedroom)place(9,2,stair,6,false,97);
  }
  map.save();
}
room.save();
fs.writeFileSync('data/layouts/layouts.json',JSON.stringify(layouts,null,2)+'\n');
