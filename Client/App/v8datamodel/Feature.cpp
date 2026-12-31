/* Feature.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2007 ROBLOX Corporation, All Rights Reserved */
#include "stdafx.h"

#include "V8DataModel/Feature.h"
#include "V8DataModel/PartInstance.h"
#include "V8DataModel/JointInstance.h"
#include "V8DataModel/Workspace.h"
#include "V8World/MotorJoint.h"
#include "V8World/World.h"
#include "V8World/Primitive.h"
#include "Reflection/EnumConverter.h"

#include "AppDraw/Draw.h"
#include "AppDraw/DrawAdorn.h"
#include "Gui/Adorn.h"
#include "decomp.h"
#include "V8DataModel/Hole.h"
#include "V8DataModel/MotorFeature.h"
#include "V8DataModel/VelocityMotor.h"
#include "decomp.h"
#include "V8DataModel/Hole.h"
#include "decomp.h"


// Reflection descriptors, from the 2013 initializers
namespace RBX {
static Reflection::EnumPropDescriptor<Feature, RBX::NormalId> prop_FaceId("FaceId", "Data", &Feature::getFaceId, &Feature::setFaceId);
static Reflection::EnumPropDescriptor<Feature, RBX::Feature::TopBottom> prop_TopBottom("TopBottom", "Data", &Feature::getTopBottom, &Feature::setTopBottom);
static Reflection::EnumPropDescriptor<Feature, RBX::Feature::LeftRight> prop_LeftRight("LeftRight", "Data", &Feature::getLeftRight, &Feature::setLeftRight);
static Reflection::EnumPropDescriptor<Feature, RBX::Feature::InOut> prop_InOut("InOut", "Data", &Feature::getInOut, &Feature::setInOut);
static Reflection::RefPropDescriptor<VelocityMotor, RBX::Hole> prop_Hole("Hole", "Data", &VelocityMotor::getHole, &VelocityMotor::setHole);
static Reflection::PropDescriptor<VelocityMotor, float> prop_MaxVelocity("MaxVelocity", "Data", &VelocityMotor::getMaxVelocity, &VelocityMotor::setMaxVelocity);
static Reflection::PropDescriptor<VelocityMotor, float> prop_DesiredAngle("DesiredAngle", "Data", &VelocityMotor::getDesiredAngle, &VelocityMotor::setDesiredAngle);
static Reflection::PropDescriptor<VelocityMotor, float> prop_CurrentAngle("CurrentAngle", "Data", &VelocityMotor::getCurrentAngle, &VelocityMotor::setCurrentAngle);
}


