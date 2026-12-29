"""Pair originals with functions of ours that names and pair_bodies.py leave unpaired, by similarity (2026-12-29).

    toolchain/venv/bin/python -P tools/ida/pair_similar.py STUDIO --build build-studio --json S.json [--check]

pair_bodies.py needs identical bytes and every reference to agree. This pass also takes, for functions unpaired on both sides:
  shape     the same instruction sequence (addresses masked), found once on each side, LONG instructions or more;
  local     an original lying between originals paired into one of our object files, with an unpaired function of that object,
            when their token similarity is at least SIM and beats every other candidate by GAP from both sides;
  callsite  callees at aligned places of paired functions, when every such place agrees and similarity is at least SIM_CALL.
Tokens are mnemonics plus what operands name: strings, imports, RTTI and the names of paired functions, so a pair rests on
content. A pair only tells reccmp what to compare; reccmp still scores it. --check hides a third of the known pairs and
reports how many of those the rules recover, and how many wrongly.
Rows of an earlier run stay while --json, scored with them, gives them at least WEAK; the others are dropped and not taken again.
Output: reccmp/<t>-similar.csv (address,type,size,symbol,name), with the dropped addresses in comments.
"""
import argparse
import bisect
import collections
import csv
import difflib
import json
import os
import random
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import capstone  # noqa: E402
from pair_bodies import EXE, OUR, ROOT, STR, Image, typename  # noqa: E402

