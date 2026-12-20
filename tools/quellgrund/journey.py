"""Generate a controller itinerary from the actual metatiles, doors and sight lines."""
from collections import deque
import json
import re
from check import read, words, position

layouts = {e["id"]: e for e in json.loads(read("data/layouts/layouts.json"))["layouts"]}
directions = {(0,-1): "NORTH", (1,0): "EAST", (0,1): "SOUTH", (-1,0): "WEST"}
trainers = dict(re.findall(r"^#define (TRAINER_\w+)\s+(\w+)$", read("include/constants/opponents.h"), re.M))
for key,t in trainers.items():
    if key.startswith("TRAINER_TAL_"):
        value = int(trainers.get(t,t))
        print(f"#define {key} {value}")


def load(name, start, direction=None, open_gate=False):
    global here, world, floor, actors, sight
    world = json.loads(read(f"data/maps/{name}/map.json"))
    layout = layouts[world["layout"]]
    w, h = layout["width"], layout["height"]
    here = start if start[1] >= 0 else (start[0],h-1)
    floor = {(i%w, i//w) for i, t in enumerate(words(layout["blockdata_filepath"]))
             if not (t & 0xC00) and (t & 1023) != 8}
    sight = {}
    actors = {}
    for e in world["warp_events"]:
        floor.discard(position(e))
    for e in world["object_events"]:
        x,y = position(e)
        if open_gate and e["flag"] != "0":
            continue
        floor.discard((x,y))
        key = e["script"].split("_")[-1].upper()
        actors[key] = (x,y)
        d = e["movement_type"].split("_")[-1]
        if e["trainer_type"] != "TRAINER_TYPE_NONE":
            dx,dy = dict(RIGHT=(1,0),LEFT=(-1,0),DOWN=(0,1),UP=(0,-1))[d]
            for i in range(1,int(e["trainer_sight_or_berry_tree_id"])+1):
                sight[x+i*dx,y+i*dy] = key
    assert here in floor, (name,here)
    if direction:
        walk(direction, here)

def walk(direction, target):
    print(f'walk({direction}, {world["id"]}, {target[0]}, {target[1]});')

def route(targets):
    q = deque([(here,[])])
    seen = {here}
    while q:
        p,steps = q.popleft()
        if p in targets:
            return steps
        for (dx,dy),d in directions.items():
            n = p[0]+dx, p[1]+dy
            if n in floor and n not in seen and (n not in sight or n in targets):
                seen.add(n)
                q.append((n,steps+[(n,d)]))
    raise RuntimeError((world["name"],here,targets,[(p,k) for p,k in sight.items() if p in floor and any((p[0]+u,p[1]+v) in seen for u,v in directions)]))

def go(*targets):
    global here
    steps = route(targets)
    for i,(p,d) in enumerate(steps):
        if i+1 == len(steps) or steps[i+1][1] != d:
            walk(d,p)
        here = p

def interact(obj, battle=False):
    x,y = actors[obj] if isinstance(obj,str) else obj
    go(*[(x-dx,y-dy) for dx,dy in directions if (x-dx,y-dy) not in sight])
    print(f"face({directions[x-here[0],y-here[1]]});")
    print(f'fight(TRAINER_TAL_{obj}, "{obj}");' if battle else 'talk();')

def crossing(key):
    go(*[p for p,k in sight.items() if k==key])
    print(f'fight(TRAINER_TAL_{key}, "{key}");')
    for p in list(sight):
        if sight[p]==key: del sight[p]

def north(x,name):
    go((x,0))
    load(name,(x,-1),"NORTH")

def enter(p,name,door=(5,8)):
    go(p)
    load(name,door,"NORTH")

def leave(p,name,door=(5,8)):
    go(door)
    load(name,p,"SOUTH",True)

def span(x,y,w,h):
    floor.update((u,v) for u in range(x,x+w) for v in range(y,y+h))

def heal(obj, count=6):
    x,y = actors[obj]
    go(*[(x-dx,y-dy) for dx,dy in directions if (x-dx,y-dy) not in sight])
    print(f"face({directions[x-here[0],y-here[1]]});")
    print(f'healTest("{world["name"]}", {count});')


load("Quellgrund",(18,17),open_gate=True)
enter((8,15),"Quellgrund_Station")
heal("ASSISTENZ")
leave((8,15),"Quellgrund")
enter((21,25),"Quellgrund_Home")
heal("MAMA")
leave((21,25),"Quellgrund")
go((25,17))
print("walk(NORTH, MAP_QUELLPFAD, 25, 37);")
load("Quellpfad",(25,37))
crossing("JON")
heal("RAST",10)
north(25,"Muehlsteg")
enter((8,13),"Muehlsteg_Muehle")
interact("BROT")
print('expect(flag(0x268), "Mill");')
leave((8,13),"Muehlsteg")
enter((32,11),"Muehlsteg_Haus")
heal("HEAL")
leave((32,11),"Muehlsteg")
north(25,"Windgrat")
crossing("PIT")
heal("RAST")
crossing("ARNE")
north(25,"Hohenfels")
enter((12,33),"Hohenfels_Heilhaus")
heal("HEAL")
leave((12,33),"Hohenfels")
floor.discard((19,4))
enter((19,11),"Hohenfels_Arena",(9,16))
interact("KIM",True)
interact("OLE",True)
for p in [(4,8),(15,8),(9,8)]:
    interact(p)
interact("MIRA",True)
print('checkpoint(1);')
leave((19,11),"Hohenfels",(9,16))
floor.discard((19,4))
enter((9,22),"Hohenfels_Archiv")
interact("FREUND")
print('checkpoint(2);')
leave((9,22),"Hohenfels")
north(19,"Schieferweg")
crossing("LIO")
north(14,"Doppelwehr")
interact((12,21))
enter((24,10),"Doppelwehr_Station")
heal("HILFE")
leave((24,10),"Doppelwehr")
floor.discard((14,5))
interact((14,12))
interact("FREUND")
print('checkpoint(3);')
span(14,15,2,6)
floor.add((14,5))
go((14,16))
north(14,"Erlenau")
heal("PAUSE")
crossing("ILO")
north(14,"Eichfurt")
enter((8,23),"Eichfurt_Heilhaus")
heal("HEAL",10)
leave((8,23),"Eichfurt")
enter((26,11),"Eichfurt_Arena",(9,20))
interact((6,18))
span(4,15,2,2)
interact("KAI",True)
interact((3,11))
print('expect(var(layout.level)==1,"High water");')
interact((6,11))
span(8,12,4,2)
interact("FEE",True)
interact((16,10))
print('expect(var(layout.level)==2,"Low water");')
interact((13,10))
span(12,7,2,2)
interact("NELA",True)
print('checkpoint(4);')
leave((26,11),"Eichfurt",(9,20))
go((26,12))
