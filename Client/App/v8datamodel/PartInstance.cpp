/* PartInstance.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2005 ROBLOX Corporation, All Rights Reserved */
#include "stdafx.h"

#include "V8DataModel/PartInstance.h"
#include "V8DataModel/JointInstance.h"
#include "V8DataModel/BasicPartInstance.h"
#include "V8DataModel/TouchTransmitter.h"
#include "V8DataModel/Workspace.h"
#include "V8DataModel/DataModel.h"
#include "V8World/Primitive.h"
#include "V8World/Contact.h"
#include "V8World/Clump.h"
#include "V8World/Assembly.h"
#include "V8World/Mechanism.h"
#include "V8World/HumanoidStage.h"
#include "V8World/RigidJoint.h"
#include "V8World/MotorJoint.h"
#include "V8World/World.h"
#include "v8world/SpatialFilter.h"
#include "V8World/Tolerance.h"
#include "V8Kernel/Body.h"
#include "V8Kernel/Connector.h"
#include "V8Kernel/Kernel.h"
#include "Tool/Dragger.h"
#include "Tool/ToolsArrow.h"
#include "Gui/Adorn.h"
#include "AppDraw/Draw.h"
#include "AppDraw/DrawAdorn.h"
#include "AppDraw/HitTest.h"
#include "Util/Math.h"
#include "Util/Color.h"
//- #include "util/RobloxGoogleAnalytics.h"
#include "Network/NetworkOwner.h"
#include "G3D/CollisionDetection.h"
//- #include "v8datamodel/PartCookie.h"

#include "humanoid/Humanoid.h"

#include "GfxBase/GfxPart.h"

#include "Network/Players.h"
#include "Network/api.h"
#include "v8world/ContactManager.h"
#include "Network/NetworkOwner.h"
#include "V8DataModel/ScriptContext.h"
#include "script/LuaInstanceBridge.h"
#include "V8DataModel/ModelInstance.h"
#include "V8DataModel/Surface.h"
#include "V8DataModel/FWService.h"
#include "Util/Utilities.h"
#include "G3D/Vector3.h"
#include "G3D/Matrix3.h"
#include "Util/DFFlag.h"
#include "Util/Object.h"
#include "decomp.h"
#include <cfloat>
#include "V8World/Joint.h"
#include "Util/BrickColor.h"
#include "Util/Faces.h"
#include "Util/SystemAddress.h"
#include "V8Tree/Instance.h"
#include "decomp.h"

// More descriptors read from the 2013 initializers
namespace RBX {
typedef PartInstance::TouchedSignal PartTouchedSignal;
static Reflection::EventDesc<PartInstance, void(shared_ptr<Instance>), PartTouchedSignal, PartTouchedSignal* (PartInstance::*)(bool)> event_Touched(&PartInstance::getOrCreateTouchedSignal, "Touched", "otherPart", Security::None);
static Reflection::EventDesc<PartInstance, void(shared_ptr<Instance>), PartTouchedSignal, PartTouchedSignal* (PartInstance::*)(bool)> event_touchedDeprecated(&PartInstance::getOrCreateTouchedSignal, "touched", "otherPart", Security::None, Reflection::Descriptor::Attributes::deprecated(event_Touched));
}

// Descriptors read from the 2013 initializers
namespace RBX {
static Reflection::EventDesc<PartInstance, void(shared_ptr<Instance>), rbx::signal<void(shared_ptr<Instance>)>, rbx::signal<void(shared_ptr<Instance>)>* (PartInstance::*)(bool)> event_LocalSimulationTouched(&PartInstance::getOrCreateLocalSimulationTouchedSignal, "LocalSimulationTouched", "part", Security::None);
static Reflection::EventDesc<PartInstance, void(shared_ptr<Instance>), rbx::signal<void(shared_ptr<Instance>)>, rbx::signal<void(shared_ptr<Instance>)>* (PartInstance::*)(bool)> event_StoppedTouching(&PartInstance::getOrCreateDeprecatedStoppedTouchingSignal, "StoppedTouching", "otherPart", Security::None);
static Reflection::EventDesc<PartInstance, void(), rbx::signal<void()>, rbx::signal<void()>* (PartInstance::*)(bool)> event_OutfitChanged(&PartInstance::getOrCreateOutfitChangedSignal, "OutfitChanged", Security::None);
static Reflection::BoundFuncDesc<PartInstance, float()> func_GetMass(&PartInstance::getMass_2013, "GetMass", Security::None);
}


// Reflection descriptors, from the 2013 initializers
namespace RBX {
const Reflection::EnumPropDescriptor<PartInstance, PartMaterial> PartInstance::prop_renderMaterial("Material", category_Appearance, &PartInstance::getRenderMaterial, &PartInstance::setRenderMaterial);
const Reflection::PropDescriptor<PartInstance, BrickColor> PartInstance::prop_BrickColor("BrickColor", category_Appearance, &PartInstance::getColor, &PartInstance::setColor);
const Reflection::PropDescriptor<PartInstance, G3D::Color3> PartInstance::prop_Color("Color", category_Appearance, &PartInstance::getColor3, &PartInstance::setColor3);
const Reflection::PropDescriptor<PartInstance, float> PartInstance::prop_Transparency("Transparency", category_Appearance, &PartInstance::getTransparencyXml, &PartInstance::setTransparency);
const Reflection::PropDescriptor<PartInstance, float> PartInstance::prop_Reflectance("Reflectance", category_Appearance, &PartInstance::getReflectance, &PartInstance::setReflectance);
static const Reflection::PropDescriptor<PartInstance, float> prop_AlphaModifier("AlphaModifier", category_Appearance, &PartInstance::getAlphaModifier, &PartInstance::setAlphaModifier);
const Reflection::PropDescriptor<PartInstance, bool> PartInstance::prop_Locked("Locked", category_Behavior, &PartInstance::getPartLocked, &PartInstance::setPartLocked);
const Reflection::PropDescriptor<PartInstance, float> PartInstance::prop_Friction("Friction", category_Data, &PartInstance::getFriction, &PartInstance::setFriction);
const Reflection::PropDescriptor<PartInstance, float> PartInstance::prop_Elasticity("Elasticity", category_Data, &PartInstance::getElasticity, &PartInstance::setElasticity);
const Reflection::PropDescriptor<PartInstance, bool> PartInstance::prop_Anchored("Anchored", category_Behavior, &PartInstance::getAnchored, &PartInstance::setAnchored);
static const Reflection::PropDescriptor<PartInstance, bool> prop_Dragging("DraggingV1", category_Behavior, &PartInstance::getDragging, &PartInstance::setDragging);
const Reflection::PropDescriptor<PartInstance, bool> PartInstance::prop_CanCollide("CanCollide", category_Behavior, &PartInstance::getCanCollide, &PartInstance::setCanCollide);
const Reflection::PropDescriptor<PartInstance, G3D::CoordinateFrame> PartInstance::prop_CFrame("CFrame", category_Data, &PartInstance::getCoordinateFrame, &PartInstance::setCoordinateFrameRoot);
static const Reflection::PropDescriptor<PartInstance, G3D::Vector3> prop_Position("Position", category_Data, &PartInstance::getTranslationUi, &PartInstance::setTranslationUi);
static const Reflection::PropDescriptor<PartInstance, G3D::Vector3> prop_Rotation("Rotation", category_Data, &PartInstance::getRotationUi, &PartInstance::setRotationUi);
const Reflection::PropDescriptor<PartInstance, G3D::Vector3> PartInstance::prop_Size("Size", category_Data, &PartInstance::getPartSizeUi, &PartInstance::setPartSizeXml);
static const Reflection::PropDescriptor<PartInstance, bool> prop_NetworkIsSleeping("NetworkIsSleeping", category_Data, &PartInstance::getNetworkIsSleeping, &PartInstance::setNetworkIsSleeping);
const Reflection::PropDescriptor<PartInstance, G3D::Vector3> PartInstance::prop_Velocity("Velocity", "Data", &PartInstance::getLinearVelocity, &PartInstance::setLinearVelocity);
const Reflection::PropDescriptor<PartInstance, G3D::Vector3> PartInstance::prop_RotVelocity("RotVelocity", "Data", &PartInstance::getRotationalVelocity, &PartInstance::setRotationalVelocityRoot);
static Reflection::PropDescriptor<PartInstance, float> prop_Density("SpecificGravity", "Data", &PartInstance::getSpecificGravity, NULL, Reflection::PropertyDescriptor::UI);
static Reflection::BoundFuncDesc<PartInstance, void()> desc_unjoin(&PartInstance::breakJoints, "BreakJoints", Security::None);
static Reflection::BoundFuncDesc<PartInstance, void()> dep_breakJoints(&PartInstance::breakJoints_2013, "breakJoints", Security::None, Reflection::Descriptor::Attributes::deprecated(desc_unjoin));
static Reflection::BoundFuncDesc<PartInstance, void()> desc_join(&PartInstance::makeJoints, "MakeJoints", Security::None);
static Reflection::BoundFuncDesc<PartInstance, void()> desc_joinOld(&PartInstance::makeJoints_2013, "makeJoints", Security::None);
//- static Reflection::BoundFuncDesc<PartInstance, float()> desc_getMass(&PartInstance::getMassScript, "GetMass", Security::None);
static Reflection::BoundFuncDesc<PartInstance, float()> desc_getMassOld(&PartInstance::getMass_2013, "getMass", Security::None);
static Reflection::BoundFuncDesc<PartInstance, bool()> desc_isGrounded(&PartInstance::isGrounded, "IsGrounded", Security::None);
static Reflection::BoundFuncDesc<PartInstance, boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const>(bool)> desc_getConnectedParts(&PartInstance::getConnectedParts, "GetConnectedParts", "recursive", false, Security::None);
static Reflection::PropDescriptor<PartInstance, G3D::Vector3> prop_size("size", "Part ", &PartInstance::getSize, &PartInstance::setSize, Reflection::PropertyDescriptor::STREAMING);
static Reflection::PropDescriptor<PartInstance, RBX::BrickColor> prop_BrickColorDep("brickColor", "Appearance", &PartInstance::getBrickColor, &PartInstance::setBrickColor, Reflection::PropertyDescriptor::Attributes::deprecated(Reflection::PropertyDescriptor::UI));
static Reflection::PropDescriptor<PartInstance, RBX::Faces> prop_ResizeableFaces("ResizeableFaces", "Behavior", &PartInstance::getResizeableFaces, NULL, Reflection::PropertyDescriptor::UI);
static Reflection::PropDescriptor<PartInstance, int> prop_ResizeIncrement("ResizeIncrement", "Behavior", &PartInstance::getResizeIncrement, NULL, Reflection::PropertyDescriptor::UI);
static Reflection::BoundFuncDesc<PartInstance, bool(RBX::NormalId, int)> desc_resize(&PartInstance::resize_reflected, "Resize", "normalId", "deltaAmount", Security::None);
static Reflection::BoundFuncDesc<PartInstance, bool(RBX::NormalId, int)> desc_dep_resize(&PartInstance::resize_reflected_2013, "resize", "normalId", "deltaAmount", Security::None, Reflection::Descriptor::Attributes::deprecated(desc_resize));
const Reflection::PropDescriptor<PartInstance, RBX::SystemAddress> PartInstance::prop_NetworkOwner("NetworkOwnerV3", "Data", &PartInstance::getNetworkOwnerV3, &PartInstance::setNetworkOwner, Reflection::PropertyDescriptor::REPLICATE_ONLY);
static Reflection::PropDescriptor<PartInstance, float> prop_ReceiveAge("ReceiveAge", "Part ", &PartInstance::getReceiveInterval, NULL, Reflection::PropertyDescriptor::HIDDEN_SCRIPTING);
}

