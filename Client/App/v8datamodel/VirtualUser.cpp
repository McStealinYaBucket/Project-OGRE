/* VirtualUser.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2007 ROBLOX Corporation, All Rights Reserved */
#include "stdafx.h"

#include "V8DataModel/VirtualUser.h"
#include "V8DataModel/DataModel.h"
#include "V8DataModel/UserController.h"
#include "V8DataModel/Workspace.h"
#include "V8DataModel/Camera.h"
#include "V8DataModel/InputObject.h"
#include "util/UserInputBase.h"
#include "G3D/Quat.h"
#include "Util/KeyCode.h"
#include "Util/UIEvent.h"
#include "decomp.h"
#include "decomp.h"

// Descriptors read from the 2013 initializers
namespace RBX {
static Reflection::BoundFuncDesc<VirtualUser, void(Vector2, CoordinateFrame)> func_ClickButton1(&VirtualUser::clickButton1, "ClickButton1", "position", "camera", CoordinateFrame(), Security::LocalUser);
static Reflection::BoundFuncDesc<VirtualUser, void(Vector2, CoordinateFrame)> func_ClickButton2(&VirtualUser::clickButton2, "ClickButton2", "position", "camera", CoordinateFrame(), Security::LocalUser);
static Reflection::BoundFuncDesc<VirtualUser, void(Vector2, CoordinateFrame)> func_MoveMouse(&VirtualUser::moveMouse, "MoveMouse", "position", "camera", CoordinateFrame(), Security::LocalUser);
}


// Reflection descriptors, from the 2013 initializers
namespace RBX {
static Reflection::BoundFuncDesc<VirtualUser, void()> func_StartRecording(&VirtualUser::startRecording, "StartRecording", Security::LocalUser);
static Reflection::BoundFuncDesc<VirtualUser, std::string()> func_StopRecording(&VirtualUser::stopRecording, "StopRecording", Security::LocalUser);
static Reflection::BoundFuncDesc<VirtualUser, void()> func_CaptureController(&VirtualUser::captureInputDevice, "CaptureController", Security::LocalUser);
static Reflection::BoundFuncDesc<VirtualUser, void(std::string)> func_PressKey(&VirtualUser::pressKey, "TypeKey", "key", Security::LocalUser);
static Reflection::BoundFuncDesc<VirtualUser, void(std::string)> func_SetKeyDown(&VirtualUser::setKeyDown, "SetKeyDown", "key", Security::LocalUser);
static Reflection::BoundFuncDesc<VirtualUser, void(std::string)> func_SetKeyUp(&VirtualUser::setKeyUp, "SetKeyUp", "key", Security::LocalUser);
}

namespace RBX {




	const char* const sVirtualUser = "VirtualUser";

	// FUNCTION: PLAYER 0x00912240
	// FUNCTION: STUDIO 0x0093d580
	DataModel* VirtualUser::getDataModel()
	{
		DataModel* dataModel = DataModel::get(this);
		if (!dataModel)
			throw std::runtime_error("The service is not installed");
		return dataModel;
	}

	class VirtualHardwareDevice : public UserInputBase
	{
		bool keyDownStates[512];	// TODO: Use boost bitfield?
	public:
		// For debugging convenience, we use an 800x600 virtual screen size
		static const int screenWidth = 800;
		static const int screenHeight = 600;

		Vector2 position;

		VirtualHardwareDevice()
		{
			memset(keyDownStates, 0, sizeof(keyDownStates));
		}
		virtual void centerCursor()
		{
			position = Vector2(screenWidth/2, screenHeight/2);
		}
		virtual bool keyDown(KeyCode code) const
		{
			return keyDownStates[code];
		}
        virtual void setKeyState(RBX::KeyCode code, RBX::ModCode modCode, char modifiedKey, bool isDown)
        {
			if (code<0)
				return;
            if ((size_t)code>=sizeof(keyDownStates))
				return;
			keyDownStates[code] = isDown;
		}
        virtual Vector2 getCursorPosition()
		{
			return position;
		}
		void renderGameCursor(Adorn* adorn)
		{
			// Can't reliably render the cursor
		}
	};

