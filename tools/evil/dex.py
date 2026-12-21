#!/usr/bin/env python3
"""Query Pokémon Evil Emerald's own game data (species, moves, learnsets, trainers, encounters).

Reads the repository sources through the C preprocessor, so every answer reflects the
configs and balance changes of THIS ROM, not the official games. Needs python3 and gcc.
Run `python3 tools/evil/dex.py --help` for the commands.
"""
import argparse, hashlib, json, math, pickle, re, shutil, subprocess, sys, tempfile
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
PARTY = ROOT / "src/data/trainers.party"
STATS = ["HP", "Atk", "Def", "SpA", "SpD", "Spe"]
FIELDS = ["baseHP", "baseAttack", "baseDefense", "baseSpAttack", "baseSpDefense", "baseSpeed"]
# Engine order of natures: index // 5 is the raised stat, index % 5 the lowered one, over Atk, Def, Spe, SpA, SpD.
NATURES = {n: divmod(i, 5) for i, n in enumerate(
    "HARDY LONELY BRAVE ADAMANT NAUGHTY BOLD DOCILE RELAXED IMPISH LAX TIMID HASTY SERIOUS JOLLY NAIVE "
    "MODEST MILD QUIET BASHFUL RASH CALM GENTLE SASSY CAREFUL QUIRKY".split())}
NATURE_STATS = [1, 2, 5, 3, 4]
CONFIGS = ["config/general.h", "config/battle.h", "config/pokemon.h",
           "config/species_enabled.h", "config/item.h"]
SPREAD = {"TARGET_BOTH", "TARGET_FOES_AND_ALLY"}

# Doubles roles. Moves and abilities are matched against the ROM's own learnsets.
ROLES = {
    "fake-out": (["FAKE_OUT"], []),
    "redirect": (["FOLLOW_ME", "RAGE_POWDER"], []),
    "redirect-ability": ([], ["LIGHTNING_ROD", "STORM_DRAIN"]),
    "intimidate": ([], ["INTIMIDATE"]),
    "tailwind": (["TAILWIND"], []),
    "trick-room": (["TRICK_ROOM"], []),
    "speed-drop": (["ICY_WIND", "ELECTROWEB", "BULLDOZE", "ROCK_TOMB", "LOW_SWEEP", "STRING_SHOT"], []),
    "guard": (["WIDE_GUARD", "QUICK_GUARD"], []),
    "protect-like": (["DETECT", "SPIKY_SHIELD", "BANEFUL_BUNKER", "KINGS_SHIELD", "SILK_TRAP",
                      "BURNING_BULWARK", "OBSTRUCT", "ENDURE"], []),
    "helping-hand": (["HELPING_HAND", "COACHING"], []),
    "spread": (["EARTHQUAKE", "ROCK_SLIDE", "HEAT_WAVE", "BLIZZARD", "MUDDY_WATER", "DAZZLING_GLEAM",
                "HYPER_VOICE", "SURF", "DISCHARGE", "LAVA_PLUME", "ERUPTION", "WATER_SPOUT", "AIR_CUTTER",
                "SLUDGE_WAVE", "SNARL", "BREAKING_SWIPE", "MAKE_IT_RAIN", "PETAL_BLIZZARD", "RAZOR_LEAF"], []),
    "sleep": (["SPORE", "SLEEP_POWDER", "HYPNOSIS", "YAWN", "LOVELY_KISS", "SING"], []),
    "burn-para": (["WILL_O_WISP", "THUNDER_WAVE", "NUZZLE", "GLARE", "STUN_SPORE"], []),
    "taunt-encore": (["TAUNT", "ENCORE", "DISABLE"], ["PRANKSTER"]),
    "screens": (["REFLECT", "LIGHT_SCREEN", "AURORA_VEIL"], []),
    "pivot": (["U_TURN", "VOLT_SWITCH", "PARTING_SHOT", "FLIP_TURN", "TELEPORT"], ["REGENERATOR"]),
    "priority": (["EXTREME_SPEED", "SUCKER_PUNCH", "MACH_PUNCH", "ICE_SHARD", "BULLET_PUNCH", "AQUA_JET",
                  "SHADOW_SNEAK", "GRASSY_GLIDE", "QUICK_ATTACK", "VACUUM_WAVE", "JET_PUNCH"], []),
    "weather": (["RAIN_DANCE", "SUNNY_DAY", "SANDSTORM", "SNOWSCAPE", "HAIL"],
                ["DRIZZLE", "DROUGHT", "SAND_STREAM", "SNOW_WARNING", "ORICHALCUM_PULSE"]),
    "weather-abuse": ([], ["SWIFT_SWIM", "CHLOROPHYLL", "SAND_RUSH", "SLUSH_RUSH", "SOLAR_POWER", "SAND_FORCE"]),
    "terrain": ([], ["GRASSY_SURGE", "ELECTRIC_SURGE", "PSYCHIC_SURGE", "MISTY_SURGE", "HADRON_ENGINE"]),
    "heal-ally": (["LIFE_DEW", "HEAL_PULSE", "POLLEN_PUFF", "FLORAL_HEALING"], ["HOSPITALITY"]),
    "ally-safe": ([], ["TELEPATHY", "FRIEND_GUARD"]),
}


