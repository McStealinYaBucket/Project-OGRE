# PLAYER ModelInstance / RootInstance / Workspace layout (read-only analysis)

## Result

The wave-21 note's `0x128` is the end of **ModelInstance's non-virtual data**, not its complete
stand-alone size. The exact PLAYER facts are:

- `ModelInstance`: non-virtual prefix ends at `+0x128`; virtual `IHasLocation` is at `+0x12c`;
  **`sizeof(ModelInstance) == 0x130`** (proved by a `push 0x130` allocation).
- `RootInstance`: `ICameraOwner` at `+0x128`, its own data through `+0x14c`, virtual
  `IHasLocation` at `+0x150`; **full size `0x154`**.
- `Workspace`: inherited `ICameraOwner` at `+0x128`, `GuiTarget` at `+0x14c`,
  `VerbContainer` at `+0x150`, `IMovingManager` at `+0x164`, `IScriptFilter` at `+0x178`,
  non-polymorphic `Service` at `+0x17c`, virtual `IHasLocation` at `+0x274`;
  **`sizeof(Workspace) == 0x278`** (proved by allocation).

No source or canonical database was changed. I used a scratch copy of `ida/PLAYER.i64`, killed
without saving, and did not run a build or reccmp.

## Constructor and allocation addresses (PLAYER)

| Item | Address | Relevant evidence |
|---|---:|---|
| `ModelInstance::ModelInstance()` | `0x006d4640` | 403-byte constructor; all member stores below |
| Model creator | `0x00422000` | `push 0x130` at `0x0042202c`, then ctor with most-derived flag 1 |
| `RootInstance::RootInstance()` | `0x007e35f0` | 337-byte constructor; `ICameraOwner`, insert point, viewport, World |
| `Workspace::Workspace(IDataState*)` | `0x00718e10` | 1,018-byte constructor; all base vptr stores and own members |
| Workspace creator | `0x00635a10` | `push 0x278` at `0x00635a2f`, then ctor with most-derived flag 1 |
| `Workspace::~Workspace()` | `0x00711860` | Base destruction confirms the secondary-base extents |
| `Workspace` scalar deleting destructor | `0x00711e40` | Primary deleting destructor |

iOS 10-29 supplies the corresponding names: Model ctor `0x005cd200`, Root ctor `0x0060cf78`,
Workspace ctor `0x006cd684`. Its Model and Root constructors have the same member sequence as the
Windows constructors. Mac Studio independently names `Workspace::getCurrentMouseCommand()` at
`0x002e7de6` and `Workspace::getCameraOwnerModel() const` at `0x0051995e`.

## 1. Exact ModelInstance layout

RTTI: primary COL `0x00c12b28`, CHD `0x00c12b3c`, base-class array `0x00c12b50`.
The primary vftable is `0x00b3f6bc`.

| Offset | Size | Base/member | Windows proof |
|---:|---:|---|---|
| `0x000` | `0x68` | `DescribedCreatable<ModelInstance, PVInstance, sModel>` / PVInstance prefix | RTTI BCDs; `IHasPrimaryPart` at `+0x60`, its vbptr at `+0x64` |
| `0x068` | `0x18` | `IAdornable` | RTTI mdisp `0x68`; vptr `0x00b3f658` stored at `0x006d471a` |
| `0x07c` | 4 | `IAdornable` base `+0x14`, name unknown | Zeroed with `movss` at `0x006d46c8`; required to make the base 0x18 bytes |
| `0x080` | `0x14` | `CameraSubject` | RTTI mdisp `0x80`; vptr `0x00b3f62c` at `0x006d4721`; vbptr at `+0x84` |
| `0x094` | 4 | `Selectable` | RTTI mdisp `0x94`; vptr `0x00b3f624` at `0x006d472b` |
| `0x098` | 0 | `Diagnostics::Countable<ModelInstance>` (empty base) | RTTI BCD `0x00c12d80`, mdisp `0x98`; count increment at `0x006d46ed` |
| `0x098` | 1 | `lockedName` | Ctor byte store `0x006d4750`; read by `setName` at `0x006d2c66` |
| `0x099` | 3 | padding | Next member is dword-aligned |
| `0x09c` | 4 | `PartInstance* computedPrimaryPart` | Ctor store `0x006d4756`; `getPrimaryPart` reads it at `0x006d4a24`/`0x006d4ada` through the `+0x60` base adjustor |
| `0x0a0` | 8 | `weak_ptr<PartInstance> primaryPartSetByUser` | Two ctor zero stores `0x006d475c`/`0x006d4762`; weak-lock accesses in `getPrimaryPart` and setter `0x006d47e0` |
| `0x0a8` | `0x30` | `G3D::CoordinateFrame modelInPrimary` | Ctor at `0x006d4768`; `setIdentityOrientation` copies rotation to `+0xa8` at `0x006d4279` |
| `0x0d8` | `0x30` | `G3D::CoordinateFrame modelCFrame` | Ctor at `0x006d4778`; `calculateModelCFrame` `0x006d3e70` uses `lea eax,[ebx+0xd8]` |
| `0x108` | `0x0c` | `G3D::Vector3 modelSize` | Ctor stores `0x006d478a`–`0x006d479a`; `calculateModelSize` `0x006d3fd0` reads/writes all three floats |
| `0x114` | 1 | `bool needsSizeRecalc` | Set by ctor `0x006d47a2`; checked/cleared by `calculateModelSize` at `0x006d3fd6`/`0x006d4043` |
| `0x115` | 1 | `bool needsCFrameRecalc` | Set by ctor `0x006d47a9`; checked/cleared by `calculateModelCFrame` at `0x006d3e76`/`0x006d3f94` |
| `0x116` | 2 | padding | Next member is dword-aligned |
| `0x118` | `0x10` | `std::vector<Instance*> modelModifiers` | Ctor zeroes its three pointers at `+0x11c/+0x120/+0x124`; `onChildAdded` uses `lea ecx,[ebx+0x118]` at `0x006d3668` |
| `0x128` | — | End of non-virtual Model data | First available offset for a derived class's next base |
| `0x12c` | 4 | virtual `IHasLocation` | Both vbtables resolve here; vptr `0x00b3f61c` |
| `0x130` | — | **stand-alone sizeof** | `push 0x130` at `0x0042202c` |

