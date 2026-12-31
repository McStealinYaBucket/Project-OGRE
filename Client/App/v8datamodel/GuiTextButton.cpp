/* App/v8datamodel/GuiTextButton.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/GuiTextButton.h"
#include "Gui/Adorn.h"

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
#include "Network/Players.h"
#include "GfxBase/Typesetter.h"
#include "Gui/ProfanityFilter.h"
#include "V8DataModel/ContentFilter.h"
// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
#include "Util/BrickColor.h"
#include "V8DataModel/TextService.h"
namespace RBX {
static Reflection::PropDescriptor<GuiTextButton, G3D::Vector2> prop_TextBounds("TextBounds", "Text", &GuiTextButton::getTextBounds, NULL, Reflection::PropertyDescriptor::UI);
static Reflection::PropDescriptor<GuiTextButton, bool> prop_TextFits("TextFits", "Text", &GuiTextButton::getTextFits, NULL, Reflection::PropertyDescriptor::UI);

// FUNCTION: PLAYER 0x007a0f90
// FUNCTION: STUDIO 0x008b6790
G3D::Vector2 GuiTextButton::getTextBounds() const
{
	if (Network::Players::frontendProcessing(this, false))
	{
		if (TextService* textService = ServiceProvider::find<TextService>(this))
		{
			if (boost::shared_ptr<Typesetter> typesetter = textService->getTypesetter(font))
				return typesetter->measure(text, GuiObject::convertFontSize(fontSize), textWrap ? getRect2D().wh() : G3D::Vector2::zero(), 0);
		}
	}
	return G3D::Vector2::zero();
}

// FUNCTION: PLAYER 0x007a10d0
// FUNCTION: STUDIO 0x008b68d0
bool GuiTextButton::getTextFits() const
{
	if (Network::Players::frontendProcessing(this, false))
	{
		if (TextService* textService = ServiceProvider::find<TextService>(this))
		{
			if (boost::shared_ptr<Typesetter> typesetter = textService->getTypesetter(font))
			{
				bool fits = false;
				const G3D::Vector2 size = typesetter->measure(text, GuiObject::convertFontSize(fontSize), textWrap ? getRect2D().wh() : G3D::Vector2::zero(), reinterpret_cast<int>(&fits));
				return fits && getRect2D().width() > size.x;
			}
		}
	}
	return false;
}
}

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::PropDescriptor<GuiTextButton, std::string> prop_Text("Text", "Text", &GuiTextButton::getText, &GuiTextButton::setText);
static Reflection::EnumPropDescriptor<GuiTextButton, RBX::TextService::FontSize> prop_FontSize("FontSize", "Text", &GuiTextButton::getFontSize, &GuiTextButton::setFontSize);
static Reflection::EnumPropDescriptor<GuiTextButton, RBX::TextService::Font> prop_Font("Font", "Text", &GuiTextButton::getFont, &GuiTextButton::setFont);
static Reflection::PropDescriptor<GuiTextButton, RBX::BrickColor> prop_TextColor("TextColor", "Text", &GuiTextButton::getTextColor, &GuiTextButton::setTextColor, Reflection::PropertyDescriptor::LEGACY_SCRIPTING);
static Reflection::PropDescriptor<GuiTextButton, G3D::Color3> prop_TextColor3("TextColor3", "Text", &GuiTextButton::getTextColor3, &GuiTextButton::setTextColor3);
static Reflection::PropDescriptor<GuiTextButton, float> prop_TextTransparency("TextTransparency", "Text", &GuiTextButton::getTextTransparency, &GuiTextButton::setTextTransparency);
static Reflection::PropDescriptor<GuiTextButton, bool> prop_TextWrapped("TextWrapped", "Text", &GuiTextButton::getTextWrap, &GuiTextButton::setTextWrap);
static Reflection::PropDescriptor<GuiTextButton, bool> prop_TextWrap("TextWrap", "Text", &GuiTextButton::getTextWrap, &GuiTextButton::setTextWrap, Reflection::PropertyDescriptor::Attributes::deprecated(prop_TextWrapped, Reflection::PropertyDescriptor::UI));
static Reflection::PropDescriptor<GuiTextButton, bool> prop_TextScaled("TextScaled", "Text", &GuiTextButton::getTextScale, &GuiTextButton::setTextScale);
static Reflection::EnumPropDescriptor<GuiTextButton, RBX::TextService::XAlignment> prop_TextXAlignment("TextXAlignment", "Text", &GuiTextButton::getXAlignment, &GuiTextButton::setXAlignment);
static Reflection::EnumPropDescriptor<GuiTextButton, RBX::TextService::YAlignment> prop_TextYAlignment("TextYAlignment", "Text", &GuiTextButton::getYAlignment, &GuiTextButton::setYAlignment);
static Reflection::PropDescriptor<GuiTextButton, G3D::Color3> prop_TextStrokeColor3("TextStrokeColor3", "Text", &GuiTextButton::getTextStrokeColor3, &GuiTextButton::setTextStrokeColor3);
static Reflection::PropDescriptor<GuiTextButton, float> prop_TextStrokeTransparency("TextStrokeTransparency", "Text", &GuiTextButton::getTextStrokeTransparency, &GuiTextButton::setTextStrokeTransparency);

	// FUNCTION: PLAYER 0x006be9a0
	// FUNCTION: STUDIO 0x00836eb0
	void GuiTextButton::setText(std::string value)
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

	// FUNCTION: PLAYER 0x006be9d0
	// FUNCTION: STUDIO 0x00836ee0
	void GuiTextButton::setFontSize(TextService::FontSize value)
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
	void GuiTextButton::setFont(TextService::Font value)
	{
		if (font != value)
		{
			font = value;
			raisePropertyChanged(prop_Font);
			raisePropertyChanged(prop_TextBounds);
		}
	}

	// FUNCTION: PLAYER 0x006be9f0
	// FUNCTION: STUDIO 0x00836f00
	void GuiTextButton::setTextColor(BrickColor value)
	{
		setTextColor3(value.color3());
	}

	// FUNCTION: PLAYER 0x006bea20
	// FUNCTION: STUDIO 0x00836f30
	void GuiTextButton::setTextColor3(G3D::Color3 value)
	{
		if (textColor != value)
		{
			textColor = value;
			raisePropertyChanged(prop_TextColor);
			raisePropertyChanged(prop_TextColor3);
		}
	}

	// FUNCTION: PLAYER 0x006bea40
	// FUNCTION: STUDIO 0x00836f50
	void GuiTextButton::setTextTransparency(float value)
	{
		if (textTransparency != value)
		{
			textTransparency = value;
			raisePropertyChanged(prop_TextTransparency);
		}
	}

	// FUNCTION: PLAYER 0x006bea80
	// FUNCTION: STUDIO 0x00836f90
	void GuiTextButton::setTextWrap(bool value)
	{
		if (textWrap != value)
		{
			textWrap = value;
			raisePropertyChanged(prop_TextWrapped);
			raisePropertyChanged(prop_TextBounds);
			raisePropertyChanged(prop_TextFits);
		}
	}

	// FUNCTION: PLAYER 0x006bea90
	// FUNCTION: STUDIO 0x00836fa0
	void GuiTextButton::setTextScale(bool value)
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
	void GuiTextButton::setXAlignment(TextService::XAlignment value)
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
	void GuiTextButton::setYAlignment(TextService::YAlignment value)
	{
		if (yAlignment != value)
		{
			yAlignment = value;
			raisePropertyChanged(prop_TextYAlignment);
			raisePropertyChanged(prop_TextBounds);
			raisePropertyChanged(prop_TextFits);
		}
	}

	// FUNCTION: PLAYER 0x006bea60
	// FUNCTION: STUDIO 0x00836f70
	void GuiTextButton::setTextStrokeColor3(G3D::Color3 value)
	{
		if (textStrokeColor != value)
		{
			textStrokeColor = value;
			raisePropertyChanged(prop_TextStrokeColor3);
		}
	}

	// FUNCTION: PLAYER 0x006bea50
	// FUNCTION: STUDIO 0x00836f60
	void GuiTextButton::setTextStrokeTransparency(float value)
	{
		if (textStrokeTransparency != value)
		{
			textStrokeTransparency = value;
			raisePropertyChanged(prop_TextStrokeTransparency);
		}
	}

}

namespace RBX {

	// 2013 first asks the content filter about the text, as TextLabel does; ours has no filter.
	// STUB: STUDIO 0x008b6a20
	void GuiTextButton::render2d(Adorn* adorn)
	{
		G3D::Rect2D rect;
		render2dButtonImpl(adorn, rect);

		const float alpha = G3D::clamp(1.0f - textTransparency, 0.0f, 1.0f);
		render2dTextImpl(adorn, rect, getText(), font, fontSize, G3D::Color4(textColor, alpha),
			G3D::Color4(textStrokeColor, G3D::clamp(1.0f - textStrokeTransparency, 0.0f, 1.0f)), textWrap, textScale,
			xAlignment, yAlignment);
		renderSelectionBox(adorn);
	}

} // namespace RBX
