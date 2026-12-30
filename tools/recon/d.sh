#!/bin/bash
# d.sh [-p] addr... : compact disassembly
cd /workspace/Project-OGRE; toolchain/venv/bin/python /workspace/ogretools/odis.py "$@" -n 900 | grep -vE ' int3|fs:\[0\]|lea esp, \[esp\]' | sed -E "s/(dword|byte) ptr //g; s/^0x//; s/ ; (None|.*f=[^ ]* d=[^ ]*)$//; s/ ; '(.*)'$/ ; \"\1\"/; s/class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char>>/string/g; s/std::basic_string<char, std::char_traits<char>, std::allocator<char> >/string/g; s/public: |__thiscall |class |struct |private: |protected: //g" | cut -c1-200
