"""Pair static initialisers and the exit functions they register (2026-12-29).

    toolchain/venv/bin/python -P tools/ida/pair_init.py STUDIO --build build-studio --json S.json [--check]

The CRT's table of initialisers (.CRT$XCU, between __xc_a and __xc_z) lists them object by object, in definition order, in
both exes, and ours links in the 2013 order (reccmp/link_order_<t>.txt). The known pairs that keep that order are the anchors.
Between two anchors the longest common subsequence pairs the rest: same instructions, no reference (import, string, named
function) that contradicts. A pair of initialisers then pairs the exit functions they push to atexit at the same places,
when those have the same instructions too. An initialiser paired elsewhere with something that is not one is taken back.
Header statics (boost::system::posix_category and the like) have one initialiser per object under one symbol; reccmp hands
those out in address order, which is what the rows rely on.
--check hides a third of the known pairs and reports how many the walk recovers, and how many wrongly.
Output: reccmp/<t>-init.csv (address,type,size,symbol,name).
"""
import argparse
import bisect
import collections
import csv
import json
import os
import random
import re
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import capstone  # noqa: E402
from pair_bodies import EXE, OUR, ROOT, STR, Image  # noqa: E402

TABLE = {"STUDIO": (0xB51C80, 0xBAA0C0), "PLAYER": (0xAA7808, 0xAFC434)}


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
    # the object of each function: symbols of the map, static ones included
    obj = {}
    txt = open(base + ".map", errors="replace").read()
    for m in re.finditer(r"(?m)^\s*0001:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8})\s+(.*)$", txt):
        obj.setdefault(int(m[2], 16), m[3].split()[-1])
    za, zz = [int(re.search(r"___xc_%s\s+([0-9a-f]{8})" % c, txt)[1], 16) for c in "az"]

    def table(im, lo, hi):
        b = bytes(im.at(lo, hi - lo + 4))
        return [v for v in struct.unpack("<%dI" % (len(b) // 4), b[: len(b) // 4 * 4]) if v and im.section(v) == ".text"]

    xo, xr = table(O, *TABLE[a.target]), table(R, za, zz - 4)
    data = [e for e in json.load(open(a.json))["data"] if e.get("recomp")]
    mine = set()
    out = os.path.join(ROOT, "reccmp", f"{t}-init.csv")
    if os.path.exists(out):
        mine = {int(l[:8], 16) for l in open(out) if re.match(r"[0-9a-f]{8},", l)}
    o2r = {int(e["address"], 16): int(e["recomp"], 16) for e in data if int(e["address"], 16) not in mine}
    io, ir = {x: i for i, x in enumerate(xo)}, {x: i for i, x in enumerate(xr)}
    known = {x: y for x, y in o2r.items() if x in io and y in ir}
    held = {}
    if a.check:
        random.seed(1)
        for x in random.sample(sorted(known), len(known) // 3):
            held[x] = o2r.pop(x)
    wrong = [x for x in o2r if x in io and o2r[x] not in ir]
    for x in wrong:
        del o2r[x]
    r2o = {}
    for x, y in o2r.items():
        r2o.setdefault(y, x)
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    cache = {}

    def body(im, x):
        k = (im is O, x)
        if k not in cache:
            code, res = bytes(im.at(x, 700)), []
            far = 0
            for ad, sz, mn, op in md.disasm_lite(code, x):
                vs = [int(h, 16) for h in re.findall(r"0x[0-9a-f]{6,8}", op)]
                v = next((v for v in vs if im.section(v)), None)
                if mn[0] == "j" and v and "[" not in op and x <= v < x + 700:
                    far = max(far, v)
                    res.append((mn, "+%x" % (v - x), None))
                    continue
                res.append((mn, "T" if mn in ("call", "jmp") and "[" not in op and v else re.sub(r"0x[0-9a-f]{6,8}", "X", op), v))
                if mn[:3] == "ret" or mn == "jmp" and ad >= far:
                    if ad >= far:
                        break
            cache[k] = res
        return cache[k]

    def ref(im, v):
        if v in im.imp:
            return "i:" + im.imp[v]
        if im.section(v) == ".text":
            if im is O:
                return "f:%x" % v if v in o2r else None
            return "f:%x" % r2o[v] if v in r2o else None
        m = STR.match(im.at(v, 200))
        return "s:" + m[0].decode("latin1") if m and len(m[0]) > 4 else None

    def agree(x, y):
        p, q = body(O, x), body(R, y)
        if [i[:2] for i in p] != [i[:2] for i in q]:
            return False
        for i, j in zip(p, q):
            if (i[2] is None) != (j[2] is None):
                return False
            if i[2] is not None:
                u, w = ref(O, i[2]), ref(R, j[2])
                if u and w and u != w or bool(u and u[0] == "s") != bool(w and w[0] == "s"):
                    return False
        return True

    new, how = {}, collections.Counter()
    usedr = set(r2o)

    def take(x, y, h):
        if x in o2r or x in new or y in usedr:
            return False
        new[x] = y
        usedr.add(y)
        how[h] += 1
        return True

    # anchors: the longest chain of known pairs increasing on both sides
    walk = sorted((io[x], ir[y]) for x, y in o2r.items() if x in io and y in ir)
    tails, back, at = [], [None] * len(walk), []
    for k, (_, v) in enumerate(walk):
        n = bisect.bisect_left(tails, v)
        tails[n:n + 1] = [v]
        at[n:n + 1] = [k]
        back[k] = at[n - 1] if n else None
    k, chain = at[-1], []
    while k is not None:
        chain.append(walk[k])
        k = back[k]
    chain = [(-1, -1)] + chain[::-1] + [(len(xo), len(xr))]
    for (i0, j0), (i1, j1) in zip(chain, chain[1:]):
        p = [x for x in xo[i0 + 1:i1] if x not in o2r]
        q = [y for y in xr[j0 + 1:j1] if y not in usedr]
        if not p or not q or len(p) * len(q) > 200000:
            continue
        T = [[0] * (len(q) + 1) for _ in range(len(p) + 1)]
        E = [[agree(x, y) for y in q] for x in p]
        for a1 in range(len(p) - 1, -1, -1):
            for b1 in range(len(q) - 1, -1, -1):
                T[a1][b1] = 1 + T[a1 + 1][b1 + 1] if E[a1][b1] else max(T[a1 + 1][b1], T[a1][b1 + 1])
        a1 = b1 = 0
        while a1 < len(p) and b1 < len(q):
            if E[a1][b1]:
                take(p[a1], q[b1], "init")
                a1, b1 = a1 + 1, b1 + 1
            elif T[a1 + 1][b1] >= T[a1][b1 + 1]:
                a1 += 1
            else:
                b1 += 1
    walk = [(xo[i], xr[j]) for i, j in walk]
    for x, y in list(new.items()) + walk:
        p, q = body(O, x), body(R, y)
        if [i[:2] for i in p] != [i[:2] for i in q]:
            continue
        for i, j in zip(p, q):
            if i[0] == "push" and i[2] and j[2] and O.section(i[2]) == ".text" == R.section(j[2]) and agree(i[2], j[2]):
                take(i[2], j[2], "exit")
    if a.check:
        good = sum(new.get(x) == y for x, y in held.items())
        sym = sum(x in new and view.get(new[x], ("", "", ""))[1] == view.get(y, ("", "", ""))[1] for x, y in held.items())
        print("held", len(held), "recovered", sum(x in new for x in held), "right", good, "same symbol", sym)
        return
    rows, no = [], 0
    for x, y in sorted(new.items()):
        _, d, n = view.get(y, ("", "", ""))
        if not d and not n:
            no += 1
            continue
        rows.append((f"{x:08x}", "" if re.search(r"RBX|FLog|FFlag|FInt|FString|Roblox", d + n) else "library", "", d, "" if d else n))
    with open(out, "w", newline="") as f:
        f.write("# Generated by tools/ida/pair_init.py. Do not edit.\n")
        w = csv.writer(f, lineterminator="\n")
        w.writerow(("address", "type", "size", "symbol", "name"))
        w.writerows(rows)
    print(a.target, "table", len(xo), "ours", len(xr), "known", len(known), "rows", len(rows), "unnameable", no, "taken back", len(wrong), dict(how))


if __name__ == "__main__":
    main()
