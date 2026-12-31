/* Network/Player.cpp — October 2013. Layout and evidence in Network/Player.h.
   TODO: the remaining descriptors and methods. */

#include "stdafx.h"

#include "Network/Player.h"
#include "Network/Players.h"
#include "FastLog.h"
#include "decomp.h"
#include <boost/bind.hpp>
#include "Util/Statistics.h"
#include "V8DataModel/CharacterAppearance.h"
#include "V8DataModel/FriendService.h"
#include "V8DataModel/Humanoid.h"
#include "Util/standardout.h"
#include "V8World/Assembly.h"
#include "V8World/Primitive.h"
#include "V8DataModel/Tool.h"
#include "V8DataModel/PlayerGui.h"
#include "V8DataModel/StarterGuiService.h"

// More descriptors read from the 2013 initializers
namespace RBX { namespace Network {
static Reflection::RemoteEventDesc<Player, void()> event_Kill(&Player::killPlayerSignal, "Kill", Security::LocalUser, Reflection::RemoteEventCommon::REPLICATE_ONLY, Reflection::RemoteEventCommon::CLIENT_SERVER);
static Reflection::RemoteEventDesc<Player, void()> event_ConnectDiedSignalBackend(&Player::connectDiedSignalBackend, "ConnectDiedSignalBackend", Security::Roblox, Reflection::RemoteEventCommon::REPLICATE_ONLY, Reflection::RemoteEventCommon::CLIENT_SERVER);
static Reflection::BoundYieldFuncDesc<Player, shared_ptr<const Reflection::ValueArray>(int)> func_GetFriendsOnline(&Player::getFriendsOnline, "GetFriendsOnline", "maxFriends", 200, Security::None);
}}

DECOMP_SIZE_ASSERT(RBX::Network::Player, 0x1d8);

#include "V8DataModel/GameBasicSettings.h"
#include "V8DataModel/Backpack.h"
#include "V8DataModel/ContentProvider.h"
#include "V8DataModel/StarterPackService.h"
#include "V8DataModel/Teams.h"
#include "V8DataModel/DataModel.h"
#include "V8DataModel/OverlayDataModel.h"
#include "V8DataModel/SpawnLocation.h"
#include "V8DataModel/Workspace.h"
#include "V8World/ContactManager.h"
#include "V8World/World.h"
#include "V8Xml/SerializerV2.h"
#include "V8Xml/TextXmlParser.h"
#include <sstream>
#include "V8DataModel/GuiTextButton.h"
#include "V8DataModel/ModelInstance.h"
DYNAMIC_LOGGROUP(NetworkJoin)
DYNAMIC_FASTFLAG(UseKeyframeHumanoidAnimations)
DYNAMIC_FASTFLAG(CreateHumanoidRootNode)
namespace RBX { namespace Network {
extern Reflection::RefPropDescriptor<Player, RBX::ModelInstance> prop_Character;
namespace {
	// The Humanoid member at +0x128 (STUDIO 0x008e8190 writes its +0x34 and +0x20).
	struct HumanoidUnk0x128
	{
		char pad[0x20];
		float m_unk0x20;
		char pad2[0x10];
		int m_unk0x34;
		__declspec(noinline) void set(int value)
		{
			if (value != m_unk0x34)
			{
				m_unk0x34 = value;
				if (value == 0)
					m_unk0x20 = 11.0f;
			}
		}
	};
}
}}

// Registration 0x00a5f330 (kind 0, static); the flag byte is PLAYER 0x00dd8bfb.
FASTFLAGVARIABLE(CalculatePlayerSpawnLocationAsEarlyAsPossible, false)

// FFlag::CrispFilteringEnabled is defined in App's FastLogSettings.cpp (2013 initializer 0x00a65c60).
FASTFLAG(CrispFilteringEnabled)








// Defined by 2013's ScriptContext.obj (registration 0x00a66090, byte 0x00d30f1b, default 1).
LOGGROUP(Network)

namespace RBX {
namespace Network {
	const char* const sPlayer = "Player";

	// Descriptors in the order of their 2013 dynamic initializers (only those this file's functions
	// use so far): 0x00a5f430 HasBuildTools (SCRIPTING, WritePlayer), 0x00a5ff10
	// CanLoadCharacterAppearance (SCRIPTING), then the ones below.
	static Reflection::PropDescriptor<Player, bool> prop_HasBuildTools("HasBuildTools", category_Data, &Player::getHasGroupBuildTools, &Player::setHasGroupBuildTools, Reflection::PropertyDescriptor::SCRIPTING, Security::RobloxScript);
	static Reflection::PropDescriptor<Player, bool> prop_CanLoadCharacterAppearance("CanLoadCharacterAppearance", category_Behavior, &Player::getCanLoadCharacterAppearance, &Player::setCanLoadCharacterAppearance, Reflection::PropertyDescriptor::SCRIPTING);
	// 0x00a5ffe0: STANDARD, security None. Its getter's address-take emits getUserID's out-of-line copy.
	static Reflection::PropDescriptor<Player, int> prop_userId("userId", category_Data, &Player::getUserID, &Player::setUserId);
	// 0x00a60290: REPLICATE_ONLY, LocalUser.
	// Descriptor object PLAYER 0x00dd8e44, STUDIO 0x00f5b554 (getset +0x28); no GLOBAL marker, as for
	// the other descriptors (decomplint reads a constructor-call definition as a function).
	Reflection::PropDescriptor<Player, bool> Player::prop_SuperSafeChat("SuperSafeChatReplicate", category_Data, &Player::getSuperSafeChat, &Player::setSuperSafeChat, Reflection::PropertyDescriptor::REPLICATE_ONLY, Security::LocalUser);

	// Dynamic initializers 0x00a602e0 / 0x00a60320 (BoundProp<float> ctor 0x005409d0): flags 0x13
	// (SCRIPTING) and 0x15 (UI), security 2 (RobloxPlace).
	Reflection::BoundProp<float> Player::prop_SimulationRadius("SimulationRadius", category_Data, &Player::simulationRadius, Reflection::PropertyDescriptor::SCRIPTING, Security::LocalUser);
	Reflection::BoundProp<float> Player::prop_MaxSimulationRadius("MaximumSimulationRadius", category_Data, &Player::maxSimulationRadius, Reflection::PropertyDescriptor::UI, Security::LocalUser);

	// 0x00a603f0 (EnumPropDescriptor ctor 0x00547680): UI, RobloxScript, read-only.
	static Reflection::EnumPropDescriptor<Player, Player::ChatMode> prop_ChatMode("ChatMode", category_Data, &Player::getChatMode, NULL, Reflection::PropertyDescriptor::UI, Security::RobloxScript);

	// Dynamic initializers 0x00a60430 / 0x00a60490: flags 0x1f (STANDARD), security 0.
	static Reflection::PropDescriptor<Player, BrickColor> prop_teamColor("TeamColor", category_Team, &Player::getTeamColor, &Player::setTeamColor);
	static Reflection::PropDescriptor<Player, bool> prop_Neutral("Neutral", category_Team, &Player::getNeutral, &Player::setNeutral);
	// Read-only UI descriptor used by setUserId's second change notification.
	static Reflection::PropDescriptor<Player, bool> prop_Guest("Guest", category_Data, &Player::isGuest, NULL, Reflection::PropertyDescriptor::UI, Security::RobloxScript);

	// 0x00a60530 / 0x00a60570 / 0x00a605c0 / 0x00a60600: a read-only UI property plus a
	// REPLICATE_ONLY twin that carries the setter.
	static Reflection::EnumPropDescriptor<Player, Player::MembershipType> prop_MembershipType("MembershipType", category_Data, &Player::getMembershipType, NULL, Reflection::PropertyDescriptor::UI);
	static Reflection::EnumPropDescriptor<Player, Player::MembershipType> prop_MembershipTypeReplicate("MembershipTypeReplicate", category_Data, &Player::getMembershipType, &Player::setMembershipType, Reflection::PropertyDescriptor::REPLICATE_ONLY);
	static Reflection::PropDescriptor<Player, int> prop_AccountAge("AccountAge", category_Data, &Player::getAccountAge, NULL, Reflection::PropertyDescriptor::UI);
	static Reflection::PropDescriptor<Player, int> prop_AccountAgeReplicate("AccountAgeReplicate", category_Data, &Player::getAccountAge, &Player::setAccountAge, Reflection::PropertyDescriptor::REPLICATE_ONLY);

	// FUNCTION: PLAYER 0x00527390
	int Player::getDataComplexityLimit() const
	{
		return dataComplexityLimit;
	}

	// FUNCTION: PLAYER 0x005273a0
	bool Player::getCanLoadCharacterAppearance() const
	{
		return canLoadCharacterAppearance;
	}

	// FUNCTION: PLAYER 0x005273b0
	int Player::getPersonalServerRank() const
	{
		return personalServerRank;
	}

	// FUNCTION: PLAYER 0x00529c50
	// FUNCTION: STUDIO 0x005da470
	const Primitive* Player::getConstCharacterRoot() const
	{
		if (const ModelInstance* model = getConstCharacter())
		{
			if (const PartInstance* head = Humanoid::getConstHeadFromCharacter(model))
			{
				if (const Primitive* primitive = head->getConstPartPrimitive())
				{
					if (const Assembly* assembly = primitive->getConstAssembly())
						return assembly->getConstAssemblyPrimitive();
				}
			}
		}
		return NULL;
	}

	// FUNCTION: PLAYER 0x00529c90
	// FUNCTION: STUDIO 0x005da4b0
	const PartInstance* Player::hasCharacterHead(CoordinateFrame& headPos) const
	{
		if (const ModelInstance* model = getConstCharacter())
		{
			if (const PartInstance* head = Humanoid::getConstHeadFromCharacter(model))
			{
				headPos = head->getCoordinateFrame();
				return head;
			}
		}
		return NULL;
	}

