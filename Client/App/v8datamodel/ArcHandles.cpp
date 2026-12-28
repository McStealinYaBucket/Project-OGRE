/* App/v8datamodel/ArcHandles.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/ArcHandles.h"

namespace RBX {
	const char* const sArcHandles = "ArcHandles";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

namespace RBX {
// STUB: PLAYER 0x0092f9c0
// STUB: STUDIO 0x00957e20
ArcHandles::ArcHandles() {}

ArcHandles::~ArcHandles()
{
}
}

#include "decomp.h"
// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
#include "Util/Axes.h"
namespace RBX {
static Reflection::PropDescriptor<ArcHandles, RBX::Axes> prop_Axes("Axes", "Data", &ArcHandles::getAxes, &ArcHandles::setAxes);
static Reflection::RemoteEventDesc<ArcHandles, void (G3D::Vector3::Axis)> event_MouseEnter(&ArcHandles::mouseEnterSignal, "MouseEnter", "axis", Security::None, Reflection::RemoteEventCommon::SCRIPTING, Reflection::RemoteEventCommon::CLIENT_SERVER);
static Reflection::RemoteEventDesc<ArcHandles, void (G3D::Vector3::Axis)> event_MouseLeave(&ArcHandles::mouseLeaveSignal, "MouseLeave", "axis", Security::None, Reflection::RemoteEventCommon::SCRIPTING, Reflection::RemoteEventCommon::CLIENT_SERVER);
static Reflection::RemoteEventDesc<ArcHandles, void (G3D::Vector3::Axis, float, float)> event_MouseDrag(&ArcHandles::mouseDragSignal, "MouseDrag", "axis", "relativeAngle", "deltaRadius", Security::None, Reflection::RemoteEventCommon::SCRIPTING, Reflection::RemoteEventCommon::CLIENT_SERVER);
static Reflection::RemoteEventDesc<ArcHandles, void (G3D::Vector3::Axis)> event_MouseButton1Down(&ArcHandles::mouseButton1DownSignal, "MouseButton1Down", "axis", Security::None, Reflection::RemoteEventCommon::SCRIPTING, Reflection::RemoteEventCommon::CLIENT_SERVER);
static Reflection::RemoteEventDesc<ArcHandles, void (G3D::Vector3::Axis)> event_MouseButton1Up(&ArcHandles::mouseButton1UpSignal, "MouseButton1Up", "axis", Security::None, Reflection::RemoteEventCommon::SCRIPTING, Reflection::RemoteEventCommon::CLIENT_SERVER);
static Reflection::BoundProp<int> prop_MouseEnterConnectionCount("MouseEnterConnectionCount", "EventReplicator", &ArcHandles::mouseEnterConnectionCount, Reflection::PropertyDescriptor::REPLICATE_ONLY);
static Reflection::BoundProp<int> prop_MouseLeaveConnectionCount("MouseLeaveConnectionCount", "EventReplicator", &ArcHandles::mouseLeaveConnectionCount, Reflection::PropertyDescriptor::REPLICATE_ONLY);
static Reflection::BoundProp<int> prop_MouseDragConnectionCount("MouseDragConnectionCount", "EventReplicator", &ArcHandles::mouseDragConnectionCount, Reflection::PropertyDescriptor::REPLICATE_ONLY);
static Reflection::BoundProp<int> prop_MouseButton1DownConnectionCount("MouseButton1DownConnectionCount", "EventReplicator", &ArcHandles::mouseButton1DownConnectionCount, Reflection::PropertyDescriptor::REPLICATE_ONLY);
static Reflection::BoundProp<int> prop_MouseButton1UpConnectionCount("MouseButton1UpConnectionCount", "EventReplicator", &ArcHandles::mouseButton1UpConnectionCount, Reflection::PropertyDescriptor::REPLICATE_ONLY);

RBX::Axes ArcHandles::getAxes() const
{
	STUB(0x7f00002b);
	return RBX::Axes();
}

// STUB: PLAYER 0x0092bd00
// STUB: STUDIO 0x00953ed0
void ArcHandles::setAxes(RBX::Axes value)
{
	STUB(0x953ed0);
}
}

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX {


}
