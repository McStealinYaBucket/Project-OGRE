// Network/Replicator.cpp -- October 2013, partial. ~Replicator's asserts sit on their 2013 lines (348/350).

#include "Replicator.h"
#include "Replicator.PingJob.h"
#include "Replicator.SendDataJob.h"
#include "Replicator.ProcessPacketsJob.h"
#include "Replicator.StreamJob.h"
#include "Network/VMProtect.h"
#include "Util.h"
#include "V8DataModel/NetworkSettings.h"
#include "FastLog.h"
#include "Util/standardout.h"
#include "InternalPacket.h"
#include "Network/Players.h"
#include "V8DataModel/TouchTransmitter.h"
#include "V8DataModel/DataModel.h"
#include "decomp.h"
#include <boost/bind.hpp>
#include "Network/Player.h"
#include "Voxel/Serializer.h"
#include "Replicator.PingBackItem.h"
#include "ErrorCompPhysicsSender.h"
#include "ErrorCompPhysicsSender2.h"
#include "RoundRobinPhysicsSender.h"
#include "TopNErrorsPhysicsSender.h"
#include "DirectPhysicsReceiver.h"
#include "InterpolatingPhysicsReceiver.h"
#include "ReplicatorStats.h"
#include "GetTime.h"
#include "Marker.h"
#include "Replicator.ItemSender.h"
#include "Replicator.ReferencePropertyChangedItem.h"
#include "Replicator.DeleteInstanceItem.h"
#include "MessageIdentifiers.h"
#include <memory>
#include "V8DataModel/MegaCluster.h"

// More descriptors read from the 2013 initializers
namespace RBX { namespace Network {
// Both are protected, and reflection only needs their addresses
struct ReplicatorMembers : Replicator
{
	static void (Replicator::*requestCharacter())() { return &ReplicatorMembers::Replicator::requestCharacter; }
	static void (Replicator::*setPropSyncExpiration())(double) { return &ReplicatorMembers::Replicator::setPropSyncExpiration; }
};
static Reflection::EventDesc<Replicator, void(std::string, bool)> event_Disconnection(&Replicator::disconnectionSignal, "Disconnection", "peer", "lostConnection", Security::LocalUser);
static Reflection::BoundFuncDesc<Replicator, shared_ptr<Instance>()> func_SendMarker(&Replicator::sendMarker, "SendMarker", Security::LocalUser);
static Reflection::BoundFuncDesc<Replicator, void()> func_RequestCharacter(ReplicatorMembers::requestCharacter(), "RequestCharacter", Security::LocalUser);
static Reflection::BoundFuncDesc<Replicator, void()> func_CloseConnection(&Replicator::closeConnection, "CloseConnection", Security::LocalUser);
static Reflection::BoundFuncDesc<Replicator, shared_ptr<Instance>()> func_GetPlayer(&Replicator::getPlayer, "GetPlayer", Security::None);
static Reflection::BoundFuncDesc<Replicator, std::string(int)> func_GetRakStatsString(&Replicator::getRakStatsString, "GetRakStatsString", "verbosityLevel", Security::LocalUser);
static Reflection::BoundFuncDesc<Replicator, void()> func_DisableProcessPackets(&Replicator::disableProcessPackets, "DisableProcessPackets", Security::LocalUser);
static Reflection::BoundFuncDesc<Replicator, void()> func_EnableProcessPackets(&Replicator::enableProcessPackets, "EnableProcessPackets", Security::LocalUser);
static Reflection::BoundFuncDesc<Replicator, void(double)> func_SetPropSyncExpiration(ReplicatorMembers::setPropSyncExpiration(), "SetPropSyncExpiration", "seconds", Security::LocalUser);
static Reflection::PropDescriptor<Replicator, int> prop_Port("Port", "Data", &Replicator::getPort, NULL, Reflection::PropertyDescriptor::UI, Security::LocalUser);
static Reflection::PropDescriptor<Replicator, std::string> prop_MachineAddress("MachineAddress", "Data", &Replicator::getIpAddress, NULL, Reflection::PropertyDescriptor::UI, Security::LocalUser);
}}
LOGGROUP(Network)

