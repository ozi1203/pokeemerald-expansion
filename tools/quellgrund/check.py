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
    outside_attrs = sum((words("data/tilesets/quellgrund/" + k + "_behavior.bin")
                 for k in ("base", "detail")), [])
    by_id = {m["id"]: m for m in maps.values()}
    graph = {name: set() for name in maps}
    edges = {}
    seen = {}
    for name, m in maps.items():
        layout = layouts[m["layout"]]
        attrs = (outside_attrs[:512] + words("data/tilesets/quellgrund/room_behavior.bin")
                 if layout["secondary_tileset"] == "gTileset_TalRoom" else outside_attrs)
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
        if name in ("Muehlsteg","Hohenfels","Doppelwehr"):
            start = next(p for p in sides["down"] if p in walkable)
            require(not (set(sides["up"]) & flood(start,walkable)), name + " gate bypass")
            gate = next(e for e in m["object_events"] if e["flag"] != "0")
            walkable.add(position(gate))
        if name == "Eichfurt_Arena":
            # Validate reachability after each physical change, including the exit.
            start = (9,20)
            switches = [(6,18),(6,11),(13,10),(9,3)]
            for index,(x,y,b,d) in enumerate([(4,15,2,2),(8,12,4,2),(12,7,2,2)]):
                region = flood(start,walkable)
                require(adjacent(switches[index]) & region and not (adjacent(switches[index+1]) & region), "Lock sequence")
                walkable.update((i,j) for i in range(x,x+b) for j in range(y,y+d))
                require(f"setmetatileinrange {x}, {y}, {x+b-1}, {y+d-1}, 44, FALSE, 3" in read("data/maps/Eichfurt_Arena/scripts.inc"),"Steg")
        if name in ("Quellpfad","Windgrat","Schieferweg","Erlenau"):
            for o in m["object_events"]:
                if o["script"].split("_")[-1] not in ("JON","PIT","ARNE","LIO","ILO"):
                    continue
                sign = 1 if o["movement_type"].endswith("RIGHT") else -1
                sight = {(o["x"]+sign*i,o["y"]) for i in range(1,1+int(o["trainer_sight_or_berry_tree_id"]))}
                start = next(p for p in sides["down"] if p in walkable)
                require(sight<=walkable and not (set(sides["up"]) & flood(start,walkable-sight)), o["script"]+" bypass")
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
    aliases = dict(re.findall(r"^#define (TRAINER_TAL_\w+) (TRAINER_\w+)$", read("include/constants/opponents.h"), re.M))
    ids = [aliases.get(t,t) for t in opponents]
    require(len(set(ids)) == len(ids) == 27 and all(teams.count(f"=== {t} ===")==1 for t in ids), "Teams")
    require(scripts.count("Ende des ersten Kapitels.")==1 and "Ende des ersten Kapitels." in read("data/maps/Eichfurt_Arena/scripts.inc"),"Premature ending")
    for i in range(3):
        part = scripts.split(f"Hohenfels_Arena_Klang{i}::")[1].split("addvar VAR_TAL_CHIMES, 1")[0]
        require(all("goto_if_not_defeated TRAINER_TAL_" + k in part for k in ["KIM", "OLE"]), "Trial")
    require(sorted(re.findall(r"goto_if_ne VAR_TAL_CHIMES, (\d),", scripts)) == ["0","1","2"], "Bells")
    require("goto_if_lt VAR_TAL_CHIMES, 3" in scripts and "goto_if_set FLAG_BADGE01_GET, Hohenfels_Arena_Nachher" in scripts, "Leader")
    win = scripts.split("Hohenfels_Arena_Sieg::")[1].split("releaseall")[0]
    require("setflag FLAG_BADGE01_GET" in win and "setvar VAR_TAL_JOURNAL, 1" in win, "Chapter")


