# Wave 25: the 2016 source as a starting point, adapted to 2013

The aim was code the tree did not have at all: the Qt shell (RobloxStudio), most of tool, humanoid, v8world and about a
hundred v8datamodel classes that were one-line shells. The March 2016 source is the starting text. The 2013 bytes decide
what stays, and everything that has not been compared at 100% carries `// STUB:`.

## How a file gets in (tools/recon/import2016)

1. `import16.py`, `adopt.py`, `fill16.py` copy a 2016 file (or only the functions we lack). Functions of ours already at
   100%, their markers, the descriptors read from the exe and the fast variables are kept.
2. `to2013.py` rewrites the idiom: `InputObject` becomes `UIEvent` (Util/UIEvent.h, recovered from the exe), no Bullet,
   no CSG, no smooth terrain, no exploit flags.
3. `deflag.py`: a 2016 fast flag whose name is in neither 2013 exe came later, so 2013 has the branch it leaves off. 272 of
   the 403 flags used are absent; their conditions are folded away.
4. `rmcls.py`: a shell class with neither RTTI nor a QMetaObject in the exe is later than 2013 and is removed (116).
5. `repair.py` compiles with a precompiled header (3 to 5 s a file instead of 15) and turns what 2013's headers cannot
   support into `STUB()`. It never edits a function at 100%.
6. `mocfix.py` makes the shell declare exactly the signals and slots of the exe's 67 QMetaObjects.

## Class layouts

`sz.py` compares sizeof with the exe's `operator new` for 142 creatable classes: 40 were wrong before, 1 now
(TimerService). Read from constructors (`ctor.py`): PartInstance (0x160, colour and transparency in the shared
FWPartInstance), Humanoid (0x2f8), Camera, ChangeHistoryService, InterpolatedCFrame, the seats, every body mover, the
connector base of KernelJoint, and Adorn's 34-slot vtable. Where a size is known and a field is not, the class ends in
`m_unplaced[]`: the size is proven, the contents are not.

## The Studio's resources

`qrc_exe.py` reads the 88 Qt resources out of the original exe into a git-ignored source file, so a local build has its
icons and style sheet. Without the original exe the build still links, without them.

## How much of it is 2016 text

Measured before the push: of about 75,000 added lines in `Client/`, about 65,000 appear word for word (ignoring
whitespace) in the 2016 file of the same name. No whole file is a plain copy.
The repository owner approved committing adapted 2016 code on 2026-12-28; CLAUDE.md now says so.

## The rebuilt Studio, launched under Wine

- First link: crashed before `main`, calling symbols that `/FORCE:UNRESOLVED` had left invalid. `unres2.py` lists
  symbols that no object defines. Most were enum descriptors, registrars and static data; they are now defined in
  `v8tree/EnumDescs.cpp`, `v8tree/Unwritten.cpp` and `AuthoringSettings.cpp`.
- Third link (17:26): no crash. It exits with code 1 while running static initializers, before `main`, with Qt's message
  "QWidget: Must construct a QApplication before a QPaintDevice". It does not show a window yet.
- Cause: `RobloxStudio/FindDialog.cpp` line 760, `QFrame* bottomFrame = new QFrame();` at namespace scope. The importer
  dropped a function's header and `//-` commented out most of its body, so its remaining locals became globals. Restore the
  function from its start, then look for the same damage in the files with the most `//-` lines: PropertyItems (214),
  FindDialog (106), DebuggerWidgets (90), ScriptTextEditor (47), RobloxView (45), RobloxStudioVerbs (40).
- Follow-up (2026-12-28, evening; source edit only, **not compiled or launched yet**): the leftover was the inside of
  `EmbeddedFindReplaceWidget`'s constructor. STUDIO has no RTTI for that class, so the text was removed instead of restored
  (lines 659-805 blanked, so later line numbers hold). A scan for other widget construction at file scope outside
  Rendering and raknet found none. Next suspect: `FindReplaceProvider`'s constructor and `setFindListener` are still
  `STUB()`, so its dialogs stay NULL and `isFindNextEnabled` would dereference them.
