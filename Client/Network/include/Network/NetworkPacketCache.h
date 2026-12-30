#pragma once

// Network/NetworkPacketCache.h -- October 2013, partial: the base chains, sizes and the out-of-line
// functions Server::onServiceProvider (PLAYER 0x005b5310) needs. RTTI: DescribedNonCreatable<T,
// Instance, sT> plus Service at 0x60. Sizes from Creatable<Instance>::create<T>'s operator new
// (PLAYER 0x005b2120: 0x94, 0x005b21a0: 0x98). Members from the ctors (PLAYER 0x005d74c0,
// 0x005d7cb0): the stream cache unordered_map at 0x64, boost::shared_mutex at 0x7c (its out-of-line
// ctor 0x005d5480), then two scoped_connections (Physics) or a std::list of connections (Instance;
// _Buynode 0x005e7920). Names are 2016's. No 2013 __FILE__ names this header; the path is 2016's.

#include "V8Tree/Instance.h"
#include "V8Tree/Service.h"
#include "rbx/signal.h"
#include "decomp.h"
#include <boost/unordered_map.hpp>
#include <boost/thread/shared_mutex.hpp>
#include <list>

namespace RakNet { class BitStream; }

namespace RBX {
	class Assembly;

namespace Network {

	extern const char* const sPhysicsPacketCache;
	extern const char* const sInstancePacketCache;

	// SIZE 0x94
	class PhysicsPacketCache
		: public DescribedNonCreatable<PhysicsPacketCache, Instance, sPhysicsPacketCache>
		, public Service
	{
	public:
		class CachedBitStream;
	private:
		typedef boost::unordered_map<const Assembly*, boost::shared_ptr<CachedBitStream> > StreamCacheMap;
		StreamCacheMap streamCache;                                     // 0x64
		boost::shared_mutex sharedMutex;                                // 0x7c
		rbx::signals::scoped_connection addingAssemblyConnection;       // 0x8c
		rbx::signals::scoped_connection removedAssemblyConnection;      // 0x90
	public:
		PhysicsPacketCache();
	protected:
		/*override*/ void onServiceProvider(ServiceProvider* oldProvider, ServiceProvider* newProvider);
	public:
		void removeChildAssembly(const Assembly* assembly);
		void insertChildAssembly(const Assembly* assembly);
		void insert(const Assembly* key);                               // STUDIO 0x00668aa0
		void remove(const Assembly* key);
		bool fetchIfUpToDate(const Assembly* key, RakNet::BitStream& outBitStream, bool detailed);
		bool update(const Assembly* key, RakNet::BitStream& bitStream, unsigned int numBits, bool detailed);
	private:
		void onAddingAssembly(shared_ptr<Instance> assembly);
		void onRemovedAssembly(shared_ptr<Instance> assembly);
	};

	// SIZE 0x98
	class InstancePacketCache
		: public DescribedNonCreatable<InstancePacketCache, Instance, sInstancePacketCache>
		, public Service
	{
		class CachedBitStream;
		typedef boost::unordered_map<const Instance*, boost::shared_ptr<CachedBitStream> > StreamCacheMap;
		StreamCacheMap streamCache;                                     // 0x64
		boost::shared_mutex sharedMutex;                                // 0x7c
		std::list<rbx::signals::connection> connections;                // 0x8c 2016 name; ctor _Buynode 0x005e7920
		typedef DescribedNonCreatable<InstancePacketCache, Instance, sInstancePacketCache> Super;
	public:
		InstancePacketCache();
		void remove(const Instance* key);                               // STUDIO 0x00667440
		bool fetchIfUpToDate(const Instance* key, RakNet::BitStream& outBitStream, bool isJoinData);
		bool update(const Instance* key, RakNet::BitStream& bitStream, unsigned int numBits, bool isJoinData);
	protected:
		/*override*/ void onServiceProvider(ServiceProvider* oldProvider, ServiceProvider* newProvider);
	};

} // namespace Network
} // namespace RBX
