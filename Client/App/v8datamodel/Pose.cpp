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
// STUB: PLAYER 0x008bae00
// STUB: STUDIO 0x00965a20
Pose::Pose() {}
}

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
#include "V8Tree/Instance.h"
namespace RBX {
static Reflection::BoundFuncDesc<Pose, boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const>()> func_GetSubPoses(&Pose::getSubPoses, "GetSubPoses", Security::None);
static Reflection::BoundFuncDesc<Pose, void(boost::shared_ptr<RBX::Instance>)> func_AddSubPose(&Pose::addSubPose, "AddSubPose", "pose", Security::None);
static Reflection::BoundFuncDesc<Pose, void(boost::shared_ptr<RBX::Instance>)> func_RemoveSubPose(&Pose::removeSubPose, "RemoveSubPose", "pose", Security::None);
static Reflection::PropDescriptor<Pose, G3D::CoordinateFrame> prop_CFrame("CFrame", "Data", &Pose::getCFrame, &Pose::setCFrame);
static Reflection::PropDescriptor<Pose, float> prop_Weight("Weight", "Data", &Pose::getWeight, &Pose::setWeight);
static Reflection::PropDescriptor<Pose, float> prop_MaskWeight("MaskWeight", "Data", &Pose::getMaskWeight, &Pose::setMaskWeight);

boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const> Pose::getSubPoses()
{
	return boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const>();
}

void Pose::addSubPose(boost::shared_ptr<RBX::Instance> arg1)
{
}

void Pose::removeSubPose(boost::shared_ptr<RBX::Instance> arg1)
{
}

G3D::CoordinateFrame Pose::getCFrame() const
{
	return cFrame;
}

// STUB: STUDIO 0x00965610
void Pose::setCFrame(G3D::CoordinateFrame value)
{
	if (cFrame != value)
	{
		cFrame = value;
		raisePropertyChanged(prop_CFrame);
	}
}

float Pose::getWeight() const
{
	return weight;
}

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
