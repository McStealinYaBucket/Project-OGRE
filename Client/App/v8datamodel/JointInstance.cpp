#include "stdafx.h"
#include "V8DataModel/JointInstance.h"
#include "V8DataModel/JointsService.h"
#include "V8DataModel/PartInstance.h"
#include "V8DataModel/Workspace.h"
#include "V8World/GlueJoint.h"
#include "V8World/WeldJoint.h"
#include "V8World/SnapJoint.h"
#include "V8World/RotateJoint.h"
#include "V8World/MotorJoint.h"
#include "V8World/Motor6DJoint.h"
#include "V8World/Clump.h"
#include "V8Tree/Property.h"
//- #include "AppDraw/DrawPrimitives.h"
#include "AppDraw/DrawAdorn.h"
#include "Gui/Adorn.h"
#include "v8world/Assembly.h"
#include "V8World/Joint.h"
#include "decomp.h"
#include "V8DataModel/DynamicRotate.h"
#include "V8DataModel/Glue.h"
#include "V8DataModel/ManualGlue.h"
#include "V8DataModel/ManualSurfaceJointInstance.h"
#include "decomp.h"
#include "V8DataModel/ManualWeld.h"
#include "V8DataModel/Motor.h"
#include "decomp.h"
#include "V8DataModel/Motor6D.h"
#include "V8DataModel/Rotate.h"
#include "V8DataModel/RotateP.h"
#include "V8DataModel/RotateV.h"
#include "V8DataModel/Snap.h"
#include "V8DataModel/Weld.h"
#include "decomp.h"
namespace RBX {
const Reflection::RefPropDescriptor<JointInstance, PartInstance> JointInstance::prop_Part0("Part0", category_Data, &JointInstance::getPart0Dangerous, &JointInstance::setPart0);
const Reflection::RefPropDescriptor<JointInstance, PartInstance> JointInstance::prop_Part1("Part1", category_Data, &JointInstance::getPart1Dangerous, &JointInstance::setPart1);
static Reflection::PropDescriptor<JointInstance, G3D::CoordinateFrame> prop_C0("C0", "Data", &JointInstance::getC0, &JointInstance::setC0);
static Reflection::PropDescriptor<JointInstance, G3D::CoordinateFrame> prop_C1("C1", "Data", &JointInstance::getC1, &JointInstance::setC1);
static Reflection::PropDescriptor<DynamicRotate, float> prop_BaseAngle("BaseAngle", "Data", &DynamicRotate::getBaseAngle, &DynamicRotate::setBaseAngle);
static Reflection::PropDescriptor<Glue, G3D::Vector3> prop_F0("F0", "Data", &Glue::getF0, &Glue::setF0);
static Reflection::PropDescriptor<Glue, G3D::Vector3> prop_F1("F1", "Data", &Glue::getF1, &Glue::setF1);
static Reflection::PropDescriptor<Glue, G3D::Vector3> prop_F2("F2", "Data", &Glue::getF2, &Glue::setF2);
static Reflection::PropDescriptor<Glue, G3D::Vector3> prop_F3("F3", "Data", &Glue::getF3, &Glue::setF3);
static Reflection::PropDescriptor<ManualSurfaceJointInstance, int> prop_Surface0("Surface0", "Data", &ManualSurfaceJointInstance::getSurface0, &ManualSurfaceJointInstance::setSurface0, Reflection::PropertyDescriptor::STREAMING);
static Reflection::PropDescriptor<ManualSurfaceJointInstance, int> prop_Surface1("Surface1", "Data", &ManualSurfaceJointInstance::getSurface1, &ManualSurfaceJointInstance::setSurface1, Reflection::PropertyDescriptor::STREAMING);
static Reflection::PropDescriptor<Motor, float> prop_MaxVelocity("MaxVelocity", "Data", &Motor::getMaxVelocity, &Motor::setMaxVelocity);
static Reflection::PropDescriptor<Motor, float> prop_DesiredAngle("DesiredAngle", "Data", &Motor::getDesiredAngle, &Motor::setDesiredAngle);
static Reflection::BoundFuncDesc<Motor, void(float)> func_SetDesiredAngle(&Motor::setDesiredAngleUi, "SetDesiredAngle", "value", Security::None);
static Reflection::PropDescriptor<Motor, float> prop_CurrentAngle("CurrentAngle", "Data", &Motor::getCurrentAngle, &Motor::setCurrentAngleUi, Reflection::PropertyDescriptor::UI);
}
LOGGROUP(JointInstanceLifetime)
using namespace RBX;
using namespace Reflection;
const char *const RBX::sJointInstance = "JointInstance";
const char *const RBX::sSnap = "Snap";
const char *const RBX::sWeld = "Weld";
const char *const RBX::sManualSurfaceJointInstance = "ManualSurfaceJointInstance";
const char *const RBX::sManualWeld = "ManualWeld";
const char *const RBX::sManualGlue = "ManualGlue";
const char *const RBX::sGlue = "Glue";
const char *const RBX::sRotate = "Rotate";
const char *const RBX::sDynamicRotate = "DynamicRotate";
const char *const RBX::sRotateP = "RotateP";
const char *const RBX::sRotateV = "RotateV";
const char *const RBX::sMotor = "Motor";
const char *const RBX::sMotor6D = "Motor6D";
// STUB: PLAYER 0x007fccd0
// STUB: STUDIO 0x007a2e30
JointInstance::JointInstance(Joint* joint) 
	: joint(joint) {
	FASTLOG2(FLog::JointInstanceLifetime, "Joint Instance created: %p, joint: %p", this, joint);
	joint->setJointOwner(this);
	PartInstance* p0 = PartInstance::fromPrimitive(joint->getPrimitive(0));
	PartInstance* p1 = PartInstance::fromPrimitive(joint->getPrimitive(1));
	part[0] = shared_from<PartInstance>(p0);
	part[1] = shared_from<PartInstance>(p1);
}
JointInstance::~JointInstance() {
	FASTLOG2(FLog::JointInstanceLifetime, "Joint Instance destroyed: %p, joint: %p", this, joint);
	RBXASSERT(getParent() == NULL);
	RBXASSERT(joint->findWorld() == NULL);

	joint->setJointOwner(NULL);
	joint->setPrimitive(0, NULL);
	joint->setPrimitive(1, NULL);
	delete joint;
	joint = NULL;
}

