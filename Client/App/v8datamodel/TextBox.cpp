/* App/v8datamodel/TextBox.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/TextBox.h"

namespace RBX {
	const char* const sTextBox = "TextBox";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
#include "Util/BrickColor.h"
#include "V8DataModel/TextService.h"
namespace RBX {
static Reflection::PropDescriptor<TextBox, bool> prop_MultiLine("MultiLine", "Data", &TextBox::getMultiLine, &TextBox::setMultiLine);
static Reflection::PropDescriptor<TextBox, bool> prop_ClearTextOnFocus("ClearTextOnFocus", "Data", &TextBox::getClearTextOnFocus, &TextBox::setClearTextOnFocus);
static Reflection::BoundFuncDesc<TextBox, void()> func_CaptureFocus(&TextBox::captureFocus, "CaptureFocus", Security::RobloxScript);
static Reflection::PropDescriptor<TextBox, G3D::Vector2> prop_TextBounds("TextBounds", "Text", &TextBox::getTextBounds, NULL, Reflection::PropertyDescriptor::UI);
static Reflection::PropDescriptor<TextBox, bool> prop_TextFits("TextFits", "Text", &TextBox::getTextFits, NULL, Reflection::PropertyDescriptor::UI);

// STUB: STUDIO 0x00837090
bool TextBox::getMultiLine() const
{
	return bool();
}

// STUB: STUDIO 0x008373e0
void TextBox::setMultiLine(bool value)
{
}

// STUB: STUDIO 0x008370a0
bool TextBox::getClearTextOnFocus() const
{
	return bool();
}

// STUB: STUDIO 0x00837410
void TextBox::setClearTextOnFocus(bool value)
{
}

// STUB: STUDIO 0x0083a560
void TextBox::captureFocus()
{
}

// STUB: STUDIO 0x00839ef0
G3D::Vector2 TextBox::getTextBounds() const
{
	return G3D::Vector2();
}

// STUB: STUDIO 0x0083a270
bool TextBox::getTextFits() const
{
	return bool();
}
}