	// STUB: PLAYER 0x0054b780
	// STUB: STUDIO 0x005f7e60
	void Player::getFriendsOnline(int maxFriends, boost::function<void(shared_ptr<const Reflection::ValueArray>)> resumeFunction, boost::function<void(std::string)> errorFunction)
	{
		if (maxFriends > 50)
			StandardOut::singleton()->printf(MESSAGE_WARNING, "GetFriendsOnline only returns a maximum of 50 friends");

		if (Players* players = ServiceProvider::find<Players>(this))
		{
			if (this != players->getLocalPlayer())
				errorFunction("GetFriendsOnline must be invoked on the Local Player");
		}

		if (FriendService* friendService = ServiceProvider::find<FriendService>(this))
			friendService->getFriendsOnline(maxFriends, resumeFunction, errorFunction);
		else
			errorFunction("Player not in Workspace");
	}

	// FUNCTION: PLAYER 0x005273e0
	// FUNCTION: STUDIO 0x005d7f60
	std::string Player::getCharacterAppearance() const
	{
		return characterAppearance;
	}

	// FUNCTION: PLAYER 0x00527410
	// FUNCTION: STUDIO 0x005d7f90
	bool Player::getUnder13()
	{
		return under13;
	}

	// FUNCTION: PLAYER 0x00527430
	// FUNCTION: STUDIO 0x005d7fa0
	bool Player::isGuest() const
	{
		return userId < 0;
	}

	// FUNCTION: PLAYER 0x00527440
	Player::MembershipType Player::getMembershipType() const
	{
		return membershipType;
	}

	// FUNCTION: PLAYER 0x00527460
	// FUNCTION: STUDIO 0x005d7fc0
	bool Player::getAppearanceDidLoad() const
	{
		return appearanceDidLoad;
	}

	// FUNCTION: PLAYER 0x00527600
	// FUNCTION: STUDIO 0x005d8170
	bool Player::getSuperSafeChat() const
	{
		return FFlag::CrispFilteringEnabled ? userId < 0 : superSafeChat;
	}

	// FUNCTION: PLAYER 0x00527620
	// FUNCTION: STUDIO 0x005d8190
	void Player::setSuperSafeChat(bool value)
	{
		if (value != superSafeChat)
		{
			superSafeChat = value;
			raisePropertyChanged(prop_SuperSafeChat);
			raisePropertyChanged(prop_ChatMode);
		}
	}

	// FUNCTION: PLAYER 0x00527650
	// FUNCTION: STUDIO 0x005d81c0
	Player::ChatMode Player::getChatMode() const
	{
		if (!FFlag::CrispFilteringEnabled)
			return superSafeChat ? CHAT_MODE_MENU : CHAT_MODE_TEXT_AND_MENU;
		return isGuest() ? CHAT_MODE_MENU : CHAT_MODE_TEXT_AND_MENU;
	}

	// FUNCTION: PLAYER 0x00527690
	// FUNCTION: STUDIO 0x005d8200
	void Player::setUnder13(bool value)
	{
		if (value != under13)
			under13 = value;
	}

	// FUNCTION: PLAYER 0x00527760
	// FUNCTION: STUDIO 0x005d82d0
	void Player::setHasGroupBuildTools(bool value)
	{
		if (value != hasGroupBuildTools)
		{
			hasGroupBuildTools = value;
			raisePropertyChanged(prop_HasBuildTools);
		}
	}

	// FUNCTION: PLAYER 0x00527790
	// FUNCTION: STUDIO 0x005d8300
	void Player::setCanLoadCharacterAppearance(bool value)
	{
		if (value != canLoadCharacterAppearance)
		{
			canLoadCharacterAppearance = value;
			raisePropertyChanged(prop_CanLoadCharacterAppearance);
		}
	}

	// FUNCTION: PLAYER 0x00527800
	// FUNCTION: STUDIO 0x005d8370
	void Player::setMembershipType(MembershipType value)
	{
		if (membershipType != value)
		{
			membershipType = value;
			raisePropertyChanged(prop_MembershipTypeReplicate);
			raisePropertyChanged(prop_MembershipType);
		}
	}

	// FUNCTION: PLAYER 0x00527830
	// FUNCTION: STUDIO 0x005d83a0
	void Player::setAccountAge(int value)
	{
		if (accountAge != value)
		{
			accountAge = value;
			raisePropertyChanged(prop_AccountAgeReplicate);
			raisePropertyChanged(prop_AccountAge);
		}
	}

	// FUNCTION: PLAYER 0x00527890
	// FUNCTION: STUDIO 0x005d8410
	void Player::setForceEarlySpawnLocationCalculation()
	{
		forceEarlySpawnLocationCalculation = true;
	}

	// FUNCTION: PLAYER 0x005278a0
	// FUNCTION: STUDIO 0x005d8420
	bool Player::calculatesSpawnLocationEarly() const
	{
		return FFlag::CalculatePlayerSpawnLocationAsEarlyAsPossible || forceEarlySpawnLocationCalculation;
	}

	// FUNCTION: PLAYER 0x0052e510
	// FUNCTION: STUDIO 0x005de5a0
	void Player::setSimulationRadius(float value)
	{
		value = G3D::clamp(value, 10.0f, maxSimulationRadius);
		if (value != simulationRadius)
			prop_SimulationRadius.setValue(this, value);
	}

	// FUNCTION: PLAYER 0x0052e570
	// FUNCTION: STUDIO 0x005de600
	void Player::setMaxSimulationRadius(float value)
	{
		value = G3D::clamp(value, 10.0f, 1000.0f);
		if (value != maxSimulationRadius)
		{
			prop_MaxSimulationRadius.setValue(this, value);
			if (simulationRadius > value)
				setSimulationRadius(value);
		}
	}

	// STUB: PLAYER 0x00535090
	// STUB: STUDIO 0x005e4c10
	void Player::setTeamColor(BrickColor value)
	{
		if (value != teamColor)
		{
			teamColor = value;
			if (calculatesSpawnLocationEarly() && teamStatusChangedCallback)
				teamStatusChangedCallback();
			raisePropertyChanged(prop_teamColor);
		}
	}

	// STUB: PLAYER 0x005350e0
	// STUB: STUDIO 0x005e4c60
	void Player::setNeutral(bool value)
	{
		if (value != neutral)
		{
			neutral = value;
			if (calculatesSpawnLocationEarly() && teamStatusChangedCallback)
				teamStatusChangedCallback();
			raisePropertyChanged(prop_Neutral);
		}
	}

	// FUNCTION: PLAYER 0x0053ac90
	// FUNCTION: STUDIO 0x005e9d00
	void Player::setName(const std::string& value)
	{
		Security::Context::current().requirePermission(Security::WritePlayer);
		Instance::setName(value);
	}

	// FUNCTION: PLAYER 0x0053ace0
	// FUNCTION: STUDIO 0x005e9d50
	void Player::setUserId(int value)
	{
		if (value != userId)
		{
			Security::Context::current().requirePermission(Security::WritePlayer);
			userId = value;
			raisePropertyChanged(prop_userId);
			raisePropertyChanged(prop_Guest);
		}
	}

	// FUNCTION: PLAYER 0x0053eab0
	// FUNCTION: STUDIO 0x005ed850
	void Player::onFriendStatusChanged(shared_ptr<Instance> otherPlayer, FriendService::FriendStatus status)
	{
		friendStatusChangedSignal(otherPlayer, status);
	}
}
}

using namespace RBX;
using namespace RBX::Network;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {
// Player is registered in Network/API.cpp (2013 API.obj carries its classDescriptor copy).
}

// EnumDesc<T> ctors, 2013 bytes (registration order, values and legacy names); they sit
// at the end of the file so no 2013 assert line above them moves.
#include "reflection/enumconverter.h"

namespace RBX {
namespace Reflection {

// FUNCTION: PLAYER 0x0053eb60
// FUNCTION: STUDIO 0x005ed900
template<>
EnumDesc<Network::Player::MembershipType>::EnumDesc()
	: EnumDescriptor("MembershipType", typeid(Network::Player::MembershipType))
{
	addPair(Network::Player::MEMBERSHIP_NONE, "None");
	addPair(Network::Player::MEMBERSHIP_BUILDERS_CLUB, "BuildersClub");
	addPair(Network::Player::MEMBERSHIP_TURBO_BUILDERS_CLUB, "TurboBuildersClub");
	addPair(Network::Player::MEMBERSHIP_OUTRAGEOUS_BUILDERS_CLUB, "OutrageousBuildersClub");
}

template<>
const Type& Type::getSingleton<Network::Player::MembershipType>()
{
	return EnumDesc<Network::Player::MembershipType>::singleton();
}

template<> EnumRegistrar<Network::Player::MembershipType> EnumRegistrar<Network::Player::MembershipType>::registrar(0);
template<> TypeRegistrar<Network::Player::MembershipType> TypeRegistrar<Network::Player::MembershipType>::registrar(0);

// FUNCTION: PLAYER 0x0053ec90
// FUNCTION: STUDIO 0x005eda30
template<>
EnumDesc<Network::Player::ChatMode>::EnumDesc()
	: EnumDescriptor("ChatMode", typeid(Network::Player::ChatMode))
{
	addPair(Network::Player::CHAT_MODE_MENU, "Menu");
	addPair(Network::Player::CHAT_MODE_TEXT_AND_MENU, "TextAndMenu");
}

template<>
const Type& Type::getSingleton<Network::Player::ChatMode>()
{
	return EnumDesc<Network::Player::ChatMode>::singleton();
}

template<> EnumRegistrar<Network::Player::ChatMode> EnumRegistrar<Network::Player::ChatMode>::registrar(0);
template<> TypeRegistrar<Network::Player::ChatMode> TypeRegistrar<Network::Player::ChatMode>::registrar(0);

} // namespace Reflection
} // namespace RBX