def die(msg):
    sys.exit(f"dex.py: {msg}")


def norm(s):
    s = s.upper().replace("É", "E").replace("♀", "F").replace("♂", "M")
    return re.sub(r"[^A-Z0-9]", "", s)


def short(s):
    return re.sub(r"^(SPECIES|MOVE|ABILITY|TYPE|ITEM|MAP|EVO|EFFECT|TARGET|DAMAGE_CATEGORY|MOVE_EFFECT)_", "", s)


def nice(s):
    return short(s).replace("_", " ").title()


# ---------------------------------------------------------------- C data parsing

def cpp(*includes, defs=()):
    cc = shutil.which("gcc") or shutil.which("arm-none-eabi-gcc") or die("gcc not found")
    lines = ["#define TRUE 1", "#define FALSE 0"] + [f'#include "{c}"' for c in CONFIGS if (ROOT / "include" / c).exists()]
    lines += list(defs) + [f'#include "{i}"' for i in includes]
    with tempfile.NamedTemporaryFile("w", suffix=".c") as f:
        f.write("\n".join(lines) + "\n")
        f.flush()
        r = subprocess.run([cc, "-E", "-P", "-iquote", str(ROOT / "include"), "-iquote", str(ROOT / "src"), f.name],
                           capture_output=True, text=True)
    if r.returncode:
        die("preprocessing failed:\n" + r.stderr[:1500])
    return r.stdout


def close(t, i):
    """Index of the bracket closing the one at t[i], skipping string literals."""
    depth = 0
    while i < len(t):
        c = t[i]
        if c == '"':
            i += 1
            while t[i] != '"':
                i += 2 if t[i] == "\\" else 1
        elif c in "({[":
            depth += 1
        elif c in ")}]":
            depth -= 1
            if not depth:
                return i
        i += 1
    raise ValueError("unbalanced brackets")


def split(t, sep=","):
    out, start, i = [], 0, 0
    while i < len(t):
        if t[i] in "({[":
            i = close(t, i)
        elif t[i] == '"':
            i += 1
            while t[i] != '"':
                i += 2 if t[i] == "\\" else 1
        elif t[i] == sep:
            out.append(t[start:i].strip())
            start = i + 1
        i += 1
    return [x for x in out + [t[start:].strip()] if x]


def entries(text, prefix):
    for m in re.finditer(r"\[(%s\w+)\]\s*=\s*\{" % prefix, text):
        end = close(text, m.end() - 1)
        fields = {}
        for part in split(text[m.end():end]):
            f = re.match(r"\.(\w+)\s*=\s*(.*)", part, re.S)
            if f:
                fields[f[1]] = f[2].strip()
        yield m[1], fields


def value(expr, default=0):
    """Evaluate constant C expressions such as `(8 >= 5 ? 110 : 120)`."""
    if expr is None:
        return default
    e = expr.strip()
    while e.startswith("(") and close(e, 0) == len(e) - 1:
        e = e[1:-1].strip()
    q = split(e, "?")
    if len(q) > 1:
        rest = e[e.index("?") + 1:]
        yes, no = split(rest, ":")[0], rest[len(split(rest, ":")[0]) + rest.index(split(rest, ":")[0]):].lstrip()[1:]
        return value(yes if value(q[0]) else no)
    try:
        return eval(e.replace("&&", " and ").replace("||", " or "), {"__builtins__": {}, "TRUE": 1, "FALSE": 0})
    except Exception:
        return e


def names(expr, prefix):
    return re.findall(r"\b%s\w+" % prefix, expr or "")


def load():
    files = [p for d in ("src/data/pokemon", "include/config") for p in sorted((ROOT / d).rglob("*.h"))]
    files += [ROOT / "src/data" / f for f in ("moves_info.h", "types_info.h", "wild_encounters.json")]
    files += [ROOT / "include/constants" / f for f in ("species.h", "items.h", "tms_hms.h")]
    files += [ROOT / "src/data/pokemon/teachable_learnsets.h", ROOT / "src/caps.c", ROOT / "src/pokemon.c", Path(__file__)]
    key = hashlib.md5("".join(f"{p}{p.stat().st_mtime_ns}" for p in files if p.exists()).encode()).hexdigest()
    cache = Path(tempfile.gettempdir()) / f"evil_dex_{key}.pkl"
    if cache.exists():
        return pickle.loads(cache.read_bytes())
    db = build()
    cache.write_bytes(pickle.dumps(db))
    return db


def scaled_level(level, _pts=[]):
    """The level at which an upstream evolution or level-up move happens in this ROM: GetScaledLevel in src/caps.c."""
    if not _pts:
        caps = (ROOT / "src/caps.c").read_text()
        on = re.search(r"#define B_LEVEL_SCALING\s+TRUE", (ROOT / "include/config/caps.h").read_text())
        table = re.search(r"sLevelScaling\[\]\[2\] =\s*\{(.*?)\};", caps, re.S)[1] if on else "{1, 1}, {MAX_LEVEL, MAX_LEVEL}"
        _pts += [tuple(100 if x == "MAX_LEVEL" else int(x) for x in p) for p in re.findall(r"\{(\w+), (\w+)\}", table)]
    if level <= 1:
        return level
    for (ol, nl), (oh, nh) in zip(_pts, _pts[1:]):
        if level <= oh:
            return nl + ((level - ol) * (nh - nl) * 2 + (oh - ol)) // (2 * (oh - ol))
    return 100