// FUNCTION: PLAYER 0x007fbfa0
// FUNCTION: STUDIO 0x007a2210
XmlElement* JointInstance::writeXml(const boost::function<bool(Instance*)>& isInScope, RBX::CreatorRole creatorRole)
{
	PartInstance* const p0 = getPart0();
	PartInstance* const p1 = getPart1();

	bool const s0 = p0 != NULL && isInScope(p0);
	bool const s1 = p1 != NULL && isInScope(p1);

	if (s0 != s1)
	{
		// Don't write if one of the parts isn't being written.
		// If both aren't being written, then write this, because
		// we are presumably writing out just this joint explicitly
		return NULL;	
	}

	return Super::writeXml(isInScope, creatorRole);
}

bool JointInstance::isAligned() const
{
	return joint->isAligned();
}


Joint::JointType JointInstance::getJointType() const
{
	return joint->getJointType();
}
bool JointInstance::shouldRender3dAdorn() const
{
	// We'd like to be able to toggle showSpanningTree in runtime; however, on iPad this costs us ~2% of the frame,
	// since we call render3dAdorn for many joints even when we don't have to.
#if defined(RBX_PLATFORM_IOS) || defined(__ANDROID__)
	return PartInstance::showSpanningTree;
#else
	return true;
#endif
}
void JointInstance::render3dAdorn(Adorn* adorn)
{
	RBXASSERT(shouldRender3dAdorn());

    if (PartInstance::showSpanningTree && Joint::isSpanningTreeJoint(joint) &&
		(joint->inSpanningTree() || Joint::isSpringJoint(joint)))			// remove "inSpanningTree" to show all spanning joints
	{
		Primitive* p0 = getPart0() ? getPart0()->getPartPrimitive() : NULL;
		Primitive* p1 = getPart1() ? getPart1()->getPartPrimitive() : NULL;

		Vector3 pt0 = p0 ? p0->getCoordinateFrame().translation : Vector3::zero();
		Vector3 pt1 = p1 ? p1->getCoordinateFrame().translation : Vector3::zero();

        Color3 color = Joint::isSpringJoint(joint) ? ( joint->inSpanningTree() ? Color3::green() : Color3::blue() ) : Color3::cyan();

        CoordinateFrame world;
        DrawAdorn::lineSegmentRelativeToCoord(adorn, world, pt0, pt1, color, 0.08);
	}
}

PartInstance* JointInstance::getPart0Dangerous() const 
{
	return part[0].lock().get();
}

PartInstance* JointInstance::getPart1Dangerous() const 
{
	return part[1].lock().get();
}

