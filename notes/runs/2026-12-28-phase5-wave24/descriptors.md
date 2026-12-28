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
- **VMProtect.** 6,884 of PLAYER's 40,551 functions lie in `.vmp0`/`.vmp1`. No compiler output matches them, so PLAYER's ceiling is about 83%.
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
