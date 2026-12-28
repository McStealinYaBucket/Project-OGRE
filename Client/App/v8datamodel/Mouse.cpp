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

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
#include "V8DataModel/PVInstance.h"
#include "V8DataModel/PartInstance.h"
namespace RBX {
static Reflection::PropDescriptor<Mouse, G3D::CoordinateFrame> prop_Hit("Hit", "Data", &Mouse::getHit, NULL);
static Reflection::PropDescriptor<Mouse, G3D::CoordinateFrame> prop_hit("hit", "Data", &Mouse::getHit, NULL, Reflection::PropertyDescriptor::Attributes::deprecated(prop_Hit, Reflection::PropertyDescriptor::HIDDEN_SCRIPTING));
static Reflection::PropDescriptor<Mouse, G3D::CoordinateFrame> prop_Origin("Origin", "Data", &Mouse::getOrigin, NULL);
static Reflection::PropDescriptor<Mouse, RBX::RbxRay> prop_UnitRay("UnitRay", "Data", &Mouse::getUnitRay, NULL);
static Reflection::RefPropDescriptor<Mouse, RBX::PVInstance> prop_TargetFilter("TargetFilter", "Data", &Mouse::getTargetFilter, &Mouse::setTargetFilter);
static Reflection::RefPropDescriptor<Mouse, RBX::PartInstance> prop_Target("Target", "Data", &Mouse::getTarget, NULL);
static Reflection::RefPropDescriptor<Mouse, RBX::PartInstance> prop_target("target", "Data", &Mouse::getTarget, NULL, Reflection::PropertyDescriptor::Attributes::deprecated(prop_Target, Reflection::PropertyDescriptor::UI));
static Reflection::EnumPropDescriptor<Mouse, RBX::NormalId> prop_TargetSurface("TargetSurface", "Data", &Mouse::getTargetSurface, NULL);
static Reflection::PropDescriptor<Mouse, int> prop_X("X", "Data", &Mouse::getX, NULL);
static Reflection::PropDescriptor<Mouse, int> prop_Y("Y", "Data", &Mouse::getY, NULL);
static Reflection::PropDescriptor<Mouse, int> prop_ViewSizeX("ViewSizeX", "Data", &Mouse::getViewSizeX, NULL);
static Reflection::PropDescriptor<Mouse, int> prop_ViewSizeY("ViewSizeY", "Data", &Mouse::getViewSizeY, NULL);
static Reflection::PropDescriptor<Mouse, RBX::TextureId> prop_Icon("Icon", "Data", &Mouse::getIcon, &Mouse::setIcon);

G3D::CoordinateFrame Mouse::getHit() const
{
	return G3D::CoordinateFrame();
}

G3D::CoordinateFrame Mouse::getOrigin() const
{
	return G3D::CoordinateFrame();
}

RBX::RbxRay Mouse::getUnitRay() const
{
	return RBX::RbxRay();
}

RBX::PVInstance* Mouse::getTargetFilter() const
{
	return NULL;
}

void Mouse::setTargetFilter(RBX::PVInstance* value)
{
}

RBX::PartInstance* Mouse::getTarget() const
{
	return NULL;
}

RBX::NormalId Mouse::getTargetSurface() const
{
	return RBX::NormalId();
}

// STUB: STUDIO 0x008ea400
int Mouse::getX() const
{
	return int();
}

int Mouse::getY() const
{
	return int();
}

int Mouse::getViewSizeX() const
{
	return int();
}

int Mouse::getViewSizeY() const
{
	return int();
}

RBX::TextureId Mouse::getIcon() const
{
	return RBX::TextureId();
}

void Mouse::setIcon(RBX::TextureId value)
{
}
}
