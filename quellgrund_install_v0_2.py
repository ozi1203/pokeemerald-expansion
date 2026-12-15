#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""Quellgrund V2 / Emerald expansion map prototype.

For the previously installed V1:
    python3 quellgrund_install_v0_2.py
    make -j2

This version uses ORIGINAL METATILES that already exist in pokeemerald-expansion:
7 roofed houses, 1 research field station, a stream and crossing, a small
nature-reserve map, 2 walk-in interiors, and new NPC dialogue. No proprietary
assets are bundled; tiles are copied from the user's own Emerald project.

Safety: backs up V1, never deletes other maps, and can be re-run.
"""

import copy
import json
import shutil
import struct
import sys
from pathlib import Path

ROOT = Path.cwd()
W, H = 48, 44
NATURE_W, NATURE_H = 30, 44
BACKUP = ROOT / '.quellgrund_backups' / 'before_v0_2'


def need(path):
    p = ROOT / path
    if not p.is_file():
        raise RuntimeError(f'Missing: {path}\nRun this from your pokeemerald-expansion root after installing Quellgrund V1.')
    return p


def save(path, data, binary=False):
    p = ROOT / path
    p.parent.mkdir(parents=True, exist_ok=True)
    if p.exists():
        old = p.read_bytes()
        new = data if binary else data.encode('utf8')
        if old == new:
            print('  unchanged:', path)
            return
        backup = BACKUP / path
        backup.parent.mkdir(parents=True, exist_ok=True)
        if not backup.exists():
            backup.write_bytes(old)
    if binary:
        p.write_bytes(data)
    else:
        p.write_text(data, encoding='utf8')
    print('  written:', path)


def dump_json(path, data):
    save(path, json.dumps(data, ensure_ascii=False, indent=2) + '\n')


def read_json(path):
    return json.loads(need(path).read_text(encoding='utf8'))


def load_layout(dirname, w, h):
    p = need(f'data/layouts/{dirname}/map.bin')
    data = p.read_bytes()
    if len(data) != 2 * w * h:
        raise RuntimeError(f'{dirname}: expected {w}x{h} tiles, found {len(data)} bytes.')
    return list(struct.unpack(f'<{w*h}H', data))


def tile(a, aw, x, y):
    return a[y * aw + x]


def floor_tile(n):
    return (n & 0x03ff) | 0x3000  # elevation 3, passable


def make_layouts():
    village_src = load_layout('LittlerootTown', 20, 20)
    route_src = load_layout('Route101', 20, 20)
    stream_src = load_layout('Route103', 80, 22)
    ground = tile(village_src, 20, 10, 11)
    # Genuine trees / house / research-office tiles from Littleroot Town.
    # Reuse original 16-bit metatile properties, including collisions.
    trees = [[tile(village_src, 20, x, y) for x in (0, 1)] for y in (0, 1)]
    town = [ground] * (W * H)
    reserve = [ground] * (NATURE_W * NATURE_H)
    used_village = set()  # boxes reserved for buildings / roads

    def set_at(arr, width, height, x, y, value):
        if 0 <= x < width and 0 <= y < height:
            arr[y * width + x] = value

    def rect(arr, width, height, x, y, w, h, value):
        for yy in range(y, y+h):
            for xx in range(x, x+w):
                set_at(arr,width,height,xx,yy,value)

    def tree(arr, width, height, x, y):
        for dy in (0, 1):
            for dx in (0, 1):
                set_at(arr, width, height, x+dx, y+dy, trees[dy][dx])

    def stamp(arr, width, height, src, sw, sx, sy, dx, dy, bw, bh):
        for ry in range(bh):
            for rx in range(bw):
                set_at(arr, width, height, dx+rx, dy+ry, tile(src,sw,sx+rx,sy+ry))

    # Organic outskirts: tree clusters, not an empty rectangular plain.
    for y in range(0, H, 2):
        for x in range(0, W, 2):
            border = (y <= 1 or y >= H-3 or x <= 3 or x >= W-3)
            west_forest = (x <= 15 and (y < 14 or y > 28))
            northeast = (x >= 43 and y < 16)
            if border or west_forest or northeast:
                tree(town, W, H, x, y)
    # Open route north, nature connection west, and the station's clearing.
    rect(town,W,H,30,0,6,9,ground)
    rect(town,W,H,0,18,19,6,ground)
    rect(town,W,H,7,13,12,16,ground)
    rect(town,W,H,16,18,5,9,ground)
    rect(town,W,H,23,4,22,38,ground)
    # Pathway along both riverbanks and through the central village.
    rect(town,W,H,15,20,12,4,ground)
    rect(town,W,H,25,22,16,4,ground)
    rect(town,W,H,30,3,5,39,ground)

    # Stream water/bank tiles sampled from Route103; never rotate tiles,
    # which would create unmatched shoreline graphics.
    left_bank = tile(stream_src,80,26,0)
    water = tile(stream_src,80,27,0)
    right_bank = tile(stream_src,80,37,0)
    for y in range(H):
        for x in range(19,24):
            set_at(town,W,H,x,y,left_bank if x == 19 else right_bank if x == 23 else water)
    # A two-row passage with decorative bridge/stone-edge metatiles.
    # A final custom stone bridge tileset will replace these at the art milestone.
    for yy in (21,22):
        for xx in range(18,25):
            # Path across water is deliberately passable in both directions.
            if xx == 18 or xx == 24:
                value = ground
            elif yy == 21:
                value = floor_tile(tile(stream_src,80,57 + (xx-19),5))
            else:
                value = floor_tile(tile(stream_src,80,57 + (xx-19),6))
            set_at(town,W,H,xx,yy,value)

    # Scenic ledges in the distant slopes: copied as coherent strips from Route101.
    # No paths run through these ledges, so one-way jump behaviors cannot block progress.
    for xx,yy in ((5,8),(5,30),(40,12),(39,37)):
        stamp(town,W,H,route_src,20,6,6,xx,yy,5,2)

    # True Emerald house sprites (roof + facade) from Littleroot; two types.
    # 7 homes = approx. 35 residents. Door tile positions are from the source map.
    houses = [
        ('Haus 1',26,5,'A'), ('Haus 2',38,5,'B'),
        ('Haus 3',26,15,'B'), ('Haus 4',38,16,'A'),
        ('Elternhaus',26,27,'A'), ('Haus 6',38,28,'B'),
        ('Haus 7',30,36,'A'),
    ]
    doors = []
    for name,x,y,kind in houses:
        sx,sy = (2,4) if kind == 'A' else (13,4)
        stamp(town,W,H,village_src,20,sx,sy,x,y,5,5)
        door = (x + (3 if kind == 'A' else 1), y + 4)
        doors.append(door)
        # Walkable doorstep, slight grass/gravel detail nearby.
        for dx,dy in ((0,1), (0,2)):
            set_at(town,W,H,door[0]+dx,door[1]+dy,ground)

    # Research station on the WEST bank, next to the nature reserve entrance.
    # The 7x5 laboratory prefab is taken from Littleroot's original lab.
    station_xy=(9,16)
    stamp(town,W,H,village_src,20,3,12,*station_xy,7,5)
    station_door=(station_xy[0]+4,station_xy[1]+4)
    rect(town,W,H,station_door[0],station_door[1]+1,3,3,ground)
    rect(town,W,H,2,20,10,3,ground)

    # Nature trails on the west map: mostly protected forest and a central
    # research clearing. It does NOT force battles before the starter choice.
    for y in range(0,NATURE_H,2):
        for x in range(0,NATURE_W,2):
            if y < 9 or y > 33 or x <= 7 or x >= 26:
                tree(reserve,NATURE_W,NATURE_H,x,y)
    rect(reserve,NATURE_W,NATURE_H,6,15,24,13,ground)
    rect(reserve,NATURE_W,NATURE_H,28,18,2,6,ground)
    rect(reserve,NATURE_W,NATURE_H,12,12,9,7,ground)
    # Tall grass comes from the source route with matching tilesets.
    patch=[tile(route_src,20,x,y) for y in range(2,7) for x in range(2,6)]
    for xx,yy in ((9,25),(19,26),(8,12),(17,11)):
        for dy in range(3):
            for dx in range(4):
                val=patch[((dy+1)%5)*4+dx]
                set_at(reserve,NATURE_W,NATURE_H,xx+dx,yy+dy,val)
    # A few natural trees in the reserve clearing and eastern tree stands.
    for xx,yy in ((6,9),(22,9),(5,29),(24,30),(13,30),(20,34),(3,34)):
        tree(reserve,NATURE_W,NATURE_H,xx,yy)

    save('data/layouts/Quellgrund/map.bin',struct.pack(f'<{W*H}H',*town),True)
    save('data/layouts/Quellwald/map.bin',struct.pack(f'<{NATURE_W*NATURE_H}H',*reserve),True)
    border=need('data/layouts/LittlerootTown/border.bin').read_bytes()
    save('data/layouts/Quellgrund/border.bin',border,True)
    save('data/layouts/Quellwald/border.bin',border,True)
    return doors, station_door, town, reserve


def npc(sprite,x,y,script,move='MOVEMENT_TYPE_FACE_DOWN'):
    return {
        'graphics_id':sprite,'x':x,'y':y,'elevation':3,
        'movement_type':move,'movement_range_x':0,'movement_range_y':0,
        'trainer_type':'TRAINER_TYPE_NONE',
        'trainer_sight_or_berry_tree_id':'0','script':script,'flag':'0',
    }


def sign(x,y,script,facing='BG_EVENT_PLAYER_FACING_ANY'):
    return {'type':'sign','x':x,'y':y,'elevation':0,
            'player_facing_dir':facing,'script':script}


def main():
    print('QUELLGRUND V2 – mountain-village and nature reserve build')
    need('Makefile');need('quellgrund_install_v0_1.py')
    need('data/maps/Quellgrund/map.json')
    need('data/maps/Quellgrund/scripts.inc')
    groups=read_json('data/maps/map_groups.json')
    layouts=read_json('data/layouts/layouts.json')
    # Do NOT modify the original Hoenn maps, layout or wild-pokemon tables.
    doors,station_door,town,reserve=make_layouts()
    existing_names={l['id'] for l in layouts['layouts']}
    specs=[('LAYOUT_QUELLGRUND','Quellgrund',W,H),('LAYOUT_QUELLWALD','Quellwald',NATURE_W,NATURE_H)]
    for lid,name,w,h in specs:
        info={'id':lid,'name':name+'_Layout','width':w,'height':h,
              'primary_tileset':'gTileset_General','secondary_tileset':'gTileset_Petalburg',
              'border_filepath':f'data/layouts/{name}/border.bin',
              'blockdata_filepath':f'data/layouts/{name}/map.bin','layout_version':'emerald'}
        if lid not in existing_names:
            layouts['layouts'].append(info)
        else:
            layouts['layouts']=[info if x['id']==lid else x for x in layouts['layouts']]
    dump_json('data/layouts/layouts.json',layouts)
    for name in ['Quellgrund','Quellwald']:
        if name not in groups['gMapGroup_TownsAndRoutes']:
            groups['gMapGroup_TownsAndRoutes'].append(name)
    for name in ['Quellgrund_Station','Quellgrund_Home']:
        if name not in groups['gMapGroup_IndoorLittleroot']:
            groups['gMapGroup_IndoorLittleroot'].append(name)
    dump_json('data/maps/map_groups.json',groups)

    village=read_json('data/maps/Quellgrund/map.json')
    village['layout']='LAYOUT_QUELLGRUND'
    village['connections']=[{'map':'MAP_QUELLWALD','offset':0,'direction':'left'}]
    village['object_events']=[
        npc('OBJ_EVENT_GFX_BOY_2',32,24,'Quellgrund_EventScript_Freund'),
        npc('OBJ_EVENT_GFX_OLD_MAN',27,23,'Quellgrund_EventScript_Bewohner'),
        npc('OBJ_EVENT_GFX_WOMAN_4',35,33,'Quellgrund_EventScript_Nachbarin'),
        npc('OBJ_EVENT_GFX_GIRL_3',29,13,'Quellgrund_EventScript_Bewohnerin'),
    ]
    # WARPS: 0 station, 1 player home. Decorative houses currently have
    # real roof sprites but are not yet walk-in; do not link to wrong Hoenn homes.
    home_door=doors[4]
    village['warp_events']=[
        {'x':station_door[0],'y':station_door[1],'elevation':0,'dest_map':'MAP_QUELLGRUND_STATION','dest_warp_id':'0'},
        {'x':home_door[0],'y':home_door[1],'elevation':0,'dest_map':'MAP_QUELLGRUND_HOME','dest_warp_id':'0'},
    ]
    village['coord_events']=[]
    village['bg_events']=[
        sign(25,23,'Quellgrund_EventScript_Dorfschild'),
        sign(14,22,'Quellgrund_EventScript_Station'),
        sign(8,21,'Quellgrund_EventScript_Schutzgebiet'),
        sign(31,2,'Quellgrund_EventScript_Nordweg'),
    ]
    for i,door in enumerate(doors):
        if i!=4:
            village['bg_events'].append(sign(door[0],door[1],'Quellgrund_EventScript_Wohnhaus'))
    dump_json('data/maps/Quellgrund/map.json',village)

    # Nature reserve map. Same vertical dimension as the village so the
    # two opposing side connections have the same offset.
    nature={
        'id':'MAP_QUELLWALD','name':'Quellwald','layout':'LAYOUT_QUELLWALD',
        'music':'MUS_ROUTE101','region':'REGION_HOENN','region_map_section':'MAPSEC_LITTLEROOT_TOWN',
        'requires_flash':False,'weather':'WEATHER_SUNNY','map_type':'MAP_TYPE_ROUTE',
        'allow_cycling':False,'allow_escaping':False,'allow_running':True,
        'show_map_name':False,'battle_scene':'MAP_BATTLE_SCENE_NORMAL',
        'connections':[{'map':'MAP_QUELLGRUND','offset':0,'direction':'right'}],
        'object_events':[
            npc('OBJ_EVENT_GFX_PROF_BIRCH',15,17,'Quellwald_EventScript_Wacholder'),
            npc('OBJ_EVENT_GFX_SCIENTIST_1',20,21,'Quellwald_EventScript_Wissenschaftler'),
        ],
        'warp_events':[],'coord_events':[],
        'bg_events':[sign(24,22,'Quellwald_EventScript_Naturhinweis')],
    }
    dump_json('data/maps/Quellwald/map.json',nature)

    # Two distinct map IDs sharing the existing and already tested Hoenn
    # interiors. No accidental exit to Wurzelheim/Littleroot.
    lab_src=read_json('data/maps/LittlerootTown_ProfessorBirchsLab/map.json')
    lab=copy.deepcopy(lab_src)
    lab.update(id='MAP_QUELLGRUND_STATION',name='Quellgrund_Station',
               region_map_section='MAPSEC_LITTLEROOT_TOWN',
               object_events=[npc('OBJ_EVENT_GFX_PROF_BIRCH',6,4,'Quellgrund_Station_EventScript_Wacholder'),
                              npc('OBJ_EVENT_GFX_SCIENTIST_1',9,8,'Quellgrund_Station_EventScript_Assistenz')],
               bg_events=[],coord_events=[])
    lab['warp_events']=[{'x':x,'y':12,'elevation':0,'dest_map':'MAP_QUELLGRUND','dest_warp_id':'0'} for x in (6,7)]
    dump_json('data/maps/Quellgrund_Station/map.json',lab)

    house_src=read_json('data/maps/LittlerootTown_BrendansHouse_1F/map.json')
    home=copy.deepcopy(house_src)
    home.update(id='MAP_QUELLGRUND_HOME',name='Quellgrund_Home',
                object_events=[npc('OBJ_EVENT_GFX_MOM',2,6,'Quellgrund_Home_EventScript_Mutter')],
                bg_events=[],coord_events=[])
    home['warp_events']=[{'x':x,'y':8,'elevation':0,'dest_map':'MAP_QUELLGRUND','dest_warp_id':'1'} for x in (8,9)]
    dump_json('data/maps/Quellgrund_Home/map.json',home)

    scripts=r'''@ QUELLGRUND V2 – Gameplay-first German-language dialogues.
@ The other building interiors and the starter choice are later milestones.
Quellgrund_MapScripts::
    .byte 0

Quellwald_MapScripts::
    .byte 0

Quellgrund_Station_MapScripts::
    .byte 0

Quellgrund_Home_MapScripts::
    .byte 0

Quellgrund_EventScript_Freund::
    msgbox Quellgrund_Text_Freund, MSGBOX_NPC
    end
Quellgrund_EventScript_Bewohner::
    msgbox Quellgrund_Text_Bewohner, MSGBOX_NPC
    end
Quellgrund_EventScript_Nachbarin::
    msgbox Quellgrund_Text_Nachbarin, MSGBOX_NPC
    end
Quellgrund_EventScript_Bewohnerin::
    msgbox Quellgrund_Text_Bewohnerin, MSGBOX_NPC
    end
Quellgrund_EventScript_Dorfschild::
    msgbox Quellgrund_Text_Dorfschild, MSGBOX_SIGN
    end
Quellgrund_EventScript_Station::
    msgbox Quellgrund_Text_Station, MSGBOX_SIGN
    end
Quellgrund_EventScript_Schutzgebiet::
    msgbox Quellgrund_Text_Schutzgebiet, MSGBOX_SIGN
    end
Quellgrund_EventScript_Nordweg::
    msgbox Quellgrund_Text_Nordweg, MSGBOX_SIGN
    end
Quellgrund_EventScript_Wohnhaus::
    msgbox Quellgrund_Text_Wohnhaus, MSGBOX_SIGN
    end
Quellwald_EventScript_Wacholder::
    msgbox Quellwald_Text_Wacholder, MSGBOX_NPC
    end
Quellwald_EventScript_Wissenschaftler::
    msgbox Quellwald_Text_Wissenschaftler, MSGBOX_NPC
    end
Quellwald_EventScript_Naturhinweis::
    msgbox Quellwald_Text_Naturhinweis, MSGBOX_SIGN
    end
Quellgrund_Station_EventScript_Wacholder::
    msgbox Quellgrund_Station_Text_Wacholder, MSGBOX_NPC
    end
Quellgrund_Station_EventScript_Assistenz::
    msgbox Quellgrund_Station_Text_Assistenz, MSGBOX_NPC
    end
Quellgrund_Home_EventScript_Mutter::
    msgbox Quellgrund_Home_Text_Mutter, MSGBOX_NPC
    end

Quellgrund_Text_Freund:
    .string "Die Berge sehen heute so nah aus!\n"
    .string "Irgendwann forsche ich selbst.\p"
    .string "Wacholder ist wohl im Schutzgebiet.$"
Quellgrund_Text_Bewohner:
    .string "Frueher war der Bach unser Weg\n"
    .string "durch das ganze Tal.\p"
    .string "Die alte Bruecke haelt bis heute.$"
Quellgrund_Text_Nachbarin:
    .string "In Quellgrund kennt wirklich\n"
    .string "jeder jeden.\p"
    .string "Wenn du gehst, komm auch mal\n"
    .string "wieder vorbei!$"
Quellgrund_Text_Bewohnerin:
    .string "Hinter den Haeusern beginnen\n"
    .string "die steilen Waldhaenge.$"
Quellgrund_Text_Dorfschild:
    .string "QUELLGRUND\n"
    .string "Ein Dorf zwischen Wald und Berg.$"
Quellgrund_Text_Station:
    .string "FORSCHUNGSSTATION QUELLGRUND\n"
    .string "Leitung: Professor Wacholder$"
Quellgrund_Text_Schutzgebiet:
    .string "NATURSCHUTZGEBIET QUELLWALD\n"
    .string "Bitte auf den Wegen bleiben.$"
Quellgrund_Text_Nordweg:
    .string "QUELLPFAD\n"
    .string "Der Weg fuehrt ins Hochland.$"
Quellgrund_Text_Wohnhaus:
    .string "Ein bewohntes Haus.\n"
    .string "Im Prototyp noch geschlossen.$"
Quellwald_Text_Wacholder:
    .string "Ah, da bist du ja!\p"
    .string "Ich beobachte gerade eine\n"
    .string "kleine Gruppe POKéMON.\p"
    .string "Sie leben hier ganz anders als\n"
    .string "wir es im Labor vermuten.\p"
    .string "Wir sehen uns bald wieder!$"
Quellwald_Text_Wissenschaftler:
    .string "Wacholder notiert jedes Detail.\n"
    .string "Hier ist die Natur zu Hause.$"
Quellwald_Text_Naturhinweis:
    .string "BEOBACHTUNGSLICHTUNG\n"
    .string "Ruhe bewahren, POKéMON schuetzen.$"
Quellgrund_Station_Text_Wacholder:
    .string "Willkommen in der Station!\p"
    .string "Schau ruhig im Quellwald\n"
    .string "vorbei. Dort forsche ich oft.$"
Quellgrund_Station_Text_Assistenz:
    .string "Unsere Arbeit beginnt dort,\n"
    .string "wo die Wege enden.$"
Quellgrund_Home_Text_Mutter:
    .string "Fruehstueck steht noch bereit!\p"
    .string "Draussen ist es kalt. Denk an\n"
    .string "deine Jacke, mein Schatz.$"
'''
    # Note: source is a raw Python string, so \n is preserved as the
    # expected literal escape sequence for the GBA script text preprocessor.
    save('data/maps/Quellgrund/scripts.inc',scripts)
    # The V1 entry already exists in event_scripts.s and new_game.c. In V2,
    # only update the starting coordinates and keep the code site idempotent.
    p=need('src/new_game.c')
    text=p.read_text(encoding='utf8')
    old='SetWarpDestination(MAP_GROUP(MAP_QUELLGRUND), MAP_NUM(MAP_QUELLGRUND), WARP_ID_NONE, 10, 12);'
    new='SetWarpDestination(MAP_GROUP(MAP_QUELLGRUND), MAP_NUM(MAP_QUELLGRUND), WARP_ID_NONE, 32, 33);'
    if old in text:
        save('src/new_game.c',text.replace(old,new,1))
    elif new not in text:
        raise RuntimeError('Startpunkt V1 nicht gefunden! Bitte V1 nicht manuell ueberschreiben.')
    events=need('data/event_scripts.s').read_text(encoding='utf8')
    if events.count('.include "data/maps/Quellgrund/scripts.inc"') != 1:
        raise RuntimeError('Quellgrund script inclusion is missing/duplicated; install V1 first.')
    # Check all positions are on the maps; encourage build, then walking test.
    assert all(0<=x<W and 0<=y<H for x,y in doors)
    assert len(doors)==7
    assert len(town)==W*H and len(reserve)==NATURE_W*NATURE_H
    print('\nFERTIG: Quellgrund V2 Karten / Gebaeude / Naturschutzgebiet erstellt.')
    print('Next: make -j2 ; install newly compiled pokeemerald.gba in Delta.')
    print('IMPORTANT: START A NEW GAME (old save contains old player location).')
    print('Placeholder note: bridge / cliff tiles and all NPC collisions need Delta playtesting.')


if __name__=='__main__':
    try:
        main()
    except (RuntimeError, ValueError, OSError, AssertionError, KeyError) as err:
        print('FEHLER:',err,file=sys.stderr)
        sys.exit(1)
