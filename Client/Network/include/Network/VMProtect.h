#pragma once

// October 2013 VMProtect SDK imports used by the Network mutation-wrapped bodies.
// The import library is generated from the supplied VMProtectSDK32.dll with tools/dll_implib.py.
extern "C" {
__declspec(dllimport) void __stdcall VMProtectBeginMutation(const char* name);
__declspec(dllimport) void __stdcall VMProtectEnd(void);
}

#pragma comment(lib, "VMProtectSDK32")
