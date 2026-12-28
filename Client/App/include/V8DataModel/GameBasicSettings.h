/* V8DataModel/GameBasicSettings.h -- October 2013.
   "UserGameSettings", a GlobalBasicSettingsItem (RTTI .?AVGameBasicSettings@RBX@@ on
   FactoryProduct<GameBasicSettings, GlobalBasicSettings::Item, sGameBasicSettings>). Its code sits in
   GameSettings.obj, after GameSettings (PLAYER 0x006f61f0..0x006f9050); no 2013 __FILE__ names a
   GameBasicSettings file, so the class is written in v8datamodel/GameSettings.cpp.

   Layout from the ctor (PLAYER 0x006f8e70, STUDIO 0x00794e10; size 0x90 from create 0x0043b040).
   Member names from the property setters and their descriptors:
     +0x6c ControlMode      setter 0x006f6200 ("ControlMode")
     +0x70 SavedQualityLevel setter 0x006f6220
     +0x74 mouseLocked      setMouseLock 0x006f6240 (no signal)
     +0x78 VideoUploadPromptBehavior setter 0x006f6250
     +0x7c fullscreen       "Fullscreen" property: inline getFullScreen/setFullScreen (the /GL shell's
                            copies 0x004659c0/0x004659d0 are what the descriptor stores);
                            "InFullScreen" function: inFullScreen() 0x006f61f0, out of line
     +0x8c AllTutorialsDisabled setter 0x006f6270
   Which accessors are inline follows the ios 1029 symbols and the descriptor initializers
   (0x00a6fac0..0x00a6fe40): a getter the descriptors take at a folded address (ControlMode
   0x0062d2a0, SavedQualityLevel 0x0062d290, AllTutorialsDisabled 0x00669200, InStudioMode
   0x0069fe60) or at a shell copy (VideoUploadPromptBehavior 0x004381a0) is inline.
   +0x80 is a std::map whose node has _Isnil at +0x2d, so its value is 0x20 bytes: map<string, bool>.
   2013 has only two ControlModes (EnumDesc ctor 0x006f7c20). */

#pragma once
#include "V8Tree/Instance.h"

#include "V8DataModel/GlobalSettings.h"
#include "decomp.h"
#include "V8DataModel/GameSettings.h"
#include "rbx/signal.h"

#include <map>
#include <string>
#include "Util/G3DCore.h"
#include "Util/NormalId.h"

namespace RBX {

	extern const char* const sGameBasicSettings;