- About 1,700 `STUB()` bodies remain in the .cpp files, 290 of them in the shell, so expect more stops after this one.

## Final scores of the wave (third link, two scoring rounds)

| | Before | After |
|---|---|---|
| PLAYER progress / accuracy | 54.40% / 98.1% | 56.56% / 94.20% |
| STUDIO progress / accuracy | 50.16% / 97.7% | 58.26% / 94.96% |
| PLAYER functions at 100% | 20,709 | 21,074 |
| STUDIO functions at 100% | 19,989 | 22,587 |

Accuracy fell because the import adds many partly matching functions. PLAYER lost 2,746 entries that matched before and
gained 3,506; STUDIO lost 2,897 and gained 5,383. PLAYER's first link of the day scored 57.45% in its second round,
against 55.90% for this one at the same point; the difference has not been explained.

## After the FindDialog fix (2026-12-28, 21:00)

- Studio builds and starts, gets past the static initializers, then stopped with 0xc0000409 at the end of `MainLogManager`'s
  constructor. Not an overrun: `G3D::Log::Log` was a generated `ogre_stub_*`, a `void()` body bound to a `__thiscall`
  function with two stack arguments, so it returned without popping them and the /GS check read the wrong slot.
  Any live stub for a member function with stack arguments does this.
- Written from the bytes since: G3D Log and its hook setters (`Base/g3d/Log.cpp`), utf8_encode/decode, getVideoMemory,
  Log::setLogProvider, Limits::Counter::add, CRenderSettings' ctor, the four Vector2int16 descriptor bodies, and a partial
  DataModel::physicsStep.
- `tools/recon/undef.py build-studio` lists what /FORCE:UNRESOLVED hides; the output is `studio-undefined.txt` here. Calls to those
  jump to address 0. `tools/recon/crash.sh` runs our Studio and `sym.py` names an address from the map.

## The main window opens (2026-12-29, 01:09)

- The quick build (`tools/recon/devstudio.py`: shell without /GL, no LTCG, folding or PDB, run only, never scored) reaches
  "RobloxMainWindow::RobloxMainWindow - end" and shows the menus and toolbars. No place is open and the start page is blank.
- What it took after the log fix: Qt's `qtmain.lib` WinMain instead of our placeholder, the 2013 main window constructor without the
  2016 analytics, and the dropped `m_pFillColorToolButton = new ColorPickerToolButton(this)`.
- `tools/recon/safestubs.py` gives 199 unwritten callees a body that does nothing but pop its arguments. They are not decompiled code.
- A function written by hand keeps scoring against its old `ogre_stub_*` until that stub leaves `Client/_generated/*/stubs_00.cpp`.
- Do not run the two targets' builds at once: a link hung for 1.5 hours with both sharing one Wine prefix.

## Dec 29 morning: constructors, collector, New Place

- `Workspace` (STUDIO 0x008357b0) has a `GuiTarget` base at 0x14c, `Service` at 0x17c, a `UIEvent idleMouseEvent` at 0x1d0 and none of 2016's
  solver, filtering or middle-mouse members. `Camera`, `PartInstance`, `Explosion`, `Hopper`, plugin `Button`/`Toolbar`, `HttpService` ctors written.
- `IAdornableCollector` is not an interface: 0x30 bytes, three `IndexArray`s, no vtable. All of it is in GfxBase/IAdornableCollector.cpp.
- `OnDemandPartInstance` caches a `ComputeProp<Part>` at 0x4c that the part setters mark dirty; `buoyancyChangedSignal` is PartInstance's own (0x154).
- `FWValue::set` takes the instance's `fwRef()`; the temporaries used before wrote to a copy and changed nothing.
- An empty body with a marker folds with every other empty function and takes their name (cost 547 matches): leave such bodies unmarked.
- A line added above the asserts in `Util/Object.h` costs about 770 matches; keep `wasConstructed()` asserts at 231/236.
- New Place: the game, Workspace and core GUI build; opening stops at 57%. Missing: terrain primitive set-up, `Surface` property descriptors, rendering.
- PLAYER was linked at 07:12, before the last PartInstance/Workspace/collector edits; its next build picks them up.
- Next: ChangeHistory asked for `ModuleScript` (2016), which registered a class after the lock and broke at 57%; removed, compiled, not linked or run. build-studio/RobloxStudioBeta.exe is a half-written link: rebuild first.

