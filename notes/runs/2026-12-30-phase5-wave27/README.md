# Dec 30, evening: the missing functions, terrain collision, GUI drawing

## Found
- **Parts fell through terrain.** 2013's spatial hash calls `ContactManager::checkMegaClusterContact` whenever a part's extents change (0x008d8a4d); ours had
  a comment there. Written with the water, small and big terrain checks. The listener was not connected either, so edits to terrain woke nothing.
- **`Primitive::setGeometryType` did nothing** (0x00895540), so no part became a ball, wedge or terrain for the physics.
- **Contact connectors returned NULL** for ball against wedge, edge against edge and vertex against face, in both the part and the terrain versions.
- **`Humanoid::onServiceProvider` did nothing** (0x008269c0), so humanoids never stepped. WalkSpeed, MaxHealth, Sit, PlatformStand and Strafe set nothing.
- **Game GUIs drew nothing.** `GuiObject::render2dImpl` (0x008e1760), `render2dTextImpl` (0x008e1d40), `TextLabel::render2d` (0x00853a90), mouse
  handling (0x008e20e0).
- A quick way to find these: list the marked functions whose body is `STUB(...)`, by 2013 size. 148 of them at the start of the evening.

## Different from 2013 on purpose
- `MegaClusterInstance`'s cell functions are only the branch 2013 takes when `FFlag::VoxelGridInsideMegaCluster` is on.
- `TextLabel` skips the content filter. `loadCharacter` loads no appearance. `Humanoid::setJump` skips one check on the player.
- `ContactManager::terrainCellChanged` is only the deferred path, the one 2013's default flag takes.

## First run of this build
- Full LTCG link with no failed objects. Before pairing: Implemented 70.00%, accuracy 94.74%, progress 66.32%. That is not comparable with the published
  66.54%, which was taken after `pair_similar.py` and `revote_pairs.py`.
- Studio starts, loads the core scripts without crashing, and opens and draws a place file with a block, a ball and a wedge.
- **Run freezes it.** `RobloxIDEDoc::onIdeRun` -> `saveRunState` takes a `LegacyLock` and waits in `CEvent::Wait` for ever. Seen in the main thread's stack.
- Fixed since, each found in the running program:
  - `saveRunState` takes a **Write** lock in 2013 (0x004ce8f2 pushes 1); with Read it waited on itself. Run no longer freezes; gravity and Reset work.
  - `Contact::putInKernel` was a placeholder in `Contact.h`, so every contact was found and then dropped. 2013 (0x009bf480) jumps to `IPipelined::putInKernel`.
  - `Contact::onPrimitiveContactParametersChanged` (0x009a9790) stores the softer part's `jointK` first; ours stored elasticity, a spring far too weak.
  - `Assembly` +0x6c is `recursivePassId`; its getter and setter did nothing.
  - `ScriptInformationProvider` and `LuaWebService` give `AsyncHttpCache` a function that returns true (0x0078ad10). Ours returned false, which drops the
    request with no answer, so no place script ever started.
- Regenerating the pairing tables with `gen_reccmp_csv.py` lost about 1,200 exact matches. Keep the committed ones and add to them.
  - `Primitive::setSize` (0x00894e30) also sets the mass (`setMassInertia(geometry->getVolume())`) and tells the world. Without it every part had mass 0
    and the first push from a contact made its velocity NaN.
- After these: parts fall, land, tumble and settle; a script in the Workspace runs, waits, and makes a part that collides.
- Still wrong: a block dropped flat starts to tumble, and a ball goes through the floor.

## Night of Dec 31: pairing, and headers that were slightly off

- `tools/ida/pair_graph.py` (new): pairs by vftable slot, caller, references, unique strings, link order, and tables of functions,
  and learns which variables correspond on the way. `--check` hides a third of the known pairs: about 90% come back, about 1.5% wrong.
  Pairing same-byte functions with no evidence at all was tried (+0.8 points) and dropped: which is which would be a guess.
- The solver agrees with the original. The same place run in both exes gives the same first impulses to about six digits, so a block
  dropped flat tumbles in 2013 too.
- Placeholders in headers that broke running: `Body::getPosFast`/`getPv*` (ball contacts used the world origin), `EdgeList::getFirst`,
  `Contact::isInContact`, `Assembly`'s radius and `networkHumanoidState` (0x3d), `Humanoid::getAutoRotate`, `steepSlopeAngle` (0.5).
- `signal<F>::slot`'s mutex is a plain static (`SAFE_STATIC`); only the signal's own is on the heap. 85 signal types.
- `PVInstance` itself inherits `virtual IHasLocation` (vbtable[0] is -0x64); `IHasPrimaryPart` has no base.
- `GeometryPool` hands out `shared_ptr<Token>` over `ValueCount { Value*; int }`.
- `*Value` classes also have the deprecated `changed` event.
- Studio carries the static `d3dx9.lib` of the December 2004 DirectX SDK. No live caller found; `/INCLUDE` names one function.
- Mass was 0 after `Primitive::setSize`; it now sets mass and notifies the world.
- `Primitive::computeFuzzyExtents` (0x00894ae0) takes `geometry->getCenterToCorner(rotation)`. With the unrotated half-size a tilted block only
  touched the floor once its centre was within half its size, so blocks skidded along instead of landing on a corner.
- The DirectShow base classes (`3rdparty/directshow-baseclasses`, MIT) are the 120 functions at STUDIO 0x00510060..0x00513780.
- `d3dx9.lib` must be linked by name with a /LIBPATH: link.exe reads a path that starts with a slash as an option (LNK4044) and drops it. The push of
  36b068a says it was linked; it was not until this one.
- `tools/recon/safestubs.py` was rerun: network functions that are called but not written yet do nothing instead of jumping to address 0.
