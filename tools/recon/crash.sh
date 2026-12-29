#!/bin/bash
# crash.sh [secs] : run OGREStudio.exe (auto debugger off), show the first real exception with symbols, stack symbols, screenshot
export WINEPREFIX=/workspace/wp_run WINEARCH=win32 DISPLAY=:7; cd /workspace/studio2013; wineserver -k 2>/dev/null
[ -f $WINEPREFIX/.noaedebug ] || { WINEDEBUG=-all wine reg add 'HKLM\Software\Microsoft\Windows NT\CurrentVersion\AeDebug' /v Auto /d 0 /f >/dev/null; WINEDEBUG=-all wine reg add 'HKCU\Software\Wine\WineDbg' /v ShowCrashDialog /t REG_DWORD /d 0 /f >/dev/null; touch $WINEPREFIX/.noaedebug; }
rm -f minidump* ; S=${1:-60}
WINEDEBUG=-all timeout $S wine OGREStudio.exe > /tmp/run.log 2>&1 & p=$!
for i in $(seq $((S-4))); do sleep 1; kill -0 $p 2>/dev/null || break; done
xwd -root -display :7 | convert xwd:- /tmp/st.png; echo "alive after ${i}s: $(kill -0 $p 2>/dev/null && echo yes || echo no)"; xwininfo -root -tree -display :7 | grep -i "studio\|error" ; wait $p; echo "exit $?"
grep -av "^\s*$" /tmp/run.log | grep -a -A60 -iE "unhandled|exception|backtrace|=>|must|QW|Qt" | cut -c1-190 | head -${L:-45}
wineserver -k
