/* App/v8datamodel/Tool.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/Tool.h"

namespace RBX {
	const char* const sTool = "Tool";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

#include "Gui/ProfanityFilter.h"
#include "V8DataModel/ContentFilter.h"
#include "decomp.h"
// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::PropDescriptor<Tool, G3D::CoordinateFrame> prop_Grip("Grip", "Appearance", &Tool::getGrip, &Tool::setGrip);
static Reflection::PropDescriptor<Tool, G3D::Vector3> prop_GripPos("GripPos", "Appearance", &Tool::getGripPos, &Tool::setGripPos, Reflection::PropertyDescriptor::UI);
static Reflection::PropDescriptor<Tool, G3D::Vector3> prop_GripForward("GripForward", "Appearance", &Tool::getGripForward, &Tool::setGripForward, Reflection::PropertyDescriptor::UI);
static Reflection::PropDescriptor<Tool, G3D::Vector3> prop_GripUp("GripUp", "Appearance", &Tool::getGripUp, &Tool::setGripUp, Reflection::PropertyDescriptor::UI);
static Reflection::PropDescriptor<Tool, G3D::Vector3> prop_GripRight("GripRight", "Appearance", &Tool::getGripRight, &Tool::setGripRight, Reflection::PropertyDescriptor::UI);
static Reflection::PropDescriptor<Tool, std::string> prop_ToolTip("ToolTip", "Appearance", &Tool::getToolTip, &Tool::setToolTip);
static Reflection::PropDescriptor<Tool, bool> prop_CanDrop("CanBeDropped", "Behavior", &Tool::isDroppable, &Tool::setDroppable);

// STUB: PLAYER 0x006cba60
// STUB: STUDIO 0x007aa040
G3D::CoordinateFrame Tool::getGrip() const
{
	STUB(0x7aa040);
	return G3D::CoordinateFrame();
}

// STUB: PLAYER 0x006cbea0
// STUB: STUDIO 0x007aa680
void Tool::setGrip(G3D::CoordinateFrame value)
{
	STUB(0x7aa680);
}

// STUB: PLAYER 0x006cbc20
// STUB: STUDIO 0x007aa200
G3D::Vector3 Tool::getGripPos() const
{
	STUB(0x7aa200);
	return G3D::Vector3();
}

// STUB: PLAYER 0x006cbfa0
// STUB: STUDIO 0x007aa780
void Tool::setGripPos(G3D::Vector3 value)
{
	STUB(0x7aa780);
}

// STUB: PLAYER 0x006cbc50
// STUB: STUDIO 0x007aa230
G3D::Vector3 Tool::getGripForward() const
{
	STUB(0x7aa230);
	return G3D::Vector3();
}

// STUB: PLAYER 0x006cbff0
// STUB: STUDIO 0x007aa7d0
void Tool::setGripForward(G3D::Vector3 value)
{
	STUB(0x7aa7d0);
}

// STUB: PLAYER 0x006cbca0
// STUB: STUDIO 0x007aa280
G3D::Vector3 Tool::getGripUp() const
{
	STUB(0x7aa280);
	return G3D::Vector3();
}

// STUB: PLAYER 0x006cc1a0
// STUB: STUDIO 0x007aa980
void Tool::setGripUp(G3D::Vector3 value)
{
	STUB(0x7aa980);
}

// STUB: PLAYER 0x006cbcc0
// STUB: STUDIO 0x007aa2a0
G3D::Vector3 Tool::getGripRight() const
{
	STUB(0x7aa2a0);
	return G3D::Vector3();
}

// STUB: PLAYER 0x006cc330
// STUB: STUDIO 0x007aab10
void Tool::setGripRight(G3D::Vector3 value)
{
	STUB(0x7aab10);
}

// STUB: PLAYER 0x006cba30
// STUB: STUDIO 0x007aa010
std::string Tool::getToolTip() const
{
	STUB(0x7aa010);
	return std::string();
}

// STUB: PLAYER 0x006cc4c0
// STUB: STUDIO 0x007aaca0
void Tool::setToolTip(std::string value)
{
	STUB(0x7aaca0);
}

bool Tool::isDroppable() const
{
	STUB(0x7f00003a);
	return bool();
}

// STUB: PLAYER 0x006cba20
// STUB: STUDIO 0x007aa000
void Tool::setDroppable(bool value)
{
	STUB(0x7aa000);
}
}

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX {




// STUB: PLAYER 0x006cebc0
// STUB: STUDIO 0x007adc50
void Tool::upTo_InWorkspace()
{
	RBXASSERT(ServiceProvider::findServiceProvider(this));
}






// STUB: PLAYER 0x006d0280
// STUB: STUDIO 0x007af4e0
void Tool::onEvent_AddedBackend(shared_ptr<Instance> child)
{
	STUB(0x7af4e0);
}









}
