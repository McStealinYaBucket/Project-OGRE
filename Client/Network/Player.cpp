/* Network/Player.cpp — October 2013. Layout and evidence in Network/Player.h.
   TODO: the remaining descriptors and methods. */

#include "stdafx.h"

#include "Network/Player.h"
#include "Network/Players.h"
#include "FastLog.h"
#include "decomp.h"
#include <boost/bind.hpp>

DECOMP_SIZE_ASSERT(RBX::Network::Player, 0x1d8);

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
	// STUB: STUDIO 0x005fccd0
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

	// STUB: PLAYER 0x00551730
	// STUB: STUDIO 0x005fd6b0
	void Player::rebuildGui()
	{
		STUB(0x00551730);
	}

	// 765 bytes in 2013 (FastLogF, Humanoid::modelIsCharacter, rebuildBackpack/rebuildGui, the died
	// connection); not written yet. __declspec(noinline) is a stand-in, not 2013 code: it keeps VC9
	// from inlining this short stub into removeCharacter and onServiceProvider, as the real body is not.
	// STUB: PLAYER 0x00553710
	// STUB: STUDIO 0x005ff990
	__declspec(noinline) void Player::setCharacter(ModelInstance* value)
	{
		STUB(0x00553710);
		// Also a stand-in: one opaque call (the real body makes it too) so VC9 does not prove this
		// stub nothrow, which drops ~Player's body EH state (0x00553fa0 enters at state 0x1b).
		Players::backendProcessing(this, false);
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
























































































































































































































































































































	// FUNCTION: PLAYER 0x005276b0
	void Player::registerLocalPlayerNotIdle()
	{
		RBXASSERT(Players::frontendProcessing(this));
		lastActivityTime = Time::now<Time::Fast>();
	}

	// Not written yet; sits after registerLocalPlayerNotIdle's line-838 assert (descent).
	// STUB: PLAYER 0x00555820
	// STUB: STUDIO 0x00601aa0
	void Player::loadCharacter(bool inGame, std::string preferedSpawnName)
	{
		STUB(0x00555820);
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

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
#include "V8DataModel/Camera.h"
#include "V8DataModel/FriendService.h"
#include "V8DataModel/ModelInstance.h"
#include "V8Tree/Instance.h"
namespace RBX { namespace Network {
static Reflection::BoundFuncDesc<Player, void()> func_LoadData(&Player::loadData, "LoadData", Security::LocalUser);
static Reflection::BoundFuncDesc<Player, void()> func_SaveData(&Player::saveData, "SaveData", Security::LocalUser);
static Reflection::BoundFuncDesc<Player, void()> func_SaveLeaderboardData(&Player::saveLeaderboardData, "SaveLeaderboardData", Security::LocalUser);
static Reflection::PropDescriptor<Player, int> prop_PersonalServerRank("PersonalServerRank", "Data", &Player::getPersonalServerRank, &Player::setPersonalServerRank, Reflection::PropertyDescriptor::SCRIPTING, Security::RobloxScript);
static Reflection::BoundYieldFuncDesc<Player, std::string()> func_GetWebPersonalServerRank(&Player::getWebPersonalServerRank, "GetWebPersonalServerRank", Security::LocalUser);
static Reflection::BoundYieldFuncDesc<Player, bool(int)> func_SetWebPersonalServerRank(&Player::setWebPersonalServerRank, "SetWebPersonalServerRank", "rank", Security::WritePlayer);
static Reflection::PropDescriptor<Player, int> prop_DataComplexity("DataComplexity", "Data", &Player::getDataComplexity, NULL, Reflection::PropertyDescriptor::UI);
static Reflection::PropDescriptor<Player, int> prop_DataComplexityLimit("DataComplexityLimit", "Data", &Player::getDataComplexityLimit, &Player::setDataComplexityLimit, Reflection::PropertyDescriptor::UI, Security::LocalUser);
static Reflection::PropDescriptor<Player, bool> prop_DataReady("DataReady", "Data", &Player::getDataReady, NULL, Reflection::PropertyDescriptor::UI);
static Reflection::BoundYieldFuncDesc<Player, bool()> func_WaitForDataReady(&Player::waitForDataReady, "WaitForDataReady", Security::None);
static Reflection::BoundYieldFuncDesc<Player, bool()> func_waitForDataReady(&Player::waitForDataReady_2013, "waitForDataReady", Security::None, Reflection::Descriptor::Attributes::deprecated(func_WaitForDataReady));
static Reflection::BoundFuncDesc<Player, void(boost::shared_ptr<RBX::Instance>)> func_RequestFriendship(&Player::requestFriendship, "RequestFriendship", "player", Security::RobloxScript);
static Reflection::BoundFuncDesc<Player, void(boost::shared_ptr<RBX::Instance>)> func_RevokeFriendship(&Player::revokeFriendship, "RevokeFriendship", "player", Security::RobloxScript);
static Reflection::BoundFuncDesc<Player, boost::shared_ptr<RBX::Instance>()> func_GetMouse(&Player::getMouse, "GetMouse", Security::None);
static Reflection::BoundFuncDesc<Player, std::string(std::string)> func_LoadString(&Player::loadString, "LoadString", "key", Security::None);
static Reflection::BoundFuncDesc<Player, void(std::string, std::string)> func_SaveString(&Player::saveString, "SaveString", "key", "value", Security::None);
static Reflection::BoundFuncDesc<Player, bool(std::string)> func_LoadBoolean(&Player::loadBoolean, "LoadBoolean", "key", Security::None);
static Reflection::BoundFuncDesc<Player, void(std::string, bool)> func_SaveBoolean(&Player::saveBoolean, "SaveBoolean", "key", "value", Security::None);
static Reflection::BoundFuncDesc<Player, double(std::string)> func_LoadNumber(&Player::loadNumber, "LoadNumber", "key", Security::None);
static Reflection::BoundFuncDesc<Player, void(std::string, double)> func_SaveNumber(&Player::saveNumber, "SaveNumber", "key", "value", Security::None);
static Reflection::BoundFuncDesc<Player, boost::shared_ptr<RBX::Instance>(std::string)> func_LoadInstance(&Player::loadInstance, "LoadInstance", "key", Security::None);
static Reflection::BoundFuncDesc<Player, void(std::string, boost::shared_ptr<RBX::Instance>)> func_SaveInstance(&Player::saveInstance, "SaveInstance", "key", "value", Security::None);
static Reflection::BoundFuncDesc<Player, std::string(std::string)> func_loadString(&Player::loadString_2013, "loadString", "key", Security::None, Reflection::Descriptor::Attributes::deprecated(func_LoadString));
static Reflection::BoundFuncDesc<Player, void(std::string, std::string)> func_saveString(&Player::saveString_2013, "saveString", "key", "value", Security::None, Reflection::Descriptor::Attributes::deprecated(func_SaveString));
static Reflection::BoundFuncDesc<Player, bool(std::string)> func_loadBoolean(&Player::loadBoolean_2013, "loadBoolean", "key", Security::None, Reflection::Descriptor::Attributes::deprecated(func_LoadBoolean));
static Reflection::BoundFuncDesc<Player, void(std::string, bool)> func_saveBoolean(&Player::saveBoolean_2013, "saveBoolean", "key", "value", Security::None, Reflection::Descriptor::Attributes::deprecated(func_SaveBoolean));
static Reflection::BoundFuncDesc<Player, double(std::string)> func_loadNumber(&Player::loadNumber_2013, "loadNumber", "key", Security::None, Reflection::Descriptor::Attributes::deprecated(func_LoadNumber));
static Reflection::BoundFuncDesc<Player, void(std::string, double)> func_saveNumber(&Player::saveNumber_2013, "saveNumber", "key", "value", Security::None, Reflection::Descriptor::Attributes::deprecated(func_SaveNumber));
static Reflection::BoundFuncDesc<Player, boost::shared_ptr<RBX::Instance>(std::string)> func_loadInstance(&Player::loadInstance_2013, "loadInstance", "key", Security::None, Reflection::Descriptor::Attributes::deprecated(func_LoadInstance));
static Reflection::BoundFuncDesc<Player, void(std::string, boost::shared_ptr<RBX::Instance>)> func_saveInstance(&Player::saveInstance_2013, "saveInstance", "key", "value", Security::None, Reflection::Descriptor::Attributes::deprecated(func_SaveInstance));
static Reflection::BoundFuncDesc<Player, void(bool)> func_LoadCharacter(&Player::loadCharacter_reflected, "LoadCharacter", "inGame", true, Security::None);
static Reflection::BoundFuncDesc<Player, void()> func_RemoveCharacter(&Player::removeCharacter_reflected, "RemoveCharacter", Security::LocalUser);
static Reflection::BoundFuncDesc<Player, void(bool)> func_SetUnder13(&Player::setUnder13_reflected, "SetUnder13", "value", Security::Roblox);
static Reflection::BoundFuncDesc<Player, bool()> func_GetUnder13(&Player::getUnder13_reflected, "GetUnder13", Security::RobloxScript);
static Reflection::BoundFuncDesc<Player, void(bool)> func_SetSuperSafeChat(&Player::setSuperSafeChat_reflected, "SetSuperSafeChat", "value", Security::LocalUser);
static Reflection::BoundFuncDesc<Player, void(RBX::Network::Player::MembershipType)> func_SetMembershipType(&Player::setMembershipType_reflected, "SetMembershipType", "membershipType", Security::RobloxScript);
static Reflection::BoundFuncDesc<Player, void(int)> func_SetAccountAge(&Player::setAccountAge_reflected, "SetAccountAge", "accountAge", Security::LocalUser);
static Reflection::BoundFuncDesc<Player, void()> func_Kick(&Player::kick, "Kick", Security::None);
static Reflection::RefPropDescriptor<Player, RBX::ModelInstance> prop_Character("Character", "Data", &Player::getCharacter, &Player::setCharacter);
static Reflection::PropDescriptor<Player, std::string> prop_CharacterAppearance("CharacterAppearance", "Data", &Player::getCharacterAppearance, &Player::setCharacterAppearance);
static Reflection::BoundFuncDesc<Player, void()> func_ClearCharacterAppearance(&Player::clearCharacterAppearance, "ClearCharacterAppearance", Security::None);
static Reflection::BoundFuncDesc<Player, void(boost::shared_ptr<RBX::Instance>)> func_LoadCharacterAppearance(&Player::loadCharacterAppearance, "LoadCharacterAppearance", "assetInstance", Security::None);
static Reflection::BoundFuncDesc<Player, float(G3D::Vector3)> func_DistanceFromCharacter(&Player::distanceFromCharacter, "DistanceFromCharacter", "point", Security::None);
static Reflection::BoundFuncDesc<Player, RBX::FriendService::FriendStatus(boost::shared_ptr<RBX::Instance>)> func_GetFriendStatus(&Player::getFriendStatus, "GetFriendStatus", "player", Security::RobloxScript);
static Reflection::BoundYieldFuncDesc<Player, bool(int)> func_IsFriendsWith(&Player::isFriendsWith, "IsFriendsWith", "userId", Security::None);
static Reflection::BoundYieldFuncDesc<Player, bool(int)> func_isFriendsWith(&Player::isFriendsWith_2013, "isFriendsWith", "userId", Security::None, Reflection::Descriptor::Attributes::deprecated(func_IsFriendsWith));
static Reflection::BoundYieldFuncDesc<Player, bool(int)> func_IsBestFriendsWith(&Player::isBestFriendsWith, "IsBestFriendsWith", "userId", Security::None);
static Reflection::BoundYieldFuncDesc<Player, bool(int)> func_IsInGroup(&Player::isInGroup, "IsInGroup", "groupId", Security::None);
static Reflection::BoundYieldFuncDesc<Player, int(int)> func_GetRankInGroup(&Player::getRankInGroup, "GetRankInGroup", "groupId", Security::None);
static Reflection::BoundYieldFuncDesc<Player, std::string(int)> func_GetRoleInGroup(&Player::getRoleInGroup, "GetRoleInGroup", "groupId", Security::None);
static Reflection::PropDescriptor<Player, float> prop_MaxSimulationRadius_("MaxSimulationRadius", "Data", &Player::getMaxSimulationRadius_, &Player::setMaxSimulationRadius_, Reflection::PropertyDescriptor::REPLICATE_ONLY, Security::LocalUser);
static Reflection::PropDescriptor<Player, bool> prop_AppearanceDidLoad("AppearanceDidLoad", "Data", &Player::getAppearanceDidLoad, NULL, Reflection::PropertyDescriptor::UI, Security::RobloxScript);
static Reflection::EnumPropDescriptor<Player, RBX::Camera::CameraMode> prop_CameraMode("CameraMode", "Data", &Player::getCameraMode, &Player::setCameraMode);

// STUB: STUDIO 0x006022f0
void Player::loadData()
{
}

// STUB: STUDIO 0x005f5ec0
void Player::saveData()
{
}

// STUB: STUDIO 0x005f6020
void Player::saveLeaderboardData()
{
}

// STUB: STUDIO 0x005f6590
void Player::setPersonalServerRank(int value)
{
}

// STUB: STUDIO 0x005f5ac0
void Player::getWebPersonalServerRank(boost::function<void(std::string)> resumeFunction, boost::function<void(std::string)> errorFunction)
{
}

// STUB: STUDIO 0x005f5cc0
void Player::setWebPersonalServerRank(int arg1, boost::function<void(bool)> resumeFunction, boost::function<void(std::string)> errorFunction)
{
}

// STUB: STUDIO 0x005d9980
int Player::getDataComplexity() const
{
	return int();
}

// STUB: STUDIO 0x005d9950
void Player::setDataComplexityLimit(int value)
{
}

bool Player::getDataReady() const
{
	return bool();
}

void Player::waitForDataReady(boost::function<void(bool)> resumeFunction, boost::function<void(std::string)> errorFunction)
{
}

void Player::waitForDataReady_2013(boost::function<void(bool)> resumeFunction, boost::function<void(std::string)> errorFunction)
{
}

// STUB: STUDIO 0x005f6f50
void Player::requestFriendship(boost::shared_ptr<RBX::Instance> arg1)
{
}

// STUB: STUDIO 0x005f70c0
void Player::revokeFriendship(boost::shared_ptr<RBX::Instance> arg1)
{
}

// STUB: STUDIO 0x005f7240
boost::shared_ptr<RBX::Instance> Player::getMouse()
{
	return boost::shared_ptr<RBX::Instance>();
}

std::string Player::loadString(std::string arg1)
{
	return std::string();
}

void Player::saveString(std::string arg1, std::string arg2)
{
}

bool Player::loadBoolean(std::string arg1)
{
	return bool();
}

void Player::saveBoolean(std::string arg1, bool arg2)
{
}

double Player::loadNumber(std::string arg1)
{
	return double();
}

void Player::saveNumber(std::string arg1, double arg2)
{
}

boost::shared_ptr<RBX::Instance> Player::loadInstance(std::string arg1)
{
	return boost::shared_ptr<RBX::Instance>();
}

void Player::saveInstance(std::string arg1, boost::shared_ptr<RBX::Instance> arg2)
{
}

std::string Player::loadString_2013(std::string arg1)
{
	return std::string();
}

void Player::saveString_2013(std::string arg1, std::string arg2)
{
}

bool Player::loadBoolean_2013(std::string arg1)
{
	return bool();
}

void Player::saveBoolean_2013(std::string arg1, bool arg2)
{
}

double Player::loadNumber_2013(std::string arg1)
{
	return double();
}

void Player::saveNumber_2013(std::string arg1, double arg2)
{
}

boost::shared_ptr<RBX::Instance> Player::loadInstance_2013(std::string arg1)
{
	return boost::shared_ptr<RBX::Instance>();
}

void Player::saveInstance_2013(std::string arg1, boost::shared_ptr<RBX::Instance> arg2)
{
}

// STUB: STUDIO 0x00602460
void Player::loadCharacter_reflected(bool arg1)
{
}

void Player::removeCharacter_reflected()
{
}

void Player::setUnder13_reflected(bool arg1)
{
}

bool Player::getUnder13_reflected()
{
	return bool();
}

void Player::setSuperSafeChat_reflected(bool arg1)
{
}

void Player::setMembershipType_reflected(RBX::Network::Player::MembershipType arg1)
{
}

void Player::setAccountAge_reflected(int arg1)
{
}

// STUB: STUDIO 0x005f80c0
void Player::kick()
{
}

RBX::ModelInstance* Player::getCharacter() const
{
	return NULL;
}

// STUB: STUDIO 0x005da500
void Player::setCharacterAppearance(std::string value)
{
}

// STUB: STUDIO 0x005f6570
void Player::clearCharacterAppearance()
{
}

// STUB: STUDIO 0x005fd600
void Player::loadCharacterAppearance(boost::shared_ptr<RBX::Instance> arg1)
{
}

// STUB: STUDIO 0x005f6610
float Player::distanceFromCharacter(G3D::Vector3 arg1)
{
	return float();
}

// STUB: STUDIO 0x005f7350
RBX::FriendService::FriendStatus Player::getFriendStatus(boost::shared_ptr<RBX::Instance> arg1)
{
	return RBX::FriendService::FriendStatus();
}

void Player::isFriendsWith(int arg1, boost::function<void(bool)> resumeFunction, boost::function<void(std::string)> errorFunction)
{
}

void Player::isFriendsWith_2013(int arg1, boost::function<void(bool)> resumeFunction, boost::function<void(std::string)> errorFunction)
{
}

// STUB: STUDIO 0x005f77a0
void Player::isBestFriendsWith(int arg1, boost::function<void(bool)> resumeFunction, boost::function<void(std::string)> errorFunction)
{
}

// STUB: STUDIO 0x005f7950
void Player::isInGroup(int arg1, boost::function<void(bool)> resumeFunction, boost::function<void(std::string)> errorFunction)
{
}

// STUB: STUDIO 0x005f7b00
void Player::getRankInGroup(int arg1, boost::function<void(int)> resumeFunction, boost::function<void(std::string)> errorFunction)
{
}

// STUB: STUDIO 0x005f7cb0
void Player::getRoleInGroup(int arg1, boost::function<void(std::string)> resumeFunction, boost::function<void(std::string)> errorFunction)
{
}

// STUB: STUDIO 0x007a6460
float Player::getMaxSimulationRadius_() const
{
	return float();
}

void Player::setMaxSimulationRadius_(float value)
{
}

// STUB: STUDIO 0x005d7fb0
RBX::Camera::CameraMode Player::getCameraMode() const
{
	return RBX::Camera::CameraMode();
}

// STUB: STUDIO 0x005f6ef0
void Player::setCameraMode(RBX::Camera::CameraMode value)
{
}
}}
