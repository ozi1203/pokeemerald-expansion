"""Run from any directory with python3 tools/quellgrund/check.py. No ROM needed."""
import json
import re
import struct
from pathlib import Path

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


def words(path):
    return [t[0] for t in struct.iter_unpack("<H", (ROOT / path).read_bytes())]


def check_world(maps, layouts):
    """Check all entrances from their walkable side, with NPCs in place."""
    attrs = sum((words("data/tilesets/quellgrund/" + k + "_behavior.bin")
                 for k in ("base", "detail")), [])
    by_id = {m["id"]: m for m in maps.values()}
    graph = {name: set() for name in maps}
    edges = {}
    seen = {}
    for name, m in maps.items():
        layout = layouts[m["layout"]]
        w, h = layout["width"], layout["height"]
        tiles = words(layout["blockdata_filepath"])
        require(len(tiles) == w * h, name)
        grid = {(n % w, n // w): tile for n, tile in enumerate(tiles)}
        floor = {p for p, t in grid.items() if not (t & 0xC00)}
        actors = {position(e) for e in m["object_events"]}
        require(len(actors) == len(m["object_events"]) and actors <= floor,
                f"{name}: blocked or overlapping NPCs {actors - floor}")
        warps = m["warp_events"]
        doors = {position(e) for e in warps}
        require(len(doors) == len(warps) and doors <= floor - actors, name + " warps")
        walkable = floor - actors - doors
        outside = m["map_type"] != "MAP_TYPE_INDOOR"
        targets = set()
        for e in warps:
            dest = by_id[e["dest_map"]]
            graph[name].add(dest["name"])
            back = dest["warp_events"][int(e["dest_warp_id"])]
            require(back["dest_map"] == m["id"], name + " wrong return map")
            if outside:
                require(warps[int(back["dest_warp_id"])] == e, name + " return door")
            x, y = position(e)
            behavior = attrs[grid[x, y] & 1023] & 255
            require(behavior == (96 if outside else 101 if y == h - 1 else 97),
                    f"{name}: wrong warp type at {(x, y)}")
            targets.add((x, y - 1 if y == h - 1 else y + 1))
        if name == "Quellgrund_Home_2F":
            targets.add((4, 5))
        if name in ("Quellpfad", "Windgrat"):
            require(any(attrs[grid[p] & 1023] == 2 for p in walkable), name + " grass")
        sides = {"up": [(x, 0) for x in range(w)], "down": [(x, h-1) for x in range(w)],
                 "left": [(0, y) for y in range(h)], "right": [(w-1, y) for y in range(h)]}
        connections = {c["direction"]: c for c in m["connections"] or []}
        if name == "Quellgrund":
            blocked = flood((21, 25), walkable)
            require(not blocked.intersection(sides["up"]) and (0, 17) in blocked,
                    "Before choosing a partner only the forest should be open")
            gate = next(e for e in m["object_events"] if e["flag"] == "FLAG_SYS_POKEMON_GET")
            walkable.add(position(gate))
        for side, line in sides.items():
            openings = {i for i, p in enumerate(line) if p in walkable}
            require(bool(openings) == (side in connections), f"{name}: {side} edge")
            if openings:
                c = connections[side]
                other = by_id[c["map"]]["name"]
                graph[name].add(other)
                require(c["offset"] == 0, name + " offset")
                edges[name, other] = (side, openings)
                targets.update(line[i] for i in openings)
        seen[name] = flood(min(targets), walkable)
        require(targets <= seen[name], f"{name}: unreachable {targets - seen[name]}")
        for e in m["object_events"] + m["bg_events"]:
            require(position(e) in grid and adjacent(position(e)) & seen[name],
                    f"{name}: cannot interact with {e['script']}")
    opposite = {"up": "down", "left": "right", "down": "up", "right": "left"}
    for (name, other), (side, openings) in edges.items():
        require(edges[other, name] == (opposite[side], openings), name + " seam")
    visited, stack = set(), ["Quellgrund_Home_2F"]
    while stack:
        name = stack.pop()
        visited.add(name)
        stack.extend(graph[name] - visited)
    require(visited == set(maps), f"Disconnected maps {set(maps) - visited}")
    heals = json.loads(read("src/data/heal_locations.json"))["heal_locations"]
    for heal in heals:
        if heal["map"] in by_id:
            require(position(heal) in seen[by_id[heal["map"]]["name"]], heal["id"])


def check_story(scripts):
    labels = re.findall(r"^(\w+)::?", scripts, re.M)
    require(len(labels) == len(set(labels)), "Duplicate label")
    for dest in re.findall(r"^\s*(?:msgbox |message |goto |goto_if_\w+ .*?, )(\w+)(?:, MSGBOX_\w+)?$", scripts, re.M):
        require(dest in labels, "Missing script " + dest)
    require("MAP_NUM(MAP_QUELLGRUND_HOME_2F), WARP_ID_NONE, 4, 5" in read("src/new_game.c"), "Spawn")
    options = re.findall(r"goto_if_eq VAR_RESULT, (\d), Quellwald_Wahl(\d)", scripts)
    require(options == [(str(k), str(k)) for k in range(9)], "Starter selection")
    cohort = set()
    for i in range(9):
        branch = scripts.split(f"Quellwald_Wahl{i}::")[1].split("goto Quellwald_Partner")[0]
        mon = re.search(r"showmonpic (SPECIES_\w+)", branch)[1]
        cohort.add(mon)
        for part in ["playmoncry " + mon, "MSGBOX_YESNO", "Quellwald_Zurueck", "givemon " + mon,
                     "MON_GIVEN_TO_PARTY", "setvar VAR_STARTER_MON, " + str(i)]:
            require(part in branch, f"Partner {i}: {part}")
    require(len(cohort) == 9, "Duplicate partners")
    opponents = re.findall(r"trainerbattle_single (TRAINER_TAL_\w+)", scripts)
    teams = read("src/data/trainers.party")
    require(len(set(opponents)) == 9 and all(f"=== {t} ===" in teams for t in opponents), "Teams")
    for i in range(3):
        part = scripts.split(f"Hohenfels_Arena_Klang{i}::")[1].split("addvar VAR_TAL_CHIMES, 1")[0]
        require(all("goto_if_not_defeated TRAINER_TAL_" + k in part for k in ["KIM", "OLE"]), "Trial")
    require(sorted(re.findall(r"goto_if_ne VAR_TAL_CHIMES, (\d),", scripts)) == ["0","1","2"], "Bells")
    require("goto_if_lt VAR_TAL_CHIMES, 3" in scripts and "goto_if_set FLAG_BADGE01_GET, Hohenfels_Arena_Nachher" in scripts, "Leader")
    win = scripts.split("Hohenfels_Arena_Sieg::")[1].split("releaseall")[0]
    require("setflag FLAG_BADGE01_GET" in win and "setvar VAR_TAL_JOURNAL, 1" in win, "Chapter")


def main():
    groups = json.loads(read("data/maps/map_groups.json"))
    names = [name for key in groups["group_order"] for name in groups[key]
             if name.startswith(("Quell", "Windgrat", "Hohenfels", "Muehlsteg"))]
    maps = {name: json.loads(read(f"data/maps/{name}/map.json")) for name in names}
    by_id = {m["id"]: m for m in maps.values()}
    require(len(names) == len(by_id) == 25, "Missing or duplicate maps")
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
            require(e["script"] == "EventScript_PC" or e["script"] + "::" in script, e["script"])
    check_world(maps, layouts)
    check_story(scripts)
    counts = [sum(len(m[k]) for m in maps.values()) for k in ("object_events", "warp_events")]
    print(f"OK: {len(maps)} maps, {counts[0]} objects, {counts[1]} warps, 9 partners and first badge")


if __name__ == "__main__":
    main()