### Virtual-base proof for ModelInstance

The most-derived ctor stores vbtable `0x00b3fd48` at `+0x64`; its entries are `-0x64, +0xc8`, so
`+0x64 + 0xc8 = +0x12c`. It stores `0x00b3fd40` at `+0x84`; its entries are `-4, +0xa8`, so
`+0x84 + 0xa8 = +0x12c`. The `IHasLocation` vptr is then stored through the first vbtable at
`0x006d4738`.

### 2016 deltas that must not be imported

- There are **no** `boost::optional<CoordinateFrame> modelCoordinateFrame` or
  `boost::optional<Extents> primaryPartSpaceExtents` members in this 2013 layout.
- `Diagnostics::Countable<ModelInstance>` is real and must be restored to the base list; the ctor's
  `RbxInterlockedIncrement` and RTTI both require it.
- The iOS 10-29 ctor confirms the same sequence as above: locked flag, computed part, weak primary
  part, two CoordinateFrames, Vector3, two dirty bytes, then the modifier vector. It has no optional
  cache objects either.
- `IAdornable` needs an additional unknown 4-byte field at base `+0x14` (absolute Model `+0x7c`).
  The current `Client/Rendering/GfxBase/include/GfxBase/IAdornable.h` ends its known fields at
  base `+0x14` and is therefore 4 bytes short for this hierarchy. Keep its name placeholder-based
  until separate evidence names it.

Useful member-function addresses for implementation checks:

| Function | PLAYER |
|---|---:|
| `setName` | `0x006d2c60` |
| `setExtentsDirty` | `0x006d35f0` |
| `onChildAdded` | `0x006d3640` |
| `calculateModelCFrame` | `0x006d3e70` |
| `calculateModelSize` | `0x006d3fd0` |
| `setPrimaryPartSetByUser` | `0x006d47e0` |
| `getPrimaryPart` | `0x006d48b0` |

## 2. RootInstance and ICameraOwner

RTTI: primary COL `0x00c386fc`, CHD `0x00c1c2dc`. The direct-base records prove:

1. `Reflection::Described<RootInstance, sRootInstance, ModelInstance>` at `+0` (BCD `0x00c1c368`);
2. `ModelInstance` at `+0`;
3. `ICameraOwner` at `+0x128` (BCD `0x00c1c408`).

The current header's `DescribedNonCreatable<RootInstance, ModelInstance, sRootInstance>` is not the
RTTI shape. The 2013 direct base is `Described<RootInstance, sRootInstance, ModelInstance>`, as the
2016 header also suggests. There is no Root-level `NonFactoryProduct<ModelInstance, sRootInstance>`
in this hierarchy.

