# Wave 24b: reflection descriptors, class registration and link order (2026-12-28)

| | bdb32eb | now |
|---|---|---|
| PLAYER progress / functions at 100% | 42.93% / 15,908 | **50.87% / 19,201** |
| STUDIO progress / functions at 100% | 39.03% / 15,066 | **46.51% / 18,420** |

113 PLAYER and 52 STUDIO functions that were at 100% are not in this link; most lost their pair or their COMDAT winner.

- **Descriptors.** 2013 registers 1,461 (STUDIO) properties, functions and events; we had 225. 899 more are generated from the exe: each initializer was run in an emulator up to the descriptor's constructor, so names, categories, argument names, defaults, flags and security are its real arguments; class, value and signature types are RTTI of the descriptor and of its GetSetImpl. Field offsets come from the getters.
- **What is not real yet.** Generated methods with an empty body or a default return are marked `STUB`. Fields named `unk_XX` pad a class to its 2013 size (the operand of `create<X>`'s allocation). Method names follow the property unless the 2016 source or the iOS names give one.
- **FactoryRegistration.cpp registers the classes**, 2013's list and order (243 in both exes; the file header lists those missing). Its `classDescriptor`, `create` and `Creator` copies read the class name through an extern, as 2013's do.
- **Objects link in the 2013 order** (`tools/link_order.py`, `reccmp/link_order_<t>.txt`). The first object with a template supplies the exe's copy. 2013's functions follow the order libraries were pulled in; its initializers follow member names, so they cannot be used for this.
- **Reflection headers** have 2013's `Class::classType()==typeid(Class)` asserts; `signal.h` logs each call to `SignalPrints` and asserts in `insert`.
- **VMProtect is not in the totals.** The 6,884 fragments IDA lists in `.vmp0`/`.vmp1` are not in `reccmp/player-function-size.csv`, so the 40,551 excludes them and they set no ceiling. (An earlier version of this note said PLAYER tops out near 83%; that was wrong.) Never add them.
- **After a link:** `gen_reccmp_csv.py --json` then `pair_bodies.py`, twice. Scores taken before that describe the previous link's names and look far too low.

## Wave 24c: distinct placeholders and 2016 bodies

| | 5411f2a | now |
|---|---|---|
| PLAYER progress / functions at 100% | 50.87% / 19,201 | **52.84% / 20,049** |
| STUDIO progress / functions at 100% | 46.51% / 18,420 | **48.65% / 19,348** |

- Generated placeholders had identical bodies and /OPT:ICF merged them, so their descriptors could not pair. Each now has `STUB(0xaddr)`. Exact descriptor initializers in PLAYER: 364 before, 682 after (of 1,460).
- 1,432 bodies were tried from the 2016 source (descriptor methods, constructors, functions named by the iOS build); about 260 compile and stay. The others use fields or helpers this tree does not have. They are `STUB` unless the linked bytes match.
- `signal::next` tests the empty case first, as 2013 does.
- A second name-table round after a link gained 9 to 11 functions; one round is enough.

## Wave 24d: signal insert, text classes, 96 more descriptors

PLAYER 20,538 and STUDIO 19,822 functions at 100% (from 20,049 and 19,348).

- `signal::insert` is byte-identical: early return when the list is empty, and one empty `intrusive_ptr` whose use in 2013 is not known.
- TextBox and GuiTextButton derive from `GuiTextMixin` (RTTI: +0x224 and +0x33c; TextButton's size 0x390 agrees), TextBox also from `HeartbeatInstance` (+0x21c). Their setters are TextLabel's.
- 96 descriptors bind fields the headers already had by offset, or base-class getters.
- Next: about 220 descriptors per target wait on getters 2013 merged (`return field;` in classes whose fields are not placed yet); the fields and helpers that the other 1,170 or so 2016 bodies need.

## Wave 24e: sizes and remote events

**PLAYER 54.38% / 20,709 and STUDIO 50.13% / 19,989.**

- `rbx::remote_signal` is 8 bytes and `ContentId`/`TextureId` 32; the generator had 4 and 28, which moved every later field of 38 members.
- 2013's `RemoteEventDesc` has no signal getter parameter (RTTI). The words after its base are behavior, then flags; 42 events were written with them swapped.
- `IStepped` is 0xc.
