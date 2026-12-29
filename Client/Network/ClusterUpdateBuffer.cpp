// Network/ClusterUpdateBuffer.cpp -- October 2013, partial (see ClusterUpdateBuffer.h).

#include "ClusterUpdateBuffer.h"

namespace RBX {
namespace Network {

// STUB: PLAYER 0x005d9190
ClusterUpdateBuffer::ClusterUpdateBuffer()
	: m_unk0x00(1024)
	, m_unk0x10(0)
	, m_unk0x14(0)
{
}

} // namespace Network
} // namespace RBX

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX { namespace Network {

}}

// --- 2016 members 2013 code calls: functions ours lacked (wave 25; from the March 2016 source, STUB until the bytes agree) ---
#include <vector>
#include "rbx/Debug.h"
#include "util/G3DCore.h"
#include "V8DataModel/MegaCluster.h"
#include "boost/cstdint.hpp"
#include "decomp.h"
namespace RBX { namespace Network {
//- void ClusterUpdateBuffer::computeUintRepresentingLocationInChunk(
//- const ClusterCellUpdate& update,
//- unsigned int* out) {
//- STUB(0x7d000021);
//- }

//- void ClusterUpdateBuffer::computeGlobalLocationFromUintRepresentation(
//- const unsigned int& index,
//- const Vector3int16& baseCellOffset,
//- ClusterCellUpdate* out) {
//- STUB(0x7d000020);
//- }

size_t ClusterUpdateBuffer::size() const
{
	STUB(0x7d00001f);
	return size_t();
}

//- void ClusterUpdateBuffer::push(const ClusterCellUpdate& inputData)
//- {
//- STUB(0x7d00001e);
//- }

//- bool ClusterUpdateBuffer::chk(const ClusterCellUpdate& test) {
//- STUB(0x7d00001d);
//- }

//- void ClusterUpdateBuffer::pop(ClusterCellUpdate* out)
//- {
//- STUB(0x7d00001c);
//- }
}}
// --- end of 2016 members ---
