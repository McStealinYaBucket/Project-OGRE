"""enginelink.py : links the engine objects build-studio has, without the shell, only to list what they leave undefined."""
import os, re
src = open(os.path.join(os.path.dirname(os.path.abspath(__file__)), "devstudio.py")).read()
exec(compile(src.split("bad, final, n = 0")[0].replace("__file__", repr(os.path.join(os.path.dirname(os.path.abspath(__file__)), "devstudio.py"))), "devstudio", "exec"))
have = [o for o in objs if "studio_client.dir" not in o and (os.path.exists(B + "/" + o) or not o.endswith(".obj"))]
miss = [o for o in objs if "studio_client.dir" not in o and o.endswith(".obj") and not os.path.exists(B + "/" + o)]
print("engine objects", len(have), "missing", miss[:12])
open(D + "/eng.rsp", "w").write(" ".join(have))
o = link[j:]
for a, b in [(r"/out:\S+", f"/out:{D}/Engine.exe"), (r"/implib:\S+", f"/implib:{D}/Engine.lib"), (r"/pdb:\S+", ""), (r"/MAP:\S+", ""),
             (r"/OPT:ICF", "/OPT:NOICF"), (r"/LTCG", ""), (r"/DEBUG", "")]:
    o = re.sub(a, b, o)
r = run(link[:i] + f"@{D}/eng.rsp " + o)
open(D + "/eng.txt", "w").write(r.stdout + r.stderr)
u = sorted(set(re.findall(r'unresolved external symbol (.+?)(?: referenced in|$)', r.stdout, re.M)))
print("link", r.returncode, "undefined", len(u), "duplicate", len(re.findall("LNK2005", r.stdout)))
for x in u: print(" ", x[:190])
