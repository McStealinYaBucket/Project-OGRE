/* Humanoid.h -- October 2013. The March 2016 class; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2007 ROBLOX Corporation, All Rights Reserved */

#pragma once
#include "Util/G3DCore.h"
#include "V8Tree/Instance.h"
#include "V8Tree/Service.h"

#include "V8DataModel/ICharacterSubject.h"
#include "V8DataModel/ContentFilter.h"
#include "decomp.h"
#include "V8DataModel/IModelModifier.h"
#include "V8DataModel/PartInstance.h"
#include "V8DataModel/Tool.h"
#include "V8World/KernelJoint.h"
#include "V8World/Primitive.h"
#include "Util/SteppedInstance.h"
#include "GfxBase/IAdornable.h"
#include "V8DataModel/RunService.h"
#include "Util/ContentFilter.h"
#include "Util/HeapValue.h"
#include "Humanoid/StatusInstance.h"
#include "Humanoid/HumanoidState.h"

namespace RBX {
	class World;
	class RunService;
	class Controller;
	class Primitive;
	class PartInstance;
	class ModelInstance;
	class JointInstance;
	class DataModelMesh;
	class Decal;
	class Weld;
	class Animator;

	namespace HUMAN {
		class HumanoidState;
	}

	namespace Soundscape {
		class SoundChannel;
	}

