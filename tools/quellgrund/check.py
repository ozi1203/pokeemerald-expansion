"""Run from any directory with python3 tools/quellgrund/check.py. No ROM needed."""
import json
import re
import struct
from pathlib import Path
from itertools import product

ROOT = Path(__file__).resolve().parents[2]


def read(path):
    return (ROOT / path).read_text(encoding="utf-8")


def require(ok, message):
    if not ok:
        raise ValueError(message)


def position(event):
    return event["x"], event["y"]


def adjacent(p):
    x, y = p
    return {(x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)}


def flood(start, allowed):
    require(start in allowed, f"Blocked starting point {start}")
    seen, pending = {start}, [start]
    while pending:
        for point in (adjacent(pending.pop()) & allowed) - seen:
            seen.add(point)
            pending.append(point)
    return seen


def check_walk(m, layout):
    # Static passability only. Does not emulate tile behaviours or moving NPCs.
    name = m["name"]
    width, height = layout["width"], layout["height"]
    data = (ROOT / layout["blockdata_filepath"]).read_bytes()
    tiles = struct.unpack(f"<{width * height}H", data)
    grid = {(n % width, n // width): tile for n, tile in enumerate(tiles)}
    outside = name in ("Quellgrund", "Quellwald")
    floor = {p for p, t in grid.items() if not (t & 0xC00)
             and (not outside or (t >> 12) == 3)}
    npcs = {position(e) for e in m["object_events"]}
    entries = [position(e) for e in m["warp_events"]]
    require(len(npcs) == len(m["object_events"]) and npcs <= floor,
            f"{name}: overlapping or blocked NPCs {npcs - floor}")
    require(len(set(entries)) == len(entries) and not (set(entries) & npcs),
            f"{name}: overlapping warps")
    allowed = floor - npcs
    if name == "Quellgrund":
        start = (32, 33)
        require(len(entries) == 8, "Missing village door")
        require(all((grid[p] & 0x3FF) in (0x248, 0x249) for p in entries),
                "Door warp is not on a door")
        entries = [(x, y + 1) for x, y in entries] + [(0, 22)]
    elif name == "Quellwald":
        start = (29, 22)
    else:
        start = entries[0]
    seen = flood(start, allowed)
    require(set(entries) <= seen, f"{name}: unreachable warps {set(entries) - seen}")
    for e in m["object_events"] + m["bg_events"]:
        require(position(e) in grid and adjacent(position(e)) & seen,
                f"{name}: unreachable {e['script']}")


def check_survey(script):
    # Follow the restricted goto/setvar subset used by the prologue dialogues.
    blocks = dict(re.findall(r"^(\w+)::?\n((?:\t[^\n]*\n)+)", script, re.M))
    actors = ["Quellgrund_EventScript_Freund", "Quellwald_EventScript_Wacholder",
              "Quellgrund_EventScript_Bruecke", "Quellgrund_Station_EventScript_Assistenz"]

    def visit(actor, stage):
        for command in blocks[actor].splitlines():
            args = command.strip().replace(",", "").split()
            if args[0] == "goto_if_ge":
                require(args[1] == "VAR_QUELLGRUND_SURVEY", actor)
                if stage >= int(args[2]):
                    return visit(args[3], stage)
            elif args[0] == "setvar":
                require(args[1] == "VAR_QUELLGRUND_SURVEY", actor)
                stage = int(args[2])
            elif args[0] == "msgbox":
                require(args[1] in blocks, args[1])
                return stage
        raise ValueError(actor)

    for index, stage in product(range(4), range(5)):
        expected = max(stage, index + 1) if index < 2 or stage == index else stage
        require(visit(actors[index], stage) == expected, f"Survey {index}, stage {stage}")


def main():
    groups = json.loads(read("data/maps/map_groups.json"))
    names = [name for key in groups["group_order"] for name in groups[key]
             if name.startswith(("Quellgrund", "Quellwald"))]
    maps = {name: json.loads(read(f"data/maps/{name}/map.json")) for name in names}
    by_id = {m["id"]: m for m in maps.values()}
    require(len(names) == len(by_id) == 11, "Missing or duplicate maps")
    layouts = {l["id"]: l for l in json.loads(read("data/layouts/layouts.json"))["layouts"]}
    includes = read("data/event_scripts.s")
    scripts = ""
    for name, m in maps.items():
        path = f"data/maps/{name}/scripts.inc"
        require(includes.count(f'.include "{path}"') == 1, path)
        script = read(path)
        scripts += script + "\n"
        require(m["name"] == name and f"{name}_MapScripts::" in script, name)
        for e in m["object_events"] + m["bg_events"]:
            require(e["script"] + "::" in script, e["script"])
        for e in m["warp_events"]:
            dest = by_id[e["dest_map"]]
            index = int(e["dest_warp_id"])
            require(0 <= index < len(dest["warp_events"]), f"{name}: invalid warp")
            back = dest["warp_events"][index]
            require(back["dest_map"] == m["id"], f"{name}: wrong return map")
            # Two adjacent indoor exit tiles can share the same exterior door.
            if name == "Quellgrund":
                require(m["warp_events"][int(back["dest_warp_id"])] == e, "Wrong door")
        check_walk(m, layouts[m["layout"]])
    for name, other, side in [("Quellgrund", "Quellwald", "left"), ("Quellwald", "Quellgrund", "right")]:
        require(dict(direction=side, offset=0, map=maps[other]["id"]) in maps[name]["connections"], name)
    require(position(maps["Quellgrund_Home"]["warp_events"][2]) == (8, 2), "Stairs up")
    require(position(maps["Quellgrund_Home_2F"]["warp_events"][0]) == (7, 1), "Stairs down")
    require("MAP_NUM(MAP_QUELLGRUND), WARP_ID_NONE, 32, 33" in read("src/new_game.c"), "Spawn")
    startup = read("src/overworld.c").split("void CB2_NewGame(void)\n{")[1].split("\n}")[0]
    require("MAP_NUM(MAP_INSIDE_OF_TRUCK)" in startup and
            "MAP_GROUP(MAP_INSIDE_OF_TRUCK)" in startup and
            "else\n        gFieldCallback = FieldCB_WarpExitFadeFromBlack;" in startup, "Truck")
    labels = re.findall(r"^(\w+)::?", scripts, re.M)
    require(len(labels) == len(set(labels)), "Duplicate label")
    require(set(re.findall(r"msgbox (\w+)", scripts)) <= set(labels), "Missing message")
    check_survey(scripts)
    counts = [sum(len(m[k]) for m in maps.values()) for k in ("object_events", "warp_events")]
    print(f"OK: {len(maps)} maps, {counts[0]} NPCs, {counts[1]} warps, 20 survey transitions")


if __name__ == "__main__":
    main()
