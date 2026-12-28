/* App/v8datamodel/Pose.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/Pose.h"

namespace RBX {
	const char* const sPose = "Pose";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

namespace RBX {
// FUNCTION: PLAYER 0x008bae00
// FUNCTION: STUDIO 0x00965a20
Pose::Pose()
	: weight(1.0f)
	, maskWeight(0.0f)
{
	setName(sPose);
}
}

#include "decomp.h"
// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
#include "V8Tree/Instance.h"
namespace RBX {
static Reflection::BoundFuncDesc<Pose, boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const>()> func_getPoses(&Pose::getSubPoses, "GetSubPoses", Security::None);
static Reflection::BoundFuncDesc<Pose, void(boost::shared_ptr<RBX::Instance>)> func_addPose(&Pose::addSubPose, "AddSubPose", "pose", Security::None);
static Reflection::BoundFuncDesc<Pose, void(boost::shared_ptr<RBX::Instance>)> func_removePose(&Pose::removeSubPose, "RemoveSubPose", "pose", Security::None);
static Reflection::PropDescriptor<Pose, G3D::CoordinateFrame> prop_CFrame("CFrame", "Data", &Pose::getCoordinateFrame, &Pose::setCoordinateFrame);
static Reflection::PropDescriptor<Pose, float> prop_Weight("Weight", "Data", &Pose::getWeight, &Pose::setWeight);
static Reflection::PropDescriptor<Pose, float> prop_MaskWeight("MaskWeight", "Data", &Pose::getMaskWeight, &Pose::setMaskWeight);

boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const> Pose::getSubPoses()
{
	STUB(0x7f000021);
	return getChildren2();
}

void Pose::addSubPose(boost::shared_ptr<RBX::Instance> pose)
{
	if (pose != NULL) {
		pose->setParent(this);
	}
}

void Pose::removeSubPose(boost::shared_ptr<RBX::Instance> pose)
{
	if (pose != NULL) {
		if(pose->getParent() == this){
			pose->setParent(NULL);
		}
	}
}

G3D::CoordinateFrame Pose::getCoordinateFrame() const
{
	return coordinateFrame;
}

// STUB: PLAYER 0x008ba9f0
// STUB: STUDIO 0x00965610
void Pose::setCoordinateFrame(G3D::CoordinateFrame value)
{
	if (coordinateFrame != value)
	{
		coordinateFrame = value;
		raisePropertyChanged(prop_CFrame);
	}
}

float Pose::getWeight() const
{
	return weight;
}

// STUB: PLAYER 0x008baa90
// STUB: STUDIO 0x009656b0
void Pose::setWeight(float value)
{
	if (weight != value)
	{
		weight = value;
		raisePropertyChanged(prop_Weight);
	}
}

float Pose::getMaskWeight() const
{
	return maskWeight;
}

// STUB: PLAYER 0x008baae0
// STUB: STUDIO 0x00965700
void Pose::setMaskWeight(float value)
{
	if (maskWeight != value)
	{
		maskWeight = value;
		raisePropertyChanged(prop_MaskWeight);
	}
}
}

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX {


// FUNCTION: PLAYER 0x008baf00
// FUNCTION: STUDIO 0x009663c0
bool Pose::askAddChild(const Instance* instance) const
{

			return Instance::fastDynamicCast<Pose>(instance) != NULL;

}
}
