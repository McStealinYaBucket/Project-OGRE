/* Network/Server.cpp — October 2013 (presence gate; shell otherwise).
   TODO: full decompile (replication server machinery). */

#include "stdafx.h"

#include "Network/Server.h"
#include "ServerReplicator.h"
#include "Replicator.h"
#include <algorithm>
#include "ConcurrentRakPeer.h"
#include "RakPeerInterface.h"
#include "V8DataModel/NetworkSettings.h"
#include "V8DataModel/DataModel.h"
#include "Network/Players.h"
#include "Network/NetworkPacketCache.h"
#include "Network/NetworkClusterPacketCache.h"
#include "NetworkOwnerJob.h"
#include <boost/bind.hpp>
#include "security/SecurityContext.h"
#include "FastLog.h"

LOGGROUP(Network)

namespace RBX { namespace Network { extern std::string versionB; } }

// FFlag::DebugLocalRccServerConnection is defined in App's FastLogSettings.cpp (2013 initializer 0x00a65800).
FASTFLAG(DebugLocalRccServerConnection)
DYNAMIC_FASTFLAG(UseClusterCache)

DECOMP_SIZE_ASSERT(RBX::Network::Server, 0xb78);

namespace RBX {
namespace Network {
	const char* const sServer = "NetworkServer";
}
}

using namespace RBX;
using namespace RBX::Network;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {
// Server is registered in Network/API.cpp (2013 API.obj carries its classDescriptor copy).
}

namespace RBX {
namespace Network {

	// FUNCTION: PLAYER 0x005b0db0
	// FUNCTION: STUDIO 0x0060fa20
	void Server::onCreateRakPeer()
	{
		Peer::onCreateRakPeer();
		rakPeer->rawPeer()->SetMaximumIncomingConnections(128);
		if (FFlag::DebugLocalRccServerConnection)
			versionB = "test";
		rakPeer->rawPeer()->SetIncomingPassword(versionB.c_str(), versionB.size());
	}

	// STUB: PLAYER 0x005b1dd0
	// STUB: STUDIO 0x00610f70
	void Server::stop(int blockDuration)
	{
		FASTLOG1(FLog::Network, "NetworkServer:Stop blockDuration(%d)", blockDuration);
		visitChildren(boost::bind(&Instance::unlockParent, _1));
		removeAllChildren();
		if (rakPeer->rawPeer()->IsActive())
			rakPeer->rawPeer()->Shutdown(blockDuration);
	}

	// FUNCTION: PLAYER 0x005b32b0
	// FUNCTION: STUDIO 0x006132b0
	Server::~Server()
	{
		FASTLOG(FLog::Network, "NetworkServer:Destroy");
	}












	// mac: 0x87D908: provider lookup + assert, present iff find<Server> hits.
	// STUB: PLAYER 0x005b34f0
	// STUB: STUDIO 0x006134f0
	bool Server::serverIsPresent(const Instance* context, bool testInDatamodel)
	{
		const ServiceProvider* serviceProvider = ServiceProvider::findServiceProvider(context);
		RBXASSERT(!testInDatamodel || serviceProvider!=NULL);
		return ServiceProvider::find<Server>(serviceProvider) != NULL;
	}

	// FUNCTION: PLAYER 0x005b3690
	// FUNCTION: STUDIO 0x00613690
	bool Server::askAddChild(const Instance* instance) const
	{
		return Instance::fastDynamicCast<ServerReplicator>(instance) != NULL;
	}

	// STUB: PLAYER 0x005b4560
	__declspec(noinline) void Server::onItemAdded(shared_ptr<Instance> item)
	{
		STUB(0x005b4560);
	}

	// FUNCTION: PLAYER 0x005b4fd0
	// FUNCTION: STUDIO 0x00615420
	Server::Server()
		: m_unk0xac4(0), m_unk0xadc(false), m_unk0xae8(1)
		, networkSettings(&NetworkSettings::singleton())
	{
		RBX::Security::Context::current().requirePermission(RBX::Security::LocalUser);
		setName(sServer);

		// 2016: registerLegalScript(""); the "" converts to the pair's const std::string& here.
		m_unk0xb18.insert(boost::bimap<std::string, long>::value_type("", m_unk0xae8++));

		int ids[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17};
		m_unk0xaec.assign(ids, ids + 17);

		FASTLOG(FLog::Network, "NetworkServer:Create");
	}

