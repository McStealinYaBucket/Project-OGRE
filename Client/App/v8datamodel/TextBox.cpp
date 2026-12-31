/* TextBox.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
#include "stdafx.h"

#include "V8DataModel/TextBox.h"
#include "V8Datamodel/UserInputService.h"
//- #include "v8datamodel/ScrollingFrame.h"
#include "v8datamodel/GuiService.h"
#include "Util/UserInputBase.h"
#include "V8DataModel/RunService.h"
#include "GfxBase/Typesetter.h"
#include "V8DataModel/DataModel.h"
#include "Humanoid/Humanoid.h"
#include "Network/Players.h"
#include "v8datamodel/Workspace.h"
#include "Util/UIEvent.h"
#include "decomp.h"
#include "Gui/ProfanityFilter.h"
#include "V8DataModel/ContentFilter.h"
#include "Util/BrickColor.h"
#include "V8DataModel/TextService.h"
#include "decomp.h"


// Reflection descriptors, from the 2013 initializers
namespace RBX {
static Reflection::PropDescriptor<TextBox, bool> prop_MultiLine("MultiLine", "Data", &TextBox::getMultiLine, &TextBox::setMultiLine);
static Reflection::PropDescriptor<TextBox, bool> prop_ClearTextOnFocus("ClearTextOnFocus", "Data", &TextBox::getClearTextOnFocus, &TextBox::setClearTextOnFocus);
static Reflection::BoundFuncDesc<TextBox, void()> func_CaptureFocus(&TextBox::captureFocus, "CaptureFocus", Security::RobloxScript);
static Reflection::PropDescriptor<TextBox, G3D::Vector2> prop_TextBounds("TextBounds", "Text", &TextBox::getTextBounds, NULL, Reflection::PropertyDescriptor::UI);
static Reflection::PropDescriptor<TextBox, bool> prop_TextFits("TextFits", "Text", &TextBox::getTextFits, NULL, Reflection::PropertyDescriptor::UI);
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
}


#define CURSOR_BLINK_RATE_SECONDS 0.3f

//todo: when SDL is on, remove all repeat key junk

namespace RBX
{

	const char* const sTextBox = "TextBox";
    

	
	//- IMPLEMENT_GUI_TEXT_MIXIN(TextBox);
    
//- TextBox::TextBox()
//- {
//- STUB(0x7d0002ff);
//- }
	// FUNCTION: PLAYER 0x006c4940
// FUNCTION: STUDIO 0x008373e0
void TextBox::setMultiLine(bool value)
	{
		if(value != multiLine)
		{
			multiLine = value;
			raisePropertyChanged(prop_MultiLine);
		}
	}
	// FUNCTION: PLAYER 0x006c4970
// FUNCTION: STUDIO 0x00837410
void TextBox::setClearTextOnFocus(bool value)
	{
		if(value != clearTextOnFocus)
		{
			clearTextOnFocus = value;
			raisePropertyChanged(prop_ClearTextOnFocus);
		}
	}
	// STUB: PLAYER 0x006c6530
	// STUB: STUDIO 0x00839ce0
	void TextBox::onServiceProvider(ServiceProvider* oldProvider, ServiceProvider* newProvider)
	{
	STUB(0x7d000057);
}
	
	void TextBox::onAncestorChanged(const AncestorChanged& uiEvent)
	{
	STUB(0x7d000152);
}

    // STUB: PLAYER 0x006c6af0
    // STUB: STUDIO 0x0083a3c0
    int TextBox::getCursorPos(RBX::Vector2 mousePos)
	{
	STUB(0x7d000056);
	return int();
}

	void TextBox::setBufferedText(std::string value, int newCursorPosition)
	{
		
	}
    
	// STUB: PLAYER 0x006c6c90
// STUB: STUDIO 0x0083a560
void TextBox::captureFocus()
	{
	STUB(0x7d000055);
}


	// STUB: PLAYER 0x006c49a0
	// STUB: STUDIO 0x00837440
	void TextBox::onPropertyChanged(const Reflection::PropertyDescriptor& descriptor)
	{
		if (descriptor == prop_Text && strcmp(getText().c_str(), bufferedText.c_str()))
		{
            bufferedText = getText();
		}

		Super::onPropertyChanged(descriptor);
	}


    void TextBox::releaseFocusLua()
	{
	STUB(0x7d00014f);
}

	bool TextBox::getFocused()
	{
		{
			StandardOut::singleton()->printf(MESSAGE_ERROR, "TextBox:IsFocused() is not yet enabled!");
			return false;
		}
		return iAmFocus;
	}
    
	//- void TextBox::releaseFocus(bool enterPressed, const UIEvent& uiEvent, Instance* contextLocalCharacter)
//- {
//- STUB(0x7d00029c);
//- }
    
    //- void TextBox::setFocusLost(bool enterPressed, const UIEvent& uiEvent)
//- {
//- STUB(0x7d00029b);
//- }
    
	void TextBox::onHeartbeat(const Heartbeat& uiEvent)
	{
		if(iAmFocus)
		{
			switch(repeatKeyState.state)
			{
				case RepeatKeyState::STATE_NONE:
					break;
				case RepeatKeyState::STATE_DEPRESSED:
					if(repeatKeyState.stateWallTime + 0.5 < uiEvent.wallTime && !UserInputService::IsUsingNewKeyboardEvents())
					{
						//We've waited half a second, start repeating
						doKey(repeatKeyState.keyType, repeatKeyState.character);
						repeatKeyState.state = RepeatKeyState::STATE_REPEATING;
						repeatKeyState.stateWallTime = uiEvent.wallTime;
					}
					break;
				case RepeatKeyState::STATE_REPEATING:
					if (!UserInputService::IsUsingNewKeyboardEvents())
					{
						while(repeatKeyState.stateWallTime + (1/20.0) < uiEvent.wallTime)
						{
							doKey(repeatKeyState.keyType, repeatKeyState.character);
							repeatKeyState.stateWallTime += 1/20.0;
						}
					}
					break;
			}
		}
	}

	void TextBox::doKey(RepeatKeyState::KeyType keyType, char key)
	{
		doKey(keyType, std::string(1, key));
	}
    void TextBox::doKey(RepeatKeyState::KeyType keyType, std::string key)
	{
	STUB(0x7d00014e);
}

	void TextBox::keyUp(RepeatKeyState::KeyType keyType, RBX::KeyCode keyCode, char key)
	{
		if( repeatKeyState.state == RepeatKeyState::STATE_DEPRESSED || (repeatKeyState.state == RepeatKeyState::STATE_REPEATING && !UserInputService::IsUsingNewKeyboardEvents()) )
			if(keyType == repeatKeyState.keyType && keyCode == repeatKeyState.keyCode) //if last key pressed was ours, stop it from repeating further
				repeatKeyState.state = RepeatKeyState::STATE_NONE;
	}

	void TextBox::textInput(RepeatKeyState::KeyType keyType, std::string textInput)
	{
		if (UserInputService::IsUsingNewKeyboardEvents() && iAmFocus)
		{
			doKey(keyType, textInput);
		}
	}

	void TextBox::keyDown(RepeatKeyState::KeyType keyType, RBX::KeyCode keyCode, char key)
	{
		if(repeatKeyState.state == RepeatKeyState::STATE_NONE || repeatKeyState.state == RepeatKeyState::STATE_DEPRESSED)
		{
			doKey(keyType, key);
            
			repeatKeyState.keyCode = keyCode;
			repeatKeyState.keyType = keyType;
			repeatKeyState.character = key;
			if(keyType != RepeatKeyState::TYPE_PASTE) // we don't repeat paste commands
				repeatKeyState.state = RepeatKeyState::STATE_DEPRESSED;
			if(RunService* runService = ServiceProvider::find<RunService>(this))
				repeatKeyState.stateWallTime = runService->wallTime();
		}
		else
		{
			//We are repeating, so ignore the new key press
		}
	}
	//- GuiResponse TextBox::processTextInputEvent(const UIEvent& uiEvent)
//- {
//- STUB(0x7d000299);
//- }
	//- GuiResponse TextBox::processKeyEvent(const UIEvent& uiEvent)
//- {
//- STUB(0x7d000298);
//- }
        
    //- bool TextBox::isPasteCommand(const UIEvent& uiEvent)
//- {
//- STUB(0x7d000297);
//- }




































































































































































































    
	// STUB: PLAYER 0x006c5120
	// STUB: STUDIO 0x00837e40
	std::string TextBox::getTextWithCursor()
	{
		RBXASSERT(cursorPos >= 0);
        
		// make sure we are in range
		cursorPos = std::min<int>(std::max<int>(0, cursorPos), bufferedText.length());
        
		std::string textWithCursor = bufferedText;
        textWithCursor.insert(cursorPos,"\1");
		return textWithCursor;
	}
	// STUB: PLAYER 0x006c5200
	// STUB: STUDIO 0x00837f40
	std::string TextBox::getTextWithBlankCursor()
	{
		RBXASSERT(cursorPos >= 0);
        
		// make sure we are in range
		cursorPos = std::min<int>(std::max<int>(0, cursorPos), bufferedText.length());
        
		std::string textWithCursor = bufferedText;
        
		return textWithCursor;
	}
	
	// STUB: PLAYER 0x006c52b0
	// STUB: STUDIO 0x00838030
	void TextBox::render2d(Adorn* adorn)
	{
	std::string shown;
	if (iAmFocus)
	{
		const RBX::Time now = RBX::Time::nowFast();
		if ((now - lastSwap).seconds() > 0.5)
		{
			showingCursor = !showingCursor;
			lastSwap = now;
		}
		shown = showingCursor ? getTextWithCursor() : getTextWithBlankCursor();
	}
	else
		shown = getText();

	render2dTextImpl(adorn, getRenderBackgroundColor4(), shown, font, fontSize, G3D::Color4(textColor, G3D::clamp(1.0f - textTransparency, 0.0f, 1.0f)),
		G3D::Color4(textStrokeColor, G3D::clamp(1.0f - textStrokeTransparency, 0.0f, 1.0f)), textWrap, textScale, xAlignment, yAlignment);
	renderSelectionBox(adorn);
}
}

// Ours only (not in the 2016 file)
namespace RBX {
// FUNCTION: PLAYER 0x006c45f0
// FUNCTION: STUDIO 0x00837090
//- bool TextBox::getMultiLine() const
//- {
//- STUB(0x837090);
//- return bool();
//- }

// FUNCTION: PLAYER 0x006c4600
// FUNCTION: STUDIO 0x008370a0
//- bool TextBox::getClearTextOnFocus() const
//- {
//- STUB(0x8370a0);
//- return bool();
//- }

// FUNCTION: PLAYER 0x006c6620
// FUNCTION: STUDIO 0x00839ef0
G3D::Vector2 TextBox::getTextBounds() const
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

// FUNCTION: PLAYER 0x006c69a0
// FUNCTION: STUDIO 0x0083a270
bool TextBox::getTextFits() const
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

// FUNCTION: PLAYER 0x006be9a0
	// FUNCTION: STUDIO 0x00836eb0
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

// FUNCTION: PLAYER 0x006be9d0
	// FUNCTION: STUDIO 0x00836ee0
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

// FUNCTION: PLAYER 0x006be9f0
	// FUNCTION: STUDIO 0x00836f00
	void TextBox::setTextColor(BrickColor value)
	{
		setTextColor3(value.color3());
	}

// FUNCTION: PLAYER 0x006bea20
	// FUNCTION: STUDIO 0x00836f30
	void TextBox::setTextColor3(G3D::Color3 value)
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
	void TextBox::setTextTransparency(float value)
	{
		if (textTransparency != value)
		{
			textTransparency = value;
			raisePropertyChanged(prop_TextTransparency);
		}
	}

// FUNCTION: PLAYER 0x006bea80
	// FUNCTION: STUDIO 0x00836f90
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

// FUNCTION: PLAYER 0x006bea90
	// FUNCTION: STUDIO 0x00836fa0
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

// FUNCTION: PLAYER 0x006bea60
	// FUNCTION: STUDIO 0x00836f70
	void TextBox::setTextStrokeColor3(G3D::Color3 value)
	{
		if (textStrokeColor != value)
		{
			textStrokeColor = value;
			raisePropertyChanged(prop_TextStrokeColor3);
		}
	}

// FUNCTION: PLAYER 0x006bea50
	// FUNCTION: STUDIO 0x00836f60
	void TextBox::setTextStrokeTransparency(float value)
	{
		if (textStrokeTransparency != value)
		{
			textStrokeTransparency = value;
			raisePropertyChanged(prop_TextStrokeTransparency);
		}
	}
}
