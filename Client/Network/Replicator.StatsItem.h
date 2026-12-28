/* Replicator.StatsItem.h -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
#pragma once

#include "Replicator.h"
#include "decomp.h"
#include "V8DataModel/Stats.h"
#include "util/profiling.h"
#include "RakNetStatistics.h"
#include "ConcurrentRakPeer.h"
#include "InterpolatingPhysicsReceiver.h"
#include "GetTime.h"

using namespace RakNet;

FASTFLAG(RemoveInterpolationReciever)

#define STATS_ITEM_VERSION 2

namespace RBX { namespace Network {

class DeserializedStatsItem /*- : public DeserializedItem */
{
public:
	shared_ptr<Reflection::ValueTable> stats;

	DeserializedStatsItem()
{
	STUB(0x7d00001c);
}
	~DeserializedStatsItem() {}

	/*implement*/ void process(Replicator& replicator);
};

// For replication
class Replicator::StatsItem : public Item
{
	int version;

public:
	StatsItem(Replicator* replicator, int version) : version(version), Item(*replicator) {}
	/*implement*/virtual bool write(RakNet::BitStream& bitStream);
	//- static shared_ptr<DeserializedItem> read(Replicator& replicator, RakNet::BitStream& bitStream);

};

class RakStatsItem : public Stats::Item
{
	const RakNet::RakNetStatistics* statistics;

	template<class T>
	void addBuffer(const char* name, T* data)
	{
		Item * item = createChildItem(name);
		item->createBoundChildItem("IMMEDIATE_PRIORITY", data[IMMEDIATE_PRIORITY]);
		item->createBoundChildItem("HIGH_PRIORITY", data[HIGH_PRIORITY]);
		item->createBoundChildItem("MEDIUM_PRIORITY", data[MEDIUM_PRIORITY]);
		item->createBoundChildItem("LOW_PRIORITY", data[LOW_PRIORITY]);
	}
public:
	RakStatsItem(const RakNet::RakNetStatistics* statistics)
		:statistics(statistics)
	{
		setName("Stats");
		
		createBoundChildItem("messageDataBytesSentPerSec", statistics->valueOverLastSecond[USER_MESSAGE_BYTES_PUSHED]);
		createBoundChildItem("messageTotalBytesSentPerSec", statistics->valueOverLastSecond[USER_MESSAGE_BYTES_SENT]);
		createBoundChildItem("messageDataBytesResentPerSec", statistics->valueOverLastSecond[USER_MESSAGE_BYTES_RESENT]);
		createBoundChildItem("messagesBytesReceivedPerSec", statistics->valueOverLastSecond[USER_MESSAGE_BYTES_RECEIVED_PROCESSED]);
		createBoundChildItem("messagesBytesReceivedAndIgnoredPerSec", statistics->valueOverLastSecond[USER_MESSAGE_BYTES_RECEIVED_IGNORED]);
		createBoundChildItem("bytesSentPerSec", statistics->valueOverLastSecond[ACTUAL_BYTES_SENT]);
		createBoundChildItem("bytesReceivedPerSec", statistics->valueOverLastSecond[ACTUAL_BYTES_RECEIVED]);

		createBoundChildItem("totalMessageBytesPushed", statistics->runningTotal[USER_MESSAGE_BYTES_PUSHED]);
		createBoundChildItem("totalMessageBytesSent", statistics->runningTotal[USER_MESSAGE_BYTES_SENT]);
		createBoundChildItem("totalMessageBytesResent", statistics->runningTotal[USER_MESSAGE_BYTES_RESENT]);
		createBoundChildItem("totalMessagesBytesReceived", statistics->runningTotal[USER_MESSAGE_BYTES_RECEIVED_PROCESSED]);
		createBoundChildItem("totalMessagesBytesReceivedAndIgnored", statistics->runningTotal[USER_MESSAGE_BYTES_RECEIVED_IGNORED]);
		createBoundChildItem("totalBytesSent", statistics->runningTotal[ACTUAL_BYTES_SENT]);
		createBoundChildItem("totalBytesReceived", statistics->runningTotal[ACTUAL_BYTES_RECEIVED]);

		createBoundChildItem("connectionStartTime", statistics->connectionStartTime);

		createBoundChildItem("outgoingBandwidthLimitBytesPerSecond", statistics->BPSLimitByOutgoingBandwidthLimit);
		createBoundChildItem("isLimitedByOutgoingBandwidthLimit", statistics->isLimitedByOutgoingBandwidthLimit);
		createBoundChildItem("congestionControlLimitBytesPerSecond", statistics->BPSLimitByCongestionControl);
		createBoundChildItem("isLimitedByCongestionControl", statistics->isLimitedByCongestionControl);

		addBuffer("messageSendBuffer", statistics->messageInSendBuffer);
		addBuffer("bytesInSendBuffer", statistics->bytesInSendBuffer);

		createBoundChildItem("messagesInResendQueue", statistics->messagesInResendBuffer);
		createBoundChildItem("bytesInResendQueue", statistics->bytesInResendBuffer);

		createBoundChildItem("packetlossLastSecond", statistics->packetlossLastSecond);
		createBoundChildItem("packetlossTotal", statistics->packetlossTotal);		
	}
};


