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

## Physics start
- `DataModel::updatePhysicsInstructions(GameMode)` (STUDIO 0x0075e2d0) sets the spatial filter's mode and duty percent, and says whether to step.
  The filter starts in mode 1 (nothing simulates), and nothing of ours changed it. Written in `DataModel.cpp` with `getGameMode` (0x006f7380).
- `AssemblyHistory` samples the assembly's position every eighth call; it can sleep after 15 quiet samples (0x00a23700, 0x00a22e20).
- Still missing: `PhysicsInstructions::setThrottles`, the client's RakNet address and its region.

## State when pushed (6 PM EST)
- The engine compiles for STUDIO. A trial link of the engine alone (`tools/recon/enginelink.py`, no shell) leaves 70 symbols undefined:
  `undefined.txt` beside this file. `_main`, `sRenderSettings` and `CRenderSettingsItem` come from the shell or its absence. Most of the rest are calls from the
  new rendering, terrain and physics-sender code to functions nobody has written yet. **Studio does not link until they are written or stubbed.**
- No shell build, PLAYER build, linked score or run test. The README and the progress images still show the previous scores.
- `s_runCoreScripts` is on again and untested. If Studio crashes at start, set it to false in `DataModel.cpp`.
- Next: clear `undefined.txt`, run `tools/recon/devstudio.py`, test Run, scripts and dragging, then full links and scores for both targets.
