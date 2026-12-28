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
#include "Gui/ProfanityFilter.h"
#include "V8DataModel/ContentFilter.h"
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

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::PropDescriptor<TextBox, std::string> prop_Text("Text", "Text", &TextBox::getText, &TextBox::setText);
static Reflection::EnumPropDescriptor<TextBox, RBX::TextService::FontSize> prop_FontSize("FontSize", "Text", &TextBox::getFontSize, &TextBox::setFontSize);
static Reflection::EnumPropDescriptor<TextBox, RBX::TextService::Font> prop_Font("Font", "Text", &TextBox::getFont, &TextBox::setFont);
static Reflection::PropDescriptor<TextBox, RBX::BrickColor> prop_TextColor("TextColor", "Text", &TextBox::getTextColor, &TextBox::setTextColor, Reflection::PropertyDescriptor::LEGACY_SCRIPTING);
static Reflection::PropDescriptor<TextBox, G3D::Color3> prop_TextColor3("TextColor3", "Text", &TextBox::getTextColor3, &TextBox::setTextColor3);
static Reflection::PropDescriptor<TextBox, float> prop_TextTransparency("TextTransparency", "Text", &TextBox::getTextTransparency, &TextBox::setTextTransparency);
static Reflection::PropDescriptor<TextBox, bool> prop_TextWrapped("TextWrapped", "Text", &TextBox::getTextWrap, &TextBox::setTextWrap);
static Reflection::PropDescriptor<TextBox, bool> prop_TextWrap("TextWrap", "Text", &TextBox::getTextWrap, &TextBox::setTextWrap, Reflection::PropertyDescriptor::Attributes::deprecated(prop_TextWrapped, Reflection::PropertyDescriptor::UI));
static Reflection::PropDescriptor<TextBox, bool> prop_TextScaled("TextScaled", "Text", &TextBox::getTextScale, &TextBox::setTextScale);
static Reflection::EnumPropDescriptor<TextBox, RBX::TextService::XAlignment> prop_TextXAlignment("TextXAlignment", "Text", &TextBox::getXAlignment, &TextBox::setXAlignment);
static Reflection::EnumPropDescriptor<TextBox, RBX::TextService::YAlignment> prop_TextYAlignment("TextYAlignment", "Text", &TextBox::getYAlignment, &TextBox::setYAlignment);
static Reflection::PropDescriptor<TextBox, G3D::Color3> prop_TextStrokeColor3("TextStrokeColor3", "Text", &TextBox::getTextStrokeColor3, &TextBox::setTextStrokeColor3);
static Reflection::PropDescriptor<TextBox, float> prop_TextStrokeTransparency("TextStrokeTransparency", "Text", &TextBox::getTextStrokeTransparency, &TextBox::setTextStrokeTransparency);

	// STUB: PLAYER 0x006be9a0
	// STUB: STUDIO 0x00836eb0
	void TextBox::setText(std::string value)
	{
		if (value.size() > ContentFilter::MAX_CONTENT_FILTER_SIZE)
			value = value.substr(0, ContentFilter::MAX_CONTENT_FILTER_SIZE);
		if (!ProfanityFilter::ContainsProfanity(value) || getRobloxLocked())
		{
			if (text != value)
			{
				text = value;
				filterState = 0;
				raisePropertyChanged(prop_Text);
				raisePropertyChanged(prop_TextBounds);
				raisePropertyChanged(prop_TextFits);
			}
		}
	}

	// STUB: PLAYER 0x006be9d0
	// STUB: STUDIO 0x00836ee0
	void TextBox::setFontSize(TextService::FontSize value)
	{
		if (fontSize != value)
		{
			fontSize = value;
			raisePropertyChanged(prop_FontSize);
			raisePropertyChanged(prop_TextBounds);
		}
	}

	// STUB: PLAYER 0x006be9e0
	// STUB: STUDIO 0x00836ef0
	void TextBox::setFont(TextService::Font value)
	{
		if (font != value)
		{
			font = value;
			raisePropertyChanged(prop_Font);
			raisePropertyChanged(prop_TextBounds);
		}
	}

	// STUB: PLAYER 0x006be9f0
	// STUB: STUDIO 0x00836f00
	void TextBox::setTextColor(BrickColor value)
	{
		setTextColor3(value.color3());
	}

	// STUB: PLAYER 0x006bea20
	// STUB: STUDIO 0x00836f30
	void TextBox::setTextColor3(G3D::Color3 value)
	{
		if (textColor != value)
		{
			textColor = value;
			raisePropertyChanged(prop_TextColor);
			raisePropertyChanged(prop_TextColor3);
		}
	}

	// STUB: PLAYER 0x006bea40
	// STUB: STUDIO 0x00836f50
	void TextBox::setTextTransparency(float value)
	{
		if (textTransparency != value)
		{
			textTransparency = value;
			raisePropertyChanged(prop_TextTransparency);
		}
	}

	// STUB: PLAYER 0x006bea80
	// STUB: STUDIO 0x00836f90
	void TextBox::setTextWrap(bool value)
	{
		if (textWrap != value)
		{
			textWrap = value;
			raisePropertyChanged(prop_TextWrapped);
			raisePropertyChanged(prop_TextBounds);
			raisePropertyChanged(prop_TextFits);
		}
	}

	// STUB: PLAYER 0x006bea90
	// STUB: STUDIO 0x00836fa0
	void TextBox::setTextScale(bool value)
	{
		if (textScale != value)
		{
			textScale = value;
			raisePropertyChanged(prop_TextScaled);
			if (value)
			{
				setTextWrap(value);
			}
			else
			{
				raisePropertyChanged(prop_TextBounds);
				raisePropertyChanged(prop_TextFits);
			}
		}
	}

	// STUB: PLAYER 0x006beaa0
	// STUB: STUDIO 0x006ede50
	void TextBox::setXAlignment(TextService::XAlignment value)
	{
		if (xAlignment != value)
		{
			xAlignment = value;
			raisePropertyChanged(prop_TextXAlignment);
			raisePropertyChanged(prop_TextBounds);
			raisePropertyChanged(prop_TextFits);
		}
	}

	// STUB: PLAYER 0x006beab0
	// STUB: STUDIO 0x00836fb0
	void TextBox::setYAlignment(TextService::YAlignment value)
	{
		if (yAlignment != value)
		{
			yAlignment = value;
			raisePropertyChanged(prop_TextYAlignment);
			raisePropertyChanged(prop_TextBounds);
			raisePropertyChanged(prop_TextFits);
		}
	}

	// STUB: PLAYER 0x006bea60
	// STUB: STUDIO 0x00836f70
	void TextBox::setTextStrokeColor3(G3D::Color3 value)
	{
		if (textStrokeColor != value)
		{
			textStrokeColor = value;
			raisePropertyChanged(prop_TextStrokeColor3);
		}
	}

	// STUB: PLAYER 0x006bea50
	// STUB: STUDIO 0x00836f60
	void TextBox::setTextStrokeTransparency(float value)
	{
		if (textStrokeTransparency != value)
		{
			textStrokeTransparency = value;
			raisePropertyChanged(prop_TextStrokeTransparency);
		}
	}

}
