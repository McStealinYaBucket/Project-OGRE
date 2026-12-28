#!/bin/bash
# rundbg.sh [secs] : run our Studio under winedbg on the off-screen display, print the first crash with symbols
export WINEPREFIX=/workspace/wp_run WINEARCH=win32 DISPLAY=:7 WINEDEBUG=-all; cd /workspace/studio2013; wineserver -k 2>/dev/null; sleep 1
printf 'cont\ninfo reg\nx/60x $esp\nbt\nquit\n' > /tmp/dbg.txt
timeout ${1:-60} winedbg --file /tmp/dbg.txt OGREStudio.exe > /tmp/dbg.log 2>&1; grep -v "^fixme\|^$" /tmp/dbg.log | tail -45 | cut -c1-160
