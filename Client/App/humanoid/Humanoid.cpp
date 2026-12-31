#include "stdafx.h"
#include "Humanoid/Humanoid.h"
#include "Humanoid/HumanoidState.h"
#include "Humanoid/Jumping.h"
#include "V8DataModel/GameBasicSettings.h"
#include "V8DataModel/BasicPartInstance.h"
#include "FastLog.h"
LOGGROUP(ISteppedLifetime)
#include "V8DataModel/PartInstance.h"
#include "V8DataModel/ModelInstance.h"
#include "V8DataModel/DataModel.h"
#include "V8DataModel/Workspace.h"
#include "V8DataModel/ForceField.h"
#include "V8DataModel/Backpack.h"
#include "V8DataModel/JointInstance.h"
#include "V8DataModel/Camera.h"
#include "V8DataModel/Filters.h"
#include "V8DataModel/Teams.h"
#include "V8DataModel/DataModelMesh.h"
#include "V8DataModel/Decal.h" // TODOFACE
#include "V8DataModel/Value.h"
#include "V8DataModel/Animator.h"
//- #include "v8datamodel/Attachment.h"
#include "V8World/Contact.h"
#include "V8World/World.h"
#include "V8World/Primitive.h"
#include "V8World/Assembly.h"
#include "V8World/Joint.h"
#include "AppDraw/DrawAdorn.h"
#include "Gui/Adorn.h"
//- #include "GfxBase/AdornSurface.h"
#include "Util/Rect.h"
#include "Util/Color.h"
#include "Util/Region2.h"
#include "Util/SoundChannel.h"
//- #include "Util/Analytics.h"
#include "V8Kernel/Constants.h"
#include "V8Kernel/Body.h"
#include "Gui/ProfanityFilter.h"
#include "rbx/make_shared.h"
#include "V8DataModel/UserInputService.h"
#include "V8Kernel/Kernel.h"
#include "Network/Players.h"
#include "rbx/Profiler.h"
#include "Util/PathInterpolatedCFrame.h"
#include "V8DataModel/Humanoid.h"
#include "decomp.h"
#include "reflection/enumconverter.h"
#include "V8DataModel/Status.h"
#include "V8Tree/Instance.h"
#include "decomp.h"
namespace RBX {
namespace Reflection {
template<> EnumDesc<Humanoid::Status>::EnumDesc();
template<> Humanoid::Status& Variant::convert<Humanoid::Status>(void);
}
static Reflection::PropDescriptor<Humanoid, float> prop_MaxHealth("MaxHealth", "Game", &Humanoid::getMaxHealth, &Humanoid::setMaxHealth);
static Reflection::PropDescriptor<Humanoid, float> prop_maxHealth("maxHealth", "Game", &Humanoid::getMaxHealth, &Humanoid::setMaxHealth, Reflection::PropertyDescriptor::Attributes::deprecated(prop_MaxHealth, Reflection::PropertyDescriptor::HIDDEN_SCRIPTING));
static Reflection::PropDescriptor<Humanoid, float> prop_WalkSpeed("WalkSpeed", "Game", &Humanoid::getWalkSpeed, &Humanoid::setWalkSpeed);
static Reflection::RefPropDescriptor<Humanoid, PartInstance> prop_WalkToPart("WalkToPart", "Control", &Humanoid::getWalkToPart, &Humanoid::setWalkToPart);
static Reflection::PropDescriptor<Humanoid, Vector3> prop_WalkToPoint("WalkToPoint", "Control", &Humanoid::getWalkToPoint, &Humanoid::setWalkToPoint);
static Reflection::PropDescriptor<Humanoid, Vector3> prop_TargetPoint("TargetPoint", "Control", &Humanoid::getTargetPoint, &Humanoid::setTargetPoint);
static Reflection::PropDescriptor<Humanoid, bool> prop_Jump("Jump", "Control", &Humanoid::getJump, &Humanoid::setJump);
static Reflection::PropDescriptor<Humanoid, bool> prop_Sit("Sit", "Control", &Humanoid::getSit, &Humanoid::setSit);
static Reflection::PropDescriptor<Humanoid, bool> prop_PlatformStand("PlatformStand", "Control", &Humanoid::getPlatformStanding, &Humanoid::setPlatformStanding);
static Reflection::PropDescriptor<Humanoid, Vector3> prop_WalkDirection("WalkDirection", "Control", &Humanoid::getWalkDirection, &Humanoid::setWalkDirection);
static Reflection::PropDescriptor<Humanoid, float> prop_WalkAngleError("WalkAngleError", "Control", &Humanoid::getWalkAngleError, &Humanoid::setWalkAngleError);
static Reflection::PropDescriptor<Humanoid, bool> prop_Strafe("Strafe", "Control", &Humanoid::getStrafe, &Humanoid::setStrafe);
static Reflection::BoundFuncDesc<Humanoid, void(float)> func_TakeDamage(&Humanoid::takeDamage, "TakeDamage", "amount", Security::None);
static Reflection::BoundFuncDesc<Humanoid, void(float)> func_takeDamage(&Humanoid::takeDamage, "takeDamage", "amount", Security::None, Reflection::Descriptor::Attributes::deprecated(func_TakeDamage));
static Reflection::BoundFuncDesc<Humanoid, void(bool)> func_SetClickToWalkEnabled(&Humanoid::setClickToWalkEnabled, "SetClickToWalkEnabled", "enabled", Security::RobloxScript);
static Reflection::EventDesc<Humanoid, void()> event_Died(&Humanoid::diedSignal, "Died", Security::None);
static Reflection::BoundFuncDesc<Humanoid, bool(Humanoid::Status)> func_AddStatus(&Humanoid::addStatus, "AddStatus", "status", Security::None);
static Reflection::BoundFuncDesc<Humanoid, bool(Humanoid::Status)> func_RemoveStatus(&Humanoid::removeStatus, "RemoveStatus", "status", Security::None);
static Reflection::BoundFuncDesc<Humanoid, bool(Humanoid::Status)> func_HasStatus(&Humanoid::hasStatus, "HasStatus", "status", Security::None);
static Reflection::BoundFuncDesc<Humanoid, bool(std::string)> func_AddCustomStatus(&Humanoid::addCustomStatus, "AddCustomStatus", "status", Security::None);
static Reflection::BoundFuncDesc<Humanoid, bool(std::string)> func_RemoveCustomStatus(&Humanoid::removeCustomStatus, "RemoveCustomStatus", "status", Security::None);
static Reflection::BoundFuncDesc<Humanoid, bool(std::string)> func_HasCustomStatus(&Humanoid::hasCustomStatus, "HasCustomStatus", "status", Security::None);
static Reflection::BoundFuncDesc<Humanoid, void(shared_ptr<Instance>)> func_EquipTool(&Humanoid::equipToolInstance, "EquipTool", "tool", Security::None);
static Reflection::BoundFuncDesc<Humanoid, void()> func_UnequipTools(&Humanoid::unequipTools, "UnequipTools", Security::None);
static Reflection::BoundFuncDesc<Humanoid, shared_ptr<const Reflection::ValueArray>()> func_GetStatuses(&Humanoid::getStatuses, "GetStatuses", Security::None);
// The class declares both with the instance type Status before the enum of that name exists; 2013 has the enum
static Reflection::EventDesc<Humanoid, void(Humanoid::Status)> event_StatusAdded((rbx::signal<void(Humanoid::Status)> Humanoid::*)&Humanoid::statusAddedSignal, "StatusAdded", "status", Security::None);
static Reflection::EventDesc<Humanoid, void(Humanoid::Status)> event_StatusRemoved((rbx::signal<void(Humanoid::Status)> Humanoid::*)&Humanoid::statusRemovedSignal, "StatusRemoved", "status", Security::None);
static Reflection::BoundFuncDesc<Humanoid, shared_ptr<Instance>(shared_ptr<Instance>)> func_loadAnimation2(&Humanoid::loadAnimation, "loadAnimation", "animation", Security::None, Reflection::Descriptor::Attributes::deprecated());
static Reflection::EventDesc<Humanoid, void (float)> event_Running(&Humanoid::runningSignal, "Running", "speed", Security::None);
static Reflection::EventDesc<Humanoid, void (float)> event_Climbing(&Humanoid::climbingSignal, "Climbing", "speed", Security::None);
static Reflection::EventDesc<Humanoid, void (bool)> event_Jumping(&Humanoid::jumpingSignal, "Jumping", "active", Security::None);
static Reflection::EventDesc<Humanoid, void (bool)> event_FreeFalling(&Humanoid::freeFallingSignal, "FreeFalling", "active", Security::None);
static Reflection::EventDesc<Humanoid, void (bool)> event_GettingUp(&Humanoid::gettingUpSignal, "GettingUp", "active", Security::None);
static Reflection::EventDesc<Humanoid, void (bool)> event_Strafing(&Humanoid::strafingSignal, "Strafing", "active", Security::None);
static Reflection::EventDesc<Humanoid, void (bool)> event_FallingDown(&Humanoid::fallingDownSignal, "FallingDown", "active", Security::None);
static Reflection::EventDesc<Humanoid, void (bool)> event_Ragdoll(&Humanoid::ragdollSignal, "Ragdoll", "active", Security::None);
static Reflection::EventDesc<Humanoid, void (bool)> event_Seated(&Humanoid::seatedSignal, "Seated", "active", Security::None);
static Reflection::EventDesc<Humanoid, void (bool)> event_PlatformStanding(&Humanoid::platformStandingSignal, "PlatformStanding", "active", Security::None);
static Reflection::EventDesc<Humanoid, void (float)> event_Swimming(&Humanoid::swimmingSignal, "Swimming", "speed", Security::None);
static Reflection::EventDesc<Humanoid, void (float)> event_HealthChanged(&Humanoid::healthChangedSignal, "HealthChanged", "health", Security::None);
static Reflection::EventDesc<Humanoid, void (std::string)> event_CustomStatusAdded(&Humanoid::customStatusAddedSignal, "CustomStatusAdded", "status", Security::None);
static Reflection::EventDesc<Humanoid, void (std::string)> event_CustomStatusRemoved(&Humanoid::customStatusRemovedSignal, "CustomStatusRemoved", "status", Security::None);
static Reflection::RemoteEventDesc<Humanoid, void (boost::shared_ptr<RBX::Instance>)> desc_serverEquipTool(&Humanoid::serverEquipToolSignal, "ServerEquipTool", "tool", Security::Roblox, Reflection::RemoteEventCommon::REPLICATE_ONLY, Reflection::RemoteEventCommon::CLIENT_SERVER);
}
LOGGROUP(HumanoidFloorProcess)
LOGVARIABLE(HumanoidWalk, 0)	// STUDIO 0x00f84e1d; name is ours
LOGGROUP(UserInputProfile)
LOGGROUP(DistanceMetricP1)
DYNAMIC_FASTFLAG(UseR15Character)
namespace RBX {
static CoordinateFrame rightShoulderP(	normalIdToMatrix3(NORM_X), Vector3(1, 0.5, 0));
static CoordinateFrame leftShoulderP(	normalIdToMatrix3(NORM_X_NEG), Vector3(-1, 0.5, 0));
static CoordinateFrame rightHipP(		normalIdToMatrix3(NORM_X), Vector3(1, -1, 0));
static CoordinateFrame leftHipP(		normalIdToMatrix3(NORM_X_NEG), Vector3(-1, -1, 0));
static CoordinateFrame neckP(			normalIdToMatrix3(NORM_Y), Vector3(0, 1, 0));
static CoordinateFrame rightArmP(		normalIdToMatrix3(NORM_X), Vector3(-0.5, 0.5, 0));
static CoordinateFrame leftArmP(		normalIdToMatrix3(NORM_X_NEG), Vector3(0.5, 0.5, 0));
static CoordinateFrame rightLegP(		normalIdToMatrix3(NORM_X), Vector3(0.5, 1, 0));
static CoordinateFrame leftLegP(		normalIdToMatrix3(NORM_X_NEG), Vector3(-0.5, 1, 0));
static CoordinateFrame headP(			normalIdToMatrix3(NORM_Y), Vector3(0, -0.5, 0));
static CoordinateFrame headTorsoOffset( neckP * headP.inverse());			// used to calculate camera target
static float defaultDisplayDistance(100.0f);
const char* const sHumanoid = "Humanoid";
const float epsilonDisplacement = 0.000001f;
const double epsilonDisplacementSqr = epsilonDisplacement * epsilonDisplacement;
namespace Reflection {
//- template<> - EnumDesc<HUMAN::StateType>::EnumDesc() - :EnumDescriptor("HumanoidStateType") - { - STUB(0x7d000190); - }
template<>
HUMAN::StateType& Variant::convert<HUMAN::StateType>(void)
{
	return genericConvert<HUMAN::StateType>();
}
}
bool Humanoid::isStateInString(const std::string& text, const HUMAN::StateType &compare, HUMAN::StateType& value)
{
	if(text == RBX::HUMAN::HumanoidState::getStateNameByType(compare)) {
		value = compare;
		return true;
	}
	return false;
}
template<>
bool RBX::StringConverter<HUMAN::StateType>::convertToValue(const std::string& text, HUMAN::StateType& value)
{
	if (Humanoid::isStateInString(text, RBX::HUMAN::FALLING_DWN, value)) return true;
	if (Humanoid::isStateInString(text, RBX::HUMAN::RUNNING, value)) return true;
	if (Humanoid::isStateInString(text, RBX::HUMAN::RUNNING_NO_PHYS, value)) return true;
	if (Humanoid::isStateInString(text, RBX::HUMAN::CLIMBING, value)) return true;
	if (Humanoid::isStateInString(text, RBX::HUMAN::STRAFING_NO_PHYS, value)) return true;
	if (Humanoid::isStateInString(text, RBX::HUMAN::RAGDOLL, value)) return true;
	if (Humanoid::isStateInString(text, RBX::HUMAN::GETTING_UP, value)) return true;
	if (Humanoid::isStateInString(text, RBX::HUMAN::JUMPING, value)) return true;
	if (Humanoid::isStateInString(text, RBX::HUMAN::LANDED, value)) return true;
	if (Humanoid::isStateInString(text, RBX::HUMAN::FLYING, value)) return true;
	if (Humanoid::isStateInString(text, RBX::HUMAN::FREE_FALL, value)) return true;
	if (Humanoid::isStateInString(text, RBX::HUMAN::SEATED, value)) return true;
	if (Humanoid::isStateInString(text, RBX::HUMAN::PLATFORM_STANDING, value)) return true;
	if (Humanoid::isStateInString(text, RBX::HUMAN::DEAD, value)) return true;
	if (Humanoid::isStateInString(text, RBX::HUMAN::SWIMMING, value)) return true;
	if (Humanoid::isStateInString(text, RBX::HUMAN::PHYSICS, value)) return true;
	if(text.find("None")){
		value = RBX::HUMAN::xx;
		return true;
	}
	return false;
}
static const std::string kAppendageNames[] =
{
    "HumanoidRootPart", "Head", "Right Arm", "Left Arm", "Right Leg", "Left Leg", "Torso"
};
static const std::string& getAppendageString(size_t appendage)
{
    if (appendage < sizeof(kAppendageNames) / sizeof(kAppendageNames[0]))
	{
		return kAppendageNames[appendage];
	}
    else
    {
#line 153
        RBXASSERT(!"Unknown appendage type");
        static std::string dummy;
        return dummy;
    }
}
// STUB: STUDIO 0x00823c60
Humanoid::Humanoid()
	: DescribedCreatable<Humanoid, Instance, sHumanoid>()
	, world(NULL)
	, walkToPoint(Vector3::zero())
	, walkDirection(Vector3::zero())
	, targetPoint(Vector3::zero())
	, replicatedTargetPoint(Vector3::zero())
	, walkAngleError(0.0f)
	, walkSpeed(16.0f)
	, percentWalkSpeed(1.0f)
	, health(100.0f)
	, maxHealth(100.0f)
	, torsoArrived(false)
	, jump(false)
	, autoJump(false)
	, sit(false)
	, touchedHard(false)
	, strafe(false)
	, localSimulating(false)
	, ownedByLocalPlayer(false)
	, typing(false)
	, platformStanding(false)
	, ragdollCriteria(0x22)
	, numContacts(0)
	, nameOcclusion((NameOcclusion)0)
	, displayText("")
	, filterState(ContentFilter::Waiting)
	, clickToWalkEnabled(true)
	, hadNeck(false)
	, hadHealth(false)
	, previousState((HUMAN::StateType)0)
{
	setName("Humanoid");
}
// STUB: PLAYER 0x006db720
// STUB: STUDIO 0x0081e250
Humanoid::~Humanoid() {
	RBXASSERT(!currentState.get());
	RBXASSERT(world==NULL);
	FASTLOG1(FLog::ISteppedLifetime, "Humanoid destroyed - %p", this);
}

void collectStatus(shared_ptr<RBX::Instance> instance, Reflection::ValueArray* result)
{
	//Try to push an enum first
	if(const Reflection::EnumDescriptor::Item* item = Reflection::EnumDesc<Humanoid::Status>::singleton().lookup(instance->getName().c_str())){
		Reflection::Variant value;
		if(item->convertToValue(value)){
			result->push_back(value);
			return;
		}
	}

	//But if that doesn't work, push a string
	result->push_back(instance->getName());
}

shared_ptr<const Reflection::ValueArray> Humanoid::getStatuses()
{
	STUB(0x7d0001e7);
	return shared_ptr<const Reflection::ValueArray>();
}

bool Humanoid::hasStatus(Status newStatus)
{
	return hasCustomStatus(Reflection::EnumDesc<Humanoid::Status>::singleton().convertToString(newStatus));
}

bool Humanoid::hasCustomStatus(std::string name)
{
	STUB(0x7d0001e6);
	return bool();
}
bool Humanoid::addCustomStatus(std::string name)
{
	STUB(0x7d0001e5);
	return bool();
}

bool Humanoid::addStatus(Status newStatus)
{
	return addCustomStatus(Reflection::EnumDesc<Humanoid::Status>::singleton().convertToString(newStatus));
}

bool Humanoid::removeCustomStatus(std::string name)
{
	STUB(0x7d0001e4);
	return bool();
}

bool Humanoid::removeStatus(Status newStatus)
{
	return removeCustomStatus(Reflection::EnumDesc<Humanoid::Status>::singleton().convertToString(newStatus));
}

void Humanoid::setNameOcclusion(NameOcclusion value)
{
	STUB(0x7d0001e3);
}

void Humanoid::setDisplayDistanceType(HumanoidDisplayDistanceType value)
{
	STUB(0x7d0001e2);
}

// STUB: PLAYER 0x006e1e00
// STUB: STUDIO 0x00824420
void Humanoid::onDescendantAdded(Instance* instance)
{
	if (instance->getParent() == getStatusFast())
	{
		Status newStatus;
		if (Reflection::EnumDesc<Humanoid::Status>::singleton().convertToValue(*Name::lookup(instance->getName().c_str()), newStatus))
			statusAddedSignal(newStatus);

		customStatusAddedSignal(instance->getName());
	}

	Super::onDescendantAdded(instance);
}
// STUB: PLAYER 0x006e1ec0
// STUB: STUDIO 0x008244e0
void Humanoid::onDescendantRemoving(const shared_ptr<Instance>& instance)
{
	if (instance->getParent() == getStatusFast())
	{
		Status oldStatus;
		if (Reflection::EnumDesc<Humanoid::Status>::singleton().convertToValue(*Name::lookup(instance->getName().c_str()), oldStatus))
			statusRemovedSignal(oldStatus);

		customStatusRemovedSignal(instance->getName());
	}

	Super::onDescendantRemoving(instance);
}

// STUB: PLAYER 0x006e4520
// STUB: STUDIO 0x008269c0
void Humanoid::onServiceProvider(ServiceProvider* oldProvider, ServiceProvider* newProvider)
{
	// 2013 also listens for ServerEquipTool here when this side runs the game.
	onServiceProviderIStepped(oldProvider, newProvider);
	Super::onServiceProvider(oldProvider, newProvider);
}




















































// STUB: PLAYER 0x006d5fe0
// STUB: STUDIO 0x0081af00
bool Humanoid::getDead() const
{
	if (this->world != NULL) {
		RBXASSERT(currentState.get());
		return (currentState->getStateType() == RBX::HUMAN::DEAD);
	}
	else {
		return true;
	}
}

// STUB: PLAYER 0x006d68d0
// STUB: STUDIO 0x0081b710
void Humanoid::setWalkSpeed(float value)
{
	if (walkSpeed != value)
	{
		walkSpeed = value;
		raisePropertyChanged(prop_WalkSpeed);
	}
}
    
void Humanoid::setPercentWalkSpeed(float value)
{
    value = G3D::clamp(value,0.0f,1.0f);
    
    if(value != percentWalkSpeed)
    {
        percentWalkSpeed = value;
    }
}

void Humanoid::setJumpPower(float value)
{
	STUB(0x7d0001dd);
}


void Humanoid::setMaxSlopeAngle(float value)
{
	STUB(0x7d0001dc);
}

void Humanoid::setHipHeight(float value)
{
	STUB(0x7d0001db);
}

// STUB: PLAYER 0x006db0e0
// STUB: STUDIO 0x0081dd80
void Humanoid::setHealth(float value)
{
	if (health != value)
	{
		health = value;
		updateHadHealth();
		healthChangedSignal(value);
	}
}

void Humanoid::setHealthUi(float value)
{
	STUB(0x7d0001d9);
}

// STUB: PLAYER 0x006db170
// STUB: STUDIO 0x0081de10
void Humanoid::setMaxHealth(float value)
{
	if (maxHealth != value)
	{
		maxHealth = value;
		raisePropertyChanged(prop_MaxHealth);
		healthChangedSignal(health);
	}
}
void Humanoid::takeDamage(float value)		// honors explosions, forceFields, etc.
{
	RBX::PartInstance* tempTorso = getTorsoSlow();
	if (tempTorso) {
		if (!ForceField::partInForceField(tempTorso)) {
			setHealth(getHealth() - value);
		}
	}
}
const Humanoid* Humanoid::getConstLocalHumanoidFromContext(const Instance* context)
{
	STUB(0x7d0001d7);
	return 0;
}
Humanoid* Humanoid::getLocalHumanoidFromContext(Instance* context)
{
	if (ModelInstance* character = Network::Players::findLocalCharacter(context)) {
		return modelIsCharacter(character);
	}
	else {
		return NULL;
	}
}
PartInstance* Humanoid::getLocalHeadFromContext(Instance* context)
{
	ModelInstance* character = Network::Players::findLocalCharacter(context);
	return getHeadFromCharacter(character);
}
const PartInstance* Humanoid::getConstLocalHeadFromContext(const Instance* context)
{
	STUB(0x7d0001d6);
	return 0;
}
// FUNCTION: PLAYER 0x006de2a0
// FUNCTION: STUDIO 0x00820aa0
const PartInstance* Humanoid::getConstHeadFromCharacter(const ModelInstance* character)
{
	return (character) 
				? Instance::fastDynamicCast<PartInstance>(character->findConstFirstChildByName("Head"))
				: NULL;
}
PartInstance* Humanoid::getHeadFromCharacter(ModelInstance* character)
{
	return const_cast<PartInstance*>(getConstHeadFromCharacter(character));
}
Weld* Humanoid::getGrip(Instance* character)
{
	if (Humanoid* humanoid = modelIsCharacter(character))
	{
		if (PartInstance* right_arm = humanoid->getRightArmSlow())
		{
			return Instance::fastDynamicCast<Weld>(right_arm->findFirstChildByName("RightGrip"));
		}
	}
	return NULL;
}
shared_ptr<JointInstance> newJoint(bool animated)
{
	if (animated) {
		shared_ptr<Motor> m = Creatable<Instance>::create<Motor6D>();
		m->setMaxVelocity(0.1f);
		return m;
	}
	else {
		shared_ptr<Snap> s = Creatable<Instance>::create<Snap>();
		return s;
	}
}
void Humanoid::setRigType(HumanoidRigType type)
{
	STUB(0x7d0001d5);
}
static void createJoint(const std::string& jointName, Attachment& parentAttachment, Attachment& partForJointAttachment)
{
	STUB(0x7d0001d4);
}
void Humanoid::buildJointsFromAttachments(PartInstance* part, std::vector<PartInstance*>& characterParts)
{
	STUB(0x7d0001d3);
}
// Server side
void Humanoid::buildJoints(RBX::DataModel* dm)
{
	if(!status){
		status = Creatable<Instance>::create<RBX::Status>();
		Instance::propArchivable.setValue(status.get(), false);
		status->setParent(this);
	}
	ModelInstance* character = getCharacterFromHumanoid(this);
	RBXASSERT(character);
	if (character)
	{	
		if (dm && dm->getForceR15())
		{
			PartInstance* torso = getTorsoFast();
			if (torso)
			{
				std::vector<PartInstance*> characterParts;
				getParts(characterParts);

				buildJointsFromAttachments(torso, characterParts);
			}
		}
		else
		{
			PartInstance* head = getHeadSlow();
			PartInstance* torso = getAppendageSlow(VISIBLE_TORSO);
			PartInstance* rightArm = getRightArmSlow();
			PartInstance* leftArm = getLeftArmSlow();
			PartInstance* rightLeg = getRightLegSlow();
			PartInstance* leftLeg = getLeftLegSlow();

			RBXASSERT(head && torso && rightArm && leftArm && rightLeg && leftLeg);

			if (torso)
			{
				PartInstance *pRoot = getTorsoSlow();

				if (pRoot != NULL)
				{
					shared_ptr<JointInstance> rootJoint = newJoint(true);
					rootJoint->setName("RootJoint");
					rootJoint->setPart0(pRoot);
					rootJoint->setPart1(torso);

					CoordinateFrame torsoP(			normalIdToMatrix3(NORM_Y), Vector3(0, 0, 0));
					rootJoint->setC0(torsoP);
					rootJoint->setC1(torsoP);

					rootJoint->setParent(pRoot);

					pRoot->getPartPrimitive()->setMassInertia(0.1f);  // Should be small, but not zero.  Physics doesn't like 0 weight parts
				}

				shared_ptr<JointInstance> rightShoulder = newJoint(true);
				shared_ptr<JointInstance> leftShoulder = newJoint(true);
				shared_ptr<JointInstance> rightHip = newJoint(true);
				shared_ptr<JointInstance> leftHip = newJoint(true);
				shared_ptr<JointInstance> neck = newJoint(true);

				rightShoulder->setName("Right Shoulder");
				leftShoulder->setName("Left Shoulder");
				rightHip->setName("Right Hip");
				leftHip->setName("Left Hip");
				neck->setName("Neck");

				rightShoulder->setPart0(torso);
				leftShoulder->setPart0(torso);
				rightHip->setPart0(torso);
				leftHip->setPart0(torso);
				neck->setPart0(torso);

				rightShoulder->setPart1(rightArm);
				leftShoulder->setPart1(leftArm);
				rightHip->setPart1(rightLeg);
				leftHip->setPart1(leftLeg);
				neck->setPart1(head);


				rightShoulder->setC0(rightShoulderP);
				leftShoulder->setC0(leftShoulderP);
				rightHip->setC0(rightHipP);
				leftHip->setC0(leftHipP);
				neck->setC0(neckP);

				rightShoulder->setC1(rightArmP);
				leftShoulder->setC1(leftArmP);
				rightHip->setC1(rightLegP);
				leftHip->setC1(leftLegP);
				neck->setC1(headP);

				rightShoulder->setParent(torso);
				leftShoulder->setParent(torso);
				rightHip->setParent(torso);
				leftHip->setParent(torso);
				neck->setParent(torso);
			}
		}
	}
}




bool Humanoid::askSetParent(const Instance* instance) const {
	// Humanoids must be children of a ModelInstance
	// TODO: If we refactor Humanoind to BE a ModelInstance then this code can be removed
	return Instance::fastDynamicCast<ModelInstance>(instance)!=NULL;
}

const Humanoid* Humanoid::constHumanoidFromBodyPart(const Instance* bodyPart)
{
	return bodyPart ? modelIsConstCharacter(bodyPart->getParent()) : NULL;
}

const Humanoid* Humanoid::constHumanoidFromDescendant(const Instance* bodyPart)
{
	if (bodyPart) {
		const Instance *pParent = bodyPart->getParent();
		if (pParent != NULL)
		{
			const Humanoid *pHumanoid = modelIsConstCharacter(pParent);
			if (pHumanoid != NULL)
				return pHumanoid;
			else
				return constHumanoidFromDescendant(pParent);
		} 
	}

	return NULL;
}


Humanoid* Humanoid::humanoidFromBodyPart(Instance* bodyPart)
{
//	return bodyPart ? modelIsCharacter(bodyPart->getParent()) : NULL;
	return const_cast<Humanoid*>(constHumanoidFromBodyPart(bodyPart));
}


// abstract so as not to include Humanoid in general code
// for now - anything with a humanoid directly below it comes up yes
const Humanoid* Humanoid::modelIsConstCharacter(const Instance* testModel)
{
	return ModelInstance::findConstFirstModifierOfType<Humanoid>(testModel);
}

// FUNCTION: PLAYER 0x006de3b0
// FUNCTION: STUDIO 0x00820b60
Humanoid* Humanoid::modelIsCharacter(Instance* testModel)
{
	return const_cast<Humanoid*>(modelIsConstCharacter(testModel));
}



const ModelInstance* Humanoid::getConstCharacterFromHumanoid(const Humanoid* humanoid)
{
	if (humanoid) {
		const Instance* parent = humanoid->getParent();
		if (const ModelInstance* m = Instance::fastDynamicCast<ModelInstance>(parent)) {
			return m;
		}
	}
	return NULL;
}

ModelInstance* Humanoid::getCharacterFromHumanoid(Humanoid* humanoid)
{
	return const_cast<ModelInstance*>(getConstCharacterFromHumanoid(humanoid));
}

///////////////////////////////////////////////////////////////
//
// Controller stuff


// STUB: PLAYER 0x006de420
// STUB: STUDIO 0x00820bd0
bool Humanoid::hasWalkToPoint(Vector3& worldPosition) const
{
	const ModelInstance* character = Instance::fastDynamicCast<ModelInstance>(getParent());

	if (Network::Players::getPlayerFromCharacter(const_cast<ModelInstance*>(character)))
	{
		int mode = GameBasicSettings::singleton().getControlMode();
		if (mode == 2 || mode == 4)
			return false;
	}

	if (walkToPart && ServiceProvider::find<Workspace>(this) && Workspace::contextInWorkspace(walkToPart.get()))
	{
		worldPosition = walkToPart->getCoordinateFrame().pointToWorldSpace(walkToPoint);
		return true;
	}

	return false;
}

HUMAN::StateType Humanoid::getCurrentStateType()
{
	if (currentState.get())	
	{
		return currentState->getStateType();
	}
	return RBX::HUMAN::xx;
}

void Humanoid::setPreviousStateType(RBX::HUMAN::StateType newState)
{
	if (newState != previousState)
	{
		previousState = newState;
	}
}

// cds: This function is an exploit target because it can give several powers when abused.
void Humanoid::changeState(HUMAN::StateType state)
{
	if (currentState.get())	
	{
		currentState->setLuaState(state);
	}
    void (Humanoid::* thisFunction)(HUMAN::StateType) = &Humanoid::changeState;
    checkRbxCaller<kCallCheckCodeOnly, callCheckSetApiFlag<kChangeStateApiOffset> >(
        reinterpret_cast<void*>((void*&)(thisFunction)));
}


void Humanoid::equipToolInstance(shared_ptr<Instance> instance)
{
	if(instance)
		if(Tool* tool = Instance::fastDynamicCast<Tool>(instance.get()))
			equipTool(tool);
}

void Humanoid::equipTool(RBX::Tool* tool)
{
	STUB(0x7d0001d1);
}

// STUB: PLAYER 0x006e2780
// STUB: STUDIO 0x00824da0
void Humanoid::unequipTools()
{
	if (ModelInstance* character = getCharacterFromHumanoid(this))
	{
		if (character->getChildren())
		{
			if (Network::Player* player = Network::Players::getPlayerFromCharacter(character))
			{
				if (Backpack* backpack = player->findFirstChildOfType<Backpack>())
				{
					const Instances& children = *character->getChildren();
					for (Instances::const_iterator it = children.begin(); it != children.end(); ++it)
					{
						if (Tool* tool = Instance::fastDynamicCast<Tool>(it->get()))
							tool->setParent(backpack);
					}
				}
			}
			else
				StandardOut::singleton()->printf(MESSAGE_WARNING, "UnequipTools can only be called on a Humanoid with a corresponding Player object");
		}
	}
}

// STUB: PLAYER 0x006e3930
// STUB: STUDIO 0x00825ed0
Velocity Humanoid::calcDesiredWalkVelocity() const
{
	Velocity velocity;

	Vector3 direction = walkDirection;

	if (!(currentState && currentState->getStateType() == RBX::HUMAN::SWIMMING))
		direction.y = 0.0f;

	if (direction != Vector3::zero())
		direction = Math::safeDirection(direction);

	Network::Player* player = Network::Players::getPlayerFromCharacter(Instance::fastDynamicCast<ModelInstance>(const_cast<Instance*>(getParent())));

	if (walkMode == WALK_TO_GOAL && canClickToWalk() && (!player || GameBasicSettings::singleton().getControlMode() == 0))
	{
		if (G3D::fuzzyEq(getDeltaToGoal().squaredMagnitude(), 0.0))
			direction = Vector3::zero();
		else
			direction = Math::safeDirection(getDeltaToGoal());
	}

	velocity.linear = direction * walkSpeed * percentWalkSpeed;

	if (player && (isFirstPerson()
		|| GameBasicSettings::singleton().getControlMode() == 3
		|| (GameBasicSettings::singleton().getControlMode() == 1 && GameBasicSettings::singleton().isMouseLocked())))
	{
		velocity.rotational.y = walkAngleError * 4.0f;
	}
	else if (!G3D::fuzzyEq(velocity.linear.squaredMagnitude(), 0.0))
	{
		float heading = static_cast<float>(atan2(-velocity.linear.x, -velocity.linear.z));
		velocity.rotational.y = Math::radWrap(heading - getTorsoHeading()) * 8.0f;
	}

	if (FLog::HumanoidWalk && velocity.linear.squaredMagnitude() > 0.0001)
		FASTLOG3F(FLog::HumanoidWalk, "Moving velocity: %f %f %f", velocity.linear.x, velocity.linear.y, velocity.linear.z);

	return velocity;
}

// STUB: PLAYER 0x006e28b0
// STUB: STUDIO 0x00824ed0
bool Humanoid::canClickToWalk() const
{
	const Instance* character = Network::Players::findConstLocalCharacter(this);

	if (this == modelIsConstCharacter(character))
	{
		UserInputService* inputService = ServiceProvider::find<UserInputService>(this);
		if (inputService && !inputService->getLocalCharacterClickToWalkEnabled())
			return false;
	}

	Instance* parent = const_cast<Instance*>(getParent());
	if (Network::Players::getPlayerFromCharacter(Instance::fastDynamicCast<ModelInstance>(parent)))
		return clickToWalkEnabled;

	return true;
}

// STUB: STUDIO 0x00826260
void Humanoid::stepWalkMode()
{
	Network::Player* player = Network::Players::getPlayerFromCharacter(Instance::fastDynamicCast<ModelInstance>(const_cast<Instance*>(getParent())));

	if (walkMode == WALK_TO_GOAL && canClickToWalk() && (!player || GameBasicSettings::singleton().getControlMode() == 0))
	{
		if (--walkTimer <= 0 || getDeltaToGoal().squaredMagnitude() < 4.0f)
		{
			walkMode = WALK_DIRECTION;
			walkTimer = 0;
		}
	}
}

// STUB: PLAYER 0x006e2960
// STUB: STUDIO 0x00824f80
Vector3 Humanoid::getDeltaToGoal() const
{
	Network::Player* player = Network::Players::getPlayerFromCharacter(Instance::fastDynamicCast<ModelInstance>(const_cast<Instance*>(getParent())));

	if (walkMode == WALK_TO_GOAL && canClickToWalk() && (!player || GameBasicSettings::singleton().getControlMode() == 0))
	{
		const PartInstance* torso = getTorsoSlow();
		Vector3 goal(0.0f, 0.0f, 0.0f);

		if (torso && hasWalkToPoint(goal))
		{
			const Vector3& position = torso->getCoordinateFrame().translation;
			Vector3 delta(goal.x - position.x, 0.0f, goal.z - position.z);

			if (delta.magnitude() >= 0.3f)
				return delta;
		}
	}

	return Vector3::zero();
}

float Humanoid::getYAxisRotationalVelocity() const
{
	return (currentState.get()) 
		? currentState->getYAxisRotationalVelocity()
		: 0.0f;
}

void Humanoid::setWalkDirectionInternal(const Vector3& value, bool raiseSignal)
{
	STUB(0x7d0001cb);
}

// STUB: PLAYER 0x006d54c0
// STUB: STUDIO 0x0081a760
void Humanoid::setWalkDirection(const Vector3& value)
{
#line 798
	RBXASSERT(value.x <= 1.0f && value.z <= 1.0f);

	if (fabsf(value.x - walkDirection.x) > 1e-6f || fabsf(value.z - walkDirection.z) > 1e-6f)
	{
		FASTLOG3F(FLog::HumanoidWalk, "Setting walking direction: %f %f %f", value.x, value.y, value.z);

		if (value != Vector3::zero())
		{
			if (value.squaredMagnitude() > 1.0f)
				walkDirection = Math::safeDirection(value);
			else
				walkDirection = value;

			walkMode = WALK_DIRECTION;
			raisePropertyChanged(prop_WalkDirection);
		}
		else
		{
			walkDirection = value;
			raisePropertyChanged(prop_WalkDirection);
		}
	}
}

void Humanoid::setLuaMoveDirection(const Vector3& value)
{
	STUB(0x7d0001ca);
}

bool Humanoid::allow3dWalkDirection() const
{
	return ( (currentState.get()) ? currentState->getStateType() == RBX::HUMAN::SWIMMING : false);
}

void Humanoid::setWalkAngleError(const float &value)
{
	if (walkAngleError != value)
	{
		walkAngleError = value;
	}
}

void Humanoid::setWalkMode(bool walking)
{
	STUB(0x7d0001c9);
}

// STUB: PLAYER 0x006d56c0
// STUB: STUDIO 0x0081a960
void Humanoid::setWalkToPoint(const Vector3& value)
{
	if (walkToPoint != value)
	{
		walkToPoint = value;
		raisePropertyChanged(prop_WalkToPoint);
	}

	switch (walkMode)
	{
	case WALK_DIRECTION:
	case WALK_HAS_POINT:
		walkTimer = 0;
		walkMode = WALK_HAS_POINT;
		break;
	case WALK_HAS_PART:
	case WALK_TO_GOAL:
		walkTimer = 240;
		walkMode = WALK_TO_GOAL;
		break;
	default:
#line 861
		RBXASSERT(0);
	}
}

// STUB: PLAYER 0x006d9320
// STUB: STUDIO 0x0081d110
void Humanoid::setWalkToPart(PartInstance* value)
{
	if (walkToPart.get() != value)
	{
		walkToPart = shared_from<PartInstance>(value);
		raisePropertyChanged(prop_WalkToPart);
	}

	switch (walkMode)
	{
	case WALK_DIRECTION:
	case WALK_HAS_PART:
		walkTimer = 0;
		walkMode = WALK_HAS_PART;
		break;
	case WALK_HAS_POINT:
	case WALK_TO_GOAL:
		walkTimer = 240;
		walkMode = WALK_TO_GOAL;
		break;
	default:
#line 881
		RBXASSERT(0);
	}
}

void Humanoid::setSeatPart(PartInstance* value)
{
	STUB(0x7d0001c6);
}

// STUB: PLAYER 0x006d57c0
// STUB: STUDIO 0x0081aa60
void Humanoid::setStrafe(bool value)
{
	if (strafe != value)
	{
		strafe = value;
		raisePropertyChanged(prop_Strafe);
	}
}

void Humanoid::setJumpInternal(bool value, bool replicate)
{
	if (jump != value)
	{
		jump = value;
		if (replicate)
			raisePropertyChanged(prop_Jump);
	}
}

// STUB: PLAYER 0x006de570
// STUB: STUDIO 0x00820d20
void Humanoid::setJump(bool value)
{
	setJumpInternal(value, true);
}

void Humanoid::setAutoJump(bool value)
{	
	if(autoJump != value) 
	{
		autoJump = value;
	}
}

// FUNCTION: PLAYER 0x006d5810
// FUNCTION: STUDIO 0x0081aab0
void Humanoid::setSit(bool value)
{
	if (sit != value)
	{
		sit = value;
		raisePropertyChanged(prop_Sit);
	}
}

void Humanoid::setAutoRotate(bool value)
{
	STUB(0x7d0001c2);
}

void Humanoid::setAutoJumpEnabled(bool value)
{
	STUB(0x7d0001c1);
}


void Humanoid::setRagdollCriteria(int value)
{
	if (ragdollCriteria != value) {
		ragdollCriteria = value;
	}
}

// STUB: PLAYER 0x006d5840
// STUB: STUDIO 0x0081aae0
void Humanoid::setPlatformStanding(bool value)
{
	if (platformStanding != value)
	{
		platformStanding = value;
		raisePropertyChanged(prop_PlatformStand);
	}
}
// STUB: PLAYER 0x006e2bc0
// STUB: STUDIO 0x008251e0
void Humanoid::setTargetPoint(const Vector3& value)
{
	// The further away the target, the further it has to move to count.
	float tolerance = 1.0f;
	if (PartInstance* torso = getTorsoSlow())
	{
		const Vector3 delta = torso->getCoordinateFrame().translation - value;
		tolerance = std::max(2.0f, fabsf(delta.x) + fabsf(delta.y) + fabsf(delta.z)) * 0.01f;
	}
	const Vector3 change = value - targetPoint;
	if (fabsf(change.x) + fabsf(change.y) + fabsf(change.z) > tolerance)
		targetPoint = value;
}

void Humanoid::setTargetPointLocal(const Vector3& value)
{
	float tolerance = 1.0f;		// default accuracy, studs.
	if (PartInstance* foundTorso = getTorsoSlow()) {
		float torsoToTarget = Math::taxiCabMagnitude(foundTorso->getCoordinateFrame().translation - value);
		float distance = std::max(2.0f, torsoToTarget);
		tolerance = distance / 100.0f;
	}

	if (Math::taxiCabMagnitude(value - targetPoint) > tolerance)		// debounce target point to 1/10th of a stud
	{
		targetPoint = value;
	}
}

Vector3 yPlaneDirection(Vector3& v)
{
	v.y = 0.0f;
	return Math::safeDirection(v);
}

// STUB: PLAYER 0x006de5d0
// STUB: STUDIO 0x00820d80
void Humanoid::moveTo2(Vector3 worldPosition, shared_ptr<Instance> part)
{
	PartInstance* p = Instance::fastDynamicCast<PartInstance>(part.get());
	moveTo(worldPosition, p);
}

void Humanoid::moveTo(const Vector3& worldPosition, PartInstance* part)
{
	STUB(0x7d00024d);
}

void Humanoid::move(Vector3 walkVector, bool relativeToCamera)
{
	STUB(0x7d00024c);
}

void Humanoid::setNameDisplayDistance(float d)
{
	STUB(0x7d00024b);
}

void Humanoid::setHealthDisplayDistance(float d)
{
	STUB(0x7d00024a);
}

void Humanoid::setCameraOffset(const Vector3 &value)
{
	STUB(0x7d000249);
}


///////////////////////////////////////////////////////////

void Humanoid::setLeftLeg(PartInstance* value)
{
	// deprecated, but can be called by LUA
}

void Humanoid::setRightLeg(PartInstance* value)
{
	// deprecated, but can be called by LUA
}

void Humanoid::setTorso(PartInstance* value)
{
	// deprecated, but can be called by LUA
}
void Humanoid::setHeadMesh(DataModelMesh* value)
{
	PartInstance* foundHead;
	if ((foundHead = getHeadSlow()))
	{
		if (DataModelMesh* oldMesh = foundHead->findFirstChildOfType<DataModelMesh>()) {
			oldMesh->remove();
		}
		value->setParent(foundHead);
	}

}