	VirtualUser::VirtualUser()
	{
	}

	// FUNCTION: PLAYER 0x00913960
	// FUNCTION: STUDIO 0x0093ebe0
	void VirtualUser::onServiceProvider(ServiceProvider* oldProvider, ServiceProvider* newProvider)
	{
		if (virtualHardwareDevice)
		{
			ControllerService* service = ServiceProvider::find<ControllerService>(oldProvider);
			if (service && service->getHardwareDevice()==virtualHardwareDevice.get())
				service->setHardwareDevice(NULL);
			virtualHardwareDevice.reset();
		}

		Super::onServiceProvider(oldProvider, newProvider);
	}

	// FUNCTION: PLAYER 0x009139b0
// FUNCTION: STUDIO 0x0093ec30
void VirtualUser::captureInputDevice()
	{
		if (virtualHardwareDevice)
			return;

		// Replace the hardware controller with ours
		ControllerService* service = ServiceProvider::create<ControllerService>(this);
		if (!service)
			throw std::runtime_error("Can't access controller");

		virtualHardwareDevice.reset(new VirtualHardwareDevice());
		service->setHardwareDevice(virtualHardwareDevice.get());
	}

	void VirtualUser::moveMouse(RBX::Vector2 position, RBX::CoordinateFrame camera)
	{
	STUB(0x7d000173);
}

	void VirtualUser::clickButton1(RBX::Vector2 position, RBX::CoordinateFrame camera)
	{
		button1Down(position, camera);
		button1Up(position, camera);
	}
	void VirtualUser::button1Down(RBX::Vector2 position, RBX::CoordinateFrame camera)
	{
	STUB(0x7d000172);
}
	void VirtualUser::button1Up(RBX::Vector2 position, RBX::CoordinateFrame camera)
	{
	STUB(0x7d000171);
}

	void VirtualUser::clickButton2(RBX::Vector2 position, RBX::CoordinateFrame camera)
	{
		button2Down(position, camera);
		button2Up(position, camera);
	}
	void VirtualUser::button2Down(RBX::Vector2 position, RBX::CoordinateFrame camera)
	{
	STUB(0x7d000170);
}
	void VirtualUser::button2Up(RBX::Vector2 position, RBX::CoordinateFrame camera)
	{
	STUB(0x7d00016f);
}

	// FUNCTION: PLAYER 0x00912330
	// FUNCTION: STUDIO 0x0093d650
	KeyCode VirtualUser::convert(const std::string& key)
	{
		// Hex numbers are converted:
		if (key.substr(0, 2)=="0x")
			return (KeyCode) strtol(key.c_str(), NULL, 0);

		// 3-digit strings are interpreted as decimal numbers
		if (key.length()==3)
			return (KeyCode) strtol(key.c_str(), NULL, 0);

		if (key.length()!=1)
			throw RBX::runtime_error("Unsupported key %s", key.c_str());

		KeyCode keyCode = (KeyCode) key[0];
		return keyCode;
	}

	// STUB: PLAYER 0x00913de0
// STUB: STUDIO 0x0093f060
void VirtualUser::setKeyDown(std::string key)
	{
		captureInputDevice();

		const KeyCode keyCode = convert(key);
		if (!virtualHardwareDevice->keyDown(keyCode))
		{
			virtualHardwareDevice->setKeyState(keyCode, KMOD_NONE, 0, true);

			UIEvent uiEvent;
			uiEvent.eventType = UIEvent::KEY_DOWN;
			uiEvent.key = keyCode;
			uiEvent.mod = KMOD_NONE;
			uiEvent.modifiedKey = 0;
			getDataModel()->processUiEvent(uiEvent);
		}
	}

