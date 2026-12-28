# Wave 23: repairs, fast variables, dictionaries, and property streaming (2026-12-27)

Built on a new cloud computer from the Fedora bundles; both targets were compiled from scratch. Object figures are `probe_compare` (relocations masked); linked scores are in integrate.md.

## Repairs

- **Asserts are back on their 2013 lines** in DataModel, Item, Replicator, Player, Client and ServerReplicator. New functions now go below a file's last assert, or into existing blank padding.
- **Assert text without spaces** in Selection (24, 42, 78, 179), Guid.h 95 and PropertySynchronization.h 155.
- **StreamJob layout.** The wave 22 guess was wrong. The two flags at +0x2a4/+0x2a5 come before `numPacketsPerStep` (+0x2a8) and the timer (+0x2b0), because `StreamRegionIterator` is 0x58 bytes: a `multimap<float, StreamRegion::Id>` at +0x48 (isnil at +0x1d; `sortNextNRegions` fills it, 2016 dropped it) and the workspace at +0x54. Ctor 0x005d0a70 / 0x0066f260.
- The `UNASSIGNED_RAKNET_GUID` change was never pushed and is dropped: 2013 has one copy per source file.

## Fast variables

- 2013 registers 331 (PLAYER) and 352 (STUDIO) fast variables from 28-byte dynamic initializers. `FastLogSettings.cpp` now holds 138 of them in 2013 order; 45 more sit in the engine files their run belongs to. Names, order and kinds come from the registration calls, defaults from .data/.bss (equal in both targets).
- **Guessed defaults corrected**, among them CamelCaseHackEnabled (true), SkipBroadPhaseWhenThrottling and BlockBlockNarrowPhaseRefactor (true), AreSoundsFiltered (false), NativeChatRendering (false) and ShutdownScriptsThatGenerateSuperLongStrings (true). `WinHttpDisableCookies` is dynamic (DFFlag).
- **FastLog.h no longer emits a `PlaceFilter_` string per flag:** neither original has one.
- `gen_reccmp_csv.py` names each initializer from its own `Register*` call (`fastvar_initializers`), so they pair without markers.
- Not defined here: the shell's, Studio's and Rendering's (RbxOgre) flags.

## Dictionary.obj, complete

Every function of 0x005d80c0..0x005d8c80 (0x0066bfb0..0x0066cc60): 2016's Dictionary.cpp without BinaryString. The `(id & 0x80) == 0` asserts (Dictionary.h 133/134) belong to `SenderDictionary<const Name*>::trySend` 0x005a98d0.

## Streaming.obj, 134 of 145 functions

The stream operators, `serialize<T>`/`deserialize<T>`, `writeBrickVector`, and IdSerializer's id functions. Still open: `learnName` (three), the StreamRegion::Id operators, `extractId` 0x005aa3f0.

## Replicator and ServerReplicator

- `serializePropertyValue` 0x005a3ae0 / 0x00647800 (1,243 bytes), `deserializePropertyValue` 0x005a4190 / 0x00647eb0 (1,506), `assignRef` 0x005929f0 / 0x00638dd0, `getSharedPropertyDictionary` and `...ProtectedDictionary`, `sendDataPing`, `readRequestCharacter`, `processRequestCharacter`.
- 2013 has no ContentId dictionary, no BinaryString and no Vector3int16 property branch.
- `lastReceivedPingTime` is a 64-bit RakNet::Time at stats +0xf48 (STUDIO +0x7c8), compared with a 32-bit GetTimeMS.
- ReplicatorStats starts with two arrays of ten `TotalCountTimeInterval<>` (0x18 each), not 2016's eleven; PLAYER then has two arrays of ten `RunningAverage<int>`.
- **Blocked by layout:** `serializeEventInvocation` 0x005a3980 (asserts 998/1006, STUDIO 1012/1020) and `deserializeEventInvocation` 0x005a3fc0 (1307/1321). One body cannot put both targets' asserts on their lines.

## Tooling

- reccmp patch 0003: an array of an incomplete local struct (ATL's CRegParser typemap) has element size 0 even in a fresh PDB, and crashed the scorer.
