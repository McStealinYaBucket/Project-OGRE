#pragma once

// Network/Replicator.h -- October 2013, partial. PLAYER layout from the ctor (0x005a5e70) and the
// dtor (0x005a55a0); member names are 2016's where the type and position agree, placeholders
// otherwise. The virtuals Replicator adds are not declared yet, so its vftables are incomplete.
// STUDIO (Oct 17) is a different revision (ctor STUDIO 0x0064a0f0, dtor 0x006497b0): no
// removingInstance at 0x10c4, the signal sits there instead (ctor 0x00629520, dtor 0x00639040), the
// pools follow at 0x10c8, removingInstance (0x128c) follows deserializingEventInvocation, and
// ReplicatorStats (0x7e8 there, 8-aligned) sits at 0x12a0 between defaultObjects and incomingPackets. From the pools on, STUDIO offsets are PLAYER's minus 0xf6c up to
// defaultObjects and minus 0xf7c from incomingPackets on. SIZE 0x2328 (STUDIO).

#include "V8DataModel/DataModelJob.h"
#include "decomp.h"
#include "V8Tree/Instance.h"
#include "Streaming.h"
#include "PluginInterface2.h"
#include "Util/IMetric.h"
#include "Voxel/CellChangeListener.h"
#include "ConcurrentRakPeer.h"
#include "ReplicatorStats.h"
#include "ClusterUpdateBuffer.h"
#include "Item.h"
#include "Network/API.h"
#include "V8DataModel/NetworkSettings.h"
#include "rbx/threadsafe.h"
#include "rbx/memory.h"
#include "rbx/signal.h"
#include <boost/unordered_map.hpp>
#include <boost/unordered_set.hpp>
#include <boost/pool/pool_alloc.hpp>
#include <boost/scoped_ptr.hpp>
#include <map>
#include <queue>
#include <vector>
#include <stdexcept>
#include "Util/G3DCore.h"
#include "Util/NormalId.h"

