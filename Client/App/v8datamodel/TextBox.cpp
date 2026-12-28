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

#include "V8DataModel/InputObject.h"
#include "decomp.h"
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

// STUB: PLAYER 0x006c45f0
// STUB: STUDIO 0x00837090
bool TextBox::getMultiLine() const
{
	STUB(0x837090);
	return bool();
}

// STUB: PLAYER 0x006c4940
// STUB: STUDIO 0x008373e0
void TextBox::setMultiLine(bool value)
{
	STUB(0x8373e0);
}

// STUB: PLAYER 0x006c4600
// STUB: STUDIO 0x008370a0
bool TextBox::getClearTextOnFocus() const
{
	STUB(0x8370a0);
	return bool();
}

// STUB: PLAYER 0x006c4970
// STUB: STUDIO 0x00837410
void TextBox::setClearTextOnFocus(bool value)
{
	STUB(0x837410);
}

// STUB: PLAYER 0x006c6c90
// STUB: STUDIO 0x0083a560
void TextBox::captureFocus()
{
	STUB(0x83a560);
}

// STUB: PLAYER 0x006c6620
// STUB: STUDIO 0x00839ef0
G3D::Vector2 TextBox::getTextBounds() const
{
	STUB(0x839ef0);
	return G3D::Vector2();
}

// STUB: PLAYER 0x006c69a0
// STUB: STUDIO 0x0083a270
bool TextBox::getTextFits() const
{
	STUB(0x83a270);
	return bool();
}
}

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX {








}