PartInstance* JointInstance::getPart0() 
{
	return part[0].lock().get();
}
PartInstance* JointInstance::getPart1() 
{
	return part[1].lock().get();
}
// STUB: PLAYER 0x007fc2c0
// STUB: STUDIO 0x007a23b0
void JointInstance::setPart0(PartInstance* value)
{
	setPart(0, value);
}
void JointInstance::setPart1(PartInstance* value)
{
	setPart(1, value);
}
// FUNCTION: PLAYER 0x007fcb10
// FUNCTION: STUDIO 0x007a2cc0
bool JointInstance::askSetParent(const Instance* instance) const 
{
	return (	instance->getDescriptor()==JointsService::classDescriptor()
			||	instance->getDescriptor()==PartInstance::classDescriptor()	);
}
World* JointInstance::computeWorld()
{
	// Case #1 - Joint is in the JointService - parallel to world
	if (getParent() && getParent()->getDescriptor() == JointsService::classDescriptor()) {
		if (Workspace* workspace = ServiceProvider::find<Workspace>(this)) {
			return workspace->getWorld();
		}
		else {
			return NULL;
		}
	}
	// Case #2 - Joint is in Workspace
	return Workspace::getWorldIfInWorkspace(this);
}
bool JointInstance::inEngine()
{
	bool answer = joint->inPipeline();
	RBXASSERT(answer == (computeWorld() != NULL));
	return answer;
}
// STUB: PLAYER 0x007fced0
// STUB: STUDIO 0x007a3030
void JointInstance::onAncestorChanged(const AncestorChanged& event)
{
	Super::onAncestorChanged(event);
	handleWorldChanged();
}
void JointInstance::onCoParentChanged()
{
	handleWorldChanged();
}
void JointInstance::handleWorldChanged()
{
	World* oldWorld = joint->findWorld();
	World* newWorld = computeWorld();
	if (oldWorld != newWorld) {
		// Make sure both PartInstances are alive before we insert Joint into the world
		// If PartInstance died outside of the world, JointInstance won't get notification to destroy the Joint, so need to check it explicitly
		// TODO: In future, we should consider Joints automatically registering inside Primitives even outside of the World
		shared_ptr<PartInstance> lock1(part[0].lock());
		shared_ptr<PartInstance> lock2(part[1].lock());
		if(lock1.get() == NULL)
		{
			FASTLOG1(FLog::JointInstanceLifetime, "JointInstance %p has empty primitive0 on world add", this);
			joint->setPrimitive(0, NULL);
		}
		if(lock2.get() == NULL)
		{
			FASTLOG1(FLog::JointInstanceLifetime, "JointInstance %p has empty primitive1 on world add", this);
			joint->setPrimitive(1, NULL);
		}
		if (oldWorld) {
			oldWorld->removeJoint(joint);		// is this dangerous?...
			RBXASSERT_SLOW(!joint->findWorld());
		}
		if (newWorld) {
			newWorld->insertJoint(joint);
			RBXASSERT_SLOW(joint->findWorld());
		}
	}
}
// FUNCTION: PLAYER 0x007fa9a0
// FUNCTION: STUDIO 0x007a06b0
void JointInstance::setName(const std::string& value)
{
	FASTLOG1(FLog::JointInstanceLifetime, "JointInstance %p named", this);
	FASTLOGS(FLog::JointInstanceLifetime, "Name: %s", value);
	Super::setName(value);
}
// FUNCTION: PLAYER 0x007fc190
// STUB: STUDIO 0x007a2280
void JointInstance::setPart(int i, PartInstance* value)
{
	shared_ptr<PartInstance> lock(part[i].lock());
	if (lock.get() != value)
	{
		FASTLOG3(FLog::JointInstanceLifetime, "Joint instance %p, setting part %u to %p", this, i, value);
		part[i] = shared_from<PartInstance>(value);
		joint->setPrimitive(i, value ? value->getPartPrimitive() : NULL);
	}
}
const CoordinateFrame& JointInstance::getC0() const
{
	return joint->getJointCoord(0);
}
// FUNCTION: PLAYER 0x007faa00
// FUNCTION: STUDIO 0x007a0710
void JointInstance::setC0(const CoordinateFrame& value)
{
	joint->setJointCoord(0, value);
	raiseChanged(prop_C0);
}
const CoordinateFrame& JointInstance::getC1() const
{
	return joint->getJointCoord(1);
}
// FUNCTION: PLAYER 0x007faa40
// FUNCTION: STUDIO 0x007a0750
void JointInstance::setC1(const CoordinateFrame& value)
{
	joint->setJointCoord(1, value);
	raiseChanged(prop_C1);
}
#ifdef RBX_FLYWEIGHT_INSTANCES
static const boost::flyweight<std::string> snapName("Snap");
#else
static const char* snapName("Snap");
#endif
// STUB: PLAYER 0x007fdc60
// STUB: STUDIO 0x007a3dc0
Snap::Snap(Joint* joint)
	:DescribedCreatable<Snap, JointInstance, sSnap>(joint)
{
	this->setName(snapName);
	RBXASSERT(joint->getJointType() == Joint::SNAP_JOINT);
	//RBXASSERT(joint->getJointCoord(0) == CoordinateFrame());		
	RBXASSERT(Math::isAxisAligned(joint->getJointCoord(0).rotation));		
}