	extern const char* const sHumanoid;
	class Humanoid 
		: public DescribedCreatable<Humanoid, Instance, sHumanoid>
		, public KernelJoint		// Implements "computeForce"
		, public IAdornable
		, public ICharacterSubject
		, public IModelModifier
		, public IStepped
	{
	public:
		enum NameOcclusion
		{
			NAME_OCCLUSION_NONE = 0,
			NAME_OCCLUSION_ENEMY = 1,
			NAME_OCCLUSION_ALL = 2,
		};

		enum HumanoidDisplayDistanceType
		{
			HUMANOID_DISPLAY_DISTANCE_TYPE_VIEWER = 0,
			HUMANOID_DISPLAY_DISTANCE_TYPE_SUBJECT = 1,
			HUMANOID_DISPLAY_DISTANCE_TYPE_NONE = 2,
		};

		enum HumanoidRigType
		{
			HUMANOID_RIG_TYPE_R6 = 0,
			HUMANOID_RIG_TYPE_R15 = 1,
		};
	private:
        friend unsigned int HUMAN::HumanoidState::checkComputeEvent(); // only used to check for exploits.

		typedef DescribedCreatable<Humanoid, Instance, sHumanoid> Super;

	public:
		enum Status
		{
			POISON_STATUS = 0,
			CONFUSION_STATUS = 1,
		};
	private:

		/////////////////////////////////////////////
		// REFLECTED DATA
	// 2013 fields, in the order the constructor (STUDIO 0x00823c60) stores them. Offsets are read from it; names are
	// 2016's by type and default value.
	World* world;							// 0x188
	std::string unkString18c;				// 0x18c
	PartInstance* seatPart;					// 0x1a8 seat the humanoid is sitting in
	shared_ptr<PartInstance> walkToPart;	// 0x1ac if null, then use the walk speed control
	Vector3 walkToPoint;					// 0x1b4 in part coordinate Frame
	Vector3 walkDirection;					// 0x1c0 x == xvalue, y == 0, z== zvalue
	Vector3 targetPoint;					// 0x1cc
	Vector3 replicatedTargetPoint;			// 0x1d8
	float walkAngleError;					// 0x1e4
	HeapValue<float> walkSpeed;				// 0x1e8 16
	HeapValue<float> percentWalkSpeed;		// 0x1ec 1
	HeapValue<float> health;				// 0x1f0 100
	HeapValue<float> maxHealth;				// 0x1f4 100
	bool torsoArrived;						// 0x1f8
	bool jump;
	bool autoJump;
	bool sit;
	bool touchedHard;
	bool strafe;
	bool localSimulating;					// 0x1fe am I simulating this humanoid?
	bool ownedByLocalPlayer;				// 0x1ff is this my own humanoid?
	bool typing;							// 0x200
	bool platformStanding;					// 0x201
	int ragdollCriteria;					// 0x204 0x22
	int numContacts;						// 0x208 Used to signal nearlyTouched event
	NameOcclusion nameOcclusion;			// 0x20c
	std::string displayText;				// 0x210
	ContentFilter::FilterResult filterState;	// 0x22c
	// 0x230: how much of a walk-to goal is set; the humanoid walks to it only with both (names are ours).
	enum WalkMode { WALK_DIRECTION = 0, WALK_HAS_PART = 1, WALK_HAS_POINT = 2, WALK_TO_GOAL = 3 };
	WalkMode walkMode;						// 0x230
	int walkTimer;							// 0x234 steps left to reach the goal
	bool clickToWalkEnabled;				// 0x238 true
	bool hadNeck;							// 0x239 has this humanoid ever had a neck?  Only break joints on death if so
	bool hadHealth;							// 0x23a has this humanoid ever had health > 0?  Only break joints on death if so
	shared_ptr<PartInstance> appendageCache[7];	// 0x23c
	shared_ptr<PartInstance> baseInstance;	// 0x274
	rbx::signals::scoped_connection characterChildAdded;	// 0x27c
	rbx::signals::scoped_connection characterChildRemoved;	// 0x280
	shared_ptr<Animator> animator;			// position not read from the bytes
	shared_ptr<HUMAN::HumanoidState> currentState;	// 0x28c
	HUMAN::StateType previousState;			// 0x294
public:
	rbx::signal<void(Status)> statusAddedSignal;				// 0x298
	rbx::signal<void(Status)> statusRemovedSignal;
	rbx::signal<void(std::string)> customStatusAddedSignal;
	rbx::signal<void(std::string)> customStatusRemovedSignal;
	rbx::remote_signal<void(shared_ptr<Instance>)> serverEquipToolSignal;	// 0x2a8
	rbx::signal<void()> diedSignal;								// 0x2b0
	rbx::signal<void()> unkSignal2b4;
	rbx::signal<void(float)> runningSignal;						// 0x2b8 state change scripts
	rbx::signal<void(float)> climbingSignal;
	rbx::signal<void(float)> swimmingSignal;
	rbx::signal<void(bool)> jumpingSignal;						// 0x2c4 state change scripts
	rbx::signal<void(bool)> freeFallingSignal;
	rbx::signal<void(bool)> gettingUpSignal;
	rbx::signal<void(bool)> strafingSignal;
	rbx::signal<void(bool)> fallingDownSignal;
	rbx::signal<void(bool)> ragdollSignal;
	rbx::signal<void(bool)> seatedSignal;
	rbx::signal<void(bool)> platformStandingSignal;
	rbx::signal<void(float)> healthChangedSignal;				// 0x2e4
	rbx::signal<void()> doneSittingSignal;						// 0x2e8
	rbx::signal<void()> donePlatformStandingSignal;				// 0x2ec
private:




		
		//- ContentFilter::FilterResult filterState;

		///////////////////////////////////////////////
		// INTERNAL DATA
		// Controller interface - server side
		Vector3 getDeltaToGoal() const;
		void setWalkMode(bool walking);
		void stepWalkMode();
		


		// Humanoid Network Floor Platforms

		// hack - easiest place to update is on query of had neck


		void updateHadHealth() {
			hadHealth = hadHealth || (health > 0.0f);
		}

		typedef enum {TORSO, HEAD, RIGHT_ARM, LEFT_ARM, RIGHT_LEG, LEFT_LEG, VISIBLE_TORSO, APPENDAGE_COUNT} AppendageType;


		void onEvent_ChildModified(shared_ptr<Instance> child);

		void updateSiblingPropertyListener(shared_ptr<PartInstance> sibling);
		void onEvent_SiblingPropertyChanged(const RBX::Reflection::PropertyDescriptor* desc);



		void setCachePointerByType(AppendageType appendage, PartInstance *part);
		void updateBaseInstance();

		const PartInstance* getConstAppendageSlow(AppendageType appendage) const;
		PartInstance* getAppendageFast(AppendageType appendage, shared_ptr<PartInstance>& appendagePart);
		PartInstance* getAppendageSlow(AppendageType appendage);


		Animator* getAnimator();

		void updateLocalSimulating();					// Do I need to simulate this humanoid?

		void onLocalHumanoidEnteringWorkspace();

		void onCFrameChangedFromReflection();

		bool hasWalkToPoint(Vector3& worldPosition) const;
	
		bool canClickToWalk() const;

		void setLocalTransparencyModifier(float transparencyModifier) const;

		void setWalkDirectionInternal(const Vector3& value, bool raiseSignal);
		void setJumpInternal(bool value, bool replicate);


		///////////////////////////////////////////////////////////////////////////
		// Instance
		/*override*/ bool askSetParent(const Instance* instance) const;
		/*override*/ void onAncestorChanged(const AncestorChanged& event);
		/*override*/ void setName(const std::string& value);
		/*override*/ void onServiceProvider(ServiceProvider* oldProvider, ServiceProvider* newProvider);
		/*override*/ void onDescendantAdded(Instance* instance);
		/*override*/ void onDescendantRemoving(const shared_ptr<Instance>& instance);

		///////////////////////////////////////////////////////////////////////////
		// IAdornable
		/*override*/ bool shouldRender3dAdorn() const {return true;}
		/*override*/ bool shouldRender3dSortedAdorn() const {return true;}
		/*override*/ Vector3 render3dSortedPosition() const;
		/*override*/ void render3dAdorn(Adorn* adorn);
		/*override*/ void render3dSortedAdorn(Adorn* adorn);

		void renderMultiplayer(Adorn* adorn, const RBX::Camera& camera);

		void renderBillboard(Adorn* adorn, const RBX::Camera& camera);
		void renderBillboardImpl(Adorn* adorn, const Vector2& screenLoc, float fontSize, const Color3& nameTagColor, float nameAlpha, float healthAlpha);

		///////////////////////////////////////////////////////////////////////////
		// SteppedInstance
		/*override*/ void onStepped(const Stepped& event);

		///////////////////////////////////////////////////////////////////////////
		// KernelJoint / Connector
		/*override*/ void computeForce(bool throttling);
		/*override*/ Body* getEngineBody()						{return getRootBodyFast();}
		//- /*override*/ virtual KernelType getConnectorKernelType() const {
//- STUB(0x7d000095);
//- return KernelType();
//- }

		///////////////////////////////////////////////////////////////////////////
		// ILocation
		/*override*/ CoordinateFrame getLocation();

		///////////////////////////////////////////////////////////////////////////
		// CameraSubject
		/*override*/ CoordinateFrame getRenderLocation();
		/*override*/ Vector3 getRenderSize();

		///////////////////////////////////////////////////////////////////////////
		// ICharacterSubject 
		/*override*/ float getYAxisRotationalVelocity() const; // used for camera control
		/*override*/ void setFirstPersonRotationalVelocity(const Vector3& desiredLook, bool firstPersonOn);
		/*override*/ void getSelectionIgnorePrimitives(std::vector<const Primitive*>& primitives);
		/*override*/ virtual bool hasFocusCoord() const {return getHeadSlow() != NULL;}

		// Humanoid Platform Networking
		bool validateNetworkUpdateDistance(PartInstance* floorPart, CoordinateFrame& previousFloorPosition, float& netDt);
		void truncateDisplacementIfObstacle(PartInstance* floorPart, Vector3& newCharPosition, const Vector3& previousCharPosition);
		Vector3 getSimulatedFrictionVelocityOffset(PartInstance* floorPart, Vector3& newCharPosition, const Vector3& previousCharPosition, const Vector3& charPosInFloorSpace, const RBX::Velocity& previousFloorVelocity, float& netDt);
		const Velocity getHumanoidRelativeVelocityToPart(Primitive* floorPrim);
	
	public:
		void updateNetworkFloorPosition(PartInstance* floorPart, CoordinateFrame& previousFloorPosition, RBX::Velocity& lastFloorVelocity, float& netDt);
		bool shouldNotApplyFloorVelocity(Primitive* floorPrim);
		bool primitiveIsLastFloor(Primitive* prim);
		void updateFloorSimPhaseCharVelocity(Primitive* floorPrim);
		// End Humanoid Platform Networking


		/*override*/ void tellCameraNear(float distance) const;
		/*override*/ void tellCameraSubjectDidChange(shared_ptr<Instance> oldSubject, shared_ptr<Instance> newSubject) const;
		/*override*/ void tellCursorOver(float cursorOffset) const;
		/*override*/ void getCameraIgnorePrimitives(std::vector<const Primitive*>& primitives);
		/*override*/ Velocity calcDesiredWalkVelocity() const; // used for camera control

		static float autoTurnSpeed()		{return 8.0f;}

		Humanoid();
		~Humanoid();

		bool waitingForTorso() { return !torsoArrived; }
		bool isLegalForClientToChange(const Reflection::PropertyDescriptor& desc) const;
		int getPlayerId();

		bool hasStatus(Status status);
		bool addStatus(Status status);
		bool removeStatus(Status status);
		bool hasCustomStatus(std::string status);
		bool addCustomStatus(std::string status);
		bool removeCustomStatus(std::string status);
		bool isLocalSimulating() const {return localSimulating;}
		bool computeNearlyTouched();

        bool getStateTransitionEnabled(HUMAN::StateType state); 
        void setStateTransitionEnabled(HUMAN::StateType state, bool enabled);

		shared_ptr<const Reflection::ValueArray> getStatuses();
		

		// Humanoid Network Update Connection

		NameOcclusion getNameOcclusion() const { return nameOcclusion; }
		void setNameOcclusion(NameOcclusion value);

		HumanoidDisplayDistanceType getDisplayDistanceType() const {
	STUB(0x7d00000b);
	return HumanoidDisplayDistanceType();
}
		void setDisplayDistanceType(HumanoidDisplayDistanceType value);

		static Humanoid* humanoidFromBodyPart(Instance* bodyPart);
		static const Humanoid* constHumanoidFromBodyPart(const Instance* bodyPart);
		static const Humanoid* constHumanoidFromDescendant(const Instance* bodyPart);

		static Humanoid* modelIsCharacter(Instance* testModel);
		static const Humanoid* modelIsConstCharacter(const Instance* testModel);

		static Humanoid* getLocalHumanoidFromContext(Instance* context);
		static const Humanoid* getConstLocalHumanoidFromContext(const Instance* context);

		static PartInstance* getLocalHeadFromContext(Instance* context);
		static const PartInstance* getConstLocalHeadFromContext(const Instance* context);

		static ModelInstance* getCharacterFromHumanoid(Humanoid* humanoid);
		static const ModelInstance* getConstCharacterFromHumanoid(const Humanoid* humanoid);

		static PartInstance* getHeadFromCharacter(ModelInstance* character);
		static const PartInstance* getConstHeadFromCharacter(const ModelInstance* character);

		static Weld* getGrip(Instance* character);

		static const Vector3 &defaultCharacterCorner() { static Vector3 corner(2.5f,2.5f,2.5f); return corner; }

		// By Definition, these are all called by HumanoidState - these are reflected
		RBX::HUMAN::StateType getCurrentStateType();
		RBX::HUMAN::StateType getPreviousStateType() { return previousState; };
		void setPreviousStateType(RBX::HUMAN::StateType newState);
		void changeState(RBX::HUMAN::StateType state);
		static bool isStateInString(const std::string& text, const RBX::HUMAN::StateType &compare, RBX::HUMAN::StateType& value);


		// Internal use only - no reflection - happens both client, server

		void equipToolInstance(shared_ptr<Instance> instance);
		void equipTool(RBX::Tool* tool);
		void unequipTools();

		void setWalkSpeed(float value);
		float getWalkSpeed() const {return walkSpeed;}
        void testWalkSpeed(float walkSpeed, float percentWalkSpeed) const
        {
	STUB(0x7d00000a);
}
        
        void setPercentWalkSpeed(float value);
        float getPercentWalkSpeed() const { return percentWalkSpeed; }

		void setJumpPower(float value);
		float getJumpPower() const {
	STUB(0x7d000009);
	return float();
}

		void setMaxSlopeAngle(float value);
		float getMaxSlopeAngle() const {
	STUB(0x7d000008);
	return float();
}

		const Vector3 &getLastFloorNormal() const {
	STUB(0x7d000007);
	static Vector3 value; return value;
}
		void setLastFloorNormal(const Vector3 &norm) {
	STUB(0x7d000006);
}

		void setHipHeight(float value);
		float getHipHeight() const {
	STUB(0x7d000005);
	return float();
}

		// Health / damage interface
		void setHealth(float value);
		void setHealthUi(float value);
		void zeroHealthLocal() {health = 0.0f;}		// for a non-simulating client -zero out health without bouncing back to the server
		float getHealth() const {return health;}

		void setMaxHealth(float value);
		float getMaxHealth() const {return maxHealth;}

		void setTyping(bool value) { typing = value; }
		bool getTyping() const { return typing; }

		void takeDamage(float value);		// honors explosions, etc.

		void setClickToWalkEnabled(bool value) { clickToWalkEnabled = value; }

		// Controller interface - don't set the walk direction directly
		void setWalkDirection(const Vector3& value);				// compacted - z is in the y place
		Vector3 getWalkDirection() const {return walkDirection;}	// compacted - z is in the y place
		bool allow3dWalkDirection() const;

		void move(Vector3 walkVector, bool relativeToCamera);

		Vector3 getLuaMoveDirection() const {
	STUB(0x7d000004);
	return Vector3();
}
		void setLuaMoveDirection(const Vector3& value);
		Vector3 getRawMovementVector() const {
	STUB(0x7d000003);
	return Vector3();
}

		bool getAutoJumpEnabled() const {
	STUB(0x7d000016);
	return bool();
};
		void setAutoJumpEnabled(bool value);

		void setWalkAngleError(const float &value);
		float getWalkAngleError() const {return walkAngleError;}
             
		void setWalkToPoint(const Vector3& value);
		const Vector3& getWalkToPoint() const {return walkToPoint;}

		void setWalkToPart(PartInstance* value);
		PartInstance* getWalkToPart() const {
	STUB(0x7d000015);
	return 0;
}

		void setSeatPart(PartInstance* value);
		PartInstance* getSeatPart() const {return seatPart;}

		void setJump(bool value);
		bool getJump() const { return jump; }

		void setAutoJump(bool value); 
		bool getAutoJump() const { return autoJump;} 

		void setSit(bool value);
		bool getSit() const { return sit; }

		void setAutoRotate(bool value);
		bool getAutoRotate() const { return true; }	// 2013 has no AutoRotate property: it always turns

		void setTouchedHard(bool hit) { touchedHard = hit; }
		bool getTouchedHard() const { return touchedHard; }

		void setActivatePhysics(bool flag, const Vector3& impulse) 
		{
	STUB(0x7d000013);
}
		bool getActivatePhysics() {
	STUB(0x7d000012);
	return bool();
}  
		const Vector3 getActivatePhysicsImpulse() {
	STUB(0x7d000021);
	return Vector3();
}  
        //- bool getTouchedHard() {
//- STUB(0x7d000011);
//- return bool();
//- }

		void setRagdollCriteria(int value);
        int getRagdollCriteria() const { return ragdollCriteria; }

		void setPlatformStanding(bool value);
		bool getPlatformStanding() const { return platformStanding; }

		void setStrafe(bool value);
		bool getStrafe() const { return strafe; }

		bool getDead() const;

		void setHadNeck() {hadNeck = true;}
		bool breakJointsOnDeath() const {return hadNeck && hadHealth;}

		void setTargetPoint(const Vector3& value);
		void setTargetPointLocal(const Vector3& value);	// does not replicate
		const Vector3& getTargetPoint() const {return targetPoint;}

		void setNameDisplayDistance(float d);
		float getNameDisplayDistance() const {
	STUB(0x7d000010);
	return float();
}

		void setHealthDisplayDistance(float d);
		float getHealthDisplayDistance() const {
	STUB(0x7d00000f);
	return float();
}

		void setCameraOffset(const Vector3 &value);
		const Vector3 &getCamearaOffset() const {
	STUB(0x7d00000e);
	static Vector3 value; return value;
}

		// Humanoid Platform Update Getters and Setters;
		void setLastFloor(PartInstance* part) 
		{
	STUB(0x7d00000d);
}
		const shared_ptr<PartInstance>& getLastFloor() const {
	STUB(0x7d00001f);
	static shared_ptr<PartInstance> value; return value;
}

		void setRootFloorPart(PartInstance* part)
		{
	STUB(0x7d00001e);
}
		shared_ptr<PartInstance> getRootFloorPart() const {
	STUB(0x7d00001d);
	return shared_ptr<PartInstance>();
}

		int getCurrentFloorFilterPhase();
		int getCurrentFloorFilterPhase(Assembly* floorAssembly);

		void setLastFloorPhase(int phase) {
	STUB(0x7d00001c);
}
		int getLastFloorPhase() const {
	STUB(0x7d00001b);
	return int();
}

		// Walk Utilities
		void moveTo(const Vector3& worldPosition, PartInstance* part);
		void moveTo2(Vector3 worldPosition, shared_ptr<Instance> part);

        bool getUseR15() const {
	STUB(0x7d00001a);
	return bool();
}
		Humanoid::HumanoidRigType getRigType() const {
	STUB(0x7d000019);
	return Humanoid::HumanoidRigType();
}
        void setRigType(Humanoid::HumanoidRigType type);

		// Build Joints
		void buildJoints(RBX::DataModel* dm = NULL);
		void buildJointsFromAttachments(PartInstance* part, std::vector<PartInstance*>& characterParts);

		JointInstance* getRightShoulder();
		Joint* getNeck();

		// Primitive
		void getPrimitives(std::vector<Primitive*>& primitives) const;
		
		void getParts(std::vector<PartInstance*>& primitives) const;

		PartInstance* getTorsoDangerous() const;		// reflection only
		PartInstance* getLeftLegDangerous() const;		// reflection only
		PartInstance* getRightLegDangerous() const;		// reflection only

		// TODO: No internal buffering - after refactor, rename without the word slow
		PartInstance* getTorsoSlow();		// no internal buffering
		PartInstance* getVisibleTorsoSlow();
		PartInstance* getHeadSlow();
		PartInstance* getLeftLegSlow();
		PartInstance* getRightLegSlow();
		PartInstance* getLeftArmSlow();
		PartInstance* getRightArmSlow();
		RBX::Status* getStatusSlow();

		const PartInstance* getTorsoSlow() const;		// no internal buffering
		const PartInstance* getVisibleTorsoSlow() const;
		const PartInstance* getHeadSlow() const;
		const PartInstance* getLeftLegSlow() const;
		const PartInstance* getRightLegSlow() const;
		const PartInstance* getLeftArmSlow() const;
		const PartInstance* getRightArmSlow() const;
		const RBX::Status* getStatusSlow() const;

		Primitive* getTorsoPrimitiveSlow();
		Primitive* getHeadPrimitiveSlow();

		// Internal buffering
		PartInstance* getTorsoFast();
		PartInstance* getVisibleTorsoFast();
		PartInstance* getHeadFast();
		PartInstance* getLeftLegFast();
		PartInstance* getRightLegFast();
		PartInstance* getLeftArmFast();
		PartInstance* getRightArmFast();
		RBX::Status* getStatusFast();
	private:
		shared_ptr<RBX::Status> status;		// 2013 keeps it after the appendages (0x274); position here is not
	public:

		Primitive* getTorsoPrimitiveFast();

		// Body
		inline Body* getTorsoBodyFast()
		{
			Primitive* prim = getTorsoPrimitiveFast();
			return prim ? prim->getBody() : NULL;
		}
		Body* getRootBodyFast();

		// Attachment Points
		CoordinateFrame getTopOfHead() const;
		CoordinateFrame getRightArmGrip() const;

		float getTorsoHeading() const;		// 0 == North == -Z.  Pi/2 = WEST == -x
		float getTorsoElevation() const;

		void setTorso(PartInstance* value);
		void setLeftLeg(PartInstance* value);
		void setRightLeg(PartInstance* value);
		
		void setHeadMesh(DataModelMesh* value);
		void setHeadDecal(Decal* value);

		World* getWorld()							{return world;};
		const World* getConstWorld() const			{return world;};

		static void renderWaypoint(Adorn* adorn, const Vector3& waypoint);

		// proxy interface to Animator object.
		shared_ptr<Instance> loadAnimation(shared_ptr<Instance> animation);
		bool CheckTorso();
		void setupAnimator();
		shared_ptr<const Reflection::ValueArray> getPlayingAnimationTracks();


		bool getOwnedByLocalPlayer() const { return ownedByLocalPlayer; }
		
		bool getWalkingFromStudioTouchEmulation() const {
	STUB(0x7d000018);
	return bool();
}
		void setWalkingFromStudioTouchEmulation(bool value) {
	STUB(0x7d000020);
}
	};

}  // namespace RBX