def build():
    moves = {}
    for k, f in entries(cpp("data/moves_info.h"), "MOVE_"):
        moves[k] = {"type": short(str(value(f.get("type")))), "cat": short(str(value(f.get("category"), "STATUS"))),
                    "power": value(f.get("power")), "acc": value(f.get("accuracy")), "pp": value(f.get("pp")),
                    "prio": value(f.get("priority")), "target": str(value(f.get("target"), "TARGET_SELECTED")),
                    "effect": short(str(value(f.get("effect"), "HIT"))),
                    "extra": ", ".join(nice(x) for x in names(f.get("additionalEffects"), "MOVE_EFFECT_")),
                    "chance": value((re.search(r"\.chance\s*=\s*([^,}]+)", f.get("additionalEffects", "")) or [0, "0"])[1]),
                    "contact": value(f.get("makesContact"))}

    gen = value(re.search(r"^GENSEL (.*)$", cpp(defs=["GENSEL P_LVL_UP_LEARNSETS"]), re.M)[1]) + 1
    text = cpp(f"data/pokemon/level_up_learnsets/gen_{min(gen, 9)}.h", "data/pokemon/egg_moves.h",
               "data/pokemon/species_info.h")
    arrays = {m[1]: m[2] for m in re.finditer(r"\b(s\w+(?:LevelUp|EggMove)Learnset)\[\]\s*=\s*\{(.*?)\};", text, re.S)}
    level = {k: [(scaled_level(int(lv)), mv) for mv, lv in re.findall(r"\.move = (MOVE_\w+), \.level = *(\d+)", v)]
             for k, v in arrays.items()}

    teach = defaultdict(set)
    gen_h = ROOT / "src/data/pokemon/teachable_learnsets.h"
    if gen_h.exists():
        for m in re.finditer(r"\b(s\w+TeachableLearnset)\[\]\s*=\s*\{(.*?)\};", gen_h.read_text(), re.S):
            teach[m[1]] = set(names(m[2], "MOVE_")) - {"MOVE_UNAVAILABLE"}
    else:
        print("note: no build yet, so tutor moves are missing from the learnsets", file=sys.stderr)
    tms = {"MOVE_" + m for m in re.findall(r"\bF\((\w+)\)", (ROOT / "include/constants/tms_hms.h").read_text())}
    learnable = json.loads((ROOT / "src/data/pokemon/all_learnables.json").read_text())

    mons = {}
    for k, f in entries(text, "SPECIES_"):
        if "baseHP" not in f:
            continue
        tk = f.get("teachableLearnset")
        types = list(dict.fromkeys(short(t) for t in names(f.get("types"), "TYPE_")))
        evos = [(short(a), str(scaled_level(int(b))) if a.startswith("EVO_LEVEL") and b.isdigit() else b, c) for a, b, c in
                re.findall(r"\{\s*(EVO_\w+)\s*,\s*([\w]+)\s*,\s*(SPECIES_\w+)", f.get("evolutions", ""))]
        mons[k] = {"stats": [value(f.get(x)) for x in FIELDS], "types": types,
                   "abilities": [short(a) for a in names(f.get("abilities"), "ABILITY_")],
                   "evos": evos, "catch": value(f.get("catchRate")),
                   "level": level.get(f.get("levelUpLearnset"), []),
                   "egg": [m for m in names(arrays.get(f.get("eggMoveLearnset"), ""), "MOVE_") if m != "MOVE_UNAVAILABLE"],
                   "teach": sorted(teach[tk] if tk in teach else tms & set(learnable.get(short(k), []))),
                   "battle_only": any(f.get(x) in ("TRUE", "1") for x in
                                      ("isMegaEvolution", "isGigantamax", "isPrimalReversion", "isUltraBurst", "isTeraForm"))}
    if not moves or not mons:
        die("no data parsed, the source format may have changed")

    sp = (ROOT / "include/constants/species.h").read_text()
    alias = dict(re.findall(r"^\s*(?:#define\s+)?(SPECIES_\w+)\s*=?\s*(SPECIES_\w+)\s*,?\s*$", sp, re.M))
    items = re.findall(r"^\s*(?:#define\s+)?(ITEM_\w+)", (ROOT / "include/constants/items.h").read_text(), re.M)

    chart, order = {}, None
    tt = cpp("data/types_info.h", defs=["#define UQ_4_12(x) (x)"])
    body = tt[tt.index("gTypeEffectivenessTable"):]
    for t, row in re.findall(r"\[TYPE_(\w+)\]\s*=\s*\{([^}]*)\}", body[:body.index("};")]):
        chart[t] = [float(value(c)) for c in split(row)]
    order = list(chart)
    chart = {a: dict(zip(order, row)) for a, row in chart.items()}

    wild = defaultdict(list)
    data = json.loads((ROOT / "src/data/wild_encounters.json").read_text())
    for g in data["wild_encounter_groups"]:
        rates = {x["type"]: x["encounter_rates"] for x in g.get("fields", [])}
        for e in g["encounters"] if g.get("for_maps") else []:
            if re.search(r"_(FireRed|LeafGreen)$", e["base_label"]):
                continue
            for kind, info in e.items():
                if isinstance(info, dict) and "mons" in info:
                    for i, m in enumerate(info["mons"]):
                        r = rates.get(kind, [])
                        rod = "old rod" if i < 2 else "good rod" if i < 5 else "super rod"
                        wild[m["species"]].append((e["map"], rod if kind == "fishing_mons" else kind.replace("_mons", ""), m["min_level"], m["max_level"],
                                                   r[i] if i < len(r) else 0, e["base_label"]))
    # The player move bans are a runtime filter (IsMoveBannedForPlayer), the learnsets above stay upstream.
    ban = re.search(r"bool32 IsMoveBannedForPlayer\(.*?\n}", (ROOT / "src/pokemon.c").read_text(), re.S)
    banned = set(re.findall(r"case (MOVE_\w+):", ban[0])) if ban else set()
    return {"moves": moves, "mons": mons, "alias": alias, "items": items, "chart": chart, "wild": dict(wild),
            "banned": banned}