// FUNCTION: PLAYER 0x007fddf0
Snap::Snap()
	:DescribedCreatable<Snap, JointInstance, sSnap>(new SnapJoint())
{
	this->setName(snapName);
}
#ifdef RBX_FLYWEIGHT_INSTANCES
static const boost::flyweight<std::string> weldName("Weld");
#else
static const char* weldName("Weld");
#endif
// STUB: PLAYER 0x007fdf00
// STUB: STUDIO 0x007a4050
Weld::Weld(Joint* joint)
	:DescribedCreatable<Weld, JointInstance, sWeld>(joint)
{
	this->setName(weldName);
	RBXASSERT(joint->getJointType() == Joint::WELD_JOINT);
//	RBXASSERT(joint->getJointCoord(0) == CoordinateFrame());		
	RBXASSERT(Math::isAxisAligned(joint->getJointCoord(0).rotation));
}

// FUNCTION: PLAYER 0x007fe090
Weld::Weld()
	:DescribedCreatable<Weld, JointInstance, sWeld>(new WeldJoint())
{
	this->setName(weldName);
}


const WeldJoint* Weld::weldJointConst() const
{
	return rbx_static_cast<const WeldJoint*>(joint);
}

void Weld::render3dAdorn(Adorn* adorn)
{
	Super::render3dAdorn(adorn);
}

ManualSurfaceJointInstance::ManualSurfaceJointInstance(Joint* joint)
	:DescribedCreatable<ManualSurfaceJointInstance, JointInstance, sManualSurfaceJointInstance>(joint)
{
}

void ManualSurfaceJointInstance::render3dAdorn(Adorn* adorn)
{
	Super::render3dAdorn(adorn);

}

// FUNCTION: PLAYER 0x007faa70
// FUNCTION: STUDIO 0x007a0780
void ManualSurfaceJointInstance::setSurface0(int surfId)
{
	Joint::JointType jt = joint ? joint->getJointType() : Joint::NO_JOINT;
	
	if(jt == Joint::MANUAL_WELD_JOINT)
	{
		ManualWeldJoint* mWJ = static_cast<ManualWeldJoint*>(joint);
		
		if(surfId != mWJ->getSurface0())
		{
			mWJ->setSurface0((size_t)surfId);
			raiseChanged(prop_Surface0);
		}
	}
	else if(jt == Joint::MANUAL_GLUE_JOINT)
	{
		ManualGlueJoint* mGJ = static_cast<ManualGlueJoint*>(joint);
		
		if(surfId != mGJ->getSurface0())
		{
			mGJ->setSurface0((size_t)surfId);
			raiseChanged(prop_Surface0);
		}
	}
}

// FUNCTION: PLAYER 0x007faaf0
// FUNCTION: STUDIO 0x007a0800
void ManualSurfaceJointInstance::setSurface1(int surfId)
{
	Joint::JointType jt = joint ? joint->getJointType() : Joint::NO_JOINT;
	
	if(jt == Joint::MANUAL_WELD_JOINT)
	{
		ManualWeldJoint* mWJ = static_cast<ManualWeldJoint*>(joint);

		if(surfId != mWJ->getSurface1())
		{
			mWJ->setSurface1((size_t)surfId);
			raiseChanged(prop_Surface1);
		}
	}
	else if(jt == Joint::MANUAL_GLUE_JOINT)
	{
		ManualGlueJoint* mGJ = static_cast<ManualGlueJoint*>(joint);
		
		if(surfId != mGJ->getSurface1())
		{
			mGJ->setSurface1((size_t)surfId);
			raiseChanged(prop_Surface1);
		}
	}
}

// FUNCTION: PLAYER 0x007fab70
// FUNCTION: STUDIO 0x007a0880
int ManualSurfaceJointInstance::getSurface0(void) const
{
	Joint::JointType jt = joint ? joint->getJointType() : Joint::NO_JOINT;
	
	int surfId = -1;
	if(jt == Joint::MANUAL_WELD_JOINT)
	{
		ManualWeldJoint* mWJ = static_cast<ManualWeldJoint*>(joint);
		surfId = (int)mWJ->getSurface0();
	}
	else if(jt == Joint::MANUAL_GLUE_JOINT)
	{
		ManualGlueJoint* mGJ = static_cast<ManualGlueJoint*>(joint);
		surfId = (int)mGJ->getSurface0();
	}

	return surfId;
}