// VC9 emits these after the EnumDesc ctors.
namespace RBX {
namespace Network {

	// FUNCTION: PLAYER 0x00541ea0
	// FUNCTION: STUDIO 0x005f0980
	void Player::verifySetParent(const Instance* newParent) const
	{
		if (newParent != NULL && newParent->fastDynamicCast<Players>() == NULL)
			throw RBX::runtime_error("Parent of Player can not be changed");
	}

	// Callees of onServiceProvider, not written yet; __declspec(noinline) is a stand-in (see setCharacter).
	// STUB: PLAYER 0x00549ab0
	__declspec(noinline) void Player::onCharacterDied()
	{
		STUB(0x00549ab0);
	}

	// STUB: PLAYER 0x00549bb0
	__declspec(noinline) void Player::doPeriodicIdleCheck()
	{
		STUB(0x00549bb0);
	}

	// STUB: PLAYER 0x0054a5e0
	__declspec(noinline) void Player::onCharacterChangedFrontend()
	{
		STUB(0x0054a5e0);
	}

	// FUNCTION: PLAYER 0x00550d40
	// FUNCTION: STUDIO 0x005fccd0
	Player::Player()
		: teamColor(BrickColor::brick_1)
		, neutral(true)
		, m_unk0x70(0)
		, dataComplexityLimit(45000)
		, m_unk0x78(false)
		, canLoadCharacterAppearance(true)
		, superSafeChat(false)
		, under13(true)
		, userId(0)
		, simulationRadius(10.0f)
		, maxSimulationRadius(1000.0f)
		, hasGroupBuildTools(false)
		, personalServerRank(0)
		, m_unk0xf8(0)
		, appearanceDidLoad(false)
		, m_unk0x100()

		, forceEarlySpawnLocationCalculation(false)
		, m_unk0x109(false)
		, m_unk0x140(Time::now<Time::Fast>())
		, membershipType(MEMBERSHIP_NONE)
		, accountAge(0)
		, m_unk0x1a8(false)
		, m_unk0x1ac(0)
		, m_unk0x1b0("")
		, m_unk0x1d4(0)
	{
		Security::Context::current().requirePermission(Security::WritePlayer);
		setName(sPlayer);
	}

	static void cloneGuiChildren(Instance* source, Instance* target)
	{
		for (size_t i = 0; i < source->numChildren(); ++i)
		{
			shared_ptr<Instance> copy = source->getChild(i)->clone(EngineCreator);
			if (copy)
				copy->setParent(target);
		}
	}

	// STUB: PLAYER 0x00551730
	// STUB: STUDIO 0x005fd6b0
	void Player::rebuildGui()
	{
		if (!Players::backendProcessing(this))
			throw std::runtime_error("rebuildBackpack can only be called by the backend server");

		StarterGuiService* guiService = ServiceProvider::find<StarterGuiService>(this);
		PlayerGui* playerGui = findFirstChildOfType<PlayerGui>();
		if (!playerGui)
		{
			shared_ptr<PlayerGui> newGui = Creatable<Instance>::create<PlayerGui>();
			newGui->setParent(this);
			cloneGuiChildren(guiService, newGui.get());
		}
		else if (guiService && guiService->getResetPlayerGui())
		{
			playerGui->removeAllChildren();
			cloneGuiChildren(guiService, playerGui);
		}
	}

	// STUB: PLAYER 0x00553710
	// STUB: STUDIO 0x005ff990
	void Player::setCharacter(ModelInstance* value)
	{
		if (value == character.get())
			return;

		if (character)
		{
			m_unk0x7c.disconnect();
			characterRemovingSignal(character);
			if (Players::backendProcessing(this, false))
				character->setParent(NULL);
			character.reset();

			if (GameBasicSettings::singleton().getControlMode() != static_cast<GameBasicSettings::ControlMode>(1))
			{
				shared_ptr<Instance> root = shared_from(static_cast<Instance*>(const_cast<ServiceProvider*>(ServiceProvider::findServiceProvider(this))));
				if (root)
				{
					if (GuiTextButton* label = Instance::fastDynamicCast<GuiTextButton>(root->findFirstChildByName2("MouseLockLabel", true).get()))
						label->setVisible(false);
				}
			}
		}

		if (value)
		{
			FASTLOG1F(DFLog::NetworkJoin, "setCharacter received character @ %f s", Time::nowFastSec());

			character = shared_from(value);
			reinterpret_cast<unsigned char*>(character.get())[0x98] = 1;

			Humanoid* humanoid = Humanoid::modelIsCharacter(value);
			if (humanoid)
				reinterpret_cast<HumanoidUnk0x128*>(reinterpret_cast<char*>(humanoid) + 0x128)->set(m_unk0x1d4);

			if (Players::backendProcessing(this, false))
			{
				rebuildBackpack();
				rebuildGui();
				if (humanoid)
					m_unk0x7c = humanoid->diedSignal.connect(boost::bind(&Player::onCharacterDied, this));
			}

			characterAddedSignal(character);

			if (Players::frontendProcessing(this, false))
			{
				if (humanoid)
					event_ConnectDiedSignalBackend.fireAndReplicateEvent(this);
				onCharacterChangedFrontend();
			}
		}

		raisePropertyChanged(prop_Character);
	}

	// FUNCTION: PLAYER 0x00553a10
	void Player::onServiceProvider(ServiceProvider* oldProvider, ServiceProvider* newProvider)
	{
		if (oldProvider && Players::backendProcessing(oldProvider))
		{
			setCharacter(NULL);
			backendDiedSignalConnection.disconnect();
		}

		if (newProvider)
		{
			if (Players::frontendProcessing(newProvider))
				onCharacterChangedFrontend();

			if (Players::backendProcessing(newProvider))
				backendDiedSignalConnection = connectDiedSignalBackend.connect(boost::bind(&Player::onCharacterDied, this));
		}

		if (oldProvider == NULL && Players::frontendProcessing(newProvider))
		{
			registerLocalPlayerNotIdle();
			doPeriodicIdleCheck();
		}
	}

	// FUNCTION: PLAYER 0x00553b40
	// FUNCTION: STUDIO 0x005ffdc0
	void Player::removeCharacter()
	{
		if (!Players::backendProcessing(this))
			throw std::runtime_error("RemoveCharacter can only be called by the backend server");

		FASTLOG(FLog::Network, "Player:removeCharacter");
		setCharacter(NULL);
	}

	// FUNCTION: PLAYER 0x00553fa0
	// FUNCTION: STUDIO 0x00600220
	Player::~Player()
	{
		setCharacter(NULL);
	}

} // namespace Network
} // namespace RBX

// Stand-in, not 2013 code (no marker). 2013's Player.obj and the other Network TUs call
// ServiceProvider::find<T>()/create<T>() for these services from functions this tree does not have
// yet (find<SpawnerService> PLAYER 0x0053be80, find<StarterGuiService> 0x00539450,
// find<PersonalServerService> 0x005391f0, find<SocialService> 0x00539ea0, find<JointsService>
// 0x00590c10, create<MarketplaceService> 0x00598400), so their isNullClassName/Creator copies spell
// include\Util/Object.h. Without a Network instantiation, PLAYER's DataModel.obj supplies them, and it
// spells include\util/object.h (see DataModel.cpp). Drop each line once its real caller is written.
// create<Lighting>: 2013's Creator<Lighting> copies come from the client shell (getClassName 0x00449980,
// Creator ctor 0x0044b820), which this tree does not have yet.
#include "V8DataModel/SpawnerService.h"
#include "V8DataModel/StarterGuiService.h"
#include "V8DataModel/StarterPackService.h"
#include "V8DataModel/PersonalServerService.h"
#include "V8DataModel/SocialService.h"
#include "V8DataModel/JointsService.h"
#include "V8DataModel/PhysicsService.h"
#include "V8DataModel/ScriptService.h"
#include "V8DataModel/MarketplaceService.h"
#include "V8DataModel/Lighting.h"
template RBX::SpawnerService* RBX::ServiceProvider::find<RBX::SpawnerService>() const;
template RBX::StarterGuiService* RBX::ServiceProvider::find<RBX::StarterGuiService>() const;
template RBX::StarterPackService* RBX::ServiceProvider::find<RBX::StarterPackService>() const;
template RBX::PersonalServerService* RBX::ServiceProvider::find<RBX::PersonalServerService>() const;
template RBX::SocialService* RBX::ServiceProvider::find<RBX::SocialService>() const;
template RBX::JointsService* RBX::ServiceProvider::find<RBX::JointsService>() const;
// find<PhysicsService>() const: dropped, PeerStatsItem::update's find<PhysicsService>(const Instance*) instantiates it.
template RBX::ScriptService* RBX::ServiceProvider::find<RBX::ScriptService>() const;
template RBX::MarketplaceService* RBX::ServiceProvider::create<RBX::MarketplaceService>() const;
template RBX::Lighting* RBX::ServiceProvider::create<RBX::Lighting>() const;





// 2013's assert in registerLocalPlayerNotIdle sits on Player.cpp line 838 (string PLAYER 0x00b12158);
// the blank lines hold it there until the functions between are written.
namespace RBX {
namespace Network {
























































































































































































































































































































	// STUB: PLAYER 0x005276b0
	void Player::registerLocalPlayerNotIdle()
	{
		RBXASSERT(Players::frontendProcessing(this));
		lastActivityTime = Time::now<Time::Fast>();
	}

	// loadCharacter's helpers. blockingLoadInstances is STUDIO 0x00791a30 and calculateSpawnLocation
	// STUDIO 0x005f66f0 (members in 2013; file-local here, the headers do not declare them).
	namespace {
		struct SpawnData
		{
			Vector3 position;
			int forceFieldDuration;
		};

