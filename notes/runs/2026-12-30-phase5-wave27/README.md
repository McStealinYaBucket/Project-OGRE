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