// FUNCTION: PLAYER 0x007fabc0
// FUNCTION: STUDIO 0x007a08d0
int ManualSurfaceJointInstance::getSurface1(void) const
{
	Joint::JointType jt = joint ? joint->getJointType() : Joint::NO_JOINT;
	
	int surfId = -1;
	if(jt == Joint::MANUAL_WELD_JOINT)
	{
		ManualWeldJoint* mWJ = static_cast<ManualWeldJoint*>(joint);
		surfId = (int)mWJ->getSurface1();
	}
	else if(jt == Joint::MANUAL_GLUE_JOINT)
	{
		ManualGlueJoint* mGJ = static_cast<ManualGlueJoint*>(joint);
		surfId = (int)mGJ->getSurface1();
	}

	return surfId;
}

ManualWeld::ManualWeld(Joint* joint)
	:DescribedCreatable<ManualWeld, ManualSurfaceJointInstance, sManualWeld>(joint)
{
	this->setName("ManualWeld");
	RBXASSERT(joint->getJointType() == Joint::MANUAL_WELD_JOINT);
//	RBXASSERT(joint->getJointCoord(0) == CoordinateFrame());		
	RBXASSERT(Math::isAxisAligned(joint->getJointCoord(0).rotation));
}

// FUNCTION: PLAYER 0x007feb30
ManualWeld::ManualWeld()
	:DescribedCreatable<ManualWeld, ManualSurfaceJointInstance, sManualWeld>(new ManualWeldJoint())
{
	this->setName("ManualWeld");
}

const ManualWeldJoint* ManualWeld::manualWeldJointConst() const
{
	return rbx_static_cast<const ManualWeldJoint*>(joint);
}

void ManualWeld::render3dAdorn(Adorn* adorn)
{
	Super::render3dAdorn(adorn);

	const Primitive* p0 = getPart0() ? getPart0()->getConstPartPrimitive() : NULL;
	const Primitive* p1 = getPart1() ? getPart1()->getConstPartPrimitive() : NULL;

	if (p0 && p1)
	{
		Workspace* workspace = ServiceProvider::find<Workspace>(this);
		if(!workspace)
			return;
		ServiceClient< Selection > selection(workspace);
		// Only render the weld joints if one of its parents is selected
		if( selection && (selection->isSelected(getPart0()) || selection->isSelected(getPart1()) || selection->isSelected(this)) )
		{
			const ManualWeldJoint* manWeldJoint = manualWeldJointConst();
			size_t s0 = manWeldJoint->getSurface0();
			size_t s1 = manWeldJoint->getSurface1();

			if(s0 != (size_t)-1 && s1 != (size_t)-1)
			{
				std::vector<Vector3> polygon1;
				for( int i = 0; i < p1->getConstGeometry()->getNumVertsInSurface(s1); i++ )
				{
					Vector3 p1VertInWorld = p1->getCoordinateFrame().pointToWorldSpace(p1->getConstGeometry()->getSurfaceVertInBody(s1, i));
					polygon1.push_back(p0->getCoordinateFrame().pointToObjectSpace(p1VertInWorld));
				}
				
				std::vector<Vector3> intersectPolyInP0 = p0->getConstGeometry()->polygonIntersectionWithFace(polygon1, s0);

				DrawAdorn::polygonRelativeToCoord(adorn, p0->getCoordinateFrame(), intersectPolyInP0, Color3::white(), 0.1);
			}
		}
	}
}

ManualGlue::ManualGlue(Joint* joint)
	:DescribedCreatable<ManualGlue, ManualSurfaceJointInstance, sManualGlue>(joint)
{
	this->setName("ManualGlue");
	RBXASSERT(joint->getJointType() == Joint::MANUAL_GLUE_JOINT);
}

ManualGlue::ManualGlue()
	:DescribedCreatable<ManualGlue, ManualSurfaceJointInstance, sManualGlue>(new ManualGlueJoint())
{
	this->setName("ManualGlue");
}


const ManualGlueJoint* ManualGlue::manualGlueJointConst() const
{
	return rbx_static_cast<const ManualGlueJoint*>(joint);
}

