/* App/v8datamodel/BodyColors.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/BodyColors.h"

namespace RBX {
	const char* const sBodyColors = "BodyColors";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

namespace RBX {
// STUB: PLAYER 0x0076cb80
// STUB: STUDIO 0x008a1d40
BodyColors::BodyColors() {}
}

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
#include "Util/BrickColor.h"
namespace RBX {
static Reflection::BoundProp<RBX::BrickColor> prop_HeadColor("HeadColor", "Appearance", &BodyColors::headColor, &BodyColors::onHeadColorChanged);
static Reflection::BoundProp<RBX::BrickColor> prop_LeftArmColor("LeftArmColor", "Appearance", &BodyColors::leftArmColor, &BodyColors::onLeftArmColorChanged);
static Reflection::BoundProp<RBX::BrickColor> prop_RightArmColor("RightArmColor", "Appearance", &BodyColors::rightArmColor, &BodyColors::onRightArmColorChanged);
static Reflection::BoundProp<RBX::BrickColor> prop_TorsoColor("TorsoColor", "Appearance", &BodyColors::torsoColor, &BodyColors::onTorsoColorChanged);
static Reflection::BoundProp<RBX::BrickColor> prop_LeftLegColor("LeftLegColor", "Appearance", &BodyColors::leftLegColor, &BodyColors::onLeftLegColorChanged);
static Reflection::BoundProp<RBX::BrickColor> prop_RightLegColor("RightLegColor", "Appearance", &BodyColors::rightLegColor, &BodyColors::onRightLegColorChanged);

void BodyColors::onHeadColorChanged(const Reflection::PropertyDescriptor&)
{
}

void BodyColors::onLeftArmColorChanged(const Reflection::PropertyDescriptor&)
{
}

void BodyColors::onRightArmColorChanged(const Reflection::PropertyDescriptor&)
{
}

void BodyColors::onTorsoColorChanged(const Reflection::PropertyDescriptor&)
{
}

void BodyColors::onLeftLegColorChanged(const Reflection::PropertyDescriptor&)
{
}

void BodyColors::onRightLegColorChanged(const Reflection::PropertyDescriptor&)
{
}
}
