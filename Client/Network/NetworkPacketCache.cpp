// Network/NetworkPacketCache.cpp -- October 2013, partial. The physics cache's asserts keep their
// 2013 lines (45, 53, 80, 85, 139, 177, 187).
#include "Network/NetworkPacketCache.h"
#include "Network/NetworkClusterPacketCache.h"
#include "BitStream.h"
#include "FastLog.h"
#include "V8DataModel/PartInstance.h"
#include "V8World/Assembly.h"
#include "V8World/Primitive.h"
#include "V8World/World.h"
#include <boost/bind.hpp>
#include <boost/thread/locks.hpp>
LOGGROUP(NetworkCache)
namespace RBX {
namespace Network {
// The encoded physics of one assembly, plain and detailed, and the world step each was written at.
class PhysicsPacketCache::CachedBitStream
{
public:
	int stepId[2];
	shared_ptr<RakNet::BitStream> bitStream[2];
	CachedBitStream() { stepId[0] = 0; stepId[1] = 0; }
};
template<class Func>
static void visitChildAssemblies(IndexedMesh* mesh, Func func)
{
	for (int i = 0; i < mesh->numChildren(); ++i)
		mesh->getTypedChild<Assembly>(i)->visitAssemblies(func);
}











// FUNCTION: PLAYER 0x005d6aa0
// FUNCTION: STUDIO 0x00667f70
void PhysicsPacketCache::insertChildAssembly(const Assembly* assembly)
{
	RBXASSERT(assembly);
	shared_ptr<CachedBitStream> cachedItem(new CachedBitStream()); streamCache.insert(std::make_pair(assembly, cachedItem));
}

// STUB: PLAYER 0x005d77d0
// STUB: STUDIO 0x00668ca0
void PhysicsPacketCache::remove(const Assembly* key)
{
	RBXASSERT(key);
	boost::unique_lock<boost::shared_mutex> lock(sharedMutex);
	visitChildAssemblies(const_cast<Assembly*>(key), boost::bind(&PhysicsPacketCache::removeChildAssembly, this, _1));
	streamCache.erase(key);
}



// FUNCTION: PLAYER 0x005d5c80
// FUNCTION: STUDIO 0x00667150
void PhysicsPacketCache::removeChildAssembly(const Assembly* assembly)
{
	RBXASSERT(assembly);
	streamCache.erase(assembly);
}

// FUNCTION: PLAYER 0x005d78b0
// FUNCTION: STUDIO 0x00668d80
bool PhysicsPacketCache::fetchIfUpToDate(const Assembly* key, RakNet::BitStream& outBitStream, bool detailed)
{
	boost::shared_lock<boost::shared_mutex> lock(sharedMutex);
	StreamCacheMap::iterator iter = streamCache.find(key);
	if (iter != streamCache.end())
	{
		CachedBitStream* cachedItem = iter->second.get();


		RBXASSERT(key->getConstAssemblyPrimitive()->getWorld());
		const int index = detailed;
		const int stepId = cachedItem->stepId[index];
		if (stepId > 0 && stepId == key->getConstAssemblyPrimitive()->getWorld()->getWorldStepId())
		{
			RBXASSERT(cachedItem->bitStream[(int)detailed]);
			RakNet::BitStream& cached = *cachedItem->bitStream[index];
			outBitStream.WriteBits(cached.GetData(), cached.GetNumberOfBitsUsed(), false);
			return true;
		}
	}
	return false;
}































// FUNCTION: PLAYER 0x005d5ce0
// FUNCTION: STUDIO 0x006671b0
bool PhysicsPacketCache::update(const Assembly* key, RakNet::BitStream& bitStream, unsigned int numBits, bool detailed)
{
	boost::upgrade_lock<boost::shared_mutex> lock(sharedMutex);
	StreamCacheMap::iterator iter = streamCache.find(key);
	if (iter != streamCache.end())
	{
		boost::upgrade_to_unique_lock<boost::shared_mutex> writeLock(lock);
		shared_ptr<CachedBitStream> cachedItem = iter->second;
		const int index = detailed;
		if (!cachedItem->bitStream[index])
			cachedItem->bitStream[index].reset(new RakNet::BitStream());
		cachedItem->bitStream[index]->Reset();
		cachedItem->bitStream[index]->Write(bitStream, numBits);
		RBXASSERT(key->getConstAssemblyPrimitive()->getWorld());
		cachedItem->stepId[index] = key->getConstAssemblyPrimitive()->getWorld()->getWorldStepId();
		return true;
	}
	return false;
}



























// FUNCTION: PLAYER 0x005d7a50
// FUNCTION: STUDIO 0x00668f20
void PhysicsPacketCache::onAddingAssembly(shared_ptr<Instance> assembly)
{
	shared_ptr<PartInstance> part = Instance::fastSharedDynamicCast<PartInstance>(assembly);
	RBXASSERT(part);
	insert(part->getPartPrimitive()->getAssembly());
}


// FUNCTION: PLAYER 0x005d7b70
// FUNCTION: STUDIO 0x00669040
void PhysicsPacketCache::onRemovedAssembly(shared_ptr<Instance> assembly)
{
	shared_ptr<PartInstance> part = Instance::fastSharedDynamicCast<PartInstance>(assembly);
	RBXASSERT(part);
	remove(part->getPartPrimitive()->getAssembly());
}

// STUB: PLAYER 0x005d75d0
// STUB: STUDIO 0x00668aa0
void PhysicsPacketCache::insert(const Assembly* key)
{
	boost::unique_lock<boost::shared_mutex> lock(sharedMutex);
	shared_ptr<CachedBitStream> cachedItem(new CachedBitStream());
	streamCache.insert(std::make_pair(key, cachedItem));
	visitChildAssemblies(const_cast<Assembly*>(key), boost::bind(&PhysicsPacketCache::insertChildAssembly, this, _1));
}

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

namespace RBX {
namespace Network {
// The encoded new-instance item of one instance, plain and for join data.
class InstancePacketCache::CachedBitStream
{
public:
	bool isDirty;
	shared_ptr<RakNet::BitStream> bitStream[2];
	rbx::signals::connection propertyChangedConnection;
	std::list<rbx::signals::connection>::iterator ancestorChangedIterator;
};

// FUNCTION: PLAYER 0x005d5f70
// FUNCTION: STUDIO 0x00667440
void InstancePacketCache::remove(const Instance* key)
{
	StreamCacheMap::iterator iter = streamCache.find(key);
	if (iter != streamCache.end())
	{
		iter->second->ancestorChangedIterator->disconnect();
		iter->second->propertyChangedConnection.disconnect();
		connections.erase(iter->second->ancestorChangedIterator);
		streamCache.erase(iter);
	}
}

// STUB: PLAYER 0x005d7db0
// STUB: STUDIO 0x00669280
bool InstancePacketCache::fetchIfUpToDate(const Instance* key, RakNet::BitStream& outBitStream, bool isJoinData)
{
	boost::shared_lock<boost::shared_mutex> lock(sharedMutex);
	StreamCacheMap::iterator iter = streamCache.find(key);
	if (iter != streamCache.end())
	{
		CachedBitStream* cachedItem = iter->second.get();
		shared_ptr<RakNet::BitStream>& stream = cachedItem->bitStream[isJoinData];
		if (stream && !cachedItem->isDirty)
		{
			RakNet::BitStream& cached = *stream;
			outBitStream.WriteBits(cached.GetData(), cached.GetNumberOfBitsUsed(), false);
			return true;
		}
	}
	return false;
}

// STUB: PLAYER 0x005d6020
// STUB: STUDIO 0x006674f0
bool InstancePacketCache::update(const Instance* key, RakNet::BitStream& bitStream, unsigned int numBits, bool isJoinData)
{
	boost::upgrade_lock<boost::shared_mutex> lock(sharedMutex);
	StreamCacheMap::iterator iter = streamCache.find(key);
	if (iter != streamCache.end())
	{
		boost::upgrade_to_unique_lock<boost::shared_mutex> writeLock(lock);
		shared_ptr<CachedBitStream> cachedItem = iter->second;
		const int index = isJoinData;
		if (!cachedItem->bitStream[index])
			cachedItem->bitStream[index].reset(new RakNet::BitStream());
		cachedItem->bitStream[index]->Reset();
		cachedItem->bitStream[index]->Write(bitStream, numBits);
		cachedItem->isDirty = false;
		return true;
	}
	return false;
}
} // namespace Network
} // namespace RBX
