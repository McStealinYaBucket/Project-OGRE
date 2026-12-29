"""devstudio.py : a quick Studio for running only, never for scoring. Shell objects are compiled without /GL into build-dev/
and linked with the build-studio engine objects, without LTCG, folding or a PDB. Objects are rebuilt when their source
or a header they include is newer. Needs build-studio's engine objects; run while no build-studio ninja runs.
"""
import concurrent.futures as cf
import json
import os
import re
import subprocess
import sys

R = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
B, D = R + "/build-studio", R + "/build-dev"
os.makedirs(D, exist_ok=True)
env = dict(os.environ, OGRE_TARGET="STUDIO", OGRE_WINEPREFIX="/workspace/wp_run")
J = int(os.environ.get("J", "4"))


def run(c, cwd=B):
    return subprocess.run(c, shell=True, cwd=cwd, capture_output=True, text=True, env=env, errors="replace")


rules = {l.split(":")[1].split()[0] for l in open(B + "/build.ninja") if l.startswith("build RobloxStudioBeta.exe")}
db = json.loads(run("ninja -t compdb -x " + " ".join(rules)).stdout)
link = [x for x in db if x["output"] == "RobloxStudioBeta.exe"][0]["command"].split(" -- ", 1)[1].rsplit(" && :", 1)[0]
i, j = link.index("/nologo") + 8, link.index("/out:")
objs = link[i:j].split()
cmds = {}
for l in run("ninja -t commands studio").stdout.split("\n"):
    m = re.search(r"/Fo(\S+)", l)
    if m:
        cmds[m[1]] = l


def stale(o, src):
    try:
        t = os.path.getmtime(o)
        return any(os.path.getmtime(f) > t for f in [src] + open(o + ".d").read().split("\n") if f)
    except OSError:
        return True


def build(o, shell):
    c = cmds[o]
    src = re.search(r" -c (\S+)", c)[1]
    out = D + "/" + os.path.basename(o) if shell else B + "/" + o
    if not (stale(out, src) if shell else not os.path.exists(out) or os.path.getmtime(out) < os.path.getmtime(src)):
        return out, None
    if shell:
        c = c.replace(" /GL ", " ").replace(" /O2 ", " /O1 ")
    r = run(re.sub(r"/Fo\S+", "/Fo" + out, c).replace(" /Z7", " ").replace(" -Z7", " "))
    deps = {x.strip() for x in re.findall(r"including file:\s*(.+)", r.stdout)}
    if r.returncode == 0 and shell:
        open(out + ".d", "w").write("\n".join(d for d in deps if d.startswith(R + "/Client")))
    return out, (os.path.basename(src), r.returncode, [l for l in r.stdout.split("\n") if re.search(r" : (fatal )?error", l)][:6])


bad, final, n = 0, {}, 0
with cf.ThreadPoolExecutor(J) as ex:
    fs = {ex.submit(build, o, "studio_client.dir" in o): o for o in objs if o in cmds}
    for f in cf.as_completed(fs):
        out, r = f.result()
        final[fs[f]] = out
        if r:
            n += 1
            if r[1]:
                bad += 1
                if bad < 9: print("FAILED", r[0], *r[2], sep="\n  ")
print("compiled", n, "failed", bad, flush=True)
if bad:
    sys.exit(1)
open(D + "/my.rsp", "w").write(" ".join(final.get(o, o) for o in objs))
o = link[j:]
for a, b in [(r"/out:\S+", f"/out:{D}/Studio.exe"), (r"/implib:\S+", f"/implib:{D}/Studio.lib"), (r"/pdb:\S+", ""), (r"/MAP:\S+", f"/MAP:{D}/Studio.map"),
             (r"/OPT:ICF", "/OPT:NOICF"), (r"/LTCG", ""), (r"/DEBUG", "")]:
    o = re.sub(a, b, o)
r = run(link[:i] + f"@{D}/my.rsp " + o)
open(D + "/link.txt", "w").write(r.stdout + r.stderr)
print("link", r.returncode, "unresolved", len(set(re.findall(r'unresolved external symbol "?[^"]*"? \((\S+)\)', r.stdout))))
sys.exit(r.returncode)