LONG, SIM, GAP, SIM_CALL = 12, 0.70, 0.10, 0.55
WEAK = 0.35  # a pair of an earlier run that reccmp scores below this is taken for a wrong one


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("target", choices=sorted(EXE))
    ap.add_argument("--build", default="build")
    ap.add_argument("--json", required=True)
    ap.add_argument("--check", action="store_true")
    a = ap.parse_args()
    t = a.target.lower()
    base = os.path.join(ROOT, a.build, OUR[a.target])
    O, R = Image(os.path.join(ROOT, EXE[a.target])), Image(base + ".exe")
    if a.target == "PLAYER":
        O.imp = {}
        for r in csv.reader(l for l in open(os.path.join(ROOT, "reccmp", "player-imports.csv")) if l[0] != "#"):
            if r[0] != "address":
                O.imp[int(r[0], 16)] = r[-1].split("::", 1)[-1]
    view = {}
    for line in open(base + ".pdbview.tsv"):
        ad, ty, d, n = line.rstrip("\n").split("\t")
        view[int(ad, 16)] = (ty, "" if d == "-" else d, "" if n == "-" else n)
    names = collections.Counter(v[2] for v in view.values() if v[0] == "FUNCTION" and not v[1])
    obj, starts = {}, set()
    for l in open(base + ".map", errors="replace"):
        m = re.match(r"\s*0001:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8})\s+(.*)$", l.rstrip())
        if m:
            obj.setdefault(int(m[2], 16), m[3].split()[-1])
            starts.add(int(m[2], 16))
    data = [e for e in json.load(open(a.json))["data"] if e.get("recomp")]
    out, keep, weak = os.path.join(ROOT, "reccmp", f"{t}-similar.csv"), {}, set()
    if os.path.exists(out):
        score = {int(e["address"], 16): e["matching"] for e in data}
        for line in open(out):
            m = re.match(r"# weak ([0-9a-f]{8})", line)
            if m:
                weak.add(int(m[1], 16))
            elif re.match(r"[0-9a-f]{8},", line):
                r = next(csv.reader([line]))
                (keep.__setitem__(int(r[0], 16), r) if score.get(int(r[0], 16), 0) >= WEAK else weak.add(int(r[0], 16)))
        data = [e for e in data if int(e["address"], 16) not in weak or int(e["address"], 16) in keep]
    o2r = {int(e["address"], 16): int(e["recomp"], 16) for e in data}
    ofn = [(int(r[0], 16), int(r[2])) for r in csv.reader(l for l in open(os.path.join(ROOT, "reccmp", f"{t}-function-size.csv")) if l[0] != "#") if r[0] != "address"]
    osz = dict(ofn)
    text = next(s for s in R.sec if s[0] == ".text")
    fs = sorted({x for x, v in view.items() if v[0] == "FUNCTION" and text[1] <= x < text[2]} | {x for x in starts if text[1] <= x < text[2]})
    ends = fs[1:] + [text[2]]
    rsz = dict(zip(fs, (e - x for x, e in zip(fs, ends))))
    held = {}
    if a.check:
        random.seed(1)
        fo = [x for x in o2r if x in osz and osz[x] > 24]
        for x in random.sample(fo, len(fo) // 3):
            held[x] = o2r.pop(x)
    r2o = {}
    for x, y in o2r.items():
        r2o.setdefault(y, x)
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    cache = {}

    def ref(im, v):
        if v in im.imp:
            return "i:" + im.imp[v]
        s = im.section(v)
        if s == ".text":
            return "f:%x" % (v if im is O and v in o2r else r2o[v]) if (v in o2r if im is O else v in r2o) else "f"
        if s in (".rdata", ".data"):
            n = typename(im, v)
            if n:
                return "t:" + n
            m = STR.match(im.at(v, 200))
            if m and len(m[0]) > 4:
                return "s:" + m[0].decode("latin1")
        return "d" if s else None

    def body(im, x):
        """[(mnemonic, masked operands, reference or None)], calls: [(index, target)]"""
        k = (im is O, x)
        if k not in cache:
            n = min(osz[x] if im is O else rsz[x], 12000)
            code = bytes(im.at(x, n)).rstrip(b"\xcc")
            out, calls = [], []
            for _, _, mn, op in md.disasm_lite(code, x):
                vs = [int(h, 16) for h in re.findall(r"0x[0-9a-f]{6,8}", op)]
                v = next((v for v in vs if im.section(v)), None)
                if mn == "call" and v and im.section(v) == ".text" and "[" not in op:
                    calls.append((len(out), v))
                mask = "T" if (mn[0] == "j" or mn == "call") and "[" not in op else re.sub(r"0x[0-9a-f]{6,8}", "X", op)
                out.append((mn, mask, v))
            while out and out[-1][0] in ("int3", "nop"):
                out.pop()
            cache[k] = (out, calls)
        return cache[k]

    def shape(im, x):
        return tuple((m, o) for m, o, _ in body(im, x)[0])

    def tokens(im, x):
        out = []
        for m, o, v in body(im, x)[0]:
            if m in ("push", "pop", "mov", "nop") and v is None and "[" not in o:
                continue  # register traffic says little, and /GL shuffles it
            q = ref(im, v) if v is not None and m[0] != "j" else None
            out.append(m + (" " + q if q else ""))
        return out

    def sim(x, y):
        p, q = body(O, x)[0], body(R, y)[0]
        if not p or not q or not 0.5 < len(p) / len(q) < 2:
            return 0
        tx, ty = tokens(O, x), tokens(R, y)
        if len(tx) < 4 or len(ty) < 4:
            return 0
        cx, cy = collections.Counter(tx), collections.Counter(ty)
        if 2 * sum((cx & cy).values()) / (len(tx) + len(ty)) < 0.5:
            return 0
        s = difflib.SequenceMatcher(None, tx, ty, autojunk=False).ratio()
        named = {k for k in tx if re.search(r" (s|i|t|f):", k)}
        other = {k for k in ty if re.search(r" (s|i|t|f):", k)}
        if named or other:  # shared content counts, contradicting content counts against
            s = 0.6 * s + 0.4 * 2 * len(named & other) / (len(named) + len(other))
        else:
            s *= 0.8
        return s

    new, how = {}, {}
    fso = [x for x, _ in ofn if x not in weak or x in o2r]

    def take(x, y, h):
        o2r[x], new[x], how[x] = y, y, h
        r2o[y] = x

    def by_shape():
        H, G = collections.defaultdict(list), collections.defaultdict(list)
        for x in fso:
            if x not in o2r:
                H[shape(O, x)].append(x)
        for y in fs:
            if y not in r2o:
                G[shape(R, y)].append(y)
        for k, xs in H.items():
            if len(k) >= LONG and len(xs) == 1 and len(G.get(k, ())) == 1:
                take(xs[0], G[k][0], "shape")

    def by_place():
        free = collections.defaultdict(list)
        for y in fs:
            if y not in r2o and rsz[y] > 20:
                free[obj.get(y)].append(y)
        near, prev = {}, None
        for x in fso:  # the object file of the nearest paired original on each side
            if x in o2r:
                prev = obj.get(o2r[x])
            else:
                near[x] = [prev]
        prev = None
        for x in reversed(fso):
            if x in o2r:
                prev = obj.get(o2r[x])
            else:
                near[x].append(prev)
        best = {}
        back = collections.defaultdict(list)
        for x, ob in near.items():
            if osz[x] <= 20:
                continue
            c = []
            for o in {q for q in ob if q and ":" not in q and q not in ("module",)}:
                c += [(sim(x, y), y) for y in free.get(o, ()) if 0.4 < osz[x] / rsz[y] < 2.5]
            c = sorted((s, y) for s, y in c if s >= SIM - GAP)[::-1]
            if c:
                best[x] = c
                for s, y in c:
                    back[y].append((s, x))
        for x, c in best.items():
            s, y = c[0]
            b = sorted(back[y])[::-1]
            if s >= SIM and (len(c) == 1 or s - c[1][0] >= GAP) and b[0][1] == x and (len(b) == 1 or s - b[1][0] >= GAP) and x not in o2r and y not in r2o:
                take(x, y, "local")

    def by_calls():
        votes, back = collections.defaultdict(collections.Counter), collections.defaultdict(collections.Counter)
        for x, y in list(o2r.items()):
            if x not in osz or y not in rsz:
                continue
            (p, cp), (q, cq) = body(O, x), body(R, y)
            if not any(v not in o2r for _, v in cp) or not any(w not in r2o for _, w in cq):
                continue
            tx, ty = tokens_at(O, x), tokens_at(R, y)
            mp = {}
            for i, j, n in difflib.SequenceMatcher(None, [z[1] for z in tx], [z[1] for z in ty], autojunk=False).get_matching_blocks():
                for k in range(n):
                    mp[tx[i + k][0]] = ty[j + k][0]
            dq = dict(cq)
            for i, v in cp:
                w = dq.get(mp.get(i))
                if w and v not in o2r and w not in r2o and v in osz and w in rsz:
                    votes[v][w] += 1
                    back[w][v] += 1
        for v, c in votes.items():
            w = next(iter(c))
            if len(c) == 1 and len(back[w]) == 1 and v not in o2r and w not in r2o and sim(v, w) >= SIM_CALL:
                take(v, w, "callsite")

    def tokens_at(im, x):
        return [(i, m + (" " + (ref(im, v) or "") if v is not None and m[0] != "j" else "")) for i, (m, o, v) in enumerate(body(im, x)[0])
                if not (m in ("push", "pop", "mov", "nop") and v is None and "[" not in o)]

    for _ in range(6):
        n = len(new)
        by_shape()
        by_calls()
        by_place()
        print("round:", len(new), dict(collections.Counter(how.values())), file=sys.stderr, flush=True)
        if len(new) - n < 5:
            break
    if a.check:
        R1 = collections.defaultdict(lambda: [0, 0])
        for x, y in new.items():
            if x in held:
                same = y == held[x] or shape(R, y) == shape(R, held[x])
                R1[how[x]][not same] += 1
        print("held out", len(held), {k: {"right": v[0], "wrong": v[1]} for k, v in R1.items()})
        return
    rows, dup = [], 0
    for x, y in sorted(new.items()):
        _, d, n = view.get(y, ("", "", ""))
        if not d and (not n or names[n] > 1):
            dup += 1
            continue
        rows.append((f"{x:08x}", "" if re.search(r"RBX|FLog|FFlag|FInt|FString|Roblox", d + n) else "library", "", d, "" if d else n))
    rows = sorted(rows + [tuple(r) for x, r in keep.items() if x not in new])
    with open(out, "w", newline="") as f:
        f.write("# Generated by tools/ida/pair_similar.py. Do not edit.\n")
        f.writelines(f"# weak {x:08x}\n" for x in sorted(weak - set(keep)))
        w = csv.writer(f, lineterminator="\n")
        w.writerow(("address", "type", "size", "symbol", "name"))
        w.writerows(rows)
    print(a.target, "rows", len(rows), "kept", len(keep), "weak", len(weak), "unnameable", dup, dict(collections.Counter(how.values())))


if __name__ == "__main__":
    main()