DYNAMIC_FASTFLAG(HumanoidFloorPVUpdateSignal)

// Physical Material Properties

LOGGROUP(PartInstanceLifetime)

DYNAMIC_FASTFLAG(HumanoidCookieRecursive)

//Deprecate FormFactor

DYNAMIC_FASTFLAG(CleanUpInterpolationTimestamps)
DYNAMIC_FASTFLAG(PromoteAssemblyModifications)
namespace
{	inline bool isScriptIdentity(RBX::Security::Identities id) { return id == RBX::Security::LocalGUI_ || id == RBX::Security::GameScript_ || id == RBX::Security::GameScriptInRobloxPlace_ || id == RBX::Security::RobloxGameScript_ || id == RBX::Security::CmdLine_ || id == RBX::Security::StudioPlugin; }
	bool computeNetworkOwnerIsSomeoneElseImpl(const RBX::SystemAddress& address, const RBX::SystemAddress& localAddress)
	{
	STUB(0x7d000117);
	return bool();
}

	bool currentSecurityIdentityIsScript()
	{
		RBX::Security::Context securityContext = RBX::Security::Context::current();

		if (securityContext.identity == RBX::Security::LocalGUI_ ||
			securityContext.identity == RBX::Security::GameScript_ ||
			securityContext.identity == RBX::Security::GameScriptInRobloxPlace_ ||
			securityContext.identity == RBX::Security::RobloxGameScript_ ||
#if defined(RBX_STUDIO_BUILD)
            securityContext.identity == RBX::Security::StudioPlugin ||
#endif
			securityContext.identity == RBX::Security::CmdLine_)
		{
			return true;
		} else {
			return false;
		}
	}
}

namespace RBX {

bool PartInstance::showContactPoints = false;
bool PartInstance::showJointCoordinates = false;
bool PartInstance::highlightSleepParts = false;
bool PartInstance::highlightAwakeParts = false;
bool PartInstance::showBodyTypes = false;
bool PartInstance::showAnchoredParts = false;
bool PartInstance::showPartCoordinateFrames = false;
bool PartInstance::showUnalignedParts = false;
bool PartInstance::showSpanningTree = false;
bool PartInstance::showMechanisms = false;
bool PartInstance::showAssemblies = false;
bool PartInstance::showReceiveAge = false;
bool PartInstance::disableInterpolation = false;
bool PartInstance::showInterpolationPath = false;

const char* const  sPart = "BasePart";

// Declare some dictionary entries
//- static const RBX::Name& namePart = RBX::Name::declare(sPart);
//- static const RBX::Name& nameCFrame = RBX::Name::declare("CFrame");
//- static const RBX::Name& namePosition = RBX::Name::declare("Position");

using namespace Reflection;

///////////////////////////
// New stuff - coordinate frame, Ui Position, Velocity
// Old files used PVInstance::"CoordinateFrame", "Velocity" and "RotVel", but
// no files really had any legacy velocity data - the Velocity field here will pick up the Velocity of old PVInstances for parts


//////////////////////////

const char* category_Part = "Part ";

namespace Reflection {
//- template<>
//- EnumDesc<PartInstance::FormFactor>::EnumDesc()
//- :EnumDescriptor("FormFactor")
//- {
//- STUB(0x7d0001e9);
//- }
//- template<>
//- EnumDesc<PartMaterial>::EnumDesc()
//- :EnumDescriptor("Material")
//- {
//- STUB(0x7d0001e8);
//- }
template<>
PartMaterial& Variant::convert<PartMaterial>(void)
{
	return genericConvert<PartMaterial>();
}
}//namespace Reflection
template<>
bool StringConverter<PartMaterial>::convertToValue(const std::string& text, PartMaterial& value)
{
	return Reflection::EnumDesc<PartMaterial>::singleton().convertToValue(text.c_str(),value);
}
// FUNCTION: PLAYER 0x0071b7a0
// FUNCTION: STUDIO 0x007b7220
// Network Ownership API
// shape, size, form factor - both UI and streaming
// color, transparency, reflectance, anchored, canCollide, locked
// DFFlagNetworkOwnershipRuleReplicates -> Commented Out for now because cannot introduce new Enum safely
//static const EnumPropDescriptor<PartInstance, NetworkOwnership> prop_networkOwnershipRule("NetworkOwnershipRule", category_Behavior, &PartInstance::getNetworkOwnershipRule, &PartInstance::setNetworkOwnershipRule, PropertyDescriptor::REPLICATE_ONLY);
//Client side only LocalTransparencyModifier property
// Used for network communication - streamed, not in the UI
// Nuked "v1" because the "" empty string is no longer legal
#ifdef RBX_TEST_BUILD
#endif
// New way of reporting touches
// Temporary property for handling concurrent drags
Extents PartInstance::computeExtentsWorld() const
{
	return getConstPartPrimitive()->getExtentsWorld();
}
// STUB: PLAYER 0x007212f0
// STUB: STUDIO 0x007bcef0
void PartInstance::addTouchTransmitter()
{
	RBXASSERT(!onDemandRead() || onDemandRead()->touchTransmitter == NULL);
	shared_ptr<TouchTransmitter> tt = Creatable<Instance>::create<TouchTransmitter>();
	tt->setParent(this);

	if (tt->getParent() == this)	// sanity check
		onDemandWrite()->touchTransmitter = tt.get();
}

void PartInstance::removeTouchTransmitter()
{
	if (!onDemandRead() || onDemandRead()->touchTransmitter == NULL)
		return;
	onDemandWrite()->touchTransmitter->setParent(NULL);
	onDemandWrite()->touchTransmitter = 0;
}

// STUB: PLAYER 0x007213f0
// STUB: STUDIO 0x007bcff0
void PartInstance::incrementTouchedSlotCount()
{
	RBX_CRASH_ASSERT(!onDemandRead() || onDemandRead()->touchedSlotCount >= 0);
	if (++(onDemandWrite()->touchedSlotCount) == 1) 
		// TODO: This isn't thread-safe, as it might appear
		addTouchTransmitter();
	RBX_CRASH_ASSERT(onDemandRead()->touchedSlotCount >= 0);
}

// STUB: PLAYER 0x0071adc0
// STUB: STUDIO 0x007b6930
void PartInstance::decrementTouchedSlotCount()
{
	RBX_CRASH_ASSERT(!onDemandRead() || onDemandRead()->touchedSlotCount >= 0);

	if (--(onDemandWrite()->touchedSlotCount) == 0)
		// TODO: This isn't thread-safe, as it might appear
		removeTouchTransmitter();
	RBX_CRASH_ASSERT(onDemandRead()->touchedSlotCount >= 0);
}

// STUB: PLAYER 0x0071ae90
// STUB: STUDIO 0x007b6a00
void PartInstance::onChildRemoved(Instance* child)
{
	Super::onChildRemoved(child);
	if (onDemandRead() && child == onDemandRead()->touchTransmitter)
		onDemandWrite()->touchTransmitter = NULL;
}

PartInstance::OnDemandPartInstance::OnDemandPartInstance(PartInstance* owner) 
	: touchTransmitter(NULL)
	, part(this, &OnDemandPartInstance::getPart)
	, isCurrentlyStreamRemovingPart(false)
{
	touchedSlotCount = 0;
	touchedSignal.part = owner;
	touchEndedSignal.part = owner;
}

static float toSpecificGravity(PartMaterial material)
{
	// http://www.simetric.co.uk/si_materials.htm
	switch (material)
	{
		case LEGACY_MATERIAL:
		case PLASTIC_MATERIAL: 
		case SMOOTH_PLASTIC_MATERIAL: 
		case NEON_MATERIAL:
			return 0.7;
		case WOOD_MATERIAL: return 0.350;				// Pine
		case WOODPLANKS_MATERIAL: return 0.350;
		case MARBLE_MATERIAL: return 2.563;
		case SLATE_MATERIAL: return 2.691;
		case CONCRETE_MATERIAL: return 2.403;
		case GRANITE_MATERIAL: return 2.691;
		case BRICK_MATERIAL: return 1.922;
		case PEBBLE_MATERIAL: return 2.403;
		case COBBLESTONE_MATERIAL: return 2.691;
		case RUST_MATERIAL: return 7.850;
		case DIAMONDPLATE_MATERIAL: return 7.850;
		case ALUMINUM_MATERIAL: return 7.700;
		case METAL_MATERIAL: return 7.850;
		case GRASS_MATERIAL: return 0.9;
		case SAND_MATERIAL: return 1.602;
		case FABRIC_MATERIAL: return 0.7;
		case ICE_MATERIAL: return 0.919;
		case AIR_MATERIAL: return 0;
		case WATER_MATERIAL: return 1;
		case ROCK_MATERIAL: return 2.691;
		case GLACIER_MATERIAL: return 0.919;
		case SNOW_MATERIAL: return 0.9;
		case SANDSTONE_MATERIAL: return 2.691;
		case MUD_MATERIAL: return 0.9;
		case BASALT_MATERIAL: return 2.691;
		case GROUND_MATERIAL: return 0.9;
		case CRACKED_LAVA_MATERIAL: return 2.691;
		default: RBXASSERT(false); return 1;
	}
}

static const char* partName("Part");

// STUB: PLAYER 0x007268d0
// STUB: STUDIO 0x007c1e00
PartInstance::PartInstance(const Vector3& initialSize)
	: DescribedNonCreatable<PartInstance, PVInstance, sPart>(partName, new FWFinal<FWPartInstance>())

