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

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::PropDescriptor<Tool, G3D::CoordinateFrame> prop_Grip("Grip", "Appearance", &Tool::getGrip, &Tool::setGrip);
static Reflection::PropDescriptor<Tool, G3D::Vector3> prop_GripPos("GripPos", "Appearance", &Tool::getGripPos, &Tool::setGripPos, Reflection::PropertyDescriptor::UI);
static Reflection::PropDescriptor<Tool, G3D::Vector3> prop_GripForward("GripForward", "Appearance", &Tool::getGripForward, &Tool::setGripForward, Reflection::PropertyDescriptor::UI);
static Reflection::PropDescriptor<Tool, G3D::Vector3> prop_GripUp("GripUp", "Appearance", &Tool::getGripUp, &Tool::setGripUp, Reflection::PropertyDescriptor::UI);
static Reflection::PropDescriptor<Tool, G3D::Vector3> prop_GripRight("GripRight", "Appearance", &Tool::getGripRight, &Tool::setGripRight, Reflection::PropertyDescriptor::UI);
static Reflection::PropDescriptor<Tool, std::string> prop_ToolTip("ToolTip", "Appearance", &Tool::getToolTip, &Tool::setToolTip);
static Reflection::PropDescriptor<Tool, bool> prop_CanBeDropped("CanBeDropped", "Behavior", &Tool::getCanBeDropped, &Tool::setCanBeDropped);

// STUB: STUDIO 0x007aa040
G3D::CoordinateFrame Tool::getGrip() const
{
	return G3D::CoordinateFrame();
}

// STUB: STUDIO 0x007aa680
void Tool::setGrip(G3D::CoordinateFrame value)
{
}

// STUB: STUDIO 0x007aa200
G3D::Vector3 Tool::getGripPos() const
{
	return G3D::Vector3();
}

// STUB: STUDIO 0x007aa780
void Tool::setGripPos(G3D::Vector3 value)
{
}

// STUB: STUDIO 0x007aa230
G3D::Vector3 Tool::getGripForward() const
{
	return G3D::Vector3();
}

// STUB: STUDIO 0x007aa7d0
void Tool::setGripForward(G3D::Vector3 value)
{
}

// STUB: STUDIO 0x007aa280
G3D::Vector3 Tool::getGripUp() const
{
	return G3D::Vector3();
}

// STUB: STUDIO 0x007aa980
void Tool::setGripUp(G3D::Vector3 value)
{
}

// STUB: STUDIO 0x007aa2a0
G3D::Vector3 Tool::getGripRight() const
{
	return G3D::Vector3();
}

// STUB: STUDIO 0x007aab10
void Tool::setGripRight(G3D::Vector3 value)
{
}

// STUB: STUDIO 0x007aa010
std::string Tool::getToolTip() const
{
	return std::string();
}

// STUB: STUDIO 0x007aaca0
void Tool::setToolTip(std::string value)
{
}

bool Tool::getCanBeDropped() const
{
	return bool();
}

// STUB: STUDIO 0x007aa000
void Tool::setCanBeDropped(bool value)
{
}
}
