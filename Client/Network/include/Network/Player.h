/* Network/Player.h — October 2013.
   Layout from the 2013 constructor PLAYER 0x00550d40 (operator new(0x1d8) in 0x00421940) and
   destructor 0x00553fa0, both not yet matched, so member types are the 2013 evidence named beside
   each member and the names come from the reflection descriptors that push the member's offset
   (dynamic initializers 0x00a5f720..0x00a60960) or stay placeholders:
     0xcc "SimulationRadius", 0xd0 "MaximumSimulationRadius" (BoundProp<float> ctor 0x005409d0),
     0xd4 "OsPlatform" (BoundProp<std::string> ctor 0x00540c50), 0x148 "ScriptSecurityError",
     0x150 "RemoteInsert", 0x160 "RemoteFriendServiceSignal", 0x170 "StatsAvailable",
     0x17c "Chatted", 0x180 "CharacterAdded", 0x184 "CharacterRemoving", 0x18c "Idled",
     0x190 "FriendStatusChanged". Signal signatures: the signal ctor/dtor names the ctor and dtor
     call (rtti/match rows), and iOS 10-29's EventDescImpl<…, Player, Sig> instantiations.
   Base: DescribedCreatable<Player, Instance, sPlayer> (RTTI says functionality 19, see below);
   Instance is 0x60 (Diagnostics::Countable<Player> sits at 0x60 as an empty base). */

#pragma once
#include "V8Tree/Service.h"

#include "Util/SystemAddress.h"
#include "V8Tree/Instance.h"
#include "Util/BrickColor.h"
#include "V8DataModel/FriendService.h"
#include "rbx/rbxtime.h"
#include "decomp.h"
#include <boost/function.hpp>
#include <boost/scoped_ptr.hpp>
#include <list>
#include <map>
#include "V8DataModel/Camera.h"
#include "V8DataModel/ModelInstance.h"
#include "Util/G3DCore.h"
#include "Util/NormalId.h"

namespace RBX {
// wave 25 fwd
class DataModel; class Mouse; class Backpack; class SpawnLocation; class ModelInstance; class PartInstance; class Primitive; class Adorn; class ServiceProvider;

	class ModelInstance;

namespace Network {

	extern const char* const sPlayer;

	class Players;

	// Pointee of Player+0x12c: the 2013 saved-data table behind Player's Load*/Save* functions
	// (STUDIO 0x0064cdb0-0x0064d3a0). The method names are placeholders.
	struct PlayerDataStore
	{
		std::map<std::string, Reflection::Variant> values; // 0x00
		Players* players;                                  // 0x0c
		bool leaderboardDirty;                             // 0x10
		int complexity;                                    // 0x14
		int complexityLimit;                               // 0x18

		__declspec(noinline) void setComplexityLimit(int value) { complexityLimit = value; }

		double loadNumber(const std::string& key);
		bool saveNumber(const std::string& key, double value);
		bool loadBoolean(const std::string& key);
		bool saveBoolean(const std::string& key, bool value);
		std::string loadString(const std::string& key);
		bool saveString(const std::string& key, const std::string& value);
		shared_ptr<Instance> loadInstance(const std::string& key);
		bool saveInstance(const std::string& key, shared_ptr<Instance> value);
	};