	, raknetTime(0)
	, primitive(new Primitive(Geometry::GEOMETRY_BLOCK))
	, gfxPart(NULL)
	, cookie(0)
	, cachedNetworkOwnerIsSomeoneElse(false)
	, unk151(true)
{
	FASTLOG2(FLog::PartInstanceLifetime, "PartInstance created: %p, primitive: %p", this, primitive.get());

	primitive->setSurfaceType(NORM_Y, STUDS);
	primitive->setSurfaceType(NORM_Y_NEG, INLET);
	primitive->setSize(initialSize);
	primitive->setFriction(0.3f);
	primitive->setElasticity(0.5f);
	primitive->setSpecificGravity(toSpecificGravity(getRenderMaterial()));
	primitive->setAnchoredProperty(false);
	primitive->setPreventCollide(false);
	primitive->setOwner(this);

	onGuidChanged();
}

PartInstance::~PartInstance() 
{
	FASTLOG2(FLog::PartInstanceLifetime, "PartInstance destroyed: %p, primitive: %p", this, getPartPrimitive());



















	RBXASSERT(getPartPrimitive());
	RBXASSERT(getPartPrimitive()->getClump()==NULL);
	RBXASSERT(getPartPrimitive()->getWorld() == NULL);
}

// STUB: PLAYER 0x00726bb0
// STUB: STUDIO 0x007c20e0
OnDemandInstance* PartInstance::initOnDemand()
{
	return new OnDemandPartInstance(this);
}

// reset on part creation and on setting of PV - only server side;
void PartInstance::resetNetworkOwnerTime(double extraTime)
{
	networkOwnerTime = Time::now<Time::Fast>() + Time::Interval(extraTime);		// three seconds takeover server side
}
bool PartInstance::networkOwnerTimeUp() const
{
	return Time::now<Time::Fast>() > networkOwnerTime;
}
// FUNCTION: PLAYER 0x0071b800
// FUNCTION: STUDIO 0x007b7280
// Super Hack - any PartInstance named "Torso" tries to be the assembly root - somewhat consistent with the humanoid code
void PartInstance::setName(const std::string& value)
{
	Super::setName(value);
	FASTLOG1(FLog::PartInstanceLifetime, "PartInstance %p named", this);
	FASTLOGS(FLog::PartInstanceLifetime, "Name: %s", value);
	if (value == "HumanoidRootPart")
	{
		getPartPrimitive()->setSizeMultiplier(Primitive::ROOT_SIZE);
	} else if (value == "Torso") {
		getPartPrimitive()->setSizeMultiplier(Primitive::TORSO_SIZE);
	} else {
		getPartPrimitive()->setSizeMultiplier(Primitive::DEFAULT_SIZE);
	}
}
// STUB: PLAYER 0x0071cf80
// STUB: STUDIO 0x007b89d0
void PartInstance::onGuidChanged()
{
	RBXASSERT(!fw()->myWorld.get());
	getPartPrimitive()->setGuid(this->getGuid());
}


//	If size.x = 3.0,
// then 1/2 size = 1.5
// snapInPart = 1.5 - 1.0 = .5
CoordinateFrame PartInstance::worldSnapLocation() const
{
	Vector3 snapInPart;
	Vector3 halfSize = getConstPartPrimitive()->getSize() * 0.5f;
	snapInPart.y = -halfSize.y;									// i.e., at the bottom of the part
	snapInPart.x = halfSize.x - Math::iFloor(halfSize.x);		// i.e. Size 
	snapInPart.z = halfSize.z - Math::iFloor(halfSize.z);

	CoordinateFrame localSnapLocation(snapInPart);

	return getCoordinateFrame() * localSnapLocation;
}


bool PartInstance::aligned(bool useGlobalGridSetting) const
{
	CoordinateFrame myCoord = worldSnapLocation();
	
	CoordinateFrame myCoordSnapped;
	
	if (!useGlobalGridSetting || AdvArrowToolBase::advGridMode == DRAG::ONE_STUD)
		myCoordSnapped = Math::snapToGrid(myCoord, Dragger::dragSnap());
	else
	{
		if (AdvArrowToolBase::advGridMode == DRAG::QUARTER_STUD)  // Note "QUARTER_STUD" == 0.2 Stud
			myCoordSnapped = Math::snapToGrid(myCoord, Vector3(0.2f, 0.1f, 0.2f)); // Vertical snapping relies on 0.1 increments
		else
			return false;
	}



	bool isAligned = Math::fuzzyEq(myCoord, myCoordSnapped);
#ifdef _DEBUG
	if (isAligned) {
		Vector3 extentPoint = getConstPartPrimitive()->getSize();
		Vector3 pointInMe = myCoord.pointToWorldSpace(extentPoint);
		Vector3 pointSnapped = myCoordSnapped.pointToWorldSpace(extentPoint);
		float delta = (pointInMe - pointSnapped).magnitude();
		RBXASSERT(delta < (Tolerance::maxOverlapOrGap() * 0.5));
	}
#endif
	return isAligned;
}

// FUNCTION: PLAYER 0x0071b8b0
// FUNCTION: STUDIO 0x007b7330
bool PartInstance::lockedInPlace() const		// true if you could not normally "pull" this part out
{
	bool weldTop = false;
	bool weldBottom = false;
	const Joint* j = getConstPartPrimitive()->getConstFirstJoint();
	while (j) {
		if (RigidJoint::isRigidJoint(j) || Joint::isMotorJoint(j))
		{
			NormalId norm = j->getNormalId(j->getPrimitiveId(getConstPartPrimitive()));
			if (norm == NORM_Y) {
				weldTop = true;
			}
			if (norm == NORM_Y_NEG) {
				weldBottom = true;
			}
		}
		j = getConstPartPrimitive()->getConstNextJoint(j);
	}
	return (weldTop && weldBottom);
}
// STUB: PLAYER 0x00726c10
// STUB: STUDIO 0x007c2140
// Determines whether the local simulation engine should report touches
bool PartInstance::reportTouches() const
{
    bool hasTouchedSignalConnections =
        onDemandRead() && (!onDemandRead()->touchedSignal.empty() || !onDemandRead()->localSimulationTouchedSignal.empty());
	return (
                hasTouchedSignalConnections
			||  hasTouchTransmitter()
			||	this->findConstFirstChildOfType<TouchTransmitter>()
			);
}
void PartInstance::primitivesToParts(const G3D::Array<Primitive*>& primitives,
									 std::vector<shared_ptr<PartInstance> >& parts)
{
	for (unsigned int i = 0; i < static_cast<unsigned int>(primitives.size()); ++i) {
		PartInstance* part = PartInstance::fromPrimitive(primitives[i]);
		parts.push_back(shared_from(part));
	}
}
void PartInstance::findParts(Instance* instance, std::vector<weak_ptr<PartInstance> >& parts)
{
	if (PartInstance* part = Instance::fastDynamicCast<PartInstance>(instance)) {
		parts.push_back(shared_from(part));
	}
	for (size_t i = 0; i < instance->numChildren(); i++) {
		findParts(instance->getChild(i), parts);
	}
}
// STUB: PLAYER 0x0071d200
// STUB: STUDIO 0x007b8c50
bool PartInstance::nonNullInWorkspace(shared_ptr<PartInstance> part)
{
	bool answer = part && part->myWorld() != NULL;
	RBXASSERT(!answer || part->getPartPrimitive()->inPipeline());
	return answer;
}
bool PartInstance::partIsLegacyCustomPhysProperties(const PartInstance* part)
{
	STUB(0x7d000114);
	return bool();
}
void convertPartsToNewGANotify(DataModel* dataModel)
{
	STUB(0x7d000113);
}
void PartInstance::convertToNewPhysicalPropRecursive(RBX::Instance* instance)
{
	STUB(0x7d000112);
}
bool PartInstance::instanceOrChildrenContainsNewCustomPhysics(RBX::Instance* instance)
{
	STUB(0x7d000111);
	return bool();
}
Vector3 PartInstance::xmlToUiSize(const Vector3& xmlSize) const
{
	Vector3 uiSize = xmlSize;
	{
		switch (getFormFactor())
		{
		case BRICK:
			uiSize.y = xmlSize.y / brickHeight();
			break;
		case PLATE:
			uiSize.y = xmlSize.y / plateHeight();	//   /= 0.4;
			break;
		default:
			break;
		}
	}
	return uiSize;
}
// FUNCTION: PLAYER 0x0071d2e0
// FUNCTION: STUDIO 0x007b8d30
Vector3 PartInstance::uiToXmlSize(const Vector3& uiSize) const
{
	Vector3 gridUiSize, newRbxSize;
	{
		switch (getFormFactor())
		{
		case BRICK:
			gridUiSize = Math::iRoundVector3(uiSize.max(getMinimumUiSize()));
			newRbxSize = gridUiSize;
			newRbxSize.y = gridUiSize.y * brickHeight();
			break;
		case PLATE:
			gridUiSize = Math::iRoundVector3(uiSize.max(getMinimumUiSize()));
			newRbxSize = gridUiSize;
			newRbxSize.y = gridUiSize.y * plateHeight();
			break;
		case SYMETRIC:
			newRbxSize = Math::iRoundVector3(uiSize.max(getMinimumUiSize()));
			break;
		case CUSTOM:
		default:
			newRbxSize = uiSize.max(getMinimumUiSizeCustom());
			break;
		}
	}
	return newRbxSize;
}
// FUNCTION: PLAYER 0x00720ae0
// FUNCTION: STUDIO 0x007bc500
void PartInstance::onCameraNear(float distance)
{
	if (distance < cameraTransparentDistance())
		setLocalTransparencyModifier(0.0f);
	else if (distance < cameraTranslucentDistance())
		setLocalTransparencyModifier(0.5f);
	else
		setLocalTransparencyModifier(1.0f);
}



// STUB: PLAYER 0x007228d0
// STUB: STUDIO 0x007be040
void PartInstance::onClumpChanged() {
	if (onDemandRead())
		onDemandWrite()->clumpChangedSignal();
	if (getGfxPart())
		getGfxPart()->onClumpChanged();
}
// STUB: PLAYER 0x00722910
// STUB: STUDIO 0x007be080
void PartInstance::onSleepingChanged(bool sleeping) {
	shared_ptr<Instance> keep(shared_from(this));
	RBXASSERT(sleeping == getSleeping());
	if(onDemandRead())
		onDemandWrite()->sleepingChangedSignal(sleeping);
	if(getGfxPart())
		getGfxPart()->onSleepingChanged(sleeping, this);
	shouldRenderSetDirty();
}
// FUNCTION: PLAYER 0x00722a80
// FUNCTION: STUDIO 0x007be1f0
void PartInstance::onBuoyancyChanged( bool value )
{
	buoyancyChangedSignal(value);
}
// FUNCTION: PLAYER 0x0071aff0
// FUNCTION: STUDIO 0x007b6b30
bool PartInstance::isInContinousMotion() {
	return interpolatedCFrame.needsCompute;	// 0x111
}
// FUNCTION: PLAYER 0x006de360
// FUNCTION: STUDIO 0x007c08d0
bool PartInstance::askSetParent(const Instance* instance) const {
	return Instance::fastDynamicCast<ModelInstance>(instance)!=NULL;
}
// FUNCTION: PLAYER 0x0071b970
	// FUNCTION: STUDIO 0x007b8f90
	PartInstance* PartInstance::fromPrimitive(Primitive* p) {
		return p ? static_cast<PartInstance*>(p->getOwner()) : NULL;
	}
const PartInstance* PartInstance::fromConstPrimitive(const Primitive* p) {
	return p 
		? rbx_static_cast<PartInstance*>(p->getOwner())
		: NULL;
}
// STUB: PLAYER 0x0071b990
// STUB: STUDIO 0x007b73f0
Clump* PartInstance::getClump() {
	Primitive* p = this->getPartPrimitive();
	RBXASSERT(p);
	return p ? p->getClump() : NULL;
}

const Clump* PartInstance::getConstClump() const
{
	const Primitive* p = this->getConstPartPrimitive();
	RBXASSERT(p);
	return p ? p->getConstClump() : NULL;
}


PartInstance* PartInstance::fromAssembly(Assembly* a)
{
	RBXASSERT(a);
	Primitive* p = a->getAssemblyPrimitive();
	return PartInstance::fromPrimitive(p);
}

// STUB: PLAYER 0x0071b9f0
// STUB: STUDIO 0x007b7450
const PartInstance* PartInstance::fromConstAssembly(const Assembly* a)
{
	RBXASSERT(a);
	const Primitive* p = a->getConstAssemblyPrimitive();
	return PartInstance::fromConstPrimitive(p);
}

// FUNCTION: PLAYER 0x0071ba60
// STUB: STUDIO 0x007b74c0
// destroy explicit (manual) joints and implicit (auto) joints 
void PartInstance::destroyJoints()
{
	if (World* world = Workspace::getWorldIfInWorkspace(this))
		world->destroyAutoJoints(getPartPrimitive(), true);
}

// only destroy auto joints
void PartInstance::destroyImplicitJoints()
{
	if (World* world = Workspace::getWorldIfInWorkspace(this)) {
		world->destroyAutoJoints(getPartPrimitive(), false);
	}
}

// FUNCTION: PLAYER 0x0071bac0
// FUNCTION: STUDIO 0x007b7520
void PartInstance::join()
{
	if (World* world = Workspace::getWorldIfInWorkspace(this)) {
		world->createAutoJoints(getPartPrimitive());
	}
}

bool PartInstance::computeSurfacesNeedAdorn() const
{
	for (int i = 0; i < 6; ++i) {
		SurfaceType type = getSurfaceType(NormalId(i));
		if (type == ROTATE 
			|| type == ROTATE_P
			|| type == ROTATE_V) 
		{
			return true;
		}
	}
	return false;
}

// STUB: STUDIO 0x007ba620
Part PartInstance::OnDemandPartInstance::getPart()
{
	PartInstance* p = touchedSignal.part;
	const Primitive* primitive = p->getConstPartPrimitive();
	Vector6<SurfaceType> surfaces;
	for (int i = 0; i < 6; ++i)
		surfaces[i] = primitive->getSurfaceType(static_cast<NormalId>(i));

	float alpha = 1.0f - (1.0f - (1.0f - p->partFw()->transparency) * p->partFw()->alphaModifier);
	return Part(p->getPartType(), primitive->getSize(), Color4(Color3(p->partFw()->brickColor.get().color3()), alpha), surfaces, p->getRenderingCoordinateFrame());
}

// FUNCTION: STUDIO 0x007ba730
const Part& PartInstance::getPart()
{
	ComputeProp<Part, OnDemandPartInstance>& part = onDemandWrite()->part;
	part.getValue();
	part.getLastValue().coordinateFrame = calcRenderingCoordinateFrame();
	return part.getLastValue();
}







// STUB: PLAYER 0x00726cb0
// STUB: STUDIO 0x007c21e0
void PartInstance::onServiceProvider(ServiceProvider* oldProvider, ServiceProvider* newProvider)
{
	if (newProvider)
	{
		FWService* fwService = newProvider->find<FWService>();
		boost::shared_ptr<FWBase>& fwMain = fwRef()->fwPtr;
		if (!fwMain->getHolder())
			fwService->partDict().registerFlyweight(fwRef());
		else
			RBXASSERT(fwService->isOwnedHolder(fwMain.get()->getHolder()));
	}
}

// STUB: PLAYER 0x0071b0a0
// STUB: STUDIO 0x007b68a0
static bool computeIsSomeoneElse(const RBX::SystemAddress& owner, const RBX::SystemAddress& localAddress)
{
	bool assigned = owner != Network::NetworkOwner::Unassigned() && owner != Network::NetworkOwner::Server();
	return owner != localAddress && assigned;
}

// STUB: PLAYER 0x00723740
// STUB: STUDIO 0x007becd0
void PartInstance::updatePrimitiveState()
{
	Workspace* workspace = Workspace::getWorkspaceIfInWorkspace(this);
	World* newWorld = workspace ? workspace->getWorld() : NULL;
	if (newWorld != fw()->myWorld.get())
	{
		RBXASSERT(fw()->myWorld.get() || (getPartPrimitive()->getClump()==NULL));
		if (fw()->myWorld.get())
		{
			Primitive* primitive = getPartPrimitive();
			for (int i = 0; i < primitive->getNumContacts(); ++i)
				if (primitive->getContact(i)->getEdgeState() > 0)
					reportUntouch(shared_from(PartInstance::fromPrimitive(primitive->getContactOther(i))));
			setMovingManager(NULL);
			fw()->myWorld.get()->removePrimitive(primitive, onDemandRead() && onDemandRead()->isCurrentlyStreamRemovingPart);
		}
		fw()->myWorld.set(newWorld, fwRef());
		if (fw()->myWorld.get())
		{
			fw()->myWorld.get()->insertPrimitive(getPartPrimitive());
			setMovingManager(workspace);
			RBX::SystemAddress localAddress = Network::Players::findLocalSimulatorAddress(this);
			if (getNetworkOwner() == Network::NetworkOwner::Unassigned())
			{
				if (Network::Player* player = Network::Players::findLocalPlayer(this))
				{
					CoordinateFrame head;
					if (player->hasCharacterHead(head))
					{
						getPartPrimitive()->setNetworkOwner(localAddress);
						unk151 = true;
					}
				}
				else
				{
					getPartPrimitive()->setNetworkOwner(Network::NetworkOwner::Server());
					unk151 = false;
				}
			}
			cachedNetworkOwnerIsSomeoneElse = computeIsSomeoneElse(getNetworkOwner(), localAddress);
		}
	}
}


// FUNCTION: PLAYER 0x007239f0
// FUNCTION: STUDIO 0x007bef80
// Into / out of the World (not datamodel)
void PartInstance::onAncestorChanged(const AncestorChanged& event)
{
	Super::onAncestorChanged(event);
	updatePrimitiveState();
}
























// FUNCTION: PLAYER 0x0071d570
// FUNCTION: STUDIO 0x007b8fe0
bool PartInstance::shouldRender3dAdorn() const
{
	return getTransparencyUi() < 1.0f && (partNeeds3dAdorn() || computeSurfacesNeedAdorn()
		|| showContactPoints || showJointCoordinates || highlightSleepParts || highlightAwakeParts || showBodyTypes
		|| showPartCoordinateFrames || showAnchoredParts || showUnalignedParts || showSpanningTree
		|| Workspace::showEPhysicsOwners || Workspace::showEPhysicsRegions
		|| showMechanisms || showAssemblies || showReceiveAge);
}














// STUB: PLAYER 0x0071ed40
// STUB: STUDIO 0x007ba790
void PartInstance::render3dAdorn(Adorn* adorn) 
{
	STUB(0x7d00004a);
}

// FUNCTION: PLAYER 0x00720340
// FUNCTION: STUDIO 0x007bbd90
void PartInstance::render3dSelect(Adorn* adorn, SelectState selectState) 
{
	Draw::selectionBox(
		getPart(),
		adorn,
		selectState,
		0.02f);
}





// STUB: PLAYER 0x00720370
// STUB: STUDIO 0x007bbdc0
bool PartInstance::hitTestImpl(const RBX::RbxRay& worldRay, Vector3& worldHitPoint) 
{
	RBX::RbxRay rayInPartCoords = getCoordinateFrame().toObjectSpace(worldRay);	

	Vector3 hitPointInPartCoords;

	bool answer = HitTest::hitTest(getPart(), rayInPartCoords, hitPointInPartCoords, 1.0);

	if (answer)
	{
		worldHitPoint = getCoordinateFrame().pointToWorldSpace(hitPointInPartCoords);
		return true;
	}
	return false;
}



// TODO:  Change this - should occur on a surface by surface basis

void PartInstance::onSurfaceChanged(NormalId surfId)
{
	if (onDemandRead())
		onDemandWrite()->part.setDirty();
	shouldRenderSetDirty();
}

////////////////////////////////////////////////////////////////////
//
// Sets and gets

// Server side - any pv change sets network owner to Server and resets the clock
void PartInstance::onPVChangedFromReflection()
{
	if (getNetworkOwner() != Network::NetworkOwner::Server() && Workspace::serverIsPresent(this))
	{
		resetNetworkOwnerTime(3.0);
		setNetworkOwner(Network::NetworkOwner::Server());
	}
}

shared_ptr<const Instances> PartInstance::getTouchingParts()
{
	RBXASSERT(getPartPrimitive());

	if (ContactManager* contactManager = Workspace::getContactManagerIfInWorkspace(this))
		return contactManager->getPartCollisions(getPartPrimitive());

	return shared_ptr<const Instances>();
}
























































































































































































































































































// STUB: PLAYER 0x00720cd0
// STUB: STUDIO 0x007bc7f0
void PartInstance::safeMove()
{
	RBXASSERT(getPartPrimitive());
	RBXASSERT_IF_VALIDATING(!getPartPrimitive()->hasAutoJoints());

	if (ContactManager* contactManager = Workspace::getContactManagerIfInWorkspace(this)) {
		G3D::Array<Primitive*> temp;
		temp.append(getPartPrimitive());
		Dragger::safeMoveNoDrop(temp, Vector3::zero(), *contactManager);
	}
}

void PartInstance::addInterpolationSample(const CoordinateFrame& value, const Velocity& velocity, const RemoteTime& timeStamp, Time now, float localTimeOffest, int numNodesAhead)
{
	STUB(0x7d000049);
}

void PartInstance::setInterpolationDelay(float value)
{
	STUB(0x7d000107);
}

// All position changes from script go through this function
void PartInstance::setPhysics(const CoordinateFrame& value)
{
	if (value != getPartPrimitive()->getCoordinateFrame())
	{
		getPartPrimitive()->setCoordinateFrame(value);
		if (onDemandRead())
			onDemandWrite()->part.setDirty();
	}
}

void PartInstance::setPhysics(const PV& pv)
{
	getPartPrimitive()->setVelocity(pv.velocity);
	setPhysics(pv.position);
}

// STUB: PLAYER 0x00725430
// STUB: STUDIO 0x007c09b0
void PartInstance::setCoordinateFrame(const CoordinateFrame& value)
{
	if (value != getPartPrimitive()->getCoordinateFrame())
	{
		CoordinateFrame legal = value;
		if (Math::hasNanOrInf(legal))
			legal = CoordinateFrame(Vector3(0.0f, -FLT_MAX, 0.0f));
		else
			Math::orthonormalizeIfNecessary(legal.rotation);

		interpolatedCFrame.clearHistory();
		interpolatedCFrame.setRenderedFrame(legal);
		setPhysics(legal);
		onPVChangedFromReflection();
		raisePropertyChanged(prop_CFrame);
		raisePropertyChanged(prop_Position);
		raisePropertyChanged(prop_Rotation);
		if (onDemandRead())
			onDemandWrite()->cframeChangedFromReflectionSignal();
	}
}

// The mechanism's root part interpolates between network samples once per UI step; every other part follows it rigidly.
// STUB: PLAYER 0x0071d640
// STUB: STUDIO 0x007b90b0
CoordinateFrame PartInstance::computeRenderingCoordinateFrame(PartInstance* mechanismRootPart)
{
	RBXASSERT(this->getConstPartPrimitive()->getConstMechanism() == mechanismRootPart->getConstPartPrimitive()->getConstMechanism());
	RBXASSERT(mechanismRootPart->getConstPartPrimitive()->getConstMechanism()->getConstMechanismPrimitive() == mechanismRootPart->getConstPartPrimitive());
	if (this == mechanismRootPart)
	{
		if (Workspace* workspace = Workspace::getWorkspaceIfInWorkspace(this))
			if (World* world = workspace->getWorld())
				if (world->getUiStepId() > mechanismRootPart->interpolatedCFrame.getUiStepId())
				{
					mechanismRootPart->interpolatedCFrame.setUiStepId(world->getUiStepId());
					return interpolatedCFrame.computeValue(this);
				}
		return interpolatedCFrame.getLastComputedValue();
	}
	CoordinateFrame offset = mechanismRootPart->getPartPrimitive()->getCoordinateFrame().toObjectSpace(getPartPrimitive()->getCoordinateFrame());
	return mechanismRootPart->computeRenderingCoordinateFrame(mechanismRootPart) * offset;
}
// STUB: PLAYER 0x0071d7d0
// STUB: STUDIO 0x007b9240
CoordinateFrame PartInstance::getLastComputedRenderingCoordinateFrame(const PartInstance* mechanismRootPart) const
{
	RBXASSERT(this->getConstPartPrimitive()->getConstMechanism() == mechanismRootPart->getConstPartPrimitive()->getConstMechanism());
	RBXASSERT(mechanismRootPart->getConstPartPrimitive()->getConstMechanism()->getConstMechanismPrimitive() == mechanismRootPart->getConstPartPrimitive());
	if (this == mechanismRootPart)
		return interpolatedCFrame.getLastComputedValue();
	CoordinateFrame offset = mechanismRootPart->getConstPartPrimitive()->getCoordinateFrame().toObjectSpace(getConstPartPrimitive()->getCoordinateFrame());
	return mechanismRootPart->getLastComputedRenderingCoordinateFrame(mechanismRootPart) * offset;
}
// STUB: PLAYER 0x0071d900
// STUB: STUDIO 0x007b9370
CoordinateFrame PartInstance::getRenderingCoordinateFrame() const
{
	const Mechanism* mechanism = getConstPartPrimitive()->getConstMechanism();
	if (!disableInterpolation && mechanism && computeNetworkOwnerIsSomeoneElse() && !interpolatedCFrame.flagA)
		return getLastComputedRenderingCoordinateFrame(PartInstance::fromConstPrimitive(mechanism->getConstMechanismPrimitive()));
	return getConstPartPrimitive()->getCoordinateFrame();
}

// STUB: PLAYER 0x0071d9b0
// STUB: STUDIO 0x007b9420
CoordinateFrame PartInstance::calcRenderingCoordinateFrame()
{
	const Mechanism* mechanism = getConstPartPrimitive()->getConstMechanism();
	if (!disableInterpolation && mechanism && computeNetworkOwnerIsSomeoneElse() && !interpolatedCFrame.flagA)
		return computeRenderingCoordinateFrame(const_cast<PartInstance*>(PartInstance::fromConstPrimitive(mechanism->getConstMechanismPrimitive())));
	const CoordinateFrame& current = getPartPrimitive()->getCoordinateFrame();
	interpolatedCFrame.setRenderedFrame(current);
	return current;
}

bool PartInstance::computeNetworkOwnerIsSomeoneElse() const
{
	if (const Mechanism* m = getConstPartPrimitive()->getConstMechanism()) {
        // Use root of mechanism (not Assembly, as done previously) to determine network ownership
		const Primitive* mechRoot = m->getConstMechanismPrimitive();
		const PartInstance* mechRootPart = PartInstance::fromConstPrimitive(mechRoot);
		
		return mechRootPart->cachedNetworkOwnerIsSomeoneElse;
	}
	else {
		return false;
	}
}

// A bunch of heuristic rules to categorize a part as projectile
// STUB: PLAYER 0x007204c0
// STUB: STUDIO 0x007bbf10
bool PartInstance::isProjectile() const
{
	if (getLinearVelocity().squaredMagnitude() < 25.0 * 25.0)		// slow objects are not projectiles
		return false;
	
	const Primitive* p = getConstPartPrimitive();

	const Primitive* clumpRoot = p->getRoot<Primitive>();
	if (clumpRoot->numChildren() > 0)				// clumps of more than one parts are not projectiles
		return false;
	RBXASSERT(p == clumpRoot);
	const Clump* c = p->getConstClump();
	const Clump* assemblyRoot = c->getRootClump();
	if (assemblyRoot->numChildren() > 0)			// Assemblies of more than one clumps are not projectiles
		return false;
	RBXASSERT(c == assemblyRoot);
	const Assembly* a = p->getConstAssembly();
	const Assembly* mechanismRoot = Mechanism::getConstMovingAssemblyRoot(a);
	if (mechanismRoot->numChildren() > 0)			// Mechanisms of more than one assemblies are not projectiles
		return false;
	RBXASSERT(a == mechanismRoot);
	return true;
}
const CoordinateFrame& PartInstance::getCoordinateFrame() const
{
	return getConstPartPrimitive()->getCoordinateFrame();
}
void PartInstance::setCoordinateFrameRoot(const CoordinateFrame& value)
{
	setCoordinateFrame(value);
}
// FUNCTION: PLAYER 0x00720db0
// FUNCTION: STUDIO 0x007bc8d0
void PartInstance::setTranslationUi(const Vector3& set)
{
	CoordinateFrame current = getCoordinateFrame();
	if (current.translation != set)
    {
		current.translation = set;
		destroyJoints();
		setCoordinateFrame(current);
		safeMove();
		join();
	}
}
// FUNCTION: PLAYER 0x0071bc70
// FUNCTION: STUDIO 0x007b76d0
const Vector3& PartInstance::getTranslationUi() const
{
	return getConstPartPrimitive()->getCoordinateFrame().translation;		// getBody()->getPos();
}
// FUNCTION: PLAYER 0x00720e70
// FUNCTION: STUDIO 0x007bc990
/**
 * Sets the rotation of the part using euler angles (in degrees).
 */
void PartInstance::setRotationUi(const Vector3& set)
{
    CoordinateFrame current = getCoordinateFrame();
    Matrix3 rotation = Matrix3::fromEulerAnglesXYZ(Math::degreesToRadians(set.x),Math::degreesToRadians(set.y),Math::degreesToRadians(set.z));
    if ( rotation != current.rotation )
    {
        current.rotation = rotation;
		destroyJoints();
		setCoordinateFrame(current);
		safeMove();
		join();
    }
}
// FUNCTION: PLAYER 0x0071bc80
// FUNCTION: STUDIO 0x007b76e0
/**
 * Gets the rotation of the part using euler angles (in degrees).
 */
const Vector3 PartInstance::getRotationUi() const
{
    CoordinateFrame current = getCoordinateFrame();
    float x;
    float y;
    float z;
    current.rotation.toEulerAnglesXYZ(x,y,z);
    Vector3 v(
        Math::radiansToDegrees(x),
        Math::radiansToDegrees(y),
        Math::radiansToDegrees(z) );
    return v;
}
// STUB: PLAYER 0x00725580
// STUB: STUDIO 0x007c0b00
void PartInstance::setLinearVelocity(const Vector3& set)
{
	Primitive* prim = getPartPrimitive();
	PartInstance* part = this;
	Mechanism* mechanism = prim->getMechanism();
	if (DFFlag::PromoteAssemblyModifications && isScriptIdentity(Security::Context::current().identity) && mechanism) {
		prim = const_cast<Primitive*>(mechanism->getConstMechanismPrimitive());
		part = prim ? PartInstance::fromPrimitive(prim) : NULL;
	}
	Velocity vel = prim->getBody()->getVelocity();
	if (vel.linear != set) {
		vel.linear = set; prim->setVelocity(vel);
		part->onPVChangedFromReflection();
		part->raisePropertyChanged(PartInstance::prop_Velocity);
	}
}
float PartInstance::getMass() const
{
	return getConstPartPrimitive()->getConstBody()->getMass();
}
RBX::Vector3 PartInstance::getPrincipalMoment() const
{
	return getConstPartPrimitive()->getConstBody()->getIBodyV3();
}
int PartInstance::getMassScript(lua_State* L)
{
	lua_pushnumber(L, getMass());
	return 1;
}
const Velocity& PartInstance::getVelocity() const
{
	return getConstPartPrimitive()->getPV()->velocity;
}
const Vector3& PartInstance::getLinearVelocity() const
{
	return getConstPartPrimitive()->getPV()->velocity.linear;
}
// STUB: PLAYER 0x00721dd0
// STUB: STUDIO 0x007bd920
void PartInstance::setRotationalVelocityRoot(const Vector3& set)
{
	PartInstance* part = this;
	Mechanism* mechanism = getPartPrimitive()->getMechanism();
	if (DFFlag::PromoteAssemblyModifications && isScriptIdentity(Security::Context::current().identity) && mechanism) {
		Primitive* prim = const_cast<Primitive*>(mechanism->getConstMechanismPrimitive()); part = prim ? PartInstance::fromPrimitive(prim) : NULL;
	}
	part->setRotationalVelocity(set);
}
// STUB: PLAYER 0x007256b0
// STUB: STUDIO 0x007c0c30
void PartInstance::setRotationalVelocity(const Vector3& set)
{
	Velocity velocity = getPartPrimitive()->getPV()->velocity;
	if (velocity.rotational != set)
	{
		velocity.rotational = set;
		getPartPrimitive()->setVelocity(velocity);
		onPVChangedFromReflection();
		raisePropertyChanged(PartInstance::prop_RotVelocity);
	}
}

// FUNCTION: PLAYER 0x0071bd20
// FUNCTION: STUDIO 0x007b7780
const Vector3& PartInstance::getRotationalVelocity() const
{
	return getConstPartPrimitive()->getPV()->velocity.rotational;
}
// FUNCTION: PLAYER 0x0071bd30
// FUNCTION: STUDIO 0x007b7790
const Vector3& PartInstance::getPartSizeXml() const
{
	return getConstPartPrimitive()->getSize();
}
// FUNCTION: STUDIO 0x007b77a0
Vector3 PartInstance::getPartSizeUi() const
{
	return getConstPartPrimitive()->getSize();
}
// STUB: PLAYER 0x0071bd70
// STUB: STUDIO 0x007b77d0
void PartInstance::setPartSizeXml(const Vector3& rbxSize)
{
	if (rbxSize != getPartSizeXml())
	{
		Vector3 newSize = hasThreeDimensionalSize() ? rbxSize : rbxSize.xxx();
		if (onDemandRead() && onDemandWrite()->legacyOffset)
		{
			// old files keep the part by its corner, so the corner stays put
			CoordinateFrame corner = getPartPrimitive()->getGridCorner();
			getPartPrimitive()->setSize(newSize);
			getPartPrimitive()->setGridCorner(corner);
		}
		else
			getPartPrimitive()->setSize(newSize);
		raisePropertyChanged(prop_size);
		raisePropertyChanged(prop_Size);
		if (onDemandRead())
			onDemandWrite()->part.setDirty();
	}
}

void PartInstance::refreshPartSizeUi()
{
	STUB(0x7d0000fd);
}
// FUNCTION: PLAYER 0x00720f50
// FUNCTION: STUDIO 0x007bca70
void PartInstance::setPartSizeUnjoined(const Vector3& uiSize)
{
	RBXASSERT_VERY_FAST(!getPartPrimitive()->hasAutoJoints());
	Vector3 newRbxSize = this->uiToXmlSize(uiSize);
	setPartSizeXml(newRbxSize);
	safeMove();			// only moves if in-world
}
// STUB: PLAYER 0x00722a90
// STUB: STUDIO 0x007be200
void PartInstance::setPartSizeUi(const Vector3& uiSize)
{
	destroyJoints();
		// Snap to nearest alignment:
		Vector3 clampedSize = uiToXmlSize(xmlToUiSize(uiSize));
		if(clampedSize != getPartSizeXml()){
			setPartSizeXml(clampedSize );
		}
		else if(clampedSize != uiSize){
			refreshPartSizeUi();
		}
		safeMove();			// only moves if in-world
	join();
}
bool PartInstance::getDragging() const
{
	return getConstPartPrimitive()->getDragging();
}
// FUNCTION: PLAYER 0x0071be90
// FUNCTION: STUDIO 0x007b78f0
void PartInstance::setDragging(bool value)
{
	if (getPartPrimitive()->getDragging() != value)
	{
		getPartPrimitive()->setDragging(value);
		raisePropertyChanged(prop_Dragging);
	}
}
bool PartInstance::getNetworkIsSleeping() const
{
	return getConstPartPrimitive()->getNetworkIsSleeping();
}
// Only set through replication, or in the filter stage
//
void PartInstance::setNetworkIsSleeping(bool value)
{
	STUB(0x7d0000fb);
}
//- void PartInstance::onNetworkIsSleepingChanged(Time now)
//- {
//- STUB(0x7d000283);
//- }
// STUB: PLAYER 0x0071bf10
// STUB: STUDIO 0x007b7970
const RBX::SystemAddress PartInstance::getNetworkOwner() const
{
	RBXASSERT(getConstPartPrimitive());
	return getConstPartPrimitive()->getNetworkOwner();
}
void PartInstance::setNetworkOwnerNotifyIfServer(const RBX::SystemAddress value, bool ownershipBecomingManual)
{
	STUB(0x7d0000fa);
}
// STUB: PLAYER 0x0071bf80
// STUB: STUDIO 0x007b79e0
void PartInstance::setNetworkOwner(const RBX::SystemAddress value)
{
	const RBX::SystemAddress oldOwner = getPartPrimitive()->getNetworkOwner();
	if (value != oldOwner)
	{
		RBXASSERT(value != Network::NetworkOwner::Unassigned());
		RBX::SystemAddress localAddress = Network::Players::findLocalSimulatorAddress(this);
		if (oldOwner == localAddress)
			interpolatedCFrame.clearHistory();
		cachedNetworkOwnerIsSomeoneElse = (value != localAddress);
		getPartPrimitive()->setNetworkOwner(value);
		raisePropertyChanged(prop_NetworkOwner);
	}
}
void PartInstance::setNetworkOwnerAndNotify(const RBX::SystemAddress value)
{
	const RBX::SystemAddress oldOwner = getConstPartPrimitive()->getNetworkOwner();
	setNetworkOwner(value);
	notifyNetworkOwnerChanged(oldOwner);
}
void PartInstance::notifyNetworkOwnerChanged(const RBX::SystemAddress oldOwner)
{
	STUB(0x7d0000f8);
}
rbx::remote_signal<void(RBX::SystemAddress)>* PartInstance::getOrCreateNetworkOwnerChangedSignal(bool create)
{
    return NULL;
}
void PartInstance::processRemoteEvent(const EventDescriptor& descriptor, const EventArguments& args, const SystemAddress& source)
{
	STUB(0x7d0000f7);
}
bool PartInstance::getCanCollide() const
{
	return !getConstPartPrimitive()->getPreventCollide();
}
// FUNCTION: PLAYER 0x0071c0a0
// FUNCTION: STUDIO 0x007b7b00
void PartInstance::setCanCollide(bool value)
{
	bool preventCollide = !value;
	if (preventCollide != getPartPrimitive()->getPreventCollide()) {
		getPartPrimitive()->setPreventCollide( preventCollide );
		raiseChanged(prop_CanCollide);
	}
}
bool PartInstance::getAnchored() const
{
	return getConstPartPrimitive()->getAnchoredProperty();
}
// FUNCTION: PLAYER 0x0071c0f0
// FUNCTION: STUDIO 0x007b7b50
void PartInstance::setAnchored(bool value)
{
	if (value != getPartPrimitive()->getAnchoredProperty()) { getPartPrimitive()->setAnchoredProperty(value); raisePropertyChanged(prop_Anchored); }
}
// FUNCTION: PLAYER 0x0071c120
// STUB: STUDIO 0x007b7b80
bool PartInstance::isGrounded()
{
    return (primitive != NULL) && primitive->computeIsGrounded();
}
static void getConnectedPartsVisitor(Primitive *prim, shared_ptr<Instances> &inst)
{
    if (prim != NULL && PartInstance::fromPrimitive(prim) != NULL)
    {
        inst->push_back(shared_from(PartInstance::fromPrimitive(prim)));
    }
}
void PartInstance::getConnectedPartsRecursiveImpl(shared_ptr<Instances> &objs, boost::unordered_set<PartInstance*> &seen) const
{
    const Workspace* ws = Workspace::findConstWorkspace(this);
    const Instance* terrain = ws != NULL ? ws->getTerrain() : NULL;
    for (int i = 0; i < primitive->getNumJoints(); ++i)
    {
        Primitive* otherNeighbor = primitive->getJointOther(i);
        if (otherNeighbor != NULL  &&
            (Joint::isKinematicJoint(primitive->getJoint(i))))
        {
            PartInstance* otherPart = PartInstance::fromPrimitive(otherNeighbor);
            if (otherPart != NULL && otherPart != terrain && seen.find(otherPart) == seen.end())
            {
                seen.insert(otherPart);
                objs->push_back(shared_from(otherPart));
                otherPart->getConnectedPartsRecursiveImpl(objs, seen);
            }
        }
    }
}
void PartInstance::gatherResetOwnershipDataPreUnanchor(std::vector<Primitive*>& previousOwnershipRoots)
{
	Primitive* partPrim = getPartPrimitive();
	for (int i = 0; i < partPrim->getNumJoints(); ++i)
	{
		Primitive* otherNeighbor = partPrim->getJointOther(i);
		if (otherNeighbor)
		{
			if (Joint::isRigidJoint(partPrim->getJoint(i)))
			{
				// Kinematic Joint neighbors will be 
				if (Assembly* assembly = otherNeighbor->getAssembly())
				{
					for (int i = 0; i < assembly->numChildren(); i++)
					{
						if (Primitive* rootChildAssemblyPrim = assembly->getTypedChild<Assembly>(i)->getAssemblyPrimitive()->getRootMovingPrimitive())
						{
							previousOwnershipRoots.push_back(rootChildAssemblyPrim);
						}
					}
				}
			}
			else if (!otherNeighbor->computeIsGrounded())
			{
				// Free Motion joints will be their own assembly, make sure to Add their Root.
				if (Primitive* rootMovingPrim = otherNeighbor->getRootMovingPrimitive())
					previousOwnershipRoots.push_back(rootMovingPrim);
			}
		}
	}
}
void PartInstance::updateOwnershipSettingsPostUnAnchor(std::vector<Primitive*>& previousOwnershipRoots)
{
	RBX::SystemAddress consistentAddress;
	bool hasConsistentOwner;
	bool hasConsistentManualOwnershipRule;
	PartInstance::checkConsistentOwnerAndRuleResetRoots(consistentAddress, hasConsistentOwner, hasConsistentManualOwnershipRule, previousOwnershipRoots);
	Primitive* currentRootMovingPrim = getPartPrimitive()->getRootMovingPrimitive();
	if (hasConsistentOwner)
	{
		for (unsigned int i = 0; i < previousOwnershipRoots.size(); i++)
		{
			Primitive* rootPrim = previousOwnershipRoots[i]->getRootMovingPrimitive();
			if (previousOwnershipRoots[i] == rootPrim)
			{
				PartInstance::fromPrimitive(rootPrim)->setNetworkOwnerNotifyIfServer(consistentAddress, hasConsistentManualOwnershipRule);
			}
		}
		if (currentRootMovingPrim)
			PartInstance::fromPrimitive(currentRootMovingPrim)->setNetworkOwnerNotifyIfServer(consistentAddress, hasConsistentManualOwnershipRule);
	}
}
void PartInstance::gatherResetOwnershipDataPreAnchor(std::vector<Primitive*>& futureMechRoots, RootPrimitiveOwnershipData& ownershipData)
{
	STUB(0x7d00021a);
}
void PartInstance::updateOwnershipSettingsPostAnchor(std::vector<Primitive*>& futureMechRoots, RootPrimitiveOwnershipData& ownershipData)
{
	STUB(0x7d000219);
}
void PartInstance::updateResetOwnershipSettingsOnUnAnchor()
{
	STUB(0x7d000218);
}
// FUNCTION: PLAYER 0x00725790
// FUNCTION: STUDIO 0x007c0d10
shared_ptr<const Instances> PartInstance::getConnectedParts(bool recursive)
{
    const Workspace* ws = Workspace::findConstWorkspace(this);
    const Instance* terrain = ws != NULL ? ws->getTerrain() : NULL;
    shared_ptr<Instances> result(new Instances());
    if (!recursive)
    {
        result->push_back(shared_from(this));
        for (int i = 0; i < primitive->getNumJoints(); ++i)
        {
            Primitive* otherNeighbor = primitive->getJointOther(i);
            if (otherNeighbor != NULL && PartInstance::fromPrimitive(otherNeighbor) != NULL &&
                PartInstance::fromPrimitive(otherNeighbor) != terrain &&
                (Joint::isKinematicJoint(primitive->getJoint(i))))
            {
                result->push_back(shared_from(PartInstance::fromPrimitive(otherNeighbor)));
            }
        }
    } else { // recursive
        if (primitive != NULL && primitive->getAssembly() != NULL)
        {
            if (!primitive->getAssembly()->computeIsGrounded())
            {
                primitive->getAssembly()->visitPrimitives(boost::bind(&getConnectedPartsVisitor, _1, result));
            } else {
                boost::unordered_set<PartInstance*> seen = boost::unordered_set<PartInstance*>();
                // add ourself to the list of parts
                result->push_back(shared_from(this));
                seen.insert(this);
                getConnectedPartsRecursiveImpl(result, seen);
            }
        }
    }
    return result;
}
shared_ptr<Instance> PartInstance::getRootPart()
{
	PartInstance* part = NULL;
	if (primitive != NULL && primitive->getAssembly() != NULL)
	{	
		part = PartInstance::fromPrimitive(primitive->getAssembly()->getAssemblyPrimitive());
	}
	return shared_from(part);
}
// FUNCTION: PLAYER 0x00720680
// FUNCTION: STUDIO 0x007bc0d0
void PartInstance::setPartLocked(bool value)
{
	if (value != partFw()->locked)
	{
		partFw()->locked.set(value, fwRef());
		raisePropertyChanged(prop_Locked);
	}
}
// FUNCTION: PLAYER 0x00725b80
// FUNCTION: STUDIO 0x007c1100
bool PartInstance::getLocked(Instance* instance)
{
	if (PartInstance* part = Instance::fastDynamicCast<PartInstance>(instance)) {
		return part->getPartLocked();
	}
	else {
		for (size_t i = 0; i < instance->numChildren(); i++) {
			if (getLocked(instance->getChild(i))) {
				return true;
			}
		}
		return false;
	}
}
void PartInstance::setLocked(Instance* instance, bool value)
{
	if (PartInstance* part = Instance::fastDynamicCast<PartInstance>(instance)) {
		part->setPartLocked(value);
	}
	else {
		for (size_t i = 0; i < instance->numChildren(); i++) {
			setLocked(instance->getChild(i), value);
		}
	}
}
void PartInstance::printNetAPIDisabledMessage()
{
	StandardOut::singleton()->printf(MESSAGE_WARNING, "SetNetworkOwnership API Disabled");
}
PartMaterial PartInstance::getRenderMaterial() const
{
	return getConstPartPrimitive()->getPartMaterial();
}
// STUB: PLAYER 0x007206b0
// STUB: STUDIO 0x007bc100
void PartInstance::setRenderMaterial(PartMaterial value)
{
	if ((Material)value != partFw()->material)
	{
		partFw()->material.set((Material)value, fwRef());
		getPartPrimitive()->setSpecificGravity(toSpecificGravity(value));
		raisePropertyChanged(prop_Density);
		raisePropertyChanged(prop_renderMaterial);
	}
}
void PartInstance::setNetworkOwnerScript(shared_ptr<Instance> playerInstance)
{
	STUB(0x7d000217);
}
shared_ptr<Instance> PartInstance::getNetworkOwnerScript()
{
	STUB(0x7d000216);
	return shared_ptr<Instance>();
}
bool PartInstance::isPlayerCharacterPart(PartInstance* part)
{
	STUB(0x7d000215);
	return bool();
}
void PartInstance::checkConsistentOwnerAndRuleResetRoots(RBX::SystemAddress& consistentAddress, bool& hasConsistentOwner, bool& hasConsistentManualOwnershipRule, std::vector<Primitive*>& primRoots)
{
	STUB(0x7d000214);
}
// FUNCTION: PLAYER 0x00720710
// FUNCTION: STUDIO 0x007bc160
void PartInstance::setTransparency(float value)
{
	if (value != partFw()->transparency)
	{
		partFw()->transparency.set(value, fwRef());
		raisePropertyChanged(prop_Transparency);
		shouldRenderSetDirty();
	}
}
void PartInstance::setLocalTransparencyModifier(float value)
{
	if (value != partFw()->alphaModifier)
	{
		partFw()->alphaModifier.set(value, fwRef());
		raisePropertyChanged(prop_AlphaModifier);
	}
}

// FUNCTION: PLAYER 0x00720790
// FUNCTION: STUDIO 0x007bc1e0
void PartInstance::setReflectance(float value)
{
	if (value != partFw()->reflectance)
	{
		partFw()->reflectance.set(value, fwRef());
		raisePropertyChanged(prop_Reflectance);
	}
}
// STUB: PLAYER 0x007207d0
// STUB: STUDIO 0x007bc220
void PartInstance::setColor(BrickColor value)
{
	if (value != partFw()->brickColor.get())
	{
		partFw()->brickColor.set(value, fwRef());
		raisePropertyChanged(prop_BrickColor);
		raisePropertyChanged(prop_Color);
	}
}
// STUB: PLAYER 0x0071c140
// STUB: STUDIO 0x007b7ba0
void PartInstance::setFriction(float friction) 
{
	float newVal = G3D::clamp(friction, -FLT_MIN, FLT_MAX);
	if (newVal != getPartPrimitive()->getFriction()) {
		getPartPrimitive()->setFriction(newVal);
		raisePropertyChanged(prop_Friction);
	}
}
float PartInstance::getFriction() const						
{
	return getConstPartPrimitive()->getFriction();
}
// FUNCTION: PLAYER 0x0071c1b0
// FUNCTION: STUDIO 0x007b7c10
void PartInstance::setElasticity(float elasticity) 
{
	float newVal = G3D::clamp(elasticity, 0.0f, 1.0f);
	if (newVal != getPartPrimitive()->getElasticity()) {
		getPartPrimitive()->setElasticity(newVal);
		raisePropertyChanged(prop_Elasticity);
	}
}
float PartInstance::getElasticity() const						
{
	return getConstPartPrimitive()->getElasticity();
}
float PartInstance::getSpecificGravity() const
{
	return getConstPartPrimitive()->getSpecificGravity();
}
// mac: 0x44917A (67B, batch304: slot-61 destroyJoints + resizeImpl +
	// slot-60 join, by name per the IMoving-call precedent).
	// FUNCTION: PLAYER 0x00720810
	// FUNCTION: STUDIO 0x007bc260
	bool PartInstance::resize(NormalId normal, int increment)
	{
		destroyJoints();
		bool ok = resizeImpl(normal, increment);
		join();
		return ok;
	}
// FUNCTION: PLAYER 0x007280b0
// FUNCTION: STUDIO 0x007c3570
bool PartInstance::resizeFloat(NormalId localNormalId, float amount, bool checkIntersection)
{
	destroyJoints();
	bool result = advResizeImpl(localNormalId, amount, checkIntersection);
	join();
	return result;
}
// STUB: PLAYER 0x0071da70
// STUB: STUDIO 0x007b94e0
bool PartInstance::resizeImpl(NormalId localNormalId, int amount)
{
	RBXASSERT_VERY_FAST(!getPartPrimitive()->hasAutoJoints());
	if (amount == 0) {
		return false;
	}
	else {
		Vector3 originalSizeXml = getPartSizeXml();
		CoordinateFrame originalPosition = getCoordinateFrame();
		Vector3 deltaSizeUi; 
		float posNeg = (localNormalId < NORM_X_NEG) ? 1.0f : -1.0f;
		if (hasThreeDimensionalSize()) {
			deltaSizeUi[localNormalId % 3] = (float)amount;
		}
		else {
			{
				RBXASSERT(getFormFactor() == PartInstance::SYMETRIC);
			}
			deltaSizeUi = amount * Vector3(1,1,1);
		}  

		Vector3 newSizeUi = xmlToUiSize(originalSizeXml) + deltaSizeUi;
		Vector3 newSizeXml = uiToXmlSize(newSizeUi);			// will snap on setting uiSize;
		Vector3 deltaSizeXml = newSizeXml - originalSizeXml;
		Vector3 deltaSizeWorld = originalPosition.rotation * deltaSizeXml;
		Vector3 newTranslation = originalPosition.translation + (0.5f * deltaSizeWorld * posNeg);
		CoordinateFrame newCoord(originalPosition.rotation, newTranslation);
		setCoordinateFrame(newCoord);
		setPartSizeXml(newSizeXml);
		if (ContactManager* contactManager = Workspace::getContactManagerIfInWorkspace(this)) {
			if (Dragger::intersectingWorldOrOthers(	*this, 
													*contactManager, 
													Tolerance::maxOverlapAllowedForResize(),
													Dragger::maxDragDepth())) {
				setCoordinateFrame(originalPosition);
				setPartSizeXml(originalSizeXml);
				return false;
			}
		}
		return true;
	}
}
// STUB: PLAYER 0x00727ad0
// STUB: STUDIO 0x007c2f90
bool PartInstance::advResizeImpl(NormalId localNormalId, float amount, bool checkIntersection)
{




	RBXASSERT_VERY_FAST(!getPartPrimitive()->hasAutoJoints());

	// Blow out if the requested change is less than the min resize increment.
	if ( fabs(amount) < getMinimumResizeIncrement() ) {
		return false;
	}
	else {
		// Set the form factor to CUSTOM if resizing a part off the 1 stud grid (or 1.2 or 0.4 stud grid in the y-direction)
		if(getFormFactor() != PartInstance::CUSTOM)
		{
			float fractPart, intPart, resizeIncrement;
			switch(getFormFactor())
			{
				case PartInstance::BRICK:
                    resizeIncrement = (localNormalId == NORM_Y || localNormalId == NORM_Y_NEG) ? 1.2f : 1.0f;
					break;
				case PartInstance::PLATE:
					resizeIncrement = (localNormalId == NORM_Y || localNormalId == NORM_Y_NEG) ? 0.4f : 1.0f;
					break;
				case PartInstance::SYMETRIC:
				default:
					resizeIncrement = 1.0f;
					break;
			}

			fractPart = modff (fabs(amount)/resizeIncrement, &intPart);
			if(fractPart > 0.0001f)
			{
				BasicPartInstance* aBPI = this->fastDynamicCast<BasicPartInstance>();
				if(aBPI)
				{
					//aBPI->setFormFactorUi(PartInstance::CUSTOM);
				}
			}
		}

		Vector3 originalSizeXml = getPartSizeXml();
		CoordinateFrame originalPosition = getCoordinateFrame();
		Vector3 deltaSizeUi; 
		float posNeg = (localNormalId < NORM_X_NEG) ? 1.0f : -1.0f;
		if (hasThreeDimensionalSize()) {
			deltaSizeUi[localNormalId % 3] = (float)amount;
		}
		else {
			{
				RBXASSERT(getFormFactor() == PartInstance::SYMETRIC);
			}
			deltaSizeUi = amount * Vector3(1,1,1);
		}

		Vector3 newSizeUi = originalSizeXml + deltaSizeUi;
		Vector3 newSizeXml;
		newSizeXml.x = newSizeUi.x < getMinimumXOrZDimension() ? getMinimumXOrZDimension() : newSizeUi.x;
		newSizeXml.y = newSizeUi.y < getMinimumYDimension() ? getMinimumYDimension() : newSizeUi.y;
		newSizeXml.z = newSizeUi.z < getMinimumXOrZDimension() ? getMinimumXOrZDimension() : newSizeUi.z;
		Vector3 deltaSizeXml = newSizeXml - originalSizeXml;
		Vector3 deltaSizeWorld = originalPosition.rotation * deltaSizeXml;
		Vector3 newTranslation = originalPosition.translation + (0.5f * deltaSizeWorld * posNeg);
		CoordinateFrame newCoord(originalPosition.rotation, newTranslation);

		setCoordinateFrame(newCoord);
		setPartSizeXml(newSizeXml);

		if (checkIntersection)
		{
			if (ContactManager* contactManager = Workspace::getContactManagerIfInWorkspace(this)) {
				if (Dragger::intersectingWorldOrOthers(	*this, 
														*contactManager, 
														Tolerance::maxOverlapAllowedForResize(),
														Dragger::maxDragDepth())) {
					
					setCoordinateFrame(originalPosition);
					setPartSizeXml(originalSizeXml);
					return false;
				}
			}
		}

		return true;
	}
}

float PartInstance::getMinimumYDimension(void) const
{
	{
		switch (getFormFactor())
		{
		case BRICK:
			return 1.2f;
		case PLATE:
			return 0.4f;
		case CUSTOM:
			return 0.2f;
		default:
			return 1.0f;
		}
	}
}

float PartInstance::getMinimumXOrZDimension(void) const
{
	{
		switch (getFormFactor())
		{
		case CUSTOM:
			return 0.2f;
		default:
			return 1.0f;
		}
	}
}
// FUNCTION: PLAYER 0x0071c220
// FUNCTION: STUDIO 0x007b7c80
// This is in Grid Location units - parts have their corner at 0,0,0
Surface PartInstance::getSurface(const RBX::RbxRay& gridRay, int& surfaceId)
{
	const CoordinateFrame& currentCoord = getCoordinateFrame();
	RBX::RbxRay localRay = currentCoord.toObjectSpace(gridRay);
	Extents extents = getPartPrimitive()->getExtentsLocal();
	Vector3 hitPoint;
	G3D::CollisionDetection::collisionLocationForMovingPointFixedAABox(
							localRay.origin(),
							localRay.direction(),
							G3D::AABox(extents.min(), extents.max()),
							hitPoint);
	for (int i = 0; i < 3; ++i) {
		if (hitPoint[i] == extents.max()[i]) {
			surfaceId = i;
			return Surface(this, (NormalId)surfaceId);
		}
		if (hitPoint[i] == extents.min()[i]) {
			surfaceId = 3+i;
			return Surface(this, (NormalId)surfaceId);
		}
	}
	RBXASSERT_IF_VALIDATING(0);
	return Surface(NULL, NORM_X);
}
SurfaceType PartInstance::getSurfaceType(NormalId surfId) const
{
	return getConstPartPrimitive()->getSurfaceType(surfId);
}
// STUB: PLAYER 0x0071c3f0
// STUB: STUDIO 0x007b7e50
void PartInstance::setSurfaceType(NormalId surfId, SurfaceType type)
{
	if (type != getPartPrimitive()->getSurfaceType(surfId))
	{
		getPartPrimitive()->setSurfaceType(surfId, type);
		onSurfaceChanged(surfId);
		raiseSurfacePropertyChanged(Surface::getSurfaceTypeStatic(surfId));
	}
}
LegacyController::InputType PartInstance::getInput(NormalId surfId) const
{
	return getConstPartPrimitive()->getConstSurfaceData(surfId).inputType;
}
// STUB: PLAYER 0x0071c4b0
// STUB: STUDIO 0x007b7f10
void PartInstance::setSurfaceInput(NormalId surfId, LegacyController::InputType inputType)
{
	RBXASSERT(getPartPrimitive());
	SurfaceData current = getPartPrimitive()->getSurfaceData(surfId);
	if (inputType != current.inputType)
	{
		current.inputType = inputType;
		getPartPrimitive()->setSurfaceData(surfId, current);
		onSurfaceChanged(surfId);
		raiseSurfacePropertyChanged(Surface::getSurfaceInputStatic(surfId));
	}
}
// STUB: PLAYER 0x0071c570
// STUB: STUDIO 0x007b7fd0
float PartInstance::getParamA(NormalId surfId) const {
	RBXASSERT(getConstPartPrimitive());
	return getConstPartPrimitive()->getConstSurfaceData(surfId).paramA;
}
// STUB: PLAYER 0x0071c620
// STUB: STUDIO 0x007b8080
float PartInstance::getParamB(NormalId surfId) const {
	RBXASSERT(getConstPartPrimitive());
	return getConstPartPrimitive()->getConstSurfaceData(surfId).paramB;
}

// STUB: PLAYER 0x0071c6d0
// STUB: STUDIO 0x007b8130
void PartInstance::setParamA(NormalId surfId, float value)
{
	SurfaceData current = getPartPrimitive()->getSurfaceData(surfId);
	if (current.paramA != value)
	{
		current.paramA = value;
		getPartPrimitive()->setSurfaceData(surfId, current);
		onSurfaceChanged(surfId);
		raiseSurfacePropertyChanged(Surface::getParamAStatic(surfId));
	}
}

// STUB: PLAYER 0x0071c760
// STUB: STUDIO 0x007b81c0
void PartInstance::setParamB(NormalId surfId, float value)
{
	SurfaceData current = getPartPrimitive()->getSurfaceData(surfId);
	if (current.paramB != value)
	{
		current.paramB = value;
		getPartPrimitive()->setSurfaceData(surfId, current);
		onSurfaceChanged(surfId);
		raiseSurfacePropertyChanged(Surface::getParamBStatic(surfId));
	}
}

bool PartInstance::containedByFrustum(const RBX::Frustum& frustum) const
{
	return frustum.containsAABB(getConstPartPrimitive()->getExtentsLocal(), getCoordinateFrame());
}

bool PartInstance::intersectFrustum(const RBX::Frustum& frustum) const
{
    return frustum.intersectsAABB(getConstPartPrimitive()->getExtentsLocal(), getCoordinateFrame());
}

bool PartInstance::isStandardPart() const
{
	// Inlets on bottom, all sides flat, anything on top
	return (	(getSurfaceType(NORM_Y_NEG) == INLET)
		&&	(getSurfaceType(NORM_Z_NEG) == NO_SURFACE)
		&&	(getSurfaceType(NORM_Z) == NO_SURFACE)
		&&	(getSurfaceType(NORM_X_NEG) == NO_SURFACE)
		&&	(getSurfaceType(NORM_X) == NO_SURFACE)	);
}

namespace Reflection
{
	





}

static float getComponent(const XmlElement* element, const XmlTag& name)
{
	float result = 0.0f;
	if(const XmlElement* valueElement = element->findFirstChildByTag(name)){
		bool gotComponent = valueElement->getValue(result);
		RBXASSERT(gotComponent);
		return result;
	}
	return result;
}

namespace Reflection {
































}//namespace Reflection

void PartInstance::fireOutfitChanged()
{
	OutfitChangedSignalData data;
	combinedSignal(OUTFIT_CHANGED, &data);
	if(onDemandRead())
		onDemandWrite()->outfitChangedSignal();
}

void PartInstance::reportTouch(const shared_ptr<PartInstance>& other)
{
	if (hasTouchTransmitter() && onDemandWrite()->touchTransmitter->checkTouch(other))
		onDemandWrite()->touchedSignal(other);
}
void PartInstance::reportUntouch(const shared_ptr<PartInstance>& other)
{
	if (hasTouchTransmitter() && onDemandWrite()->touchTransmitter->checkUntouch(other))
		onDemandWrite()->touchEndedSignal(other);
}

void PartInstance::setIsCurrentlyStreamRemovingPart() {
	onDemandWrite()->isCurrentlyStreamRemovingPart = true;
}

bool PartInstance::getIsCurrentlyStreamRemovingPart() const {
	return onDemandRead() && onDemandRead()->isCurrentlyStreamRemovingPart;
}