	// SIZE 0x90
	class GameBasicSettings
		: public GlobalBasicSettingsItem<GameBasicSettings, sGameBasicSettings>
	{
	public:
		enum ControlMode
		{
			CONTROL_CLASSIC = 0,
			CONTROL_MOUSELOCK = 1,
		};

		enum RenderQualitySetting
		{
			QUALITY_AUTO = 0,
			QUALITY_1 = 1,
			QUALITY_2 = 2,
			QUALITY_3 = 3,
			QUALITY_4 = 4,
			QUALITY_5 = 5,
			QUALITY_6 = 6,
			QUALITY_7 = 7,
			QUALITY_8 = 8,
			QUALITY_9 = 9,
			QUALITY_10 = 10,
		};

		GameBasicSettings();

		void reset();

		ControlMode getControlMode() const { return controlMode; }
		void setControlMode(ControlMode value);
		RenderQualitySetting getRenderQuality() const { return renderQualitySetting; }
		void setRenderQuality(RenderQualitySetting value);
		void setMouseLock(bool value);
		GameSettings::UploadSetting getUploadVideoSetting() const { return uploadVideos; }
		void setUploadVideoSetting(GameSettings::UploadSetting value);
		bool getAllTutorialsDisabled() const { return allTutorialsDisabled; }
		void setAllTutorialsDisabled(bool value);

		bool getTutorialState(std::string tutorialId);
		void setTutorialState(std::string tutorialId, bool value);
		std::string getCompletedTutorials() const;
		void setCompletedTutorials(std::string value);

		bool inFullScreen();
		bool inStudioMode() { return studio; }

		bool getFullScreen() const { return fullscreen; }
		// Inline: the shell's View::SetFullscreen (PLAYER 0x00467880) ends with it. The signal
		// fires before the store (PLAYER 0x004678c1-0x004678ca; shell copy 0x004659d0).
		void setFullScreen(bool value)
		{
			if (value != fullscreen)
			{
				fullscreenChangedSignal(value);
				fullscreen = value;
			}
		}

		rbx::signal<void(bool)> fullscreenChangedSignal;	// 0x64  ctor 0x0055ca50
		rbx::signal<void(bool)> studioModeChangedSignal;	// 0x68

	private:
		ControlMode controlMode;						// 0x6c  CONTROL_CLASSIC
		RenderQualitySetting renderQualitySetting;		// 0x70  QUALITY_AUTO
		bool mouseLocked;								// 0x74  false
		bool canMousePan;								// 0x75  true
		bool freeLook;									// 0x76  false
		GameSettings::UploadSetting uploadVideos;		// 0x78  ASK
		bool fullscreen;								// 0x7c  false
		bool studio;									// 0x7d  false
		std::map<std::string, bool> tutorialState;		// 0x80
		bool allTutorialsDisabled;						// 0x8c  false
	public:	// --- 2016 members 2013 code calls (wave 25; no data, no new virtual slots) ---
		enum CameraMode {CAMERA_MODE_DEFAULT = 0, CAMERA_MODE_CLASSIC = 1, CAMERA_MODE_FOLLOW = 2};
		enum TouchCameraMovementMode {
			TOUCH_CAMERA_MOVEMENT_MODE_DEFAULT = 0, 
			TOUCH_CAMERA_MOVEMENT_MODE_CLASSIC = 1, 
			TOUCH_CAMERA_MOVEMENT_MODE_FOLLOW = 2 };
		enum ComputerCameraMovementMode {
			COMPUTER_CAMERA_MOVEMENT_MODE_DEFAULT = 0, 
			COMPUTER_CAMERA_MOVEMENT_MODE_CLASSIC = 1, 
			COMPUTER_CAMERA_MOVEMENT_MODE_FOLLOW = 2};
		enum TouchMovementMode { 
			TOUCH_MOVEMENT_MODE_DEFAULT = 0, 
			TOUCH_MOVEMENT_MODE_THUMBSTICK = 1, 
			TOUCH_MOVEMENT_MODE_DPAD = 2, 
			TOUCH_MOVEMENT_MODE_THUMBPAD = 3, 
			TOUCH_MOVEMENT_MODE_CLICK_TO_MOVE = 4 };
		enum ComputerMovementMode { 
			COMPUTER_MOVEMENT_MODE_DEFAULT = 0, 
			COMPUTER_MOVEMENT_MODE_KBD_MOUSE = 1, 
			COMPUTER_MOVEMENT_MODE_CLICK_TO_MOVE = 2};
		enum RotationType {
			ROTATION_TYPE_MOVEMENT_RELATIVE = 0,
			ROTATION_TYPE_CAMERA_RELATIVE = 1};
		CameraMode getCameraMode() const {
	STUB(0x7d000040);
	return CameraMode();
}
		GameBasicSettings::CameraMode getCameraModeWithDefault() const;
		void setCameraMode(CameraMode setting);
		TouchCameraMovementMode getTouchCameraMovementMode() const {
	STUB(0x7d00003f);
	return TouchCameraMovementMode();
}
		void setTouchCameraMovementMode(TouchCameraMovementMode setting);
		bool getTouchCameraMovementModeModified() const {
	STUB(0x7d00003e);
	return bool();
}
		void setTouchCameraMovementModeModified(bool setting);
		ComputerCameraMovementMode getComputerCameraMovementMode() const {
	STUB(0x7d00003d);
	return ComputerCameraMovementMode();
}
		void setComputerCameraMovementMode(ComputerCameraMovementMode setting);
		bool getComputerCameraMovementModeModified() const {
	STUB(0x7d00003c);
	return bool();
}
		void setComputerCameraMovementModeModified(bool setting);
		TouchMovementMode getTouchMovementMode() const {
	STUB(0x7d00003b);
	return TouchMovementMode();
}
		void setTouchMovementMode(TouchMovementMode setting);
		bool getTouchMovementModeModified() const {
	STUB(0x7d00003a);
	return bool();
}
		void setTouchMovementModeModified(bool setting);
		ComputerMovementMode getComputerMovementMode() const {
	STUB(0x7d000039);
	return ComputerMovementMode();
}
		void setComputerMovementMode(ComputerMovementMode setting);
		bool getComputerMovementModeModified() const {
	STUB(0x7d000038);
	return bool();
}
		void setComputerMovementModeModified(bool setting);
		RotationType getRotationType() const;
		void setRotationType(RotationType setting);
		bool isMouseLocked() const { return mouseLocked; }
		void setCanMousePan(bool canPan) { canMousePan = canPan; }
		bool getCanMousePan() { return canMousePan; }
		void setFreeLook(bool canLook) { freeLook = canLook; }
		bool getFreeLook() { return freeLook; }
		bool inClassicMode()	{ return controlMode == CONTROL_CLASSIC; }
		bool inMouseLockMode()	{ return controlMode == CONTROL_MOUSELOCK; }
		bool inHybridMode()		{
	STUB(0x7d000037);
	return bool();
}
		bool inCamlockMode()	{
	STUB(0x7d000036);
	return bool();
}
		bool inMousepanMode()	{
	STUB(0x7d000035);
	return bool();
}
		bool mouseLockedInMouseLockMode()	{ return inMouseLockMode() && isMouseLocked(); }
		bool camLockedInCamLockMode()		{ return inCamlockMode() && !getFreeLook(); }
		GameSettings::UploadSetting getPostImageSetting() const {
	STUB(0x7d000034);
	return GameSettings::UploadSetting();
}
		void setPostImageSetting(GameSettings::UploadSetting setting);
		bool getFullScreenConst() const { return fullscreen; }
		Vector2 getStartScreenPos() const {
	STUB(0x7d000033);
	return Vector2();
}
		void setStartScreenPos(Vector2 value);
		Vector2 getStartScreenSize() const {
	STUB(0x7d000032);
	return Vector2();
}
		void setStartScreenSize(Vector2 value);
		bool getStartMaximized() const {
	STUB(0x7d000031);
	return bool();
}
		void setStartMaximized(bool value);
		float getMasterVolume() const {
	STUB(0x7d000030);
	return float();
}
		void setMasterVolume(float value);
		float getMouseSensitivity() const;
		void setMouseSensitivity(float value);
		void setStudioMode(bool value) 
			{
			if(value != studio)
			{
			studioModeChangedSignal(value);
			studio = value; 
			}
			}
		bool getUsedHideHudShortcut() const {
	STUB(0x7d00002f);
	return bool();
}
		void setUsedHideHudShortcut(bool value) {
	STUB(0x7d00002e);
}
		std::string getGoogleAnalyticsClientId() const;
		void setGoogleAnalyticsClientId(const std::string& id);
		void verifySetParent(const Instance* instance) const;
		void recordSettingsInGA(bool touchEnabled) const;
	// --- end of 2016 members ---
	};

} // namespace RBX