namespace RBX {

using namespace Reflection;

const char *const sFeature = "Feature";
const char *const sHole = "Hole";
const char *const sMotorFeature = "MotorFeature";
const char *const sVelocityMotor = "VelocityMotor";



namespace Reflection {
// FUNCTION: PLAYER 0x0091d370
// FUNCTION: STUDIO 0x00943ac0
template<>
EnumDesc<Feature::TopBottom>::EnumDesc()
	: EnumDescriptor("TopBottom", typeid(Feature::TopBottom))
{
	addPair(Feature::TOP, "Top");
	addPair(Feature::CENTER_TB, "Center");
	addPair(Feature::BOTTOM, "Bottom");
}

// FUNCTION: PLAYER 0x0091d490
// FUNCTION: STUDIO 0x00943be0
template<>
EnumDesc<Feature::LeftRight>::EnumDesc()
	: EnumDescriptor("LeftRight", typeid(Feature::LeftRight))
{
	addPair(Feature::LEFT, "Left");
	addPair(Feature::CENTER_LR, "Center");
	addPair(Feature::RIGHT, "Right");
}

// FUNCTION: PLAYER 0x0091d5b0
// FUNCTION: STUDIO 0x00943d00
template<>
EnumDesc<Feature::InOut>::EnumDesc()
	: EnumDescriptor("InOut", typeid(Feature::InOut))
{
	addPair(Feature::EDGE, "Edge");
	addPair(Feature::INSET, "Inset");
	addPair(Feature::CENTER_IO, "Center");
}
}//namespace Reflection



// STUB: PLAYER 0x0091e960
// STUB: STUDIO 0x00945070
Feature::Feature()
: faceId(NORM_X)
, topBottom(CENTER_TB)
, leftRight(CENTER_LR)
, inOut(CENTER_IO)
{
	setName("Feature");
}

Feature::~Feature()
{
}

bool Feature::getRenderCoord(CoordinateFrame& c) const
{
	if (const PartInstance* part = queryTypedParent<PartInstance>())
	{
		CoordinateFrame local = computeLocalCoordinateFrame();
		c = part->getCoordinateFrame() * local;
		return true;
	}
	else
	{
		return false;
	}
}

void Feature::render3dSelect(Adorn* adorn, SelectState selectState)
{
	CoordinateFrame worldCoord;
	if (getRenderCoord(worldCoord))
	{
		DrawAdorn::cylinder(adorn, worldCoord, 2, 0.3f, 0.6f, Draw::selectColor() );
	}
}


CoordinateFrame Feature::computeLocalCoordinateFrame() const
{
	const PartInstance* part = Instance::fastDynamicCast<PartInstance>(getParent());

	if (!part)
	{
		return CoordinateFrame();
	}
	else
	{
		Extents extents = part->getConstPartPrimitive()->getExtentsLocal();

		Vector3 corner = extents.max();

		Vector3 uv = Math::vector3Abs(objectToUvw(corner, faceId));
		uv.z = 0.0f;
		switch (leftRight)	// U
		{
		case LEFT:			uv.x = -uv.x;		break;
		case CENTER_LR:		uv.x = 0.0f;		break;
		case RIGHT:								break;
		}
		switch (topBottom)	// V
		{
		case TOP:							break;
		case CENTER_TB:		uv.y = 0.0f;	break;
		case BOTTOM:		uv.y = -uv.y;	break;
		}
		switch (inOut)
		{
		case EDGE:				
			break;
		case INSET:
			for (int i = 0; i < 2; ++i)
			{
				uv[i] = Math::sign(uv[i]) * std::max(0.0f, static_cast<float>(fabs(uv[i]) - 1.0f));
			}
			break;
		case CENTER_IO:	
			uv.x = 0.0f;
			uv.y = 0.0f;
			break;
		}
		Vector3 uvInObject = uvwToObject(uv, faceId);
		Vector3 ptInObject = extents.faceCenter(faceId) + uvInObject;
		NormalId rotateId = (getCoordOrientation() == Z_OUT)
								? faceId
								: intToNormalId((faceId + 3) % 6);
		return CoordinateFrame(	normalIdToMatrix3(rotateId), ptInObject);
	}
}
// FUNCTION: PLAYER 0x0091c6b0
// FUNCTION: STUDIO 0x00942b00
void Feature::setFaceId(FaceId value)
{
	if (faceId != value)
	{
		faceId = value;
		raiseChanged(prop_FaceId);
	}
}
// FUNCTION: PLAYER 0x0091c6d0
// FUNCTION: STUDIO 0x00942b20
void Feature::setTopBottom(TopBottom value)
{
	if (topBottom != value)
	{
		topBottom = value;
		raiseChanged(prop_TopBottom);
	}
}
// FUNCTION: PLAYER 0x0091c6f0
// STUB: STUDIO 0x00942b40
void Feature::setLeftRight(LeftRight value)
{
	if (leftRight != value)
	{
		leftRight = value;
		raiseChanged(prop_LeftRight);
	}
}
// FUNCTION: PLAYER 0x0091c720
// FUNCTION: STUDIO 0x00942b70
void Feature::setInOut(InOut value)
{
	if (inOut != value)
	{
		inOut = value;
		raiseChanged(prop_InOut);
	}
}
// FUNCTION: PLAYER 0x0091edf0
// FUNCTION: STUDIO 0x00945500
////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////
Hole::Hole()
{
	setName("Hole");
}
void Hole::render3dAdorn(Adorn* adorn)
{
	CoordinateFrame worldCoord;
	if (getRenderCoord(worldCoord))
	{
		DrawAdorn::cylinder(adorn, worldCoord, 2, 0.2f, 0.3f, Color3::black());
	}
}
// FUNCTION: PLAYER 0x0091eed0
// FUNCTION: STUDIO 0x009455f0
////////////////////////////////////////////////////////////
MotorFeature::MotorFeature()
{
	setName("MotorFeature");
}
void MotorFeature::render3dAdorn(Adorn* adorn)
{
	CoordinateFrame worldCoord;
	if (getRenderCoord(worldCoord))
	{
		DrawAdorn::cylinder(adorn, worldCoord, 2, 1.0f, 0.3f, Color3::yellow());
	}
}
bool MotorFeature::canJoin(Instance* i0, Instance* i1)
{
	return (	(Instance::fastDynamicCast<Hole>(i0) && Instance::fastDynamicCast<MotorFeature>(i1))
			||	(Instance::fastDynamicCast<Hole>(i1) && Instance::fastDynamicCast<MotorFeature>(i0))
			);
}
// FUNCTION: PLAYER 0x0091ec30
// FUNCTION: STUDIO 0x00945340
void MotorFeature::join(Instance* i0, Instance* i1)
{
	if (canJoin(i0, i1))
	{
		Instance* holeInstance = i0->fastDynamicCast<Hole>() ? i0 : i1;
		Instance* axleInstance = (holeInstance == i0) ? i1 : i0;
		Hole* hole = rbx_static_cast<Hole*>(holeInstance);
		MotorFeature* axle = rbx_static_cast<MotorFeature*>(axleInstance);
		shared_ptr<VelocityMotor> vm = Creatable<Instance>::create<VelocityMotor>();	
		vm->setHole(hole);
		vm->setParent(axle);
	}
}
// FUNCTION: PLAYER 0x0091e000
// FUNCTION: STUDIO 0x00944710
////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
VelocityMotor::VelocityMotor()
	: DescribedCreatable<VelocityMotor, JointInstance, sVelocityMotor>(new MotorJoint())
{
	setName("VelocityMotor");
}
VelocityMotor::~VelocityMotor()
{
}
MotorJoint*	VelocityMotor::motorJoint()
{
	return rbx_static_cast<MotorJoint*>(joint);
}
const MotorJoint* VelocityMotor::motorJoint() const
{
	return rbx_static_cast<MotorJoint*>(joint);
}
void VelocityMotor::setPart(int i, Feature* feature)
{
	PartInstance* part = feature ? Instance::fastDynamicCast<PartInstance>(feature->getParent()) : NULL;
	Primitive* primitive = part ? part->getPartPrimitive() : NULL;
	CoordinateFrame c = feature ? feature->computeLocalCoordinateFrame() : CoordinateFrame();
	if (motorJoint()->getPrimitive(i) != primitive)
	{
		motorJoint()->setPrimitive(i, primitive);
		if (primitive)
		{
			motorJoint()->setJointCoord(i, c);
		}
	}
}
// This has nothing to do with whether parts are in world
// FUNCTION: PLAYER 0x0091e1b0
// FUNCTION: STUDIO 0x009448c0
void VelocityMotor::onAncestorChanged(const AncestorChanged& event)
{
	Super::onAncestorChanged(event);
	setPart(0, Instance::fastDynamicCast<Feature>(getParent()));
	World* oldWorld = motorJoint()->findWorld();
	World* newWorld = Workspace::getWorldIfInWorkspace(this);
	if (oldWorld != newWorld) {
		if (oldWorld) {
			oldWorld->removeJoint(motorJoint());		// is this dangerous?...
			setPart(0, NULL);
			setPart(1, NULL);
			RBXASSERT(!motorJoint()->findWorld());
		}
		if (newWorld) {
			newWorld->insertJoint(motorJoint());
			RBXASSERT(motorJoint()->findWorld());
		}
	}
}
// FUNCTION: PLAYER 0x0091e390
// FUNCTION: STUDIO 0x00944aa0
void VelocityMotor::onEvent_HoleAncestorChanged()
{
	RBXASSERT(hole.get());

	setPart(1, hole.get());		// part is set/unset to hole's parent if its a part
}

Hole* VelocityMotor::getHole() const
{
	return hole.get();
}

// FUNCTION: PLAYER 0x0091e3f0
// FUNCTION: STUDIO 0x00944b00
void VelocityMotor::setHole(Hole* value)
{
	if (value != hole.get())
	{
		hole = shared_from<Hole>(value);
		raiseChanged(prop_Hole);

		setPart(1, hole.get());

		if (hole)
		{
			holeAncestorChanged = hole->ancestryChangedSignal.connect(boost::bind(&VelocityMotor::onEvent_HoleAncestorChanged, this));
		}
		else
		{
			holeAncestorChanged.disconnect();
		}
	}
}

// FUNCTION: PLAYER 0x0091c830
// FUNCTION: STUDIO 0x00942d00
float VelocityMotor::getMaxVelocity() const
{
	return motorJoint()->maxVelocity;
}

// FUNCTION: PLAYER 0x0091c840
// FUNCTION: STUDIO 0x00942d10
void VelocityMotor::setMaxVelocity(float value)
{
	if (value != motorJoint()->maxVelocity)
	{
		motorJoint()->maxVelocity = value;
		raiseChanged(prop_MaxVelocity);
	}
}

// FUNCTION: PLAYER 0x0091c880
// FUNCTION: STUDIO 0x007a0d60
float VelocityMotor::getDesiredAngle() const
{
	return motorJoint()->desiredAngle;
}

// FUNCTION: PLAYER 0x0091c890
// FUNCTION: STUDIO 0x00942d50
void VelocityMotor::setDesiredAngle(float value)
{
	if (value != motorJoint()->desiredAngle)
	{
		motorJoint()->desiredAngle = value;
		raiseChanged(prop_DesiredAngle);
	}
}

// FUNCTION: PLAYER 0x007fb020
// FUNCTION: STUDIO 0x00942d90
float VelocityMotor::getCurrentAngle() const
{
	return motorJoint()->getCurrentAngle();
}

// FUNCTION: PLAYER 0x0091c8d0
// FUNCTION: STUDIO 0x00942da0
void VelocityMotor::setCurrentAngle(float value)
{
	if (value != motorJoint()->getCurrentAngle())
	{
		motorJoint()->setCurrentAngle(value);
		raiseChanged(prop_CurrentAngle);
	}
}


} // namespace

