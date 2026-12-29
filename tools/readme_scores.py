"""Write the exact-match counts into README.md (called by tools/progress.sh).

    python3 tools/readme_scores.py PLAYER.json STUDIO.json      (reccmp-reccmp --json reports)

The sentence between the scores markers is generated: functions reccmp gives 100%, out of every function counted, and
reccmp's own Implemented, Accuracy and Progress from the SVGs beside it.
"""
import json
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def figures(target, path):
    data = [e for e in json.load(open(path))["data"] if e.get("type", 1) == 1]
    exact = sum(bool(e["matching"] >= 1 or e.get("effective")) for e in data if e.get("recomp"))
    svg = re.sub(r"\s+", " ", open(os.path.join(ROOT, "docs", f"{target}PROGRESS.SVG")).read())
    impl, done, total = re.search(r"Implemented:\s*([0-9.]+)% \((\d+)/(\d+)\)", svg).groups()
    acc = re.search(r"Accuracy:\s*([0-9.]+)%", svg)[1]
    prog = re.search(r">([0-9.]+)%<", svg)[1]
    return exact, impl, int(done), int(total), acc, prog


p, s = figures("PLAYER", sys.argv[1]), figures("STUDIO", sys.argv[2])
text = "\n".join([
    "| | Progress | Functions implemented | Accuracy | Exact matches |",
    "|---|---|---|---|---|",
] + [f"| {n} | **{f[5]}%** | {f[2]:,} of {f[3]:,} ({f[1]}%) | {f[4]}% | {f[0]:,} ({100 * f[0] / f[3]:.1f}%) |" for n, f in (("Player", p), ("Studio", s))])
r = os.path.join(ROOT, "README.md")
t = open(r).read()
t, n = re.subn(r"(<!-- scores -->\n).*?(\n<!-- /scores -->)", lambda m: m[1] + text + m[2], t, flags=re.S)
if n != 1:
    sys.exit("README.md has no scores markers")
open(r, "w").write(t)
print(text)
