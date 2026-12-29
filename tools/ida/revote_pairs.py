"""Correct pairs that point at the wrong twin (2026-12-29).

    toolchain/venv/bin/python -P tools/ida/revote_pairs.py STUDIO --build build-studio --json S.json

/OPT:ICF and template twins leave several identical functions, and a name can pair an original with the wrong copy; every
caller then differs in that one operand. Here each aligned reference in a pair scoring MIN or more votes for (original
target, our target). An original moves to another function of ours when that has more votes than its present partner and
the original that partner's place is taken from together, and both have the same masked shape (or similarity of at least 0.8 when it
was unpaired). A freed original takes the released function when their shapes agree. Source markers are never overridden.
Rows go to reccmp/<t>-revote.csv, and rows of the other generated CSVs that contradict them are removed.
"""
import argparse
import collections
import csv
import difflib
import glob
import json
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import capstone  # noqa: E402
from pair_bodies import EXE, OUR, ROOT, Image  # noqa: E402

MIN = 0.75


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("target", choices=sorted(EXE))
    ap.add_argument("--build", default="build")
    ap.add_argument("--json", required=True)
    a = ap.parse_args()
    t = a.target.lower()
    base = os.path.join(ROOT, a.build, OUR[a.target])
    O, R = Image(os.path.join(ROOT, EXE[a.target])), Image(base + ".exe")
    view = {}
    for line in open(base + ".pdbview.tsv"):
        ad, ty, d, n = line.rstrip("\n").split("\t")
        view[int(ad, 16)] = (ty, "" if d == "-" else d, "" if n == "-" else n)
    names = collections.Counter(v[2] for v in view.values() if v[0] == "FUNCTION" and not v[1])
    run = [e for e in json.load(open(a.json))["data"] if e.get("recomp")]
    o2r = {int(e["address"], 16): int(e["recomp"], 16) for e in run}
    r2o = {y: x for x, y in o2r.items()}
    osz = {int(r[0], 16): int(r[2]) for r in csv.reader(l for l in open(os.path.join(ROOT, "reccmp", f"{t}-function-size.csv")) if l[0] != "#") if r[0] != "address"}
    fs = sorted(x for x, v in view.items() if v[0] == "FUNCTION" and R.section(x) == ".text")
    rsz = {x: min(e - x, 12000) for x, e in zip(fs, fs[1:] + [fs[-1] + 64])}
    marked = set()
    for f in glob.glob(os.path.join(ROOT, "Client/**/*.[ch]*"), recursive=True):
        marked |= {int(m, 16) for m in re.findall(r"// (?:FUNCTION|STUB|SYNTHETIC|TEMPLATE|LIBRARY): %s (0x[0-9a-f]+)" % a.target, open(f, encoding="latin1").read())}
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    cache = {}

    def body(im, x):
        k = (im is O, x)
        if k not in cache:
            code = bytes(im.at(x, min(osz[x], 12000) if im is O else rsz[x])).rstrip(b"\xcc")
            out = []
            for _, _, mn, op in md.disasm_lite(code, x):
                v = next((v for v in (int(h, 16) for h in re.findall(r"0x[0-9a-f]{6,8}", op)) if im.section(v)), None)
                mask = "T" if mn[0] == "j" and v and x <= v < x + len(code) else re.sub(r"0x[0-9a-f]{6,8}", "X", op)
                out.append((mn + " " + mask, v if im.section(v or 0) == ".text" and not (v and x < v < x + len(code)) else None))
            while out and out[-1][0].startswith(("int3", "nop")):
                out.pop()
            cache[k] = out
        return cache[k]

    votes = collections.defaultdict(collections.Counter)
    for e in run:
        x, y = int(e["address"], 16), int(e["recomp"], 16)
        if e["matching"] < MIN or x not in osz or y not in rsz:
            continue
        p, q = body(O, x), body(R, y)
        if [z[0] for z in p] == [z[0] for z in q]:
            al = zip(p, q)
        else:
            al = [(p[i + k], q[j + k]) for i, j, n in difflib.SequenceMatcher(None, [z[0] for z in p], [z[0] for z in q], autojunk=False).get_matching_blocks()
                  for k in range(n)]
        for (_, v), (_, w) in al:
            if v in osz and w in rsz:
                votes[v][w] += 1

    def shape(im, x):
        return [z[0] for z in body(im, x)]

    def nameable(y):
        _, d, n = view[y]
        return bool(d) or bool(n) and names[n] == 1

    moves, freed = {}, set()
    for v, c in sorted(votes.items(), key=lambda z: -max(z[1].values())):
        if v in marked or v in moves:
            continue
        cur = o2r.get(v)
        for w, n in c.most_common(3):
            if w == cur:
                break
            s = r2o.get(w)
            if s in marked or not nameable(w) or s in moves:
                continue
            if n <= c.get(cur, 0) + (votes[s].get(w, 0) if s else 0):
                continue
            p, q = shape(O, v), shape(R, w)
            if p != q and (cur is not None or difflib.SequenceMatcher(None, p, q, autojunk=False).ratio() < 0.8):
                continue
            moves[v] = w
            o2r[v], r2o[w] = w, v
            if s is not None:
                o2r.pop(s, None)
                freed.add(s)
            if cur is not None and r2o.get(cur) == v:
                r2o.pop(cur)
                if s is not None and nameable(cur) and shape(O, s) == shape(R, cur):
                    moves[s] = cur
                    o2r[s], r2o[cur] = cur, s
                    freed.discard(s)
            break
    out = os.path.join(ROOT, "reccmp", f"{t}-revote.csv")
    old = {}
    if os.path.exists(out):
        old = {int(r[0], 16): r for r in csv.reader(l for l in open(out) if l[0] != "#") if r[0] != "address"}
    new = {}
    for v, w in moves.items():
        _, d, n = view[w]
        new[v] = [f"{v:08x}", "" if re.search(r"RBX|FLog|FFlag|FInt|FString|Roblox", d + n) else "library", "", d, "" if d else n]
    taken = {r[3] or r[4] for r in new.values()}
    gone = 0
    for f in glob.glob(os.path.join(ROOT, "reccmp", f"{t}-*.csv")):
        if f.endswith(("-function-size.csv", "-imports.csv", "-revote.csv")):
            continue
        L = open(f).read().split("\n")
        K = []
        for l in L:
            r = next(csv.reader([l])) if re.match(r"(0x)?[0-9a-f]{6,8},", l) else None
            if r and (int(r[0], 16) in new or len(r) > 3 and (r[3] or r[-1]) in taken or int(r[0], 16) in freed):
                gone += 1
                continue
            K.append(l)
        open(f, "w").write("\n".join(K))
    rows = {**{x: r for x, r in old.items() if (r[3] or r[4]) not in taken and x not in freed}, **new}
    with open(out, "w", newline="") as f:
        f.write("# Generated by tools/ida/revote_pairs.py. Do not edit.\n")
        w = csv.writer(f, lineterminator="\n")
        w.writerow(("address", "type", "size", "symbol", "name"))
        w.writerows(rows[x] for x in sorted(rows))
    print(a.target, "moved", len(moves), "freed", len(freed), "contradicting rows removed", gone)


if __name__ == "__main__":
    main()
