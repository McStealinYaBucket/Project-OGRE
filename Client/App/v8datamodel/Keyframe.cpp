/* App/v8datamodel/Keyframe.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/Keyframe.h"

namespace RBX {
	const char* const sKeyframe = "Keyframe";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

namespace RBX {
// STUB: PLAYER 0x008bb680
// STUB: STUDIO 0x009662d0
Keyframe::Keyframe() {}
}

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
#include "V8Tree/Instance.h"
namespace RBX {
static Reflection::BoundFuncDesc<Keyframe, boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const>()> func_GetPoses(&Keyframe::getPoses, "GetPoses", Security::None);
static Reflection::BoundFuncDesc<Keyframe, void(boost::shared_ptr<RBX::Instance>)> func_AddPose(&Keyframe::addPose, "AddPose", "pose", Security::None);
static Reflection::BoundFuncDesc<Keyframe, void(boost::shared_ptr<RBX::Instance>)> func_RemovePose(&Keyframe::removePose, "RemovePose", "pose", Security::None);
static Reflection::PropDescriptor<Keyframe, float> prop_Time("Time", "Data", &Keyframe::getTime, &Keyframe::setTime);

boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const> Keyframe::getPoses()
{
	return boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const>();
}

void Keyframe::addPose(boost::shared_ptr<RBX::Instance> arg1)
{
}

void Keyframe::removePose(boost::shared_ptr<RBX::Instance> arg1)
{
}

// FUNCTION: STUDIO 0x00965b40
float Keyframe::getTime() const
{
	return time;
}

// STUB: STUDIO 0x00966090
void Keyframe::setTime(float value)
{
	if (time != value)
	{
		time = value;
		raisePropertyChanged(prop_Time);
	}
}
}
