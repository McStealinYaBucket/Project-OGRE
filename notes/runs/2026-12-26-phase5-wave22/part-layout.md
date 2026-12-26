# PartInstance layout and GUID evidence

## PLAYER evidence

- The two-argument PartInstance constructor at `0x007268d0` stores the IAdornable vptr at `+0x74`, its three indices at `+0x78/+0x7c/+0x80`, bucket at `+0x84`, and a zero float at `+0x88`. The original IAdornable subobject is therefore `0x18` bytes; the current Rendering header stops at `+0x14`.
- The same constructor stores CameraSubject at `+0x8c`, Selectable at `+0xa0`, and three zero dwords at `+0xa4/+0xa8/+0xac` for the intrusive hook. It then zeroes `+0xb0/+0xb4` (the public link/signal storage) and stores the newly allocated Primitive raw pointer at `+0xb8`.
- There is no second PartInstance-owned Guid object between the signal and Primitive. The earlier private `Guid guid` declaration was an erroneous extra field. The original constructor's raw-pointer store and following state stores also support `boost::scoped_ptr<Primitive>`, not an 8-byte `shared_ptr` with a control block.
- `PartInstance::onGuidChanged` at `0x0071cf80` is entered through the GuidItem subobject at primary `this+4`. Its tail loads Primitive at base-relative `+0xb4` (primary `+0xb8`) and passes the inherited GuidItem Guid at base-relative `+0x0c` (primary `+0x10`). The source now calls `this->getGuid()` and no longer shadows the inherited getter. The function still lacks the earlier FW-world assertion and remains `STUB`.

## Targeted validation

Using the original VC9 object comparison with relocation masking, a temporary local Rendering-side `IAdornable +0x14` float field (subsequently reverted because Rendering is cross-owned) made all three Network checks byte-identical:

- `ServerReplicator::checkDistributedReceive` — `0x00572050`, 102 bytes, 5 relocations.
- `ServerReplicator::checkDistributedSend` — `0x005720c0`, 193 bytes, 12 relocations.
- `ServerReplicator::checkDistributedSendFast` — `0x00572190`, 218 bytes, 19 relocations.

With only the App-side changes and the Rendering field still absent, the same objects retain their original sizes but have respectively 1, 2, and 3 unmasked byte differences, all consistent with the displaced Primitive accesses. No linked-image match or `FUNCTION` promotion is claimed.

## Cross-owner request

Rendering owns `Client/Rendering/GfxBase/include/GfxBase/IAdornable.h`. Add the 4-byte field at IAdornable base `+0x14` (after `bucket`, zero-initialized by the constructor; `float depth` is a suitable placeholder name) so the subobject is `0x18` bytes. Do not commit that change from the App side. Once it lands, rerun the three comparisons above; the App/Network corrections are already prepared for the resulting `PartInstance::primitive +0xb8` layout.
