#pragma once

// Network/ReplicatorStats.h -- October 2013, partial: size and the out-of-line ctor/dtor only.
// PLAYER: Replicator+0x10c8, 0xf68 bytes (the next member is at Replicator+0x2030). STUDIO:
// Replicator+0x12a0, 0x7e8 bytes, rakStats at +0x6d8 (onStatisticsChanged STUDIO 0x00622520 copies
// to Replicator+0x1978); the STUDIO revision lacks PLAYER's two 10 x 0x30 arrays (eh vector ctor at
// +0x1e0/+0x3c0). Ctor PLAYER 0x005d3950 / STUDIO 0x00681bd0, dtor (iOS ~ReplicatorStats) PLAYER
// 0x00589100 / STUDIO 0x0062d510. Not written; the members are unproven.

#include "ConcurrentRakPeer.h"
#include "rbx/RunningAverage.h"
#include "RakNetTime.h"
#include "decomp.h"
#include "Util/G3DCore.h"
#include "Util/NormalId.h"

namespace RBX {
namespace Network {

// 2016 names, also used by the 2013 ping writers.
enum PacketType
{
	PACKET_TYPE_InstanceNew = 0,
	PACKET_TYPE_InstanceDelete,
	PACKET_TYPE_Ping,
	PACKET_TYPE_CategoryData,
	PACKET_TYPE_CategoryBehavior,
	PACKET_TYPE_CategoryState,
	PACKET_TYPE_CategoryAppearance,
	PACKET_TYPE_CategoryTeam,
	PACKET_TYPE_CategoryVideo,
	PACKET_TYPE_CategoryControl,
	PACKET_TYPE_Event,
	PACKET_TYPE_MAX,
};

// SIZE 0xf68 (PLAYER), 0x7e8 (STUDIO)
struct ReplicatorStats
{
	// PhysicsSender::Job::stepDataModelJob STUDIO 0x00677080 samples +0x80; the rest is unproven.
	struct PhysicsSenderStats
	{
		undefined m_unk0x00[0x80];
		RunningAverage<> m_unk0x80;
	};

	void incrementPacketsSent(PacketType type);
	void incrementPacketsSent(const std::string& categoryName); // STUDIO 0x00681910
	void samplePacketsSent(PacketType type, int size); // PLAYER 0x005d34d0; STUDIO has no size arrays
	ReplicatorStats();
	~ReplicatorStats();

#ifdef OGRE_TARGET_STUDIO
	// Ten per-type counters each way (2016 has eleven types; Ping is 2 in both).
	TotalCountTimeInterval<> dataPacketSentTypes[10];    // 0x000
	TotalCountTimeInterval<> dataPacketReceiveTypes[10]; // 0x0f0 name from 2016's order
	// Replicator::dataOutStep STUDIO 0x0063f3b0 samples ACTUAL_BYTES_RECEIVED/SENT / 1024 (2016 names).
	RunningAverage<> kiloBytesReceivedPerSecond; // 0x1e0
	RunningAverageTimeInterval<> m_unk0x210;    // 0x210 processPacket STUDIO 0x0063d2c0: ID_DATA
	RunningAverageTimeInterval<> m_unk0x250;    // 0x250 physics
	RunningAverageTimeInterval<> m_unk0x290;    // 0x290 cluster
	RunningAverage<> kiloBytesSentPerSecond;    // 0x2d0
	// ItemSender::closePacket STUDIO 0x006720a0 samples both (2016 names and types).
	RunningAverageTimeInterval<> dataPacketsSent;  // 0x300
	RunningAverage<> m_unk0x340;                // 0x340 sendItemsPacket STUDIO 0x0062d8c0
	RunningAverage<int> dataPacketsSentSize;    // 0x370
	RunningAverage<> m_unk0x3a0;                // 0x3a0 sendItemsPacket
	undefined m_unk0x3d0[0x440 - 0x3d0];        // 0x3d0
	int numberOfUnsplitMessages;                // 0x440 Replicator::OnInternalPacket STUDIO 0x00623b00 (2016 names)
	int numberOfSplitMessages;                  // 0x444
	RunningAverage<int> pingAverage;            // 0x448 readDataPing STUDIO 0x006327e0
	PhysicsSenderStats physicsSender;           // 0x478
	undefined m_unk0x528[0x6d8 - 0x478 - sizeof(PhysicsSenderStats)];
	ConcurrentRakPeerStats rakStats;            // 0x6d8 Replicator::onStatisticsChanged STUDIO 0x00622520
	RakNet::Time lastReceivedPingTime;          // 0x7c8 sendDataPing STUDIO 0x00640250
	Time m_unk0xf50;                            // 0x7d0 (PLAYER placeholder name) dataOutStep: Time::now<Benchmark>
	undefined m_unk0x7d8[0x7e4 - 0x7d8];        // 0x7d8
	int m_unk0x7e4;                             // 0x7e4 first byte of the last packet
#else
	// Ten per-type counters each way (2016 has eleven types; Ping is 2 in both).
	TotalCountTimeInterval<> dataPacketSentTypes[10];    // 0x000
	TotalCountTimeInterval<> dataPacketReceiveTypes[10]; // 0x0f0 name from 2016's order
	RunningAverage<int> dataPacketSizeSentTypes[10];     // 0x1e0 names from 2016's order
	RunningAverage<int> dataPacketSizeReceiveTypes[10];  // 0x3c0
	// Replicator::dataOutStep 0x0059c060 samples ACTUAL_BYTES_RECEIVED/SENT / 1024 (2016 names).
	RunningAverage<> kiloBytesReceivedPerSecond; // 0x5a0
	RunningAverageTimeInterval<> m_unk0x210;    // 0x5d0
	RunningAverageTimeInterval<> m_unk0x250;    // 0x610
	RunningAverageTimeInterval<> m_unk0x290;    // 0x650
	undefined m_unk0x690[0x7d0 - 0x690];        // 0x690
	RunningAverage<> kiloBytesSentPerSecond;    // 0x7d0
	// ItemSender::closePacket 0x005da460 samples both (2016 names and types).
	RunningAverageTimeInterval<> dataPacketsSent;  // 0x800
	RunningAverage<> m_unk0x340;                // 0x840
	RunningAverage<int> dataPacketsSentSize;    // 0x870
	RunningAverage<> m_unk0x3a0;                // 0x8a0
	undefined m_unk0x8d0[0x940 - 0x8d0];        // 0x8d0
	int numberOfUnsplitMessages;                // 0x940 Replicator::OnInternalPacket 0x00581b50 (2016 names)
	int numberOfSplitMessages;                  // 0x944
	RunningAverage<int> pingAverage;            // 0x948
	undefined m_unk0x978[0xe58 - 0x978];        // 0x978
	ConcurrentRakPeerStats rakStats;            // 0xe58 Replicator::onStatisticsChanged 0x005804f0
	RakNet::Time lastReceivedPingTime;          // 0xf48 sendDataPing 0x0059cf00
	Time m_unk0xf50;                            // 0xf50 dataOutStep: Time::now<Benchmark>
	undefined m_unk0xf58[0xf64 - 0xf58];        // 0xf58
	int m_unk0x7e4;                             // 0xf64
#endif

	public:	// --- 2016 members 2013 code calls (wave 25; no data, no new virtual slots) ---
		void incrementPacketsReceived(PacketType type);
		void incrementPacketsReceived(const std::string& categoryName);
		void samplePacketsReceived(PacketType type, int size);
		void samplePacketsReceived(const std::string& categoryName, int size);
		void resetSecurityTimes();
	// --- end of 2016 members ---
};

} // namespace Network
} // namespace RBX