namespace RBX {
namespace Network {

// A scoped assignment with a destructor (setRefValue keeps an EH state for it); 2016's name (util/ScopedAssign.h).
template<class T>
class ScopedAssign
{
	T& ref;
	T old;
public:
	ScopedAssign(T& r, T value) : ref(r), old(r) { ref = value; }
	~ScopedAssign() { ref = old; }
};

// GLOBAL: PLAYER 0x00b19694
// GLOBAL: STUDIO 0x00bd180c
const char* const sReplicator = "NetworkReplicator";

// FUNCTION: PLAYER 0x005804f0
// FUNCTION: STUDIO 0x00622520
void Replicator::onStatisticsChanged(const ConcurrentRakPeerStats& stats)
{
	replicatorStats.rakStats = stats;
}

// FUNCTION: PLAYER 0x005819d0
// FUNCTION: STUDIO 0x00623980
void Replicator::setRefValue(WaitItem& wi, Instance* instance)
{
	Reflection::Property prop(*wi.desc, wi.instance.get());
	ScopedAssign<const Reflection::Property*> assign(deserializingProperty, &prop);
	IdSerializer::setRefValue(wi, instance);
}

// FUNCTION: PLAYER 0x00581b50
// FUNCTION: STUDIO 0x00623b00
void Replicator::OnInternalPacket(RakNet::InternalPacket* internalPacket, unsigned frameNumber,
	RakNet::SystemAddress remoteSystemAddress, RakNet::TimeMS time, int isSend)
{
	if (isSend)
	{
		if (internalPacket->splitPacketCount == 0)
			replicatorStats.numberOfUnsplitMessages++;
		else
		{
			if (settings().printSplitMessages && internalPacket->splitPacketIndex == 0)
				StandardOut::singleton()->printf(MESSAGE_INFO, "split message, id %u, size %d, split count %d",
					internalPacket->data[0], internalPacket->dataBitLength / 8, internalPacket->splitPacketCount);
			replicatorStats.numberOfSplitMessages++;
		}
	}
}

// FUNCTION: PLAYER 0x00581d30
// FUNCTION: STUDIO 0x00623ce0
void Replicator::disableProcessPackets()
{
	processPacketsJob->sleep();
}

// FUNCTION: PLAYER 0x00580480
// FUNCTION: STUDIO 0x006224d0
int Replicator::getPort() const
{
	return remotePlayerId.GetPort();
}

// FUNCTION: PLAYER 0x00580490
// FUNCTION: STUDIO 0x006224e0
std::string Replicator::getIpAddress() const
{
	return RakNetAddressToString(remotePlayerId, false, '|');
}

// FUNCTION: STUDIO 0x00623920
bool Replicator::isInStreamedRegions(const Extents& ext) const
{
	if (streamJob)
		return streamJob->isInStreamedRegions(ext);
	return true;
}

// STUB: PLAYER 0x00586100
// STUB: STUDIO 0x00629340
void Replicator::closeConnection()
{
	if (rakPeer)
		rakPeer->rawPeer()->CloseConnection(remotePlayerId, true, 0, LOW_PRIORITY);
	unlockParent();
	setParent(NULL);
}

// FUNCTION: STUDIO 0x00635cf0
void Replicator::enableProcessPackets()
{
	processPacketsJob->wake();
}

// STUB: PLAYER 0x00591fe0
// STUB: STUDIO 0x00638410
shared_ptr<Instance> Replicator::getPlayer()
{
	return shared_from(findTargetPlayer());
}

// FUNCTION: PLAYER 0x00581d50
// FUNCTION: STUDIO 0x00623d00
double Replicator::getMetricValue(const std::string& metric) const
{
	if (metric == "Network Receive CPU")
		return 100.0 * processPacketsJob->averageDutyCycle();
	if (metric == "Network Receive Time")
		return 1000.0 * processPacketsJob->averageStepTime();
	return 0;
}

// FUNCTION: PLAYER 0x00583a60
// FUNCTION: STUDIO 0x00625c50
std::string Replicator::getRakStatsString(int verbosityLevel)
{
	char buffer[10000];
	buffer[0] = 0;
	RakNet::StatisticsToString(rakPeer ? &replicatorStats.rakStats.rakStats : NULL, buffer, verbosityLevel);
	return buffer;
}

// STUB: PLAYER 0x00583ad0
// STUB: STUDIO 0x00625cc0
void Replicator::receiveCluster(RakNet::BitStream& inBitstream, Instance* instance)
{
	if (instance == NULL)
		return;
#define megaClusterInstance reinterpret_cast<Instance*>(m_unk0x2108)
	RBXASSERT(instance == megaClusterInstance);
	if (instance != megaClusterInstance)
		return;

	int code;
	RBX::operator>>(inBitstream, code);
	Voxel::ClusterUpdateFilter filter = { &clusterReplicationData.updateBuffer, clusterDebounceEnabled };
	while (code != 0xffff)
	{
		if (code != 0xfffe)
		{
			RBXASSERT(false);
			throw std::runtime_error("should only send updates in same format for chunk and delta");
		}
		clusterDebounce = clusterDebounceEnabled;
		// PLAYER writes the grid inside the part; STUDIO goes through MegaClusterInstance.
#ifdef OGRE_TARGET_STUDIO
		MegaClusterInstance* target = reinterpret_cast<MegaClusterInstance*>(megaClusterInstance);
#else
		Voxel::Grid* target = reinterpret_cast<Voxel::Grid*>(reinterpret_cast<char*>(megaClusterInstance) + 0x188);
#endif
		if (m_unk0x2250)
			Voxel::Serializer().decodeCells<OneQuarterClusterChunkCellIterator>(target, inBitstream, filter);
		else
			Voxel::Serializer().decodeCells<ClusterCellIterator>(target, inBitstream, filter);
		clusterDebounce = false;
		RBX::operator>>(inBitstream, code);
	}
#undef megaClusterInstance
}

// The 2013 ids processPacket's switch reads (ID_DATA 0x83 as ItemSender writes it).
namespace {
	const unsigned char kIdTeachDictionaries = 0x82;
	const unsigned char kIdData = 0x83;
	const unsigned char kIdPhysics = 0x85;
	const unsigned char kIdPhysicsTouches = 0x86;
	const unsigned char kIdCluster = 0x8d;
}

// STUB: PLAYER 0x005861a0
// STUB: STUDIO 0x006293e0
static void scheduledRemove(shared_ptr<Instance> instance)
{
	FASTLOG1(FLog::Network, "Removing replicator instance: %p", instance.get());
	instance->unlockParent();
	instance->remove();
}

// STUB: PLAYER 0x00589630
// STUB: STUDIO 0x0062d8c0
bool Replicator::sendItemsPacket()
{
	if (!canSendItems())
		return false;

	int maxPackets = settings().m_unk0xec;
	double unused;
	if (maxPackets == -1)
	{
		maxPackets = 1;
		unused = 0.0;
	}
	else
	{
		int limit = maxPackets;
		maxPackets = getBufferCountAvailable(limit, settings().getDataSendPriority());
		unused = 1.0 - maxPackets / limit;
	}
	replicatorStats.m_unk0x340.sample(unused);

	for (int i = 0; i < maxPackets; ++i)
	{
		ItemSender sender(*this, rakPeer.get());
		Item* item;
		while (pendingItems.pop_if_present(item))
		{
			std::auto_ptr<Item> itemPtr(item);
			if (sender.send(*item) == ItemSender::SEND_BITSTREAM_FULL)
			{
				pendingItems.push_front(item);
				itemPtr.release();
				break;
			}
			replicatorStats.m_unk0x3a0.sample((Time::now<(Time::SampleMethod)0>() - item->timestamp).msec());
		}
		if (!sender.sentItems)
			return false;
	}
	return true;
}

// STUB: PLAYER 0x0058b3e0
// FUNCTION: STUDIO 0x0062fa50
void Replicator::writeChangedProperty(const Instance* instance, const Reflection::PropertyDescriptor& desc,
	RakNet::BitStream& outBitStream)
{
	if (!canReplicateProperty(Reflection::ConstProperty(desc, instance)))
		return;

	Item::writeItemType(outBitStream, Item::ItemTypeChangeProperty);
	serializeId(outBitStream, instance);
	propDictionary.send(outBitStream, &desc);

	if (settings().m_unk0x69)
		StandardOut::singleton()->printf(MESSAGE_INFO, "Replication: %s:%s.%s >> %s", instance->getClassName().c_str(),
			instance->getGuid().readableString().c_str(), desc.name.c_str(), RakNetAddressToString(remotePlayerId).c_str());

	if (settings().trackDataTypes)
		replicatorStats.incrementPacketsSent(desc.category->toString());

	serializePropertyValue(Reflection::ConstProperty(desc, instance), outBitStream, true);
}

// STUB: PLAYER 0x0058b640
// STUB: STUDIO 0x0062fc70
void Replicator::writeChangedRefProperty(const Instance* instance, const Reflection::RefPropertyDescriptor& desc,
	const Guid::Data& id, RakNet::BitStream& outBitStream)
{
	if (!canReplicateProperty(Reflection::ConstProperty(desc, instance)))
		return;

	Item::writeItemType(outBitStream, Item::ItemTypeChangeProperty);
	serializeId(outBitStream, instance);
	propDictionary.send(outBitStream, &desc);

	if (settings().m_unk0x69)
		StandardOut::singleton()->printf(MESSAGE_INFO, "Replication: %s:%s.%s >> %s", instance->getClassName().c_str(),
			instance->getGuid().readableString().c_str(), desc.name.c_str(), RakNetAddressToString(remotePlayerId).c_str());

	if (settings().trackDataTypes)
		replicatorStats.incrementPacketsSent(desc.category->toString());

	if (id.scope.isNull())
	{
		unsigned char nullId = 0;
		outBitStream.WriteBits(&nullId, 8);
	}
	else
		serializeId(outBitStream, id);
}

// STUB: PLAYER 0x0058b970
// STUB: STUDIO 0x0062ff20
bool Replicator::sendClusterPacket()
{
	STUB(0x0058b970);
	return false;
}

// FUNCTION: STUDIO 0x00622510
ReplicatorStats::PhysicsSenderStats& Replicator::physicsSenderStats()
{
#ifdef OGRE_TARGET_STUDIO
	return replicatorStats.physicsSender;
#else
	// follows pingAverage, as in STUDIO
	return *reinterpret_cast<ReplicatorStats::PhysicsSenderStats*>(&replicatorStats.m_unk0x978[0]);
#endif
}

// FUNCTION: STUDIO 0x00625be0
int Replicator::getBufferCountAvailable(int bufferLimit, PacketPriority priority)
{
	const RakNet::RakNetStatistics* stats = getRakNetStats();
	if (!stats)
		return 0;
	if (stats->isLimitedByOutgoingBandwidthLimit && settings().m_unk0xf4)
		return 0;
	if (stats->isLimitedByCongestionControl && settings().m_unk0xf5)
		return 0;
	int available = bufferLimit - static_cast<int>(stats->messageInSendBuffer[priority]);
	return available < 0 ? 0 : available;
}

// FUNCTION: PLAYER 0x00585ae0
// FUNCTION: STUDIO 0x00628c20
bool ReplicatorJob::canSendPacket(shared_ptr<Replicator>& replicator, PacketPriority packetPriority)
{
	if (replicator)
		return replicator->getBufferCountAvailable(replicator->settings().m_unk0xe8, packetPriority) > 0;
	return false;
}

// STUB: STUDIO 0x00628f30
Replicator::SendDataJob::Error Replicator::SendDataJob::error(const Stats& stats)
{
	Error result;
	if (replicator && canSendPacket(replicator, packetPriority))
	{
		if (replicator->settings().isQueueErrorComputed)
		{
			result.error = dataSendRate * replicator->pendingItems.head_wait().seconds();
			result.error = std::min(10, static_cast<int>(replicator->pendingItems.size()) + 1) * result.error * 0.5;
		}
		else if (!replicator->pendingItems.empty())
			result.error = dataSendRate * stats.timespanSinceLastStep.seconds();
	}
	return result;
}

// STUB: STUDIO 0x00629010
Replicator::SendClusterJob::Error Replicator::SendClusterJob::error(const Stats& stats)
{
	Error result = computeStandardError(stats, clusterSendRate);
	if (replicator)
	{
		if (!canSendPacket(replicator, packetPriority))
		{
			result.error = 0;
			return result;
		}
		if (replicator->settings().isQueueErrorComputed)
		{
			int mtu = replicator->getAdjustedMtuSize();
			if (mtu)
			{
				const int sendable = std::max(1, mtu / 4);
				const unsigned int deltas = replicator->approximateSizeOfPendingClusterDeltas;
				RBXASSERT(deltas <= (512 * 512 * 64));
				float multiplier = 1.0f;
				if (deltas > static_cast<unsigned int>(sendable))
					multiplier = static_cast<float>(deltas) / static_cast<unsigned int>(sendable);
				RBXASSERT(multiplier <= std::max(1, (int)deltas));
				result.error *= multiplier;
			}
		}
	}
	return result;
}

// FUNCTION: PLAYER 0x0058d3d0
// FUNCTION: STUDIO 0x006326e0
bool Replicator::isSerializePending(const Instance* instance) const
{
	RBX::mutex::scoped_lock lock(pendingInstancesMutex);
	return pendingNewInstances.find(instance) != pendingNewInstances.end();
}

// FUNCTION: PLAYER 0x0058d430
// FUNCTION: STUDIO 0x00632740
bool Replicator::isPropertyChangedPending(const Reflection::ConstProperty& prop) const
{
	if (pendingChangedPropertyItems.find(prop) != pendingChangedPropertyItems.end())
		return true;
	return false;
}

// FUNCTION: PLAYER 0x00591f00
// FUNCTION: STUDIO 0x00638330
FilterResult Replicator::filterChangedProperty(Instance* instance, const Reflection::PropertyDescriptor& desc) // STUDIO: byte-identical (probe); 98.8 on a shared_from twin pairing
{
	if (instance == removingInstance)
		return Reject;
	Reflection::Property prop(desc, instance);
	if (deserializingProperty != NULL && prop == *deserializingProperty)
	{
		deserializingProperty = NULL;
		return Reject;
	}
	if (desc == Instance::propParent)
	{
		onParentChanged(shared_from(instance));
		return Reject;
	}
	if (isSerializePending(instance))
		return Reject;
	if (!desc.canReplicate())
		return Reject;
	if (!isLegalSendProperty(instance, desc))
		return Reject;
	return isPropertyChangedPending(prop) ? Reject : Accept;
}

// FUNCTION: PLAYER 0x00598da0
// FUNCTION: STUDIO 0x0063be70
Time::Interval Replicator::PingJob::sleepTime(const Stats& stats)
{
	return computeStandardSleepTime(stats, 2);
}

// FUNCTION: PLAYER 0x00598dd0
// FUNCTION: STUDIO 0x0063bea0
Replicator::PingJob::Error Replicator::PingJob::error(const Stats& stats)
{
	return computeStandardError(stats, 2);
}

// STUB: PLAYER 0x0059a220
// STUB: STUDIO 0x0063d2c0
void Replicator::processPacket(RakNet::Packet* packet)
{
	RakNet::BitStream bitStream(packet->data, packet->length, false);
	replicatorStats.m_unk0x7e4 = packet->data[0];

	switch (static_cast<unsigned char>(packet->data[0]))
	{
	case kIdData:
		bitStream.IgnoreBits(8);
		receiveData(bitStream);
		replicatorStats.m_unk0x210.sample();
		break;

	case kIdCluster:
		{
			bitStream.IgnoreBits(8);
			Instance* instance;
			Guid::Data id;
			deserializeInstanceRef(bitStream, instance, id);
			receiveCluster(bitStream, instance);
			replicatorStats.m_unk0x290.sample();
		}
		break;

	case ID_TIMESTAMP:
		if (physicsReceiver)
		{
			bitStream.IgnoreBits(8);
			RakNet::Time timeStamp;
			RBX::operator>>(bitStream, timeStamp);
			unsigned char id;
			RBX::operator>>(bitStream, id);
			RBXASSERT(id == kIdPhysics);
#ifdef OGRE_TARGET_STUDIO
			physicsReceiver->receivePacket(bitStream, timeStamp, &replicatorStats.m_unk0x528[0x668 - 0x528]);
#else
			physicsReceiver->receivePacket(bitStream, timeStamp, &replicatorStats.m_unk0x978[0x668 - 0x478]);	// STUDIO's distance
#endif
			replicatorStats.m_unk0x250.sample();
		}
		break;

	case kIdPhysicsTouches:
		if (physicsReceiver)
		{
			bitStream.IgnoreBits(8);
			physicsReceiver->readTouches(bitStream, remotePlayerId);
		}
		break;

	case kIdTeachDictionaries:
		bitStream.IgnoreBits(8);
		classDictionary.learn(bitStream);
		propDictionary.learn(bitStream);
		eventDictionary.learn(bitStream);
		if (canUseProtocolVersion(17))
			typeDictionary.learn(bitStream);
		deserializeSFFlags(bitStream);
		break;
	}
}

// FUNCTION: PLAYER 0x0059b770
// FUNCTION: STUDIO 0x0063e710
void Replicator::requestDisconnect()
{
	DataModel::get(this)->submitTask(boost::bind(&scheduledRemove, shared_from(this)), DataModelJob::Write);
}

// FUNCTION: PLAYER 0x0059c060
// FUNCTION: STUDIO 0x0063f3b0
void Replicator::dataOutStep()
{
	try
	{
		sendItemsPacket();
	}
	catch (...)
	{
		FASTLOG(FLog::Network, "Exception during data out step, request disconnect");
		requestDisconnect();
		throw;
	}
	if (isClusterSpotted && !isOkToSendClusters)
	{
		clusterReplicationData.readyToSendChunks = true;
		isOkToSendClusters = true;
	}
	if (const RakNet::RakNetStatistics* stats = getRakNetStats())
	{
		Time now = Time::now<Time::Benchmark>();
		replicatorStats.m_unk0xf50 = now;
		replicatorStats.kiloBytesSentPerSecond.sample((int)stats->valueOverLastSecond[RakNet::ACTUAL_BYTES_SENT] / 1024);
		replicatorStats.kiloBytesReceivedPerSecond.sample((int)stats->valueOverLastSecond[RakNet::ACTUAL_BYTES_RECEIVED] / 1024);
	}
}

// FUNCTION: PLAYER 0x0059cc90
// FUNCTION: STUDIO 0x0063ffe0
bool Replicator::wantReplicate(const Instance* source) const
{
	switch (source->getDescriptor().getReplicationLevel())
	{
	case Reflection::PLAYER_REPLICATE:
		if (const Player* player = Instance::fastDynamicCast<Player>(source->getParent()))
			if (const Player* targetPlayer = findTargetPlayer())
				return player->userId == targetPlayer->userId;
		return false;
	case Reflection::NEVER_REPLICATE:
		return false;
	case Reflection::STANDARD_REPLICATE:
		return true;
	}
	return true;
}

// FUNCTION: PLAYER 0x0059cd20
// FUNCTION: STUDIO 0x00640070
bool Replicator::remoteDeleteOnDisconnect(const Instance* instance) const
{
	if (instance->isDescendantOf(players))
		return true;
	if (instance == Players::findConstLocalCharacter(instance))
		return true;
	if (Instance::fastDynamicCast<TouchTransmitter>(instance))
		return true;
	return false;
}

// STUB: PLAYER 0x0059ea20
// FUNCTION: STUDIO 0x00642040
TaskScheduler::StepResult Replicator::PingJob::stepDataModelJob(const Stats& stats) // VMProtect-mutated in PLAYER
{
	VMProtectBeginMutation("30");
	if (replicator)
	{
		DataModel::scoped_write_request request(replicator.get());
		replicator->sendDataPing();
		return TaskScheduler::Stepped;
	}
	VMProtectEnd();
	return TaskScheduler::Done;
}

// FUNCTION: PLAYER 0x005a0090
// FUNCTION: STUDIO 0x006438a0
Replicator::ClusterReplicationData::ClusterReplicationData()
{
	data.deleteOnDisconnect = false;
	data.replicateChildren = false;
	data.listenToChanges = false;
	readyToSendChunks = false;
}

// STUB: PLAYER 0x005a2680
// STUB: STUDIO 0x00646370
void Replicator::addTopReplicationContainer(Instance* instance, bool replicateProperties, bool replicateChildren,
	boost::function<void(shared_ptr<Instance>)> replicationFilter)
{
	STUB(0x005a2680);
}

// Not written: 3492 bytes. The one statement here keeps ProcessPacketsJob's ctor (0x00598e00) and vftable emitted.
// STUB: PLAYER 0x005a2870
void Replicator::onServiceProvider(ServiceProvider* oldProvider, ServiceProvider* newProvider)
{
	STUB(0x005a2870);
	processPacketsJob.reset(new ProcessPacketsJob(*this));
}
















// Layout: ~Replicator's asserts must stay on lines 348/350 (STUDIO, one lower, 349/351), so put new functions below it.
#ifdef OGRE_TARGET_STUDIO
#define OGRE_PLAYER_ASSERT(e)
#define OGRE_STUDIO_ASSERT(e) RBXASSERT(e)
#else
#define OGRE_PLAYER_ASSERT(e) RBXASSERT(e)
#define OGRE_STUDIO_ASSERT(e)
#endif
// STUB: PLAYER 0x005a55a0
// STUB: STUDIO 0x006497b0
Replicator::~Replicator()
{
	OGRE_PLAYER_ASSERT(replicationContainers.size()==0);
	OGRE_STUDIO_ASSERT(replicationContainers.size()==0);
	OGRE_PLAYER_ASSERT(!rakPeer);
	OGRE_STUDIO_ASSERT(!rakPeer);
	FASTLOG1(FLog::Network, "Replicator destroyed: %p", this);
}

// readChangedProperty, onParentChanged and onPropertyChanged precede ~Replicator in 2013; they sit here
// (descents) because the functions above it no longer fit before its assert lines (348/350). readItem
// sits after the ctor, on its assert line (2750; STUDIO 2769).
// STUB: PLAYER 0x0058b260
// STUB: STUDIO 0x0062f8d0
void Replicator::createPhysicsSender(NetworkSettings::PhysicsSendMethod method)
{
	switch (method)
	{
	case NetworkSettings::ErrorComputation:
		physicsSender.reset(new ErrorCompPhysicsSender(*this));
		break;
	case NetworkSettings::ErrorComputation2:
		physicsSender.reset(new ErrorCompPhysicsSender2(*this));
		break;
	case NetworkSettings::RoundRobin:
		physicsSender.reset(new RoundRobinPhysicsSender(*this));
		break;
	case NetworkSettings::TopNErrors:
		physicsSender.reset(new TopNErrorsPhysicsSender(*this));
		break;
	}
	PhysicsSender::start(physicsSender);
}

} } DYNAMIC_FASTFLAGVARIABLE(CrashIfDetectParentDesyncBug, false) namespace RBX { namespace Network {

// STUB: PLAYER 0x0058d5f0
// STUB: STUDIO 0x006328f0
void Replicator::readChangedProperty(RakNet::BitStream& bitStream, Reflection::Property prop)
{
	if (prop.getDescriptor() == Instance::propParent)
	{
		Guid::Data id;
		deserializeId(bitStream, id);
		Instance* instance = static_cast<Instance*>(prop.getInstance());
		Instance* parent = NULL;
		bool recognizedId = guidRegistry->lookupByGuid(id, parent);
		if (DFFlag::CrashIfDetectParentDesyncBug && !recognizedId)
			RBXCRASH();
		RBXASSERT(recognizedId);
		if (instance && recognizedId && parent == instance->getParent())
			return;
		if (filterReceivedParent(instance, parent) == Reject)
			return;
		ScopedAssign<const Reflection::Property*> assign(deserializingProperty, &prop);
		if (instance)
			Instance::propParent.setValue(instance, parent);
	}
	else
		deserializePropertyValue(bitStream, prop, true);
}

// STUB: PLAYER 0x00591bc0
// STUB: STUDIO 0x00637ff0
void Replicator::onParentChanged(shared_ptr<Instance> instance)
{
	if (isReplicationContainer(instance->getParent()))
	{
		if (serializingInstance == instance.get())
		{
			serializingInstance = NULL;
			return;
		}
		pendingItems.push_back(new (referencePropertyChangedPool.get())
			ReferencePropertyChangedItem(this, instance, Instance::propParent));
	}
	else
	{
		FASTLOG1(FLog::Network, "Parent changed to NULL on instance %p", instance.get());
		bool removedIt = disconnectReplicationData(instance);
		RBXASSERT(removedIt);
		pendingItems.push_back(new (deleteInstancePool.get()) DeleteInstanceItem(this, instance));
	}
}

// STUB: PLAYER 0x0059d0e0
// STUB: STUDIO 0x00640430
RakNet::PluginReceiveResult Replicator::OnReceive(RakNet::Packet* packet)
{
	STUB(0x0059d0e0);
	return RakNet::RR_CONTINUE_PROCESSING;
}

// STUB: PLAYER 0x005a4de0
// STUB: STUDIO 0x00648ba0
void Replicator::onPropertyChanged(Instance* instance, const Reflection::PropertyDescriptor* descriptor)
{
	STUB(0x005a4de0);
}

// STUB: PLAYER 0x005a5e70
// STUB: STUDIO 0x0064a0f0
Replicator::Replicator(RakNet::SystemAddress remotePlayerId, boost::shared_ptr<ConcurrentRakPeer> rakPeer,
	NetworkSettings* networkSettings, bool clusterDebounceEnabled)
	: rakPeer(rakPeer)
	, remotePlayerId(remotePlayerId)
#ifndef OGRE_TARGET_STUDIO
	, removingInstance(NULL)
#endif
	, m_unk0x2108(0)
	, clusterDebounceEnabled(clusterDebounceEnabled)
	, clusterDebounce(false)
	, isClusterSpotted(false)
	, isOkToSendClusters(false)
	, approximateSizeOfPendingClusterDeltas(0)
	, players(NULL)
	, serializingInstance(NULL)
	, deserializingProperty(NULL)
	, deserializingEventInvocation(NULL)
#ifdef OGRE_TARGET_STUDIO
	, removingInstance(NULL)
#endif
	, processAllPacketsPerStep(false)
	, networkSettings(networkSettings)
	, m_unk0x2250(false)
{
	if (rakPeer)
	{
		rakPeer->addStats(remotePlayerId, boost::bind(&Replicator::onStatisticsChanged, this, _1));
		rakPeer->rawPeer()->AttachPlugin(this);
	}

	FASTLOGS(FLog::Network, "Replicator created for player %s", RakNetAddressToString(remotePlayerId).c_str());
	FASTLOG1(FLog::Network, "Replicator created: %p", this);
}

// Blank lines: the two MTU asserts sit on their 2013 lines (3418, 3424).































































































































































































































































































































































































































































































































































































































































































































































} // namespace Network
} // namespace RBX
#include "Util/ProtectedString.h"
#include "V8DataModel/PartInstance.h"
namespace RBX {
namespace Network {

SharedStringDictionary& Replicator::getSharedEventDictionary(const Reflection::EventDescriptor& descriptor)
{
	EventStrings::iterator iter = eventStrings.find(&descriptor);
	if (iter == eventStrings.end())
	{
		shared_ptr<SharedStringDictionary> result(new SharedStringDictionary());
		eventStrings[&descriptor] = result;
		return *result;
	}
	return *iter->second;
}

// FUNCTION: PLAYER 0x005a3740
// FUNCTION: STUDIO 0x00647460
SharedStringProtectedDictionary& Replicator::getSharedPropertyProtectedDictionary(const Reflection::PropertyDescriptor& descriptor)
{
	PropertyProtectedStrings::iterator iter = protectedStrings.find(&descriptor);
	if (iter == protectedStrings.end())
	{
		shared_ptr<SharedStringProtectedDictionary> result(new SharedStringProtectedDictionary(isProtectedStringEnabled()));
		protectedStrings[&descriptor] = result;
		return *result;
	}
	return *iter->second;
}

// Folded with getSharedEventDictionary.
// FUNCTION: PLAYER 0x005a3860
// FUNCTION: STUDIO 0x00647580
SharedStringDictionary& Replicator::getSharedPropertyDictionary(const Reflection::PropertyDescriptor& descriptor)
{
	PropertyStrings::iterator iter = strings.find(&descriptor);
	if (iter == strings.end())
	{
		shared_ptr<SharedStringDictionary> result(new SharedStringDictionary());
		strings[&descriptor] = result;
		return *result;
	}
	return *iter->second;
}

template<>
bool SenderDictionary<RBX::SystemAddress>::isDefaultValue(const RBX::SystemAddress& value) { return value.empty(); }

template<>
void ReceiverDictionary<RBX::SystemAddress>::setDefault(RBX::SystemAddress& value) { value.clear(); }

// STUB: PLAYER 0x005a3ae0
// STUB: STUDIO 0x00647800
void Replicator::serializePropertyValue(const Reflection::ConstProperty& property, RakNet::BitStream& outBitstream,
	bool useDictionary)
{
	if (property.getDescriptor().type == Reflection::Type::singleton<RBX::ProtectedString>())
	{
		if (useDictionary)
			getSharedPropertyProtectedDictionary(property.getDescriptor()).serializeString(property, outBitstream);
		else
			RBX::operator<<(outBitstream, property.getDescriptor().getStringValue(property.getInstance()));
	}
	else if (property.getDescriptor().type == Reflection::Type::singleton<std::string>())
	{
		if (useDictionary)
			getSharedPropertyDictionary(property.getDescriptor()).serializeString(property, outBitstream);
		else
			RBX::operator<<(outBitstream, property.getDescriptor().getStringValue(property.getInstance()));
	}
	else if (property.getDescriptor().type == Reflection::Type::singleton<bool>())
		serialize<bool>(property, outBitstream);
	else if (property.getDescriptor().type == Reflection::Type::singleton<int>())
		serialize<int>(property, outBitstream);
	else if (property.getDescriptor().type == Reflection::Type::singleton<float>())
		serialize<float>(property, outBitstream);
	else if (property.getDescriptor().type == Reflection::Type::singleton<double>())
		serialize<double>(property, outBitstream);
	else if (property.getDescriptor().type == Reflection::Type::singleton<UDim>())
		serialize<UDim>(property, outBitstream);
	else if (property.getDescriptor().type == Reflection::Type::singleton<UDim2>())
		serialize<UDim2>(property, outBitstream);
	else if (property.getDescriptor().type == Reflection::Type::singleton<RBX::RbxRay>())
		serialize<RBX::RbxRay>(property, outBitstream);
	else if (property.getDescriptor().type == Reflection::Type::singleton<Faces>())
		serialize<Faces>(property, outBitstream);
	else if (property.getDescriptor().type == Reflection::Type::singleton<Axes>())
		serialize<Axes>(property, outBitstream);
	else if (property.getDescriptor().type == Reflection::Type::singleton<BrickColor>())
		serialize<BrickColor>(property, outBitstream);
	else if (property.getDescriptor().type == Reflection::Type::singleton<G3D::Color3>())
		serialize<G3D::Color3>(property, outBitstream);
	else if (property.getDescriptor().type == Reflection::Type::singleton<G3D::Vector2>())
		serialize<G3D::Vector2>(property, outBitstream);
	else if (property.getDescriptor().type == Reflection::Type::singleton<G3D::Vector3>())
	{
		if (property.getDescriptor() == PartInstance::prop_Size)
			writeBrickVector(outBitstream, property.getValue<G3D::Vector3>());
		else
			serialize<G3D::Vector3>(property, outBitstream);
	}
	else if (property.getDescriptor().type == Reflection::Type::singleton<G3D::Vector2int16>())
		serialize<G3D::Vector2int16>(property, outBitstream);
	else if (property.getDescriptor().type == Reflection::Type::singleton<G3D::CoordinateFrame>())
		serialize<G3D::CoordinateFrame>(property, outBitstream);
	else if (property.getDescriptor().bIsEnum)
		serializeEnumProperty(property, outBitstream);
	else if (Reflection::RefPropertyDescriptor::isRefPropertyDescriptor(property.getDescriptor()))
	{
		const Reflection::RefPropertyDescriptor* desc = static_cast<const Reflection::RefPropertyDescriptor*>(&property.getDescriptor());
		Instance* instance = static_cast<Instance*>(desc->getRefValue(property.getInstance()));
		if (useDictionary)
			serializeId(outBitstream, instance);
		else
			serializeIdWithoutDictionary(outBitstream, instance);
	}
	else if (property.getDescriptor().type == Reflection::Type::singleton<RBX::ContentId>())
		serialize<RBX::ContentId>(property, outBitstream);
	else if (property.getDescriptor().type == Reflection::Type::singleton<RBX::SystemAddress>())
	{
		if (useDictionary)
			systemAddressDictionary.send(outBitstream, property.getValue<RBX::SystemAddress>());
		else
			RBX::operator<<(outBitstream, property.getValue<RBX::SystemAddress>());
	}
	else
	{


		OGRE_PLAYER_ASSERT(false);













		OGRE_STUDIO_ASSERT(false);
	}
}

// FUNCTION: PLAYER 0x00586020
// FUNCTION: STUDIO 0x00629260
void Replicator::RemoteCheatHelper(weak_ptr<DataModel> weakDataModel)
{
	if (shared_ptr<DataModel> dataModel = weakDataModel.lock())
		if (Player* player = Players::findLocalPlayer(dataModel.get()))
			player->reportStat("rocky");
}






































































































































































// STUB: PLAYER 0x005a4190
// STUB: STUDIO 0x00647eb0
void Replicator::deserializePropertyValue(RakNet::BitStream& inBitstream, Reflection::Property property, bool useDictionary)
{





	OGRE_PLAYER_ASSERT(deserializingProperty==NULL);













	OGRE_STUDIO_ASSERT(deserializingProperty==NULL);
	ScopedAssign<const Reflection::Property*> assign(deserializingProperty, &property);
	if (property.getDescriptor().type == Reflection::Type::singleton<RBX::ProtectedString>())
	{
		if (useDictionary)
		{
			if (!getSharedPropertyProtectedDictionary(property.getDescriptor()).deserializeString(property, inBitstream))
				if (shared_ptr<DataModel> dataModel = shared_from(DataModel::get(this)))
					dataModel->submitTask(boost::bind(&Replicator::RemoteCheatHelper, weak_ptr<DataModel>(dataModel)), DataModelJob::Write);
		}
		else
			deserializeStringProperty(property, inBitstream);
	}
	else if (property.getDescriptor().type == Reflection::Type::singleton<std::string>())
		if (useDictionary)
			getSharedPropertyDictionary(property.getDescriptor()).deserializeString(property, inBitstream);
		else
			deserializeStringProperty(property, inBitstream);
	else if (property.getDescriptor().type == Reflection::Type::singleton<bool>())
		deserialize<bool>(property, inBitstream);
	else if (property.getDescriptor().type == Reflection::Type::singleton<int>())
		deserialize<int>(property, inBitstream);
	else if (property.getDescriptor().type == Reflection::Type::singleton<float>())
		deserialize<float>(property, inBitstream);
	else if (property.getDescriptor().type == Reflection::Type::singleton<double>())
		deserialize<double>(property, inBitstream);
	else if (property.getDescriptor().type == Reflection::Type::singleton<UDim>())
		deserialize<UDim>(property, inBitstream);
	else if (property.getDescriptor().type == Reflection::Type::singleton<UDim2>())
		deserialize<UDim2>(property, inBitstream);
	else if (property.getDescriptor().type == Reflection::Type::singleton<RBX::RbxRay>())
		deserialize<RBX::RbxRay>(property, inBitstream);
	else if (property.getDescriptor().type == Reflection::Type::singleton<Faces>())
		deserialize<Faces>(property, inBitstream);
	else if (property.getDescriptor().type == Reflection::Type::singleton<Axes>())
		deserialize<Axes>(property, inBitstream);
	else if (property.getDescriptor().type == Reflection::Type::singleton<BrickColor>())
		deserialize<BrickColor>(property, inBitstream);
	else if (property.getDescriptor().type == Reflection::Type::singleton<G3D::Color3>())
		deserialize<G3D::Color3>(property, inBitstream);
	else if (property.getDescriptor().type == Reflection::Type::singleton<G3D::Vector2>())
		deserialize<G3D::Vector2>(property, inBitstream);
	else if (property.getDescriptor().type == Reflection::Type::singleton<G3D::Vector3>())
	{
		if (property.getDescriptor() == PartInstance::prop_Size)
		{
			G3D::Vector3 value; readBrickVector(inBitstream, value);
			if (property.getInstance())
				property.setValue(value);
		}
		else
			deserialize<G3D::Vector3>(property, inBitstream);
	}
	else if (property.getDescriptor().type == Reflection::Type::singleton<G3D::Vector2int16>())
		deserialize<G3D::Vector2int16>(property, inBitstream);
	else if (property.getDescriptor().type == Reflection::Type::singleton<G3D::CoordinateFrame>())
		deserialize<G3D::CoordinateFrame>(property, inBitstream);
	else if (property.getDescriptor().bIsEnum)
		deserializeEnumProperty(property, inBitstream);
	else if (Reflection::RefPropertyDescriptor::isRefPropertyDescriptor(property.getDescriptor()))
	{
		RBX::Guid::Data id;
		if (useDictionary)
			deserializeId(inBitstream, id);
		else
			deserializeIdWithoutDictionary(inBitstream, id);
		assignRef(property, id);
	}
	else if (property.getDescriptor().type == Reflection::Type::singleton<RBX::ContentId>())
		deserialize<RBX::ContentId>(property, inBitstream);
	else if (property.getDescriptor().type == Reflection::Type::singleton<RBX::SystemAddress>())
	{
		RBX::SystemAddress value;
		if (useDictionary)
			systemAddressDictionary.receive(inBitstream, value);
		else
			RBX::operator>>(inBitstream, value);
		if (property.getInstance())
			property.setValue(value);
	}
	else
	{
		OGRE_PLAYER_ASSERT(false);













		OGRE_STUDIO_ASSERT(false);
	}
}











































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































// FLog::NetworkReadItem is App's (script/ScriptContext.cpp registers it with the other Network channels).
} } LOGGROUP(NetworkReadItem) namespace RBX { namespace Network {






// STUB: PLAYER 0x005a4b40
// STUB: STUDIO 0x00648860
void Replicator::readItem(RakNet::BitStream& inBitstream, Item::ItemType itemType)
{
	FASTLOG3(FLog::NetworkReadItem, "readItem %d, bitStream %p, offset %d", (int)itemType, inBitstream.GetData(),
		inBitstream.GetReadOffset());
	switch (itemType)
	{
	case Item::ItemTypeDelete:
		readInstanceDelete(inBitstream);
		break;
	case Item::ItemTypeNew:
		readInstanceNew(inBitstream, false);
		break;
	case Item::ItemTypeChangeProperty:
		readChangedProperty(inBitstream);
		break;
	case Item::ItemTypeMarker:
		readMarker(inBitstream);
		break;
	case Item::ItemTypePing:
	case Item::ItemTypePingBack:
		readDataPing(inBitstream);
		break;
	case Item::ItemTypeEventInvocation:
		readEventInvocation(inBitstream);
		break;
	case Item::ItemTypeJoinData:
		readJoinData(inBitstream);
		break;
	default:
		OGRE_PLAYER_ASSERT(false);
		// The STUDIO revision asserts 19 lines lower (2769 against PLAYER's 2750).

















		OGRE_STUDIO_ASSERT(false);
		throw std::runtime_error("");
	}
}

// The compact count readJoinData reads: 4 bits per 5-bit group, bit 4 says another follows.
// STUB: PLAYER 0x00580660
// STUB: STUDIO 0x00622600
__declspec(noinline) void readCompactCount(RakNet::BitStream& bitStream, unsigned int& value)
{
	value = 0;
	int shift = 0;
	unsigned char part = 0;
	do
	{
		bitStream.ReadBits(&part, 5, true);
		value |= (part & 0xf) << shift;
		shift += 4;
	} while (part & 0x10);
}

// STUB: PLAYER 0x0058af20
// STUB: STUDIO 0x0062f590
void Replicator::createPhysicsReceiver(NetworkSettings::PhysicsReceiveMethod method, bool isServer)
{
	RBXASSERT(!physicsReceiver);
	switch (method)
	{
	case NetworkSettings::Direct:
		physicsReceiver.reset(new DirectPhysicsReceiver(this, isServer));
		break;
	case NetworkSettings::Interpolation:
		physicsReceiver.reset(new InterpolatingPhysicsReceiver(this, isServer));
		break;
	}
	physicsReceiver->start(physicsReceiver);
}

// readItem's callees, not written yet (they precede readItem in .text; here for room). noinline: VC9
// inlines a same-TU STUB into its caller.
// STUB: PLAYER 0x0058d4d0
// STUB: STUDIO 0x006327e0
void Replicator::readDataPing(RakNet::BitStream& bitStream)
{
	bool isPingBack;
	unsigned long long time;
	unsigned long sendStats;
	RBX::operator>>(bitStream, isPingBack);
	RBX::operator>>(bitStream, time);
	RBX::operator>>(bitStream, sendStats);
	processSendStats(sendStats);
	if (isPingBack)
		replicatorStats.pingAverage.sample(static_cast<int>(RakNet::GetTime() - time));
	else
		pendingItems.push_back(new (pingBackPool.get()) PingBackItem(this, time));
	replicatorStats.lastReceivedPingTime = static_cast<RakNet::TimeMS>(RakNet::GetTime());
	if (settings().trackDataTypes)
		replicatorStats.incrementPacketsReceived(PACKET_TYPE_Ping);
}

// STUB: PLAYER 0x005922c0
// STUB: STUDIO 0x006386f0
__declspec(noinline) void Replicator::readChangedProperty(RakNet::BitStream& bitStream)
{
	STUB(0x005922c0);
}

// STUB: PLAYER 0x005925e0
// STUB: STUDIO 0x006389f0
__declspec(noinline) void Replicator::readInstanceDelete(RakNet::BitStream& bitStream)
{
	STUB(0x005925e0);
}

// STUB: PLAYER 0x0059f4f0
// STUB: STUDIO 0x00642b10
void Replicator::readMarker(RakNet::BitStream& bitStream)
{
	long id;
	RBX::operator>>(bitStream, id);
	if (settings().printInstances)
		StandardOut::singleton()->printf(MESSAGE_INFO, "Received marker %d from %s", id,
			RakNetAddressToString(remotePlayerId).c_str());
	FASTLOG1(FLog::Network, "Replicator:ReadMarker id(%d)", id);
	if (incomingMarkers.size() > 0)
	{
		RBXASSERT(id == incomingMarkers.front()->id);
		incomingMarkers.front()->fireReturned();
		incomingMarkers.pop();
	}
	else
		RBXASSERT(0);
}

// STUB: PLAYER 0x005a16d0
// STUB: STUDIO 0x00645580
__declspec(noinline) void Replicator::readInstanceNew(RakNet::BitStream& bitStream, bool isJoinData)
{
	STUB(0x005a16d0);
}

// STUB: PLAYER 0x005a20a0
// STUB: STUDIO 0x00645f30
unsigned int Replicator::readJoinData(RakNet::BitStream& bitStream)
{
	unsigned int count;
	if (m_unk0x2250)
	{
		readCompactCount(bitStream, count);
		if (count > 0)
		{
			std::string data;
			decompressBitStream(bitStream, data);
			RakNet::BitStream inBitstream;
			inBitstream.Write(data.c_str(), data.size());
			for (unsigned int i = 0; i < count; ++i)
				readInstanceNew(inBitstream, true);
		}
	}
	else
	{
		RBX::operator>>(bitStream, count);
		std::string data;
		decompressBitStream(bitStream, data);
		RakNet::BitStream inBitstream;
		inBitstream.Write(data.c_str(), data.size());
		for (unsigned int i = 0; i < count; ++i)
			readInstanceNew(inBitstream, true);
	}
	return count;
}

// STUB: PLAYER 0x005a4780
// STUB: STUDIO 0x006484a0
__declspec(noinline) void Replicator::readEventInvocation(RakNet::BitStream& bitStream)
{
	STUB(0x005a4780);
}













































































































































































































































































































































































































































































































































































































// STUB: PLAYER 0x00581c10
// STUB: STUDIO 0x00623bc0
size_t Replicator::getAdjustedMtuSize() const
{
	RBXASSERT(settings().getReplicationMtuAdjust() <= 0);
	return std::max(0, settings().getReplicationMtuAdjust() + replicatorStats.rakStats.mtuSize);
}
// STUB: PLAYER 0x00581ca0
// STUB: STUDIO 0x00623c50
size_t Replicator::getPhysicsMtuSize() const {
	RBXASSERT(settings().getPhysicsMtuAdjust() <= 0);
	return std::max(0, settings().getPhysicsMtuAdjust() + replicatorStats.rakStats.mtuSize);
}

// Out of line in 2013: ServerReplicator::filterPhysics 0x00579410 calls it. ICF folds it with every
// `xor eax,eax; ret 4` body (PLAYER 0x005b8900), so it carries no marker.
FilterResult Replicator::filterPhysics(PartInstance* instance)
{
	return Accept;
}

} // namespace Network
} // namespace RBX