void ManualGlue::render3dAdorn(Adorn* adorn)
{
	Super::render3dAdorn(adorn);
	const Primitive* p0 = getPart0() ? getPart0()->getConstPartPrimitive() : NULL;
	const Primitive* p1 = getPart1() ? getPart1()->getConstPartPrimitive() : NULL;
	if (p0 && p1)
	{
		Workspace* workspace = ServiceProvider::find<Workspace>(this);
		if(!workspace)
			return;
		ServiceClient< Selection > selection(workspace);
		// Only render the Glue joints if one of its parents is selected
		if(selection && (selection->isSelected(getPart0()) || selection->isSelected(getPart1()) || selection->isSelected(this)))
		{
			const ManualGlueJoint* manGlueJoint = manualGlueJointConst();
			size_t s0 = manGlueJoint->getSurface0();
			size_t s1 = manGlueJoint->getSurface1();
			if(s0 != (size_t)-1 && s1 != (size_t)-1)
			{
				std::vector<Vector3> polygon1;
				for( int i = 0; i < p1->getConstGeometry()->getNumVertsInSurface(s1); i++ )
				{
					Vector3 p1VertInWorld = p1->getCoordinateFrame().pointToWorldSpace(p1->getConstGeometry()->getSurfaceVertInBody(s1, i));
					polygon1.push_back(p0->getCoordinateFrame().pointToObjectSpace(p1VertInWorld));
				}
				std::vector<Vector3> intersectPolyInP0 = p0->getConstGeometry()->polygonIntersectionWithFace(polygon1, s0);
				DrawAdorn::polygonRelativeToCoord(adorn, p0->getCoordinateFrame(), intersectPolyInP0, Color3::brown(), 0.1);
			}
		}
	}
}
////////////////////////////////////////////////////////////////////////////////////////
// STUB: PLAYER 0x007fe1d0
// STUB: STUDIO 0x007a4320
Glue::Glue(Joint* joint)
	:DescribedCreatable<Glue, JointInstance, sGlue>(joint)
{
	RBXASSERT(joint->getJointType() == Joint::GLUE_JOINT);
}

// FUNCTION: PLAYER 0x007fe2f0
Glue::Glue()
	:DescribedCreatable<Glue, JointInstance, sGlue>(new GlueJoint())
{}


GlueJoint* Glue::glueJoint()
{
	return rbx_static_cast<GlueJoint*>(joint);
}

const GlueJoint* Glue::glueJointConst() const
{
	return rbx_static_cast<const GlueJoint*>(joint);
}