 // TODOFACE
void Humanoid::setHeadDecal(Decal* val)
{
	PartInstance* foundHead;
	if ((foundHead = getHeadSlow()))
	{
		if (Decal* oldDecal = foundHead->findFirstChildOfType<Decal>())
			oldDecal->remove();
		
		val->setParent(foundHead);
	}

}

CoordinateFrame Humanoid::getTopOfHead() const
{
	//PartInstance *h = getHead();
	//RBXASSERT(h);
	//CoordinateFrame c(h->getCoordinateFrame());
	// HACK. USE EXTENTS to allow for different sized heads.
	return CoordinateFrame(G3D::Vector3(0,.5f, 0));
}

CoordinateFrame Humanoid::getRightArmGrip() const
{
	STUB(0x7d000248);
	return CoordinateFrame();
}

///////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////

void Humanoid::setCachePointerByType(AppendageType appendage, PartInstance *part)
{
	appendageCache[appendage] = shared_from<PartInstance>(part);
	updateBaseInstance();
}

void Humanoid::updateBaseInstance()
{
	Body* body = getRootBodyFast();
	SimBody* simBody = body ? body->getRootSimBody() : NULL;

	if (simBody && simBody->getHumanoidConnectorCount() > 0	)
		return;

	if (appendageCache[TORSO] == NULL) 
	{
		baseInstance = appendageCache[VISIBLE_TORSO];
	} 
	else 
	{
		baseInstance = appendageCache[TORSO];
	}
}

const PartInstance* Humanoid::getConstAppendageSlow(AppendageType appendage) const
{
	return getParent() ? Instance::fastDynamicCast<PartInstance>(getParent()->findConstFirstChildByName(getAppendageString(appendage))) : NULL;
}

// STUB: STUDIO 0x00820e60
PartInstance* Humanoid::getAppendageSlow(AppendageType appendage)           
{
	return const_cast<PartInstance*>(getConstAppendageSlow(appendage));
}

PartInstance* Humanoid::getAppendageFast(AppendageType appendage, shared_ptr<PartInstance>& appendagePart) 
{
	PartInstance* answer = appendagePart.get();

	RBXASSERT_FISHING(		!answer 
						||	(answer == Instance::fastDynamicCast<PartInstance>(getParent()->findFirstChildByName(getAppendageString(appendage))))	);

	return answer;
}

PartInstance* Humanoid::getTorsoDangerous() const		{return const_cast<PartInstance*>(getTorsoSlow());}		// reflection only
PartInstance* Humanoid::getLeftLegDangerous() const		{return const_cast<PartInstance*>(getLeftLegSlow());}	// reflection only
PartInstance* Humanoid::getRightLegDangerous() const	{return const_cast<PartInstance*>(getRightLegSlow());}	// reflection only

// STUB: PLAYER 0x006de700
// STUB: STUDIO 0x00820eb0
PartInstance* Humanoid::getTorsoSlow() 		
{
	PartInstance* retval = getParent() ? Instance::fastDynamicCast<PartInstance>(const_cast<Instance*>(getParent()->findConstFirstChildByName(getAppendageString(TORSO)))) : NULL;

	if (!retval)
		retval = getAppendageSlow(VISIBLE_TORSO);
	return retval;
}
PartInstance* Humanoid::getVisibleTorsoSlow() {return getAppendageSlow(VISIBLE_TORSO);}
PartInstance* Humanoid::getHeadSlow() 		{return getAppendageSlow(HEAD);}
// FUNCTION: PLAYER 0x006de800
// FUNCTION: STUDIO 0x00820fb0
PartInstance* Humanoid::getRightArmSlow() 	{return getAppendageSlow(RIGHT_ARM);}
// FUNCTION: PLAYER 0x006de850
// FUNCTION: STUDIO 0x00821000
PartInstance* Humanoid::getLeftArmSlow() 	{return getAppendageSlow(LEFT_ARM);}
PartInstance* Humanoid::getRightLegSlow() 	{return getAppendageSlow(RIGHT_LEG);}
PartInstance* Humanoid::getLeftLegSlow() 	{return getAppendageSlow(LEFT_LEG);}

const PartInstance* Humanoid::getTorsoSlow() const		
{
	const PartInstance *retval = getConstAppendageSlow(TORSO);

	if (!retval)
		retval = getConstAppendageSlow(VISIBLE_TORSO);
	return retval;
}
const PartInstance* Humanoid::getVisibleTorsoSlow() const		{return getConstAppendageSlow(VISIBLE_TORSO);}
const PartInstance* Humanoid::getHeadSlow() const		{return getConstAppendageSlow(HEAD);}
const PartInstance* Humanoid::getRightArmSlow() const	{return getConstAppendageSlow(RIGHT_ARM);}
const PartInstance* Humanoid::getLeftArmSlow() const	{return getConstAppendageSlow(LEFT_ARM);}
const PartInstance* Humanoid::getRightLegSlow() const	{return getConstAppendageSlow(RIGHT_LEG);}
const PartInstance* Humanoid::getLeftLegSlow() const	{return getConstAppendageSlow(LEFT_LEG);}

PartInstance* Humanoid::getTorsoFast() 		{return getAppendageFast(TORSO, appendageCache[TORSO]);}
PartInstance* Humanoid::getVisibleTorsoFast() 		{return getAppendageFast(VISIBLE_TORSO, appendageCache[VISIBLE_TORSO]);}
PartInstance* Humanoid::getHeadFast() 		{return getAppendageFast(HEAD, appendageCache[HEAD]);}
PartInstance* Humanoid::getRightArmFast() 	{return getAppendageFast(RIGHT_ARM, appendageCache[RIGHT_ARM]);}
PartInstance* Humanoid::getLeftArmFast() 	{return getAppendageFast(LEFT_ARM, appendageCache[LEFT_ARM]);}
PartInstance* Humanoid::getRightLegFast() 	{return getAppendageFast(RIGHT_LEG, appendageCache[RIGHT_LEG]);}
PartInstance* Humanoid::getLeftLegFast() 	{return getAppendageFast(LEFT_LEG, appendageCache[LEFT_LEG]);}


// STUB: STUDIO 0x00821100
RBX::Status* Humanoid::getStatusSlow()
{
	return getParent() ? Instance::fastDynamicCast<RBX::Status>(const_cast<Instance*>(getParent()->findConstFirstChildByName("Status"))) : NULL;
}

// STUB: STUDIO 0x00821190
RBX::Status* Humanoid::getStatusFast()
{
	if (!status)
		status = shared_from<RBX::Status>(getStatusSlow());

	return status.get();
}

//- const RBX::Status* Humanoid::getStatusSlow() const
//- {
//- STUB(0x7d000162);
//- return 0;
//- }

//- RBX::Status* Humanoid::getStatusSlow()
//- {
//- STUB(0x7d000161);
//- return 0;
//- }

//- RBX::Status* Humanoid::getStatusFast()
//- {
//- STUB(0x7d000160);
//- return 0;
//- }

// STUB: PLAYER 0x006dea90
// STUB: STUDIO 0x00821240
Primitive* Humanoid::getTorsoPrimitiveSlow() {return PartInstance::getPrimitive(getTorsoSlow());}
Primitive* Humanoid::getHeadPrimitiveSlow() {return PartInstance::getPrimitive(getHeadSlow());}


void Humanoid::setName(const std::string& value)
{
	if (!ProfanityFilter::ContainsProfanity(value)){
		Instance::setName(value);	
		filterState = ContentFilter::Waiting;
	}
}

// STUB: PLAYER 0x006deb00
// STUB: STUDIO 0x008212b0
JointInstance* Humanoid::getRightShoulder()
{
	PartInstance* temp = getVisibleTorsoSlow();

	return temp ? rbx_static_cast<JointInstance*>(temp->findFirstChildByName("Right Shoulder"))
				: NULL;
}

// STUB: PLAYER 0x006deba0
// STUB: STUDIO 0x00821350
Joint* Humanoid::getNeck()
{
	PartInstance* head = getParent() ? Instance::fastDynamicCast<PartInstance>(getParent()->findFirstChildByName(getAppendageString(HEAD))) : NULL;
	PartInstance* torso = getParent() ? Instance::fastDynamicCast<PartInstance>(getParent()->findFirstChildByName(getAppendageString(VISIBLE_TORSO))) : NULL;

	if (head && torso)
		return Primitive::getJoint(head->getPartPrimitive(), torso->getPartPrimitive(), 0);

	return NULL;
}

Primitive* Humanoid::getTorsoPrimitiveFast()
{
	PartInstance* answer = baseInstance.get();
	return answer ? answer->getPartPrimitive() : NULL;
}

Body* Humanoid::getRootBodyFast()
{
	Body* torsoBody = getTorsoBodyFast();
	return torsoBody ? torsoBody->getRoot() : NULL;
}


float Humanoid::getTorsoHeading() const
{
	if (const PartInstance* foundTorso = getTorsoSlow()) {
		return Math::getHeading(foundTorso->getCoordinateFrame().lookVector());
	}
	else {
		return 0.0;
	}
}

float Humanoid::getTorsoElevation() const
{
	if (const PartInstance* foundTorso = getTorsoSlow()) {
		return Math::getElevation(foundTorso->getCoordinateFrame().lookVector().direction());
	}
	else {
		return 0.0;
	}
}

// Engine Step - 1000's per second
void Humanoid::computeForce(bool throttling)
{
	

	if (world && currentState.get())			// put this here for safety
	{
		RBXASSERT(currentState.get());

		G3D::Vector3 temp;
		// The following RBXASSERT is just a way to get around the system to build this line on DEBUG build
		// The expression will always evaluate to true as we are comparing temp == temp
		// The return value of getTorsoFast()->getCoordinateFrame().translation is not bool & is Vector3.
		LEGACY_ASSERT(getTorsoFast() ? ((temp = getTorsoFast()->getCoordinateFrame().translation) == temp) : true);

		currentState->onComputeForce();

		LEGACY_ASSERT(getTorsoFast() ? ((temp - getTorsoFast()->getCoordinateFrame().translation).length() < 1.0f) : true);
	}
}

static void fireHumanoidChanged(Instance* parent)
{
    if (parent && parent->getChildren())
    {
        const Instances& children = *parent->getChildren();
        for (size_t i = 0; i < children.size(); ++i)
        {
            children[i]->humanoidChanged();
        }
    }
}

static void fireHumanoidChangedRec(Instance* parent)
{
	STUB(0x7d000246);
}

void Humanoid::updateSiblingPropertyListener(shared_ptr<PartInstance> sibling)
{
	STUB(0x7d000245);
}

void Humanoid::onEvent_ChildModified(shared_ptr<Instance> child)
{
	PartInstance *pChild = Instance::fastDynamicCast<PartInstance>(child.get());

	if (pChild != NULL) 
	{
		// see if this is a humanoid part
		for (int i = TORSO; i < APPENDAGE_COUNT; i++) 
		{
			if (pChild->getName() == getAppendageString(i))
			{
				if (pChild->getParent() == getParent()) 
				{
					setCachePointerByType((AppendageType) i, pChild);
				} 
				else 
				{
					setCachePointerByType((AppendageType) i, NULL);
				}
				break;
			}
		}

		updateSiblingPropertyListener(shared_from<PartInstance>(pChild));
	}
}

void Humanoid::onEvent_SiblingPropertyChanged(const RBX::Reflection::PropertyDescriptor* desc)
{
	STUB(0x7d000244);
}

// Into / out of the world
// STUB: PLAYER 0x006e3e00
// STUB: STUDIO 0x008263a0
void Humanoid::onAncestorChanged(const AncestorChanged& event)
{
	Super::onAncestorChanged(event);		// Note - moved this to first

	if (event.child == this) 
	{
		if (event.newParent == NULL) 
		{
			// clear all cache entries
			for (int i = TORSO; i < APPENDAGE_COUNT; i++)
			{
				updateSiblingPropertyListener(appendageCache[i]);
				appendageCache[i] =  shared_ptr<PartInstance>();;
			}
			baseInstance =  shared_ptr<PartInstance>();;

			// remove old sibling change listeners
			characterChildAdded.disconnect();
			characterChildRemoved.disconnect();

		} 
		else 
		{
			// update all cache entries
			for (int i = TORSO; i < APPENDAGE_COUNT; i++)
			{
				appendageCache[i] = Instance::fastSharedDynamicCast<PartInstance>(shared_from(getParent()->findFirstChildByName(getAppendageString(i))));
				updateSiblingPropertyListener(appendageCache[i]);
			}
			updateBaseInstance();

			// register update to listen to sibling changes
			characterChildAdded = getParent()->onDemandWrite()->childAddedSignal.connect(boost::bind(&Humanoid::onEvent_ChildModified, this, _1));
			characterChildRemoved = getParent()->onDemandWrite()->childRemovedSignal.connect(boost::bind(&Humanoid::onEvent_ChildModified, this, _1));
		}
	}

	World* newWorld = Workspace::getWorldIfInWorkspace(this);

	if (world != newWorld) 
	{
		if (world != NULL) {				// HACK - currentState destructor looks at world
			RBXASSERT(newWorld == NULL);

			ownedByLocalPlayer = false;

			currentState.reset();	
			if (!waitingForTorso()) 
			{
				setPrimitive(0, NULL);
				setPrimitive(1, NULL);
				world->removeJoint(this);
			}
		}

		world = newWorld;

		if (world != NULL) {
			CheckTorso();
			currentState.reset(HUMAN::HumanoidState::defaultState(this));		// not balanced with the reset see below
			onLocalHumanoidEnteringWorkspace();
		}
	}
    {
        fireHumanoidChanged(event.oldParent);
        fireHumanoidChanged(event.newParent);
    }
}
// STUB: PLAYER 0x006e2d80
// STUB: STUDIO 0x008253a0
void Humanoid::onLocalHumanoidEnteringWorkspace()
{
	// called when Humanoid enters workspace
	Workspace* workspace = ServiceProvider::find<Workspace>(this);
	RBXASSERT(workspace);
	Humanoid *me = Humanoid::getLocalHumanoidFromContext(this);
	if (this == me)
	{
		Camera::CameraType type = workspace->getCamera()->getCameraType();
		if (type == Camera::CUSTOM_CAMERA || 
			type == Camera::FOLLOW_CAMERA ||
			type == Camera::ATTACH_CAMERA ||
			type == Camera::TRACK_CAMERA)
		{
			if (workspace->getCamera()->getCameraSubject() != this)	workspace->getCamera()->setCameraSubject(this);
		}
		ownedByLocalPlayer = true;
	}
}
void Humanoid::updateLocalSimulating()
{
	PartInstance* torso = this->getTorsoSlow();
	Assembly* assembly = torso ? torso->getPartPrimitive()->getAssembly() : NULL;
	bool movingAssembly = assembly ? !assembly->computeIsGrounded() : false;
	if (!assembly) {
		localSimulating = false;
	}
	else if (movingAssembly) {
		localSimulating = !torso->computeNetworkOwnerIsSomeoneElse();
	}
}
void Humanoid::onCFrameChangedFromReflection()
{
	if (currentState.get())
		currentState->onCFrameChangedFromReflection();
}
// STUB: PLAYER 0x006e3f10
// STUB: STUDIO 0x008264b0
void Humanoid::onStepped(const Stepped& event)
{
    if (!ownedByLocalPlayer && !event.longStep)
    {
        return; // if this isn't a humanoid controlled by a player, only step every other step (aka long step)
    }
	if (waitingForTorso() && !CheckTorso())
    {
		return;   // sign, still waiting for torso
    }
    RBXPROFILER_SCOPE("Physics", "Humanoid::onStepped");
	if (event.longStep) {
		stepWalkMode();
	}
	updateLocalSimulating();
	if (localSimulating || ownedByLocalPlayer) {
		RBXASSERT(world);
		RBXASSERT(currentState.get());
		if (Instance::fastDynamicCast<ModelInstance>(getParent())) {
			G3D::Vector3 temp;
			RBXASSERT(getTorsoFast() ? ((temp = getTorsoFast()->getCoordinateFrame().translation) == temp) : true);
			if (!ownedByLocalPlayer && !false) {
				if (event.longStep) {
					HUMAN::HumanoidState::simulate(currentState, Constants::longUiStepDt());		// may change state
				}
			}
			else {
				HUMAN::HumanoidState::simulate(currentState, event.gameStep);		// may change state
			}
			RBXASSERT(getTorsoFast() ? ((temp - getTorsoFast()->getCoordinateFrame().translation).length() < 10.0f) : true);
		}
		updateHadHealth();
	}
	else {
		if (world) {
			RBXASSERT(currentState.get());
			HUMAN::HumanoidState::noSimulate(currentState);							// may change currentState
		}
	}
	if (world) 
	{
		RBXASSERT(currentState.get());
		if (currentState.get()) 
		{						
			shared_ptr<HUMAN::HumanoidState> tempState(currentState);	// Holding the current state in case of ancestor changed and a reset
			tempState->fireEvents();
		}
	}

	if(animator)
	{
		animator->onStepped(event);
	}
}


void Humanoid::renderWaypoint(Adorn* adorn, const Vector3& waypoint)
{
    if(RBX::GameBasicSettings::singleton().inClassicMode())
		DrawAdorn::cylinder(adorn, CoordinateFrame(waypoint), 1, 0.2, 1.0, Color3::green());
}

// STUB: PLAYER 0x006e2e70
// STUB: STUDIO 0x00825490
void Humanoid::render3dAdorn(Adorn* adorn)
{
	if (currentState.get())
	{
		currentState->render3dAdorn(adorn);
	}
}

// STUB: PLAYER 0x006e2f30
// STUB: STUDIO 0x00825550
void Humanoid::renderMultiplayer(Adorn* adorn, const RBX::Camera& camera)
{
	STUB(0x7d000075);
}

void Humanoid::renderBillboard(Adorn* adorn, const RBX::Camera& camera)
{
	STUB(0x7d000240);
}

void Humanoid::renderBillboardImpl(Adorn* adorn, const Vector2& screenLoc, float fontSize, const Color3& nameTagColor, float nameAlpha, float healthAlpha)
{
	STUB(0x7d00023f);
}

Vector3 Humanoid::render3dSortedPosition() const
{
	if (const PartInstance *foundHead = getHeadSlow()) 
	{
		return foundHead->getTranslationUi();
	}
	return Vector3();
}

void Humanoid::render3dSortedAdorn(Adorn* adorn)
{
    if (!ownedByLocalPlayer)
    {
        renderMultiplayer(adorn, *adorn->getCamera());
    }
}

static void collectAllDescendantCharacterPrims(shared_ptr<RBX::Instance> descendant, std::vector<Primitive*>& primitives)
{
	PartInstance *part = Instance::fastDynamicCast<PartInstance>(descendant.get());
	if (part) 
	{
		primitives.push_back(part->getPartPrimitive());
	}
}

void Humanoid::getPrimitives(std::vector<Primitive*>& primitives) const
{
	// Get prims of all parts in character model
	const ModelInstance *m = getConstCharacterFromHumanoid(this);
	if (!m) return;

	m->visitDescendants(boost::bind(&collectAllDescendantCharacterPrims, _1, boost::ref(primitives)));
}

static void collectAllDescendantCharacterParts(shared_ptr<RBX::Instance> descendant, std::vector<PartInstance*>& parts)
{
	if (PartInstance *part = Instance::fastDynamicCast<PartInstance>(descendant.get())) 
	{
		parts.push_back(part);
	}
}

void Humanoid::getParts(std::vector<PartInstance*>& parts) const
{
	// Get all parts in character model
	const ModelInstance *m = getConstCharacterFromHumanoid(this);
	if (!m) return;

	m->visitDescendants(boost::bind(&collectAllDescendantCharacterParts, _1, boost::ref(parts)));
}

CoordinateFrame Humanoid::getRenderLocation()
{
	STUB(0x7d00023e);
	return CoordinateFrame();
}

Vector3 Humanoid::getRenderSize()
{
	if(ModelInstance* character = getCharacterFromHumanoid(this))
		return character->calculateModelSize();
	else
		return Vector3(0,0,0);
}

CoordinateFrame Humanoid::getLocation() 
{
	if (PartInstance* foundHead = getHeadSlow()) {
		return foundHead->getCoordinateFrame();
	}
	else {
		return CoordinateFrame();
	}
}

void Humanoid::getSelectionIgnorePrimitives(std::vector<const Primitive*>& primitives)
{
	// TODO: This cast blows. We should refactor getPrimitives to use back_insert_iterator or a for_each pattern...
	std::vector<Primitive*>& temp = reinterpret_cast<std::vector<Primitive*>&>(primitives);

	getPrimitives(temp);
}

void Humanoid::getCameraIgnorePrimitives(std::vector<const Primitive*>& primitives)
{
	getSelectionIgnorePrimitives(primitives);

	FilteredSelection<PartInstance>* sel = ServiceProvider::create< FilteredSelection<PartInstance> >(this);
	if (sel) {
		for(std::vector<PartInstance *>::const_iterator iter = sel->begin(); iter != sel->end(); iter++) {
			primitives.push_back((*iter)->getPartPrimitive());
		}
	}
}


static void setLocalTransparencyModifierDecendants(shared_ptr<RBX::Instance> descendant, float transparencyModifier)
{
	PartInstance *part = Instance::fastDynamicCast<PartInstance>(descendant.get());
	if (part) 
	{
		if (Instance::fastDynamicCast<Tool>(part->getParent()) == NULL)
			part->setLocalTransparencyModifier(transparencyModifier); // don't ever make tools transparent.
	} 
	else if (Decal* d = Instance::fastDynamicCast<Decal>(descendant.get()))
	{
		d->setTransparency(transparencyModifier);
	}
}

void Humanoid::setLocalTransparencyModifier(float transparencyModifier) const
{
	// Get prims of all parts in character model
	const ModelInstance *m = getConstCharacterFromHumanoid(this);
	if (!m) return;

	m->visitDescendants(boost::bind(&setLocalTransparencyModifierDecendants, _1, transparencyModifier));
}

void Humanoid::tellCameraNear(float distance) const
{
	float localTransparencyModifier = 0.0f;
	if (isDistanceFirstPerson(distance) && !isTransitioning())
		localTransparencyModifier = 1.0f;
	else if (distance < (1.5f * firstPersonCutoff()))
		localTransparencyModifier = std::min(1.0f - (distance - (1.0f * firstPersonCutoff())) /  (0.5f * firstPersonCutoff()), 1.0f);

	setLocalTransparencyModifier(localTransparencyModifier);
}

void Humanoid::tellCameraSubjectDidChange(shared_ptr<Instance> oldSubject, shared_ptr<Instance> newSubject) const
{
	if( (this == oldSubject.get()) && (this != newSubject.get()) )
		setLocalTransparencyModifier(0.0f); // insures humanoid's character is not invisible on camera subject change
}

void Humanoid::tellCursorOver(float cursorOffset) const
{
	std::vector<Primitive*> primitives;
	getPrimitives(primitives);

	float localTransparencyModifier = 0.0f;
	if (isFirstPerson() && !isTransitioning())
		localTransparencyModifier = 1.0f;
	else if (cursorOffset < 0.5f)
		localTransparencyModifier = (0.5f - cursorOffset);

	for (size_t i = 0; i < primitives.size(); ++i) {
		PartInstance* part = PartInstance::fromPrimitive(primitives[i]);
		if (Instance::fastDynamicCast<Tool>(part->getParent()) == NULL)
		{
			part->setLocalTransparencyModifier(localTransparencyModifier); // don't ever make tools transparent.
		}
	}
}

void Humanoid::setFirstPersonRotationalVelocity(const Vector3& desiredLook, bool firstPersonOn)
{
	STUB(0x7d00023d);
}

namespace Reflection {
// FUNCTION: PLAYER 0x006db250
// FUNCTION: STUDIO 0x0081def0
template<>
EnumDesc<Humanoid::NameOcclusion>::EnumDesc()
	: EnumDescriptor("NameOcclusion", typeid(Humanoid::NameOcclusion))
{
	addPair(Humanoid::NAME_OCCLUSION_ALL, "OccludeAll");
	addPair(Humanoid::NAME_OCCLUSION_ENEMY, "EnemyOcclusion");
	addPair(Humanoid::NAME_OCCLUSION_NONE, "NoOcclusion");
}

//- template<>
//- EnumDesc<RBX::Humanoid::HumanoidDisplayDistanceType>::EnumDesc()
//- :EnumDescriptor("HumanoidDisplayDistanceType")
//- {
//- STUB(0x7d000251);
//- }

//- template<>
//- EnumDesc<RBX::Humanoid::HumanoidRigType>::EnumDesc()
//- :EnumDescriptor("HumanoidRigType")
//- {
//- STUB(0x7d000250);
//- }


template<>
RBX::Humanoid::NameOcclusion& Variant::convert<RBX::Humanoid::NameOcclusion>(void)
{
	return genericConvert<RBX::Humanoid::NameOcclusion>();
}

// FUNCTION: PLAYER 0x006db370
// FUNCTION: STUDIO 0x0081e010
template<>
EnumDesc<Humanoid::Status>::EnumDesc()
	: EnumDescriptor("Status", typeid(Humanoid::Status))
{
	addPair(Humanoid::POISON_STATUS, "Poison");
	addPair(Humanoid::CONFUSION_STATUS, "Confusion");
}

template<>
RBX::Humanoid::Status& Variant::convert<RBX::Humanoid::Status>(void)
{
	return genericConvert<RBX::Humanoid::Status>();
}
}  // namespace Reflection

template<>
bool RBX::StringConverter<RBX::Humanoid::NameOcclusion>::convertToValue(const std::string& text, RBX::Humanoid::NameOcclusion& value)
{
	if(text.find("OccludeAll")){
		value = RBX::Humanoid::NAME_OCCLUSION_ALL;
		return true;
	}
	if(text.find("EnemyOcclusion")){
		value = RBX::Humanoid::NAME_OCCLUSION_ENEMY;
		return true;
	}
	if(text.find("NoOcclusion")){
		value = RBX::Humanoid::NAME_OCCLUSION_NONE;
		return true;
	}
	return false;
}

template<>
bool RBX::StringConverter<RBX::Humanoid::Status>::convertToValue(const std::string& text, RBX::Humanoid::Status& value)
{
	if(text.find("Poison")){
		value = RBX::Humanoid::POISON_STATUS;
		return true;
	}
	if(text.find("Confusion")){
		value = RBX::Humanoid::CONFUSION_STATUS;
		return true;
	}
	return false;
}

void Humanoid::setupAnimator()
{
	if(!animator)
	{
		animator = shared_from<Animator>(findFirstChildOfType<Animator>());

		if (!animator)
		{
			animator = shared_ptr<Animator>(Creatable<Instance>::create<RBX::Animator>(this));
			if (getParent()->getClassNameStr() == "Model")
				animator->setParent(this);
		}
	}
}

Animator* Humanoid::getAnimator()
{
	setupAnimator();
	RBXASSERT(animator);
	return animator.get();
}

shared_ptr<const Reflection::ValueArray> Humanoid::getPlayingAnimationTracks()
{
	return getAnimator()->getPlayingAnimationTracks();
}

shared_ptr<Instance> Humanoid::loadAnimation(shared_ptr<Instance> instance)
{
	return getAnimator()->loadAnimation(instance);
}

bool Humanoid::getStateTransitionEnabled(HUMAN::StateType state)
{
	STUB(0x7d00023c);
	return bool();
}

void Humanoid::setStateTransitionEnabled(HUMAN::StateType state, bool enabled)
{
	STUB(0x7d00023b);
}


































































// STUB: PLAYER 0x006df5c0
// STUB: STUDIO 0x00821d70
bool Humanoid::computeNearlyTouched()
{
	// This will not detect close-by objects accelerated from zero to high speed
	PartInstance* part = getVisibleTorsoSlow();
	Primitive* prim = part ? part->getPartPrimitive() : NULL;
	if ( prim )
	{
		int nearCount = 0;
		for ( int i = 0; i < prim->getNumContacts(); ++i)
		{
			Contact* contact = rbx_static_cast<Contact*>(prim->getContact(i));
			RBXASSERT( contact );
			if ( !contact->isInContact() )
				++nearCount;
		}					
		if ( nearCount > numContacts )
		{
			numContacts = nearCount;
			return true;
		}
		numContacts = nearCount;
	}
	return false;
}

bool Humanoid::isLegalForClientToChange( const Reflection::PropertyDescriptor& desc ) const
{
	STUB(0x7d000239);
	return bool();
}

// STUB: PLAYER 0x006df670
// STUB: STUDIO 0x00821e20
bool Humanoid::CheckTorso()
{
	Primitive* torso = getTorsoPrimitiveSlow();
	if (!torso || !world)
		return false;
	setPrimitive(0, torso);
	setPrimitive(1, world->getGroundPrimitive());
	world->insertJoint(this);
	torsoArrived = true;
	return true;
}

int Humanoid::getPlayerId()
{
	STUB(0x7d000237);
	return int();
}

Vector3 findClosestTorsoCornerToTeleportGoal(const Vector3& torsoSize, const Vector3& torsoLocalSpaceGoal)
{
	// Look through 4 corners of the Humanoid Torso in the XZ Plane and find the furthest corner.
	// If only we had Shape Casts
	Vector3 closestCorner(0,0,0);

	for (size_t i = 0; i < 4; i++)
	{
		int xSign = 1;
		int zSign = 1;
		if (i > 2)
			xSign = -1;
		if (i % 2)
			zSign = -1;

		Vector3 currentCorner(xSign*torsoSize.x/2, 0 , zSign*torsoSize.z/2);
				
		if (currentCorner.dot(torsoLocalSpaceGoal) > closestCorner.dot(torsoLocalSpaceGoal))
		{
			closestCorner = currentCorner;
		}
	}
	
	return closestCorner;
}

bool foundShortestDistanceFromCornerToObject(PartInstance* floorPart, Humanoid* charHumanoid, const Vector3& deltaDisplacementGoal, const Vector3& torsoSpaceClosestCorner, Vector3& allowedDisplacementOut)
{
	bool foundShorterDelta = false;
	World* characterWorld = charHumanoid->getWorld();

	if ( characterWorld == NULL )
		return false;

	RBX::ContactManager* contactManager = characterWorld->getContactManager();
	CoordinateFrame torsoCFrame = charHumanoid->getTorsoPrimitiveFast()->getCoordinateFrame();
	allowedDisplacementOut = deltaDisplacementGoal;

	for (size_t i = 0; i < 3; i++)
	{
		int xSign = 1;
		int zSign = 1;

		// Find adjacent corners by multiplying local X and Z coordinates by -1 in alternating order
		if (i == 1)
			zSign = -1;
		if (i == 2)
			xSign = -1;
		
		Vector3 closestCornerAdjacents(xSign*torsoSpaceClosestCorner.x, 0 , zSign*torsoSpaceClosestCorner.z);
		Vector3 worldSpaceCurrentCorner = torsoCFrame.pointToWorldSpace(closestCornerAdjacents);


		// Raycast Setup
		RbxRay newRay(worldSpaceCurrentCorner, deltaDisplacementGoal);
		std::vector<const Primitive*> dummy;
		Vector3 hitLocationOut;
		FilterSameAssembly filterHumanoids(shared_from(charHumanoid->getTorsoFast()));
		FilterSameAssembly filterFloor(shared_from(floorPart));
		MergedFilter combinedFilter(&filterHumanoids, &filterFloor);
		FilterHumanoidParts humanoidFilter;

		// Raycast
		Primitive* hitPrim = contactManager->getHit(newRay,
														&dummy,
														&combinedFilter,
														hitLocationOut);

		if (hitPrim)
		{
			Vector3 foundDisplacementAllowed = hitLocationOut - worldSpaceCurrentCorner;

			// if foundDisplacementAllowed is shorter than last allowedDisplacementOut, we found an obstacle even earlier in the way.
			if ((foundDisplacementAllowed).squaredMagnitude() < allowedDisplacementOut.squaredMagnitude())
			{
				foundShorterDelta = true;
				allowedDisplacementOut = foundDisplacementAllowed;
			}
		}
	}

	return foundShorterDelta;
}

void Humanoid::truncateDisplacementIfObstacle(PartInstance* floorPart, Vector3& newCharPosition, const Vector3& previousCharPosition)
{
	Primitive* torsoPrim = this->getTorsoPrimitiveFast();
	if (torsoPrim)
	{
		// When the Player does not simulate the floor, the floor teleports around based on Network updates
		// This may cause the player to teleport around obstacles, so we predict if there are obstacles in the path and limit the teleportation based
		// on obstacles
		Vector3 deltaDisplacement = newCharPosition - previousCharPosition;
		if (deltaDisplacement.squaredMagnitude() > 0.0f)
		{
			CoordinateFrame torsoCFrame = torsoPrim->getCoordinateFrame();
			PartInstance* torso = PartInstance::fromPrimitive(torsoPrim);

			// Find appropriate origin of Raycast
			Vector3 closestCorner = findClosestTorsoCornerToTeleportGoal(torso->getPartSizeUi(), torsoCFrame.pointToObjectSpace(newCharPosition));

			// Find Closest Obstacle To Goal
			Vector3 maxDisplacementAllowed;
			if (foundShortestDistanceFromCornerToObject(floorPart, this, deltaDisplacement, closestCorner, maxDisplacementAllowed))
			{
				newCharPosition = previousCharPosition + deltaDisplacement.unit() * sqrt((maxDisplacementAllowed.dot(maxDisplacementAllowed)));

			}
		}
	}
}

Vector3 Humanoid::getSimulatedFrictionVelocityOffset(PartInstance* floorPart, Vector3& newCharPosition, const Vector3& previousCharPosition, const Vector3& charPosInFloorSpace, const RBX::Velocity& previousFloorVelocity, float& netDt)
{
	STUB(0x7d000236);
	return Vector3();
}

void Humanoid::updateNetworkFloorPosition(PartInstance* floorPart, CoordinateFrame& previousFloorPosition, RBX::Velocity& lastFloorVelocity, float& netDt)
{
	Body* rootHumanBody = getRootBodyFast();
	if (floorPart && getWorld() && rootHumanBody && validateNetworkUpdateDistance(floorPart, previousFloorPosition, netDt))
	{
		Primitive* floorPrimitive = floorPart->getPartPrimitive();
		if (floorPrimitive->getWorld() == NULL)
			return;
		
		Vector3 charPosInObjectSpace = previousFloorPosition.pointToObjectSpace(rootHumanBody->getCoordinateFrame().translation);
		Vector3 charPosInWorldSpaceGoal =  floorPrimitive->getCoordinateFrame().pointToWorldSpace(charPosInObjectSpace);
		Matrix3 deltaRotation = (floorPrimitive->getCoordinateFrame().rotation * previousFloorPosition.rotation.transpose());
		// No Update needed if no rotation or displacement needs to be applied.
		// TODO: Fix this part for optimization. For some reason this causes many false
		// early outs when in BufferZone.
		if ((floorPrimitive->getCoordinateFrame().translation - previousFloorPosition.translation).squaredMagnitude() < epsilonDisplacementSqr  
			&& (floorPrimitive->getBody()->getVelocity() - lastFloorVelocity).linear.squaredMagnitude() < epsilonDisplacementSqr)
		{
			Vector3 eulerDeltaRot; 
			deltaRotation.toEulerAnglesXYZ(eulerDeltaRot.x, eulerDeltaRot.y, eulerDeltaRot.z);
			
			if ((floorPrimitive->getBody()->getVelocity() - lastFloorVelocity).rotational.squaredMagnitude() < epsilonDisplacementSqr && eulerDeltaRot.squaredMagnitude() < epsilonDisplacementSqr)
			{

				return;
			}
		}


		// Check for Obstacles
		truncateDisplacementIfObstacle(floorPart, charPosInWorldSpaceGoal, rootHumanBody->getCoordinateFrame().translation);

		
		// Grab Y Rotation ONLY
		Vector3 eulAngleRotation(0,0,0);
		deltaRotation.toEulerAnglesYZX(eulAngleRotation.y, eulAngleRotation.z, eulAngleRotation.x);
		Matrix3 deltaRotationAboutY = G3D::Matrix3::fromEulerAnglesYZX(eulAngleRotation.y, 0, 0);

		// Create new Coordinate Frame
		CoordinateFrame newFrame(rootHumanBody->getCoordinateFrame().rotation * deltaRotationAboutY);
		newFrame = newFrame + charPosInWorldSpaceGoal;
		
		Vector3 deltaDisplacement = (floorPrimitive->getCoordinateFrame().translation - previousFloorPosition.translation);

		Vector3 addedVelocity = getSimulatedFrictionVelocityOffset(floorPart, charPosInWorldSpaceGoal,  rootHumanBody->getCoordinateFrame().translation, charPosInObjectSpace, lastFloorVelocity, netDt);
		
		getRootBodyFast()->setPv(PV(newFrame, rootHumanBody->getVelocity() + addedVelocity), *getTorsoPrimitiveFast());
		Vector3 newCharPosInObjectSpace = floorPrimitive->getCoordinateFrame().pointToObjectSpace(rootHumanBody->getCoordinateFrame().translation);



	}
}

Vector3 getMaxAllowedDisplacement(const Vector3& floorVelocity, const float& netDt)
{
	STUB(0x7d000235);
	return Vector3();
}

bool Humanoid::validateNetworkUpdateDistance(PartInstance* floorPart, CoordinateFrame& previousFloorPosition, float& netDt)
{
	float bufferMoveDistanceSqr(25.0f);     // Allows some motion when we think the platform is not moving.
	Vector3 calculatedMaximumNetworkUpdate = getMaxAllowedDisplacement(floorPart->getVelocity().linear, netDt);
	Vector3 floorPositionDelta = floorPart->getCoordinateFrame().translation - previousFloorPosition.translation; 

	if (floorPositionDelta.squaredLength() < (calculatedMaximumNetworkUpdate.squaredLength() + bufferMoveDistanceSqr))
		return true;
	else
	{


		return false;
	}
}

void Humanoid::updateFloorSimPhaseCharVelocity(Primitive* floorPrim)
{
	STUB(0x7d000234);
}


bool Humanoid::shouldNotApplyFloorVelocity(Primitive* floorPrim)
{
	if (floorPrim && floorPrim->getAssembly() && floorPrim->getWorld() && primitiveIsLastFloor(floorPrim))
	{
		return (getCurrentFloorFilterPhase() >= Assembly::NoSim_SendIfSim && !floorPrim->getAnchoredProperty() );
	}
	return false;
}

bool Humanoid::primitiveIsLastFloor(Primitive* prim)
{
	shared_ptr<PartInstance> savedFloorPart = getLastFloor();

	Assembly* savedFloorAssembly = NULL;
	if (savedFloorPart && savedFloorPart->getPartPrimitive())
	{
		savedFloorAssembly = savedFloorPart->getPartPrimitive()->getAssembly();
	}

	Assembly* checkPrimAssembly = NULL;
	if (prim)
	{
		checkPrimAssembly = prim->getAssembly();
	}

	if (savedFloorAssembly && checkPrimAssembly && savedFloorAssembly->getAssemblyPrimitive() && checkPrimAssembly->getAssemblyPrimitive())
	{
		return true;
	}
	return false;
}

const Velocity Humanoid::getHumanoidRelativeVelocityToPart(Primitive* floorPrim)
{
	STUB(0x7d000233);
	return Velocity();
}

int Humanoid::getCurrentFloorFilterPhase()
{
	STUB(0x7d000232);
	return int();
}

int Humanoid::getCurrentFloorFilterPhase(Assembly* floorAssembly)
{
	STUB(0x7d000231);
	return int();
}

} // namespace

#include "reflection/EnumConverter.h"
namespace RBX { namespace Reflection {

template<> EnumRegistrar<Humanoid::NameOcclusion> EnumRegistrar<Humanoid::NameOcclusion>::registrar(0);
template<> TypeRegistrar<Humanoid::NameOcclusion> TypeRegistrar<Humanoid::NameOcclusion>::registrar(0);
template<> EnumRegistrar<Humanoid::Status> EnumRegistrar<Humanoid::Status>::registrar(0);
template<> TypeRegistrar<Humanoid::Status> TypeRegistrar<Humanoid::Status>::registrar(0);
} }