def check_progression(scripts):
    """Trace branching instructions. Inject menu choices and battle outcomes.
    The actual engine handles rendering, movement, inventory capacity and battle AI.
    """
    import operator
    from itertools import product

    code = [line.strip() for line in scripts.splitlines() if line.strip()]
    labels = {line.rstrip(":"): i for i, line in enumerate(code) if line.endswith(":")}
    comparisons = {"eq": operator.eq, "lt": operator.lt, "ge": operator.ge, "ne": operator.ne}

    def visit(label, answers=(), win=True):
        pc = labels[label]
        answer = iter(answers)
        result = {}
        stack = []
        for step in range(250):
            pc += 1
            if code[pc].endswith(":"):
                continue
            command, *args = code[pc].replace(",", "").split()
            if command == "end":
                return result
            if command == "call" and args[0].startswith(("Doppelwehr_","Eichfurt_Arena_")):
                stack.append(pc)
                pc = labels[args[0]]
            elif command == "return":
                pc = stack.pop()
            elif command == "goto":
                pc = labels[args[0]]
            elif command.startswith("goto_if_"):
                test = command[8:]
                if test in ("defeated", "set", "not_defeated", "unset"):
                    jump = (args[0] in flags) != (test in ("not_defeated","unset"))
                else:
                    value = args[1]
                    jump = comparisons[test](state.get(args[0], 0), int(value) if value.isdigit() else value)
                if jump:
                    pc = labels[args[-1]]
            elif command == "setvar":
                state[args[0]] = int(args[1])
            elif command == "addvar":
                state[args[0]] = state.get(args[0], 0) + int(args[1])
            elif command == "setflag":
                flags.add(args[0])
                result[args[0]] = True
            elif command == "multichoicegrid" or (command == "msgbox" and args[-1] == "MSGBOX_YESNO"):
                state["VAR_RESULT"] = next(answer)
            elif command == "givemon":
                result["partner"] = args[0]
                state["VAR_RESULT"] = "MON_GIVEN_TO_PARTY"
            elif command == "trainerbattle_single":
                result["battle"] = args[0]
                if not win:
                    return result
                flags.add(args[0])
                if len(args) > 3:
                    pc = labels[args[3]]
        raise ValueError(f"Possible loop in {label}")

    partners = set()
    for i in range(9):
        state, flags = {}, set()
        professor = "Quellwald_Wacholder"
        visit("Quellgrund_Spur")
        visit(professor)
        require(state["VAR_QUELLGRUND_SURVEY"] == 2, "Early access")
        visit("Quellgrund_Spur")
        visit(professor, [i, "NO", 127])
        require("FLAG_SYS_POKEMON_GET" not in flags, "Choice cancellation")
        partners.add(visit(professor, [i, "YES", "NO"])["partner"])
        require(state["VAR_STARTER_MON"] == i and "FLAG_SYS_POKEMON_GET" in flags, "Choice")
        require("partner" not in visit(professor), "Repeated gift")
    require(len(partners) == 9, "Duplicate choice")

    arena = "Hohenfels_Arena_"
    badge = "FLAG_BADGE01_GET"
    solutions = []
    for kim, ole, sequence in product([False, True], [False, True], product(range(3), repeat=3)):
        flags, state = set(), {}
        if kim:
            visit(arena + "KIM")
        if ole:
            visit(arena + "OLE")
        for key in sequence:
            visit(arena + "Klang" + str(key))
        outcome = visit(arena + "Mira", win=False)
        require(badge not in flags, "Badge on defeat")
        if "battle" in outcome:
            require(kim and ole, "Skipped trial")
            solutions.append(sequence)
            require(badge in visit(arena + "Mira") and state["VAR_TAL_JOURNAL"] == 1, "Retry")
            require(badge not in visit(arena + "Mira"), "Repeated reward")
    require(solutions == [(0, 2, 1)], "Unexpected arena solution")
    for choice, mill, clue in product(("YES","NO"),("YES","NO"),(0,1)):
        flags,state=set(),{"VAR_TAL_RELIC":clue}
        visit("Muehlsteg_Muehle_Brot",[mill])
        require("FLAG_UNUSED_0x268" in flags,"Mill")
        visit("Hohenfels_Archiv_Freund")
        require("FLAG_UNUSED_0x269" not in flags,"Pass before 1")
        flags.add(badge)
        state["VAR_TAL_JOURNAL"]=1
        visit("Hohenfels_Archiv_Freund")
        require("FLAG_UNUSED_0x269" in flags and state["VAR_TAL_JOURNAL"]==2,"Pass")
        visit("Doppelwehr_Nord")
        visit("Doppelwehr_Freund")
        require("FLAG_UNUSED_0x26C" not in flags, "Gate")
        visit("Doppelwehr_Sued")
        visit("Doppelwehr_Freund",[choice])
        require("FLAG_UNUSED_0x26C" in flags and state["VAR_TAL_JOURNAL"]==3 and state["VAR_TAL_FLUSS"]==(1 if choice=="YES" else 2), "River")
        arena="Eichfurt_Arena_"
        final=arena+"Nela"
        for stage, key in enumerate(("Einlass","Quer","Ober")):
            require("battle" not in visit(final), "Skipped locks")
            if stage:
                visit(arena+key)
                require(state["VAR_TAL_PEGEL"]==stage,"Skipped trainer")
                visit(arena+("KAI" if stage==1 else "FEE"))
                visit(arena+("Hoch" if stage==1 else "Tief"))
                require(state["VAR_TAL_PEGEL"]==stage,"Wrong sluice")
            visit(arena+key)
            visit(arena+key)
            visit(arena+"Pegel")
            require(state["VAR_TAL_PEGEL"]==stage+1,"Lock or reload")
        goal="FLAG_BADGE02_GET"
        require("battle" in visit(final,win=False) and goal not in flags and state["VAR_TAL_JOURNAL"]==3,"Loss")
        require(goal in visit(final) and state["VAR_TAL_JOURNAL"]==4,"Chapter")
        require(not visit(final),"Duplicate badge")
    print("OK: 9 choices, 108 bell trials, 8 branching chapter paths with retries")


def main():
    groups = json.loads(read("data/maps/map_groups.json"))
    names = [name for key in groups["group_order"] for name in groups[key]
             if name.startswith(("Quell", "Windgrat", "Hohenfels", "Muehlsteg", "Doppelwehr", "Schieferweg", "Erlenau", "Eichfurt"))]
    maps = {name: json.loads(read(f"data/maps/{name}/map.json")) for name in names}
    by_id = {m["id"]: m for m in maps.values()}
    require(len(names) == len(by_id) == 34, "Missing or duplicate maps")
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
    check_progression(scripts)
    # A same-map palette fade copies the current time tint back into the base
    # palette, darkening future draws. Hardware fades leave those colors alone.
    require(not re.search(r"^\s*fadescreen(?:speed)?\s",scripts,re.M), "Unsafe same-map fade")
    pairs = re.findall(r"fadescreenswapbuffers FADE_(TO|FROM)_(BLACK|WHITE)", scripts)
    require(len(pairs) % 2 == 0 and all(direction == "TO" and pairs[i+1] == ("FROM", color)
            for i,(direction,color) in enumerate(pairs) if i % 2 == 0), "Unpaired fade")
    require(scripts.count("playfanfare MUS_HEAL") == 9, "Missing healer")
    counts = [sum(len(m[k]) for m in maps.values()) for k in ("object_events", "warp_events")]
    print(f"OK: {len(maps)} maps, {counts[0]} objects, {counts[1]} warps, 9 partners and two badges")


if __name__ == "__main__":
    main()