	// STUB: PLAYER 0x00913ea0
// STUB: STUDIO 0x0093f120
void VirtualUser::setKeyUp(std::string key)
	{
		captureInputDevice();

		const KeyCode keyCode = convert(key);
		if (virtualHardwareDevice->keyDown(keyCode))
		{
			virtualHardwareDevice->setKeyState(keyCode, KMOD_NONE, 0, false);

			UIEvent uiEvent;
			uiEvent.eventType = UIEvent::KEY_UP;
			uiEvent.key = keyCode;
			uiEvent.mod = KMOD_NONE;
			uiEvent.modifiedKey = 0;
			getDataModel()->processUiEvent(uiEvent);
		}
	}

	// FUNCTION: PLAYER 0x00913f60
// FUNCTION: STUDIO 0x0093f1e0
void VirtualUser::pressKey(std::string key)
	{
		setKeyDown(key);
		setKeyUp(key);
	}

	// STUB: PLAYER 0x00912fa0
// STUB: STUDIO 0x0093e220
void VirtualUser::startRecording()
	{
		if (recordingConnection.connected())
			throw std::runtime_error("Already recording");

		recording.clear();
		recording << "-- Begin Recording\n";
		recording << "local virtualUser = game:GetService('VirtualUser')\n";
		recording << "virtualUser:CaptureController()\n";

		lastEventTime = RBX::Time::now<RBX::Time::Fast>();

		recordingConnection = getDataModel()->m_unk0xae0.connect(boost::bind(&VirtualUser::onInputObject, this, _1));
	}


	static RBX::Vector2 toNormalized(Vector2int16 windowSize, const Vector2int16 mousePosition)
	{
		Vector2 position;

		position.x = (2 * (float)mousePosition.x/(float)windowSize.x - 1);
		position.y = - (2 * (float)mousePosition.y/(float)windowSize.y - 1);

		return position.clamp(-1, 1);
	}

	// FUNCTION: PLAYER 0x00912530
	// FUNCTION: STUDIO 0x0093d870
	void VirtualUser::writeWait()
	{
		Time now = Time::now<Time::Fast>();
		recording << "wait(" << (now - lastEventTime).seconds() << ")\n";
		lastEventTime = now;
	}

	// STUB: PLAYER 0x009125b0
	// STUB: STUDIO 0x0093d8f0
	void VirtualUser::writeKey(const char* func, const UIEvent& uiEvent)
	{
		writeWait();
		recording << "virtualUser:" << func << "('" << RBX::format("0x%02x", uiEvent.key) << "')";
		if (uiEvent.isTextCharacterKey())
			recording << " -- " << uiEvent.modifiedKey;
		recording << '\n';
	}

	// FUNCTION: PLAYER 0x009126c0
	// FUNCTION: STUDIO 0x0093da00
	void VirtualUser::writeMouse(const char* func, const UIEvent& uiEvent)
	{
		writeWait();
		Vector2 m = toNormalized(uiEvent.windowSize, uiEvent.mousePosition);
		CoordinateFrame camera;
		if (Camera* c = getDataModel()->getWorkspace()->getCamera())
			camera = c->getCameraCoordinateFrame();\

		G3D::Quat q = camera.rotation;

		recording << "virtualUser:" << func << "(";
			recording << "Vector2.new(" << m.x << ", " << m.y << "), ";
			recording << "CFrame.new(" 
				<< camera.translation.x << ", " << camera.translation.y << ", " << camera.translation.z << ", " 
				<< q.x << ", " << q.y << ", " << q.z << ", " << q.w 
				<< ")";
		recording << ")\n";
	}

	void VirtualUser::onInputObject( const UIEvent& uiEvent )
	{
	STUB(0x7d00016a);
}

	// FUNCTION: PLAYER 0x00912a00
// FUNCTION: STUDIO 0x0093dd40
std::string VirtualUser::stopRecording()
	{
		if (!recordingConnection.connected())
			throw std::runtime_error("Not recording");

		recordingConnection.disconnect();
		recording << "-- End Recording\n";
		return recording.str();
	}


} // namespace RBX
