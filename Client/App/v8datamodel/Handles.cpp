/* App/v8datamodel/Handles.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/Handles.h"

namespace RBX {
	const char* const sHandles = "Handles";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

#include "decomp.h"
// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
#include "Util/Faces.h"
namespace RBX {
static Reflection::EnumPropDescriptor<Handles, RBX::Handles::VisualStyle> prop_Style("Style", "Appearance", &Handles::getVisualStyle, &Handles::setVisualStyle);
static Reflection::PropDescriptor<Handles, RBX::Faces> prop_Faces("Faces", "Data", &Handles::getFaces, &Handles::setFaces);
static Reflection::RemoteEventDesc<Handles, void (RBX::NormalId)> event_MouseEnter(&Handles::mouseEnterSignal, "MouseEnter", "face", Security::None, Reflection::RemoteEventCommon::SCRIPTING, Reflection::RemoteEventCommon::CLIENT_SERVER);
static Reflection::RemoteEventDesc<Handles, void (RBX::NormalId)> event_MouseLeave(&Handles::mouseLeaveSignal, "MouseLeave", "face", Security::None, Reflection::RemoteEventCommon::SCRIPTING, Reflection::RemoteEventCommon::CLIENT_SERVER);
static Reflection::RemoteEventDesc<Handles, void (RBX::NormalId, float)> event_MouseDrag(&Handles::mouseDragSignal, "MouseDrag", "face", "distance", Security::None, Reflection::RemoteEventCommon::SCRIPTING, Reflection::RemoteEventCommon::CLIENT_SERVER);
static Reflection::RemoteEventDesc<Handles, void (RBX::NormalId)> event_MouseButton1Down(&Handles::mouseButton1DownSignal, "MouseButton1Down", "face", Security::None, Reflection::RemoteEventCommon::SCRIPTING, Reflection::RemoteEventCommon::CLIENT_SERVER);
static Reflection::RemoteEventDesc<Handles, void (RBX::NormalId)> event_MouseButton1Up(&Handles::mouseButton1UpSignal, "MouseButton1Up", "face", Security::None, Reflection::RemoteEventCommon::SCRIPTING, Reflection::RemoteEventCommon::CLIENT_SERVER);
static Reflection::BoundProp<int> prop_MouseEnterConnectionCount("MouseEnterConnectionCount", "EventReplicator", &Handles::mouseEnterConnectionCount, Reflection::PropertyDescriptor::REPLICATE_ONLY);
static Reflection::BoundProp<int> prop_MouseLeaveConnectionCount("MouseLeaveConnectionCount", "EventReplicator", &Handles::mouseLeaveConnectionCount, Reflection::PropertyDescriptor::REPLICATE_ONLY);
static Reflection::BoundProp<int> prop_MouseDragConnectionCount("MouseDragConnectionCount", "EventReplicator", &Handles::mouseDragConnectionCount, Reflection::PropertyDescriptor::REPLICATE_ONLY);
static Reflection::BoundProp<int> prop_MouseButton1DownConnectionCount("MouseButton1DownConnectionCount", "EventReplicator", &Handles::mouseButton1DownConnectionCount, Reflection::PropertyDescriptor::REPLICATE_ONLY);
static Reflection::BoundProp<int> prop_MouseButton1UpConnectionCount("MouseButton1UpConnectionCount", "EventReplicator", &Handles::mouseButton1UpConnectionCount, Reflection::PropertyDescriptor::REPLICATE_ONLY);

// FUNCTION: PLAYER 0x00927aa0
// FUNCTION: STUDIO 0x0094fda0
RBX::Handles::VisualStyle Handles::getVisualStyle() const
{
	return visualStyle;
}

// FUNCTION: PLAYER 0x00927b20
// FUNCTION: STUDIO 0x0094fe20
void Handles::setVisualStyle(RBX::Handles::VisualStyle value)
{
	if(visualStyle != value){
		visualStyle = value;
		raisePropertyChanged(prop_Style);
	}
}

// STUB: PLAYER 0x00927ab0
// STUB: STUDIO 0x0094fdb0
RBX::Faces Handles::getFaces() const
{
	STUB(0x94fdb0);
	return RBX::Faces();
}

// STUB: PLAYER 0x00927ac0
// STUB: STUDIO 0x0094fdc0
void Handles::setFaces(RBX::Faces value)
{
	STUB(0x94fdc0);
}
}

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX {


}
