"""Pair original functions with ours by body and references, where names cannot (2026-12-28).

    toolchain/venv/bin/python -P tools/ida/pair_bodies.py PLAYER --build build --json P.json [--out rows.csv]

Most of what this finds is dynamic initializers (??__E) and atexit destructors (??__F): statics, so neither
the PDB's PUBLICS nor an oracle name can pair them, though our source defines the same globals.

Method. Every unpaired function on both sides is reduced to its bytes with each address operand taken out
(call/jmp rel32, and any imm32/disp32 inside the image). Two functions can pair only when that shape is
identical and every reference agrees: a string by content, an import by name, an RTTI type descriptor or a
vftable by the type name it holds, other .rdata by its bytes, a function or global that is already paired by its
partner. A pair is taken only when it is the single possibility on both
sides, or has more references confirmed than every other; its references then become known, which decides more (an initializer names its atexit destructor and its
global), until nothing new is decided. Runs of twins that no reference tells apart are paired by order only
between two decided neighbours of the same run, and only when both sides hold the same number of them.
Functions under MIN_BYTES without a deciding reference are never paired.

Seeds: the pairs of a reccmp --json run of this link, and reccmp/<t>-libdata.csv. Output rows go to
reccmp/<t>-bodies.csv (address,type,size,symbol,name), read by reccmp like the other data sources.
"""
import argparse
import bisect
import collections
import csv
import json
import os
import re
import struct
import sys

import capstone
import pefile

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
EXE = {"PLAYER": "bin/player_1023/RobloxPlayerBeta.exe", "STUDIO": "bin/studio/RobloxStudioBeta.exe"}
OUR = {"PLAYER": "RobloxPlayerBeta", "STUDIO": "RobloxStudioBeta"}
MIN_BYTES = 12
PER_OBJECT = [  # boost/system/error_code.hpp's three references
    ("??__Eposix_category@system@boost@@YAXXZ", "??__Eerrno_ecat@system@boost@@YAXXZ", "??__Enative_ecat@system@boost@@YAXXZ"),
]
STR = re.compile(rb"[\x09\x0a\x0d\x20-\x7e]{1,400}\x00")


class Image:
    def __init__(self, path):
        pe = pefile.PE(path, fast_load=True)
        self.base = pe.OPTIONAL_HEADER.ImageBase
        self.img = pe.get_memory_mapped_image()
        self.end = self.base + pe.OPTIONAL_HEADER.SizeOfImage
        self.sec = [(s.Name.rstrip(b"\0").decode(), self.base + s.VirtualAddress, self.base + s.VirtualAddress +
                     max(s.Misc_VirtualSize, s.SizeOfRawData), s.SizeOfRawData) for s in pe.sections]
        pe.parse_data_directories([pefile.DIRECTORY_ENTRY["IMAGE_DIRECTORY_ENTRY_IMPORT"]])
        self.imp = {}
        for d in getattr(pe, "DIRECTORY_ENTRY_IMPORT", []):
            for i in d.imports:
                self.imp[i.address] = (i.name or b"#%d" % (i.ordinal or 0)).decode()

    def section(self, a):
        for n, lo, hi, _ in self.sec:
            if lo <= a < hi:
                return n
        return None

    def at(self, a, n):
        return self.img[a - self.base:a - self.base + n]


def typename(im, v):
    """The mangled name when v is an RTTI TypeDescriptor {type_info vftable, 0, ".?A..."}, else None."""
    if im.section(v) != ".data":
        return None
    b = im.at(v, 300)
    if len(b) < 12 or b[4:8] != b"\0\0\0\0" or b[8:11] != b".?A":
        return None
    return re.sub(r"\?A0x[0-9a-f]+@", "?A0x@", bytes(b[8:]).split(b"\0")[0].decode("latin1"))


