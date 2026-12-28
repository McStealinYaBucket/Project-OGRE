/* Util/UIEvent.h -- October 2013. The input event the engine, the tools and both shells pass by const reference (2016
   replaced it with InputObject). Its 2013 path is not recorded.
   Size 0x18: STUDIO 0x008ea230 copies six dwords and zeroes the first. eventType values from the asserts that name them
   (ToolsArrow.cpp:145 KEY_DOWN cmp 0xa, :85 LEFT_BUTTON_DOWN 3, NullTool.cpp:76 IDLE 7, :124 MOVE 5, DataModel.cpp:2177
   NO_EVENT 0) and PLAYER UserInput::ProcessUserInputMessage (wheel 8/9); the others fill the gaps in the same order.
   key at +0xc: PartDropTool::onKeyDown 0x00a57070 compares it with 8, 0x1b and 0x7f. */

#pragma once

#include "G3D/Vector2int16.h"
#include "Util/KeyCode.h"

namespace RBX {

	class UIEvent
	{
	public:
		typedef enum {
			NO_EVENT = 0,
			MOUSE_RIGHT_BUTTON_DOWN,
			MOUSE_RIGHT_BUTTON_UP,
			MOUSE_LEFT_BUTTON_DOWN,
			MOUSE_LEFT_BUTTON_UP,
			MOUSE_MOVE,
			MOUSE_DELTA,
			MOUSE_IDLE,
			MOUSE_WHEEL_FORWARD,
			MOUSE_WHEEL_BACKWARD,
			KEY_DOWN,
			KEY_UP
		} EventType;

		EventType eventType;				// 0x00
		G3D::Vector2int16 mousePosition;	// 0x04
		G3D::Vector2int16 windowSize;		// 0x08
		KeyCode key;						// 0x0c
		ModCode mod;						// 0x10
		char modifiedKey;					// 0x14

		bool isMouseEvent() const { return eventType >= MOUSE_RIGHT_BUTTON_DOWN && eventType <= MOUSE_WHEEL_BACKWARD; }
		bool isKeyEvent() const { return eventType == KEY_DOWN || eventType == KEY_UP; }
		bool isTextCharacterKey() const { return modifiedKey >= 0x20 && modifiedKey <= 0x7e; }
		bool isCtrlEvent() const { return (mod & (KMOD_LCTRL | KMOD_RCTRL)) != 0; }
		bool isAltEvent() const { return (mod & (KMOD_LALT | KMOD_RALT)) != 0; }
		bool isShiftEvent() const { return (mod & (KMOD_LSHIFT | KMOD_RSHIFT)) != 0; }

		UIEvent() : eventType(NO_EVENT) {}
		UIEvent(EventType eventType, const G3D::Vector2int16& mousePosition, const G3D::Vector2int16& windowSize)
			: eventType(eventType), mousePosition(mousePosition), windowSize(windowSize) {}
	};

} // namespace RBX