// At the end of the file so no 2013 assert line above it moves.
#include "Replicator.PingItem.h"
#include "GetTime.h"

DYNAMIC_FASTFLAG(DebugDisableTimeoutDisconnect)

// FUNCTION: PLAYER 0x0059cf00
// FUNCTION: STUDIO 0x00640250
void RBX::Network::Replicator::sendDataPing()
{
	RakNet::TimeMS timeStamp = RakNet::GetTimeMS();
	if ((timeStamp - replicatorStats.lastReceivedPingTime) > 120000 && !DFFlag::DebugDisableTimeoutDisconnect)
	{
		// No ping from the peer for two minutes.
		StandardOut::singleton()->printf(MESSAGE_WARNING, "Lost connection to %s, timed out\n", RakNetAddressToString(remotePlayerId).c_str());
		FASTLOGS(FLog::Network, "Lost connection to %s due timeout", RakNetAddressToString(remotePlayerId).c_str());
		disconnectionSignal(RakNetAddressToString(remotePlayerId), true);
		requestDisconnect();
	}
	else
		pendingItems.push_back(new (pingPool.get()) PingItem(this, timeStamp));
}















// Points a reference property at the instance with this id, now or when it arrives.
// STUB: PLAYER 0x005929f0
// STUB: STUDIO 0x00638dd0
void RBX::Network::Replicator::assignRef(Reflection::Property& property, RBX::Guid::Data id)
{
	shared_ptr<Instance> referencer = shared_from(static_cast<Instance*>(property.getInstance()));
	if (!referencer.get())
		return;

	const Reflection::RefPropertyDescriptor* desc = static_cast<const Reflection::RefPropertyDescriptor*>(&property.getDescriptor());
	RBXASSERT(*desc != Instance::propParent);

	Instance* instance;
	if (guidRegistry->lookupByGuid(id, instance))
	{
		shared_ptr<Instance> target = shared_from(instance);
		desc->setRefValue(referencer.get(), target.get());
	}
	else
	{
		addPendingRef(desc, referencer, id);
		if (m_unk0x2250) // 2016: streamingEnabled
			desc->setRefValue(referencer.get(), NULL);
	}
}

// FUNCTION: PLAYER 0x0058d480
bool RBX::Network::Replicator::isReplicationContainer(const Instance* instance) const
{
	return replicationContainers.find(instance) != replicationContainers.end();
}

DECOMP_SIZE_ASSERT(RBX::Network::Replicator::ReplicationData, 0x10);
DECOMP_SIZE_ASSERT(RBX::Network::Replicator::ClusterReplicationData, 0x34);