| Offset | Size | Base/member | Windows proof |
|---:|---:|---|---|
| `0x000` | `0x128` | ModelInstance non-virtual prefix | Root ctor calls `0x006d4640` at `0x007e3627` |
| `0x128` | 4 | `ICameraOwner` | RTTI mdisp `0x128`; vptr `0x00b692b8` stored at `0x007e368b` |
| `0x12c` | `0x0c` | `G3D::Vector3 insertPoint` | Ctor copies `Vector3::zero()` at `0x007e36b0`–`0x007e36cc`; same order in iOS Root ctor |
| `0x138` | `0x10` | `G3D::Rect2D viewPort` | Four float stores at `0x007e36d2`–`0x007e36fa`; same order in iOS Root ctor |
| `0x148` | 4 | `std::auto_ptr<World> world` | `new 0xb8`, `World::World` `0x0074ae30`, pointer store at `0x007e372b`; auto_ptr destructor at `0x007e2370` |
| `0x14c` | — | End of Root's non-virtual data | Workspace's next polymorphic base starts here |
| `0x150` | 4 | virtual `IHasLocation` in a stand-alone Root | Both Root vbtables resolve here; vptr `0x00b692b0` |
| `0x154` | — | **full Root size** | Virtual base plus its 4-byte vptr |

Root's vbtable `0x00b4a520` at `+0x64` has second entry `+0xec`, and `0x00b51954` at `+0x84` has
second entry `+0xcc`; both resolve to `+0x150`. In Workspace the same virtual base moves to `+0x274`.

### ICameraOwner's exact interface and vtable

The Windows Root vftable at `0x00b692b8` has four slots:

| Slot | Meaning | Root | Workspace implementation |
|---:|---|---:|---:|
| `+0x00` | virtual destructor | `0x00716ba0` (adjustor) | `0x00711bf0` (adjustor) |
| `+0x04` | `Camera* getCamera()` | `0x009ef960` = `_purecall` | `0x0070d730` |
| `+0x08` | `const Camera* getConstCamera() const` | `0x009ef960` = `_purecall` | `0x0070ddb0` |
| `+0x0c` | `const ModelInstance* getCameraOwnerModel() const` | `0x009ef960` = `_purecall` | `0x00711bd0` |

The signatures come from iOS 10-29 (`Workspace::getCamera()` `0x006cf16c`, `getConstCamera() const`
`0x006cf188`, `getCameraOwnerModel() const` `0x006d4848`) and match the 2016 `ICameraOwner` shape.
Root leaves all three methods pure; it must not grow dummy implementations.

`0x00711bd0` is `lea eax,[ecx-0x128h]; ret`, proving that Workspace's implementation receives the
ICameraOwner subobject at `workspace+0x128` and returns the ModelInstance at `workspace+0`.

Two current-signature corrections follow from the oracle names:

- `Workspace::getCamera()` is **non-const**, not `getCamera() const`.
- `getCameraOwnerModel() const` returns **`const ModelInstance*`**, not `Workspace*`.

## 3. Workspace bases

RTTI: primary COL `0x00c1cc9c`, CHD `0x00c1ccb0`, base-class array `0x00c1ccc0`.
The exact base order in that array is `DescribedNonCreatable`, `Service`, `GuiTarget`,
`VerbContainer`, `IMovingManager`, `IScriptFilter`. This is the declaration order to reproduce.
Physical placement differs because MSVC puts the polymorphic secondary bases before the
non-polymorphic Service subobject.

| Offset | Size | Base | Constructor/vftable proof |
|---:|---:|---|---|
| `0x000` | — | `DescribedNonCreatable<Workspace, RootInstance, sWorkspace>` | BCD `0x00c1cd78`; primary vptr `0x00b4951c` |
| `0x128` | 4 | inherited `ICameraOwner` | Vptr `0x00b49470` stored at `0x00718ec6` |
| `0x14c` | 4 | `GuiTarget` | BCD `0x00c1cef4`; vptr `0x00b49468` at `0x00718ed0`; one slot `process` = `0x00713f10` |
| `0x150` | `0x14` | `VerbContainer` | BCD `0x00c1cf10`; ctor `0x006f9200` called on `this+0x150`; vptr `0x00b49460` |
| `0x164` | `0x14` | `IMovingManager` | BCD `0x00c1cf2c`; ctor `0x00823080` called on `this+0x164`; vptr `0x00b49458` |
| `0x178` | 4 | `IScriptFilter` | BCD `0x00c1cf7c`; vptr `0x00b49450`; slot 0 `scriptShouldRun` = `0x007160a0` |
| `0x17c` | 4 | `Service` | BCD `0x00c1ced8`, mdisp `0x17c`; non-polymorphic, `isPublic` byte set to 1 at `0x00718e57` |
| `0x180` | — | Workspace's own members begin | `adornableCollector` shared_ptr is constructed at `this+0x180` |
| `0x274` | 4 | virtual `IHasLocation` | Vptr `0x00b49448`; vbtables below |
| `0x278` | — | **sizeof(Workspace)** | `push 0x278` at `0x00635a2f` |

