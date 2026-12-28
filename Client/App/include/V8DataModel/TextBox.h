/* TextBox.h -- October 2013. The March 2016 class; 2013 bytes decide what stays (wave 25). */
#pragma once
#include "Util/G3DCore.h"
#include "V8Tree/Instance.h"
#include "V8Tree/Service.h"
#include "Util/BrickColor.h"

#include "V8DataModel/GuiObject.h"
#include "V8DataModel/GuiText.h"
#include "rbx/rbxTime.h"
#include "Util/HeartbeatInstance.h"
#include "Util/KeyCode.h"

namespace RBX
{
	extern const char* const sTextBox;

	class TextBox
		: public DescribedCreatable<TextBox, GuiObject, sTextBox>
		, public GuiTextMixin
		, public HeartbeatInstance
	{
	private:
		typedef DescribedCreatable<TextBox, GuiObject, sTextBox> Super;
		bool shouldCaptureFocus;
		bool iAmFocus;
		bool showingCursor;
		bool clearTextOnFocus;
		std::string bufferedText;
		RBX::Time lastSwap;
		bool shouldFocusFromInput;

		int cursorPos; // this represents the character the cursor should be drawn after
		
		struct RepeatKeyState
		{
			enum KeyType
			{
				TYPE_BACKSPACE,
				TYPE_DELETE,
				TYPE_PASTE,
				TYPE_CHARACTER,
				TYPE_LEFTARROW,
				TYPE_RIGHTARROW
			};
			KeyType keyType;
			RBX::KeyCode keyCode;
			char character;

			enum RepeatState
			{
				STATE_NONE,
				STATE_DEPRESSED, 
				STATE_REPEATING
			};
			double stateWallTime;
			RepeatState state;
			RepeatKeyState()
				:state(STATE_NONE)
			{}
		};


		RepeatKeyState repeatKeyState;
		bool multiLine;

		void doKey(RepeatKeyState::KeyType keyType, std::string key);
		void doKey(RepeatKeyState::KeyType keyType, char key);

		void keyUp(RepeatKeyState::KeyType keyType, RBX::KeyCode keyCode, char key);
		void keyDown(RepeatKeyState::KeyType keyType, RBX::KeyCode keyCode, char key);
		void textInput(RepeatKeyState::KeyType keyType, std::string textInput);

		int getCursorPos(RBX::Vector2 mousePos);

		//- void gainFocus(const UIEvent& uiEvent);
        //- void setFocusLost(bool enterPressed, const UIEvent& uiEvent);

		std::string getTextWithCursor();
		std::string getTextWithBlankCursor();
        
        //- bool isPasteCommand(const UIEvent& uiEvent);

		//- void selectionToggled(const UIEvent& uiEvent);
        
        rbx::signals::scoped_connection textBoxFinishedEditingConnection;

		////////////////////////////////////////////////////////////////////////////////////
		// 
		// IRenderable
		/*override*/ void render2d(Adorn* adorn);

		////////////////////////////////////////////////////////////////////////////////////
		// 
		// HeartbeatInstance
		/*override*/ void onHeartbeat(const Heartbeat& uiEvent);

		////////////////////////////////////////////////////////////////////////////////////
		// 
		// Instance
		/*override*/ void onServiceProvider(ServiceProvider* oldProvider, ServiceProvider* newProvider);

		/*override*/ void onAncestorChanged(const AncestorChanged& uiEvent);

	protected:
		////////////////////////////////////////////////////////////////////////////////////
		// 
		// GuiObject
//- /*override*/ GuiResponse processTextInputEvent(const UIEvent& uiEvent);
		//- /*override*/ GuiResponse processKeyEvent(const UIEvent& uiEvent);
//- /*override*/ GuiResponse processGamepadEvent(const UIEvent& uiEvent);
		//- /*override*/ GuiResponse processMouseEvent(const UIEvent& uiEvent);
//- /*override*/ GuiResponse processTouchEvent(const UIEvent& uiEvent);
		//- /*override*/ GuiResponse preProcessMouseEvent(const UIEvent& uiEvent);

	public:
		TextBox();
    
		std::string getBufferedText() const { return bufferedText; }
		void setBufferedText(std::string value, int newCursorPosition);

		bool getMultiLine() const { return multiLine; }
		void setMultiLine(bool value);

		bool getClearTextOnFocus() const { return clearTextOnFocus; }
		void setClearTextOnFocus(bool value);

		rbx::signal<void(bool, const shared_ptr<Instance>)> focusLostSignal;
		rbx::signal<void()> focusGainedSignal;

		void captureFocus();
		//- void externalReleaseFocus(const char* externalReleaseText, bool enterPressed, const UIEvent& uiEvent);
		void releaseFocusLua();
		//- void releaseFocus(bool enterPressed, const UIEvent& uiEvent, Instance* contextLocalCharacter=NULL );
		bool getFocused();

		void onPropertyChanged(const Reflection::PropertyDescriptor& descriptor);

		////////////////////////////////////////////////////////////////////////////////////
		// 
		// GuiObject
//- /*override*/ GuiResponse process(const UIEvent& uiEvent);
		//- /*override*/ GuiResponse preProcess(const UIEvent& uiEvent);

//- DECLARE_GUI_TEXT_MIXIN();

	public:	// 2013 has these too
		G3D::Vector2 getTextBounds() const;
		bool getTextFits() const;
		void setText(std::string value);
		void setFontSize(TextService::FontSize value);
		void setFont(TextService::Font value);
		void setTextColor(BrickColor value);
		void setTextColor3(G3D::Color3 value);
		void setTextTransparency(float value);
		void setTextWrap(bool value);
		void setTextScale(bool value);
		void setXAlignment(TextService::XAlignment value);
		void setYAlignment(TextService::YAlignment value);
		void setTextStrokeColor3(G3D::Color3 value);
		void setTextStrokeTransparency(float value);
	};

}

// Template copies 2013 emitted for this class (kept from the earlier waves).
// clang-format off
// TEMPLATE: PLAYER 0x006c7120
// ??1?$FactoryProduct@VTextBox@RBX@@VGuiObject@2@$E?sTextBox@2@3QBDBVInstance@2@@RBX@@MAE@XZ
// TEMPLATE: PLAYER 0x006c7150
// ??_G?$FactoryProduct@VTextBox@RBX@@VGuiObject@2@$E?sTextBox@2@3QBDBVInstance@2@@RBX@@MAEPAXI@Z
// TEMPLATE: PLAYER 0x006c71a0
// ?classDescriptor@?$Described@VTextBox@RBX@@$E?sTextBox@2@3QBDBV?$FactoryProduct@VTextBox@RBX@@VGuiObject@2@$E?sTextBox@2@3QBDBVInstance@2@@2@$0BL@$0A@@Reflection@RBX@@SAAAVClassDescriptor@23@XZ
// clang-format on
