// Network/NetworkPacketCache.cpp -- October 2013, partial: names, the ctors, and onServiceProvider as
// STUBs (pairing targets for Server::onServiceProvider and the create<T> templates).

#include "Network/NetworkPacketCache.h"
#include "Network/NetworkClusterPacketCache.h"
#include "FastLog.h"

LOGGROUP(NetworkCache)

namespace RBX {
namespace Network {

const char* const sPhysicsPacketCache = "PhysicsPacketCache";
const char* const sInstancePacketCache = "InstancePacketCache";
const char* const sClusterPacketCache = "ClusterPacketCache";

// FUNCTION: PLAYER 0x005d5ef0
// FUNCTION: STUDIO 0x006673c0
void InstancePacketCache::onServiceProvider(ServiceProvider* oldProvider, ServiceProvider* newProvider)
{
	if (oldProvider)
	{
		for (std::list<rbx::signals::connection>::iterator iter = connections.begin(); iter != connections.end(); ++iter)
			iter->disconnect();
		connections.clear();
		streamCache.clear();
	}
	Super::onServiceProvider(oldProvider, newProvider);
}

// FUNCTION: PLAYER 0x005d74c0
// FUNCTION: STUDIO 0x00668990
PhysicsPacketCache::PhysicsPacketCache()
{
	setName(sPhysicsPacketCache);
	FASTLOG(FLog::NetworkCache, "PhysicsPacketCache Start");
}

// The list ctor calls _Buynode (PLAYER 0x005e7920, STUDIO the shell's /GL copy 0x0049de90).
// FUNCTION: PLAYER 0x005d7cb0
// FUNCTION: STUDIO 0x00669180
InstancePacketCache::InstancePacketCache()
{
	setName(sInstancePacketCache);
}

// STUB: PLAYER 0x005d7ea0
void PhysicsPacketCache::onServiceProvider(ServiceProvider* oldProvider, ServiceProvider* newProvider)
{
	STUB(0x005d7ea0);
}

// STUB: PLAYER 0x005d97f0
void ClusterPacketCache::onServiceProvider(ServiceProvider* oldProvider, ServiceProvider* newProvider)
{
	STUB(0x005d97f0);
}

// STUB: PLAYER 0x005d98a0
void ClusterPacketCache::terrainCellChanged(const Voxel::CellChangeInfo& info)
{
	STUB(0x005d98a0);
}

// FUNCTION: PLAYER 0x005d9a10
// FUNCTION: STUDIO 0x00669e30
ClusterPacketCache::ClusterPacketCache()
{
	setName(sClusterPacketCache);
}


} // namespace Network

} // namespace RBX

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX { namespace Network {
// STUB: PLAYER 0x005d5c80
// STUB: STUDIO 0x00667150
void PhysicsPacketCache::removeChildAssembly(const Assembly* assembly)
{
	RBXASSERT(assembly);

	streamCache.erase(assembly);
}

// STUB: PLAYER 0x005d6aa0
// STUB: STUDIO 0x00667f70
void PhysicsPacketCache::insertChildAssembly(const Assembly* assembly)
{
	RBXASSERT(assembly);

	std::pair<StreamCacheMap::iterator, bool> res = streamCache.insert(std::make_pair(assembly, InnerMap()));
	RBXASSERT(res.second);
}




}}

// --- 2016 members 2013 code calls: functions ours lacked (wave 25; from the March 2016 source, STUB until the bytes agree) ---
#include "Network/NetworkPacketCache.h"
#include "v8datamodel/PhysicsService.h"
#include "v8world/World.h"
#include "v8world/Assembly.h"
#include "util/RobloxGoogleAnalytics.h"
#include "BitStream.h"
#include "Network/NetworkOwner.h"
#include "decomp.h"
namespace RBX { namespace Network {
//- PhysicsPacketCache::~PhysicsPacketCache()
//- {
//- STUB(0x7d0000bc);
//- }

//- void PhysicsPacketCache::insert(const Assembly* key)
//- {
//- STUB(0x7d000027);
//- }

//- void PhysicsPacketCache::remove(const Assembly* key)
//- {
//- STUB(0x7d000026);
//- }

//- bool PhysicsPacketCache::fetchIfUpToDate(const Assembly* key, unsigned char index, RakNet::BitStream& outBitStream)
//- {
//- STUB(0x7d000025);
//- }

//- bool PhysicsPacketCache::update(const Assembly* key, unsigned char index, RakNet::BitStream& bitStream, unsigned int startReadBitPos, unsigned int numBits)
//- {
//- STUB(0x7d00006a);
//- }

//- void PhysicsPacketCache::onAddingAssembly(shared_ptr<Instance> assembly)
//- {
//- STUB(0x7d0000bb);
//- }

//- void PhysicsPacketCache::onRemovedAssembly(shared_ptr<Instance> assembly)
//- {
//- STUB(0x7d0000ba);
//- }

//- void PhysicsPacketCache::addPart(PartInstance& part)
//- {
//- STUB(0x7d0000b9);
//- }

//- InstancePacketCache::~InstancePacketCache()
//- {
//- STUB(0x7d0000f8);
//- }

//- void InstancePacketCache::onAncestorChanged(shared_ptr<Instance> instance, shared_ptr<Instance> newParent)
//- {
//- STUB(0x7d0000b7);
//- }

//- void InstancePacketCache::insert(const Instance* key)
//- {
//- STUB(0x7d0000b6);
//- }

//- void InstancePacketCache::remove(const Instance* key)
//- {
//- STUB(0x7d0000d6);
//- }

//- bool InstancePacketCache::fetchIfUpToDate(const Instance* key, RakNet::BitStream& outBitStream, bool isJoinData)
//- {
//- STUB(0x7d0000d5);
//- }

//- bool InstancePacketCache::update(const Instance* key, RakNet::BitStream& bitStream, unsigned int numBits, bool isJoinData)
//- {
//- STUB(0x7d0000d4);
//- }
}}
// --- end of 2016 members ---