namespace RBX {
	class NetworkSettings;
	class PartInstance;
	namespace Reflection { class EventInvocation; }

namespace Network {

// IdSerializer (Replicator's base) is declared in Streaming.h.

extern const char* const sReplicator;

class Players;
class Player;
class Marker;
class InstancePacketCache;
class PhysicsSender;
class PhysicsReceiver;
class ClusterPacketCache;

// The base of Replicator's jobs (RTTI: ReplicatorJob : DataModelJob). Its members (2016: a
// weak_ptr<Replicator>) are not proven yet; the ctor (PingJob() PLAYER 0x00598c90) is not written.
class ReplicatorJob : public DataModelJob
{
protected:
	shared_ptr<Replicator> replicator;                 // 0x218 ProcessPacketsJob::sleepTime 0x00598f20
	ReplicatorJob(const char* name, Replicator& replicator, TaskType taskType);
	static bool canSendPacket(shared_ptr<Replicator>& replicator, PacketPriority packetPriority); // iOS name, PLAYER 0x00585ae0
};

// RTTI: DescribedNonCreatable<Replicator, IdSerializer, sReplicator, 1 (INTERNAL_LOCAL)> (classDescriptor
// PLAYER 0x00525e20, its ctor 0x005a5510), then RakNet::PluginInterface2 at 0x1094, IMetric 0x10a0
// (novtable: only Replicator's vftable is stored there) and CellChangeListener 0x10a4.
// SIZE 0x2aa8 (PLAYER)
class Replicator
	: public DescribedNonCreatable<Replicator, IdSerializer, sReplicator, Reflection::ClassDescriptor::INTERNAL_LOCAL>
	, public RakNet::PluginInterface2
	, public IMetric
	, public Voxel::CellChangeListener
{
public:
	class StatsItem;
	class NewInstanceItem;
	class JoinDataItem;
	class DeleteInstanceItem;
	class EventInvocationItem;
	class ChangePropertyItem;
	class ReferencePropertyChangedItem;
	class PingJob;
	class PingBackItem;
	class PingItem;
	class MarkerItem;
	class SendDataJob;
	class SendClusterJob;
	class ProcessPacketsJob;
	class StreamJob;
	class ItemSender;
	class Stats;

	// ~ReplicationData is out of line (PLAYER 0x005837d0): shared_ptr at 0x00, the connection's
	// weak islot pointer at 0x08. SIZE 0x10 (ClusterReplicationData's ctor puts updateBuffer at 0x10).
	struct ReplicationData
	{
		shared_ptr<Instance> instance;                     // 0x00
		rbx::signals::connection connection;               // 0x08
		bool deleteOnDisconnect;                           // 0x0c
		bool replicateChildren : 1;                        // 0x0d bit 0
		bool listenToChanges : 1;                          // 0x0d bit 1
	};

	// SIZE 0x34. Ctor out of line (PLAYER 0x005a0090): zeroes the ReplicationData words, calls
	// ClusterUpdateBuffer() on +0x10, constructs m_unk0x28, then its body clears both bit-fields and the
	// bytes at +0x0c and +0x30. The dtor is inline in ~Replicator.
	struct ClusterReplicationData
	{
		ClusterReplicationData();

		ReplicationData data;                              // 0x00 placeholder name
		ClusterUpdateBuffer updateBuffer;                  // 0x10
		// An 8-byte member with an inline ctor: +4 zeroed in its init list, then +0 = 0x1000000 in its body
		// (that order, then the outer body's stores, is what the 2013 ctor 0x005a0090 shows; plain ints in
		// either the init list or the body schedule the bit-field store first). Type and names unknown.
		struct Unk0x28
		{
			undefined4 m_unk0x00;                          // 0x00 ctor body 0x1000000
			undefined4 m_unk0x04;                          // 0x04 ctor init list 0
			Unk0x28() : m_unk0x04(0) { m_unk0x00 = 0x1000000; }
		};
		Unk0x28 m_unk0x28;                                 // 0x28
		bool readyToSendChunks;                            // 0x30
	public:	// --- 2016 members 2013 code calls (wave 25; no data, no new virtual slots) ---
		bool hasDataToSend()
			{
	STUB(0x7d000009);
	return bool();
}
	// --- end of 2016 members ---
	};

	Replicator(RakNet::SystemAddress remotePlayerId, boost::shared_ptr<ConcurrentRakPeer> rakPeer,
		NetworkSettings* networkSettings, bool clusterDebounceEnabled);
	~Replicator();

	// iOS: onStatisticsChanged(RBX::Network::ConcurrentRakPeerStats const&); bound in the ctor.
	void onStatisticsChanged(const ConcurrentRakPeerStats& stats);

	/*override*/ double getMetricValue(const std::string& metric) const;

	// iOS: both const. max(0, mtu + adjust), asserts at Replicator.cpp 3418/3424.
	size_t getAdjustedMtuSize() const;
	size_t getPhysicsMtuSize() const;

	const NetworkSettings& settings() const { return *networkSettings; }

	// STUDIO 0x00622510; PhysicsSender::Job samples it.
	ReplicatorStats::PhysicsSenderStats& physicsSenderStats();

	// PLAYER 0x0059cf00 / STUDIO 0x00640250.
	void sendDataPing();

	// Bound as "DisableProcessPackets" (BoundFuncDesc initializer PLAYER 0x00a61a20).
	void disableProcessPackets();

	std::string getRakStatsString(int verbosityLevel);

	size_t incomingPacketsCount() const { return incomingPackets.size(); }

	// Inline in 2013 (getRakStatsString 0x00583a60, dataOutStep 0x0059c060); 2016 name.
	const RakNet::RakNetStatistics* getRakNetStats() const { return rakPeer ? &replicatorStats.rakStats.rakStats : NULL; }

	friend class PhysicsSender; // canSend STUDIO 0x00676490
	friend class Players; // disconnectPlayer calls findTargetPlayer (STUDIO 0x005cd4d0)
	// iOS: requestDisconnect() (no reason in 2013): submits scheduledRemove as a DataModel write task.
	void requestDisconnect();

	// iOS names; out of line in 2013 (PLAYER 0x0058d3d0 / 0x0058d430, filterChangedProperty calls both).
	bool isSerializePending(const Instance* instance) const;
	bool isPropertyChangedPending(const Reflection::ConstProperty& prop) const;
	// PLAYER 0x00591bc0 (iOS name), not written yet.
	void onParentChanged(shared_ptr<Instance> instance);

protected:
	/*override*/ void onServiceProvider(ServiceProvider* oldProvider, ServiceProvider* newProvider);
	/*override*/ void setRefValue(WaitItem& wi, Instance* instance);

	// The virtuals Replicator adds, in 2013 slot order: the Debugable-primary vftable (NonFactoryProduct
	// 0x00b17a74, ServerReplicator 0x00b1848c) has them at slots 30..74 (vtable+0x78..+0x128). Names and
	// order from the iOS 10-29 vftable (_ZTVN3RBX7Network10ReplicatorE: its slots 36..86, less the
	// PluginInterface2/IMetric/CellChangeListener overriders Itanium repeats there); pure slots (_purecall
	// 0x009ef960) are named from the ServerReplicator/ClientReplicator vftables. Return types from 2016,
	// checked against the trivial 2013 bodies (mov al,1 / xor eax,eax and their ret sizes).
	virtual bool checkDistributedReceive(PartInstance* part) = 0;                      // vtable+0x78
	virtual bool checkDistributedSend(const PartInstance* part) = 0;                   // vtable+0x7c
	virtual bool checkDistributedSendFast(const PartInstance* part) = 0;               // vtable+0x80
	virtual void setPropSyncExpiration(double value) = 0;                              // vtable+0x84
	virtual Player* findTargetPlayer() const = 0;                                      // vtable+0x88
	virtual Player* getRemotePlayer() const = 0;                                       // vtable+0x8c
	virtual void requestCharacter() { throw std::runtime_error(""); }                // vtable+0x90 (folded copy 0x005206d0)
	virtual void requestInstances() { throw std::runtime_error(""); }                // vtable+0x94
	virtual void postProcessPacket() {}                                                // vtable+0x98
	virtual bool canUseProtocolVersion(int replicationProtocolVersion) const = 0;      // vtable+0x9c
	virtual bool isProtectedStringEnabled() = 0;                                       // vtable+0xa0
	virtual bool isLegalReceiveInstance(Instance* instance, Instance* parent) { return true; } // vtable+0xa4
	virtual bool isLegalDeleteInstance(Instance* instance) { return true; }           // vtable+0xa8
	virtual bool isLegalReceiveEvent(Instance* instance, const Reflection::EventDescriptor& desc) { return true; } // vtable+0xac
	virtual bool isLegalReceiveProperty(Instance* instance, const Reflection::PropertyDescriptor& desc) { return true; } // vtable+0xb0
	virtual bool isLegalSendProperty(Instance* instance, const Reflection::PropertyDescriptor& desc) = 0; // vtable+0xb4
	virtual bool isLegalSendInstance(const Instance* instance) { return true; }       // vtable+0xb8
	virtual bool shouldDelayAddingToWorld(shared_ptr<Instance> instance) { return false; } // vtable+0xbc (copy 0x00572a80)
	virtual void rebroadcastEvent(Reflection::EventInvocation& eventInvocation) {}     // vtable+0xc0
	virtual void readChangedProperty(RakNet::BitStream& bitStream, Reflection::Property prop); // vtable+0xc4
	virtual void writeChangedProperty(const Instance* instance, const Reflection::PropertyDescriptor& desc,
		RakNet::BitStream& outBitStream);                                              // vtable+0xc8
	virtual void writeChangedRefProperty(const Instance* instance, const Reflection::RefPropertyDescriptor& desc,
		const Guid::Data& id, RakNet::BitStream& outBitStream);                       // vtable+0xcc
	virtual FilterResult filterReceivedChangedProperty(Instance* instance, const Reflection::PropertyDescriptor& desc) { return Accept; } // vtable+0xd0
	virtual FilterResult filterReceivedParent(Instance* instance, Instance* parent) { return Accept; } // vtable+0xd4
	virtual FilterResult filterPhysics(PartInstance* instance);                        // vtable+0xd8 out of line: ServerReplicator::filterPhysics calls it
	virtual FilterResult filterChangedProperty(Instance* instance, const Reflection::PropertyDescriptor& desc); // vtable+0xdc
	virtual void onPropertyChanged(Instance* instance, const Reflection::PropertyDescriptor* descriptor); // vtable+0xe0
	virtual shared_ptr<Stats> createStatsItem() = 0;                                   // vtable+0xe4
	virtual void processPacket(RakNet::Packet* packet);                                // vtable+0xe8
	virtual bool wantReplicate(const Instance* source) const;                          // vtable+0xec
	virtual void onSentMarker(long id) {}                                              // vtable+0xf0
	virtual bool canReplicateProperty(const Reflection::ConstProperty& prop) { return true; } // vtable+0xf4
	virtual bool sendItemsPacket();                                                    // vtable+0xf8
	virtual bool sendClusterPacket();                                                  // vtable+0xfc
	virtual void readItem(RakNet::BitStream& inBitstream, Item::ItemType itemType);    // vtable+0x100
	virtual void addTopReplicationContainer(Instance* instance, bool replicateProperties, bool replicateChildren,
		boost::function<void(shared_ptr<Instance>)> replicationFilter);                // vtable+0x104
	virtual void dataOutStep();                                                        // vtable+0x108
	virtual void processSendStats(unsigned int sendStats) {}                           // vtable+0x10c
	virtual void serializePropertyValue(const Reflection::ConstProperty& property, RakNet::BitStream& outBitstream,
		bool useDictionary);                                                           // vtable+0x110
	virtual void deserializePropertyValue(RakNet::BitStream& inBitstream, Reflection::Property property,
		bool useDictionary);                                                           // vtable+0x114
	virtual void receiveCluster(RakNet::BitStream& inBitstream, Instance* instance);   // vtable+0x118
	virtual bool canSendItems() = 0;                                                   // vtable+0x11c
	virtual void serializeSFFlags(RakNet::BitStream& outBitStream) {}                  // vtable+0x120
	virtual void deserializeSFFlags(RakNet::BitStream& inBitStream) {}                 // vtable+0x124
	virtual bool remoteDeleteOnDisconnect(const Instance* instance) const;             // vtable+0x128 0x0059cd20

	// iOS name; PLAYER 0x0058b260 / STUDIO 0x0062f8d0, not written yet (ServerReplicator::onSentMarker calls it).
	void createPhysicsSender(NetworkSettings::PhysicsSendMethod method);

	// RakNet::PluginInterface2 (this = Replicator+0x1094). OnReceive: PLAYER 0x0059d0e0, not written yet.
	/*override*/ RakNet::PluginReceiveResult OnReceive(RakNet::Packet* packet);
	// Counts split/unsplit sends.
	/*override*/ void OnInternalPacket(RakNet::InternalPacket* internalPacket, unsigned frameNumber,
		RakNet::SystemAddress remoteSystemAddress, RakNet::TimeMS time, int isSend);

	// readItem's callees (iOS names; PLAYER 0x005925e0, 0x005a16d0, 0x005922c0, 0x0059f4f0, 0x0058d4d0,
	// 0x005a4780, 0x005a20a0), not written yet.
	// Declared after the virtuals: VC9 puts an overloaded virtual's slot at the name's first declaration,
	// so the non-virtual readChangedProperty overload above them moved every slot from +0x78 on.
	// readJoinData returns a value in eax (2016: unsigned int).
	void readInstanceDelete(RakNet::BitStream& bitStream);
	void readInstanceNew(RakNet::BitStream& bitStream, bool isJoinData);
	void readChangedProperty(RakNet::BitStream& bitStream);
	void readMarker(RakNet::BitStream& bitStream);
	void readDataPing(RakNet::BitStream& bitStream);
	void readEventInvocation(RakNet::BitStream& bitStream);
	unsigned int readJoinData(RakNet::BitStream& bitStream);
	SharedStringDictionary& getSharedPropertyDictionary(const Reflection::PropertyDescriptor& descriptor);
	SharedStringProtectedDictionary& getSharedPropertyProtectedDictionary(const Reflection::PropertyDescriptor& descriptor);
	SharedStringDictionary& getSharedEventDictionary(const Reflection::EventDescriptor& descriptor);
	void assignRef(Reflection::Property& property, RBX::Guid::Data id);     // iOS name, PLAYER 0x005929f0
	static void RemoteCheatHelper(weak_ptr<DataModel> weakDataModel);
	bool isReplicationContainer(const Instance* instance) const;            // 2016 name, PLAYER 0x0058d480
	bool isInitialDataSent();                                               // 2016 name, PLAYER 0x00581b20
	void serializeEventInvocation(const Reflection::EventInvocation& eventInvocation, RakNet::BitStream& outBitStream); // iOS name, PLAYER 0x005a3980
	// 2013 writes the decompressed bytes into a caller-owned string.
	static void decompressBitStream(RakNet::BitStream& inCompressedBitStream, std::string& outUncompressedData);
public:

protected:
	boost::shared_ptr<ConcurrentRakPeer> rakPeer;          // 0x10a8
	const RakNet::SystemAddress remotePlayerId;            // 0x10b0
#ifndef OGRE_TARGET_STUDIO
	Instance* removingInstance;                            // 0x10c4
	ReplicatorStats replicatorStats;                       // 0x10c8
#endif

public:
	// 2016 declares a disconnectionSignal here; this signal's signature is unproven (2016's).
	rbx::signal<void(std::string, bool)> disconnectionSignal; // 0x2030 ctor 0x005862e0, dtor 0x00592c60 (STUDIO 0x10c4)

protected:
	// Item pools; ~AutoMemPool is inline (purge_memory 0x004128e0, then delete).
	boost::scoped_ptr<AutoMemPool> newInstancePool;        // 0x2034
	boost::scoped_ptr<AutoMemPool> deleteInstancePool;     // 0x2038
	boost::scoped_ptr<AutoMemPool> changePropertyPool;     // 0x203c
	boost::scoped_ptr<AutoMemPool> eventInvocationPool;    // 0x2040
	boost::scoped_ptr<AutoMemPool> pingPool;               // 0x2044
	boost::scoped_ptr<AutoMemPool> pingBackPool;           // 0x2048
	boost::scoped_ptr<AutoMemPool> referencePropertyChangedPool; // 0x204c

	DescriptorDictionary<Reflection::ClassDescriptor> classDictionary;    // 0x2050
	DescriptorDictionary<Reflection::PropertyDescriptor> propDictionary;  // 0x2078
	DescriptorDictionary<Reflection::EventDescriptor> eventDictionary;    // 0x20a0
	DescriptorDictionary<Reflection::Type> typeDictionary;                // 0x20c8

	typedef boost::unordered_map<const Instance*, ReplicationData> RepConts;
	RepConts replicationContainers;                        // 0x20f0 (size at 0x20f8: dtor assert line 348)

	undefined4 m_unk0x2108;                                // 0x2108 2016: megaClusterInstance
	ClusterReplicationData clusterReplicationData;         // 0x210c

	const bool clusterDebounceEnabled;                     // 0x2140
	bool clusterDebounce;                                  // 0x2141
	bool isClusterSpotted;                                 // 0x2142
	bool isOkToSendClusters;                               // 0x2143
	unsigned int approximateSizeOfPendingClusterDeltas;    // 0x2144

	shared_ptr<InstancePacketCache> instancePacketCache;   // 0x2148
	shared_ptr<ClusterPacketCache> clusterPacketCache;     // 0x2150

	// 2013 keeps the top replication containers in a vector (dtor: delete [0x215c], zero three words).
	std::vector<Instance*> topReplicationContainers;       // 0x2158

	Players* players;                                      // 0x2168

	// Five shared_ptrs; only processPacketsJob is placed (getMetricValue 0x00581d50 reads it).
	// 2016 has physicsReceiver, sendDataJob, pingJob, processPacketsJob and streamJob here.
	shared_ptr<void> m_unk0x216c;                          // 0x216c pointee unproven
	shared_ptr<void> m_unk0x2174;                          // 0x2174 pointee unproven
	shared_ptr<ProcessPacketsJob> processPacketsJob;       // 0x217c
	shared_ptr<StreamJob> streamJob;                       // 0x2184 (2016 name) ServerReplicator::readItem 0x0057b210, onSentMarker 0x00572270
	shared_ptr<void> m_unk0x218c;                          // 0x218c pointee unproven

	ItemQueue pendingItems;                                // 0x2194

	typedef boost::unordered_set<Reflection::ConstProperty, boost::hash<Reflection::ConstProperty>,
		std::equal_to<Reflection::ConstProperty>, boost::fast_pool_allocator<Reflection::ConstProperty> > PendingPropertyChanges;
	PendingPropertyChanges pendingChangedPropertyItems;    // 0x21a4

	typedef boost::unordered_set<const Instance*> PendingInstances;
	mutable RBX::mutex pendingInstancesMutex;              // 0x21bc
	PendingInstances pendingNewInstances;                  // 0x21d4
	const Instance* serializingInstance;                   // 0x21ec

	const Reflection::Property* deserializingProperty;     // 0x21f0
	const Reflection::EventInvocation* deserializingEventInvocation; // 0x21f4
#ifdef OGRE_TARGET_STUDIO
	Instance* removingInstance;                            // STUDIO 0x128c, zeroed by the ctor; filterChangedProperty 0x00638330 compares it
#endif

	typedef std::map<const RBX::Name*, shared_ptr<Instance> > DefaultObjects;
	DefaultObjects defaultObjects;                         // 0x21f8
#ifdef OGRE_TARGET_STUDIO
	ReplicatorStats replicatorStats;                       // STUDIO 0x12a0 (ctor 0x00681bd0, dtor 0x0062d510)
#endif

	rbx::timestamped_safe_queue<RakNet::Packet*> incomingPackets; // 0x2204

	bool processAllPacketsPerStep;                         // 0x2228

	std::queue<shared_ptr<Marker> > incomingMarkers;       // 0x222c

	NetworkSettings* networkSettings;                      // 0x224c

	bool m_unk0x2250;                                      // 0x2250
	shared_ptr<PhysicsSender> physicsSender;               // 0x2254 createPhysicsSender STUDIO 0x0062f8d0
	shared_ptr<PhysicsReceiver> physicsReceiver;           // 0x225c createPhysicsReceiver STUDIO 0x0062f590
	shared_ptr<void> m_unk0x2264;                          // 0x2264 pointee unproven

	// Per-descriptor string dictionaries, made on first use (2016 names; getSharedPropertyProtectedDictionary 0x005a3740).
	typedef std::map<const Reflection::PropertyDescriptor*, shared_ptr<SharedStringDictionary> > PropertyStrings;
	PropertyStrings strings;                                      // 0x226c
	typedef std::map<const Reflection::PropertyDescriptor*, shared_ptr<SharedStringProtectedDictionary> > PropertyProtectedStrings;
	PropertyProtectedStrings protectedStrings;                    // 0x2278
	typedef std::map<const Reflection::EventDescriptor*, shared_ptr<SharedStringDictionary> > EventStrings;
	EventStrings eventStrings;                                    // 0x2284

	SharedDictionary<RBX::SystemAddress> systemAddressDictionary; // 0x2290

	rbx::signals::scoped_connection m_unk0x2aa0;           // 0x2aa0

	public:	// --- 2016 members 2013 code calls (wave 25; no data, no new virtual slots) ---
		//testing
			enum PropertyCacheType
			{
			PropertyCacheType_All,
			PropertyCacheType_NonCacheable,
			PropertyCacheType_Cacheable
			};
		enum DisconnectReason
			{
			DisconnectReason_BadHash,
			DisconnectReason_SecurityKeyMismatch,
			DisconnectReason_ProtocolMismatch,
			DisconnectReason_ReceivePacketError,
			DisconnectReason_ReceivePacketStreamError,
			DisconnectReason_SendPacketError,
			DisconnectReason_IllegalTeleport,
			DisconnectReason_DuplicatePlayer,
			DisconnectReason_DuplicateTicket,
			DisconnectReason_TimeOut,
			DisconnectReason_LuaKick,
			DisconnectReason_OnRemoteSysStats,
			DisconnectReason_HashTimeOut,
			DisconnectReason_CloudEditKick
			};
		//- void readPlayerSimulationRegion(const PartInstance* playerHead, Region2::WeightedPoint& weightedPoint){
//- STUB(0x7d000008);
//- }
		double incomingPacketsCountHeadWaitTimeSec(const RBX::Time& timeNow);
		void requestDisconnectWithSignal(DisconnectReason reason);
		unsigned int getApproximateSizeOfPendingClusterDeltas() const { return approximateSizeOfPendingClusterDeltas; }
		void enableProcessPackets();
		double getRakOffsetTime() {
	STUB(0x7d000007);
	return double();
}
		shared_ptr<Instance> getPlayer();
		bool isInstanceAChildOfClientsCharacterModel(const Instance* testInstance) const;
		bool UsesReliabilityLayer(void) const {return true;}
		const RBX::Name& getClassName() const {
			return Name::getNullName();
			}
		int getPort() const;
		std::string getIpAddress() const;
		shared_ptr<Instance> sendMarker();
		void closeConnection();
		bool processNextIncomingPacket();
		//- ReplicatorStats::PhysicsSenderStats& physicsSenderStats();
		int getBufferCountAvailable(int bufferLimit, PacketPriority priority);
		std::string getMetric(const std::string& metric) const;
		void addTopReplicationContainers(ServiceProvider* newProvider);
		static bool isTopContainer(const Instance* instance);
		bool isInStreamedRegions(const Extents& ext) const;
		bool isAreaInStreamedRadius(const Vector3& center, float radius) const;
		bool isStreamingEnabled() const { return m_unk0x2250; }
		bool isProtocolCompatible() const {return true;}
		static void teachDictionaries(const Replicator* rep, RakNet::BitStream& bitStream, bool teachSchema, bool toBeCompressed);
		void sendDictionaries();
		bool isServerReplicator() {return false;}
		void sendDisconnectionSignal(std::string peer, bool lostConnection);
		Time getSendQueueHeadTime() const { return pendingItems.head_time(); }
		RBX::Time remoteRaknetTimeToLocalRbxTime(const RemoteTime& time);
		RBX::Time raknetTimeToRbxTime(const RakNet::Time& time);
		RakNet::Time rbxTimeToRakNetTime(const RBX::Time& time);
		// An ordered list of the top-most replication containers
			typedef std::list<Instance*> TopReplConts;
		// Instances whose children should be replicated
			typedef boost::unordered_map<const Reflection::ClassDescriptor*, TopReplConts::iterator> TopReplContsMap;
		void pushIncomingPacket(RakNet::Packet* packet);
		void clearIncomingPackets();
		bool canReplicateInstance(Instance* instance, int replicationProtocolVersion);
		void learnDictionaries(RakNet::BitStream& rawBitStream, bool compressed, bool learnSchema);
		bool prepareRemotePlayer(shared_ptr<Instance> instance) { return false; }
		bool checkRemotePlayer() { return true; }
		//- void processDeserializedPacket(const DeserializedPacket& deserializedPacket);
		static void closeReplicationItem(ReplicationData& item);
		bool disconnectReplicationData(shared_ptr<Instance> instance);
		void onCombinedSignal(ReplicationData* replicationData, Instance::CombinedSignalType type, const ICombinedSignalData* genericData);
		void onChildAdded(shared_ptr<Instance> child, boost::function<void (shared_ptr<Instance>)> replicationMethodFunc);
		void onTerrainParentChanged(shared_ptr<Instance> instance, shared_ptr<Instance> parent);
		void terrainCellChanged(const Voxel::CellChangeInfo& info);
		//- void onTerrainRegionChanged(const Voxel2::Region& region);
		const Instance* getDefault(const RBX::Name& className);
		void onSentTag(int tag) {}
		void createPhysicsReceiver(NetworkSettings::PhysicsReceiveMethod method, bool isServer);
		//- void readPropertiesFromValueArray(const std::vector<PropValuePair>& propValueArray, Instance* instance);
		//- void readProperties(RakNet::BitStream& inBitstream, Instance* instance, PropertyCacheType cacheType, bool useDictionary, bool preventBounceBack = true, std::vector<PropValuePair>* valueArray = NULL);
		void writeProperties(const Instance* instance, RakNet::BitStream& outBitstream, PropertyCacheType cacheType, bool useDictionary);
		int sendItems(ItemSender& sender, ItemQueue& itemQueue);
		//- void sendClusterChunk(const StreamRegion::Id &regionId);
		//- shared_ptr<DeserializedItem> deserializeItem(RakNet::BitStream& inBitstream, Item::ItemType itemType);
		void processHashStats(unsigned int hashStats) {}
		void checkPingItemTime() {}
		ReplicationData& addReplicationData(shared_ptr<Instance> instance, bool listenToChanges, bool replicateChildren);
		void sendClusterContent(shared_ptr<RakNet::BitStream>& bitStream, ClusterUpdateBuffer& container, unsigned maxBytesSend);
		//- void sendClusterContent(shared_ptr<RakNet::BitStream>& bitStream, ClusterChunksIterator& container, unsigned maxBytesSend);
		//- void sendClusterContent(shared_ptr<RakNet::BitStream>& bitStream, OneQuarterClusterChunkCellIterator &container);
		static void RemoteCheatHelper2(weak_ptr<RBX::DataModel> weakDataModel);
		bool deserializeValue(RakNet::BitStream& inBitStream, const Reflection::Type& type,	Reflection::Variant& value);
		//- unsigned int readJoinDataItem(DeserializedJoinDataItem* item);
		bool isClassRemoved(const Instance* instance) {return false;}
		bool isPropertyRemoved(const Instance* instance, const Name& propertyName) {return false;}
		bool isEventRemoved(const Instance* instance, const Name& eventName) {return false;}
		bool isPropertyCacheable(const Reflection::Type& type);
		bool isPropertyCacheable(const Reflection::Type* type, bool isEnum);
		//- bool ProcessOutdatedProperties(RakNet::BitStream& inBitstream, Instance* instance, PropertyCacheType cacheType, bool useDictionary, bool preventBounceBack, std::vector<PropValuePair>* valueArray) {
//- STUB(0x7d000005);
//- return bool();
//- }
		bool ProcessOutdatedEnumSerialization(const Reflection::Type& type, const Reflection::Variant& value, RakNet::BitStream& outBitStream) {return false;}
		bool ProcessOutdatedEnumDeserialization(RakNet::BitStream& inBitStream, const Reflection::Type& type, Reflection::Variant& value) {return false;}
		static void compressBitStream(const RakNet::BitStream& inUncompressedBitStream, RakNet::BitStream& outCompressedBitStream, uint8_t compressRatio);
		void enableDeserializePacketThread();
		//- typedef std::map<const Reflection::PropertyDescriptor*, shared_ptr<SharedBinaryStringDictionary> > PropertyBinaryStrings;
		bool removeFromPendingNewInstances(const Instance* instance);
		//- void createStatsItems(RBX::Stats::StatsService* stats);
		//- void updateStatsItem(RBX::Stats::StatsService* stats);
		void clusterOutStep();
		bool serializeValue(const Reflection::Type& type, const Reflection::Variant& value, RakNet::BitStream& outBitStream);
		void serializeVariant(const Reflection::Variant& value, RakNet::BitStream& outBitStream);
		void deserializeVariant(RakNet::BitStream& inBitStream, Reflection::Variant& value);
		void deserializeEventInvocation(RakNet::BitStream& inBitStream, Reflection::EventInvocation& eventInvocation, bool resolveRefTypes = true);
		void addToPendingItemsList(shared_ptr<Instance> instance);
		void sendFilteredChatMessage(const RakNet::SystemAddress &systemAddress, const shared_ptr<RakNet::BitStream> &data,	const shared_ptr<Instance> sourceInstance, const std::string &blacklist, const std::string &whitelist);
		void writeInstance(shared_ptr<Instance> instance, RakNet::BitStream* outBitstream);
		void receiveData(RakNet::BitStream& bitStream);
		void receiveData(RakNet::Packet *packet);
		//- void readInstanceNewItem(DeserializedNewInstanceItem* item, bool isJoinData);
		//- void readInstanceDeleteItem(DeserializedDeleteInstanceItem* item);
		void deleteInstanceById(Guid::Data id);
		//- void readChangedPropertyItem(DeserializedChangePropertyItem* item);
		//- void readMarkerItem(DeserializedMarkerItem* item);
		void processMarker(int id);
		//- void readDataPingItem(DeserializedPingItem* item);
		void processDataPing(bool isPingBack, RakNet::Time timeStamp);
		//- void readEventInvocationItem(DeserializedEventInvocationItem* item);
		void sendNetPmcChallenge() {}
		bool shouldStreamingHandleOnAddedForChild(shared_ptr<const Instance> child);
		bool isHighPriorityInstance(const Instance* instance);
		void assignParent(Instance* instance, Instance* parent);
		void disconnectClusterReplicationData();
		void deserializePacketsThreadImpl();
		//- void deserializeData(RakNet::BitStream& inBitstream, std::vector<shared_ptr<DeserializedItem> >& items);
		void logPacketError(RakNet::Packet* packet, const std::string& type, const std::string& message);
	// --- end of 2016 members ---
};

} // namespace Network
} // namespace RBX
