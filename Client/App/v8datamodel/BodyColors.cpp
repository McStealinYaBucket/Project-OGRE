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
BodyColors::BodyColors()
	: headColor(BrickColor::brick_226)
	, leftArmColor(BrickColor::brick_226)
	, rightArmColor(BrickColor::brick_226)
	, torsoColor(BrickColor::brick_28)
	, leftLegColor(BrickColor::brick_23)
	, rightLegColor(BrickColor::brick_23)
{
	setName("Body Colors");
}
}

#include "V8DataModel/CharacterAppearance.h"
#include "decomp.h"
// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
#include "Util/BrickColor.h"
namespace RBX {
static Reflection::BoundProp<RBX::BrickColor> prop_HeadColor("HeadColor", "Appearance", &BodyColors::headColor, &BodyColors::dataChanged);
static Reflection::BoundProp<RBX::BrickColor> prop_LeftArmColor("LeftArmColor", "Appearance", &BodyColors::leftArmColor, &BodyColors::onLeftArmColorChanged);
static Reflection::BoundProp<RBX::BrickColor> prop_RightArmColor("RightArmColor", "Appearance", &BodyColors::rightArmColor, &BodyColors::onRightArmColorChanged);
static Reflection::BoundProp<RBX::BrickColor> prop_TorsoColor("TorsoColor", "Appearance", &BodyColors::torsoColor, &BodyColors::onTorsoColorChanged);
static Reflection::BoundProp<RBX::BrickColor> prop_LeftLegColor("LeftLegColor", "Appearance", &BodyColors::leftLegColor, &BodyColors::onLeftLegColorChanged);
static Reflection::BoundProp<RBX::BrickColor> prop_RightLegColor("RightLegColor", "Appearance", &BodyColors::rightLegColor, &BodyColors::onRightLegColorChanged);

void BodyColors::dataChanged(const Reflection::PropertyDescriptor&)
{
	STUB(0x7f00007e);
}

void BodyColors::onLeftArmColorChanged(const Reflection::PropertyDescriptor&)
{
	STUB(0x7f00007f);
}

void BodyColors::onRightArmColorChanged(const Reflection::PropertyDescriptor&)
{
	STUB(0x7f000080);
}

void BodyColors::onTorsoColorChanged(const Reflection::PropertyDescriptor&)
{
	STUB(0x7f000081);
}

void BodyColors::onLeftLegColorChanged(const Reflection::PropertyDescriptor&)
{
	STUB(0x7f000082);
}

void BodyColors::onRightLegColorChanged(const Reflection::PropertyDescriptor&)
{
	STUB(0x7f000083);
}
}

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX {
}
