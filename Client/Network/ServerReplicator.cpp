// Network/ServerReplicator.cpp -- October 2013, partial.

#include "ServerReplicator.h"
#include "V8DataModel/NetworkSettings.h"
#include "FastLog.h"
#include "BitStream.h"
#include "Util.h"
#include "Network/Players.h"
#include "Network/Player.h"
#include "V8DataModel/PartInstance.h"
#include "V8World/Mechanism.h"
#include "Replicator.StreamJob.h"
#include "Util/standardout.h"
#include "V8DataModel/Workspace.h"

// FLog::JoinSendExtraItemCount is App's (script/ScriptContext.cpp).
LOGGROUP(JoinSendExtraItemCount)
LOGGROUP(Network)

// DFLog::NetworkJoin is App's too (dynamic, kind 1; ScriptContext.obj initializer PLAYER 0x00a66270).
DYNAMIC_LOGGROUP(NetworkJoin)
DYNAMIC_FASTFLAG(PartsStreamingEnabled)

namespace RBX {
namespace Network {

// GLOBAL: PLAYER 0x00b17468
// GLOBAL: STUDIO 0x00bd6a78
const char* const sServerReplicator = "ServerReplicator";

// FUNCTION: PLAYER 0x00571870
// FUNCTION: STUDIO 0x00654010
bool ServerReplicator::canUseProtocolVersion(int protocolVersion) const
{
	return remoteProtocolVersion == 0 || protocolVersion <= remoteProtocolVersion;
}

// FUNCTION: PLAYER 0x005718b0
// FUNCTION: STUDIO 0x00654050
void ServerReplicator::receiveCluster(RakNet::BitStream& inBitstream, Instance* instance)
{
	if (acceptsTerrainChanges)
		Super::receiveCluster(inBitstream, instance);
}

// While joining (no send-buffer limit) the server sends extra item packets per step until the first
// marker goes out.
namespace {
	// 2016 PacketIds.h ID_SPAWN_NAME; 0x8f in 2013 (OnReceive 0x005719ef).
	const unsigned char ID_SPAWN_NAME = 0x8f;
}

// Clients older than the protocol that added these Lighting properties do not get them.
// FUNCTION: PLAYER 0x005718e0
// FUNCTION: STUDIO 0x00654070
bool ServerReplicator::canReplicateProperty(const Reflection::ConstProperty& prop)
{
	if (prop.getInstance() == m_unk0x2b00)
	{
		if (&prop.getDescriptor() == m_unk0x2b04)
		{
			FASTLOG1(FLog::Network, "ServerReplicator::canReplicateProperty trying to rep GlobalShadows with protocol %i", remoteProtocolVersion);
			return remoteProtocolVersion >= 10;
		}
		else if (&prop.getDescriptor() == m_unk0x2b08)
		{
			FASTLOG1(FLog::Network, "ServerReplicator::canReplicateProperty trying to rep OutdoorAmbient with protocol %i", remoteProtocolVersion);
			return remoteProtocolVersion >= 11;
		}
		else if (&prop.getDescriptor() == m_unk0x2b0c)
		{
			FASTLOG1(FLog::Network, "ServerReplicator::canReplicateProperty trying to rep Outlines with protocol %i", remoteProtocolVersion);
			return remoteProtocolVersion >= 14;
		}
	}
	return true;
}

// FUNCTION: PLAYER 0x005719b0
// FUNCTION: STUDIO 0x00654140
RakNet::PluginReceiveResult ServerReplicator::OnReceive(RakNet::Packet* packet)
{
	if (packet->systemAddress != remotePlayerId)
		return RakNet::RR_CONTINUE_PROCESSING;

	if ((unsigned char)packet->data[0] != ID_SPAWN_NAME)
		return Super::OnReceive(packet);

	RakNet::BitStream inBitstream(packet->data, packet->length, false);
	inBitstream.IgnoreBits(8);
	RBX::operator>>(inBitstream, initialSpawnName);
	FASTLOGS(DFLog::NetworkJoin, "initialSpawnName: %s", initialSpawnName);
	return RakNet::RR_STOP_PROCESSING_AND_DEALLOCATE;
}

// FUNCTION: PLAYER 0x00571a90
// FUNCTION: STUDIO 0x00654220
bool ServerReplicator::sendItemsPacket()
{
	if (!Super::sendItemsPacket())
		return false;
	if (settings().m_unk0xec == -1 && waitingForMarker)
		for (int i = 0; i < FLog::JoinSendExtraItemCount; i++)
			if (!Super::sendItemsPacket())
				return false;
	return true;
}

// The FLog::ForEachVariable visitor serializeSFFlags passes (2016 name; a file static).
// FUNCTION: PLAYER 0x00571af0
// FUNCTION: STUDIO 0x00654280
static void serializeSFFlag(const std::string& name, const std::string& value, void* context)
{
	RakNet::BitStream* bitStream = reinterpret_cast<RakNet::BitStream*>(context);
	RakNet::RakString rakName = name.c_str();
	RakNet::RakString rakValue = value.c_str();
	bitStream->Write(rakName);
	bitStream->Write(rakValue);
	FLog::SetValueFromServer(name, value);
}

// File statics (2016 names; the 2013 assert at line 244 spells the const one), inlined.
static PartInstance* getMechanismRootMovingPart(PartInstance* part)
{
	Primitive* p = Mechanism::getRootMovingPrimitive(part->getPartPrimitive());
	return PartInstance::fromPrimitive(p);
}

static const PartInstance* getConstMechanismRootMovingPart(const PartInstance* part)
{
	const Primitive* p = Mechanism::getConstRootMovingPrimitive(part->getPartPrimitive());
	return PartInstance::fromConstPrimitive(p);
}

// Accept physics from the client only for a root part it owns. The three checkDistributed*
// bodies require the original PartInstance::primitive offset (+0xb8); the App-side ownership
// and GUID fixes are in place, with Rendering's IAdornable +0x14 depth still cross-owned.
// FUNCTION: PLAYER 0x00572050
// FUNCTION: STUDIO 0x00654490
bool ServerReplicator::checkDistributedReceive(PartInstance* part)
{
	PartInstance* rootMoving = getMechanismRootMovingPart(part);
	bool isRootPart = (rootMoving == part);
	bool fromOwner = (rootMoving->getNetworkOwner() == RakNetToRbxAddress(remotePlayerId));

	return (isRootPart && fromOwner);
}

// Blank lines: the asserts below sit on their 2013 lines (231, 243, 244).














































































// 2013 tests the owner itself (no call to checkDistributedSendFast) and allows a NULL root.
// STUB: PLAYER 0x005720c0
// STUB: STUDIO 0x00654500
bool ServerReplicator::checkDistributedSend(const PartInstance* part)
{
	RBXASSERT(part);

	const PartInstance* rootMoving = getConstMechanismRootMovingPart(part);
	bool isRootPart = (rootMoving == part);
	bool toOwner = rootMoving && (rootMoving->getNetworkOwner() == RakNetToRbxAddress(remotePlayerId));
	return (isRootPart && !toOwner);
}
// assumes part is root
// STUB: PLAYER 0x00572190
// STUB: STUDIO 0x006545d0
bool ServerReplicator::checkDistributedSendFast(const PartInstance* part)
{
	RBXASSERT(part);
	RBXASSERT(getConstMechanismRootMovingPart(part) == part);

	return part->getNetworkOwner() != RakNetToRbxAddress(remotePlayerId);
}

// The first marker went out: physics replication starts, and so does streaming.
// FUNCTION: PLAYER 0x00572270
// FUNCTION: STUDIO 0x006546b0
void ServerReplicator::onSentMarker(long id)
{
	createPhysicsSender(settings().getPhysicsSendMethod());
	if (streamJob)
	{
		streamJob->sendPackets(-1);
		streamJob->setReady(true);
	}
	waitingForMarker = false;
}

// FUNCTION: PLAYER 0x005722b0
// FUNCTION: STUDIO 0x006546f0
void ServerReplicator::installRemotePlayer(std::string preferedSpawnName)
{
	remotePlayer->m_unk0x100 = RakNetToRbxAddress(remotePlayerId);
	remotePlayer->setParent(players);
	FASTLOG(FLog::Network, "ServerReplicator:InstallRemotePlayer - LoadCharacter");
	if (players->characterAutoSpawn)
		remotePlayer->loadCharacter(true, preferedSpawnName);
}

// noinline: 2013's readItem calls it out of line.
// FUNCTION: PLAYER 0x00572390
// FUNCTION: STUDIO 0x006547d0
__declspec(noinline) void ServerReplicator::readClientQuotaUpdate(RakNet::BitStream& bitStream)
{
	int diff;
	short maxRegionRadius;
	RBX::operator>>(bitStream, diff);
	RBX::operator>>(bitStream, maxRegionRadius);

	if (streamJob)
		streamJob->updateClientQuota(diff, maxRegionRadius);
}

// FUNCTION: PLAYER 0x005723d0
// FUNCTION: STUDIO 0x00654810
void ServerReplicator::processRequestCharacter(Instance* instance, RBX::Guid::Data id, unsigned int sendStats, std::string preferedSpawnName)
{
	if (settings().printInstances)
		StandardOut::singleton()->printf(MESSAGE_INFO, "Received remotePlayer %s from %s", id.readableString().c_str(),
			RakNetAddressToString(remotePlayerId).c_str());

	if (!remotePlayer)
	{
		FASTLOG(FLog::Error, "RequestCharacter - RemotePlayer is null");
		StandardOut::singleton()->printf(MESSAGE_ERROR, "RequestCharacter - RemotePlayer is null. %s", RakNetAddressToString(remotePlayerId).c_str());
		throw std::runtime_error("remotePlayer is NULL");
	}

	if (remotePlayer.get() != instance)
	{
		FASTLOG(FLog::Error, "RequestCharacter - RemotePlayer is wrong");
		throw std::runtime_error("remotePlayer is wrong");
	}

	processSendStats(sendStats);
	installRemotePlayer(preferedSpawnName);
}

// FUNCTION: PLAYER 0x00572ec0
// FUNCTION: STUDIO 0x00654e50
void ServerReplicator::rebroadcastEvent(Reflection::EventInvocation& eventInvocation)
{
	eventInvocation.replicateEvent();
}

// STUB: PLAYER 0x00572ed0
// STUB: STUDIO 0x00654e60
void ServerReplicator::readRequestCharacter(RakNet::BitStream& bitStream)
{
	unsigned int sendStats;
	RBX::operator>>(bitStream, sendStats);

	std::string spawnName;
	RBX::operator>>(bitStream, spawnName);

	Instance* instance;
	RBX::Guid::Data id;
	if (deserializeInstanceRef(bitStream, instance, id))
	{
		if (settings().printInstances)
			StandardOut::singleton()->printf(MESSAGE_INFO, "Replication: %s:%s << %s", instance->getName().c_str(),
				id.readableString().c_str(), RakNetAddressToString(remotePlayerId).c_str());
		processRequestCharacter(instance, id, sendStats, spawnName);
	}
	else
	{
		FASTLOG(FLog::Error, "RequestCharacter - could not resolve RemotePlayer");
		throw std::runtime_error(RBX::format("Couldn't resolve remotePlayer %s from %s", id.readableString().c_str(),
			RakNetAddressToString(remotePlayerId).c_str()));
	}
}

// FUNCTION: PLAYER 0x00573160
// FUNCTION: STUDIO 0x006550f0
void ServerReplicator::serializeSFFlags(RakNet::BitStream& outBitStream)
{
	outBitStream.Write(FLog::GetNumSynchronizedVariable());
	FLog::ForEachVariable(&serializeSFFlag, &outBitStream, FASTVARTYPE_SYNC);
}

// 97.6%, pairing only: ~NetworkFilter folds with another empty-body twin in our link (2013 0x00528720).
// STUB: PLAYER 0x00573350
// STUB: STUDIO 0x006551c0
void ServerReplicator::setBasicFilteringEnabled(bool value)
{
	basicFilter.reset(value ? new NetworkFilter(this) : NULL);
}

// 2016 inlines this template member in PropertySynchronization.h; 2013's copy sits in ServerReplicator.obj.
// Folded with ClientReplicator::dataOutStep in both targets.
// FUNCTION: PLAYER 0x00576990
// FUNCTION: STUDIO 0x00650b30
void ServerReplicator::dataOutStep()
{
	propSync.expireItems();
	Super::dataOutStep();
}

// FUNCTION: STUDIO 0x00656730
void ServerReplicator::onServiceProvider(ServiceProvider* oldProvider, ServiceProvider* newProvider)
{
	if (streamJob)
	{
		TaskScheduler::singleton().remove(streamJob);
		streamJob.reset();
	}
	if (newProvider)
	{
		Workspace* workspace = newProvider->find<Workspace>();
		if (!workspace)
			throw std::runtime_error("ServerReplicator unable to find workspace.");
		// Workspace::networkStreamingEnabled (+0x248) is private and has no getter here
		if (reinterpret_cast<const bool*>(workspace)[0x248] && DFFlag::PartsStreamingEnabled)
		{
			m_unk0x2250 = true;
			streamJob = shared_ptr<StreamJob>(new StreamJob(*this));
			TaskScheduler::singleton().add(streamJob);
		}
	}
	Super::onServiceProvider(oldProvider, newProvider);
}

// STUB: PLAYER 0x00579410
// STUB: STUDIO 0x006586b0
FilterResult ServerReplicator::filterPhysics(PartInstance* instance)
{
	if (Super::filterPhysics(instance) == Reject)
		return Reject;
	return propSync.onReceivedPropertyChanged(Reflection::ConstProperty(PartInstance::prop_CFrame, instance));
}

// FUNCTION: PLAYER 0x00579460
// FUNCTION: STUDIO 0x00658700
void ServerReplicator::onPropertyChanged(Instance* instance, const Reflection::PropertyDescriptor* descriptor)
{
	Super::onPropertyChanged(instance, descriptor);
	propSync.onPropertyChanged(Reflection::ConstProperty(*descriptor, instance));
}

// FUNCTION: PLAYER 0x005799f0
// FUNCTION: STUDIO 0x00658c10
void ServerReplicator::readPropAcknowledgement(RakNet::BitStream& bitStream)
{
	int version;
	RBX::operator>>(bitStream, version);

	const Reflection::PropertyDescriptor* propertyDescriptor;
	propDictionary.receive(bitStream, propertyDescriptor, true);

	Instance* instance;
	RBX::Guid::Data id;
	if (deserializeInstanceRef(bitStream, instance, id))
		propSync.onReceivedAcknowledgement(Reflection::ConstProperty(*propertyDescriptor, instance), version);
}

// FUNCTION: PLAYER 0x0057b210
// FUNCTION: STUDIO 0x00659ce0
void ServerReplicator::readItem(RakNet::BitStream& inBitstream, Item::ItemType itemType)
{
	switch (itemType)
	{
	default:
		Super::readItem(inBitstream, itemType);
		break;
	case Item::ItemTypeUpdateClientQuota:
		readClientQuotaUpdate(inBitstream);
		break;
	case Item::ItemTypeRegionRemoval:
		streamJob->readRegionRemoval(inBitstream);
		break;
	case Item::ItemTypeInstanceRemoval:
		streamJob->readInstanceRemoval(inBitstream);
		break;
	case Item::ItemTypeRequestCharacter:
		readRequestCharacter(inBitstream);
		break;
	case Item::ItemTypePropAcknowledgement:
		readPropAcknowledgement(inBitstream);
		break;
	case Item::ItemTypeRocky:
		StandardOut::singleton()->printf(MESSAGE_INFO, "Rocky item found");
		throw std::runtime_error("rocky");
	}
}

} // namespace Network
} // namespace RBX