	// STUB: PLAYER 0x005b5310
	// STUB: STUDIO 0x00615760
	void Server::onServiceProvider(ServiceProvider* oldProvider, ServiceProvider* newProvider)
	{
		if (oldProvider)
		{
			TaskScheduler::singleton().remove(networkOwnerJob);
			networkOwnerJob.reset();
			players->setConnection(NULL);
			stop(1000);
			players.reset();
			itemAddedConnection.disconnect();
		}

		Peer::onServiceProvider(oldProvider, newProvider);

		if (newProvider)
		{
			DataModel* dataModel = boost::polymorphic_downcast<DataModel*>(newProvider);
			players = shared_from(ServiceProvider::create<Players>(newProvider));
			players->setConnection(rakPeer.get());

			newProvider->visitDescendants(boost::bind(&Server::onItemAdded, this, _1));
			itemAddedConnection = newProvider->onDemandWrite()->descendantAddedSignal.connect(boost::bind(&Server::onItemAdded, this, _1));

			if (networkSettings->usePhysicsPacketCache)
				physicsPacketCache = ServiceProvider::create<PhysicsPacketCache>(newProvider);
			if (networkSettings->useInstancePacketCache)
				instancePacketCache = ServiceProvider::create<InstancePacketCache>(newProvider);
			if (DFFlag::UseClusterCache)
				ServiceProvider::create<ClusterPacketCache>(newProvider);

			if (networkSettings->distributedPhysicsEnabled)
			{
				networkOwnerJob = shared_ptr<NetworkOwnerJob>(new NetworkOwnerJob(shared_from(dataModel)));
				TaskScheduler::singleton().add(networkOwnerJob);
			}
		}
	}

} // namespace Network
} // namespace RBX

#include "V8DataModel/TimerService.h"
#include "decomp.h"
// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
#include "V8Tree/Instance.h"
namespace RBX { namespace Network {
static Reflection::BoundFuncDesc<Server, void(int, int)> server_startFunction(&Server::start, "Start", "port", 0, "threadSleepTime", 20, Security::LocalUser);
static Reflection::BoundFuncDesc<Server, void(int)> f_disconnect(&Server::stop_reflected, "Stop", "blockDuration", 1000, Security::LocalUser);
static Reflection::BoundFuncDesc<Server, int()> f_GetClientCount(&Server::getClientCount, "GetClientCount", Security::LocalUser);
static Reflection::PropDescriptor<Server, int> prop_Port("Port", "Data", &Server::getPort, NULL);
static Reflection::BoundFuncDesc<Server, void(bool)> func_SetIsPlayerAuthenticationRequired(&Server::setIsPlayerAuthenticationRequired, "SetIsPlayerAuthenticationRequired", "value", Security::Roblox);

// STUB: PLAYER 0x005b1200
// STUB: STUDIO 0x0060fff0
void Server::start(int arg1, int arg2)
{
	STUB(0x60fff0);
}

void Server::stop_reflected(int arg1)
{
	STUB(0x7f0000d7);
}

static bool isReplicatorChild(shared_ptr<Instance> child)
{
	return Instance::fastDynamicCast<Replicator>(child.get()) != NULL;
}

// STUB: PLAYER 0x005b3650
// STUB: STUDIO 0x00613650
int Server::getClientCount()
{
	if (!getChildren())
		return 0;
	return std::count_if(getChildren()->begin(), getChildren()->end(), &isReplicatorChild);
}

// FUNCTION: PLAYER 0x005b0c60
// FUNCTION: STUDIO 0x0060f570
int Server::getPort() const
{
	return (int)m_unk0xac4;
}

// FUNCTION: PLAYER 0x005b0c50
// FUNCTION: STUDIO 0x0060f560
void Server::setIsPlayerAuthenticationRequired(bool arg1)
{
	m_unk0xadc = arg1;
}
}}

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX { namespace Network {
}}

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX { namespace Network {
static Reflection::EventDesc<Server, void (std::string, boost::shared_ptr<RBX::Instance>)> event_IncommingConnection(&Server::incommingConnectionSignal, "IncommingConnection", "peer", "replicator", Security::RobloxScript);

}}

