#!/bin/bash
# layout.sh CLASS file.cpp : MSVC's own class layout
cd /workspace/Project-OGRE; c=$(grep -E " -c ?$PWD/$2$| $PWD/$2$" /tmp/cmds-STUDIO | tail -1); c=$(echo "$c" | sed -E 's#/Fo[^ ]+#/Fo/tmp/main/lay.obj#; s#/Fd[^ ]+#/Fd/tmp/main/lay.pdb#; s#/showIncludes##'); cd build-studio; eval "$(echo "$c" | sed "s#/nologo#/nologo /d1reportSingleClassLayout$1#")" 2>&1 | grep -v "warning\|\.cpp$"