# ---------------------------------------------------------------- lookups

class Dex:
    def __init__(self):
        self.__dict__.update(load())
        self.ix = {p: {norm(short(k)): k for k in d} for p, d in
                   (("species", {**dict.fromkeys(self.alias), **self.mons}), ("move", self.moves), ("item", dict.fromkeys(self.items)))}
        self.parent = {}
        for k, m in self.mons.items():
            for _, _, to in m["evos"]:
                self.parent.setdefault(self.resolve(to), k)

    def resolve(self, k):
        while k in self.alias and k not in self.mons:
            k = self.alias[k]
        return k

    def find(self, kind, name, strict=True):
        n = norm(re.sub(r"^(SPECIES|MOVE|ITEM)_", "", name.strip().upper()))
        k = self.ix[kind].get(n)
        if k and kind == "species":
            k = self.resolve(k)
            k = k if k in self.mons else None
        if not k and strict:
            near = [short(v) for a, v in self.ix[kind].items() if n[:4] and a.startswith(n[:4])][:8]
            die(f"unknown {kind} '{name}'" + (f", did you mean: {', '.join(near)}" if near else ""))
        return k

    def line(self, k):
        """The species and everything it evolves from."""
        out = [k]
        while out[-1] in self.parent and self.parent[out[-1]] not in out:
            out.append(self.parent[out[-1]])
        return out

    def sources(self, k, mv):
        """How species k can know move mv: level-up (with level), egg, TM/tutor, or via a pre-evolution."""
        out = []
        for s in self.line(k):
            tag = "" if s == k else f" as {nice(s)}"
            out += [f"Lv{l}{tag}" for l, m in self.mons[s]["level"] if l and m == mv]
            out += [f"egg{tag}"] if mv in self.mons[s]["egg"] else []
            out += [f"TM/tutor{tag}"] if mv in self.mons[s]["teach"] else []
            if s == k and (0, mv) in self.mons[s]["level"]:
                out.append("on evolution")
        return out

    def stat(self, k, i, level, iv=31, ev=0, nature="HARDY"):
        base = self.mons[k]["stats"][i]
        v = (2 * base + iv + ev // 4) * level // 100
        if i == 0:
            return 1 if base == 1 else v + level + 10
        up, down = NATURES[nature]
        v += 5
        if up != down:
            v = v * 110 // 100 if NATURE_STATS[up] == i else v * 90 // 100 if NATURE_STATS[down] == i else v
        return v

    def eff(self, atk, types):
        return math.prod(self.chart[atk].get(t, 1) for t in types)


def mv_name(d, k):
    return nice(k) + (" (trainer only)" if k in d.banned else "")


def move_line(d, k):
    m = d.moves[k]
    tgt = " spread" if m["target"] in SPREAD else f" {m['target'][7:].lower()}" if m["target"] != "TARGET_SELECTED" else ""
    extra = f" | {m['extra']}{' ' + str(m['chance']) + '%' if m['chance'] else ''}" if m["extra"] else ""
    return (f"{mv_name(d, k)}: {m['type'].title()} {m['cat'].title()} BP {m['power'] or '-'} Acc {m['acc'] or '-'} PP {m['pp']}"
            f"{' prio %+d' % m['prio'] if m['prio'] else ''}{tgt} [{m['effect']}]{extra}")


def cmd_mon(d, a):
    for name in a.names:
        k = d.find("species", name)
        m = d.mons[k]
        print(f"## {nice(k)}  {'/'.join(t.title() for t in m['types'])}  BST {sum(m['stats'])}")
        print("Base: " + " / ".join(f"{v} {s}" for v, s in zip(m["stats"], STATS)))
        if a.level:
            print(f"Lv{a.level} (31 IV, 0 EV, neutral): " +
                  " / ".join(f"{d.stat(k, i, a.level)} {s}" for i, s in enumerate(STATS)))
        ab = m["abilities"] + ["NONE"] * 3
        print("Abilities: " + ", ".join(dict.fromkeys(nice(x) for x in ab[:2] if x != "NONE")) +
              (f" | hidden: {nice(ab[2])}" if ab[2] != "NONE" else ""))
        weak = {x: d.eff(x, m["types"]) for x in d.chart if x not in ("NONE", "MYSTERY", "STELLAR")}
        for lab, cond in (("Weak", lambda e: e > 1), ("Resist", lambda e: 0 < e < 1), ("Immune", lambda e: e == 0)):
            print(f"{lab}: " + (", ".join(f"{t.title()} x{e:g}" for t, e in weak.items() if cond(e)) or "-"))
        if len(d.line(k)) > 1:
            print("Evolves from: " + nice(d.line(k)[1]))
        for how, arg, to in m["evos"]:
            print(f"Evolves: {nice(d.resolve(to))} ({how} {arg})")
        print("Level-up: " + ", ".join(f"{l} {mv_name(d, x)}" for l, x in m["level"] if not a.level or l <= a.level))
        if not a.brief:
            print("Egg: " + (", ".join(mv_name(d, x) for x in m["egg"]) or "-"))
            print("TM/tutor: " + (", ".join(nice(x) for x in m["teach"] if x not in d.banned) or "-"))
        where = defaultdict(list)
        for s in d.line(k):
            for mp, kind, lo, hi, rate, lab in d.wild.get(s, []):
                where[f"{nice(mp)} {kind} ({nice(s)})"].append((lo, hi, rate))
        print("Wild: " + ("; ".join(f"{w} Lv{min(x[0] for x in v)}-{max(x[1] for x in v)} {sum(x[2] for x in v)}%"
                                    for w, v in where.items()) or "not in wild_encounters.json") + "\n")


def cmd_move(d, a):
    for name in a.names:
        k = d.find("move", name)
        print(move_line(d, k))
        if a.learners:
            rows = [f"{nice(s)} ({', '.join(x for x in d.sources(s, k) if ' as ' not in x)})" for s in d.mons
                    if any(" as " not in x for x in d.sources(s, k)) and not d.mons[s]["battle_only"]]
            print(f"{len(rows)} learners: " + "; ".join(rows))


def obtainable(d, level, maps):
    """Species a player can own by `level`: wild catches plus evolutions reachable by level-up."""
    got = {}
    for s, locs in d.wild.items():
        for mp, kind, lo, hi, rate, lab in locs:
            if lo <= level and (not maps or any(norm(x) == norm(short(mp)) for x in maps)):
                got.setdefault(d.resolve(s), set()).add(nice(mp))
    todo = [s for s in got if s in d.mons]
    while todo:
        s = todo.pop()
        for how, arg, to in d.mons[s]["evos"]:
            to = d.resolve(to)
            if how == "LEVEL" and arg.isdigit() and int(arg) <= level and to not in got and to in d.mons:
                got[to] = got[s]
                todo.append(to)
    return {s: w for s, w in got.items() if s in d.mons}


def knows_by(d, s, mv, level):
    return [x for x in d.sources(s, mv) if not re.match(r"Lv(\d+)", x) or int(re.match(r"Lv(\d+)", x)[1]) <= level]


def cmd_roles(d, a):
    pool = obtainable(d, a.level, a.maps) if (a.wild or a.maps) else \
        {d.find("species", n): () for n in a.names} if a.names else {k: () for k, m in d.mons.items() if not m["battle_only"]}
    for role, (mvs, abis) in ROLES.items():
        if a.role and role not in a.role:
            continue
        rows = []
        for s in pool:
            why = [nice(x) for x in abis if x in d.mons[s]["abilities"]]
            why += [f"{nice(m)} {src[0]}" for m in ("MOVE_" + x for x in mvs) if m in d.moves and (src := knows_by(d, s, m, a.level))]
            if why:
                rows.append(f"{nice(s)} ({', '.join(why[:3])})")
        note = " (trainers only: the player gets no weather moves or Hidden Abilities)" if role == "weather" else ""
        print(f"### {role}{note}: {len(rows)}" + ("\n" + "; ".join(rows[:a.limit]) + (" ..." if len(rows) > a.limit else "") if rows else " -- nobody"))


def cmd_find(d, a):
    mvs = [d.find("move", m) for m in a.move or []]
    pool = obtainable(d, a.level, a.maps) if (a.wild or a.maps) else d.mons
    for k in pool:
        m = d.mons[k]
        if m["battle_only"] and not a.battle_only:
            continue
        if (a.type and not all(t.upper() in m["types"] for t in a.type)
                or a.ability and norm(a.ability) not in map(norm, m["abilities"])
                or not a.min_bst <= sum(m["stats"]) <= a.max_bst
                or not a.min_spe <= m["stats"][5] <= a.max_spe
                or any(not knows_by(d, k, mv, a.level) for mv in mvs)):
            continue
        src = "; ".join(f"{nice(mv)}: {knows_by(d, k, mv, a.level)[0]}" for mv in mvs)
        print(f"{nice(k):24} {'/'.join(m['types']).title():18} BST {sum(m['stats']):3}  "
              f"{'/'.join(map(str, m['stats']))}  {', '.join(nice(x) for x in m['abilities'] if x != 'NONE')}  {src}")


def cmd_route(d, a):
    want = norm(short(a.map.upper()))
    rows = defaultdict(list)
    for s, locs in d.wild.items():
        for mp, kind, lo, hi, rate, lab in locs:
            if norm(short(mp)) == want:
                rows[(lab, kind)].append((rate, s, lo, hi))
    if not rows:
        die(f"no encounters for map '{a.map}'")
    for (lab, kind), v in rows.items():
        total = defaultdict(lambda: [0, 100, 0])
        for rate, s, lo, hi in v:
            t = total[s]
            t[0], t[1], t[2] = t[0] + rate, min(t[1], lo), max(t[2], hi)
        print(f"{lab} {kind}: " + ", ".join(f"{nice(s)} {r}% Lv{lo}-{hi}" for s, (r, lo, hi) in sorted(total.items(), key=lambda x: -x[1][0])))


def poke_round(x):
    return math.ceil(x - 0.5)


def cmd_calc(d, a):
    atk, mv, dfn = d.find("species", a.attacker), d.find("move", a.move), d.find("species", a.defender)
    m, dl = d.moves[mv], a.dlevel or a.level
    bp = a.bp or m["power"]
    if m["cat"] == "STATUS" or (bp or 0) <= 1:
        die(f"{nice(mv)} has no fixed base power, pass --bp")
    phys = m["cat"] == "PHYSICAL"
    stage = lambda s: (2 + max(s, 0)) / (2 - min(s, 0))
    A = int(d.stat(atk, 1 if phys else 3, a.level, a.iv, 0, a.nature.upper()) * stage(a.atk_stage))
    D = int(d.stat(dfn, 2 if phys else 4, dl, a.div, 0, a.dnature.upper()) * stage(a.def_stage))
    hp = d.stat(dfn, 0, dl, a.div)
    at, dt = d.mons[atk]["types"], d.mons[dfn]["types"]
    if a.weather == "sand" and not phys and "ROCK" in dt or a.weather == "snow" and phys and "ICE" in dt:
        D = D * 3 // 2
    spread = m["target"] in SPREAD and not a.single_target
    mtype = (a.move_type or m["type"]).upper()
    stab = 1.5 if mtype in at else 1
    if a.tera:
        stab = 2 if a.tera.upper() == mtype and mtype in at else 1.5 if mtype in at or a.tera.upper() == mtype else 1
    e = d.eff(mtype, [a.dtera.upper()] if a.dtera else dt)
    w = {("sun", "FIRE"): 1.5, ("sun", "WATER"): .5, ("rain", "WATER"): 1.5, ("rain", "FIRE"): .5}.get((a.weather, mtype), 1)
    base = (2 * a.level // 5 + 2) * int(bp * (1.5 if a.helping_hand else 1)) * A // D // 50 + 2
    for f in (.75 if spread else 1, w, 1.5 if a.crit else 1):
        base = poke_round(base * f)
    rolls = []
    for r in range(85, 101):
        x = int(poke_round(base * r // 100 * stab) * e)
        x = x // 2 if a.burn and phys else x
        rolls.append(max(1, poke_round(x * a.mod)) if e else 0)
    lo, hi = rolls[0], rolls[-1]
    ko = lambda n: sum(r * n >= hp for r in rolls) / 16
    n = next((n for n in range(1, 10) if hi * n >= hp), None)
    print(f"Lv{a.level} {nice(atk)} {nice(mv)} ({mtype.title()} {bp} BP{', spread x0.75' if spread else ''}) vs Lv{dl} {nice(dfn)}")
    ko_text = ""
    if n:
        chance = "guaranteed " if ko(n) == 1 else f"{100 * ko(n):.0f}% roll for "
        ko_text = f" -> {chance}{n if n > 1 else 'O'}HKO"
    print(f"{lo}-{hi} of {hp} HP ({100 * lo / hp:.1f}-{100 * hi / hp:.1f}%), type x{e:g}, STAB x{stab:g}{ko_text}")
    print(f"NOT modelled, apply with --mod if relevant: abilities ({'/'.join(map(nice, set(d.mons[atk]['abilities']) - {'NONE'}))} vs "
          f"{'/'.join(map(nice, set(d.mons[dfn]['abilities']) - {'NONE'}))}), items, screens, terrain.")


# ---------------------------------------------------------------- trainers.party

def parse_party(text):
    text = re.sub(r"/\*.*?\*/", lambda m: "\n" * m[0].count("\n"), text, flags=re.S)
    out = {}
    parts = re.split(r"^===\s*(\w+)\s*===\s*$", text, flags=re.M)
    for tid, body in zip(parts[1::2], parts[2::2]):
        paras = [[l.strip() for l in p.splitlines() if l.strip()] for p in re.split(r"\n[ \t]*\n", body) if p.strip()]
        head = dict(l.split(":", 1) for l in (paras[0] if paras else []) if ":" in l)
        mons = []
        for p in paras[1:]:
            g = re.match(r"^(?:(?P<nick>.+?)\s+\((?P<sp>[^()]{2,})\)|(?P<sp2>.+?))(?:\s+\((?P<g>[MF])\))?(?:\s*@\s*(?P<item>.+))?$", p[0])
            kv = dict((x.strip() for x in l.split(":", 1)) for l in p[1:] if ":" in l and not l.startswith("-"))
            nat = next((l[:-7] for l in p[1:] if l.endswith(" Nature")), kv.get("Nature", "Hardy").replace("NATURE_", ""))
            mons.append({"name": (g["sp"] or g["sp2"]).strip(), "item": (g["item"] or "").strip(), "kv": kv, "nature": nat,
                         "moves": [l[1:].strip() for l in p[1:] if l.startswith("-")]})
        out[tid] = {"head": {k.strip(): v.strip() for k, v in head.items()}, "mons": mons, "raw": body.strip()}
    return out


def is_double(t):
    h = t["head"]
    return h.get("Double Battle", "").lower() == "yes" or h.get("Battle Type", "").lower().startswith("double")


def check(d, tid, t):
    err, warn = [], []
    if not t["mons"]:
        return (["has no Pokémon"], []) if tid != "TRAINER_NONE" else ([], [])
    if not is_double(t):
        err.append("is a single battle (set `Double Battle: Yes`)")
    if len(t["mons"]) < 2:
        err.append("has fewer than 2 Pokémon")
    if len(t["mons"]) > 6 and "Party Size" not in t["head"]:
        err.append("has more than 6 Pokémon but no Party Size (needed for a pool)")
    if "AI" not in t["head"]:
        err.append("has no AI flags")
    teras, megas = [], []
    for n, m in enumerate(t["mons"], 1):
        who = f"#{n} {m['name']}"
        k = d.find("species", m["name"], strict=False)
        if not k:
            err.append(f"{who}: unknown species")
            continue
        lv = m["kv"].get("Level")
        if not lv:
            err.append(f"{who}: no Level, so it defaults to Lv100")
        lv = int(lv or 100)
        ab = m["kv"].get("Ability")
        if ab and norm(ab.replace("ABILITY_", "")) not in map(norm, d.mons[k]["abilities"]):
            err.append(f"{who}: ability {ab} is not one of {', '.join(nice(x) for x in d.mons[k]['abilities'] if x != 'NONE')} (engine assert)")
        if m["item"]:
            it = d.find("item", m["item"], strict=False)
            if not it:
                err.append(f"{who}: unknown item {m['item']}")
            elif re.search(r"ITE(_[XYZ])?$", it) and it not in ("ITEM_EVIOLITE", "ITEM_METEORITE"):
                megas.append(who)
        if not m["moves"]:
            warn.append(f"{who}: no moves listed, the engine picks the last 4 level-up moves")
        if len(m["moves"]) > 4:
            err.append(f"{who}: more than 4 moves")
        for mv in m["moves"]:
            mk = d.find("move", mv, strict=False)
            if not mk:
                err.append(f"{who}: unknown move {mv}")
            elif not knows_by(d, k, mk, lv):
                src = d.sources(k, mk)
                warn.append(f"{who}: {mv} " + (f"only at {src[0]}" if src else "is not learnable in this ROM"))
        if any(int(x) for x in re.findall(r"\d+", m["kv"].get("EVs", ""))):
            err.append(f"{who}: has EVs, but the player cannot gain any")
        if "Tera Type" in m["kv"]:
            teras.append(who)
        if m["kv"].get("Dynamax Level") or m["kv"].get("Gigantamax"):
            err.append(f"{who}: Dynamax is not a mechanic of this ROM")
    if len(teras) > 1:
        warn.append(f"{len(teras)} Pokémon have a Tera Type: in doubles the AI spends Tera on the first one that can, usually a lead")
    if len(megas) > 1:
        warn.append(f"{len(megas)} Mega Stones, only one can Mega Evolve")
    held = [norm(m["item"]) for m in t["mons"] if m["item"]]
    if len(held) != len(set(held)):
        warn.append("duplicate held items (VGC item clause)")
    return err, warn


def changed_ids(now, ref):
    r = subprocess.run(["git", "-C", str(ROOT), "show", f"{ref}:{PARTY.relative_to(ROOT)}"], capture_output=True, text=True)
    if r.returncode:
        die(f"cannot read trainers.party at {ref}: {r.stderr.strip()}")
    old = parse_party(r.stdout)
    return [k for k, v in now.items() if k not in old or old[k]["raw"] != v["raw"]]


def cmd_check(d, a):
    ts = parse_party(PARTY.read_text())
    for x in a.ids:
        x in ts or die(f"unknown trainer {x}")
    ids = a.ids or (changed_ids(ts, a.changed) if a.changed else [k for k in ts if k != "TRAINER_NONE"])
    bad = 0
    for tid in ids:
        err, warn = check(d, tid, ts[tid])
        bad += bool(err)
        if a.summary:
            continue
        for lab, rows in (("ERROR", err), ("WARN", warn)):
            for r in rows:
                print(f"{lab} {tid}: {r}")
    doubles = sum(is_double(ts[i]) for i in ids)
    print(f"{len(ids)} trainers checked, {bad} with errors, {doubles} set to doubles")
    return bool(bad)


def cmd_trainer(d, a):
    ts = parse_party(PARTY.read_text())
    hits = [k for k in ts if norm(a.id) in norm(k) or norm(a.id) == norm(ts[k]["head"].get("Name", "?"))]
    hits or die(f"no trainer matches '{a.id}'")
    for tid in hits[:a.limit]:
        t = ts[tid]
        print(f"## {tid} ({t['head'].get('Name')}) {'DOUBLE' if is_double(t) else 'SINGLE'} AI: {t['head'].get('AI', '-')}")
        for m in t["mons"]:
            k, lv = d.find("species", m["name"], strict=False), int(m["kv"].get("Level", 100))
            if not k:
                print(f"- {m['name']} (unknown species)")
                continue
            ivs = {s: int(v) for v, s in re.findall(r"(\d+) (\w+)", m["kv"].get("IVs", ""))}
            st = [d.stat(k, i, lv, ivs.get(s, 31), 0, m["nature"].upper()) for i, s in enumerate(STATS)]
            print(f"- Lv{lv} {nice(k)} @ {m['item'] or '-'} | {m['kv'].get('Ability', nice(d.mons[k]['abilities'][0]))} | {m['nature']} | "
                  f"{'/'.join(map(str, st))} | {', '.join(m['moves']) or 'default moves'}")
    if len(hits) > a.limit:
        print(f"... {len(hits) - a.limit} more: " + ", ".join(hits[a.limit:a.limit + 20]))


def cmd_learnsets(d, a):
    """Level-up tables must ascend: GiveBoxMonInitialMoveset stops at the first move above the level."""
    bad = [k for k, m in d.mons.items() if (lv := [l for l, _ in m["level"]]) != sorted(lv)]
    for k in bad[:a.limit]:
        lv = d.mons[k]["level"]
        i = next(i for i in range(1, len(lv)) if lv[i][0] < lv[i - 1][0])
        print(f"ERROR {nice(k)}: {nice(lv[i][1])} (Lv{lv[i][0]}) is listed after Lv{lv[i - 1][0]}")
    print(f"{len(bad)} of {len(d.mons)} species have an unsorted level-up learnset")
    return bool(bad)


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    s = p.add_subparsers(dest="cmd", required=True, metavar="command")

    def add(name, fn, text, *args):
        q = s.add_parser(name, help=text, description=text)
        q.set_defaults(fn=fn)
        for flags, kw in args:
            q.add_argument(*flags, **kw)

    A = lambda *f, **k: (f, k)
    lvl = A("--level", type=int, default=100, help="only count level-up moves and evolutions up to this level")
    wild = A("--wild", action="store_true", help="only species obtainable from wild encounters by --level")
    maps = A("--maps", nargs="+", help="only species from these maps, e.g. Route101 Route102")
    add("mon", cmd_mon, "stats, abilities, matchups, learnset, locations", A("names", nargs="+"),
        A("--level", type=int), A("--brief", action="store_true", help="skip egg and TM lists"))
    add("move", cmd_move, "move data, optionally every learner", A("names", nargs="+"), A("--learners", action="store_true"))
    add("find", cmd_find, "filter species", A("--type", nargs="+"), A("--ability"), A("--move", nargs="+"), lvl, wild, maps,
        A("--min-bst", type=int, default=0), A("--max-bst", type=int, default=999),
        A("--min-spe", type=int, default=0), A("--max-spe", type=int, default=999), A("--battle-only", action="store_true"))
    add("roles", cmd_roles, "which species fill which doubles role (egg and TM moves count as available)", A("names", nargs="*"), lvl, wild, maps,
        A("--role", nargs="+", choices=list(ROLES)), A("--limit", type=int, default=40))
    add("route", cmd_route, "wild encounters of a map", A("map"))
    add("calc", cmd_calc, "damage roll with this ROM's numbers (no EVs)", A("attacker"), A("move"), A("defender"),
        A("--level", type=int, required=True), A("--dlevel", type=int), A("--nature", default="Hardy"), A("--dnature", default="Hardy"),
        A("--iv", type=int, default=31), A("--div", type=int, default=31), A("--tera"), A("--dtera"), A("--move-type"), A("--bp", type=int),
        A("--weather", choices=["sun", "rain", "sand", "snow"]), A("--atk-stage", type=int, default=0), A("--def-stage", type=int, default=0),
        A("--single-target", action="store_true", help="spread move with one target left"), A("--crit", action="store_true"),
        A("--burn", action="store_true"), A("--helping-hand", action="store_true"), A("--mod", type=float, default=1.0))
    add("trainer", cmd_trainer, "show a trainer's party with real stats", A("id"), A("--limit", type=int, default=4))
    add("check-trainers", cmd_check, "validate trainers.party against the project rules", A("ids", nargs="*"),
        A("--changed", nargs="?", const="HEAD", metavar="REF", help="only trainers that differ from a git ref"), A("--summary", action="store_true"))
    add("check-learnsets", cmd_learnsets, "find level-up learnsets that are not sorted by level", A("--limit", type=int, default=15))
    a = p.parse_args()
    sys.exit(a.fn(Dex(), a) or 0)


if __name__ == "__main__":
    try:
        main()
    except BrokenPipeError:
        sys.exit(0)
