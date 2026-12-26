# Item and Player small writers

## Item::writeItemType

PLAYER `0x005d3da0` and STUDIO `0x0066d120` use a compact two-bit representation for item types 1–3. Other types write a two-bit zero prefix followed by the type in four bits; the later source's five-bit long form does not match 2013. The reconstructed body is IDENTICAL in both targets: 76 bytes and 3 relocations after masking.

## Player property writers

`Player::setTeamColor` and `Player::setNeutral` were already reconstructed correctly. Fresh VC9 object comparisons confirm both are IDENTICAL in PLAYER and STUDIO: 77 bytes and 5 relocations each.

`Player::setUserId` checks for a changed value, requires `Security::WritePlayer`, stores the ID, and raises both `prop_userId` and the read-only UI `prop_Guest` descriptor. It is IDENTICAL in both targets: 112 bytes and 10 relocations. PLAYER `0x0053ace0`; STUDIO `0x005e9d50`.

All comparisons are targeted object-level evidence only. No linked-image reccmp run was performed, and the new functions retain STUB markers.

## Progress reports

The standing instruction is to run `tools/progress.sh` before every push. On 2026-12-26 the attempt stopped because the system Python lacks Pillow. Independently, the script requires linked PLAYER and STUDIO images; `build/RobloxPlayerBeta.exe` and the entire `build-studio` directory are absent while full builds remain deferred. These prerequisites must be resolved before the README SVGs can be regenerated honestly.
