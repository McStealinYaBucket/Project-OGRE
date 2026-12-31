"""promote.py TARGET SCORE.json : `FUNCTION` on every marker the linked score gives 100%, `STUB` on the rest. Changes comments only."""
import glob, json, re, sys
T, f = sys.argv[1:3]
d = {int(e["address"], 16): e for e in json.load(open(f))["data"]}
ok = lambda e: bool(e and e.get("recomp") and (e["matching"] >= 1 or e.get("effective")))
up = dn = 0
for g in glob.glob("Client/**/*.[ch]*", recursive=True):
    if "_generated" in g or "/g3d/" in g: continue
    t = open(g, encoding="latin1", newline="").read(); o = t
    for k, a in set(re.findall(r"// (FUNCTION|STUB): " + T + r" (0x[0-9a-f]+)", t)):
        w = ok(d.get(int(a, 16)))
        if k == "FUNCTION" and not w: t = t.replace(f"// FUNCTION: {T} {a}", f"// STUB: {T} {a}"); dn += 1
        if k == "STUB" and w: t = t.replace(f"// STUB: {T} {a}", f"// FUNCTION: {T} {a}"); up += 1
    if t != o: open(g, "w", encoding="latin1", newline="").write(t)
print(T, "promoted", up, "demoted", dn)
