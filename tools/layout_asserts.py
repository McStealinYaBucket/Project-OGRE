"""Put every assert on its 2013 line, and give it the 2013 text and path spelling (2026-12-29).

    toolchain/venv/bin/python -P tools/layout_asserts.py --studio S.json --player P.json [--apply] [FILE...]

An assert pushes __LINE__ and a string with its text, file and line, so a file whose lines differ costs every function
with an assert in it. For each pair of a scoring run the assert strings of both sides are aligned in order, which gives
(our file, our line) -> (2013 line, text). A file is then respaced between its asserts: blank lines are added; blank
lines and plain comment lines are removed, and a lone `{` joins the line above when that is not enough. Markers, macros and
code are never touched otherwise. Where the targets disagree, or our order of functions is not the original's, the most
functions win (weighted longest feasible sequence). Client/Rendering is left alone.
"""
import argparse
import collections
import csv
import json
import os
import re
import struct
import sys

import pefile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CFG = {"STUDIO": ("bin/studio/RobloxStudioBeta.exe", "build-studio/RobloxStudioBeta.exe"),
       "PLAYER": ("bin/player_1023/RobloxPlayerBeta.exe", "build/RobloxPlayerBeta.exe")}
A = re.compile(rb"^(.*) file: [^\x00]*?Client\\([^\x00]*?) line: (\d+)$", re.S)
MARK = re.compile(r"//\s*(FUNCTION|STUB|SYNTHETIC|TEMPLATE|LIBRARY|GLOBAL|VTABLE|SIZE|FOLDED|STRING)\b|//-")


def image(p):
    pe = pefile.PE(os.path.join(ROOT, p), fast_load=True)
    return bytes(pe.get_memory_mapped_image()), pe.OPTIONAL_HEADER.ImageBase


def asserts(M, B, a, n, cache):
    """The assert strings a function pushes, in code order (the ReleaseAssert string)."""
    out, code = [], M[a - B:a - B + n]
    k = code.find(b"\x68")
    while 0 <= k <= len(code) - 5:
        v = struct.unpack_from("<I", code, k + 1)[0]
        if v not in cache:
            m = None
            if B + 0x1000 < v < B + len(M):
                e = M.find(b"\0", v - B, v - B + 1500)
                if e > 0:
                    m = A.match(M[v - B:e])
            cache[v] = (m[1].decode("latin1"), m[2].decode("latin1"), int(m[3])) if m else None
        if cache[v]:
            out.append(cache[v])
        k = code.find(b"\x68", k + 1)
    return out


def collect(runs):
    """{our path: {our line: Counter((2013 line, 2013 text or None, 2013 path or None))}}"""
    R = collections.defaultdict(lambda: collections.defaultdict(collections.Counter))
    for t, run in runs.items():
        (O, B), (W, _) = image(CFG[t][0]), image(CFG[t][1])
        osz = {int(r[0], 16): int(r[2]) for r in csv.reader(l for l in open(f"{ROOT}/reccmp/{t.lower()}-function-size.csv") if l[0] != "#") if r[0] != "address"}
        fs = sorted(int(l.split("\t")[0], 16) for l in open(ROOT + "/" + CFG[t][1][:-4] + ".pdbview.tsv") if "\tFUNCTION\t" in l)
        nxt = dict(zip(fs, fs[1:]))
        co, cw = {}, {}
        for e in json.load(open(run))["data"]:
            if not e.get("recomp") or e["matching"] < 0.4:
                continue
            x, y = int(e["address"], 16), int(e["recomp"], 16)
            if x not in osz or y not in nxt:
                continue
            p, q = asserts(O, B, x, osz[x], co), asserts(W, B, y, min(nxt[y] - y, 30000), cw)
            if len(p) != len(q) or not p:
                continue
            if any(i[1].lower() != j[1].lower() for i, j in zip(p, q)):
                continue
            for i, j in zip(p, q):
                R[j[1]][j[2]][i[2], i[0] if i[0] != j[0] else None, i[1] if i[1] != j[1] else None] += e["matching"]
    return R


def host(path):
    cur = os.path.join(ROOT, "Client")
    for c in re.split(r"[\\/]", path):
        hit = [n for n in os.listdir(cur) if n.lower() == c.lower()] if os.path.isdir(cur) else []
        if not hit:
            return None
        cur = os.path.join(cur, c if c in hit else hit[0])
    return cur


def classify(L):
    """Per line: 'x' removable, 'b' a lone brace that can join the line above, '.' fixed; and lines nothing may precede."""
    kind, stuck, inc = [], set(), False
    for i, l in enumerate(L):
        s = l.strip()
        cont = i > 0 and L[i - 1].rstrip().endswith("\\")
        if cont or s.endswith("\\"):
            stuck.add(i)
        if inc:
            inc = "*/" not in s
            kind.append("." if not inc or i < 12 else "x")
            continue
        if s.startswith("/*") and "*/" not in s:
            inc = True
            kind.append(".")
        elif i in stuck:
            kind.append(".")
        elif not s:
            kind.append("x")
        elif re.match(r"/\*.*\*/$", s) or s.startswith("//"):
            kind.append("." if MARK.match(s) else "x")
        elif s == "{" and i and L[i - 1].strip() and "//" not in L[i - 1] and not L[i - 1].lstrip().startswith("#") and "*/" not in L[i - 1]:
            kind.append("b")
        else:
            kind.append(".")
    return kind, stuck


