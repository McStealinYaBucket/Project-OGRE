// Network/ConcurrentRakPeer.cpp -- October 2013, partial (see ConcurrentRakPeer.h).

#include "ConcurrentRakPeer.h"
#include "V8DataModel/DataModel.h"
#include "rbx/TaskScheduler.h"
#include "V8DataModel/NetworkSettings.h"
#include "decomp.h"

namespace RBX {
namespace Network {

// Blank lines: rawPeer's assert sits on its 2013 line (257).












































// 2013 defines the job classes inline near the top of this file; its assert sits on line 70 (both targets),
// so the body is here, ahead of the functions it follows in .text.
// FUNCTION: PLAYER 0x005c5aa0
// FUNCTION: STUDIO 0x00620d00
TaskScheduler::StepResult ConcurrentRakPeer::PacketJob::stepDataModelJob(const Stats& stats)
{
	if (shared_ptr<RakNet::RakPeerInterface> safePeer = peer.lock())
	{
		SendData data;
		while (sendQueue.pop_if_present(data))
		{
			bool result = safePeer->Send(data.bitStream.get(), data.priority, data.reliability, data.orderingChannel,
				data.systemAddress, data.broadcast) != 0;
			RBXASSERT(result);
		}
		return TaskScheduler::Stepped;
	}
	return TaskScheduler::Done;
}















































































































// FUNCTION: PLAYER 0x005c6580
// FUNCTION: STUDIO 0x006217e0
void ConcurrentRakPeer::addStats(RakNet::SystemAddress address, boost::function<void(const ConcurrentRakPeerStats&)> callback)
{
	RBXASSERT(dataModel->write_requested);
	StatsUpdateJob::StatsMap::value_type p(address, StatsUpdateJob::ConnectionStats());
	statsUpdateJob->updateStats(p);
	boost::mutex::scoped_lock lock(statsUpdateJob->mapMutex);
	statsUpdateJob->statsMap.insert(p);
	statsUpdateJob->updateCallbackMap[address] = callback;
}
// FUNCTION: PLAYER 0x005c5e10
// FUNCTION: STUDIO 0x00621070
void ConcurrentRakPeer::removeStats(RakNet::SystemAddress address)
{
	RBXASSERT(dataModel->write_requested);
	boost::mutex::scoped_lock lock(statsUpdateJob->mapMutex);
	statsUpdateJob->statsMap.erase(address);
	statsUpdateJob->updateCallbackMap.erase(address);
}












































// STUDIO reads write_requested at DataModel+0xc9c (its DataModel lacks networkStatsWindowsOn); 100% in
// both since DataModel.h took the per-target layout (wave 17).
// FUNCTION: PLAYER 0x005c3a10
// FUNCTION: STUDIO 0x0061e8d0
RakNet::RakPeerInterface* ConcurrentRakPeer::rawPeer()
{
	RBXASSERT(dataModel->write_requested);
	return peer.get();
}
// FUNCTION: PLAYER 0x005c4680
void ConcurrentRakPeer::StatsUpdateJob::updateStats(StatsMap::value_type& x)
{
	if (shared_ptr<RakNet::RakPeerInterface> safePeer = peer.lock())
		updateStats(x, safePeer.get());
}
// FUNCTION: PLAYER 0x005c4190
// FUNCTION: STUDIO 0x0061f050
void ConcurrentRakPeer::StatsUpdateJob::updateStats(StatsMap::value_type& x, RakNet::RakPeerInterface* peer)
{
	x.second.mtuSize = peer->GetMTUSize(x.first);
	x.second.averagePing = peer->GetAveragePing(x.first);
	x.second.lastPing = peer->GetLastPing(x.first);
	x.second.lowestPing = peer->GetLowestPing(x.first);
	RakNet::RakNetStatistics* stats = peer->GetStatistics(x.first);
	if (stats)
	{
		x.second.rakStats = *stats;
		x.second.averageBandwidthExceeded.sample(stats->isLimitedByOutgoingBandwidthLimit ? 1.0 : 0.0);
		x.second.averageCongestionControlExceeded.sample(stats->isLimitedByCongestionControl ? 1.0 : 0.0);
	}
}
// FUNCTION: PLAYER 0x005c4330
// FUNCTION: STUDIO 0x0061f1f0
ConcurrentRakPeer::~ConcurrentRakPeer()
{
	TaskScheduler::singleton().remove(packetJob);
	TaskScheduler::singleton().remove(statsUpdateJob);
}

// iOS: GetBufferHealth(). PeerStatsItem::update 0x005ba060 calls it.
// FUNCTION: PLAYER 0x005c5070
// FUNCTION: STUDIO 0x006201b0
double ConcurrentRakPeer::GetBufferHealth()
{
	boost::mutex::scoped_lock lock(statsUpdateJob->mapMutex);
	return statsUpdateJob->bufferHealth.value();
}

// FUNCTION: PLAYER 0x005c5360
// FUNCTION: STUDIO 0x00620510
void ConcurrentRakPeer::Send(boost::shared_ptr<const RakNet::BitStream> data, PacketPriority priority,
	PacketReliability reliability, char orderingChannel, RakNet::SystemAddress systemIdentifier, bool broadcast)
{
	PacketJob::SendData sendData = { data, priority, reliability, orderingChannel, systemIdentifier, broadcast };
	packetJob->sendQueue.push(sendData);
	TaskScheduler::singleton().reschedule(packetJob);
}

// NetworkSettings+0x78 is 2016's isQueueErrorComputed (PacketJob copies it here).
// FUNCTION: PLAYER 0x005c5610
// FUNCTION: STUDIO 0x00620870
ConcurrentRakPeer::PacketJob::PacketJob(boost::shared_ptr<RakNet::RakPeerInterface> peer, DataModel* dataModel)
	: DataModelJob("Net Peer Send", DataModelJob::RaknetPeer, false, shared_from(dataModel), Time::Interval(0))
	, isQueueErrorComputed(NetworkSettings::singleton().isQueueErrorComputed)
	, peer(peer)
{
}

// FUNCTION: PLAYER 0x005c5790
// FUNCTION: STUDIO 0x006209f0
Time::Interval ConcurrentRakPeer::PacketJob::sleepTime(const Stats& stats)
{
	return sendQueue.empty() ? Time::Interval::max() : Time::Interval::zero();
}

// FUNCTION: PLAYER 0x005c5900
// FUNCTION: STUDIO 0x00620b60
TaskScheduler::Job::Error ConcurrentRakPeer::PacketJob::error(const Stats& stats)
{
	Error result;
	if (isQueueErrorComputed)
	{
		Time::Interval waitTime = sendQueue.head_waittime();
		result.error = waitTime.seconds() * 100.0;
		result.error *= std::min<int>(10, sendQueue.size() + 1) / 2.0;
	}
	else
	{
		double size = sendQueue.size();
		if (size > 0)
			result.error = stats.timespanSinceLastStep.seconds() * 100.0 * size;
		else
			result.error = 0;
	}
	return result;
}

// FUNCTION: PLAYER 0x005c5d70
// FUNCTION: STUDIO 0x00620fd0
ConcurrentRakPeer::StatsUpdateJob::ConnectionStats::ConnectionStats()
	: ConcurrentRakPeerStats()
	, averageBandwidthExceeded(0.1)
	, averageCongestionControlExceeded(0.1)
{
}

// FUNCTION: PLAYER 0x005c5f60
// FUNCTION: STUDIO 0x006211c0
ConcurrentRakPeer::StatsUpdateJob::StatsUpdateJob(boost::shared_ptr<RakNet::RakPeerInterface> peer, DataModel* dataModel)
	: DataModelJob("Net Peer Stats", DataModelJob::RaknetPeer, false, shared_from(dataModel), Time::Interval(0))
	, prevBufferSize(0)
	, peer(peer)
{
}

// Folded with ContentProviderJob::sleepTime.
// FUNCTION: PLAYER 0x008ef650 FOLDED
// FUNCTION: STUDIO 0x00a0d3d0 FOLDED
Time::Interval ConcurrentRakPeer::StatsUpdateJob::sleepTime(const Stats& stats)
{
	return computeStandardSleepTime(stats, 30);
}

// FUNCTION: PLAYER 0x005c61a0
// FUNCTION: STUDIO 0x00621400
TaskScheduler::Job::Error ConcurrentRakPeer::StatsUpdateJob::error(const Stats& stats)
{
	return computeStandardError(stats, 30);
}

// 2013 does not store prevBufferSize after sampling (2016's calcBufferHealth does).
// FUNCTION: PLAYER 0x005c6240
// FUNCTION: STUDIO 0x006214a0
TaskScheduler::StepResult ConcurrentRakPeer::StatsUpdateJob::stepDataModelJob(const Stats& stats)
{
	if (shared_ptr<RakNet::RakPeerInterface> safePeer = peer.lock())
	{
		boost::mutex::scoped_lock lock(mapMutex);

		int bufferSize = 0;
		for (StatsMap::iterator iter = statsMap.begin(); iter != statsMap.end(); iter++)
		{
			updateStats(*iter, safePeer.get());
			RakNet::RakNetStatistics& rakStats = iter->second.rakStats;
			bufferSize += rakStats.messageInSendBuffer[IMMEDIATE_PRIORITY] + rakStats.messageInSendBuffer[HIGH_PRIORITY]
				+ rakStats.messageInSendBuffer[MEDIUM_PRIORITY] + rakStats.messageInSendBuffer[LOW_PRIORITY];

			UpdateCallbackMap::iterator callback = updateCallbackMap.find(iter->first);
			if (callback != updateCallbackMap.end())
				callback->second(iter->second);
		}

		if (bufferSize > prevBufferSize)
			bufferHealth.sample(0.0);
		else if (bufferSize == 0)
			bufferHealth.sample(1);
		else
			bufferHealth.sample(0.5);

		return TaskScheduler::Stepped;
	}
	return TaskScheduler::Done;
}

// FUNCTION: PLAYER 0x005c6770
// FUNCTION: STUDIO 0x006219d0
ConcurrentRakPeer::ConcurrentRakPeer(RakNet::RakPeerInterface* peer, DataModel* dataModel)
	: peer(peer)
	, dataModel(dataModel)
{
	packetJob.reset(new PacketJob(this->peer, dataModel));
	statsUpdateJob.reset(new StatsUpdateJob(this->peer, dataModel));
	TaskScheduler::singleton().add(packetJob);
	TaskScheduler::singleton().add(statsUpdateJob);
}

} // namespace Network
} // namespace RBX

// --- 2016 members 2013 code calls: functions ours lacked (wave 25; from the March 2016 source, STUB until the bytes agree) ---
#include "RakNetStatistics.h"
#include "NetworkSettings.h"
#include "util/SystemAddress.h"
#include "decomp.h"
namespace RBX { namespace Network {
const RakNet::RakNetStatistics *  ConcurrentRakPeer::GetStatistics( const RakNet::SystemAddress systemAddress ) const
{ 
	boost::mutex::scoped_lock lock(statsUpdateJob->mapMutex);
	return &statsUpdateJob->statsMap[systemAddress].rakStats;
}

double ConcurrentRakPeer::GetBandwidthExceeded( const RakNet::SystemAddress systemAddress )
{ 
	boost::mutex::scoped_lock lock(statsUpdateJob->mapMutex);
	return statsUpdateJob->statsMap[systemAddress].averageBandwidthExceeded.value(); 
}

double ConcurrentRakPeer::GetCongestionControlExceeded( const RakNet::SystemAddress systemAddress )
{ 
	boost::mutex::scoped_lock lock(statsUpdateJob->mapMutex);
	return statsUpdateJob->statsMap[systemAddress].averageCongestionControlExceeded.value(); 
}
}}
// --- end of 2016 members ---