def functions(im, md, starts):
    """{address: (shape bytes, [(offset, kind, target)])}, address operands taken out."""
    out = {}
    for a, n in starts:
        code = im.at(a, n)
        shape, refs, pos = bytearray(code), [], 0
        for i in md.disasm(code, a):
            pos = i.address - a + i.size
            o = i.address - a
            if i.size == 5 and code[o] in (0xE8, 0xE9) or i.size == 6 and code[o] == 0x0F and code[o + 1] & 0xF0 == 0x80:
                k = o + i.size - 4
                t = i.address + i.size + struct.unpack_from("<i", code, k)[0]
                if a <= t < a + n:
                    continue
                refs.append((k, "rel", t))
                shape[k:k + 4] = b"\0\0\0\0"
                continue
            for k, sz in ((i.disp_offset, i.disp_size), (i.imm_offset, i.imm_size)):
                if k and sz == 4:
                    v = struct.unpack_from("<I", code, o + k)[0]
                    if im.base + 0x1000 <= v < im.end and im.section(v):
                        refs.append((o + k, "abs", v))
                        shape[o + k:o + k + 4] = b"\0\0\0\0"
        if pos >= n - 1:
            out[a] = (bytes(shape), refs)
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("target", choices=sorted(EXE))
    ap.add_argument("--build", default="build")
    ap.add_argument("--json", required=True)
    ap.add_argument("--out")
    ap.add_argument("--exe", help="our exe, when not in --build")
    ap.add_argument("-v", action="store_true")
    a = ap.parse_args()
    t = a.target.lower()
    ours = a.exe or os.path.join(ROOT, a.build, OUR[a.target] + ".exe")
    O, R = Image(os.path.join(ROOT, EXE[a.target])), Image(ours)
    if a.target == "PLAYER":  # .text calls through the linker's IAT, not VMProtect's
        O.imp = {}
        with open(os.path.join(ROOT, "reccmp", "player-imports.csv")) as f:
            for r in csv.reader(l for l in f if l[0] != "#"):
                if r[0] != "address":
                    O.imp[int(r[0], 16)] = r[-1].split("::", 1)[-1]
    view = {}
    with open(ours[:-4] + ".pdbview.tsv") as f:
        for line in f:
            ad, ty, d, n = line.rstrip("\n").split("\t")
            view[int(ad, 16)] = (ty, "" if d == "-" else d, "" if n == "-" else n)
    names = collections.Counter(v[2] for v in view.values() if v[0] == "FUNCTION" and not v[1])
    same_name = collections.defaultdict(list)
    for ad, v in view.items():
        if v[0] == "FUNCTION" and not v[1]:
            same_name[v[2]].append(ad)
    with open(a.json) as f:
        run = [e for e in json.load(f)["data"] if e.get("recomp")]
    o2r = {int(e["address"], 16): int(e["recomp"], 16) for e in run}
    by_sym = {}
    for ad, v in view.items():
        by_sym.setdefault(v[1] or v[2], ad)
    with open(os.path.join(ROOT, "reccmp", f"{t}-libdata.csv")) as f:
        for r in csv.reader(l for l in f if l[0] != "#"):
            if r[0] != "address" and (r[3] or r[4]) and (r[3] or r[4]) in by_sym:
                o2r.setdefault(int(r[0], 16), by_sym[r[3] or r[4]])
    r2o = {}
    for x, y in o2r.items():
        r2o.setdefault(y, x)
    paired_o, paired_r = set(o2r), set(r2o)

    with open(os.path.join(ROOT, "reccmp", f"{t}-function-size.csv")) as f:
        ofn = [(int(r[0], 16), int(r[2])) for r in csv.reader(l for l in f if l[0] != "#") if r[0] != "address"]
    text = next(s for s in R.sec if s[0] == ".text")
    rst = sorted(x for x, v in view.items() if v[0] == "FUNCTION" and text[1] <= x < text[2])
    marks = sorted(x for x in view if text[1] <= x < text[2]) + [text[2]]
    rfn = []
    for x in rst:
        e = marks[bisect.bisect_right(marks, x)]
        while e > x and R.img[e - 1 - R.base] == 0xCC:
            e -= 1
        rfn.append((x, e - x))
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    md.detail = True
    of, rf = functions(O, md, ofn), functions(R, md, rfn)
    ostart, rstart = {x for x, _ in ofn}, set(rst)
    print(f"{a.target}: {len(of)} original, {len(rf)} our functions, {len(o2r)} seeds", file=sys.stderr)

    def cls(im, starts, v):
        """What a reference is, apart from what it is paired with; None = decided only by pairing."""
        if v in im.imp:
            return "i:" + im.imp[v]
        s = im.section(v)
        if s == ".text":
            return "code"
        n = typename(im, v)
        if n:
            return "t:" + n
        if s == ".rdata":
            c = struct.unpack("<I", im.at(v - 4, 4))[0]  # a vftable: its Complete Object Locator
            if im.section(c) == ".rdata":
                sg, off, _, td = struct.unpack("<4I", im.at(c, 16))
                n = typename(im, td) if sg == 0 and off < 0x10000 and im.section(td) == ".data" else None
                if n:
                    return f"v:{n}:{off:x}"
        if s == ".rdata":
            b = im.at(v, 404)
            m = STR.match(b)
            if m and len(m[0]) > 2:
                return "s:" + m[0].decode("latin1")
            q = struct.unpack("<I", b[:4])[0]
            if im.section(q) == ".rdata":  # const char* const sPlayer = "Player"
                m = STR.match(im.at(q, 120))
                if m and len(m[0]) > 3:
                    return "p:" + m[0].decode("latin1")
            return "ptr" if im.base <= q < im.end else "r:%08x" % q
        return "data"

    def sig(im, starts, f):
        return f[0], tuple((k, cls(im, starts, v)) for k, _, v in f[1])

    groups = collections.defaultdict(lambda: (set(), set()))
    for x, f in of.items():
        groups[sig(O, ostart, f)][0].add(x)
    for x, f in rf.items():
        groups[sig(R, rstart, f)][1].add(x)
    groups = {k: g for k, g in groups.items() if g[0] and g[1]}
    # Deeper keys: a function's key plus its callees' keys, repeated. Two functions that agree four calls deep and
    # are the only such pair are the same function even when nothing they name directly is paired yet.
    def deepen(im, fns, keys):
        return {x: hash((keys[x], tuple(keys.get(v, 0) for _, _, v in f[1] if im.section(v) == ".text")))
                for x, f in fns.items()}

    deep = []
    ko, kr = ({x: hash(sig(im, st, f)) for x, f in fns.items()} for im, st, fns in ((O, ostart, of), (R, rstart, rf)))
    info_o = {x: any(c[:2] in ("s:", "t:", "v:", "p:", "i:") for _, c in sig(O, ostart, f)[1]) for x, f in of.items()}
    for _ in range(5):
        ko, kr = deepen(O, of, ko), deepen(R, rf, kr)
        info_o = {x: info_o[x] or any(info_o.get(v) for _, _, v in f[1]) for x, f in of.items()}
        g = collections.defaultdict(lambda: ([], []))
        for x, k in ko.items():
            g[k][0].append(x)
        for y, k in kr.items():
            g[k][1].append(y)
        deep.append(([v for v in g.values() if v[0] and v[1]], dict(info_o)))
    where = {}
    for k, (xs, ys) in groups.items():
        for x in xs:
            where["o", x] = k
        for y in ys:
            where["r", y] = k

    def ok(x, y):
        """Every reference consistent; the number of references that a known pair confirms."""
        n = 0
        for (k, _, v), (_, _, w) in zip(of[x][1], rf[y][1]):
            pv, pw = o2r.get(v), r2o.get(w)
            if pv is None and pw is None:
                continue
            if pv == w or pw == v:
                n += 1
            elif pv is not None and pw is not None:
                return -1
            elif O.section(v) in (".text", ".rdata"):
                return -1  # one side is known to be something else
            else:
                return -1
        return n

    rows, new = {}, {}
    src = collections.Counter()

    def take(x, y, how):
        o2r[x], new[x] = y, y
        r2o.setdefault(y, x)
        src[how] += 1
        if of[x][0] != rf[y][0] or len(of[x][1]) != len(rf[y][1]):
            return  # paired from its callers: the bodies differ, so its references do not line up
        for (_, _, v), (_, _, w) in zip(of[x][1], rf[y][1]):
            if v not in o2r and w not in r2o and O.section(v) == R.section(w):
                if v in ostart and w in rstart:
                    if v in of and w in rf and where.get(("o", v)) == where.get(("r", w)) and where.get(("o", v)):
                        take(v, w, "referenced")
                elif O.section(v) != ".text":
                    o2r[v] = w
                    r2o[w] = v

    # Functions a run paired already: read their references first.
    for e in run:
        x, y = int(e["address"], 16), int(e["recomp"], 16)
        if x in of and y in rf and of[x][0] == rf[y][0] and len(of[x][1]) == len(rf[y][1]) and \
                (e["matching"] >= 1 or e.get("effective")):
            for (_, _, v), (_, _, w) in zip(of[x][1], rf[y][1]):
                if v not in o2r and w not in r2o and O.section(v) == R.section(w):
                    if v in ostart and w in rstart:
                        if where.get(("o", v)) and where.get(("o", v)) == where.get(("r", w)):
                            take(v, w, "referenced by a paired function")
                    elif O.section(v) != ".text":
                        o2r[v] = w
                        r2o[w] = v

    def strong(k):
        return len(k[0]) >= MIN_BYTES and any(c[:2] in ("s:", "t:", "v:", "p:") for _, c in k[1])

    def decide():
        while True:
            before = len(new)
            for k, (xs, ys) in groups.items():
                xs2 = [x for x in xs if x not in o2r]
                ys2 = [y for y in ys if y not in r2o]
                if not xs2 or not ys2 or len(xs2) * len(ys2) > 4_000_000:
                    continue
                first = {}
                for y in sorted(ys2):  # copies of one named static in several of our objects are one candidate
                    first.setdefault(view[y][2] if names[view[y][2]] > 1 and not view[y][1] else y, y)
                ys2 = sorted(first.values())
                if len(xs2) == len(ys2) == 1:
                    n = ok(xs2[0], ys2[0])
                    if n > 0 or n == 0 and strong(k):
                        take(xs2[0], ys2[0], "single")
                    continue
                if len(xs2) * len(ys2) > 40000:
                    # index by a confirmed reference instead of trying every pair
                    idx = collections.defaultdict(list)
                    for y in ys2:
                        for p, (_, _, w) in enumerate(rf[y][1]):
                            if w in r2o:
                                idx[p, r2o[w]].append(y)
                    cand = {}
                    for x in xs2:
                        # references every member shares (_atexit) tell nothing apart
                        c = {y for p, (_, _, v) in enumerate(of[x][1]) if v in o2r and len(idx.get((p, v), ())) < 100
                             for y in idx.get((p, v), ())}
                        cand[x] = [y for y in c if ok(x, y) > 0]
                else:
                    cand = {x: [y for y in ys2 if ok(x, y) > 0] for x in xs2}
                # The best candidate must have more references confirmed than any other one, from both sides.
                best_y = collections.defaultdict(list)
                for x, c in cand.items():
                    for y in c:
                        best_y[y].append((ok(x, y), x))
                for x, c in cand.items():
                    q = sorted(((ok(x, y), y) for y in c), reverse=True)
                    if not q or len(q) > 1 and q[1][0] == q[0][0]:
                        continue
                    n, y = q[0]
                    b = sorted(best_y[y], reverse=True)
                    if b[0][1] == x and (len(b) == 1 or b[1][0] < b[0][0]) and x not in o2r and y not in r2o:
                        take(x, y, "decided by references")
            for gs, info in reversed(deep):
                for xs, ys in gs:
                    xs = [x for x in xs if x not in o2r]
                    ys = [y for y in ys if y not in r2o]
                if len(ys) > 1 and len({view[y][2] for y in ys}) == 1 and not any(view[y][1] for y in ys):
                    ys = ys[:1]
                    if len(xs) == len(ys) == 1 and info[xs[0]] and len(of[xs[0]][0]) >= MIN_BYTES and ok(xs[0], ys[0]) >= 0 \
                            and where.get(("o", xs[0])) == where.get(("r", ys[0])):
                        take(xs[0], ys[0], "same callees, five deep")
            if len(new) == before:
                break

    def order():
        # Twins between two decided neighbours, same count on both sides, in order.
        ol = [x for x, _ in ofn if x in of]
        rl = [y for y, _ in rfn if y in rf]
        ri = {y: i for i, y in enumerate(rl)}
        anchors = [(i, ri[o2r[x]]) for i, x in enumerate(ol) if o2r.get(x) in ri]
        for (i, j), (i2, j2) in zip(anchors, anchors[1:]):
            if 1 < i2 - i == j2 - j < 40:
                seg = [(ol[i + q], rl[j + q]) for q in range(1, i2 - i)]
                if all(x not in o2r and y not in r2o and where.get(("o", x)) and where.get(("o", x)) == where.get(("r", y))
                       and ok(x, y) >= 0 for x, y in seg):
                    for x, y in seg:
                        if x not in o2r and y not in r2o:
                            take(x, y, "order between neighbours")

    def from_callers():
        """A function both sides call (or point to) from the same place in paired, identically shaped functions,
        when every such place agrees: the same function even if our body still differs."""
        votes, back = collections.defaultdict(collections.Counter), collections.defaultdict(collections.Counter)
        for x, y in list(o2r.items()):
            if x in of and y in rf and of[x][0] == rf[y][0] and len(of[x][1]) == len(rf[y][1]):
                for (_, _, v), (_, _, w) in zip(of[x][1], rf[y][1]):
                    if v in ostart and w in rstart and v not in o2r and w not in r2o:
                        votes[v][w] += 1
                        back[w][v] += 1
        for v, c in votes.items():
            if len(c) == 1 and v in of:
                w = next(iter(c))
                if where.get(("o", v)) and where.get(("o", v)) != where.get(("r", w)):
                    continue  # our build has this very body elsewhere: this call goes to a twin
                if len(back[w]) == 1 and w in rf and v not in o2r and w not in r2o:
                    take(v, w, "called from the same place")

    while True:
        n = len(new)
        decide()
        order()
        from_callers()
        if len(new) == n:
            break

    dup = 0
    for x, y in sorted(new.items()):
        ty, d, n = view[y]
        if not d and names[n] > 1 and len({where.get(("r", q)) for q in same_name[n]}) > 1:
            dup += 1  # our statics of this name are not copies of each other
            continue
        lib = "" if re.search(r"RBX|FLog|FFlag|FInt|FString", d + n) else "library"
        rows[x] = (f"{x:08x}", lib, "", d, "" if d else n)
    # Statics a header gives every object file that includes it: each object has its own copy of the same
    # initializers, one after another. A copy pairs with ours in the same object where a neighbour is decided,
    # the others in link order, and never more of them than our image holds. reccmp pairs equal names in address
    # order, so the rows name them all alike.
    ol = [x for x, _ in ofn if x in of]
    rl = [y for y, _ in rfn if y in rf]
    oi = {x: i for i, x in enumerate(ol)}
    shared = collections.Counter()
    perobj = {}
    for run in PER_OBJECT:
        w = len(run)
        rr = [i for i in range(len(rl) - w + 1) if all(view[rl[i + q]][2] == run[q] and rl[i + q] not in r2o for q in range(w))]
        if not rr:
            continue
        keys = [where.get(("r", rl[rr[0] + q])) for q in range(w)]
        if None in keys:
            continue
        oo, i = [], 0
        while i <= len(ol) - w:
            if all(where.get(("o", ol[i + q])) == keys[q] and ol[i + q] not in o2r and ok(ol[i + q], rl[rr[0] + q]) >= 0
                   for q in range(w)):
                oo.append(i)
                i += w
            else:
                i += 1
        after = {rl[i + w]: i for i in rr if i + w < len(rl)}
        same = [i for i in oo if i + w < len(ol) and o2r.get(ol[i + w]) in after]
        rest = [i for i in oo if i not in set(same)]
        for i in sorted((same + rest)[:len(rr)]):
            for q in range(w):
                x = ol[i + q]
                perobj[x] = run[q]
                shared["initializer"] += 1
                for (_, _, v), (_, _, u) in zip(of[x][1], rf[rl[rr[0] + q]][1]):
                    if O.section(v) == ".data" and v not in o2r and u in view and view[u][2]:
                        perobj[v] = view[u][2]
        print(f"  {run[0]}: {len(rr)} objects of ours, {len(oo)} originals, {len(same)} beside a decided neighbour", file=sys.stderr)

    # Globals the paired functions mention. A name several statics share (describedClassDescriptor) still prints the
    # same on both sides, which is all reccmp compares.
    held, ndata = set(), 0
    for f in os.listdir(os.path.join(ROOT, "reccmp")):
        if f.startswith(t + "-") and not f.endswith(("-bodies.csv", "-function-size.csv")):
            with open(os.path.join(ROOT, "reccmp", f)) as h:
                held.update(l[:8] for l in h if l[0] != "#")
    marked = set()
    mk = re.compile(r"//\s*(?:GLOBAL|VTABLE|STRING|FUNCTION|STUB|TEMPLATE|SYNTHETIC|LIBRARY):\s*" + a.target + r"\s+0x([0-9a-fA-F]+)")
    for d, _, fs in os.walk(os.path.join(ROOT, "Client")):
        for f in fs:
            if f.endswith((".cpp", ".c", ".h", ".hpp", ".inl")):
                with open(os.path.join(d, f), errors="replace") as h:
                    marked.update(int(m, 16) for m in mk.findall(h.read()))
    for v, w in sorted(o2r.items()):
        if O.section(v) in (".data", ".rdata") and w in view and v not in marked and f"{v:08x}" not in held:
            ty, d, n = view[w]
            if ty in ("DATA", "-") and (d or n) and not d.startswith(("??_C@", "__real@", "__imp_", "___rtc_")):
                rows[v] = (f"{v:08x}", "global", "", d, "" if d else n)
                ndata += 1
    for x, n in perobj.items():
        fn = x in of
        rows[x] = (f"{x:08x}", ("library" if "boost" in n or "RakNet" in n else "") if fn else "global", "", "", n)
    rows = {x: q for x, q in rows.items() if x not in marked}
    print(f"  {ndata} globals", file=sys.stderr)
    print(f"  {len(new)} pairs: {dict(src)}; {dup} left out (our static's name is not unique); {len(rows)} rows", file=sys.stderr)
    out = a.out or os.path.join(ROOT, "reccmp", f"{t}-bodies.csv")
    with open(out, "w", newline="") as f:
        f.write("# Generated by tools/ida/pair_bodies.py. Do not edit.\n")
        w = csv.writer(f, lineterminator="\n")
        w.writerow(["address", "type", "size", "symbol", "name"])
        w.writerows(rows[x] for x in sorted(rows))


if __name__ == "__main__":
    main()
