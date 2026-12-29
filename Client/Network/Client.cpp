/* Network/Client.cpp -- October 2013, partial (ctor, dtor, the presence gates).
   Client::findClient's assert is Client.cpp:82, Client::onServiceProvider's (0x005ae170) :426.
   VC9 emits ~Client (0x005ad760) before findClient (0x005adbd0) and Client() (0x005b0880). */

#include "stdafx.h"

#include "Network/Client.h"
#include "ConcurrentRakPeer.h"
#include "Network/Players.h"
#include "Util/Http.h"
#include "V8DataModel/DataModel.h"
#include <boost/bind.hpp>
#include "V8DataModel/NetworkSettings.h"
#include "security/SecurityContext.h"
#include "FastLog.h"

LOGGROUP(Network)

namespace RBX {
namespace Network {
	const char* const sClient = "NetworkClient";
}
}

using namespace RBX;
using namespace RBX::Network;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {
// Client is registered in Network/API.cpp (2013 API.obj carries its classDescriptor copy).
}

namespace RBX {
namespace Network {

	// The 2013 ctor stores GlobalAdvancedSettingsItem<NetworkSettings, sNetworkSettings>::singleton()
	// (PLAYER 0x00521d60) in networkSettings, between userId and the three signals
	// (NetworkSettings derives GlobalAdvancedSettingsItem since wave 6).
	// FUNCTION: PLAYER 0x005b0880
	// FUNCTION: STUDIO 0x0060f190
	Client::Client()
		: userId(-1), networkSettings(&NetworkSettings::singleton())
	{
		RBX::Security::Context::current().requirePermission(RBX::Security::LocalUser, "create a NetworkClient");
		setName(sClient);

		FASTLOG(FLog::Network, "NetworkClient:Create");
	}

	// FUNCTION: PLAYER 0x005ad760
	// FUNCTION: STUDIO 0x0060c1a0
	Client::~Client()
	{
		FASTLOG(FLog::Network, "NetworkClient:Remove");
	}

















	// mac: 0x844AEC: provider lookup + assert, then find<Client> (or NULL).
	// FUNCTION: PLAYER 0x005adbd0
	// FUNCTION: STUDIO 0x0060c610
	Client* Client::findClient(const Instance* context, bool testInDatamodel)
	{
		const ServiceProvider* serviceProvider = ServiceProvider::findServiceProvider(context);
		RBXASSERT(!testInDatamodel || serviceProvider!=NULL);
		if (serviceProvider != NULL)
			return ServiceProvider::find<Client>(serviceProvider);
		return NULL;
	}

	// mac: 0x844B7C: presence = lookup hit. Same body as Players::clientIsPresent, which the
	// linker kept.
	// FUNCTION: PLAYER 0x005adc70 FOLDED
	// FUNCTION: STUDIO 0x0060c6b0 FOLDED
	bool Client::clientIsPresent(const Instance* context, bool testInDatamodel)
	{
		return findClient(context, testInDatamodel) != NULL;
	}

	// 2013 keeps it here, between Client::findClient and Client::onServiceProvider.
	// FUNCTION: PLAYER 0x005adc70 FOLDED
	// FUNCTION: STUDIO 0x0060c6b0 FOLDED
	bool Players::clientIsPresent(const Instance* context, bool testInDatamodel)
	{
		return Client::findClient(context, testInDatamodel) != NULL;
	}

	// STUB: PLAYER 0x005ac7a0
	// STUB: STUDIO 0x0060b350
	void Client::disconnect(int blockDuration)
	{
		FASTLOG(FLog::Network, "Client:Disconnect");
		this->visitChildren(boost::bind(&Instance::unlockParent, _1));
		this->removeAllChildren();

		if (rakPeer)
		{
			rakPeer->rawPeer()->CloseConnection(this->serverId, true);
			rakPeer->rawPeer()->Shutdown(blockDuration);
		}
	}

	// FUNCTION: PLAYER 0x005aca00
	// FUNCTION: STUDIO 0x0060b5b0
	void Client::disconnect()
	{
		disconnect(3000);
	}

	// FUNCTION: PLAYER 0x005adcc0
	// FUNCTION: STUDIO 0x0060c700
	void Client::onServiceProvider(ServiceProvider* oldProvider, ServiceProvider* newProvider)
	{
		if (oldProvider)
		{
			closingConnection.disconnect();
			disconnect(3000);
			Players* players = oldProvider->find<Players>();
			players->setConnection(NULL);
		}

		Super::onServiceProvider(oldProvider, newProvider);

		if (newProvider)
		{
			if (DataModel* dataModel = DataModel::get(this))
				if (dataModel->lockVerb.get())
					dataModel->lockVerb->doIt(NULL);

			Players* players = newProvider->create<Players>();
			players->setConnection(rakPeer.get());

			closingConnection = newProvider->closingSignal.connect(boost::bind((void (Client::*)())&Client::disconnect, this));
		}
	}

} // namespace Network
} // namespace RBX