// --- 2016 members 2013 code calls: functions ours lacked (wave 25; from the March 2016 source, STUB until the bytes agree) ---
#include "Server.h"
#include "Network/API.h"
#include "NetworkSettings.h"
#include "Util.h"
#include "Script/ModuleScript.h"
#include "V8DataModel/Script.h"
#include "Util/http.h"
#include "Util/RobloxGoogleAnalytics.h"
#include "Util/Statistics.h"
#include "Util/SoundService.h"
#include "V8DataModel/partinstance.h"
#include "V8DataModel/Workspace.h"			// TODO - move distributed physics switch somewhere else
#include "V8DataModel/message.h"
#include "V8DataModel/MegaCluster.h"
#include "V8World/Assembly.h"
#include "V8World/Mechanism.h"
#include "V8World/Primitive.h"
#include "RakPeer.h"
#include "GetTime.h"
#include <boost/thread/xtime.hpp>
#include <sstream>



#include "script/LuaVM.h"
#include "decomp.h"
namespace RBX { namespace Network {
//- std::vector<std::string> Server::getAllIPv4Addresses()
//- {
//- STUB(0x7d0000e6);
//- }

//- void Server::configureAsCloudEditServer()
//- {
//- STUB(0x7d0000e5);
//- }

//- void Server::onWorkspaceLoaded()
//- {
//- STUB(0x7d0000e4);
//- }

//- boost::optional<std::string> Server::getScriptSourceFromInstance(Instance* instance) const
//- {
//- STUB(0x7d000107);
//- }

//- RakNet::PluginReceiveResult Server::OnReceive(RakNet::Packet *packet)
//- {
//- STUB(0x7d000106);
//- }

//- void Server::setAllowedSecurityVersions(const std::vector<std::string>& versions)
//- {
//- STUB(0x7d000105);
//- }

//- bool Server::isLegalReceiveInstance(Instance* instance) const
//- {
//- STUB(0x7d000104);
//- }

//- bool Server::isScriptLegal(Instance* instance) const
//- {
//- STUB(0x7d000103);
//- }

//- boost::optional<long> Server::getScriptIndexForSource(const std::string& source) const
//- {
//- STUB(0x7d000102);
//- }

//- boost::optional<long> Server::getScriptIndexForBytecode(const std::string& bytecode, bool isCurrentFormat) const
//- {
//- STUB(0x7d000132);
//- }

//- boost::optional<ProtectedString> Server::getScriptSourceForIndex(long index) const
//- {
//- STUB(0x7d000131);
//- }

//- boost::optional<std::string> Server::getScriptBytecodeForIndex(long index, bool isCurrentFormat) const
//- {
//- STUB(0x7d000130);
//- }

//- void Server::registerLegalScript(const std::string& source)
//- {
//- STUB(0x7d00012f);
//- }

//- boost::optional<int> Server::getPlaceAuthenticationResultForOrigin(int originPlaceId)
//- {
//- STUB(0x7d00012e);
//- }

//- void Server::registerPlaceAuthenticationResult(int originPlaceId, int result)
//- {
//- STUB(0x7d00012d);
//- }

//- bool Server::securityKeyMatches(const std::string& key)
//- {
//- STUB(0x7d00012c);
//- }

//- bool Server::protocolVersionMatches(int protocolVer)
//- {
//- STUB(0x7d00012b);
//- }

//- NetworkOwnerJob* Server::getNetworkOwnerJob()
//- {
//- STUB(0x7d00012a);
//- return 0;
//- }
}}
// --- end of 2016 members ---