#define CREATE_GLUE_FACE(n) \
const Vector3& Glue::getF##n() const \
{return glueJointConst()->getFacePoint(n);}\
\
void Glue::setF##n(const Vector3& value)\
{glueJoint()->setFacePoint(n, value);	raiseChanged(prop_F##n);}

CREATE_GLUE_FACE(0);
CREATE_GLUE_FACE(1);
CREATE_GLUE_FACE(2);
CREATE_GLUE_FACE(3);

////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////
// STUB: PLAYER 0x007fe380
// STUB: STUDIO 0x007a44c0
Rotate::Rotate(Joint* joint)
	:DescribedCreatable<Rotate, JointInstance, sRotate>(joint)
{
	RBXASSERT(joint->getJointType() == Joint::ROTATE_JOINT);
}


Rotate::Rotate()
:DescribedCreatable<Rotate, JointInstance, sRotate>(new RotateJoint())
{}

// STUB: PLAYER 0x007faee0
// STUB: STUDIO 0x007a0cf0
////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////


float DynamicRotate::getBaseAngle() const
{
	STUB(0x7d000031);
	return float();
}

// STUB: PLAYER 0x007faef0
// STUB: STUDIO 0x007a0d00
void DynamicRotate::setBaseAngle(float value)
{
	rbx_static_cast<RotatePJoint*>(joint)->angle = value;
}


DynamicRotate::DynamicRotate()
:DescribedNonCreatable<DynamicRotate, JointInstance, sDynamicRotate>()
{
	STUB(0x7d00002f);
}


DynamicRotate::DynamicRotate(Joint* joint)
	:DescribedNonCreatable<DynamicRotate, JointInstance, sDynamicRotate>(joint)
{
	STUB(0x7d00002e);
}

/////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////

// STUB: PLAYER 0x007fed70
// STUB: STUDIO 0x007a4e20
RotateP::RotateP(Joint* joint)
	:DescribedCreatable<RotateP, DynamicRotate, sRotateP>(joint)
{
	STUB(0x7d00002d);
}

// STUB: PLAYER 0x007fee80
RotateP::RotateP()
:DescribedCreatable<RotateP, DynamicRotate, sRotateP>(new RotatePJoint())
{
	STUB(0x7d00002c);
}



// STUB: PLAYER 0x007fef30
// STUB: STUDIO 0x007a4ff0
RotateV::RotateV(Joint* joint)
	:DescribedCreatable<RotateV, DynamicRotate, sRotateV>(joint)
{
	STUB(0x7d00002b);
}

// STUB: PLAYER 0x007ff050
RotateV::RotateV()
:DescribedCreatable<RotateV, DynamicRotate, sRotateV>(new RotateVJoint())
{
	STUB(0x7d00002a);
}


/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////

Motor::Motor(Joint* joint)
	:DescribedCreatable<Motor, JointInstance, sMotor>(joint)
{
	STUB(0x7d000029);
}

// STUB: PLAYER 0x007fe570
Motor::Motor()
	:DescribedCreatable<Motor, JointInstance, sMotor>(new MotorJoint())
{
	STUB(0x7d000028);
}

// spectial protected constructor for Motor6D
Motor::Motor(Joint* joint, int)
 	:DescribedCreatable<Motor, JointInstance, sMotor>(joint)
{
	STUB(0x7d000027);
}


MotorJoint* Motor::getMotorJoint()
{
	return rbx_static_cast<MotorJoint*>(joint);
}

const MotorJoint* Motor::getMotorJoint() const
{
	return rbx_static_cast<const MotorJoint*>(joint);
}

float Motor::getMaxVelocity() const
{
	STUB(0x7d000026);
	return float();
}

// STUB: PLAYER 0x007faf10
// STUB: STUDIO 0x007a0d20
void Motor::setMaxVelocity(float value)
{
	if (getMotorJoint()->maxVelocity != value)
	{
		getMotorJoint()->maxVelocity = value;
		raisePropertyChanged(prop_MaxVelocity);
	}
}


float Motor::getDesiredAngle() const
{
	STUB(0x7d000024);
	return float();
}


// STUB: PLAYER 0x007faf50
// STUB: STUDIO 0x007a0d70
void Motor::setDesiredAngle(float value)
{
	if (value != getMotorJoint()->desiredAngle && !Math::fuzzyEq(value, getMotorJoint()->desiredAngle, Math::degreesToRadians(2.0f)))	// debounce to within 2 degrees
	{
		getMotorJoint()->desiredAngle = value;
		raisePropertyChanged(prop_DesiredAngle);
		raisePropertyChanged(prop_CurrentAngle);
	}
}

// STUB: PLAYER 0x007fafc0
// STUB: STUDIO 0x007a0de0
void Motor::setDesiredAngleUi(float value)
{
	if (value != getMotorJoint()->desiredAngle && !Math::fuzzyEq(value, getMotorJoint()->desiredAngle, Math::degreesToRadians(2.0f)))	// debounce to within 2 degrees
	{
		getMotorJoint()->desiredAngle = value;
		raisePropertyChanged(prop_CurrentAngle);
	}
}

float Motor::getCurrentAngle() const
{
	STUB(0x7d000021);
	return float();
}

// STUB: PLAYER 0x007fb030
// STUB: STUDIO 0x007a0e40
void Motor::setCurrentAngleUi(float value)		// note - setting this is a "command" - the property is not replicated or streamed.
{
	if (value != getMotorJoint()->getCurrentAngle())
	{
		getMotorJoint()->setCurrentAngle(value);
		raisePropertyChanged(prop_CurrentAngle);
	}
}

//- /*implement*/ const std::string& Motor::getParentName()
//- {
//- STUB(0x7d0000b5);
//- static std::string value; return value;
//- }
//- /*implement*/ const std::string& Motor::getPartName()
//- {
//- STUB(0x7d0000b4);
//- static std::string value; return value;
//- }
//- /*implement*/ void Motor::applyPose(const CachedPose& pose)
//- {
//- STUB(0x7d0000b3);
//- }

//- /*implement*/ void Motor::setIsAnimatedJoint(bool val)
//- {
//- STUB(0x7d0000b2);
//- }

/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////

Motor6D::Motor6D(Joint* joint)
	:DescribedCreatable<Motor6D, Motor, sMotor6D>(joint, 1)
{
	STUB(0x7d00001f);
}

Motor6D::Motor6D()
	:DescribedCreatable<Motor6D, Motor, sMotor6D>(new Motor6DJoint(), 1)
{
	STUB(0x7d00001e);
}

Motor6DJoint* Motor6D::getMotorJoint()
{
	return rbx_static_cast<Motor6DJoint*>(joint);
}

const Motor6DJoint* Motor6D::getMotorJoint() const
{
	return rbx_static_cast<const Motor6DJoint*>(joint);
}

// STUB: PLAYER 0x007fb0a0
// STUB: STUDIO 0x007a0eb0
float Motor6D::getMaxVelocity() const
{
	return getMotorJoint()->maxZAngleVelocity;
}

// STUB: PLAYER 0x007fb0b0
// STUB: STUDIO 0x007a0ec0
void Motor6D::setMaxVelocity(float value)
{
	if (getMotorJoint()->maxZAngleVelocity != value)
	{
		getMotorJoint()->maxZAngleVelocity = value;
		raisePropertyChanged(prop_MaxVelocity);
	}
}


// STUB: PLAYER 0x007fb0f0
// STUB: STUDIO 0x007a0f00
float Motor6D::getDesiredAngle() const
{
	return getMotorJoint()->desiredZAngle;
}


// STUB: PLAYER 0x007fb100
// STUB: STUDIO 0x007a0f10
void Motor6D::setDesiredAngle(float value)
{
	if (!Math::fuzzyEq(value, getMotorJoint()->desiredZAngle, Math::degreesToRadians(2.0f)))	// debounce to within 2 degrees
	{
		getMotorJoint()->desiredZAngle = value;
		raiseChanged(prop_DesiredAngle);
		raiseChanged(prop_CurrentAngle);			// trigger updates on the current angle - only local
	}
}

// STUB: PLAYER 0x007fb170
// STUB: STUDIO 0x007a0f80
void Motor6D::setDesiredAngleUi(float value)
{
	if (!Math::fuzzyEq(value, getMotorJoint()->desiredZAngle, Math::degreesToRadians(2.0f)))	// debounce to within 2 degrees
	{
		getMotorJoint()->desiredZAngle = value;
		raiseChanged(prop_CurrentAngle);			// trigger updates on the current angle - only local
	}
}

// STUB: PLAYER 0x007fb1d0
// STUB: STUDIO 0x007a0fe0
float Motor6D::getCurrentAngle() const
{
	return getMotorJoint()->getCurrentZAngle();
}

// STUB: PLAYER 0x007fb1e0
// STUB: STUDIO 0x007a0ff0
void Motor6D::setCurrentAngleUi(float value)		// note - setting this is a "command" - the property is not replicated or streamed.
{
	if (value != getMotorJoint()->getCurrentZAngle())
	{
		getMotorJoint()->setCurrentZAngle(value);
		raiseChanged(prop_CurrentAngle);
	}
}

/*implement*/ void Motor6D::applyPose(const CachedPose& pose)
{
	getMotorJoint()->applyPose(pose.translation, pose.rotaxisangle, pose.weight, pose.maskWeight);
}

// Ours only (not in the 2016 file)
namespace RBX {
// STUB: PLAYER 0x007fad60
// STUB: STUDIO 0x007a0b70
//- G3D::Vector3 Glue::getF0() const
//- {
//- STUB(0x7a0b70);
//- return G3D::Vector3();
//- }

// STUB: PLAYER 0x007fad80
// STUB: STUDIO 0x007a0b90
//- void Glue::setF0(G3D::Vector3 value)
//- {
//- STUB(0x7a0b90);
//- }

// STUB: PLAYER 0x007fadc0
// STUB: STUDIO 0x007a0bd0
//- G3D::Vector3 Glue::getF1() const
//- {
//- STUB(0x7a0bd0);
//- return G3D::Vector3();
//- }

// STUB: PLAYER 0x007fade0
// STUB: STUDIO 0x007a0bf0
//- void Glue::setF1(G3D::Vector3 value)
//- {
//- STUB(0x7a0bf0);
//- }

// STUB: PLAYER 0x007fae20
// STUB: STUDIO 0x007a0c30
//- G3D::Vector3 Glue::getF2() const
//- {
//- STUB(0x7a0c30);
//- return G3D::Vector3();
//- }

// STUB: PLAYER 0x007fae40
// STUB: STUDIO 0x007a0c50
//- void Glue::setF2(G3D::Vector3 value)
//- {
//- STUB(0x7a0c50);
//- }

// STUB: PLAYER 0x007fae80
// STUB: STUDIO 0x007a0c90
//- G3D::Vector3 Glue::getF3() const
//- {
//- STUB(0x7a0c90);
//- return G3D::Vector3();
//- }

// STUB: PLAYER 0x007faea0
// STUB: STUDIO 0x007a0cb0
//- void Glue::setF3(G3D::Vector3 value)
//- {
//- STUB(0x7a0cb0);
//- }

// STUB: PLAYER 0x007fe1a0
ManualSurfaceJointInstance::ManualSurfaceJointInstance()
	:DescribedCreatable<ManualSurfaceJointInstance, JointInstance, sManualSurfaceJointInstance>(new ManualWeldJoint())
{
}
}