	// SIZE 0x1d8
	class Player
		// 2013 RTTI: functionality 19 (RUNTIME, DescribedCreatable<...$0BD@...>).
		: public DescribedCreatable<Player, Instance, sPlayer, Reflection::ClassDescriptor::RUNTIME>
		, public Diagnostics::Countable<Player> // ctor 0x00550d40 increments 0x00dd9e08 after the base
	{
	public:
		enum ChatMode
		{
			CHAT_MODE_MENU = 0,
			CHAT_MODE_TEXT_AND_MENU = 1,
		};

		enum MembershipType
		{
			MEMBERSHIP_NONE = 0,
			MEMBERSHIP_BUILDERS_CLUB = 1,
			MEMBERSHIP_TURBO_BUILDERS_CLUB = 2,
			MEMBERSHIP_OUTRAGEOUS_BUILDERS_CLUB = 3,
		};

		Player();
		~Player();

		shared_ptr<Instance> character;     // 0x60  dtor releases +0x64; PlayerChatLine and
			// Teams::updateTeamColor read it. 2013 type unproven (setCharacter takes ModelInstance*).
		BrickColor teamColor;               // 0x68  ctor 1; Teams::getTeamFromPlayer 0x007a4770
		bool neutral;                       // 0x6c  ctor true; getTeamFromPlayer 0x007a4774
		undefined4 m_unk0x70;               // 0x70  ctor 0
		int dataComplexityLimit;            // 0x74  ctor 45000; getDataComplexityLimit 0x00527390
		bool m_unk0x78;                     // 0x78  ctor false
		rbx::signals::scoped_connection m_unk0x7c; // 0x7c  dtor 0x00483de0
		rbx::signals::scoped_connection backendDiedSignalConnection; // 0x80  src2016:, onServiceProvider 0x00553a10 stores the
			// connection of connectDiedSignalBackend to onCharacterDied here
		rbx::signals::scoped_connection m_unk0x84; // 0x84  dtor 0x00483de0
		boost::function<void()> teamStatusChangedCallback; // 0x88  src2016:, confirmed by setTeamColor 0x00535090
			// (`if (f) f()` through function0<void>::operator() 0x00434c20)
		std::string characterAppearance;    // 0xa8  getCharacterAppearance 0x005273e0
		bool canLoadCharacterAppearance;    // 0xc4  ctor true; get 0x005273a0, set 0x00527790
		bool superSafeChat;                 // 0xc5  ctor false; setSuperSafeChat 0x00527620
		bool under13;                       // 0xc6  ctor true; getUnder13 0x00527410, setUnder13 0x00527690
		int userId;                         // 0xc8  ctor 0; getUserID 0x00527420 ("userId" descriptor)
		float simulationRadius;             // 0xcc  ctor 10.0f; "SimulationRadius" pushes 0xcc
		float maxSimulationRadius;          // 0xd0  ctor 1000.0f; "MaximumSimulationRadius" pushes 0xd0
		std::string osPlatform;             // 0xd4  "OsPlatform" pushes 0xd4
		bool hasGroupBuildTools;            // 0xf0  ctor false; setHasGroupBuildTools 0x00527760
		int personalServerRank;             // 0xf4  ctor 0; getPersonalServerRank 0x005273b0
		undefined4 m_unk0xf8;               // 0xf8  ctor 0
		bool appearanceDidLoad;             // 0xfc  ctor false; getAppearanceDidLoad 0x00527460
		RBX::SystemAddress m_unk0x100;      // 0x100 ctor default (-1, 0xffff); ServerReplicator::installRemotePlayer
			// 0x005722b0 stores RakNetToRbxAddress(remotePlayerId) (2016 keeps a RakNet address as remoteAddress)
		bool forceEarlySpawnLocationCalculation; // 0x108 ctor false; src2016:, confirmed by 0x00527890/0x005278a0
		bool m_unk0x109;                    // 0x109 ctor false
		std::string m_unk0x10c;             // 0x10c
		boost::scoped_ptr<undefined4> m_unk0x128; // 0x128 the dtor operator-deletes it and the ctor gives it an EH state
			// (scoped_ptr of a trivially destructible type; pointee unproven)
		shared_ptr<PlayerDataStore> persistentData; // 0x12c dtor releases +0x130; see PlayerDataStore
		std::list<boost::function<void()> > m_unk0x134; // 0x134 _Buynode 0x00694940, clear 0x005352c0
		Time m_unk0x140;                    // 0x140 ctor Time::now<0> 0x009bb680
		rbx::remote_signal<void(std::string, std::string, std::string)> scriptSecurityErrorSignal; // 0x148
		rbx::remote_signal<void(std::string, G3D::Vector3)> remoteInsertSignal;  // 0x150
		rbx::remote_signal<void()> connectDiedSignalBackend;                      // 0x158 src2016:, onServiceProvider 0x00553a10
		rbx::remote_signal<void(bool, int)> remoteFriendServiceSignal;            // 0x160
		rbx::remote_signal<void()> killPlayerSignal;                              // 0x168 src2016:, Players::onChildAdded 0x0056ff40 binds killPlayer
		rbx::remote_signal<void(std::string)> statsAvailableSignal;               // 0x170
		rbx::signals::scoped_connection m_unk0x178;                               // 0x178
		rbx::signal<void(std::string, shared_ptr<Instance>)> chattedSignal;  // 0x17c ctor 0x0052e7a0
		rbx::signal<void(shared_ptr<Instance>)> characterAddedSignal;        // 0x180 ctor 0x005257e0
		rbx::signal<void(shared_ptr<Instance>)> characterRemovingSignal;     // 0x184 ctor 0x005257e0
		rbx::signals::signal<void(G3D::Vector3)> m_unk0x188;                          // 0x188 ctor 0x0052e800
		rbx::signal<void(double)> idledSignal;                               // 0x18c ctor 0x0052e6c0
		rbx::signal<void(shared_ptr<Instance>, FriendService::FriendStatus)> friendStatusChangedSignal; // 0x190 iOS type; operator() 0x0053b500
		Time lastActivityTime;              // 0x198 ctor fldz/fstp qword; src2016:, registerLocalPlayerNotIdle 0x005276b0 stores Time::now<0>
		MembershipType membershipType;      // 0x1a0 ctor 0; get 0x00527440, set 0x00527800
		int accountAge;                     // 0x1a4 ctor 0; setAccountAge 0x00527830
		bool m_unk0x1a8;                    // 0x1a8 ctor false
		undefined4 m_unk0x1ac;              // 0x1ac ctor 0
		std::string m_unk0x1b0;             // 0x1b0 ctor ""
		shared_ptr<Instance> m_unk0x1cc;    // 0x1cc dtor releases +0x1d0 first; pointee type unproven
		undefined4 m_unk0x1d4;              // 0x1d4 ctor 0

		static Reflection::BoundProp<float> prop_SimulationRadius;    // PLAYER 0x00dd9b38 (getset 0x00dd9b60)
		static Reflection::BoundProp<float> prop_MaxSimulationRadius; // PLAYER 0x00dd8e18 (getset 0x00dd8e40)
		// "SuperSafeChatReplicate" (iOS name prop_SuperSafeChat); Players::onChildChanged watches it.
		static Reflection::PropDescriptor<Player, bool> prop_SuperSafeChat; // PLAYER 0x00dd8e44 (getset 0x00dd8e6c)

		// FUNCTION: PLAYER 0x005273c0
		// FUNCTION: STUDIO 0x005b7a80
		BrickColor getTeamColor() const { return teamColor; }

		// FUNCTION: PLAYER 0x005273d0
		// FUNCTION: STUDIO 0x005b7a90
		bool getNeutral() const { return neutral; }

		int getDataComplexityLimit() const;
		bool getCanLoadCharacterAppearance() const;
		void setCanLoadCharacterAppearance(bool value);
		int getPersonalServerRank() const;
		std::string getCharacterAppearance() const;
		// iOS: loadCharacter(bool, std::string); PLAYER 0x00555820, not written yet.
		void loadCharacter(bool inGame, std::string preferedSpawnName);
		bool getUnder13();
		void setUnder13(bool value);
		// Inline in 2013 (Players::friendServiceRequest 0x0056b960 inlines it); prop_userId's address-take
		// emits the out-of-line copy.
		// FUNCTION: PLAYER 0x00527420
		int getUserID() const { return userId; }
		bool isGuest() const;
		MembershipType getMembershipType() const;
		void setMembershipType(MembershipType value);
		int getAccountAge() const { return accountAge; }
		void setAccountAge(int value);
		bool getAppearanceDidLoad() const;
		bool getSuperSafeChat() const;
		void setSuperSafeChat(bool value);
		ChatMode getChatMode() const;
		bool getHasGroupBuildTools() const { return hasGroupBuildTools; }
		void setHasGroupBuildTools(bool value);

		/*override*/ virtual void setName(const std::string& value); // vtable+0x14
		/*override*/ virtual bool canClientCreate() { return true; }  // vtable+0x1c
		/*override*/ virtual void onServiceProvider(ServiceProvider* oldProvider, ServiceProvider* newProvider); // vtable+0x20
		/*override*/ virtual void verifySetParent(const Instance* newParent) const; // vtable+0x2c
		/*override*/ virtual bool askAddChild(const Instance* instance) const { return true; } // vtable+0x3c

		void onCharacterDied();
		void doPeriodicIdleCheck();
		void onCharacterChangedFrontend();
		void registerLocalPlayerNotIdle();

		void setForceEarlySpawnLocationCalculation();
		bool calculatesSpawnLocationEarly() const;
		void setTeamColor(BrickColor color);
		void setNeutral(bool neutral);

		void setCharacter(ModelInstance* value);
		void removeCharacter();

		void setSimulationRadius(float value);
		void setMaxSimulationRadius(float value);

		// iOS name; PLAYER 0x0053eab0 fires friendStatusChangedSignal. Called by Players::friendStatusChanged.
		void onFriendStatusChanged(shared_ptr<Instance> otherPlayer, FriendService::FriendStatus status);
		void reportStat(std::string stat);

		// iOS names; Players::onChildAdded 0x0056ff40 calls both (setUserId with ecx = player, one int).
		void setUserId(int value);   // PLAYER 0x0053ace0
		void rebuildGui();           // PLAYER 0x00551730

	public:
		void loadData();
		void saveData();
		void saveLeaderboardData();
		void setPersonalServerRank(int value);
		void getWebPersonalServerRank(boost::function<void(std::string)> resumeFunction, boost::function<void(std::string)> errorFunction);
		void setWebPersonalServerRank(int arg1, boost::function<void(bool)> resumeFunction, boost::function<void(std::string)> errorFunction);
		int getDataComplexity() const;
		void setDataComplexityLimit(int value);
		bool getDataReady() const;
		void waitForDataReady(boost::function<void(bool)> resumeFunction, boost::function<void(std::string)> errorFunction);
		void waitForDataReady_2013(boost::function<void(bool)> resumeFunction, boost::function<void(std::string)> errorFunction);
		void requestFriendship(boost::shared_ptr<RBX::Instance> arg1);
		void revokeFriendship(boost::shared_ptr<RBX::Instance> arg1);
		boost::shared_ptr<RBX::Instance> getMouseInstance();
		std::string loadString(std::string arg1);
		void saveString(std::string arg1, std::string arg2);
		bool loadBoolean(std::string arg1);
		void saveBoolean(std::string arg1, bool arg2);
		double loadNumber(std::string arg1);
		void saveNumber(std::string arg1, double arg2);
		boost::shared_ptr<RBX::Instance> loadInstance(std::string arg1);
		void saveInstance(std::string arg1, boost::shared_ptr<RBX::Instance> arg2);
		std::string loadString_2013(std::string arg1);
		void saveString_2013(std::string arg1, std::string arg2);
		bool loadBoolean_2013(std::string arg1);
		void saveBoolean_2013(std::string arg1, bool arg2);
		double loadNumber_2013(std::string arg1);
		void saveNumber_2013(std::string arg1, double arg2);
		boost::shared_ptr<RBX::Instance> loadInstance_2013(std::string arg1);
		void saveInstance_2013(std::string arg1, boost::shared_ptr<RBX::Instance> arg2);
		void luaLoadCharacter(bool arg1);
		void removeCharacter_reflected();
		void setUnder13_reflected(bool arg1);
		bool getUnder13_reflected();
		void setSuperSafeChat_reflected(bool arg1);
		void setMembershipType_reflected(RBX::Network::Player::MembershipType arg1);
		void setAccountAge_reflected(int arg1);
		void kick();
		RBX::ModelInstance* getDangerousCharacter() const;
		void setCharacterAppearance(const std::string& value);
		void removeCharacterAppearanceScript();
		void loadCharacterAppearanceScript(boost::shared_ptr<RBX::Instance> arg1);
		float distanceFromCharacter(G3D::Vector3 arg1);
		RBX::FriendService::FriendStatus getFriendStatus(boost::shared_ptr<RBX::Instance> arg1);
		void isFriendsWith(int arg1, boost::function<void(bool)> resumeFunction, boost::function<void(std::string)> errorFunction);
		void isFriendsWith_2013(int arg1, boost::function<void(bool)> resumeFunction, boost::function<void(std::string)> errorFunction);
		void isBestFriendsWith(int arg1, boost::function<void(bool)> resumeFunction, boost::function<void(std::string)> errorFunction);
		void isInGroup(int arg1, boost::function<void(bool)> resumeFunction, boost::function<void(std::string)> errorFunction);
		void getRankInGroup(int arg1, boost::function<void(int)> resumeFunction, boost::function<void(std::string)> errorFunction);
		void getRoleInGroup(int arg1, boost::function<void(std::string)> resumeFunction, boost::function<void(std::string)> errorFunction);
		float getDeprecatedMaxSimulationRadius() const;
		void setDeprecatedMaxSimulationRadius(float value);
		RBX::Camera::CameraMode getCameraMode() const;
		void setCameraMode(RBX::Camera::CameraMode value);
	public:
		void checkContextReadyToSpawnCharacter();
	public:	// --- 2016 members 2013 code calls (wave 25; no data, no new virtual slots) ---
		void loadInsertPanel(DataModel* dataModel);
		void fireWaitForDataReady();
		static void LoadDataResultHelper(boost::weak_ptr<Player> weakPlayer, shared_ptr<const Reflection::ValueMap> result);
		void loadDataResult(shared_ptr<const Reflection::ValueMap> result);
		enum ChatFilterType {
			CHAT_FILTER_WHITELIST,
			CHAT_FILTER_BLACKLIST
			};
		void doFirstSpawnLocationCalculation(const ServiceProvider* serviceProvider, const std::string& preferedSpawnName);
		void reportScriptSecurityError(const std::string& hash, const std::string& error, const std::string& stack);
		void killPlayer();
		shared_ptr<Mouse> getMouse() {
	STUB(0x7d0000d7);
	return shared_ptr<Mouse>();
}
		shared_ptr<const Reflection::ValueArray> loadList(std::string key);
		void saveList(std::string key, shared_ptr<const Reflection::ValueArray> value);
		shared_ptr<const RBX::Reflection::ValueMap> loadTable(std::string key);
		void saveTable(std::string key, shared_ptr<const RBX::Reflection::ValueMap> value);
		boost::shared_ptr<ModelInstance> getSharedCharacter() {
	STUB(0x7d0000d6);
	return boost::shared_ptr<ModelInstance>();
}
		ModelInstance* getCharacter() {return (ModelInstance*)character.get();}
		const ModelInstance* getConstCharacter() const {return (const ModelInstance*)character.get();}
		const SpawnLocation* getConstRespawnLocation() const {
	STUB(0x7d0000d5);
	return 0;
}
		SpawnLocation* getDangerousRespawnLocation() const {
	STUB(0x7d0000d4);
	return 0;
}
		void setRespawnLocation(SpawnLocation* value);
		bool getAutoJumpEnabled() const {
	STUB(0x7d0000d3);
	return bool();
}
		void setAutoJumpEnabled(bool value);
		const PartInstance* hasCharacterHead(CoordinateFrame& headPos) const;
		void giveBuildTools();
		void removeBuildTools();
		void setAppearanceLoaded();
		const Primitive* getConstCharacterRoot() const;
		static void setAppearanceParent(weak_ptr<Player> player, weak_ptr<Instance> instance, bool equipped);
		static void setGearParent(weak_ptr<Player> player, weak_ptr<Instance> instance, bool equipped);
		void setGameSessionID(std::string value);
		std::string getGameSessionID() {
	STUB(0x7d0000d2);
	return std::string();
}
		void setNameDisplayDistance(float value);
		float getNameDisplayDistance() const		{
	STUB(0x7d0000d1);
	return float();
}
		void setHealthDisplayDistance(float value);
		float getHealthDisplayDistance() const		{
	STUB(0x7d0000d0);
	return float();
}
		void setCameraMaxZoomDistance(float _cameraMaxZoomDistance);
		float getCameraMaxZoomDistance() const		{
	STUB(0x7d0000cf);
	return float();
}
		void setCameraMinZoomDistance(float _cameraMinZoomDistance);
		float getCameraMinZoomDistance() const		{
	STUB(0x7d0000ce);
	return float();
}
		void setDevEnableMouseLockOption(bool setting);
		bool getDevEnableMouseLockOption() const		{
	STUB(0x7d0000cd);
	return bool();
}
		//- void setDevTouchCameraMode(StarterPlayerService::DeveloperTouchCameraMovementMode setting);
//- StarterPlayerService::DeveloperTouchCameraMovementMode getDevTouchCameraMode() const		{
//- STUB(0x7d0000cc);
//- return StarterPlayerService::DeveloperTouchCameraMovementMode();
//- }
		//- void setDevComputerCameraMode(StarterPlayerService::DeveloperComputerCameraMovementMode setting);
//- StarterPlayerService::DeveloperComputerCameraMovementMode getDevComputerCameraMode() const		{
//- STUB(0x7d0000cb);
//- return StarterPlayerService::DeveloperComputerCameraMovementMode();
//- }
		//- void setDevCameraOcclusionMode(StarterPlayerService::DeveloperCameraOcclusionMode setting);
//- StarterPlayerService::DeveloperCameraOcclusionMode getDevCameraOcclusionMode() const		{
//- STUB(0x7d0000ca);
//- return StarterPlayerService::DeveloperCameraOcclusionMode();
//- }
		//- void setDevTouchMovementMode(StarterPlayerService::DeveloperTouchMovementMode setting);
//- StarterPlayerService::DeveloperTouchMovementMode getDevTouchMovementMode() const		{
//- STUB(0x7d0000c9);
//- return StarterPlayerService::DeveloperTouchMovementMode();
//- }
		//- void setDevComputerMovementMode(StarterPlayerService::DeveloperComputerMovementMode setting);
//- StarterPlayerService::DeveloperComputerMovementMode getDevComputerMovementMode() const		{
//- STUB(0x7d0000c8);
//- return StarterPlayerService::DeveloperComputerMovementMode();
//- }
		void updateSimulationRadius(float value);
		float getSimulationRadius() const {return simulationRadius;}
		float getMaxSimulationRadius() const {return maxSimulationRadius;}
		CoordinateFrame getCloudEditCameraCoordinateFrame() const {
	STUB(0x7d0000c7);
	return CoordinateFrame();
}
		void setCloudEditCameraCoordinateFrame(const CoordinateFrame& cframe);
		std::string getOsPlatform() const {return osPlatform;}
		void rebuildBackpack();
		void rebuildPlayerScripts();
		void createPlayerGui();
		Backpack* getPlayerBackpack();
		const Backpack* getConstPlayerBackpack() const;
		void luaJumpCharacter();
		void luaMoveCharacter(Vector2 walkDirection, float maxWalkDelta);
		void move(Vector3 walkVector, bool relativeToCamera);
		void removeCharacterAppearance();
		void loadCharacterAppearance(bool blockingCall);
		static void onLocalPlayerNotIdle(RBX::ServiceProvider* serviceProvider);
		void renderDPhysicsRegion(Adorn* adorn);
		void renderStreamedRegion(Adorn* adorn);
		void renderPartMovementPath(Adorn* adorn);
		static bool physicsOutBandwidthExceeded(const RBX::Instance* context);
		static double getNetworkBufferHealth(const RBX::Instance* context);
		void addToLoadingInstances(int newInstances) {
	STUB(0x7d0000c6);
}
		void removeFromLoadingInstances(int oldInstances) {
	STUB(0x7d0000c5);
}
		int getLoadingInstances() {
	STUB(0x7d0000c4);
	return int();
}
		bool getAppearanceDidLoadNonConst() { return appearanceDidLoad; }
		void setAppearanceDidLoad(bool value);
		bool getCharacterAppearanceLoaded() const {
	STUB(0x7d0000c3);
	return bool();
}
		void setCharacterAppearanceLoaded(bool value);
		void getFriendsOnline(int maxFriends, boost::function<void(shared_ptr<const Reflection::ValueArray>)> resumeFunction, boost::function<void(std::string)> errorFunction);
		void loadChatInfo();
		bool isChatInfoValid() const;
		ChatFilterType getChatFilterType() const;
		void setChatInfo(ChatFilterType filterType);
		//- void handleTeleportInternalSignal(TeleportService::TeleportState teleportState, shared_ptr<const Reflection::ValueTable> teleportInfo, shared_ptr<Instance> customLoadingGUI);
		//- void handleTeleportSignalBackend(TeleportService::TeleportState teleportState);
		//- const RakNet::SystemAddress& getRemoteAddress() const;
		const SystemAddress getRemoteAddressAsRbxAddress() const;
		//- void setRemoteAddress(const RakNet::SystemAddress& address);
		//- void onTeleport(TeleportService::TeleportState teleportState, int placeId, std::string instanceIdOrSpawnName);
		//- void onTeleportInternal(TeleportService::TeleportState teleportState, shared_ptr<const Reflection::ValueTable> teleportInfo, shared_ptr<Instance> customLoadingGUI = shared_ptr<Instance>());
		bool getTeleported() const {
	STUB(0x7d0000c2);
	return bool();
}
		bool getTeleportedIn() const {
	STUB(0x7d0000c1);
	return bool();
}
		void setTeleportedIn(bool value);
		int getFollowUserId() const {
	STUB(0x7d0000c0);
	return int();
}
		void setFollowUserId(int followUserId) {
	STUB(0x7d0000bf);
}
		void loadStarterGear();
		void destroy();
		//- void setupHumanoid(shared_ptr<Humanoid> humanoid);
		void characterChildAdded(shared_ptr<Instance> child);
		static void calculateNextSpawnLocationHelper(
			weak_ptr<Player>& weakPlayer, const ServiceProvider* serviceProvider);
		void calculateNextSpawnLocation(const ServiceProvider* serviceProvider);
		//- SpawnData calculateSpawnLocation(const std::string& preferedSpawnName);
		static void loadChatInfoInternal(weak_ptr<Player> weakPlayer);
	// --- end of 2016 members ---
	};

} // namespace Network
} // namespace RBX
