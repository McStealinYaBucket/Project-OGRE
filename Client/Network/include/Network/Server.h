/* Network/Server.h -- October 2013, partial.
   Evidence: Server::serverIsPresent PLAYER 0x005b34f0 (assert "!testInDatamodel || serviceProvider!=NULL"
     at Server.cpp:96). Layout from Server::Server (PLAYER 0x005b4fd0) and Server::~Server (0x005b32b0),
     neither matched yet: Peer (0xac0; the ctor builds it through its base ctor 0x005b3750, the dtor
     calls Peer::~Peer 0x005b8bf0), Service's bool at 0xac0, then the members below. RTTI:
     DescribedCreatable<Server, Peer, sServer, 1 (INTERNAL_LOCAL), 0>, FactoryProduct<Server, Peer, ...>
     (vftables 0x00b1dfbc..0x00b1e02c). sServer = "NetworkServer" (setName in the ctor).
     Size 0xb78 (operator new in 0x0055b600's creator). 2016 names only where noted. */

#pragma once

#include "V8Tree/Instance.h"
#include "V8Tree/Service.h"
#include "../../Peer.h"
#include "decomp.h"
#include "Network/API.h"
#include <boost/bimap.hpp>
#include <set>
#include <vector>

namespace RBX {
	class NetworkSettings;

namespace Network {

	extern const char* const sServer;

	class Players;
	class NetworkOwnerJob;
	class PhysicsPacketCache;
	class InstancePacketCache;

	// SIZE 0xb78
	class Server
		: public DescribedCreatable<Server, Peer, sServer, Reflection::ClassDescriptor::INTERNAL_LOCAL>
		, public Service
	{
	public:
		Server();
		~Server();

		// mac: 0x87D908 (static 2016 shape carried: provider assert + find).
		static bool serverIsPresent(const Instance* context, bool testInDatamodel = true);

	protected:
		// Overrides, vftable 0x00b1e34c (STUDIO 0x00bd00fc).
		/*override*/ void onServiceProvider(ServiceProvider* oldProvider, ServiceProvider* newProvider); // +0x20
		/*override*/ bool askAddChild(const Instance* instance) const;                                    // +0x3c
		/*override*/ void onCreateRakPeer();                                                              // +0x70

		// iOS: stop(int), onItemAdded(boost::shared_ptr<RBX::Instance>).
		void stop(int blockDuration);
		void onItemAdded(shared_ptr<Instance> item);

	public:

		undefined4 m_unk0xac4;                          // 0xac4 ctor 0
		// onServiceProvider 0x005b5310: create<Players> -> 0xac8, the NetworkOwnerJob -> 0xad0, the
		// descendantAdded connection -> 0xad8, the two caches' raw pointers -> 0xae0/0xae4.
		shared_ptr<Players> players;                    // 0xac8 dtor releases +0xacc last
		shared_ptr<NetworkOwnerJob> networkOwnerJob;    // 0xad0 dtor releases +0xad4
		rbx::signals::scoped_connection itemAddedConnection; // 0xad8 dtor 0x00483de0
		bool m_unk0xadc;                                // 0xadc ctor false
		undefined m_unk0xadd[0xae0 - 0xadd];            // 0xadd not stored by the ctor
		PhysicsPacketCache* physicsPacketCache;         // 0xae0 not stored by the ctor
		InstancePacketCache* instancePacketCache;       // 0xae4 not stored by the ctor
		long m_unk0xae8;                                // 0xae8 ctor 1; the next script id (registerLegalScript)
		std::vector<int> m_unk0xaec;                    // 0xaec the ctor assigns the ints 1..17 (_Assign 0x005b20c0)
		NetworkSettings* networkSettings;               // 0xafc ctor GlobalAdvancedSettingsItem<NetworkSettings>::singleton()
		std::set<std::string> usedTickets;              // 0xb00 2016 name; set<string> by the dtor's erase 0x0040a6a0
		std::set<std::string> preusedTickets;           // 0xb0c same
		// 0xb18: iOS 10-29 instantiates bimap_core<std::string, long> for Server only (left and right
		// ordered_unique); the ctor inserts ("", id) (2016: registerLegalScript("")). Its core is at 0xb30
		// (dtor 0x005b32b0 frees the 0x38-byte header node from 0xb34).
		boost::bimap<std::string, long> m_unk0xb18;     // 0xb18 (0x54)
		// iOS EventDesc types; 2016 names and order.
		rbx::signals::signal<void(shared_ptr<Instance>, FilterResult, shared_ptr<Instance>, std::string)> dataBasicFilteredSignal;  // 0xb6c dtor 0x005b27e0
		rbx::signals::signal<void(shared_ptr<Instance>, FilterResult, shared_ptr<Instance>, std::string)> dataCustomFilteredSignal; // 0xb70
		rbx::signals::signal<void(std::string, shared_ptr<Instance>)> incommingConnectionSignal;                                     // 0xb74 ctor 0x0052e7a0, dtor 0x0053b310

	public:
		void start(int arg1, int arg2);
		void stop_reflected(int arg1);
		int getClientCount();
		int getPort() const;
		void setIsPlayerAuthenticationRequired(bool arg1);
	};

} // namespace Network
} // namespace RBX
