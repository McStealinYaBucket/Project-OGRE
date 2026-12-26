# Wave 22: Selection and selection-dependent command verbs

Started 2026-12-26. Source: `Client/App/include/V8DataModel/Selection.h`, `Client/App/v8datamodel/Selection.cpp`, and `Client/App/v8datamodel/Commands.cpp`.

## 2013 layout and source differences

`Selection` is 0x90 bytes. The constructor 0x0086b070 (STUDIO 0x0079f000) proves:

- +0x64 `copy_on_write_ptr<Instances> selection`
- +0x70 `std::vector<ISelectionBase*> filteredSelections`
- +0x7c `std::map<Instance*, rbx::signals::connection> connections`
- +0x88 `rbx::signal<void(const SelectionChanged&)> selectionChanged`
- +0x8c `rbx::signal<void()> luaSelectionChanged`

2013 predates the later `selectionChangedConnection` member. Its constructor connects `selectionChanged` and discards the non-scoped connection; no +0x90 member exists. The 2013 toggle, add, and single-instance setSelection bodies also omit the later `instanceCanLiveInSelection` checks. The current onAncestryChanged body was already at 100% and is unchanged.

## Direct object comparison (2026-12-26)

Both files compile with VC9 SP1. `tools/probe_compare.py -q` reports IDENTICAL after relocation masking for every reconstructed function below. This is object-level evidence, not a substitute for the pending linked-image reccmp result; markers remain STUB until that result.

| Function | PLAYER | Object bytes |
|---|---:|---:|
| Selection::Selection | 0x0086b070 | 319 |
| ~Selection | 0x00869e20 | 396 |
| connect | 0x00869b60 | 147 |
| disconnect | 0x00868d20 | 144 |
| propagateChangeSignalToLua | 0x00869c00 | 14 |
| raiseAdded | 0x00869c10 | 256 |
| raiseRemoved | 0x00869d10 | 256 |
| toggleSelection | 0x00869ff0 | 474 |
| addToSelection | 0x0086a1d0 | 487 |
| clearSelection | 0x0086a3c0 | 507 |
| setSelection | 0x0086a5c0 | 1130 |
| removeFromSelection | 0x0086aa30 | 578 |
| onAncestryChanged | 0x0086adb0 | 61 |
| Selection::size | 0x0070eb00 | 83 |
| Selection::begin | 0x006d7380 | 85 |
| Selection::end | 0x006d73e0 | 85 |
| HasTrueProperty | 0x008575a0 | 230 |
| BoolPropertyVerb::isChecked | 0x0085bbd0 | 144 |
| EditSelectionVerb::isEnabled | 0x0085c480 | 24 |

The two command bodies are the 2016 shape verified against 2013 bytes. The only API adjustment is 2013's `const Name* propertyName`, so isChecked binds `propertyName->c_str()`.

STUDIO counterparts were identified from `STUDIO-names.csv` and `STUDIO-PLAYER-bodymatch.csv`; STUDIO object and linked-image scoring are pending.

## Assert layout

`python3 -P tools/assert_lines.py Client/App/v8datamodel/Selection.cpp` aligns every assert at the same line in both targets: 24, 25, 42, 54, 75, 78, 90, 130, 178, 179. No `#line` directives are used.

## Timeout registration

`FLog::PlayerShutdownLuaTimeoutSeconds` is now defined in FastLogSettings.cpp with default 0 and GLOBAL marker 0x00de3f92. Its `??__EPlayerShutdownLuaTimeoutSecondsIniter@FLog@@YAXXZ` body is IDENTICAL to the original 28-byte initializer at 0x00a663b0 after relocation masking. This removes the wave-21 unresolved data symbol once linked.

## Current checks

- Selection.cpp, Commands.cpp and FastLogSettings.cpp compile successfully with VC9 SP1.
- `tools/reccmp_addr_padding.py`: 1,725 files, 0 badly padded markers.
- `git diff --check`: clean.
- `reccmp-decomplint` reports four function_out_of_order rows in Selection.cpp per target: the constructor/destructor, connect/disconnect, and raiseAdded are pinned around the original assert-line layout. Commands.cpp adds none.
- Full linked-image scoring is deferred at the user's request (2026-12-26) because the complete build is too slow on this machine. Every match claimed above is an object-level byte comparison; all newly written functions retain STUB markers pending a later reccmp run.
