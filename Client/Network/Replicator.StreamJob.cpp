// Network/Replicator.StreamJob.cpp -- October 2013, partial (see Replicator.StreamJob.h).

#include "Replicator.StreamJob.h"
#include "decomp.h"

namespace RBX {
namespace Network {

Replicator::StreamJob::StreamRegionIterator::StreamRegionIterator(Replicator& replicator)
	: worldMinRegion(0, 0, 0)
	, worldMaxRegion(0, 0, 0)
	, currentRegion(0, 0, 0)
	, centerRegion(Vector3int32::maxInt())
	, regionRadius(0)
	, clientMaxRegionRadius(0x7FFF)
	, serverMaxRegionRadius(16)
	, centerPosition(0, -10000, 0)
	, workspace(ServiceProvider::find<Workspace>(&replicator))
{
}

// STUB: PLAYER 0x005ceac0
// STUB: STUDIO 0x0066d8c0
Extents Replicator::StreamJob::StreamRegionIterator::possibleExtentsStreamed() const
{
	Vector3int32 min = (centerRegion + Vector3int32(-regionRadius, -regionRadius, -regionRadius)).value();
	Vector3int32 max = (centerRegion + Vector3int32(regionRadius, regionRadius, regionRadius)).value();
	return Extents(Vector3(min.x, min.y, min.z), Vector3(max.x, max.y, max.z));
}

// STUB: PLAYER 0x005cff10
// STUB: STUDIO 0x0066e9f0
void Replicator::StreamJob::sendPackets(int maxPackets)
{
	STUB(0x005cff10);
}

// STUB: PLAYER 0x005d1310
// STUB: STUDIO 0x0066fb00
void Replicator::StreamJob::updateClientQuota(int diff, short maxRegionRadius)
{
	STUB(0x005d1310);
}

// STUB: PLAYER 0x005d25f0
// STUB: STUDIO 0x00670da0
__declspec(noinline) void Replicator::StreamJob::receiveInstanceGcMessage(const Guid::Data& id)
{
	STUB(0x005d25f0);
	RBX::Name::getNullName(); // stand-in cross-TU call: a same-TU STUB that clobbers nothing changes the caller's registers
}

// STUB: PLAYER 0x005d2860
// STUB: STUDIO 0x00671010
void Replicator::StreamJob::readRegionRemoval(RakNet::BitStream& bitStream)
{
	StreamRegion::Id regionId;
	RBX::operator>>(bitStream, regionId);
	collectedRegions.erase(regionId);

	const Vector3int32& vv = regionId.value();
	Vector3 regionMin(vv.x, vv.y, vv.z);
	if (regionIterator.possibleExtentsStreamed().contains(regionMin))
		setStreamCenter(regionIterator.getCenterPosition(), true);

	boost::uint32_t numGuids;
	RBX::operator>>(bitStream, numGuids);
	bool compressed;
	RBX::operator>>(bitStream, compressed);

	RakNet::BitStream decompressedIds;
	RakNet::BitStream* idList;
	if (compressed)
	{
		std::string decompressedData;
		Replicator::decompressBitStream(bitStream, decompressedData);
		decompressedIds.Write(decompressedData.c_str(), decompressedData.length());
		idList = &decompressedIds;
	}
	else
	{
		idList = &bitStream;
	}

	for (boost::uint32_t i = 0; i < numGuids; ++i)
	{
		Guid::Data tmp;
		replicator->deserializeId(*idList, tmp);
		receiveInstanceGcMessage(tmp);
	}
}

// 94.1%: our Guid::Data local runs Guid::Scope's default ctor (name = &Name::getNullName()); 2013's (and
// iOS's) local is not initialized, so 2013's Scope has no initializing default ctor (App's Util/Guid.h).
// STUB: PLAYER 0x005d29f0
// STUB: STUDIO 0x006711a0
void Replicator::StreamJob::readInstanceRemoval(RakNet::BitStream& bitStream)
{
	Guid::Data id;
	replicator->deserializeId(bitStream, id);
	receiveInstanceGcMessage(id);
}

} // namespace Network
} // namespace RBX
