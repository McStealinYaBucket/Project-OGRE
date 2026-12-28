/* V8DataModel/UserInputService.h -- October 2013 STUB (minimal, unblocks DataModel).
   Evidence: ServiceProvider::create<UserInputService> from DataModel::initializeContents
     0x2D3336 (created in initializeContents.); "UserInputService" string in both 2013 PEs.
   Functionality + Service base carried from March 2016 conventions.
   TODO: full decompile.
   Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8datamodel/UserInputService.h */

#pragma once

#include "V8Tree/Instance.h"
#include "V8Tree/Service.h"
#include "V8DataModel/InputObject.h"

namespace RBX {

	extern const char* const sUserInputService;

	class UserInputService
		: public DescribedCreatable<UserInputService, Instance, sUserInputService>
		, public Service
	{
	public:
		enum SwipeDirection
		{
			DIRECTION_RIGHT = 0,
			DIRECTION_LEFT = 1,
			DIRECTION_UP = 2,
			DIRECTION_DOWN = 3,
		};

		UserInputService() {}

		// iOS name and type; stores the bool at +0x80 (PLAYER 0x0069ff10).
		void setProcessToolCommandsSeparately(bool value);
	public:
		// Named from the reflection descriptors that bind them (offsets from the 2013 getters).
		char unk_64[0x23c];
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
	};

} // namespace RBX