class Replicator::Stats : public RBX::Stats::Item
{
	Stats::Item* incomingPacketQueue;
	Stats::Item* waitingRefs;
	Stats::Item* pendingItemsSize;
	Stats::Item* ping;
	Stats::Item* elapsedTime;
	Stats::Item* mtuSize;
	Stats::Item* bufferHealth;
	Stats::Item* bandwidthExceeded;
	Stats::Item* congestionControlExceeded;
	Stats::Item* instanceSize;
	Stats::Item* incomingPacketsSize;
	Stats::Item* characterPacketsSent;
	Stats::Item* characterPacketsReceived;
	Stats::Item* dataPacketsSent;
	Stats::Item* dataPacketsSentTypes;
	Stats::Item* dataPacketSendThrottle;
	Stats::Item* dataPacketsReceived;
    Stats::Item* dataPacketsReceivedSize;
	Stats::Item* dataPacketsReceivedTypes;
	Stats::Item* dataTimeInQueue;
	Stats::Item* dataNewItemsPerStep;
	Stats::Item* dataItemsSentPerStep;
	Stats::Item* clusterPacketsSent;
	Stats::Item* clusterPacketsReceived;
    Stats::Item* clusterPacketsReceivedSize;
	Stats::Item* touchPacketsSent;
    Stats::Item* touchPacketsReceived;
    Stats::Item* touchPacketsReceivedSize;
	Stats::Item* physicsPacketsSent;
	Stats::Item* physicsPacketsSentThrottle;
	Stats::Item* physicsPacketsSentSmooth;
	Stats::Item* physicsItemsPerPacket;
	Stats::Item* physicsPacketsReceived;
    Stats::Item* physicsPacketsReceivedSize;
	Stats::Item* physicsReceiverMaxBufferDepth;
	Stats::Item* physicsReceiverAverageBufferDepth;
	Stats::Item* physicsReceiverAverageLag;
	Stats::Item* physicsReceiverOutOfOrderMechanisms;
    Stats::Item* packetsReceived;
    Stats::Item* physicsPacketDetailedStats_sent;
    Stats::Item* physicsPacketDetailedStats_received;
	Stats::Item* maxPacketloss;
    
	//- void addStat(const ReplicatorStats& stats, const char* name,
//- const ReplicatorStats::PacketType type) {
//- STUB(0x7d00001b);
//- }
    
protected:
	const weak_ptr<const Replicator> replicator;
public:
	size_t instanceCount;
	size_t instanceBits;

	Stats(const shared_ptr<const Replicator>& replicator)
		:replicator(replicator)
		,instanceCount(0)
		,instanceBits(0)
	{
	STUB(0x7d00001a);
}

	static void accumulateValue(shared_ptr<Instance> instance, double* value)
	{
		if (Stats::Item* item = instance->fastDynamicCast<Stats::Item>())
		{
			*value += item->getValue();
		}
	}
	virtual void update() {
	STUB(0x7d00001e);
}
};

}}