#include "decomp.h"
// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX { namespace Network {
static Reflection::BoundFuncDesc<ServerReplicator, void(bool)> func_SetBasicFilteringEnabled(&ServerReplicator::setBasicFilteringEnabled_reflected, "SetBasicFilteringEnabled", "value", Security::RobloxPlace);
static Reflection::BoundFuncDesc<ServerReplicator, void()> func_PreventTerrainChanges(&ServerReplicator::preventTerrainChanges, "PreventTerrainChanges", Security::RobloxPlace);

void ServerReplicator::setBasicFilteringEnabled_reflected(bool arg1)
{
	STUB(0x7f0000d6);
}

// FUNCTION: PLAYER 0x005718a0
// FUNCTION: STUDIO 0x00654040
void ServerReplicator::preventTerrainChanges()
{
	acceptsTerrainChanges = false;
}
}}

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX { namespace Network {
// STUB: PLAYER 0x00574e80
// STUB: STUDIO 0x00655f80
void ServerReplicator::addTopReplicationContainer(Instance* instance, bool replicateProperties, bool replicateChildren, boost::function<void (shared_ptr<Instance>)> replicationMethodFunc)
{
	if (replicateProperties)
		replicationMethodFunc(shared_from(instance));

	Super::addTopReplicationContainer(instance, replicateProperties, replicateChildren, replicationMethodFunc);
}







}}