    Humanoid* PartInstance::findAncestorModelWithHumanoid()
    {
        Instance* current = getParent();
        
        while (current)
        {
            if (Humanoid* humanoid = Humanoid::modelIsCharacter(current))
                return humanoid;
            
            current = current->getParent();
        }
        
        return NULL;
    }

	void PartInstance::updateHumanoidCookie()
	{
	STUB(0x7d000211);
}

	void PartInstance::humanoidChanged()
	{
		updateHumanoidCookie();
		Super::humanoidChanged();
	}
    
    // STUB: PLAYER 0x0071aa60
// STUB: STUDIO 0x007b65d0
float PartInstance::getReceiveInterval() const
    {
        return interpolatedCFrame.getSampleInterval();
    }

	void PartInstance::createRenderingCoordinateFrame()
	{
	STUB(0x7d000210);
}

} // namespace

// Ours only (not in the 2016 file)
namespace RBX {
//- /* mac: 0x44B49A */
//- BrickColor PartInstance::getColor() const
//- {
//- STUB(0x7d0002df);
//- }

//- /* mac: 0x44B3EC: Color3 of the current BrickColor. */
//- G3D::Color3 PartInstance::getColor3() const
//- {
//- STUB(0x7d0002de);
//- }

//- /* mac: 0x44B418: closest-match BrickColor through the virtual setColor. */
//- void PartInstance::setColor3(const G3D::Color3& value)
//- {
//- STUB(0x7d0002dd);
//- }

//- /* mac: 0x44B512 */
//- float PartInstance::getTransparencyXml() const
//- {
//- STUB(0x7d0002dc);
//- }

//- /* mac: 0x44B52E */
//- float PartInstance::getReflectance() const
//- {
//- STUB(0x7d0002db);
//- }

/* mac: 0x44B520 */
	float PartInstance::getAlphaModifier() const
	{
		return static_cast<const FWPartInstance*>(fw())->alphaModifier;
	}

/* mac: 0x4427A2 */
	void PartInstance::setAlphaModifier(float value)
	{
	STUB(0x7d00020f);
}

//- /* mac: 0x44B53C */
//- bool PartInstance::getPartLocked() const
//- {
//- STUB(0x7d0002d9);
//- }

// [8] +0x20 getPersistentDataCost 0x2CBE40 (25B).
	// STUB: PLAYER 0x007234f0
	// STUB: STUDIO 0x0079f3a0
//- int PartInstance::getPersistentDataCost() const
//- {
//- STUB(0x7d0002d8);
//- }

//- /* mac: 0x44CA1C: always BLOCK_PART (subclasses override). */
	// FUNCTION: PLAYER 0x00962a50 FOLDED
	// FUNCTION: STUDIO 0x00892cf0 FOLDED
//- PartType PartInstance::getPartType() const
//- {
//- STUB(0x7d0002d7);
//- }

//- /* mac: 0x44CA30: self (subclasses with children override). 2013: IHasPrimaryPart slot. */
	// FUNCTION: PLAYER 0x00723500
	// FUNCTION: STUDIO 0x0079f430
//- PartInstance* PartInstance::getPrimaryPart()
//- {
//- STUB(0x7d0002d6);
//- return 0;
//- }

// mac: 0x686BA0 (vtable slot [39] +0x9C).  Both minimum-size accessors return
	// a POINTER to a function-local `static G3D::Vector3 minSize` filled in
	// under a __cxa_guard the first time they are called; the value is three
	// identical dwords written back to back.
	// FUNCTION: PLAYER 0x00723440
	// FUNCTION: STUDIO 0x0079f2f0
//- const G3D::Vector3* PartInstance::getMinimumUiSize() const
//- {
//- STUB(0x7d0002d5);
//- return 0;
//- }

// mac: 0x485E98 (vtable slot [40] +0xA0).
	// FUNCTION: PLAYER 0x00723480
	// FUNCTION: STUDIO 0x0079f330
//- const G3D::Vector3* PartInstance::getMinimumUiSizeCustom() const
//- {
//- STUB(0x7d0002d4);
//- return 0;
//- }

// [52] +0xD0 getRenderSize 0x280400 (31B). 2013: CameraSubject slot +0x10.
	// FUNCTION: PLAYER 0x00723560
	// FUNCTION: STUDIO 0x0079f410
//- G3D::Vector3 PartInstance::getRenderSize()
//- {
//- STUB(0x7d0002d3);
//- }

// STUB: PLAYER 0x0071b450
// STUB: STUDIO 0x007b6f10
void PartInstance::setVelocity(const G3D::Vector3& value)
{
	setLinearVelocity(value);
}


void PartInstance::breakJoints()
{
	destroyJoints();
}

void PartInstance::breakJoints_2013()
{
	destroyJoints();
}

void PartInstance::makeJoints()
{
	join();
}

void PartInstance::makeJoints_2013()
{
	join();
}

//- float PartInstance::getMassScript()
//- {
//- STUB(0x7f00009c);
//- return float();
//- }

float PartInstance::getMass_2013()
{
	return getMass();
}


void PartInstance::setSize(G3D::Vector3 value)
{
	setPartSizeUi(value);
}

RBX::BrickColor PartInstance::getBrickColor() const
{
	return getColor();
}

void PartInstance::setBrickColor(RBX::BrickColor value)
{
	setColor(value);
}

RBX::Faces PartInstance::getResizeableFaces() const
{
	STUB(0x7f0000a1);
	return RBX::Faces();
}

bool PartInstance::resize_reflected(RBX::NormalId arg1, int arg2)
{
	STUB(0x7f0000a2);
	return bool();
}

bool PartInstance::resize_reflected_2013(RBX::NormalId arg1, int arg2)
{
	STUB(0x7f0000a3);
	return bool();
}

RBX::SystemAddress PartInstance::getNetworkOwnerV3() const
{
	STUB(0x7f0000a4);
	return RBX::SystemAddress();
}
}

#include "reflection/EnumConverter.h"
namespace RBX { namespace Reflection {
//- template<>
//- /* EnumDesc<Material> 0x441DC4: pair order verbatim + legacy aliases
//- ("Corroded Metal", "Aluminum" — spaces bar addPair, hence legacy). */
	// STUB: PLAYER 0x00722680
	// STUB: STUDIO 0x007bde50
//- template<>
//- EnumDesc<Material>::EnumDesc()
//- :EnumDescriptor("Material", typeid(Material))
//- {
//- STUB(0x7d0002d2);
//- }
//- template<> EnumRegistrar<Material> EnumRegistrar<Material>::registrar(0);
//- template<> TypeRegistrar<Material> TypeRegistrar<Material>::registrar(0);
} }
