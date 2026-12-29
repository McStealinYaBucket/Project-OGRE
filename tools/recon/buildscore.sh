#!/bin/bash
# buildscore.sh TARGET tag : full build, link, linked reccmp score -> build/scores/TARGET-tag.json
cd /workspace/Project-OGRE; export PATH=$PWD/toolchain/venv/bin:$PATH
T=$1; g=$2; B=build; t=player; X=RobloxPlayerBeta; [ $T = STUDIO ] && { B=build-studio; t=studio; X=RobloxStudioBeta; }
mkdir -p build/scores; L=/workspace/ogretools/$T-$g.log; date
/workspace/ogretools/nin.sh $L -C $B -j4 -k 0 $t; r=$?; echo "$T build exit $r, failed objects: $(grep -c '^FAILED' $L), unresolved: $(grep -c 'LNK2001\|LNK2019' $L)"
grep -E ' : (fatal )?error' $L | sed 's#.*/Client/##' | cut -c1-200 | sort -u | head -20
ls -la $B/$X.exe $B/$X.pdb || exit 1; [ $r = 0 ] || exit $r; date
(cd $B && PYTHONIOENCODING=utf-8 reccmp-reccmp --no-color --target $T --silent --json ../build/scores/$T-$g.json) > /workspace/ogretools/$T-$g.score 2>&1; echo "$T score exit $?"; tail -4 /workspace/ogretools/$T-$g.score; date
