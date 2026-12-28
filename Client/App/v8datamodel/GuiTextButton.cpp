/* App/v8datamodel/GuiTextButton.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/GuiTextButton.h"

namespace RBX {
	const char* const sGuiTextButton = "TextButton";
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
#include "Util/BrickColor.h"
#include "V8DataModel/TextService.h"
namespace RBX {
static Reflection::PropDescriptor<GuiTextButton, G3D::Vector2> prop_TextBounds("TextBounds", "Text", &GuiTextButton::getTextBounds, NULL, Reflection::PropertyDescriptor::UI);
static Reflection::PropDescriptor<GuiTextButton, bool> prop_TextFits("TextFits", "Text", &GuiTextButton::getTextFits, NULL, Reflection::PropertyDescriptor::UI);

// STUB: PLAYER 0x007a0f90
// STUB: STUDIO 0x008b6790
G3D::Vector2 GuiTextButton::getTextBounds() const
{
	STUB(0x8b6790);
	return G3D::Vector2();
}

// STUB: PLAYER 0x007a10d0
// STUB: STUDIO 0x008b68d0
bool GuiTextButton::getTextFits() const
{
	STUB(0x8b68d0);
	return bool();
}
}