		void blockingLoadInstances(ContentProvider* contentProvider, ContentId id, Instances& instances)
		{
			boost::shared_ptr<const std::string> content = contentProvider->getContentString(id);
			std::auto_ptr<std::istream> stream(new std::istringstream(*content));
			TextXmlParser machine(stream->rdbuf());
			std::auto_ptr<XmlElement> root(machine.parse());
			SerializerV2().loadInstancesFromText(root.get(), instances);
		}

		void setChildParent(const shared_ptr<Instance>& child, const shared_ptr<ModelInstance>& parent)
		{
			child->setParent(parent.get());
		}

		void onCharacterScriptLoaded(AsyncHttpQueue::RequestResult result, shared_ptr<Instances> instances,
			shared_ptr<ModelInstance> parent)
		{
			if (result == AsyncHttpQueue::Succeeded && instances)
				std::for_each(instances->begin(), instances->end(), boost::bind(&setChildParent, _1, parent));
		}

		SpawnData calculateSpawnLocation(Player* player, const std::string& preferedSpawnName)
		{
			Workspace* workspace = ServiceProvider::find<Workspace>(player);
			if (!workspace)
			{
				FASTLOG(FLog::Network, "Player:calculateNextSpawnLocation - Player not in the world");
				throw std::runtime_error("calculateNextSpawnLocation can only be called when Player is in the world");
			}

			SpawnData data;
			SpawnerService* spawnerService = ServiceProvider::find<SpawnerService>(player);
			SpawnLocation* spawnLocation = spawnerService ? spawnerService->GetSpawnLocation(player, preferedSpawnName) : NULL;
			if (spawnLocation)
			{
				data.position = spawnLocation->getCoordinateFrame().translation;
				data.forceFieldDuration = spawnLocation->forcefieldDuration;
			}
			else
			{
				Extents extents = static_cast<ModelInstance*>(workspace)->computeExtentsWorld();
				data.position = Vector3(0.0f, 100.0f, 0.0f);
				if (!extents.contains(Vector3::zero()))
				{
					data.position.x += (extents.min().x + extents.max().x) * 0.5f;
					data.position.y += extents.min().y;
					data.position.z += (extents.min().z + extents.max().z) * 0.5f;
				}
				data.forceFieldDuration = 0;
			}

			static const Vector3 spaceNeeded(2.5f, 2.5f, 2.5f);
			ContactManager* contactManager = workspace->getWorld()->getContactManager();
			data.position = contactManager->findUpNearestLocationWithSpaceNeeded(
				static_cast<ModelInstance*>(workspace)->computeExtentsWorld().max().y, data.position, spaceNeeded);
			return data;
		}
	}

	// STUB: PLAYER 0x00555820
	// STUB: STUDIO 0x00601aa0
	void Player::loadCharacter(bool inGame, std::string preferedSpawnName)
	{
		if (DataModel::get(this) && Instance::fastDynamicCast<OverlayDataModel>(DataModel::get(this)))
			return;

		checkContextReadyToSpawnCharacter();

		Instances instances;
		blockingLoadInstances(ServiceProvider::create<ContentProvider>(this),
			DFFlag::CreateHumanoidRootNode ? ContentId::fromAssets("fonts/character3.rbxm")
				: ContentId::fromAssets("fonts/character.rbxm"), instances);

		if (instances.size() != 1)
		{
			FASTLOG(FLog::Network, "Player:LoadCharacter - Could not load character.rbxm");
			throw std::runtime_error("character.rbxm should contain a Character model");
		}

		shared_ptr<ModelInstance> model = Instance::fastSharedDynamicCast<ModelInstance>(instances[0]);
		if (!model)
			throw std::runtime_error("character.rbxm should contain a Character model");

		Humanoid* humanoid = Humanoid::modelIsCharacter(model.get());
		if (!humanoid)
			throw std::runtime_error("character.rbxm should contain a humanoid");

		{
			Instances sounds;
			blockingLoadInstances(ServiceProvider::create<ContentProvider>(this),
				ContentId::fromAssets("fonts/humanoidSound.rbxm"), sounds);
			std::for_each(sounds.begin(), sounds.end(), boost::bind(&setChildParent, _1, model));
		}

		if (inGame)
		{
			ServiceProvider::create<ContentProvider>(this)->loadContent(
				ContentId::fromAssets("fonts/humanoidHealth.rbxm"), 10.0f,
				boost::bind(&onCharacterScriptLoaded, _1, _2, model), static_cast<AsyncHttpQueue::ResultJob>(3));
		}

		{
			Instances animate;
			blockingLoadInstances(ServiceProvider::create<ContentProvider>(this),
				DFFlag::UseKeyframeHumanoidAnimations ? ContentId::fromAssets("fonts/humanoidAnimateLocalKeyframe.rbxm")
					: ContentId::fromAssets("fonts/humanoidAnimateLocal.rbxm"), animate);
			std::for_each(animate.begin(), animate.end(), boost::bind(&setChildParent, _1, model));
		}

		model->setName(getName());
		humanoid->buildJoints();
		Instance::propArchivable.setValue(model.get(), false);
		setCharacter(model.get());

		Workspace* workspace = ServiceProvider::find<Workspace>(this);
		model->setParent(workspace);
		// 2013 calls loadCharacterAppearance(!inGame) here (STUDIO 0x006014c0, not written yet).
		if (!inGame)
			humanoid->buildJoints();

		if (calculatesSpawnLocationEarly())
		{
			RBXASSERT(m_unk0x128);
			SpawnData data = *reinterpret_cast<SpawnData*>(m_unk0x128.get());
			// 2013 SpawnPlayer takes the Vector3; ours is declared with a CoordinateFrame.
			SpawnerService::SpawnPlayer(workspace, model, CoordinateFrame(data.position), data.forceFieldDuration);
			m_unk0x109 = true;
		}
		else
		{
			SpawnData data = calculateSpawnLocation(this, preferedSpawnName);
			reinterpret_cast<rbx::signal<void(G3D::Vector3)>&>(m_unk0x188)(data.position);
			SpawnerService::SpawnPlayer(workspace, model, CoordinateFrame(data.position), data.forceFieldDuration);
		}
	}

	// STUB: STUDIO 0x005fd7e0
	void Player::rebuildBackpack()
	{
		if (!Players::backendProcessing(this))
			throw std::runtime_error("rebuildBackpack can only be called by the backend server");

		while (Backpack* oldBackpack = findFirstChildOfType<Backpack>())
			oldBackpack->setParent(NULL);

		shared_ptr<Backpack> backpack = Creatable<Instance>::create<Backpack>();
		backpack->setParent(this);

		if (StarterPackService* starterPack = ServiceProvider::find<StarterPackService>(this))
			cloneGuiChildren(starterPack, backpack.get());

		if (StarterGear* starterGear = findFirstChildOfType<StarterGear>())
			cloneGuiChildren(starterGear, backpack.get());
	}

	// STUB: STUDIO 0x005f0870
	void Player::doFirstSpawnLocationCalculation(const ServiceProvider* serviceProvider, const std::string& preferedSpawnName)
	{
		RBXASSERT(m_unk0x128 == NULL);
		RBXASSERT(!m_unk0x109);

		m_unk0x10c = preferedSpawnName;

		if (Teams* teams = serviceProvider->find<Teams>())
			teams->assignNewPlayerToTeam(this);

		teamStatusChangedCallback = boost::bind(&Player::calculateNextSpawnLocationHelper,
			weak_from(this), serviceProvider);

		calculateNextSpawnLocation(serviceProvider);
	}

	// STUB: STUDIO 0x005de6c0
	void Player::calculateNextSpawnLocationHelper(weak_ptr<Player>& weakPlayer, const ServiceProvider* serviceProvider)
	{
		if (shared_ptr<Player> player = weakPlayer.lock())
			player->calculateNextSpawnLocation(serviceProvider);
	}

	// 2013 also reconnects m_unk0x84 to the chosen SpawnLocation's signal at +0x5c, so a changed
	// spawn is calculated again; that connection is not written.
	// STUB: STUDIO 0x005ed440
	void Player::calculateNextSpawnLocation(const ServiceProvider* serviceProvider)
	{
		SpawnData data = calculateSpawnLocation(this, m_unk0x109 ? std::string("") : m_unk0x10c);
		m_unk0x128.reset(reinterpret_cast<undefined4*>(new SpawnData(data)));
		reinterpret_cast<rbx::signal<void(G3D::Vector3)>&>(m_unk0x188)(data.position);
	}

	// Not written yet: fires and replicates the stats event (descriptor 0x00dd978c).
	// STUB: PLAYER 0x0053feb0
	void Player::reportStat(std::string stat)
	{
		STUB(0x0053feb0);
	}

} // namespace Network
} // namespace RBX

// Fast variables 2013 registers from this object (initializers from PLAYER 0x00a5f2d0, STUDIO 0x00b0c790).
#include "FastLog.h"
DYNAMIC_LOGVARIABLE(CrispUserIdExponentialBackoffLimitMultiplier, 0)
FASTFLAGVARIABLE(NetworkCharacterAppearanceParallelLoad, false)
DYNAMIC_FASTFLAGVARIABLE(UseKeyframeHumanoidAnimations, false)
DYNAMIC_FASTFLAGVARIABLE(ValidateCharacterAppearanceUrl, false)

