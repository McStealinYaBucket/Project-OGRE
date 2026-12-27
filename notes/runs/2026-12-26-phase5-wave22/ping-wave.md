# Disconnect, ping, and hack-flag wave

## Client::disconnect

Reconstructed `Client::disconnect(int blockDuration)` from the original bytes: unlock all children, remove them, close `serverId`, and shut down the peer for `blockDuration`. It is IDENTICAL in both targets: 205 bytes and 14 relocations after masking. PLAYER `0x005ac7a0`; STUDIO `0x0060b350`.

## PingJob

2013 uses VMProtect mutation `"20"`, a `DataModel::scoped_write_request`, and one `sendDataPing()` call before returning `TaskScheduler::Stepped`. `Replicator::PingJob::stepDataModelJob` is IDENTICAL to STUDIO `0x00642040`: 141 bytes and 7 relocations. The PLAYER body is VMProtect-mutated and is not claimed here.

`sendDataPing` itself remains a marked out-of-line stand-in in `ReplicatorStats.cpp` (`0x0059cf00` / `0x00640250`) pending its own reconstruction.

## PingItem and PingBackItem

2013 uses VMProtect mutation `"32"`, optionally increments the ping packet counter, then writes the item type, bool, time, and `DataModel::sendStats | DataModel::get(&replicator)->allHackFlagsOredTogether()`. The 64-bit time write explicitly selects the existing RBX `operator<<` overload, avoiding the generic RakNet inline operator.

Both are IDENTICAL to STUDIO, each 121 bytes and 11 relocations:

- `Replicator::PingItem::write` — `0x00684ad0`.
- `Replicator::PingBackItem::write` — `0x00681ed0`.

The PLAYER bodies are VMProtect-mutated and are not claimed here. `ReplicatorStats::incrementPacketsSent` remains an isolated marked stand-in; the proven ReplicatorStats size was not changed.

## DataModel::allHackFlagsOredTogether

Implemented VMProtect mutation `"18"`, the mutex lock, and the unordered-set OR reduction. The accumulator is initialized after the lock is acquired, matching the original instruction schedule. It is IDENTICAL to STUDIO `0x00759480`: 254 bytes and 8 relocations. No PLAYER comparison is claimed.

## Support and validation

- Added minimal VMProtect import declarations. `VMProtectSDK32.lib` was generated locally from the supplied DLL with `tools/dll_implib.py` and is not committed.
- Added `NetworkSettings::trackDataTypes` at its proven `0x6c` offset.
- All verification is targeted object-level evidence except for the subsequent incremental linked rebuild used to regenerate progress. Newly reconstructed functions retain STUB markers pending a future marker-promotion pass.
