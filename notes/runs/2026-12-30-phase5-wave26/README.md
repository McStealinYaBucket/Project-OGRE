# Dec 30: script loading, dragging, part layout, physics hooks

Worked file by file against the 2013 objects (`ocmp.py`, relocations masked). See the end for what was linked.

## Found
- **The Lua crash.** `lauxlib.c` calls `MD5Hasher::toString()` as 2013 does, returning a `std::string` by value (hidden stack argument). Our class
  returned a reference, so every `luaL_loadprotected` left the stack 4 bytes off. 2013: STUDIO 0x0077b2b0. Fixed in `MD5Hasher.h/.cpp`.
- **`PartInstance` was 8 bytes out** from +0xb0 on: a stray `int` before `raknetTime`. 2013: primitive +0xb8, gfxPart +0xbc, cookie +0xc0,
  interpolatedCFrame +0xc8 (ctor 0x007c1e00).
- **`ModelInstance` ends at 0x128**, `RootInstance::world` is at 0x148, `OnDemandInstance` is 0x14 bytes (0x006f4266): no clone signal, no wait list.
- **`WaitForChild` lives in `ScriptService`** (0x009347d0), which listens to the parent's child-added signal.
- **`BaseScript`**: `threadNode` (0x90) comes before the two signals. `Code` is `{bool loaded; flyweight<ProtectedString>}`.
- **`ScriptStart` is `{script, ScriptStartOptions}`**, options default to identity 2. Stats are keyed by `requestHash()`, not by the full name.
- **Dragging**: 2013's `AdvLuaDragTool::onMouseIdle` drags too, `onMouseMove` has no 8-pixel gate, `toGrid` has one static grid per mode.
  `AdvRunDragger` had later-engine parts (one temporary part for several, smooth terrain) that 2013 does not have.
- **Flyweight fields** are `FWValue<T>` members with their own `set`.
- **`InterpolatedCFrame`** is read by `calcRenderingCoordinateFrame` (0x007b9420); ours ignored it.
- A layout check finds these faster than any diff: `cl /d1reportSingleClassLayout<Class>` against the constructor's stores.

## Tools (in tools/recon)
- `ocmp.py`: compiles one file and scores its marked functions in seconds. `odis.py`, `vt.py`, `pair.py`, `todo.py`: disassembly with names, vftables,
  the twin address, what is unwritten in a range. `fnrep.py` swaps bodies and keeps line numbers. `layout.sh` prints a class layout.
