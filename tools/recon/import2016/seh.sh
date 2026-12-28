export WINEPREFIX=/workspace/wp_run WINEARCH=win32 DISPLAY=:7; cd /workspace/studio2013; wineserver -k; sleep 1
WINEDEBUG=${DBG:-+seh,+tid} timeout ${1:-40} wine OGREStudio.exe > /tmp/seh.log 2>&1; echo rc $?
grep -a "c0000005\|dispatch_exception\|eip=\|err:" /tmp/seh.log | head -${2:-20} | cut -c1-200
