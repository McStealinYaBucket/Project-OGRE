"""Pair originals whose code we already have but whose name is ambiguous, by following references (2026-12-31).

    toolchain/venv/bin/python -P tools/ida/pair_graph.py STUDIO --build build-studio --json S.json [--check]

pair_bodies.py stops where several functions of ours have the same bytes. Here pairs come from evidence around a function:
  slot     the same slot of the vftable of the same class (RTTI name and offset), when both tables have the same length;
  caller   (also a table of functions in paired data) a paired function with the same instructions refers to both at the same place, and every such place agrees;
  refs     same bytes, and what it refers to (strings, imports, vftables, constants, paired functions, paired data) agrees
           with one candidate only, seen from both sides;
  tie      as refs, when several originals and as many or more of ours agree with each other equally: in address order;
  text     different bytes, but the same strings and imports, which no other unpaired function has, and similar code;
  place    same bytes and nothing against it, between the same two paired neighbours: both exes keep one link order.
Data addresses are paired on the way, from the operands of paired functions with the same instructions. Every round adds
evidence for the next. A pair only tells reccmp what to compare; reccmp still scores it. --check hides a third of the known
pairs and reports how many the rules recover, and how many wrongly.
Output: reccmp/<t>-graph.csv (address,type,size,symbol,name), functions first by address, then the data found on the way.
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
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import capstone  # noqa: E402
from pair_bodies import EXE, OUR, ROOT, STR, Image, typename  # noqa: E402

SIM_SLOT, SIM_CALL = 0.40, 0.50


def shapes(im, md, starts):
    """{address: (bytes with addresses taken out, ((offset, target), ...), mnemonics)}"""
    out = {}
    for a, n in starts:
        code = bytes(im.at(a, min(n, 30000))).rstrip(b"\xcc")
        n = len(code)
        if not n:
            continue
        s, refs, mn, off = bytearray(code), [], [], []
        for i in md.disasm(code, a):
            o = i.address - a
            if i.id == 0:
                for k in range(o, min(o + i.size, n - 3), 4):
                    v = struct.unpack_from("<I", code, k)[0]
                    if a <= v < a + n:
                        s[k:k + 4] = struct.pack("<I", v - a)
                continue
            mn.append(i.mnemonic)
            off.append(o)
            if i.size == 5 and code[o] in (0xE8, 0xE9) or i.size == 6 and code[o] == 0x0F and code[o + 1] & 0xF0 == 0x80:
                k = o + i.size - 4
                t = a + o + i.size + struct.unpack_from("<i", code, k)[0]
                if not a <= t < a + n:
                    refs.append((k, t))
                    s[k:k + 4] = b"\0\0\0\0"
                continue
            for k, sz in ((i.disp_offset, i.disp_size), (i.imm_offset, i.imm_size)):
                if k and sz == 4:
                    v = struct.unpack_from("<I", code, o + k)[0]
                    if a <= v < a + n:
                        s[o + k:o + k + 4] = struct.pack("<I", v - a)
                    elif im.section(v):
                        refs.append((o + k, v))
                        s[o + k:o + k + 4] = b"\0\0\0\0"
        out[a] = (bytes(s), tuple(refs), tuple(mn), off)
    return out


def vftables(im):
    """{(class, offset): (address, [slot, ...])} where that is unique"""
    out, twice = {}, set()
    lo, hi = next((s[1], s[2]) for s in im.sec if s[0] == ".rdata")
    b = bytes(im.at(lo, hi - lo))
    w = struct.unpack("<%dI" % (len(b) // 4), b[: len(b) // 4 * 4])
    for i, v in enumerate(w[:-1]):
        if not (lo <= v < hi - 20 and v % 4 == 0) or im.section(w[i + 1]) != ".text":
            continue
        sig, off, _, td, chd = struct.unpack("<5I", bytes(im.at(v, 20)))
        if sig or off > 0x10000 or not lo <= chd < hi:
            continue
        n = typename(im, td)
        if not n:
            continue
        j, slots = i + 1, []
        while j < len(w) and im.section(w[j]) == ".text":
            slots.append(w[j])
            j += 1
        k = (n, off)
        if k in out:
            twice.add(k)
        out[k] = (lo + 4 * i + 4, slots)
    for k in twice:
        del out[k]
    return out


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
    starts = {int(m[1], 16) for m in re.finditer(r"(?m)^\s*0001:[0-9a-f]{8}\s+\S+\s+([0-9a-f]{8})\s", open(base + ".map", errors="replace").read())}
    text = next(s for s in R.sec if s[0] == ".text")
    fs = sorted({x for x, v in view.items() if v[0] == "FUNCTION" and text[1] <= x < text[2]} | {x for x in starts if text[1] <= x < text[2]})
    ofn = sorted((int(r[0], 16), int(r[2])) for r in csv.reader(l for l in open(os.path.join(ROOT, "reccmp", f"{t}-function-size.csv")) if l[0] != "#") if r[0] != "address")
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    md.detail, md.skipdata = True, True
    A = shapes(O, md, ofn)
    B = shapes(R, md, list(zip(fs, (e - x for x, e in zip(fs, fs[1:] + [text[2]])))))
    print("functions", len(A), len(B), file=sys.stderr, flush=True)
    out = os.path.join(ROOT, "reccmp", f"{t}-graph.csv")
    mine = {int(l[:8], 16) for l in open(out) if re.match(r"[0-9a-f]{8},", l)} if os.path.exists(out) else set()
    o2r = {}
    for e in json.load(open(a.json))["data"]:
        x = int(e["address"], 16)
        if e.get("recomp") and x not in mine and x in A:
            o2r[x] = int(e["recomp"], 16)
    held = {}
    if a.check:
        random.seed(1)
        for x in random.sample(sorted(o2r), len(o2r) // 3):
            held[x] = o2r.pop(x)
    r2o = {}
    for x, y in o2r.items():
        r2o.setdefault(y, x)
    VO, VR = vftables(O), vftables(R)
    vo, vr = {v[0]: k for k, v in VO.items()}, {v[0]: k for k, v in VR.items()}
    print("vftables", len(VO), len(VR), "common", len(VO.keys() & VR.keys()), file=sys.stderr, flush=True)
    dO, dR = {}, {}  # data pairs

    cache = {}

    def const(im, v):
        """what an address outside .text is, by content: ('s', text), ('i', import), ('v', class), ('t', type), ('c', bytes), None"""
        k = (im is O, v)
        if k in cache:
            return cache[k]
        q = None
        if v in im.imp:
            q = ("i", im.imp[v])
        elif v in (vo if im is O else vr):
            q = ("v", (vo if im is O else vr)[v])
        else:
            n = typename(im, v)
            if n:
                q = ("t", n)
            elif im.section(v) == ".rdata":
                m = STR.match(im.at(v, 401))
                if m and len(m[0]) > 3:
                    q = ("s", bytes(m[0]))
                else:
                    b = bytes(im.at(v, 4))
                    if len(b) == 4 and not im.section(struct.unpack("<I", b)[0]):
                        q = ("c", b)
        cache[k] = q
        return q

    def agree(x, y):
        """None when a reference contradicts, else the number of references that say yes (same bytes given)"""
        good = 0
        for (_, u), (_, w) in zip(A[x][1], B[y][1]):
            su, sw = O.section(u), R.section(w)
            if (su == ".text") != (sw == ".text"):
                return None
            if su == ".text":
                if u in o2r or w in r2o:
                    if o2r.get(u) == w or r2o.get(w) == u:
                        good += 1
                    elif u == x and w == y:
                        pass
                    elif u in o2r and o2r[u] in B and w in B and B[o2r[u]][0] == B[w][0] and len(B[w][0]) < 40:
                        pass  # twins: says nothing
                    else:
                        return None
                elif u in A and w in B and A[u][0] != B[w][0] and len(A[u][0]) < 24:
                    return None
                continue
            p, q = const(O, u), const(R, w)
            if (p or q) and p != q:
                return None
            if p:
                good += p[0] != "c"
            elif u in dO or w in dR:
                if dO.get(u) != w:
                    return None
                good += 1
        return good

    def sim(x, y):
        p, q = A[x][2], B[y][2]
        if not 0.4 < len(p) / max(1, len(q)) < 2.5:
            return 0
        if len(p) > 3000:
            return 0.5
        return difflib.SequenceMatcher(None, p, q, autojunk=False).ratio()

    new, how = {}, {}

    def take(x, y, h):
        if x in o2r or y in r2o or x not in A or y not in B:
            return False
        o2r[x] = new[x] = y
        r2o[y] = x
        how[x] = h
        return True

    def learn():
        votes, back = collections.defaultdict(collections.Counter), collections.defaultdict(collections.Counter)
        inb, bak = collections.defaultdict(collections.Counter), collections.defaultdict(collections.Counter)
        for x, y in o2r.items():
            if y not in B:
                continue
            for u, w in along(x, y):
                if O.section(u) == ".text":
                    if u in A and w in B:
                        inb[u][w] += 1
                        bak[w][u] += 1
                elif R.section(w) != ".text":
                    votes[u][w] += 1
                    back[w][u] += 1
        dO.clear(), dR.clear()
        for u, c in votes.items():
            w, n = c.most_common(1)[0]
            if n > 0.6 * sum(c.values()) and back[w].most_common(1)[0][0] == u and n > 0.6 * sum(back[w].values()):
                dO[u], dR[w] = w, u
        for u, w in dO.items():  # tables of functions, such as boost::function's {manager, invoker}
            if const(O, u) is None and const(R, w) is None:
                for p, q in zip(struct.unpack("<96I", bytes(O.at(u, 384)).ljust(384, b"\0")), struct.unpack("<96I", bytes(R.at(w, 384)).ljust(384, b"\0"))):
                    if p not in A or q not in B:
                        break
                    inb[p][q] += 1
                    bak[q][p] += 1
        return inb, bak

    lines = {}

    def along(x, y):
        """[(their target, our target)] at the same places of a pair; aligned by instruction when the code differs"""
        if A[x][0] == B[y][0]:
            return [(u, w) for (_, u), (_, w) in zip(A[x][1], B[y][1])]
        if (x, y) in lines:
            return lines[x, y]
        res = []
        if A[x][1] and B[y][1] and len(A[x][2]) < 2500 and len(B[y][2]) < 2500:
            def seq(im, f):
                at = {}
                for k, v in f[1]:
                    at.setdefault(bisect.bisect_right(f[3], k) - 1, v)
                out = []
                for i, m in enumerate(f[2]):
                    q = const(im, at[i]) if i in at and im.section(at[i]) != ".text" else None
                    out.append((m, i in at, q if q and q[0] != "c" else None))
                return out, at
            (p, pa), (q, qa) = seq(O, A[x]), seq(R, B[y])
            for i, j, n in difflib.SequenceMatcher(None, p, q, autojunk=False).get_matching_blocks():
                if n >= 3:
                    res += [(pa[i + k], qa[j + k]) for k in range(n) if i + k in pa and j + k in qa]
        lines[x, y] = res
        return res

    def by_text():
        def sig(im, F, done):
            H = collections.defaultdict(list)
            for x, f in F.items():
                if x not in done:
                    s = [const(im, v) for _, v in f[1] if im.section(v) != ".text"]
                    s = tuple(sorted(str(q) for q in s if q and q[0] in "siv"))
                    if any(q.startswith("('s'") and len(q) > 12 for q in s):
                        H[s].append(x)
            return H
        H, G = sig(O, A, o2r), sig(R, B, r2o)
        for k, xs in H.items():
            ys = G.get(k, ())
            if len(xs) == len(ys) == 1 and sim(xs[0], ys[0]) >= SIM_CALL:
                take(xs[0], ys[0], "text")

    def by_slot():
        for k in VO.keys() & VR.keys():
            p, q = VO[k][1], VR[k][1]
            if len(p) != len(q):
                continue
            for x, y in zip(p, q):
                if x in o2r or y in r2o or x not in A or y not in B:
                    continue
                if A[x][0] == B[y][0]:
                    if agree(x, y) is not None:
                        take(x, y, "slot")
                elif len(A[x][2]) > 3 and sim(x, y) >= SIM_SLOT:
                    take(x, y, "slot~")

    def by_caller(inb, bak):
        for x, c in inb.items():
            if x in o2r:
                continue
            c = {y: n for y, n in c.items() if y not in r2o}
            if len(c) != 1:
                continue
            y = next(iter(c))
            if len([z for z in bak[y] if z not in o2r]) != 1:
                continue
            if A[x][0] == B[y][0]:
                if agree(x, y) is not None:
                    take(x, y, "caller")
            elif len(A[x][2]) > 3 and sim(x, y) >= SIM_CALL:
                take(x, y, "caller~")

    def groups():
        H, G = collections.defaultdict(list), collections.defaultdict(list)
        for x in A:
            if x not in o2r:
                H[A[x][0]].append(x)
        for y in B:
            if y not in r2o:
                G[B[y][0]].append(y)
        return [(k, H[k], G[k]) for k in H if k in G]

    def by_refs(ties=False):
        for k, xs, ys in groups():
            if len(xs) * len(ys) > 300000 or not A[xs[0]][1]:
                continue
            best, back = {}, collections.defaultdict(list)
            for x in xs:
                c = [(g, y) for y in ys for g in [agree(x, y)] if g]
                if c:
                    m = max(c)[0]
                    best[x] = [y for g, y in c if g == m]
                    for g, y in c:
                        back[y].append((g, x))
            for x, c in best.items():
                b = back[c[0]]
                m = max(b)[0]
                same = [z for g, z in b if g == m]
                if len(c) == 1:
                    if same == [x]:
                        take(x, c[0], "refs")
                elif ties and x == same[0] and len(same) <= len(c) and all(best.get(z) == c for z in same):
                    for z, y in zip(sorted(same), sorted(c)):
                        take(z, y, "tie")

    ox, ry = sorted(A), sorted(B)

    def by_place():
        ix, iy = {x: i for i, x in enumerate(ox)}, {y: i for i, y in enumerate(ry)}
        walk = sorted((ix[x], iy[y]) for x, y in o2r.items() if x in ix and y in iy and y in B)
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
        chain = [(-1, -1)] + chain[::-1] + [(len(ox), len(ry))]
        for (i0, j0), (i1, j1) in zip(chain, chain[1:]):
            p = [x for x in ox[i0 + 1:i1] if x not in o2r]
            q = [y for y in ry[j0 + 1:j1] if y not in r2o]
            if not p or not q or len(p) * len(q) > 400000:
                continue
            E = [[A[x][0] == B[y][0] and agree(x, y) is not None for y in q] for x in p]
            T = [[0] * (len(q) + 1) for _ in range(len(p) + 1)]
            for i in range(len(p) - 1, -1, -1):
                for j in range(len(q) - 1, -1, -1):
                    T[i][j] = 1 + T[i + 1][j + 1] if E[i][j] else max(T[i + 1][j], T[i][j + 1])
            i = j = 0
            while i < len(p) and j < len(q):
                if E[i][j]:
                    take(p[i], q[j], "place")
                    i, j = i + 1, j + 1
                elif T[i + 1][j] >= T[i][j + 1]:
                    i += 1
                else:
                    j += 1

    for rnd in range(12):
        n = len(new)
        inb, bak = learn()
        by_slot()
        by_caller(inb, bak)
        by_refs()
        by_text()
        if len(new) - n < 40:
            by_place()
            by_refs(True)
        print("round", rnd, len(new), dict(collections.Counter(how.values())), "data", len(dO), file=sys.stderr, flush=True)
        if len(new) - n < 5:
            break
    # Functions left with the same bytes and no evidence stay unpaired: which one is which would be a guess.
    if a.check:
        tab = collections.defaultdict(lambda: [0, 0, 0])
        for x, y in new.items():
            if x in held:
                z = held[x]
                tab[how[x]][0 if y == z else 1 if z in B and B[y][0] == B[z][0] else 2] += 1
        print("held out", len(held), "right/twin/wrong", dict(tab))
        return
    # reccmp hands out a symbol that several functions carry in address order: keep the rows that then land right
    key = {x: (view.get(y, ("", "", ""))[1] or view.get(y, ("", "", ""))[2]) for x, y in new.items()}
    free = collections.defaultdict(list)
    taken = set(o2r.values()) - set(new.values())
    for y in sorted(B):
        v = view.get(y)
        if v and y not in taken:
            free[v[1] or v[2]].append(y)
    rows, lost = [], collections.Counter()
    byk = collections.defaultdict(list)
    for x in sorted(new):
        byk[key[x]].append(x)
    for k, xs in byk.items():
        if not k:
            lost["no name"] += len(xs)
            continue
        for x, y in zip(xs, free[k]):
            if new[x] != y and B[new[x]][0] != B[y][0]:
                lost["shared name"] += 1
                continue
            _, d, n = view[new[x]]
            rows.append((f"{x:08x}", "" if re.search(r"RBX|FLog|FFlag|FInt|FString|Roblox", d + n) else "library", "", d, "" if d else n))
    # variables, constants and vftables learned on the way, where no other file names the address
    known = set()
    for p in os.listdir(os.path.join(ROOT, "reccmp")):
        if p.startswith(t + "-") and p.endswith(".csv") and p != os.path.basename(out):
            known |= {int(m[1], 16) for m in re.finditer(r"(?m)^(?:0x)?([0-9a-f]{8})[,|]", open(os.path.join(ROOT, "reccmp", p), errors="replace").read())}
    count = collections.Counter(v[1] or v[2] for v in view.values())
    kinds, seen = collections.Counter(), {r[3] or r[4] for r in rows}
    learn()
    for u, w in sorted(dO.items()):
        ty, d, n = view.get(w, ("", "", ""))
        if u in known or u in O.imp or not (d or n) or count[d or n] != 1 or (d or n) in seen or O.section(u) not in (".data", ".rdata"):
            continue
        k = {"FLOAT": "float", "VTABLE": "vtable", "STRING": "", "WIDECHAR": ""}.get(ty, "global")
        if k and not d.startswith("??_C@") and const(O, u) == const(R, w):
            rows.append((f"{u:08x}", k, "", d, "" if d else n))
            kinds[k] += 1
    print("data rows", dict(kinds), file=sys.stderr)
    with open(out, "w", newline="") as f:
        f.write("# Generated by tools/ida/pair_graph.py. Do not edit.\n")
        w = csv.writer(f, lineterminator="\n")
        w.writerow(("address", "type", "size", "symbol", "name"))
        w.writerows(rows)
    print(a.target, "rows", len(rows), "lost", dict(lost), dict(collections.Counter(how.values())))


if __name__ == "__main__":
    main()
