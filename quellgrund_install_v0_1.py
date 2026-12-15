#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""Quellgrund prototype installer for rh-hideout/pokeemerald-expansion.

Run inside the root of the user's forked pokeemerald-expansion repository:
    python3 quellgrund_install_v0_1.py
    make -j2

This intentionally produces a LIMITED, testable new-game starting location.
It does not replace the game engine or pretend that Chapter 1 is complete.
"""

from pathlib import Path
import json
import shutil
import struct
import sys

ROOT = Path.cwd()
V = "v0.1"


def need(path):
    p = ROOT / path
    if not p.exists():
        raise RuntimeError(f"Datei fehlt: {path}\nBitte das Skript im Hauptordner von pokeemerald-expansion ausfuehren.")
    return p


def store_existing_once(path, content):
    target = ROOT / path
    if target.exists() and target.read_text(encoding="utf-8") == content:
        return
    target.parent.mkdir(parents=True, exist_ok=True)
    target.write_text(content, encoding="utf-8")
    print("  aktualisiert:", path)


def load_json(path):
    return json.loads(need(path).read_text(encoding="utf-8"))


def dump_json(path, value):
    store_existing_once(path, json.dumps(value, ensure_ascii=False, indent=2) + "\n")


def patch_file(path, existing, replacement):
    p = need(path)
    data = p.read_text(encoding="utf-8")
    if replacement in data:
        print("  bereits vorhanden:", path)
        return
    if data.count(existing) != 1:
        raise RuntimeError(f"Erwartete Stelle in {path} nicht genau einmal gefunden. Keine Aenderung vorgenommen.")
    p.write_text(data.replace(existing, replacement, 1), encoding="utf-8")
    print("  angepasst:", path)


def make_layout():
    original_map = need("data/layouts/LittlerootTown/map.bin").read_bytes()
    wild_map = need("data/layouts/Route101/map.bin").read_bytes()
    border = need("data/layouts/LittlerootTown/border.bin").read_bytes()
    w = h = 20
    assert len(original_map) == 2 * w * h, f"Unerwartete Littleroot-Groesse: {len(original_map)}"
    assert len(wild_map) == 2 * w * h, f"Unerwartete Route101-Groesse: {len(wild_map)}"
    original = list(struct.unpack("<400H", original_map))
    nature = list(struct.unpack("<400H", wild_map))

    # Distinct experimental landscape: replace the old east-side house area
    # with a forest patch from a tileset-compatible neighbouring route. This
    # is intentionally a first GAME MAP, not final graphic design.
    # The original house/front laboratory remain as visual placeholders.
    for dy in range(8):
        for dx in range(8):
            sx, sy = 2 + dx, 3 + dy
            tx, ty = 11 + dx, 2 + dy
            original[ty * w + tx] = nature[sy * w + sx]
    # A small extra patch of forest/grass on the east edge of the village.
    for dy in range(3):
        for dx in range(3):
            tx, ty = 16 + dx, 14 + dy
            original[ty * w + tx] = nature[(13 + dy) * w + (1 + dx)]

    dest = ROOT / "data/layouts/Quellgrund"
    dest.mkdir(parents=True, exist_ok=True)
    (dest / "map.bin").write_bytes(struct.pack("<400H", *original))
    (dest / "border.bin").write_bytes(border)
    print("  erzeugt: data/layouts/Quellgrund/map.bin + border.bin")


def make_map_and_scripts():
    base = load_json("data/maps/LittlerootTown/map.json")
    # Keep basic map attributes from a known-good vanilla map, and completely
    # replace the objects/scripts with our own independent Quellgrund setup.
    village = {
        "id": "MAP_QUELLGRUND",
        "name": "Quellgrund",
        "layout": "LAYOUT_QUELLGRUND",
        "music": "MUS_LITTLEROOT",  # provisional Hoenn music
        "region": "REGION_HOENN",   # provisional until original region map exists
        "region_map_section": "MAPSEC_LITTLEROOT_TOWN",  # placeholder
        "requires_flash": False,
        "weather": "WEATHER_SUNNY",
        "map_type": "MAP_TYPE_TOWN",
        "allow_cycling": False,
        "allow_escaping": False,
        "allow_running": True,
        "show_map_name": False,  # don't show misleading 'Littleroot Town'
        "battle_scene": "MAP_BATTLE_SCENE_NORMAL",
        "connections": None,
        "object_events": [],
        "warp_events": [],  # interior maps and doors are a later milestone
        "coord_events": [],
        "bg_events": [],
    }
    # Copy a tested NPC structure to keep the expected event schema.
    npc_template = base["object_events"][0]

    def npc(sprite, x, y, script, moving=False):
        out = {k: v for k, v in npc_template.items() if k != "local_id"}
        out.update({
            "graphics_id": sprite,
            "x": x, "y": y, "elevation": 3,
            "movement_type": "MOVEMENT_TYPE_LOOK_AROUND" if moving else "MOVEMENT_TYPE_FACE_DOWN",
            "movement_range_x": 0, "movement_range_y": 0,
            "trainer_type": "TRAINER_TYPE_NONE",
            "trainer_sight_or_berry_tree_id": "0",
            "script": script,
            "flag": "0"
        })
        return out

    village["object_events"] = [
        npc("OBJ_EVENT_GFX_PROF_BIRCH", 12, 13, "Quellgrund_EventScript_Wacholder"),
        npc("OBJ_EVENT_GFX_BOY_2", 14, 17, "Quellgrund_EventScript_Freund", moving=True),
        npc("OBJ_EVENT_GFX_OLD_MAN", 16, 10, "Quellgrund_EventScript_Bewohner"),
    ]
    village["bg_events"] = [
        {"type": "sign", "x": 15, "y": 13, "elevation": 0,
         "player_facing_dir": "BG_EVENT_PLAYER_FACING_ANY",
         "script": "Quellgrund_EventScript_Dorfschild"},
        {"type": "sign", "x": 6, "y": 17, "elevation": 0,
         "player_facing_dir": "BG_EVENT_PLAYER_FACING_ANY",
         "script": "Quellgrund_EventScript_Station"},
    ]
    dump_json("data/maps/Quellgrund/map.json", village)

    scripts = r'''Quellgrund_MapScripts::
    .byte 0

Quellgrund_EventScript_Wacholder::
    msgbox Quellgrund_Text_Wacholder, MSGBOX_NPC
    end

Quellgrund_EventScript_Freund::
    msgbox Quellgrund_Text_Freund, MSGBOX_NPC
    end

Quellgrund_EventScript_Bewohner::
    msgbox Quellgrund_Text_Bewohner, MSGBOX_NPC
    end

Quellgrund_EventScript_Dorfschild::
    msgbox Quellgrund_Text_Dorfschild, MSGBOX_SIGN
    end

Quellgrund_EventScript_Station::
    msgbox Quellgrund_Text_Station, MSGBOX_SIGN
    end

Quellgrund_Text_Wacholder:
    .string "Professor Wacholder:\n"
    .string "Ah, da bist du ja!\p"
    .string "Ich frage mich, was POKéMON\n"
    .string "tun, wenn wir nicht da sind.\p"
    .string "Das hier ist erst unsere erste\n"
    .string "Feldstudie in Quellgrund.$"

Quellgrund_Text_Freund:
    .string "Ich will selbst einmal POKéMON\n"
    .string "erforschen. Nicht nur kämpfen!\p"
    .string "Vielleicht sehen wir uns an der\n"
    .string "Universität wieder.$"

Quellgrund_Text_Bewohner:
    .string "Die Wege hinter Quellgrund\n"
    .string "führen tief ins Hochland.\p"
    .string "Nimm dir Zeit für die Reise.$"

Quellgrund_Text_Dorfschild:
    .string "QUELLGRUND\n"
    .string "Ein Dorf zwischen Wald und Berg.$"

Quellgrund_Text_Station:
    .string "FORSCHUNGSSTATION QUELLGRUND\n"
    .string "Leitung: Prof. Wacholder$"
'''.lstrip()
    store_existing_once("data/maps/Quellgrund/scripts.inc", scripts)


def main():
    print("Quellgrund", V, "- Emerald-Expansion-Kartenprototyp")
    need("Makefile")
    need("data/maps/map_groups.json")
    need("data/layouts/layouts.json")
    need("src/new_game.c")
    need("data/event_scripts.s")

    groups = load_json("data/maps/map_groups.json")
    name = "Quellgrund"
    if name not in groups["gMapGroup_TownsAndRoutes"]:
        groups["gMapGroup_TownsAndRoutes"].append(name)
        dump_json("data/maps/map_groups.json", groups)
        print("  registriert: MAP_QUELLGRUND")
    else:
        print("  Karte bereits registriert")

    layouts = load_json("data/layouts/layouts.json")
    if not any(layout.get("id") == "LAYOUT_QUELLGRUND" for layout in layouts["layouts"]):
        layouts["layouts"].append({
            "id": "LAYOUT_QUELLGRUND", "name": "Quellgrund_Layout",
            "width": 20, "height": 20,
            "primary_tileset": "gTileset_General",
            "secondary_tileset": "gTileset_Petalburg",
            "border_filepath": "data/layouts/Quellgrund/border.bin",
            "blockdata_filepath": "data/layouts/Quellgrund/map.bin",
            "layout_version": "emerald"
        })
        dump_json("data/layouts/layouts.json", layouts)
        print("  registriert: LAYOUT_QUELLGRUND")
    else:
        print("  Layout bereits registriert")

    make_layout()
    make_map_and_scripts()
    patch_file("data/event_scripts.s",
               '\t.include "data/maps/LittlerootTown/scripts.inc"',
               '\t.include "data/maps/LittlerootTown/scripts.inc"\n\t.include "data/maps/Quellgrund/scripts.inc"')
    patch_file("src/new_game.c",
               'SetWarpDestination(MAP_GROUP(MAP_INSIDE_OF_TRUCK), MAP_NUM(MAP_INSIDE_OF_TRUCK), WARP_ID_NONE, -1, -1);',
               'SetWarpDestination(MAP_GROUP(MAP_QUELLGRUND), MAP_NUM(MAP_QUELLGRUND), WARP_ID_NONE, 10, 12);')

    print("\nFERTIG: Quellgrund ist als eigene Karte eingebunden.")
    print("Nächste Schritte: make -j2, dann pokeemerald.gba in Delta testen.")
    print("WICHTIG: Neues Spiel starten! Alte Smaragd-Spielstände nicht verwenden.")
    print("Noch Platzhalter: Gebäude, Professor-Sprite, Musik, Innenräume, Starter, Routen.")


if __name__ == "__main__":
    try:
        main()
    except (RuntimeError, ValueError, OSError, AssertionError, KeyError) as err:
        print("FEHLER:", err, file=sys.stderr)
        sys.exit(1)
