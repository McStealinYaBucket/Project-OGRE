#pragma once

// Network/ServerReplicator.h -- October 2013, partial (RTTI DescribedNonCreatable<ServerReplicator,
// Replicator, sServerReplicator>, vftable PLAYER 0x00b1848c / STUDIO 0x00bd7404, classDescriptor PLAYER
// 0x00525ea0). It overrides 34 slots of the Debugable-primary vftable; the ones declared below are
// written. Members start at sizeof(Replicator) (PLAYER 0x2aa8, STUDIO 0x2328) with the same layout in
// both targets (STUDIO offsets are PLAYER's - 0x780). Offsets from the ctor PLAYER 0x0057c3b0 (STUDIO
// 0x0065ad00); names are 2016's where a written function proves the use.

#include "Replicator.h"
#include "decomp.h"
#include "PropertySynchronization.h"
#include "NetworkFilter.h"
#include <boost/scoped_ptr.hpp>
#include "Util/G3DCore.h"
#include "Util/NormalId.h"

namespace RBX {
namespace Network {

extern const char* const sServerReplicator;

class ServerReplicator : public DescribedNonCreatable<ServerReplicator, Replicator, sServerReplicator, Reflection::ClassDescriptor::INTERNAL_LOCAL>
{
	typedef Replicator Super;

	PropSync::Master propSync;                // +0x00 (Base ctor 0x005becb0)
	boost::scoped_ptr<NetworkFilter> basicFilter; // +0x50 (2016 name) ctor 0; setBasicFilteringEnabled 0x00573350
	bool acceptsTerrainChanges;               // +0x54 ctor true; receiveCluster 0x005718b0
	// +0x58..+0x64: the ctor stores the Lighting service found through the Server (helper 0x0057be00,
	// adjusted to its DescribedBase) and three of its property descriptors (trie lookups); the
	// canReplicateProperty log texts name them GlobalShadows, OutdoorAmbient and Outlines.
	const Reflection::DescribedBase* m_unk0x2b00;           // +0x58
	const Reflection::PropertyDescriptor* m_unk0x2b04;      // +0x5c GlobalShadows
	const Reflection::PropertyDescriptor* m_unk0x2b08;      // +0x60 OutdoorAmbient
	const Reflection::PropertyDescriptor* m_unk0x2b0c;      // +0x64 Outlines
	std::string initialSpawnName;             // +0x68 OnReceive 0x005719b0 (log text "initialSpawnName: %s")
	undefined4 m_unk0x2b2c;                   // +0x84 ctor 0
	undefined4 m_unk0x2b30;                   // +0x88 ctor 0x005733e0
	shared_ptr<Player> remotePlayer;          // +0x8c (2016 name) installRemotePlayer 0x005722b0; find/getRemotePlayer 0x00520c90
	int remoteProtocolVersion;                // +0x94 ctor 0x12; canUseProtocolVersion 0x00571870
	undefined4 m_unk0x2b40;                   // +0x98
	bool waitingForMarker;                    // +0x9c ctor true; sendItemsPacket 0x00571a90, onSentMarker clears it

protected:
	/*override*/ bool canUseProtocolVersion(int protocolVersion) const;                 // vtable+0x9c
	/*override*/ bool sendItemsPacket();                                                // vtable+0xf8
	/*override*/ void receiveCluster(RakNet::BitStream& inBitstream, Instance* instance); // vtable+0x118
	/*override*/ void serializeSFFlags(RakNet::BitStream& outBitStream);              // vtable+0x120
	/*override*/ bool canReplicateProperty(const Reflection::ConstProperty& prop);    // vtable+0xf4
	/*override*/ void rebroadcastEvent(Reflection::EventInvocation& eventInvocation);   // vtable+0xc0
	/*override*/ FilterResult filterPhysics(PartInstance* instance);                  // vtable+0xd8
	/*override*/ void onPropertyChanged(Instance* instance, const Reflection::PropertyDescriptor* descriptor); // vtable+0xe0
	/*override*/ void dataOutStep();                                                  // vtable+0x108
	/*override*/ void onSentMarker(long id);                                          // vtable+0xf0
	/*override*/ bool checkDistributedReceive(PartInstance* part);                    // vtable+0x78
	/*override*/ bool checkDistributedSend(const PartInstance* part);                 // vtable+0x7c
	/*override*/ bool checkDistributedSendFast(const PartInstance* part);             // vtable+0x80

	/*override*/ void readItem(RakNet::BitStream& inBitstream, Item::ItemType itemType); // vtable+0x100