Workspace's vbtable `0x00b4a680` at `+0x64` has second entry `+0x210`, giving
`+0x64 + 0x210 = +0x274`. Its `0x00b4a678` at `+0x84` has second entry `+0x1f0`, giving
`+0x84 + 0x1f0 = +0x274`.

The ctor order independently supports Service's declaration before GuiTarget: immediately after the
Root base call, it writes Service's `isPublic` byte at `+0x17c`, then initializes GuiTarget at
`+0x14c`, VerbContainer at `+0x150`, and IMovingManager at `+0x164`.

### Workspace members needed by the blocked camera/tool work

These are absolute offsets from the Workspace pointer, not Mac offsets and not offsets from the
ICameraOwner subobject:

| Offset | Member | Proof |
|---:|---|---|
| `0x148` | Root's `std::auto_ptr<World> world` | Root ctor store; do not duplicate a separate `shared_ptr<World>` in Workspace |
| `0x1b8` | `IDataState* dataState` | Saved from the ctor argument at `0x00718fb1`; asserted non-null at Workspace.cpp:230 |
| `0x1c0` | `shared_ptr<MouseCommand> currentCommand` (px at `+0x1c0`, pn at `+0x1c4`) | `getCurrentMouseCommand` `0x005290d0` tests/returns `+0x1c0`; setter `0x00713590` uses the same pair |
| `0x1c8` | `shared_ptr<MouseCommand> stickyCommand` | Setter reads/writes it at `0x007136d9` and `0x00713986` |
| `0x1f4` | `shared_ptr<Camera> currentCamera` | Ctor zeroes `+0x1f4/+0x1f8`; ICameraOwner-relative `getConstCamera` reads subobject `+0xcc` = absolute `+0x1f4` |
| `0x1fc` | `shared_ptr<Camera> utilityCamera` (fallback) | `getConstCamera` reads subobject `+0xd4` = absolute `+0x1fc` when current is null |

`Workspace::getConstCamera` `0x0070ddb0` runs with `this == workspace+0x128`; its actual instructions
are `mov eax,[ecx+0xcc]`, then, if null, `mov eax,[ecx+0xd4]`. Thus the current source comments'
`+0x1fc/+0x204` camera pair is not the PLAYER layout; PLAYER uses `+0x1f4/+0x1fc`.

The full Workspace member map beyond the fields above was not needed to establish the bases and is
not claimed here.

## 4. Recommended next implementation step

Implement and match **ModelInstance's constructor first**, then RootInstance, then Workspace, in
this order:

1. Coordinate the required 4-byte `IAdornable +0x14` placeholder with the Rendering owner. Without
   it, C++ puts CameraSubject at `+0x7c` instead of the required `+0x80`.
2. In ModelInstance restore `Diagnostics::Countable<ModelInstance>` and the members in the table,
   omit both 2016 optional cache objects, write the real ctor, and use
   `DECOMP_SIZE_ASSERT(ModelInstance, 0x130)`. Score ctor `0x006d4640` before building dependent
   classes. The non-virtual prefix must end at `0x128`.
3. Add the four-slot `ICameraOwner` interface and Root's base/member layout. Change Root's direct
   reflection base to the RTTI-proven `Described<RootInstance, sRootInstance, ModelInstance>`, keep
   camera methods pure, use `std::auto_ptr<World>` at `+0x148`, and size-assert Root at `0x154`.
   Match `0x007e35f0` next.
4. Give Workspace the six direct bases in RTTI declaration order (`DescribedNonCreatable`, `Service`,
   `GuiTarget`, `VerbContainer`, `IMovingManager`, `IScriptFilter`). Let MSVC place Service at
   `+0x17c`; do not force it into physical-offset order. Remove Workspace's duplicate World member,
   correct the camera-method signatures, and size-assert Workspace at `0x278`.
5. Only after those ctor/layout checks pass, resume CameraVerb and tool work. A C++ cast from
   `Workspace*` to `ICameraOwner*` must adjust by `+0x128`; a cast to `VerbContainer*` must adjust
   by `+0x150`. `getCurrentMouseCommand` then naturally reads `currentCommand` at `+0x1c0`.

No further name-oracle work is required to justify these base classes or their offsets. The remaining
unknowns relevant to later work are the name/type of `IAdornable +0x14` and the rest of Workspace's
own member map, not the inheritance layout itself.