## Dec 29, afternoon: Studio runs with a live view

- **Rendering** goes through the original 2013 `OgreMain.dll` (Ogre 1.8). `RbxSceneUpdater` is an interim: one Ogre entity per part, where 2013 builds FastClusters. No textures, decals, text, sky or terrain drawing yet.
- **Input**: `UserInput` job -> `DataModel::processUiEvent` -> `Workspace::process`. GUI layers are skipped; no cursor wrap or mouse lock.
- **Mouse ray**: 2013 passes the window size in: `Camera::worldRay(x, y, viewport)`, STUDIO 0x006f7e20, called by 0x007cb310. The Camera keeps no viewport.
- **Picking**: `ContactManager::getHit` tests every primitive. 2013 walks the spatial hash (`getFastHit`, STUDIO 0x008d13f0) and cuts terrain cells, so terrain can't be clicked yet.
- **Deadlock to remember**: `LegacyLock` is re-entrant only for the same lock type. The Explorer held Write while refreshing the toolbar, whose `actionState` takes Read, and the UI thread waited forever. Release Write first.
- **Properties**: the rows come from `PropertyItem::createItem`. Sound ids have no typed row yet, and numbers have a spin box but no slider.
- **Wheel**: a positive delta posts event 8 (forward), STUDIO 0x004f7560.
- **Blocked**: Studio's start script crashes in the Lua VM, so core scripts are off (`s_runCoreScripts = false`) and plugins wait on it.

## Dec 29, evening

- **`tools/ida/pair_init.py`** pairs static initialisers by the CRT table (`.CRT$XCU`): both exes list them object by object in definition order, so the longest common run between known pairs is safe. 4,262 in Studio, 4,097 in Player. `/tmp/init_<T>.txt` from its gap listing shows what a file is missing.
- **Import and adjustor stubs don't count** in reccmp's total (`studio-function-size.csv` drops them): pairing them gains nothing.
- **Build tools**: every `TToolVerb<T>::doIt` folds into STUDIO 0x009d3bc0; `newMouseCommand` is the slot after it (vtable+0x1c) and creates the tool.
- **`TextureId`, `MeshId`, `AnimationId`** are classes derived from `ContentId` (RTTI). A Variant holds the plain `ContentId`; their property code is in `ContentIdProperty.cpp`.
- **Reflection members** missing from the initialiser table are missing from scripts too (Humanoid had 30). Still to write: Replicator, ScriptDebugger, DebuggerManager, RemoteEvent, LoginService, HttpService's GetAsync/PostAsync, TeleportService, terrain SetCell/SetCells/SetWaterCell, GuiObject tweens.

## Dec 29, night

- **Script debugger** (`ScriptDebugger`, `DebuggerManager`, `DebuggerBreakpoint`, `DebuggerWatch`) is written from STUDIO 0x006dd1e0..0x006ed6a0. To read locals from a yielded thread it resumes it with `hookFunction` set and yields again at the next hook (`withPausedThread`). Untested: scripts don't run yet.
- **Unlocked actions**: `RobloxIDEDoc::doHandleAction` keeps a list of actions that take the DataModel lock themselves. Undo and Redo are on it (they work on another thread); without that Studio hangs. The 2013 string is at file offset 0x9231e8.
- **Dragging**: `AdvLuaDragger::doDrag` was the missing step (one part: `AdvRunDragger::snap`; several: `safeMoveYDrop`). `ContactManager::intersectingOthers` and `RunDragger::bestProximatePart` are still placeholders.
- **boost::format** is used by the 2013 Replicator range only (0x00622490..0x0062d030), next to `Voxel::Serializer` and `SendClusterJob`, the terrain replication code: a connected chunk of about 250 functions to write next.
- **Marker edits** (`STUB`/`FUNCTION`) in a common header rebuild everything. `push.sh` now resets the time of files where only markers changed.