def layout(L, want):
    """want: {our line (1-based): {2013 line: weight}} -> new lines, reached weight, total weight"""
    kind, stuck = classify(L)
    slack = [0]
    for k in kind:
        slack.append(slack[-1] + (k != "."))
    nodes = [(0, 0, 0.0)] + [(a, t, w) for a in sorted(want) for t, w in sorted(want[a].items())]
    best, prev = [0.0] * len(nodes), [-1] * len(nodes)
    for i in range(1, len(nodes)):
        a, t, w = nodes[i]
        best[i] = -1e9
        for j in range(i):
            b, u, _ = nodes[j]
            if b >= a or t <= u or best[j] < 0:
                continue
            fixed = (a - b) - (slack[a - 1] - slack[b])  # lines that must stay, the assert's own among them
            if t - u >= fixed and best[j] + w > best[i]:
                best[i], prev[i] = best[j] + w, j
    i = max(range(len(nodes)), key=lambda q: best[q])
    got, chain = best[i], []
    while i > 0:
        chain.append(nodes[i])
        i = prev[i]
    chain.reverse()
    out, pos = [], 0
    for a, t, _ in chain:
        seg, kd = L[pos:a - 1], kind[pos:a - 1]
        need = t - 1 - len(out) - len(seg)
        if need > 0:
            at = next((q for q in range(len(seg) - 1, -1, -1) if not seg[q].strip() and pos + q not in stuck and kd[q] == "x"), None)
            if at is None:
                at = next((q + 1 for q in range(len(seg) - 1, -1, -1) if seg[q].rstrip() in ("}", "\t}", "};") and pos + q + 1 not in stuck), len(seg))
            seg = seg[:at] + [""] * need + seg[at:]
        elif need < 0:
            drop = set()
            for test in (lambda q: not seg[q].strip(), lambda q: kd[q] == "x"):
                for q in range(len(seg) - 1, -1, -1):
                    if len(drop) < -need and kd[q] == "x" and q not in drop and test(q):
                        drop.add(q)
            for q in range(len(seg) - 1, -1, -1):
                if len(drop) < -need and kd[q] == "b" and q and kd[q - 1] == "." and q - 1 not in drop:
                    seg[q - 1] = seg[q - 1].rstrip() + " {"
                    drop.add(q)
            seg = [l for q, l in enumerate(seg) if q not in drop]
        out += seg + [L[a - 1]]
        pos = a
    return out + L[pos:], got, sum(max(v.values()) for v in want.values())


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--studio")
    ap.add_argument("--player")
    ap.add_argument("--apply", action="store_true")
    ap.add_argument("--text", action="store_true", help="also give asserts their 2013 text")
    ap.add_argument("files", nargs="*")
    a = ap.parse_args()
    R = collect({t: f for t, f in (("STUDIO", a.studio), ("PLAYER", a.player)) if f})
    tot = [0, 0, 0]
    for path, lines in sorted(R.items()):
        f = host(path)
        if not f or "/Rendering/" in f or a.files and not any(f.endswith(x) for x in a.files):
            continue
        raw = open(f, encoding="latin1", newline="").read()
        nl = "\r\n" if "\r\n" in raw else "\n"
        L = raw.split(nl)
        want = {}
        for ln, c in lines.items():
            if ln <= len(L):
                w = collections.Counter()
                for (t, _, _), n in c.items():
                    w[t] += n
                want[ln] = w
        now = sum(w.get(ln, 0) for ln, w in want.items())
        text = 0
        if a.text:
            for ln, c in lines.items():
                (t, x, _), n = c.most_common(1)[0]
                if x and ln <= len(L) and "\\" not in x:
                    m = re.match(r"^(.*?\bRBXASSERT(?:_\w+)?\()(.*)(\);.*)$", L[ln - 1])
                    if m:
                        L[ln - 1] = m[1] + x + m[3]
                        text += 1
        new, got, top = layout(L, want)
        if got <= now + 0.01 and not text:
            continue
        tot[0] += 1
        tot[1] += got - now
        tot[2] += text
        print(f"{os.path.relpath(f, ROOT)}: {now:.0f} -> {got:.0f} of {top:.0f}" + (f", {text} texts" if text else ""))
        if a.apply:
            open(f, "w", encoding="latin1", newline="").write(nl.join(new if got > now + 0.01 else L))
    print("files", tot[0], "assert weight gained %.0f" % tot[1], "texts", tot[2])


if __name__ == "__main__":
    main()
