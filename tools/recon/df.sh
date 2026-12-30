#!/bin/bash
# df.sh FILE ADDR... : only the differing instructions (uses the last compile)
cd /workspace/Project-OGRE; f=$1; shift; for a in "$@"; do echo "== $a"; toolchain/venv/bin/python /workspace/ogretools/ocmp.py -n $OPT -d $a $f | grep -E '^  (2013|ours)|^      ' | awk '/^      /{if(!s)print "    ~";s=1;next}{s=0;print}' | sed 's/dword ptr //g; s/byte ptr //g' | cut -c3-135 | head -${N:-60}; done
