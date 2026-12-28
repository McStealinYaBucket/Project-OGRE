/* App/v8datamodel/Mouse.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/Mouse.h"

namespace RBX {
	const char* const sMouse = "Mouse";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

#include "V8DataModel/GuiService.h"
#include "V8DataModel/InputObject.h"
#include "V8DataModel/MouseCommand.h"
#include "V8DataModel/UserInputService.h"
#include "V8Tree/Service.h"
#include "decomp.h"
// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
#include "V8DataModel/PVInstance.h"
#include "V8DataModel/PartInstance.h"
namespace RBX {
static Reflection::PropDescriptor<Mouse, G3D::CoordinateFrame> desc_Hit("Hit", "Data", &Mouse::getHit, NULL);
static Reflection::PropDescriptor<Mouse, G3D::CoordinateFrame> dep_Hit("hit", "Data", &Mouse::getHit, NULL, Reflection::PropertyDescriptor::Attributes::deprecated(desc_Hit, Reflection::PropertyDescriptor::HIDDEN_SCRIPTING));
static Reflection::PropDescriptor<Mouse, G3D::CoordinateFrame> desc_Origin("Origin", "Data", &Mouse::getOrigin, NULL);
static Reflection::PropDescriptor<Mouse, RBX::RbxRay> desc_UnitRay("UnitRay", "Data", &Mouse::getUnitRay, NULL);
static Reflection::RefPropDescriptor<Mouse, RBX::PVInstance> desc_TargetFilter("TargetFilter", "Data", &Mouse::getTargetFilterUnsafe, &Mouse::setTargetFilter);
static Reflection::RefPropDescriptor<Mouse, RBX::PartInstance> desc_Target("Target", "Data", &Mouse::getTarget, NULL);
static Reflection::RefPropDescriptor<Mouse, RBX::PartInstance> dep_Target("target", "Data", &Mouse::getTarget, NULL, Reflection::PropertyDescriptor::Attributes::deprecated(desc_Target, Reflection::PropertyDescriptor::UI));
static Reflection::EnumPropDescriptor<Mouse, RBX::NormalId> desc_TargetSurface("TargetSurface", "Data", &Mouse::getTargetSurface, NULL);
static Reflection::PropDescriptor<Mouse, int> desc_Mouse_X("X", "Data", &Mouse::getX, NULL);
static Reflection::PropDescriptor<Mouse, int> desc_Mouse_Y("Y", "Data", &Mouse::getY, NULL);
static Reflection::PropDescriptor<Mouse, int> desc_Mouse_ViewSizeX("ViewSizeX", "Data", &Mouse::getViewSizeX, NULL);
static Reflection::PropDescriptor<Mouse, int> desc_Mouse_ViewSizeY("ViewSizeY", "Data", &Mouse::getViewSizeY, NULL);
static Reflection::PropDescriptor<Mouse, RBX::TextureId> desc_Mouse_Icon("Icon", "Data", &Mouse::getIcon, &Mouse::setIcon);

G3D::CoordinateFrame Mouse::getHit() const
{
	STUB(0x7f000060);
	return G3D::CoordinateFrame();
}

G3D::CoordinateFrame Mouse::getOrigin() const
{
	STUB(0x7f000061);
	return G3D::CoordinateFrame();
}

RBX::RbxRay Mouse::getUnitRay() const
{
	STUB(0x7f000062);
	return RBX::RbxRay();
}

RBX::PVInstance* Mouse::getTargetFilterUnsafe() const
{
	STUB(0x7f000063);
	return NULL;
}

void Mouse::setTargetFilter(RBX::PVInstance* value)
{
	STUB(0x7e000046);
}

RBX::PartInstance* Mouse::getTarget() const
{
	STUB(0x7f000064);
	return NULL;
}

RBX::NormalId Mouse::getTargetSurface() const
{
	STUB(0x7f000065);
	return RBX::NormalId();
}

// STUB: PLAYER 0x007cd980
// STUB: STUDIO 0x008ea400
int Mouse::getX() const
{
	STUB(0x8ea400);
	return int();
}

int Mouse::getY() const
{
	STUB(0x7f000066);
	return int();
}

int Mouse::getViewSizeX() const
{
	STUB(0x7f000067);
	return int();
}

int Mouse::getViewSizeY() const
{
	STUB(0x7f000068);
	return int();
}

RBX::TextureId Mouse::getIcon() const
{
	STUB(0x7f000069);
	return RBX::TextureId();
}

void Mouse::setIcon(RBX::TextureId value)
{
	STUB(0x7f00006a);
}
}

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX {


}