// Ours only (not in the 2016 file)
namespace RBX {
//- RBX::NormalId Feature::getFaceId() const
//- {
//- STUB(0x7f00003c);
//- return RBX::NormalId();
//- }

// FUNCTION: PLAYER 0x0091c6a0
// FUNCTION: STUDIO 0x00942ae0
//- RBX::Feature::TopBottom Feature::getTopBottom() const
//- {
//- STUB(0x942ae0);
//- return RBX::Feature::TopBottom();
//- }

// FUNCTION: PLAYER 0x0051c4a0
// FUNCTION: STUDIO 0x00942af0
//- RBX::Feature::LeftRight Feature::getLeftRight() const
//- {
//- STUB(0x942af0);
//- return RBX::Feature::LeftRight();
//- }

//- RBX::Feature::InOut Feature::getInOut() const
//- {
//- STUB(0x7f00003d);
//- return RBX::Feature::InOut();
//- }
}

#include "reflection/EnumConverter.h"
namespace RBX { namespace Reflection {

template<> EnumRegistrar<Feature::TopBottom> EnumRegistrar<Feature::TopBottom>::registrar(0);
template<> TypeRegistrar<Feature::TopBottom> TypeRegistrar<Feature::TopBottom>::registrar(0);
template<> EnumRegistrar<Feature::LeftRight> EnumRegistrar<Feature::LeftRight>::registrar(0);
template<> TypeRegistrar<Feature::LeftRight> TypeRegistrar<Feature::LeftRight>::registrar(0);
template<> EnumRegistrar<Feature::InOut> EnumRegistrar<Feature::InOut>::registrar(0);
template<> TypeRegistrar<Feature::InOut> TypeRegistrar<Feature::InOut>::registrar(0);
} }
