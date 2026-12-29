"""Compare class hierarchies, base offsets and vftable sizes of the original and our exe through RTTI (2026-12-29).

    toolchain/venv/bin/python -P tools/rtti_diff.py STUDIO [--all] [NAME...]

A Class Hierarchy Descriptor lists every base with its offset (mdisp), and each vftable's Complete Object Locator gives
its class and offset, so a wrong base, a missing member before a base and an extra 2016 virtual all show without a pair.
"""
import collections
import os
import re
import struct
import sys

import pefile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CFG = {"STUDIO": ("bin/studio/RobloxStudioBeta.exe", "build-studio/RobloxStudioBeta.exe"),
       "PLAYER": ("bin/player_1023/RobloxPlayerBeta.exe", "build/RobloxPlayerBeta.exe")}


def load(p):
    pe = pefile.PE(os.path.join(ROOT, p), fast_load=True)
    M, B = bytes(pe.get_memory_mapped_image()), pe.OPTIONAL_HEADER.ImageBase
    sec = {s.Name.rstrip(b"\0").decode(): (B + s.VirtualAddress, B + s.VirtualAddress + s.Misc_VirtualSize) for s in pe.sections}
    (ra, rb), (ta, tb) = sec[".rdata"], sec[".text"]
    u = lambda a: struct.unpack_from("<I", M, a - B)[0] if 0 <= a - B < len(M) - 4 else 0
    name = lambda t: M[t - B + 8:M.index(b"\0", t - B + 8)].decode("latin1")
    istd = lambda t: 0 <= t - B < len(M) - 12 and M[t - B + 8:t - B + 11] in (b".?A",)
    H, V = {}, {}
    W = struct.unpack_from("<%dI" % ((rb - ra) // 4), M, ra - B)
    for i, c in enumerate(W):
        if not ra <= c < rb or c & 3 or u(c) != 0 or not istd(u(c + 12)) or not ra <= u(c + 16) < rb:
            continue
        v = ra + 4 * i + 4
        k = 0
        while ta <= u(v + 4 * k) < tb and (k == 0 or not (ra <= u(v + 4 * k - 4) < rb)):
            k += 1
        if not k:
            continue
        n, h = name(u(c + 12)), u(c + 16)
        V.setdefault((n, u(c + 4)), (k, v))
        if n not in H and u(h + 8) < 300:
            H[n] = [(name(u(b)), u(b + 8), u(b + 4)) for b in (u(u(h + 12) + 4 * j) for j in range(u(h + 8))) if istd(u(b))]
    return H, V


def direct(b):
    """The direct bases [(name, offset)] of a base class array (preorder, with the count each one contains)."""
    out, i = [], 1
    while i < len(b):
        out.append((b[i][0], b[i][1]))
        i += 1 + b[i][2]
    return out


def short(n):
    return re.sub(r"\.\?A[VUW]\d?|@@$", "", n).replace("@RBX", "")


def main():
    t = sys.argv[1]
    only = [a for a in sys.argv[2:] if a[0] != "-"]
    (H1, V1), (H2, V2) = load(CFG[t][0]), load(CFG[t][1])
    print(t, "classes", len(H1), "ours", len(H2), "shared", len(H1.keys() & H2.keys()))
    derived = collections.Counter(b[0] for v in H1.values() for b in v[1:])
    rows = []
    for n in H1.keys() & H2.keys():
        if only and not any(o in n for o in only):
            continue
        a, b, d = direct(H1[n]), direct(H2[n]), []
        if [x[0] for x in a] != [x[0] for x in b]:
            d.append("BASES 2013 [" + ", ".join(f"{short(x)}+{o:#x}" for x, o in a) + "] ours [" + ", ".join(f"{short(x)}+{o:#x}" for x, o in b) + "]")
        elif a != b:
            d.append("OFFSETS " + ", ".join(f"{short(x)} {o:#x} ours {q:#x}" for (x, o), (_, q) in zip(a, b) if o != q))
        k1 = {off: k for (c, off), (k, _) in V1.items() if c == n}
        k2 = {off: k for (c, off), (k, _) in V2.items() if c == n}
        s = [f"+{o:#x}: {k} ours {k2[o]} ({V1[n, o][1]:#x})" for o, k in sorted(k1.items()) if o in k2 and k2[o] != k]
        if s and "<" not in n and "?$" not in n:
            d.append("SLOTS " + ", ".join(s))
        if d:
            rows.append((-derived[n], n, d))
    for k, n, d in sorted(rows):
        print(f"[{-k}] {short(n)[:90]}: " + "; ".join(d)[:700])


if __name__ == "__main__":
    main()