#include "Util/AsyncHttpQueue.h"
#include "Util/Http.h"
#include "V8DataModel/DataModel.h"
#include "V8DataModel/HttpService.h"
#include "V8DataModel/Humanoid.h"
#include "V8DataModel/LuaWebService.h"
#include "V8DataModel/PlayerMouse.h"
#include "V8DataModel/TeleportService.h"
#include "V8DataModel/Workspace.h"
#include <boost/lexical_cast.hpp>
// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
#include "V8DataModel/Camera.h"
#include "V8DataModel/FriendService.h"
#include "V8DataModel/ModelInstance.h"
#include "V8Tree/Instance.h"
namespace RBX { namespace Network {
static Reflection::BoundFuncDesc<Player, void()> func_loadData(&Player::loadData, "LoadData", Security::LocalUser);
static Reflection::BoundFuncDesc<Player, void()> func_saveData(&Player::saveData, "SaveData", Security::LocalUser);
static Reflection::BoundFuncDesc<Player, void()> func_saveLeaderboardData(&Player::saveLeaderboardData, "SaveLeaderboardData", Security::LocalUser);
static Reflection::PropDescriptor<Player, int> prop_personalServerRank("PersonalServerRank", "Data", &Player::getPersonalServerRank, &Player::setPersonalServerRank, Reflection::PropertyDescriptor::SCRIPTING, Security::RobloxScript);
static Reflection::BoundYieldFuncDesc<Player, std::string()> func_getWebPersonalServerRank(&Player::getWebPersonalServerRank, "GetWebPersonalServerRank", Security::LocalUser);
static Reflection::BoundYieldFuncDesc<Player, bool(int)> func_setPersonalServerRank(&Player::setWebPersonalServerRank, "SetWebPersonalServerRank", "rank", Security::WritePlayer);
static Reflection::PropDescriptor<Player, int> prop_dataComplexity("DataComplexity", "Data", &Player::getDataComplexity, NULL, Reflection::PropertyDescriptor::UI);
static Reflection::PropDescriptor<Player, int> prop_dataComplexityLimit("DataComplexityLimit", "Data", &Player::getDataComplexityLimit, &Player::setDataComplexityLimit, Reflection::PropertyDescriptor::UI, Security::LocalUser);
static Reflection::PropDescriptor<Player, bool> prop_dataReady("DataReady", "Data", &Player::getDataReady, NULL, Reflection::PropertyDescriptor::UI);
static Reflection::BoundYieldFuncDesc<Player, bool()> func_waitForDataReady(&Player::waitForDataReady, "WaitForDataReady", Security::None);
static Reflection::BoundYieldFuncDesc<Player, bool()> func_dep_waitForDataReady(&Player::waitForDataReady_2013, "waitForDataReady", Security::None, Reflection::Descriptor::Attributes::deprecated(func_waitForDataReady));
static Reflection::BoundFuncDesc<Player, void(boost::shared_ptr<RBX::Instance>)> func_requestFriendship(&Player::requestFriendship, "RequestFriendship", "player", Security::RobloxScript);
static Reflection::BoundFuncDesc<Player, void(boost::shared_ptr<RBX::Instance>)> func_revokeFriendship(&Player::revokeFriendship, "RevokeFriendship", "player", Security::RobloxScript);
static Reflection::BoundFuncDesc<Player, boost::shared_ptr<RBX::Instance>()> func_getMouse(&Player::getMouseInstance, "GetMouse", Security::None);
static Reflection::BoundFuncDesc<Player, std::string(std::string)> func_loadString(&Player::loadString, "LoadString", "key", Security::None);
static Reflection::BoundFuncDesc<Player, void(std::string, std::string)> func_saveString(&Player::saveString, "SaveString", "key", "value", Security::None);
static Reflection::BoundFuncDesc<Player, bool(std::string)> func_loadBoolean(&Player::loadBoolean, "LoadBoolean", "key", Security::None);
static Reflection::BoundFuncDesc<Player, void(std::string, bool)> func_saveBoolean(&Player::saveBoolean, "SaveBoolean", "key", "value", Security::None);
static Reflection::BoundFuncDesc<Player, double(std::string)> func_loadNumber(&Player::loadNumber, "LoadNumber", "key", Security::None);
static Reflection::BoundFuncDesc<Player, void(std::string, double)> func_saveNumber(&Player::saveNumber, "SaveNumber", "key", "value", Security::None);
static Reflection::BoundFuncDesc<Player, boost::shared_ptr<RBX::Instance>(std::string)> func_loadInstance(&Player::loadInstance, "LoadInstance", "key", Security::None);
static Reflection::BoundFuncDesc<Player, void(std::string, boost::shared_ptr<RBX::Instance>)> func_saveInstance(&Player::saveInstance, "SaveInstance", "key", "value", Security::None);
static Reflection::BoundFuncDesc<Player, std::string(std::string)> dep_loadString(&Player::loadString_2013, "loadString", "key", Security::None, Reflection::Descriptor::Attributes::deprecated(func_loadString));
static Reflection::BoundFuncDesc<Player, void(std::string, std::string)> dep_saveString(&Player::saveString_2013, "saveString", "key", "value", Security::None, Reflection::Descriptor::Attributes::deprecated(func_saveString));
static Reflection::BoundFuncDesc<Player, bool(std::string)> dep_loadBoolean(&Player::loadBoolean_2013, "loadBoolean", "key", Security::None, Reflection::Descriptor::Attributes::deprecated(func_loadBoolean));
static Reflection::BoundFuncDesc<Player, void(std::string, bool)> dep_saveBoolean(&Player::saveBoolean_2013, "saveBoolean", "key", "value", Security::None, Reflection::Descriptor::Attributes::deprecated(func_saveBoolean));
static Reflection::BoundFuncDesc<Player, double(std::string)> dep_loadNumber(&Player::loadNumber_2013, "loadNumber", "key", Security::None, Reflection::Descriptor::Attributes::deprecated(func_loadNumber));
static Reflection::BoundFuncDesc<Player, void(std::string, double)> dep_saveNumber(&Player::saveNumber_2013, "saveNumber", "key", "value", Security::None, Reflection::Descriptor::Attributes::deprecated(func_saveNumber));
static Reflection::BoundFuncDesc<Player, boost::shared_ptr<RBX::Instance>(std::string)> dep_loadInstance(&Player::loadInstance_2013, "loadInstance", "key", Security::None, Reflection::Descriptor::Attributes::deprecated(func_loadInstance));
static Reflection::BoundFuncDesc<Player, void(std::string, boost::shared_ptr<RBX::Instance>)> dep_saveInstance(&Player::saveInstance_2013, "saveInstance", "key", "value", Security::None, Reflection::Descriptor::Attributes::deprecated(func_saveInstance));
static Reflection::BoundFuncDesc<Player, void(bool)> loadCharacterFunction(&Player::luaLoadCharacter, "LoadCharacter", "inGame", true, Security::None);
static Reflection::BoundFuncDesc<Player, void()> removeCharacterFunction(&Player::removeCharacter_reflected, "RemoveCharacter", Security::LocalUser);
static Reflection::BoundFuncDesc<Player, void(bool)> func_SetUnder13(&Player::setUnder13_reflected, "SetUnder13", "value", Security::Roblox);
static Reflection::BoundFuncDesc<Player, bool()> func_GetUnder13(&Player::getUnder13_reflected, "GetUnder13", Security::RobloxScript);
static Reflection::BoundFuncDesc<Player, void(bool)> func_SetSuperSafeChat(&Player::setSuperSafeChat_reflected, "SetSuperSafeChat", "value", Security::LocalUser);
static Reflection::BoundFuncDesc<Player, void(RBX::Network::Player::MembershipType)> func_SetMembershipType(&Player::setMembershipType_reflected, "SetMembershipType", "membershipType", Security::RobloxScript);
static Reflection::BoundFuncDesc<Player, void(int)> func_SetAccountAge(&Player::setAccountAge_reflected, "SetAccountAge", "accountAge", Security::LocalUser);
static Reflection::BoundFuncDesc<Player, void()> func_Kick(&Player::kick, "Kick", Security::None);
Reflection::RefPropDescriptor<Player, RBX::ModelInstance> prop_Character("Character", "Data", &Player::getDangerousCharacter, &Player::setCharacter);
static Reflection::PropDescriptor<Player, std::string> prop_characterAppearance("CharacterAppearance", "Data", &Player::getCharacterAppearance, &Player::setCharacterAppearance);
static Reflection::BoundFuncDesc<Player, void()> func_RemoveCharacterAppearance(&Player::removeCharacterAppearanceScript, "ClearCharacterAppearance", Security::None);
static Reflection::BoundFuncDesc<Player, void(boost::shared_ptr<RBX::Instance>)> func_LoadCharacterAppearanceScript(&Player::loadCharacterAppearanceScript, "LoadCharacterAppearance", "assetInstance", Security::None);
static Reflection::BoundFuncDesc<Player, float(G3D::Vector3)> func_CharacterDistance(&Player::distanceFromCharacter, "DistanceFromCharacter", "point", Security::None);
static Reflection::BoundFuncDesc<Player, RBX::FriendService::FriendStatus(boost::shared_ptr<RBX::Instance>)> func_GetFriendStatus(&Player::getFriendStatus, "GetFriendStatus", "player", Security::RobloxScript);
static Reflection::BoundYieldFuncDesc<Player, bool(int)> func_IsFriendsWith(&Player::isFriendsWith, "IsFriendsWith", "userId", Security::None);
static Reflection::BoundYieldFuncDesc<Player, bool(int)> dep_IsFriendsWith(&Player::isFriendsWith_2013, "isFriendsWith", "userId", Security::None, Reflection::Descriptor::Attributes::deprecated(func_IsFriendsWith));
static Reflection::BoundYieldFuncDesc<Player, bool(int)> func_IsBestFriendsWith(&Player::isBestFriendsWith, "IsBestFriendsWith", "userId", Security::None);
static Reflection::BoundYieldFuncDesc<Player, bool(int)> func_IsInGroup(&Player::isInGroup, "IsInGroup", "groupId", Security::None);
static Reflection::BoundYieldFuncDesc<Player, int(int)> func_getRankInGroup(&Player::getRankInGroup, "GetRankInGroup", "groupId", Security::None);
static Reflection::BoundYieldFuncDesc<Player, std::string(int)> func_getRoleInGroup(&Player::getRoleInGroup, "GetRoleInGroup", "groupId", Security::None);
static Reflection::PropDescriptor<Player, float> prop_DeprecatedMaxSimulationRadius("MaxSimulationRadius", "Data", &Player::getDeprecatedMaxSimulationRadius, &Player::setDeprecatedMaxSimulationRadius, Reflection::PropertyDescriptor::REPLICATE_ONLY, Security::LocalUser);
static Reflection::PropDescriptor<Player, bool> prop_appearanceDidLoad("AppearanceDidLoad", "Data", &Player::getAppearanceDidLoad, NULL, Reflection::PropertyDescriptor::UI, Security::RobloxScript);
static Reflection::EnumPropDescriptor<Player, RBX::Camera::CameraMode> prop_cameraMode("CameraMode", "Data", &Player::getCameraMode, &Player::setCameraMode);

// STUB: PLAYER 0x00556070
// STUB: STUDIO 0x006022f0
void Player::loadData()
{
	STUB(0x6022f0);
}

// STUB: PLAYER 0x005497e0
// STUB: STUDIO 0x005f5ec0
void Player::saveData()
{
	STUB(0x5f5ec0);
}

// STUB: PLAYER 0x00549940
// STUB: STUDIO 0x005f6020
void Player::saveLeaderboardData()
{
	STUB(0x5f6020);
}

// STUB: PLAYER 0x00549eb0
// STUB: STUDIO 0x005f6590
void Player::setPersonalServerRank(int value)
{
	if (value != personalServerRank && value >= 0 && value <= 255)
	{
		personalServerRank = value;
		if (PersonalServerService* service = ServiceProvider::find<PersonalServerService>(this))
			personalServerRank = service->getCurrentPrivilege(personalServerRank);
		if (personalServerRank >= 128)
			setHasGroupBuildTools(true);
		else
			setHasGroupBuildTools(false);
		raisePropertyChanged(prop_personalServerRank);
	}
}

// STUB: PLAYER 0x005493e0
// STUB: STUDIO 0x005f5ac0
void Player::getWebPersonalServerRank(boost::function<void(std::string)> resumeFunction, boost::function<void(std::string)> errorFunction)
{
	if (PersonalServerService* service = ServiceProvider::find<PersonalServerService>(this))
	{
		if (Players::backendProcessing(this))
		{
			if (DataModel* dataModel = DataModel::get(this))
				service->getRank(this, dataModel->getPlaceID(), resumeFunction, errorFunction);
			else
				errorFunction("getWebPersonalServerRank dataModel is nil");
		}
		else
			errorFunction("getWebPersonalServerRank should be called from server");
	}
	else
		errorFunction("Player is not in Workspace");
}

// STUB: PLAYER 0x005495e0
// STUB: STUDIO 0x005f5cc0
void Player::setWebPersonalServerRank(int arg1, boost::function<void(bool)> resumeFunction, boost::function<void(std::string)> errorFunction)
{
	if (PersonalServerService* service = ServiceProvider::find<PersonalServerService>(this))
	{
		if (Players::backendProcessing(this))
		{
			if (DataModel* dataModel = DataModel::get(this))
				service->setRank(this, dataModel->getPlaceID(), arg1, resumeFunction, errorFunction);
			else
				errorFunction("setWebPersonalServerRank dataModel is nil");
		}
		else
			errorFunction("setWebPersonalServerRank should be called from server");
	}
	else
		errorFunction("Player is not in Workspace");
}

// FUNCTION: PLAYER 0x00529160
// FUNCTION: STUDIO 0x005d9980
int Player::getDataComplexity() const
{
	if (persistentData)
		return persistentData->complexity;
	return 0;
}

// FUNCTION: PLAYER 0x00529130
// FUNCTION: STUDIO 0x005d9950
void Player::setDataComplexityLimit(int value)
{
	if (dataComplexityLimit != value)
	{
		dataComplexityLimit = value;
		if (persistentData)
			persistentData->setComplexityLimit(value);
		raisePropertyChanged(prop_dataComplexityLimit);
	}
}

bool Player::getDataReady() const
{
	return m_unk0x78;
}

void Player::waitForDataReady(boost::function<void(bool)> resumeFunction, boost::function<void(std::string)> errorFunction)
{
	STUB(0x7f0000e3);
}

void Player::waitForDataReady_2013(boost::function<void(bool)> resumeFunction, boost::function<void(std::string)> errorFunction)
{
	STUB(0x7f0000e4);
}

// STUB: PLAYER 0x0054ab60
// STUB: STUDIO 0x005f7240
boost::shared_ptr<RBX::Instance> Player::getMouseInstance()
{
	if (!m_unk0x1cc && this == Players::findLocalPlayer(this))
	{
		m_unk0x1cc = Creatable<Instance>::create<PlayerMouse>();
		m_unk0x1cc->lockParent();
		if (Workspace* workspace = ServiceProvider::find<Workspace>(this))
			static_cast<PlayerMouse*>(m_unk0x1cc.get())->setCommand(workspace->getCurrentMouseCommand());
	}
	return m_unk0x1cc;
}

int computeDataCost(const Reflection::Variant& value);

static void accumulateInstanceDataCost(shared_ptr<Instance> instance, int* result)
{
	*result += instance->getPersistentDataCost();
}

namespace {

void accumulateMapDataCost(const std::pair<const std::string, Reflection::Variant>& entry, int* result)
{
	*result += computeDataCost(entry.second);
}

void accumulateArrayDataCost(const Reflection::Variant& value, int* result)
{
	*result += computeDataCost(value);
}

}

// STUB: PLAYER 0x005bbf40
// STUB: STUDIO 0x0064cbb0
int computeDataCost(const Reflection::Variant& value)
{
	if (value.isType<std::string>())
		return std::max<int>(value.cast<std::string>().size() / 100, 1);
	if (value.isType<shared_ptr<Instance> >())
	{
		int result = 0;
		accumulateInstanceDataCost(value.get<shared_ptr<Instance> >(), &result);
		return result;
	}
	if (value.isType<shared_ptr<const Reflection::ValueMap> >())
	{
		shared_ptr<const Reflection::ValueMap> map = value.get<shared_ptr<const Reflection::ValueMap> >();
		int result = 0;
		std::for_each(map->begin(), map->end(), boost::bind(&accumulateMapDataCost, _1, &result));
		return result;
	}
	if (value.isType<shared_ptr<const Reflection::ValueArray> >())
	{
		shared_ptr<const Reflection::ValueArray> array = value.get<shared_ptr<const Reflection::ValueArray> >();
		int result = 0;
		std::for_each(array->begin(), array->end(), boost::bind(&accumulateArrayDataCost, _1, &result));
		return result;
	}
	return 1;
}

// STUB: PLAYER 0x005bc140
// STUB: STUDIO 0x0064cdb0
double PlayerDataStore::loadNumber(const std::string& key)
{
	std::map<std::string, Reflection::Variant>::iterator iter = values.find(key);
	if (iter != values.end() && iter->second.isType<double>())
		return iter->second.cast<double>();
	return 0.0;
}

// STUB: PLAYER 0x005bc190
// STUB: STUDIO 0x0064ce00
bool PlayerDataStore::saveNumber(const std::string& key, double value)
{
	std::map<std::string, Reflection::Variant>::iterator iter = values.find(key);
	if (iter == values.end() || !iter->second.isType<double>() || loadNumber(key) != value)
	{
		if (players->hasLeaderboardKey(key))
			leaderboardDirty = true;
		iter = values.find(key);
		if (iter != values.end())
			complexity -= computeDataCost(iter->second);
		values.erase(key);
		if (value != 0.0)
		{
			values[key] = value;
			int newComplexity = computeDataCost(values[key]) + complexity;
			if (newComplexity > complexityLimit)
			{
				values.erase(key);
				return false;
			}
			complexity = newComplexity;
		}
	}
	return true;
}

// STUB: PLAYER 0x005bc3b0
// STUB: STUDIO 0x0064d020
bool PlayerDataStore::loadBoolean(const std::string& key)
{
	std::map<std::string, Reflection::Variant>::iterator iter = values.find(key);
	if (iter != values.end() && iter->second.isType<bool>())
		return iter->second.cast<bool>();
	return false;
}

// STUB: PLAYER 0x005bc400
// STUB: STUDIO 0x0064d070
bool PlayerDataStore::saveBoolean(const std::string& key, bool value)
{
	std::map<std::string, Reflection::Variant>::iterator iter = values.find(key);
	if (iter != values.end())
		complexity -= computeDataCost(iter->second);
	values.erase(key);
	if (value)
	{
		values[key] = value;
		int newComplexity = computeDataCost(values[key]) + complexity;
		if (newComplexity > complexityLimit)
		{
			values.erase(key);
			return false;
		}
		complexity = newComplexity;
	}
	return true;
}

// STUB: PLAYER 0x005bc290
// STUB: STUDIO 0x0064cf00
std::string PlayerDataStore::loadString(const std::string& key)
{
	std::map<std::string, Reflection::Variant>::iterator iter = values.find(key);
	if (iter != values.end() && iter->second.isType<std::string>())
		return iter->second.cast<std::string>();
	return "";
}

// STUB: PLAYER 0x005bc310
// STUB: STUDIO 0x0064cf80
bool PlayerDataStore::saveString(const std::string& key, const std::string& value)
{
	std::map<std::string, Reflection::Variant>::iterator iter = values.find(key);
	if (iter != values.end())
		complexity -= computeDataCost(iter->second);
	values.erase(key);
	if (value != "")
	{
		values[key] = value;
		int newComplexity = computeDataCost(values[key]) + complexity;
		if (newComplexity > complexityLimit)
		{
			values.erase(key);
			return false;
		}
		complexity = newComplexity;
	}
	return true;
}

// STUB: PLAYER 0x005bc490
// STUB: STUDIO 0x0064d100
shared_ptr<Instance> PlayerDataStore::loadInstance(const std::string& key)
{
	std::map<std::string, Reflection::Variant>::iterator iter = values.find(key);
	if (iter != values.end() && iter->second.isType<shared_ptr<Instance> >())
		return iter->second.cast<shared_ptr<Instance> >()->clone(SerializationCreator);
	return shared_ptr<Instance>();
}

// STUB: PLAYER 0x005bc590
// STUB: STUDIO 0x0064d200
bool PlayerDataStore::saveInstance(const std::string& key, shared_ptr<Instance> value)
{
	std::map<std::string, Reflection::Variant>::iterator iter = values.find(key);
	if (iter != values.end())
		complexity -= computeDataCost(iter->second);
	values.erase(key);
	if (value)
	{
		shared_ptr<Instance> copy = value->clone(SerializationCreator);
		if (copy)
			values[key] = copy;
		int newComplexity = computeDataCost(values[key]) + complexity;
		if (newComplexity > complexityLimit)
		{
			values.erase(key);
			return false;
		}
		complexity = newComplexity;
	}
	return true;
}

// STUB: PLAYER 0x005296a0
// STUB: STUDIO 0x005d9ec0
std::string Player::loadString(std::string key)
{
	if (!Players::backendProcessing(this, true))
		throw std::runtime_error("LocalScripts cannot use LoadString");
	if (!m_unk0x78)
		throw std::runtime_error("Data for player not yet loaded, wait for DataReady");
	RBXASSERT(persistentData);
	return persistentData->loadString(key);
}

// STUB: PLAYER 0x005297d0
// STUB: STUDIO 0x005d9ff0
void Player::saveString(std::string key, std::string value)
{
	if (!Players::backendProcessing(this, true))
		throw std::runtime_error("LocalScripts cannot use SaveString");
	if (!m_unk0x78)
		throw std::runtime_error("Data for player not yet loaded, wait for DataReady");
	RBXASSERT(persistentData);
	if (!persistentData->saveString(key, value))
	{
		raisePropertyChanged(prop_dataComplexity);
		throw RBX::runtime_error("Exceeded DataComplexity limit for String key %s", key.c_str());
	}
	raisePropertyChanged(prop_dataComplexity);
}

// STUB: PLAYER 0x00529410
// STUB: STUDIO 0x005d9c30
bool Player::loadBoolean(std::string key)
{
	if (!Players::backendProcessing(this, true))
		throw std::runtime_error("LocalScripts cannot use LoadBoolean");
	if (!m_unk0x78)
		throw std::runtime_error("Data for player not yet loaded, wait for DataReady");
	RBXASSERT(persistentData);
	return persistentData->loadBoolean(key);
}

// STUB: PLAYER 0x00529530
// STUB: STUDIO 0x005d9d50
void Player::saveBoolean(std::string key, bool value)
{
	if (!Players::backendProcessing(this, true))
		throw std::runtime_error("LocalScripts cannot use SaveBoolean");
	if (!m_unk0x78)
		throw std::runtime_error("Data for player not yet loaded, wait for DataReady");
	RBXASSERT(persistentData);
	if (!persistentData->saveBoolean(key, value))
	{
		raisePropertyChanged(prop_dataComplexity);
		throw RBX::runtime_error("Exceeded DataComplexity limit for Boolean key %s", key.c_str());
	}
	raisePropertyChanged(prop_dataComplexity);
}

// STUB: PLAYER 0x00529180
// STUB: STUDIO 0x005d99a0
double Player::loadNumber(std::string key)
{
	if (!Players::backendProcessing(this, true))
		throw std::runtime_error("LocalScripts cannot use LoadNumber");
	if (!m_unk0x78)
		throw std::runtime_error("Data for player not yet loaded, wait for DataReady");
	RBXASSERT(persistentData);
	return persistentData->loadNumber(key);
}

// STUB: PLAYER 0x005292a0
// STUB: STUDIO 0x005d9ac0
void Player::saveNumber(std::string key, double value)
{
	if (!Players::backendProcessing(this, true))
		throw std::runtime_error("LocalScripts cannot use SaveNumber");
	if (!m_unk0x78)
		throw std::runtime_error("Data for player not yet loaded, wait for DataReady");
	RBXASSERT(persistentData);
	if (!persistentData->saveNumber(key, value))
	{
		raisePropertyChanged(prop_dataComplexity);
		throw RBX::runtime_error("Exceeded DataComplexity limit for Number key %s", key.c_str());
	}
	raisePropertyChanged(prop_dataComplexity);
}

// STUB: PLAYER 0x00529940
// STUB: STUDIO 0x005da160
boost::shared_ptr<RBX::Instance> Player::loadInstance(std::string key)
{
	if (!Players::backendProcessing(this, true))
		throw std::runtime_error("LocalScripts cannot use LoadInstance");
	if (!m_unk0x78)
		throw std::runtime_error("Data for player not yet loaded, wait for DataReady");
	RBXASSERT(persistentData);
	return persistentData->loadInstance(key);
}

// STUB: PLAYER 0x00529a70
// STUB: STUDIO 0x005da290
void Player::saveInstance(std::string key, boost::shared_ptr<RBX::Instance> value)
{
	if (!Players::backendProcessing(this, true))
		throw std::runtime_error("LocalScripts cannot use SaveInstance");
	if (!m_unk0x78)
		throw std::runtime_error("Data for player not yet loaded, wait for DataReady");
	if (!value)
		throw std::runtime_error("Cannot save a null instance");
	RBXASSERT(persistentData);
	if (!persistentData->saveInstance(key, value))
	{
		raisePropertyChanged(prop_dataComplexity);
		throw RBX::runtime_error("Exceeded DataComplexity limit for Instance key %s", key.c_str());
	}
	raisePropertyChanged(prop_dataComplexity);
}

std::string Player::loadString_2013(std::string arg1)
{
	STUB(0x7f0000ed);
	return std::string();
}

void Player::saveString_2013(std::string arg1, std::string arg2)
{
	STUB(0x7f0000ee);
}

bool Player::loadBoolean_2013(std::string arg1)
{
	STUB(0x7f0000ef);
	return bool();
}

void Player::saveBoolean_2013(std::string arg1, bool arg2)
{
	STUB(0x7f0000f0);
}

double Player::loadNumber_2013(std::string arg1)
{
	STUB(0x7f0000f1);
	return double();
}

void Player::saveNumber_2013(std::string arg1, double arg2)
{
	STUB(0x7f0000f2);
}

boost::shared_ptr<RBX::Instance> Player::loadInstance_2013(std::string arg1)
{
	STUB(0x7f0000f3);
	return boost::shared_ptr<RBX::Instance>();
}

void Player::saveInstance_2013(std::string arg1, boost::shared_ptr<RBX::Instance> arg2)
{
	STUB(0x7f0000f4);
}

// STUB: PLAYER 0x005561e0
// STUB: STUDIO 0x00602460
void Player::luaLoadCharacter(bool arg1)
{
	FASTLOG1(FLog::Network, "Player:luaLoadCharacter inGame(%d)", arg1);
	loadCharacter(arg1, "");
	RBXASSERT(Players::backendProcessing(this));
	if (Players::frontendProcessing(this))
		if (DataModel* dataModel = DataModel::get(this))
			dataModel->gameLoaded();
}

void Player::removeCharacter_reflected()
{
	STUB(0x7f0000f5);
}

void Player::setUnder13_reflected(bool arg1)
{
	STUB(0x7f0000f6);
}

bool Player::getUnder13_reflected()
{
	STUB(0x7f0000f7);
	return bool();
}

void Player::setSuperSafeChat_reflected(bool arg1)
{
	STUB(0x7f0000f8);
}

void Player::setMembershipType_reflected(RBX::Network::Player::MembershipType arg1)
{
	STUB(0x7f0000f9);
}

void Player::setAccountAge_reflected(int arg1)
{
	STUB(0x7f0000fa);
}

// FUNCTION: PLAYER 0x0054b9e0
// FUNCTION: STUDIO 0x005f80c0
void Player::kick()
{
	if (character)
		character->destroy();
	if (Players* players = ServiceProvider::find<Players>(this))
	{
		if (Players::frontendProcessing(this, false))
		{
			if (this != players->getLocalPlayer())
				throw std::runtime_error("Player:Kick() called from local script, but not on local player!");
			players->disconnectPlayerLocal(userId);
		}
		else
			players->disconnectPlayer(userId);
	}
	destroy();
}

RBX::ModelInstance* Player::getDangerousCharacter() const
{
	STUB(0x7f0000fb);
	return NULL;
}

// FUNCTION: PLAYER 0x00529ce0
// FUNCTION: STUDIO 0x005da500
void Player::setCharacterAppearance(const std::string& value)
{
	std::string appearance(value);
	if (DFFlag::ValidateCharacterAppearanceUrl)
	{
		std::string userIdString;
		std::string userIdPrefix("userId=");
		size_t pos = value.find(userIdPrefix);
		if (pos != std::string::npos)
		{
			pos += userIdPrefix.size();
			while (pos < value.size() && isdigit(value[pos]))
			{
				userIdString += value[pos];
				++pos;
			}
		}
		appearance = trim_trailing_slashes(GetBaseURL()) + "/Asset/CharacterFetch.ashx?" + userIdPrefix + userIdString;
	}
	if (appearance != characterAppearance)
	{
		characterAppearance = appearance;
		raisePropertyChanged(prop_characterAppearance);
	}
}

static void removeAppearanceChild(shared_ptr<Instance> child)
{
	if (!Instance::fastDynamicCast<CharacterAppearance>(child.get()))
	{
		if (!dynamic_cast<IEquipable*>(child.get()) || Instance::fastDynamicCast<Tool>(child.get()))
			return;
	}
	child->setParent(NULL);
}

// FUNCTION: PLAYER 0x00549e90
// FUNCTION: STUDIO 0x005f6570
void Player::removeCharacterAppearanceScript()
{
	if (character)
		character->visitChildren(&removeAppearanceChild);
}

// STUB: PLAYER 0x00551680
// STUB: STUDIO 0x005fd600
void Player::loadCharacterAppearanceScript(boost::shared_ptr<RBX::Instance> arg1)
{
	STUB(0x5fd600);
}

// FUNCTION: PLAYER 0x00549f30
// FUNCTION: STUDIO 0x005f6610
float Player::distanceFromCharacter(G3D::Vector3 point)
{
	if(character){
		if(const Instance* head = character->findConstFirstChildByName("Head")){
			if(const PartInstance* partHead = head->fastDynamicCast<PartInstance>()){
				return (point - partHead->getTranslationUi()).magnitude();
			}
		}
	}
	return 0.0f;
}

// STUB: PLAYER 0x0054ac70
// FUNCTION: STUDIO 0x005f7350
RBX::FriendService::FriendStatus Player::getFriendStatus(boost::shared_ptr<RBX::Instance> arg1)
{
	shared_ptr<Player> otherPlayer = Instance::fastSharedDynamicCast<Player>(arg1);
	if (!otherPlayer)
		throw std::runtime_error("player argument must be of type Player");

	Players* players = ServiceProvider::find<Players>(this);
	if (players && getParent() == players && otherPlayer->getParent() == players)
	{
		if (FriendService* friendService = ServiceProvider::find<FriendService>(this))
			return friendService->getFriendStatus(userId, otherPlayer->userId);
		return RBX::FriendService::FriendStatus();
	}
	throw std::runtime_error("Player objects must be children of 'Players'");
}

void Player::isFriendsWith(int arg1, boost::function<void(bool)> resumeFunction, boost::function<void(std::string)> errorFunction)
{
	STUB(0x7f0000fc);
}

void Player::isFriendsWith_2013(int arg1, boost::function<void(bool)> resumeFunction, boost::function<void(std::string)> errorFunction)
{
	STUB(0x7f0000fd);
}

// STUB: PLAYER 0x0054b0c0
// STUB: STUDIO 0x005f77a0
void Player::isBestFriendsWith(int otherUserId, boost::function<void(bool)> resumeFunction, boost::function<void(std::string)> errorFunction)
{
	isFriendsWith(otherUserId, resumeFunction, errorFunction);
}

// FUNCTION: PLAYER 0x0054b270
// FUNCTION: STUDIO 0x005f7950
void Player::isInGroup(int groupId, boost::function<void(bool)> resumeFunction, boost::function<void(std::string)> errorFunction)
{
	if (SocialService* service = ServiceProvider::create<SocialService>(this))
		service->isInGroup(userId, groupId, resumeFunction, errorFunction);
	else
		errorFunction("Player not in Workspace");
}

// FUNCTION: PLAYER 0x0054b420
// FUNCTION: STUDIO 0x005f7b00
void Player::getRankInGroup(int groupId, boost::function<void(int)> resumeFunction, boost::function<void(std::string)> errorFunction)
{
	if (SocialService* service = ServiceProvider::create<SocialService>(this))
		service->getRankInGroup(userId, groupId, resumeFunction, errorFunction);
	else
		errorFunction("Player not in Workspace");
}

// FUNCTION: PLAYER 0x0054b5d0
// FUNCTION: STUDIO 0x005f7cb0
void Player::getRoleInGroup(int groupId, boost::function<void(std::string)> resumeFunction, boost::function<void(std::string)> errorFunction)
{
	if (SocialService* service = ServiceProvider::create<SocialService>(this))
		service->getRoleInGroup(userId, groupId, resumeFunction, errorFunction);
	else
		errorFunction("Player not in Workspace");
}

// FUNCTION: PLAYER 0x008c0a40
// FUNCTION: STUDIO 0x007a6460
float Player::getDeprecatedMaxSimulationRadius() const
{
	return 0.f;
}

void Player::setDeprecatedMaxSimulationRadius(float value)
{
	STUB(0x7f0000fe);
}

// FUNCTION: PLAYER 0x00527450
// FUNCTION: STUDIO 0x005d7fb0
RBX::Camera::CameraMode Player::getCameraMode() const
{
	return (RBX::Camera::CameraMode)m_unk0x1d4;
}

// STUB: PLAYER 0x0054a810
// STUB: STUDIO 0x005f6ef0
void Player::setCameraMode(RBX::Camera::CameraMode value)
{
	if (m_unk0x1d4 != value)
	{
		m_unk0x1d4 = value;
		if (character)
			if (Humanoid* humanoid = character->findFirstChildOfType<Humanoid>())
				humanoid->setCameraMode(value);
		raisePropertyChanged(prop_cameraMode);
	}
}
}}

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX { namespace Network {




// FUNCTION: PLAYER 0x0054a2c0
// FUNCTION: STUDIO 0x005f69a0
void Player::checkContextReadyToSpawnCharacter()
{
	Workspace* workspace = ServiceProvider::find<Workspace>(this);
	DataModel* dataModel = DataModel::get(this);

	if (!workspace || !dataModel){
		FASTLOG(FLog::Error, "Player:LoadCharacter - Player not in the world");


		throw std::runtime_error("LoadCharacter can only be called when Player is in the world");
	}

	if (!Players::backendProcessing(this)){
		FASTLOG(FLog::Error, "Player:LoadCharacter - Backend server required");

		throw std::runtime_error("LoadCharacter can only be called by the backend server");
	}
}




}}

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX { namespace Network {
static Reflection::RemoteEventDesc<Player, void (bool, int)> event_RemoteFriendServiceSignal(&Player::remoteFriendServiceSignal, "RemoteFriendServiceSignal", "makeFriends", "userId", Security::RobloxScript, Reflection::RemoteEventCommon::REPLICATE_ONLY, Reflection::RemoteEventCommon::CLIENT_SERVER);
extern Reflection::BoundProp<std::string> prop_OsPlatform; // Players::createLocalPlayer sets it
Reflection::BoundProp<std::string> prop_OsPlatform("OsPlatform", "Data", &Player::osPlatform, Reflection::PropertyDescriptor::REPLICATE_ONLY, Security::RobloxScript);
// FUNCTION: PLAYER 0x0054a870
// FUNCTION: STUDIO 0x005f6f50
void Player::requestFriendship(boost::shared_ptr<RBX::Instance> arg1)
{
	shared_ptr<Player> otherPlayer;
	if (!(otherPlayer = Instance::fastSharedDynamicCast<Player>(arg1)))
		throw RBX::runtime_error("RequestFriendship should be passed a Player");
	event_RemoteFriendServiceSignal.fireAndReplicateEvent(this, true, otherPlayer->userId);
}

// FUNCTION: PLAYER 0x0054a9e0
// FUNCTION: STUDIO 0x005f70c0
void Player::revokeFriendship(boost::shared_ptr<RBX::Instance> arg1)
{
	shared_ptr<Player> otherPlayer;
	if (!(otherPlayer = Instance::fastSharedDynamicCast<Player>(arg1)))
		throw RBX::runtime_error("RevokeFriendship should be passed a Player");
	event_RemoteFriendServiceSignal.fireAndReplicateEvent(this, false, otherPlayer->userId);
}

static Reflection::EventDesc<Player, void (std::string, boost::shared_ptr<RBX::Instance>)> event_Chatted(&Player::chattedSignal, "Chatted", "message", "recipient", Security::None);
static Reflection::EventDesc<Player, void (boost::shared_ptr<RBX::Instance>)> event_CharacterAdded(&Player::characterAddedSignal, "CharacterAdded", "character", Security::None);
static Reflection::EventDesc<Player, void (boost::shared_ptr<RBX::Instance>)> event_CharacterRemoving(&Player::characterRemovingSignal, "CharacterRemoving", "character", Security::None);
static Reflection::EventDesc<Player, void (double)> event_Idled(&Player::idledSignal, "Idled", "time", Security::None);
static Reflection::EventDesc<Player, void (boost::shared_ptr<RBX::Instance>, RBX::FriendService::FriendStatus)> event_FriendStatusChanged(&Player::friendStatusChangedSignal, "FriendStatusChanged", "player", "friendStatus", Security::RobloxScript);
static Reflection::RemoteEventDesc<Player, void (std::string, std::string, std::string)> event_ScriptSecurityError(&Player::scriptSecurityErrorSignal, "ScriptSecurityError", "hash", "error", "stack", Security::LocalUser, Reflection::RemoteEventCommon::REPLICATE_ONLY, Reflection::RemoteEventCommon::CLIENT_SERVER);
static Reflection::RemoteEventDesc<Player, void (std::string, G3D::Vector3)> event_RemoteInsert(&Player::remoteInsertSignal, "RemoteInsert", "url", "position", Security::LocalUser, Reflection::RemoteEventCommon::REPLICATE_ONLY, Reflection::RemoteEventCommon::CLIENT_SERVER);
static Reflection::RemoteEventDesc<Player, void (std::string)> event_StatsAvailable(&Player::statsAvailableSignal, "StatsAvailable", "info", Security::LocalUser, Reflection::RemoteEventCommon::REPLICATE_ONLY, Reflection::RemoteEventCommon::CLIENT_SERVER);

}}
