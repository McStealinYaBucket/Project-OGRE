/* V8DataModel/UserInputService.h -- October 2013 STUB (minimal, unblocks DataModel).
   Evidence: ServiceProvider::create<UserInputService> from DataModel::initializeContents
     0x2D3336 (created in initializeContents.); "UserInputService" string in both 2013 PEs.
   Functionality + Service base carried from March 2016 conventions.
   TODO: full decompile.
   Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8datamodel/UserInputService.h */

#pragma once
#include "Util/ContentId.h"
#include "Util/IStepped.h"

#include "V8Tree/Instance.h"
#include "decomp.h"
#include "V8Tree/Service.h"
#include "V8DataModel/InputObject.h"
#include "Util/G3DCore.h"
#include "Util/NormalId.h"

namespace RBX {

	extern const char* const sUserInputService;

	class UserInputService
		: public DescribedCreatable<UserInputService, Instance, sUserInputService>
		, public Service
		, public IStepped
	{
	public:
		bool getLocalCharacterClickToWalkEnabled() const;	// STUDIO 0x0083c630, not written
		enum SwipeDirection
		{
			DIRECTION_RIGHT = 0,
			DIRECTION_LEFT = 1,
			DIRECTION_UP = 2,
			DIRECTION_DOWN = 3,
		};

		UserInputService();

		/*override*/ void onStepped(const Stepped& event);	// STUDIO vftable+0x60

		// iOS name and type; stores the bool at +0x80 (PLAYER 0x0069ff10).
		void setProcessToolCommandsSeparately(bool value);
	public:
		// Named from the reflection descriptors that bind them (offsets from the 2013 getters).
		char unk_70[0x8];
		bool touchEnabled;						// +0x78
		bool keyboardEnabled;					// +0x79
		bool mouseEnabled;						// +0x7a
		bool gamepadEnabled;					// +0x7b
		bool modalEnabled;						// +0x7c
		char unk_7d;
		bool localCharacterClickToWalkEnabled;	// +0x7e
		char unk_7f;
		bool processToolCommandsSeparately;		// +0x80
		char unk_81[0x17];
		int wrapMode;							// +0x98 WrapMode (UserInput's message handler 0x00489140)
		bool keyState[0x200];					// +0x9c by KeyCode (DataModel::processEvent reads the Ctrl keys at 0x1cd, 0x1ce)
		char unk_29c[4];
		rbx::signal<void (G3D::Vector2)> tapGestureEvent;	// +0x2a0
		rbx::signal<void (float, float)> pinchGestureEvent;	// +0x2a4
		rbx::signal<void (RBX::UserInputService::SwipeDirection)> swipeGestureEvent;	// +0x2a8
		rbx::signal<void (G3D::Vector2)> longPressGestureEvent;	// +0x2ac
		rbx::signal<void (float, float)> rotateGestureEvent;	// +0x2b0
		rbx::signal<void (RBX::InputObject)> getTouchBeganEvent;	// +0x2b4
		rbx::signal<void (RBX::InputObject)> getTouchEndedEvent;	// +0x2b8
		rbx::signal<void (RBX::InputObject)> getTouchChangedEvent;	// +0x2bc
		char unk_2c0[0x10];

	public:
		bool getTouchEnabled() const;
		bool getKeyboardEnabled() const;
		bool getMouseEnabled() const;
		bool getGamepadEnabled() const;
		bool getModalEnabled() const;
		void setModalEnabled(bool value);
	public:	// --- 2016 members 2013 code calls (wave 25; no data, no new virtual slots) ---
		typedef std::vector< shared_ptr<InputObject> > InputObjectVector;
		typedef enum {	
			WRAP_AUTO = 0,
			WRAP_CENTER,
			WRAP_HYBRID,
			WRAP_NONEANDCENTER,
			WRAP_NONE
			} WrapMode;
		typedef enum
			{
			MOUSETYPE_DEFAULT = 0,
			MOUSETYPE_LOCKCENTER,
			MOUSETYPE_LOCKCURRENT
			} MouseType;
		typedef enum
			{
			OVERRIDE_BEHAVIOR_NONE = 0,
			OVERRIDE_BEHAVIOR_FORCESHOW,
			OVERRIDE_BEHAVIOR_FORCEHIDE
			} OverrideMouseIconBehavior;
		typedef enum
			{
			GESTURE_TAP = 0,
			GESTURE_LONGPRESS,
			GESTURE_SWIPE,
			GESTURE_PINCH,
			GESTURE_ROTATE,
			GESTURE_PAN,
			GESTURE_NONE
			} Gesture;
		enum UserCFrame
			{
			USERCFRAME_HEAD,
			USERCFRAME_LEFTHAND,
			USERCFRAME_RIGHTHAND,
			USERCFRAME_COUNT
			};
		typedef std::vector< std::pair<shared_ptr<InputObject>, void*> > EventsVector;
		typedef std::vector< std::pair<UserInputService::Gesture, std::pair<shared_ptr<RBX::Reflection::ValueArray>,shared_ptr<const Reflection::Tuple> > > > GestureEventsVector;
		typedef std::vector< std::pair<shared_ptr<std::string>, bool> > TextBoxEventsVector;
		void processMotionEvents();
		void processToolEvents();
		void processCameraInternal();
		void processTextboxInternal();
		void processKeyboardEvents();
		RBX::ModCode getCurrentModKey();
		void clearKeyStateInternal();
		void setKeyStateInternal(RBX::KeyCode keyCode, ModCode modCode, char modifiedKey, bool isDown);
		//- void fireLegacyMouseEvent(const UIEvent& uiEvent, void* nativeInputObject, bool fireImmediately = false);
		//- void signalInputEventOnService(const UIEvent& uiEvent, const InputObject::UserInputState& inputState, bool processedEvent, bool menuIsOpen);
		void processInputVector(EventsVector& eventVector, const InputObject::UserInputState& inputState);
		bool inputVectorHasInputPair(const std::pair<shared_ptr<InputObject>, void*>& eventPair, const EventsVector& vectorToCheck);
		bool eraseInputTypeFromInputVector(const InputObject::UserInputType inputType, EventsVector& vectorToEraseFrom);
		void eraseInputPairFromInputVector(const std::pair<shared_ptr<InputObject>, void*>& eventPair, EventsVector& vectorToCheck);
		void processGestures();
		void fireGestureEvent(const UserInputService::Gesture gesture, const shared_ptr<const RBX::Reflection::ValueArray>& touchPositions, const shared_ptr<const Reflection::Tuple>& args, const bool wasSunk = false);
		void processInputObjects();
		//- static void moveLocalCharacterInternal(weak_ptr<DataModel> weakDataModel, Vector2 walkDir, float walkDelta);
		//- static void setLocalHumanoidJump(weak_ptr<DataModel> weakDataModel, bool isJump);
		//- void doDataModelProcessInput(DataModel* dataModel, const UIEvent& uiEvent, void* nativeInputObject, const InputObject::UserInputState& inputState);
		//- void dataModelProcessInput(const UIEvent& uiEvent, void* nativeInputObject, const InputObject::UserInputState& inputState);
		//- void updateLastInputType(const UIEvent& uiEvent);
		//- void updateCurrentMousePosition(const UIEvent& uiEvent);
		void cleanupCurrentTouches();
		typedef enum
			{
			PLATFORM_WINDOWS = 0,
			PLATFORM_OSX,
			PLATFORM_IOS,
			PLATFORM_ANDROID,
			PLATFORM_XBOXONE,
			PLATFORM_PS4,
			PLATFORM_PS3,
			PLATFORM_XBOX360,
			PLATFORM_WIIU,
			PLATFORM_NX,
			PLATFORM_OUYA,
			PLATFORM_ANDROIDTV,
			PLATFORM_CHROMECAST,
			PLATFORM_LINUX,
			PLATFORM_STEAMOS,
			PLATFORM_WEBOS,
			PLATFORM_DOS,
			PLATFORM_BEOS,
			PLATFORM_UWP,
			PLATFORM_NONE
			} Platform;
		static bool IsUsingNewKeyboardEvents();
		InputObjectVector getCurrentTouches() {
	STUB(0x7d00006e);
	return InputObjectVector();
}
		shared_ptr<Instance> getAcceleration();
		shared_ptr<const Reflection::Tuple> getRotation();
		shared_ptr<Instance> getGravity();
		void fireAccelerationEvent(const RBX::Vector3& newAcceleration);
		void fireRotationEvent(const RBX::Vector3& newRotation, const RBX::Vector4& quaternion);
		void fireGravityEvent(const RBX::Vector3& newGravity);
		void onRenderStep();
		void setMouseWrapMode(WrapMode set) { wrapMode = set; }
		WrapMode getMouseWrapMode() const;
		shared_ptr<InputObject> getCurrentMousePosition() const {
	STUB(0x7d00006c);
	return shared_ptr<InputObject>();
}
		void setCurrentMousePosition(shared_ptr<InputObject> value) {
	STUB(0x7d00006b);
}
		bool isMouseOverGui();
		ContentId getDefaultMouseCursor(bool hoverOverActive, bool relativePathNoExtension = false);
		TextureId getCurrentMouseIcon();
		void pushMouseIcon(TextureId newMouseIcon);
		void popMouseIcon();
		void popMouseIcon(TextureId mouseIconToRemove);
		void setMouseIconEnabled(bool enabled);
		bool getMouseIconEnabled() const {
	STUB(0x7d00006a);
	return bool();
}
		void setMouseType(MouseType value);
		MouseType getMouseType() const {
	STUB(0x7d000069);
	return MouseType();
}
		void setOverrideMouseIconBehavior(OverrideMouseIconBehavior value) {
	STUB(0x7d000068);
}
		OverrideMouseIconBehavior getOverrideMouseIconBehavior() const {
	STUB(0x7d000067);
	return OverrideMouseIconBehavior();
}
		void setLastDownGuiObject(weak_ptr<GuiObject> object, InputObject::UserInputType type);
		weak_ptr<GuiObject> getLastDownGuiObject(InputObject::UserInputType type);
		static char getModifiedKey(RBX::KeyCode key, RBX::ModCode mod);
		void setKeyState(RBX::KeyCode keyCode, ModCode m, char key, bool isDown);
		bool isKeyDown(RBX::KeyCode keyCode);
		bool isCapsLocked();
		void resetKeyState();
		shared_ptr<const Reflection::ValueArray> getKeyboardState();
		//- Vector2 getKeyboardGuiSelectionDirection(const UIEvent& uiEvent);
		bool isCtrlDown() { return isKeyDown(SDLK_LCTRL) || isKeyDown(SDLK_RCTRL); }
		bool isShiftDown() { return isKeyDown(SDLK_LSHIFT) || isKeyDown(SDLK_RSHIFT); }
		bool isAltDown() { return isKeyDown(SDLK_LALT) || isKeyDown(SDLK_RALT); }
		void safeFireGamepadConnected(InputObject::UserInputType gamepadType);
		void safeFireGamepadDisconnected(InputObject::UserInputType gamepadType);
		void setConnectedGamepad(InputObject::UserInputType gamepadType, bool isConnected);
		bool getGamepadConnected(InputObject::UserInputType gamepadType);
		shared_ptr<const Reflection::ValueArray> getConnectedGamepads();
		void setSupportedGamepadKeyCodes(InputObject::UserInputType gamepadType, shared_ptr<const Reflection::ValueArray> newSupportedGamepadKeyCodes);
		shared_ptr<const Reflection::ValueArray> getSupportedGamepadKeyCodes(InputObject::UserInputType gamepadType);
		bool gamepadSupports(InputObject::UserInputType gamepadType, RBX::KeyCode keyCode);
		shared_ptr<const Reflection::ValueArray> getGamepadState(InputObject::UserInputType gamepadType);
		shared_ptr<const Reflection::ValueArray> getNavigationGamepads();
		bool isNavigationGamepad(InputObject::UserInputType gamepadType);
		void setNavigationGamepad(InputObject::UserInputType gamepadType, bool enabled);
		void onServiceProvider(ServiceProvider* oldProvider, ServiceProvider* newProvider);
		//- void dangerousFireInputEvent(const UIEvent& uiEvent, void* nativeInputObject);
		//- void fireInputEvent(const UIEvent& uiEvent, void* nativeInputObject, bool processed = false);
		void addGestureEventToProcess(const UserInputService::Gesture gesture, shared_ptr<RBX::Reflection::ValueArray>& touchPositions, shared_ptr<Reflection::Tuple>& args);
		bool getAccelerometerEnabled() const;
		bool getGyroscopeEnabled() const;
		void setTouchEnabled(bool value);
		void setKeyboardEnabled(bool value);
		void setMouseEnabled(bool value);
		void setGamepadEnabled(bool value);
		void setAccelerometerEnabled(bool value);
		void setGyroscopeEnabled(bool value);
		static Platform getPlatform();
		Platform getPlatformLua() { return getPlatform(); }
		static bool isTenFootInterface();
		bool getStudioEmulatingMobileEnabled();
		void setStudioEmulatingMobileEnabled(bool value);
		InputObject::UserInputType getLastInputType() {
	STUB(0x7d000066);
	return InputObject::UserInputType();
}
		void textboxDidFinishEditing(const char* text, bool shouldReturn);
		void textboxFocused(shared_ptr<Instance> textBox);
		void textboxFocusReleased(shared_ptr<Instance> textBox);
		shared_ptr<Instance> getFocusedTextBox();
		bool showStatsBasedOnInputString(const char* text);
		bool getLocalCharacterJumpEnabled() const;
		void setLocalCharacterJumpEnabled(bool value);
		std::string getPasteText();
		std::vector<RBX::ModCode> getCommandModCodes();
		void jumpLocalCharacterLua();
		void moveLocalCharacterLua(Vector2 walkDir, float maxWalkDelta);
		void moveLocalCharacter(RBX::Vector2 movementVector, float maxMovementDelta);
		void jumpLocalCharacter(bool jumpValue);
		void jumpOnceLocalCharacter(bool jumpValue);
		void rotateCameraLua(RBX::Vector2 mouseDelta);
		void rotateCamera(RBX::Vector2 mouseDelta);
		void wrapCamera(RBX::Vector2 mouseWrap);
		void zoomCameraLua(float zoom);
		void zoomCamera(float zoom);
		void mouseTrackCamera(RBX::Vector2 mouseDelta);
		//- void sendMouseEvent(const UIEvent& uiEvent, void* nativeEventObject);
		//- void processToolEvent(const UIEvent& uiEvent);
		void sendJumpRequestEvent();
		bool getVREnabled() const {
	STUB(0x7d000065);
	return bool();
}
		const CoordinateFrame& getUserHeadCFrame() const {
	STUB(0x7d000064);
	static CoordinateFrame value; return value;
}
		const CoordinateFrame& getUserCFrame(UserCFrame type) const {
	STUB(0x7d000063);
	static CoordinateFrame value; return value;
}
		CoordinateFrame getUserCFrameLua(UserCFrame type) {
	STUB(0x7d000062);
	return CoordinateFrame();
}
		void recenterUserHeadCFrame();
		Vector2 getInputWalkDirection() {
	STUB(0x7d000061);
	return Vector2();
}
		float getMaxInputWalkValue() {
	STUB(0x7d000060);
	return float();
}
		bool canUseMouseLockCenter() const;
		void setVREnabled(bool value);
		void setUserHeadCFrame(const CoordinateFrame& value);
		void setUserCFrame(UserCFrame type, const CoordinateFrame& value);
		bool checkAndClearRecenterUserHeadCFrameRequest();
	// --- end of 2016 members ---
	};

} // namespace RBX
