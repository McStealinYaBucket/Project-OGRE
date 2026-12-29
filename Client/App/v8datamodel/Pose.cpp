/* Pose.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2007 ROBLOX Corporation, All Rights Reserved */
#include "stdafx.h"

#include "V8DataModel/Pose.h"
#include "V8DataModel/Keyframe.h"
#include "V8DataModel/Workspace.h"
#include "decomp.h"
#include "V8Tree/Instance.h"
#include "decomp.h"


// Reflection descriptors, from the 2013 initializers
namespace RBX {
static Reflection::BoundFuncDesc<Pose, boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const>()> func_getPoses(&Pose::getSubPoses, "GetSubPoses", Security::None);
static Reflection::BoundFuncDesc<Pose, void(boost::shared_ptr<RBX::Instance>)> func_addPose(&Pose::addSubPose, "AddSubPose", "pose", Security::None);
static Reflection::BoundFuncDesc<Pose, void(boost::shared_ptr<RBX::Instance>)> func_removePose(&Pose::removeSubPose, "RemoveSubPose", "pose", Security::None);
static Reflection::PropDescriptor<Pose, G3D::CoordinateFrame> prop_CFrame("CFrame", "Data", &Pose::getCoordinateFrame, &Pose::setCoordinateFrame);
static Reflection::PropDescriptor<Pose, float> prop_Weight("Weight", "Data", &Pose::getWeight, &Pose::setWeight);
static Reflection::PropDescriptor<Pose, float> prop_MaskWeight("MaskWeight", "Data", &Pose::getMaskWeight, &Pose::setMaskWeight);
}

namespace RBX {

const char* const sPose = "Pose";




// DFFlag::AnimationEasingStylesEnabled
// static Reflection::EnumPropDescriptor<Pose, Pose::PoseEasingStyle> prop_EasingStyle("EasingStyle", category_Data, &Pose::getEasingStyle, &Pose::setEasingStyle);
// static Reflection::EnumPropDescriptor<Pose, Pose::PoseEasingDirection> prop_EasingDirection("EasingDirection", category_Data, &Pose::getEasingDirection, &Pose::setEasingDirection);

namespace Reflection
{
	//- template<>
//- EnumDesc<RBX::Pose::PoseEasingStyle>::EnumDesc()
//- :EnumDescriptor("PoseEasingStyle")
//- {
//- STUB(0x7d000110);
//- }

	//- template<>
//- EnumDesc<RBX::Pose::PoseEasingDirection>::EnumDesc()
//- :EnumDescriptor("PoseEasingDirection")
//- {
//- STUB(0x7d00010f);
//- }
}

// FUNCTION: PLAYER 0x008bae00
// FUNCTION: STUDIO 0x00965a20
Pose::Pose()
	: weight(1.0f)
	, maskWeight(0.0f)
{
	setName(sPose);
}

shared_ptr<const Instances> Pose::getSubPoses()
{
	return getChildren2();
}
void Pose::addSubPose(shared_ptr<Instance> pose)
{
	if (pose != NULL) {
		pose->setParent(this);
	}
}
void Pose::removeSubPose(shared_ptr<Instance> pose)
{
	if (pose != NULL) {
		if(pose->getParent() == this){
			pose->setParent(NULL);
		}
	}
}

Keyframe* Pose::findKeyframeParent()
{
	Keyframe* kf = Instance::fastDynamicCast<Keyframe>(getParent());
	if(kf)
		return kf;

	Pose* pose = Instance::fastDynamicCast<Pose>(getParent());
	if(pose)
		return pose->findKeyframeParent();
	else
		return NULL;
}
void Pose::invalidate()
{
	Keyframe* kf = findKeyframeParent();
	if(kf)
	{
		kf->invalidate();
	}
}


// FUNCTION: PLAYER 0x008ba9f0
// FUNCTION: STUDIO 0x00965610
void Pose::setCoordinateFrame(const CoordinateFrame& value)
{
	if(coordinateFrame != value){
		coordinateFrame = value;
		raisePropertyChanged(prop_CFrame);
		invalidate();
	}
}

// FUNCTION: PLAYER 0x008baa90
// FUNCTION: STUDIO 0x009656b0
void Pose::setWeight(float value)
{
	if(weight != value){
		weight = value;
		raisePropertyChanged(prop_Weight);
		invalidate();
	}
}
// FUNCTION: PLAYER 0x008baae0
// FUNCTION: STUDIO 0x00965700
void Pose::setMaskWeight(float value)
{
	if(maskWeight != value){
		maskWeight = value;
		raisePropertyChanged(prop_MaskWeight);
		invalidate();
	}
}

void Pose::setEasingStyle(PoseEasingStyle value)
{
	STUB(0x7d00012b);
}

void Pose::setEasingDirection(Pose::PoseEasingDirection value)
{
	STUB(0x7d00012a);
}

// STUB: PLAYER 0x008bab30
// STUB: STUDIO 0x00965750
void Pose::verifySetAncestor(const Instance* const newParent, const Instance* const instanceGettingNewParent) const
{
	Super::verifySetAncestor(newParent, instanceGettingNewParent);
}


}

// Ours only (not in the 2016 file)
namespace RBX {
//- G3D::CoordinateFrame Pose::getCoordinateFrame() const
//- {
//- STUB(0x7d00010e);
//- }

//- float Pose::getWeight() const
//- {
//- STUB(0x7d00010d);
//- }

//- float Pose::getMaskWeight() const
//- {
//- STUB(0x7d00010c);
//- }

// FUNCTION: PLAYER 0x008baf00
// FUNCTION: STUDIO 0x009663c0
//- bool Pose::askAddChild(const Instance* instance) const
//- {
//- STUB(0x7d00010b);
//- }
}
