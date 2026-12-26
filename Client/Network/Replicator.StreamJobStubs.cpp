// Network/Replicator.StreamJobStubs.cpp -- marked 2013 callees kept out of the reader TU.

#include "Replicator.StreamJob.h"
#include "decomp.h"

namespace RBX {
namespace Network {

// STUB: PLAYER 0x005d27b0
// STUB: STUDIO 0x00670f60
__declspec(noinline) bool Replicator::StreamJob::setStreamCenter(const G3D::Vector3& worldPos, bool force)
{
	STUB(0x005d27b0);
	return false;
}

// STUB: PLAYER 0x005f5980
// STUB: STUDIO 0x0068df90
__declspec(noinline) void Replicator::decompressBitStream(RakNet::BitStream& inCompressedBitStream, std::string& outUncompressedData)
{
	(void)inCompressedBitStream;
	(void)outUncompressedData;
	STUB(0x005f5980);
}

} // namespace Network
} // namespace RBX
