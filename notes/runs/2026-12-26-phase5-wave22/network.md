# Wave 22: raw Guid lookup and acknowledgement readers

Implemented in `Util/Guid.h`, `Network/streaming.h`, `Network/Streaming.cpp`, `Network/ServerReplicator.cpp`, and `Network/PropertySynchronization.h/.cpp`.

## 2013 evidence and changes

- `Guid::Scope()` no longer initializes its Name pointer; 2013 leaves raw `Guid::Data` locals uninitialized in readInstanceRemoval and readPropAcknowledgement. A pointer conversion preserves the original `data.scope != NULL` assertion.
- Added the raw `GuidItem<T>::Registry::lookupByGuid(const Guid::Data&, T*&)` overload. It checks `data.scope != NULL`, compares `&Name::getNullName() == data.scope` in that order, takes the read lock, and returns the raw map value or NULL.
- Added `IdSerializer::deserializeInstanceRef` with the 2013 raw `Instance*&` signature, not 2016's shared_ptr form. Its ServiceProvider assertion is on Streaming.cpp:1107.
- Added `readFastN` and `DescriptorReceiver::receive` without 2016's `IdContainer::outdated` state. The caller passes `true` for versionCheck; 2013 has no such flag to apply.
- Implemented `ServerReplicator::readPropAcknowledgement`: read version, receive the property descriptor, then conditionally call `onReceivedAcknowledgement` after raw instance deserialization.
- Declared `PropSync::Master::onReceivedAcknowledgement` and left its real map operation as a marked STUB in a separate TU (PLAYER 0x00578df0 / STUDIO 0x006580a0). The larger PropertyKey/map layout is future work, not claimed here.

## Direct object comparison

`tools/probe_compare.py -q` reports IDENTICAL after relocation masking:

| Function | PLAYER | Bytes |
|---|---:|---:|
| `GuidItem<Instance>::Registry::lookupByGuid` | 0x0055e030 | 294 |
| `IdSerializer::deserializeInstanceRef` | 0x005aaa30 | 156 |
| `ServerReplicator::readPropAcknowledgement` | 0x005799f0 | 162 |
| `Replicator::StreamJob::readInstanceRemoval` | 0x005d29f0 | 46 |

STUDIO counterparts recorded where proven: raw lookup 0x005be170, deserializeInstanceRef 0x0061aa20, onReceivedAcknowledgement 0x006580a0, readInstanceRemoval 0x006711a0. The STUDIO readPropAcknowledgement marker remains unassigned.

The standalone out-of-line `readFastN` copy is not identified with PLAYER 0x005c2d50; that address is a different original helper. No marker was added for it. Its inlining inside readPropAcknowledgement is confirmed by that function's exact match.

## Checks and status

- Streaming.cpp, ServerReplicator.cpp, Replicator.StreamJob.cpp and PropertySynchronization.cpp compile with VC9 SP1.
- `tools/assert_lines.py`: all six Guid.h asserts match (89, 95, 144, 150, 167, 172); the new deserializeInstanceRef assert is at Streaming.cpp:1107 in both targets.
- `tools/reccmp_addr_padding.py`: 1,726 files, 0 badly padded markers.
- `tools/check_2016_copies.py`: silent; `git diff --check`: clean.
- New functions retain STUB markers pending linked-image reccmp. Full builds remain deferred at the user's request.
