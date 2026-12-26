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

## PropertySynchronization containers and methods

Completed `PropertyKey`, `MasterItem`, the `boost::unordered_map` and expiration queue in `PropertySynchronization.h`, plus the `Time::Interval + Time` overload needed by the original existing-version branch. `PropertyKey` explicitly assigns a null raw scope pointer and zero index; this is distinct from `Guid::Scope::setNull()` and is required by the 2013 constructor bytes.

Three more methods are IDENTICAL after relocation masking:

| Function | PLAYER | Bytes |
|---|---:|---:|
| `PropSync::Master::onPropertyChanged` | 0x00578a70 | 485 |
| `PropSync::Master::onReceivedPropertyChanged` | 0x00578e70 | 143 |
| `PropSync::Master::onReceivedAcknowledgement` | 0x00578df0 | 125 |

The created-item and existing-version time additions use different operand orders; matching `expirationTime + now` in the latter required the missing `Time::Interval::operator+(const Time&)`.

`Base<MasterItem>::expireItems` is 490/490 bytes with 17 differing bytes confined to the inlined PropertyKey hash scheduling. It remains a near match, not a claimed 100%. All markers, including these three exact object-level matches, remain STUB until linked-image reccmp.

## ConnectionStats and updateStats

Completed `ConcurrentRakPeer::StatsUpdateJob::ConnectionStats` with the 2013 layout: mtuSize, averagePing, lastPing, lowestPing, rakStats, and the two RunningAverage members. Its constructor initializes MAXIMUM_MTU_SIZE and weight 0.1. `updateStats` uses the smaller 2013 body (MTU and three ping getters, rakStats, and the two threshold averages), not 2016's buffer-health or byte-rate code.

Both are IDENTICAL after relocation masking:

| Function | PLAYER | Bytes |
|---|---:|---:|
| `ConnectionStats::ConnectionStats` | 0x005c5d70 | 154 |
| `StatsUpdateJob::updateStats` | 0x005c4190 | 409 |

STUDIO counterparts: constructor 0x00620fd0, updateStats 0x0061f050. Markers remain STUB until linked-image reccmp.

## addStats

Added the peer-locking `updateStats(StatsMap::value_type&)` wrapper (IDENTICAL to PLAYER 0x005c4680) and the full `addStats` path: construct and update a value, lock and insert it, then save the callback. Unlike the later source, 2013 does not invoke the callback immediately. Added the missing `removeStats`, which locks and erases the address from both maps.

All three functions are IDENTICAL after relocation masking in both targets:

| Function | PLAYER | STUDIO | Bytes |
|---|---:|---:|---:|
| `ConcurrentRakPeer::addStats` | 0x005c6580 | 0x006217e0 | 492 |
| `ConcurrentRakPeer::removeStats` | 0x005c5e10 | 0x00621070 | 257 |
| `ConcurrentRakPeer::rawPeer` | 0x005c3a10 | 0x0061e8d0 | 83 |

STUDIO comparisons used a separately compiled `OGRE_TARGET_STUDIO` object because its DataModel write-request offset differs. The four ConcurrentRakPeer.cpp assertions now match both originals exactly: result at 70, addStats at 191, removeStats at 202, and rawPeer at 257. The wrapper remains IDENTICAL to PLAYER 0x005c4680. Newly reconstructed functions retain STUB markers pending linked-image reccmp.

## readRegionRemoval

Added the minimal 2013 `StreamRegion::Id`, RegionSet, region iterator and offsets needed by `readRegionRemoval` without pulling in the unfinished Voxel headers. `possibleExtentsStreamed` is IDENTICAL to PLAYER 0x005ceac0 (STUDIO 0x0066d8c0).

The 2013 `decompressBitStream` takes a caller-owned `std::string&` output parameter; it does not return `std::string` by value. The reader default-constructs that string, passes it to the decompressor, and writes it into the output `BitStream` before iterating IDs. This ABI correction reproduces the original constructor/destructor and EH sequence exactly. `setStreamCenter` and decompression remain isolated in marked stand-ins in `Replicator.StreamJobStubs.cpp` to avoid same-TU STUB codegen.

`readRegionRemoval` is IDENTICAL to PLAYER `0x005d2860` and STUDIO `0x00671010`: 400 bytes and 15 relocations after masking. Neighboring `possibleExtentsStreamed` (160 bytes; PLAYER `0x005ceac0`, STUDIO `0x0066d8c0`) and `readInstanceRemoval` (46 bytes; PLAYER `0x005d29f0`, STUDIO `0x006711a0`) are also IDENTICAL in both targets. All markers remain STUB pending linked-image reccmp.

## ServerReplicator small functions

Implemented the FLog synchronized-variable visitor `serializeSFFlag`: construct two RakStrings, write them to the BitStream supplied through `context`, then call `FLog::SetValueFromServer`. Fresh comparisons also confirmed the existing `filterPhysics` and `setBasicFilteringEnabled` bodies.

All three are IDENTICAL after relocation masking in both targets:

| Function | PLAYER | STUDIO | Bytes |
|---|---:|---:|---:|
| `serializeSFFlag` | 0x00571af0 | 0x00654280 | 188 |
| `ServerReplicator::filterPhysics` | 0x00579410 | 0x006586b0 | 67 |
| `ServerReplicator::setBasicFilteringEnabled` | 0x00573350 | 0x006551c0 | 141 |

STUDIO comparisons used a separately compiled `OGRE_TARGET_STUDIO` object for the class-layout-dependent functions. These remain targeted object results, not linked-image scores; markers stay STUB.