	// readItem's callees (PLAYER 0x00572390 2016 name; 0x00572ed0, 0x005799f0 iOS names), not written yet.
	void readClientQuotaUpdate(RakNet::BitStream& bitStream);
	void readRequestCharacter(RakNet::BitStream& bitStream);
	void processRequestCharacter(Instance* instance, RBX::Guid::Data id, unsigned int sendStats, std::string preferedSpawnName);
	void readPropAcknowledgement(RakNet::BitStream& bitStream);

public:
	// Bound as a Lua function (iOS BoundFuncDesc<ServerReplicator, void (bool), 1>; 2016 name).
	void setBasicFilteringEnabled(bool value);

protected:
	// The one virtual ServerReplicator adds (vtable+0x12c); 2013 takes the name by value (ret 0x1c).
	virtual void installRemotePlayer(std::string preferedSpawnName);

	// RakNet::PluginInterface2 (this = ServerReplicator+0x1094)
	/*override*/ RakNet::PluginReceiveResult OnReceive(RakNet::Packet* packet);

	public:
		void setBasicFilteringEnabled_reflected(bool arg1);
		void preventTerrainChanges();
	public:
		void addTopReplicationContainer(Instance* instance, bool replicateProperties, bool replicateChildren, boost::function<void (shared_ptr<Instance>)> replicationMethodFunc);
	public:	// --- 2016 members 2013 code calls (wave 25; no data, no new virtual slots) ---
		typedef std::vector<unsigned int> HashVector;
		void sendJoinStatsToInflux();
		void PlaceAuthenticationThread(int previousPlaceId, int requestedPlaceId);
		void PlaceAuthenticationThreadImpl(int previousPlaceId, int requestedPlaceId);
		void setAuthenticated(bool authenticated) {}
		//- void decodeHashItem(PmcHashContainer& netHashes, unsigned long long* securityTokens) {
//- STUB(0x7d000018);
//- }
		//- void processHashValue(const PmcHashContainer& netHashes) {
//- STUB(0x7d000017);
//- }
		void processHashValuePost(const unsigned long long* const tokens, unsigned int nonce) {}
		//- void updateHashState(PmcHashContainer& netHashes, unsigned long long* securityTokens) {
//- STUB(0x7d000016);
//- }
		//- void processRockyMccReport(const MccReport& report) {
//- STUB(0x7d000015);
//- }
		void processNetPmcResponseItem(RakNet::BitStream& inBitstream) {}
		void processRockyCallInfoItem(RakNet::BitStream& inBitstream) {}
		bool isProtectedStringEnabled();
		bool isLegalReceiveInstance(Instance* instance, Instance* parent);
		bool isLegalDeleteInstance(Instance* instance);
		bool prepareRemotePlayer(shared_ptr<Instance> instance);
		void onSentTag(int id);
		bool canSendItems()  { return true; }
		void addTopReplicationContainers(ServiceProvider* newProvider);
		FilterResult filterReceivedParent(Instance* instance, Instance* parent);
		void setPropSyncExpiration(double value)
			{
			propSync.setExpiration(RBX::Time::Interval(value));
			}
		shared_ptr<Stats> createStatsItem();
		void onServiceProvider(ServiceProvider* oldProvider, ServiceProvider* newProvider);
		bool isCloudEdit() const;
		void sendReplicatedFirstDescendants(shared_ptr<Instance> descendant);
		void readRegionRemoval(RakNet::BitStream& bitStream);
		static void installRemotePlayerSafe(weak_ptr<ServerReplicator> weakThis, const std::string preferedSpawnName);
		void sendDictionaryFormat();
		void readHashItem(RakNet::BitStream& inBitstream);
		void readRockyItem(RakNet::BitStream& inBitstream);
		static void toggleSendStatsJob(weak_ptr<ServerReplicator> weakServerReplicator, bool required, int version);
		Player* findTargetPlayer() const 
			{
			return remotePlayer.get();
			}
		Player* getRemotePlayer() const 
			{
			return remotePlayer.get();
			}
		bool isProtocolCompatible() const;
		void sendDictionaries();
		void sendTop(RakNet::RakPeerInterface *peer);
		//- const PartInstance* readPlayerSimulationRegion(Region2::WeightedPoint& weightedPoint);
		//- void readPlayerSimulationRegion(const PartInstance* playerHead, Region2::WeightedPoint& weightedPoint);
		void teachSchema();
		const RakNet::BitStream& getSchemaBitStream() const;
		const RakNet::BitStream& getApiDictionaryBitStream() const;
		static void generateSchema(const ServerReplicator* serverRep, bool force);
		static void generateApiDictionary(const ServerReplicator* serverRep, bool force);
		bool isServerReplicator() {return true;}
		//- void onPlaceAuthenticationComplete(PlaceAuthenticationState placeAuthenticationResult);
	// --- end of 2016 members ---
	};

} // namespace Network
} // namespace RBX
