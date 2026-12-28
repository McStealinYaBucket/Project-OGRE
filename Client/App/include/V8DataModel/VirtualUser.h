/* VirtualUser.h -- October 2013. The March 2016 class; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2005 ROBLOX Corporation, All Rights Reserved */

#pragma once
#include "Util/G3DCore.h"

#include "V8Tree/Instance.h"
#include "V8Tree/Service.h"
#include "Util/UIEvent.h"

namespace RBX {

	class VirtualHardwareDevice;
	class DataModel;

	extern const char* const sVirtualUser;
	class VirtualUser 
		: public DescribedCreatable<VirtualUser, Instance, sVirtualUser, Reflection::ClassDescriptor::INTERNAL_LOCAL>
		, public Service
	{
	private:
		boost::scoped_ptr<VirtualHardwareDevice> virtualHardwareDevice;	
		typedef DescribedCreatable<VirtualUser, Instance, sVirtualUser, Reflection::ClassDescriptor::INTERNAL_LOCAL> Super;

		std::stringstream recording;	// the script code when recording
		rbx::signals::scoped_connection recordingConnection;

		RBX::Time lastEventTime;

	public:
		VirtualUser();
		// The following functions are used to automate user input (used by test scripts, for example)
		void pressKey(std::string key);
		void setKeyDown(std::string key);
		void setKeyUp(std::string key);
		void clickButton1(RBX::Vector2 position, RBX::CoordinateFrame camera);
		void clickButton2(RBX::Vector2 position, RBX::CoordinateFrame camera);
		void button1Down(RBX::Vector2 position, RBX::CoordinateFrame camera);
		void button2Down(RBX::Vector2 position, RBX::CoordinateFrame camera);
		void button1Up(RBX::Vector2 position, RBX::CoordinateFrame camera);
		void button2Up(RBX::Vector2 position, RBX::CoordinateFrame camera);
		void moveMouse(RBX::Vector2 position, RBX::CoordinateFrame camera);
		void captureInputDevice();

		void startRecording();
		std::string stopRecording();

	protected:
		/*override*/ void onServiceProvider(ServiceProvider* oldProvider, ServiceProvider* newProvider);
	private:
		void onInputObject(const UIEvent& uiEvent);
		//- void sendMouseEvent(InputObject::UserInputType eventType, InputObject::UserInputState eventState, RBX::Vector2 position, RBX::CoordinateFrame camera);
		KeyCode convert(const std::string& key);
		void writeWait();
		void writeKey(const char* func, const UIEvent& uiEvent);
		void writeMouse(const char* func, const UIEvent& uiEvent);
		DataModel* getDataModel();
	};

}	// namespace RBX