#include "Util/FastFlags.h"
#include "V8DataModel/TeleportService.h"
#include "decomp.h"
// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
#include "V8Tree/Instance.h"
namespace RBX { namespace Network {
static Reflection::BoundFuncDesc<Client, boost::shared_ptr<RBX::Instance>(int, std::string, int, int, int)> f_connect(&Client::playerConnect, "PlayerConnect", "userId", "server", "serverPort", "clientPort", 0, "threadSleepTime", 30, Security::LocalUser);
static Reflection::BoundFuncDesc<Client, void(int)> f_disconnect(&Client::disconnect_reflected, "Disconnect", "blockDuration", 3000, Security::LocalUser);

// STUB: PLAYER 0x005af540
// STUB: STUDIO 0x0060de50
boost::shared_ptr<RBX::Instance> Client::playerConnect(int arg1, std::string arg2, int arg3, int arg4, int arg5)
{
	STUB(0x60de50);
	return boost::shared_ptr<RBX::Instance>();
}

void Client::disconnect_reflected(int arg1)
{
	STUB(0x7f0000ff);
}
}}

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX { namespace Network {


}}

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX { namespace Network {
static Reflection::BoundProp<std::string> prop_Ticket("Ticket", "Authentication", &Client::ticket);
static Reflection::EventDesc<Client, void (std::string, boost::shared_ptr<RBX::Instance>)> event_ConnectionAccepted(&Client::connectionAcceptedSignal, "ConnectionAccepted", "peer", "replicator", Security::None);
static Reflection::EventDesc<Client, void (std::string)> event_ConnectionRejected(&Client::connectionRejectedSignal, "ConnectionRejected", "peer", Security::None);
static Reflection::EventDesc<Client, void (std::string, int, std::string)> event_ConnectionFailed(&Client::connectionFailedSignal, "ConnectionFailed", "peer", "code", "reason", Security::None);

}}

// --- 2016 members 2013 code calls: functions ours lacked (wave 25; from the March 2016 source, STUB until the bytes agree) ---
#include "Client.h"
#include "ClientReplicator.h"
#include "PacketLogger.h"
#include "Util.h"
#include "Network/NetworkOwner.h"
#include "Util/ProgramMemoryChecker.h"
#include "util/standardout.h"
#include "util/ProtectedString.h"
#include "Util/RbxStringTable.h"
#include "CPUCount.h"
#include "rbx/RbxDbgInfo.h"
#include "v8datamodel/HackDefines.h"
#include "v8datamodel/Workspace.h"
#include "V8DataModel/DebugSettings.h"
#include "V8DataModel/ScriptContext.h"
#include "RakNetStatistics.h"

#include "decomp.h"
namespace RBX { namespace Network {
//- bool Client::physicsOutBandwidthExceeded(const RBX::Instance* context)
//- {
//- STUB(0x7d0000a4);
//- }

//- double Client::getNetworkBufferHealth(const RBX::Instance* context)
//- {
//- STUB(0x7d0000a3);
//- }

//- const RBX::SystemAddress Client::findLocalSimulatorAddress(const RBX::Instance* context)
//- {
//- STUB(0x7d0000a2);
//- }

//- void Client::setGameSessionID(std::string value)
//- {
//- STUB(0x7d0000a1);
//- }

//- void Client::configureAsCloudEditClient()
//- {
//- STUB(0x7d0000a0);
//- }

//- bool Client::isCloudEdit() const
//- {
//- STUB(0x7d00009f);
//- }

//- void Client::sendVersionInfo()
//- {
//- STUB(0x7d00009e);
//- }

//- void Client::sendTicket()
//- {
//- STUB(0x7d00009d);
//- }

//- void Client::OnFailedConnectionAttempt(RakNet::Packet *packet, RakNet::PI2_FailedConnectionAttemptReason failedConnectionAttemptReason)
//- {
//- STUB(0x7d00009c);
//- }


//- void Client::sendPreferedSpawnName() const {
//- STUB(0x7d00009b);
//- }

//- void Client::HandleConnection(RakNet::Packet *packet)
//- {
//- STUB(0x7d00009a);
//- }

//- RakNet::PluginReceiveResult Client::OnReceive(RakNet::Packet *packet)
//- {
//- STUB(0x7d000099);
//- }
}}
// --- end of 2016 members ---
