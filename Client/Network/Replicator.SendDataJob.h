#pragma once

// Network/Replicator.SendDataJob.h -- October 2013, partial: the two send jobs as far as their error()
// bodies show them (STUDIO 0x00628f30, 0x00629010). Rate member names are ours.

#include "Replicator.h"

namespace RBX {
namespace Network {

class Replicator::SendDataJob : public ReplicatorJob
{
	float dataSendRate;                              // 0x220
	PacketPriority packetPriority;                   // 0x224

	virtual Error error(const Stats& stats);
};

class Replicator::SendClusterJob : public ReplicatorJob
{
	float clusterSendRate;                           // 0x220
	PacketPriority packetPriority;                   // 0x224

	virtual Error error(const Stats& stats);
};

} // namespace Network
} // namespace RBX
