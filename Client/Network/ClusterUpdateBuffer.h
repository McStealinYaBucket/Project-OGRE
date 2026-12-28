#pragma once

// Network/ClusterUpdateBuffer.h -- October 2013, partial: the shape Replicator's dtor destroys.
// 0x18 bytes: a vector of 0x2c-byte entries, each owning a vector at +0x18 (_Destroy PLAYER
// 0x00598bf0), then two words (ctor PLAYER 0x005d9190 zeroes +0x10/+0x14 after an out-of-line
// call 0x005d9130 with 0x400). Names and the entry's other members are unproven.

#include "decomp.h"
#include <vector>
#include "Util/G3DCore.h"
#include "Util/NormalId.h"

namespace RBX {
namespace Network {

// SIZE 0x18
class ClusterUpdateBuffer
{
public:
	struct Entry
	{
		undefined m_unk0x00[0x18];              // 0x00
		std::vector<undefined4> m_unk0x18;      // 0x18
	};

	ClusterUpdateBuffer();

private:
	std::vector<Entry> m_unk0x00;               // 0x00
	undefined4 m_unk0x10;                       // 0x10
	undefined4 m_unk0x14;                       // 0x14


	public:	// --- 2016 members 2013 code calls (wave 25; no data, no new virtual slots) ---
//- typedef boost::unordered_map<SpatialRegion::Id, UintSet, SpatialRegion::Id::boost_compatible_hash_value> BitSetUpdateMap;
		//- static void computeUintRepresentingLocationInChunk(
//- const ClusterCellUpdate& update, unsigned int* out);
		//- static void computeGlobalLocationFromUintRepresentation(
//- const unsigned int& info, const Vector3int16& baseCellOffset,
//- ClusterCellUpdate* out);
		size_t size() const;
		//- void push(const ClusterCellUpdate& inputData);
		//- bool chk(const ClusterCellUpdate& test);
		//- void pop(ClusterCellUpdate* out);
		static inline void nextCellInIterationOrder(const Vector3int16& cellpos, Vector3int16* out)
			{
	STUB(0x7d000004);
}
	// --- end of 2016 members ---
};

} // namespace Network
} // namespace RBX
