#!/bin/bash
# nin.sh LOG ninja-args... : ninja with a stall watchdog. If link.exe is up and the machine has been idle for 4 min, kill it and retry (3 tries).
L=$1; shift; PFX=/workspace/Project-OGRE/toolchain/wineprefix; : > $L
for t in 1 2 3; do
  ninja "$@" >> $L 2>&1 & p=$!; idle=0
  busy() { awk '/^cpu /{print $2+$3+$4}' /proc/stat; }
  b=$(busy)
  while kill -0 $p 2>/dev/null; do sleep 10; n=$(busy); [ $((n-b)) -lt 60 ] && idle=$((idle+1)) || idle=0; b=$n
    if [ $idle -ge 24 ]; then echo "STALL try $t $(date +%T)" | tee -a $L; pkill -x ninja; WINEPREFIX=$PFX wineserver -k; sleep 3; kill -9 $p 2>/dev/null; break; fi
  done
  wait $p; r=$?; [ $idle -ge 24 ] || exit $r
done; exit 99
