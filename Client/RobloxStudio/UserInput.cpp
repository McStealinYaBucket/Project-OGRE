/* RobloxStudio/UserInput.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/**
 * UserInput.cpp
 * Copyright (c) 2013 ROBLOX Corp. All Rights Reserved.
 */

#include "stdafx.h"
#include "decomp.h"
#include "UserInput.h"

// Roblox Headers
#include "v8datamodel/Workspace.h"
#include "v8datamodel/GameBasicSettings.h"
#include "V8DataModel/SleepingJob.h"
#include "FastLog.h"
LOGGROUP(UserInputProfile)
#include "v8datamodel/UserInputService.h"
#include "Util/NavKeys.h"
#include "rbx/TaskScheduler.h"
#include "RenderSettingsItem.h"

// Roblox Studio Headers
#include "RobloxView.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/RunService.h"
#include "Util/UIEvent.h"
#include "UpdateUIManager.h"
#include "UserInputUtil.h"
#include "RobloxMainWindow.h"
#include "StudioUtilities.h"
#include "StudioDeviceEmulator.h"

LOGGROUP(UserProfile)

FASTFLAG(StudioRemoveUpdateUIThread)
DYNAMIC_FASTFLAGVARIABLE(MouseDeltaWhenNotMouseLocked, false)
DYNAMIC_FASTFLAGVARIABLE(UserInputViewportSizeFixStudio, true)

UserInput::UserInput(RobloxView *wnd, shared_ptr<RBX::DataModel> dataModel)
	:	tableSize(0)
	,	isMouseCaptured(false)
	,	leftMouseButtonDown(false)
    ,   middleMouseButtonDown(false)
	,	wrapping(false)
	,	leftMouseDown(false)
	,	rightMouseDown(false)
	,	autoMouseMove(false)
	,	wnd(wnd)
	,	isMouseInside(false)
	,	posToWrapTo(0,0)
{
	setDataModel(dataModel);
}

// Drains the messages the window posts (2013: UserInputJob, vftable STUDIO 0x00d19ad0).
class UserInput::InputJob : public RBX::SleepingJob
{
	struct Message
	{
		int eventType;
		unsigned int wParam;
		unsigned int lParam;
	};

	UserInput* userInput;
	boost::mutex mutex;
	std::vector<Message> queue;

public:
	InputJob(UserInput* userInput, const shared_ptr<RBX::DataModel>& dataModel)
		: RBX::SleepingJob("UserInput", RBX::DataModelJob::Write, false, dataModel, RBX::Time::Interval(0.003), 60)
		, userInput(userInput)
	{
	}

	void push(int eventType, unsigned int wParam, unsigned int lParam)
	{
		{
			boost::mutex::scoped_lock lock(mutex);
			const Message message = { eventType, wParam, lParam };
			queue.push_back(message);
		}
		wake();
	}

	virtual RBX::TaskScheduler::StepResult stepDataModelJob(const Stats&)
	{
		sleep();

		std::vector<Message> messages;
		{
			boost::mutex::scoped_lock lock(mutex);
			messages.swap(queue);
		}

		RBX::DataModel::scoped_write_request request(userInput->dataModel.get());
		for (size_t i = 0; i < messages.size(); ++i)
			userInput->processUserInputMessage(messages[i].eventType, messages[i].wParam, messages[i].lParam);
		return RBX::TaskScheduler::Stepped;
	}
};

// STUB: STUDIO 0x00488d70
void UserInput::setDataModel(shared_ptr<RBX::DataModel>  dataModel)
{
	this->dataModel = dataModel;
	runService = shared_from(RBX::ServiceProvider::create<RBX::RunService>(dataModel.get()));
	inputJob.reset(new InputJob(this, dataModel));
	RBX::TaskScheduler::singleton().add(inputJob);
}

// STUB: STUDIO 0x00488f10
UserInput::~UserInput()
{
	RBX::TaskScheduler::singleton().removeBlocking(inputJob);
	runService.reset();
	inputJob.reset();
}

void UserInput::sendMouseEvent(int eventType, const G3D::Vector2& position)
{
	const RBX::UIEvent event(static_cast<RBX::UIEvent::EventType>(eventType), G3D::Vector2int16((G3D::int16) position.x, (G3D::int16) position.y), getWindowSize());
	dataModel->processUiEvent(event);
}

// Partial: 2013 (STUDIO 0x00489140) also moves the cursor back to its place while the camera pans, and wraps it for the mouse lock modes.
void UserInput::processUserInputMessage(int eventType, unsigned int wParam, unsigned int lParam)
{
	const G3D::Vector2 position((short) (wParam & 0xffff), (short) (wParam >> 16));

	switch (eventType)
	{
	case RobloxView::KeyDown:
	case RobloxView::KeyUp:
		{
			const bool isDown = eventType == RobloxView::KeyDown;
			const RBX::KeyCode key = static_cast<RBX::KeyCode>(lParam);
			setKeyState(key, static_cast<RBX::ModCode>(wParam), 0, isDown);

			RBX::UIEvent event;
			event.eventType = isDown ? RBX::UIEvent::KEY_DOWN : RBX::UIEvent::KEY_UP;
			event.windowSize = getWindowSize();
			event.key = key;
			event.mod = static_cast<RBX::ModCode>(wParam);
			event.modifiedKey = 0;
			dataModel->processUiEvent(event);
		}
		break;
	case RobloxView::MouseLeftDown:
		isMouseCaptured = leftMouseButtonDown = true;
		wrapMousePosition = position - getWindowRect().center();
		sendMouseEvent(eventType, position);
		break;
	case RobloxView::MouseLeftUp:
		isMouseCaptured = leftMouseButtonDown = false;
		wrapMousePosition = position - getWindowRect().center();
		sendMouseEvent(eventType, position);
		break;
	case RobloxView::MouseRightDown:
		rightMouseDown = true;
		wrapMousePosition = position - getWindowRect().center();
		sendMouseEvent(eventType, position);
		break;
	case RobloxView::MouseRightUp:
		rightMouseDown = false;
		wrapMousePosition = position - getWindowRect().center();
		sendMouseEvent(eventType, position);
		break;
	case RobloxView::MouseMove:	// position is how far it moved
		if (rightMouseDown)
		{
			if (position != G3D::Vector2::zero())
				dataModel->getWorkspace()->onWrapMouse(position);
		}
		else
		{
			wrapMousePosition += position;
			sendMouseEvent(RBX::UIEvent::MOUSE_MOVE, getGameCursorPositionInternal());
		}
		break;
	case RBX::UIEvent::MOUSE_WHEEL_FORWARD:
	case RBX::UIEvent::MOUSE_WHEEL_BACKWARD:
		sendMouseEvent(eventType, position);
		break;
	}
}

//- void UserInput::mouseEventWasProcessed(bool datamodelSunkEvent, void* nativeEventObject, const UIEvent& uiEvent)
//- {
//- STUB(0x7d000095);
//- }

//- void UserInput::PostUserInputMessage(RBX::InputObject::UserInputType eventType, RBX::InputObject::UserInputState eventState, int wParam, int lParam, char extraParam, bool processed)
//- {
//- STUB(0x7d000094);
//- }

//- void UserInput::ProcessUserInputMessage(
//- RBX::InputObject::UserInputType eventType,
//- RBX::InputObject::UserInputState eventState,
//- int wParam,
//- int lParam,
//- char extraParam,
//- bool processed)
//- {
//- STUB(0x7d000093);
//- }

void UserInput::postProcessUserInput(bool cursorMoved, bool leftMouseUp, RBX::Vector2 wrapMouseDelta, RBX::Vector2 mouseDelta)
{
	STUB(0x7d000107);
}

//- void UserInput::sendMouseEvent(RBX::InputObject::UserInputType mouseEventType,
//- RBX::InputObject::UserInputState mouseEventState,
//- RBX::Vector3& position,
//- RBX::Vector3& delta)
//- {
//- STUB(0x7d000106);
//- }

//- void UserInput::sendEvent(shared_ptr<RBX::InputObject> event, bool processed)
//- {
//- STUB(0x7d000105);
//- }

bool UserInput::isFullScreenMode() const
{
	return false;
}

G3D::Rect2D UserInput::getWindowRect() const
{
	float width = wnd->getWidth();
	float height = wnd->getHeight();
	
	G3D::Rect2D answer(G3D::Vector2(width, height));
	return answer;
}

G3D::Vector2int16 UserInput::getWindowSize() const
{
	G3D::Rect2D windowRect = getWindowRect();
	return G3D::Vector2int16((G3D::int16) windowRect.width(), (G3D::int16) windowRect.height());
}

RBX::TextureProxyBaseRef UserInput::getGameCursor(RBX::Adorn* adorn)
{
	STUB(0x7d000104);
	return RBX::TextureProxyBaseRef();
}

void UserInput::doWrapHybrid(bool, bool leftMouseUp, G3D::Vector2& wrapMouseDelta, G3D::Vector2& wrapMousePosition, G3D::Vector2& posToWrapTo)
{

}

bool UserInput::movementKeysDown()
{
	return (	keyDownInternal(RBX::SDLK_w)	|| keyDownInternal(RBX::SDLK_s) || keyDownInternal(RBX::SDLK_a) || keyDownInternal(RBX::SDLK_d)
			||	keyDownInternal(RBX::SDLK_UP)|| keyDownInternal(RBX::SDLK_DOWN) || keyDownInternal(RBX::SDLK_LEFT) || keyDownInternal(RBX::SDLK_RIGHT) );
}

bool UserInput::areEditModeMovementKeysDown()
{
    return ( movementKeysDown() || keyDownInternal(RBX::SDLK_q) || keyDownInternal(RBX::SDLK_e) );
}

G3D::Vector2 UserInput::getGameCursorPositionInternal()
{
	return getWindowRect().center() + wrapMousePosition;
}

G3D::Vector2 UserInput::getGameCursorPositionExpandedInternal()
{
	return getWindowRect().center() + RBX::Math::expandVector2(wrapMousePosition, 10);
}


// will be called repeatedly. ignore repeated calls.
void UserInput::onMouseInside()
{
	G3D::Vector2 pos;
	wnd->getCursorPos(&pos);	
	//wrapMousePosition = RBX::Math::expandVector2(pos - getWindowRect().center(), -10);	// i.e. - pull towards the origin - remove chatter
	wrapMousePosition = pos - getWindowRect().center();

	if(isMouseInside)
		return; // we know. ignore.

	if (RBX::UserInputService* inputService = RBX::ServiceProvider::find<RBX::UserInputService>(dataModel.get()))
	{
		if (inputService->getMouseWrapMode() == RBX::UserInputService::WRAP_NONEANDCENTER)
		{
			centerCursor();
		}
	}

	isMouseInside = true;

};

void UserInput::onMouseLeave() 
{
	if (isMouseInside)
	{
		if (rightMouseDown)
			PostUserInputMessage(RobloxView::MouseRightUp, 0, 0);

		isMouseInside = false;
	}
}

// STUB: STUDIO 0x004890b0
void UserInput::PostUserInputMessage(int eventType, unsigned int wParam, unsigned int lParam)
{
	inputJob->push(eventType, wParam, lParam);
}

G3D::Vector2 UserInput::getWindowsCursorPositionInternal()
{
	G3D::Vector2 pt;
	wnd->getCursorPos(&pt);
	return pt;	
}

G3D::Vector2 UserInput::getCursorPosition()
{
	return getCursorPositionInternal();
}

G3D::Vector2 UserInput::getCursorPositionInternal()
{
	return getGameCursorPositionInternal();
}

bool UserInput::keyDownInternal(RBX::KeyCode code) const
{
	if( RBX::UserInputService* userInputService = RBX::ServiceProvider::find<RBX::UserInputService>(dataModel.get()) )
		return userInputService->isKeyDown(code);

	return false;
}

bool UserInput::keyDown(RBX::KeyCode code) const
{
	return keyDownInternal(code);
}

void UserInput::setKeyState(RBX::KeyCode code, RBX::ModCode modCode, char modifiedKey, bool isDown)
{
	if(RBX::UserInputService* userInputService = RBX::ServiceProvider::find<RBX::UserInputService>(dataModel.get()))
		userInputService->setKeyState( code, modCode, modifiedKey, isDown );
}

void UserInput::resetKeyState()
{
	if(RBX::UserInputService* userInputService = RBX::ServiceProvider::find<RBX::UserInputService>(dataModel.get()))
		userInputService->resetKeyState();
}

bool preventWrapMouse()
{
	// unlikely to get here
	return true;
}

void UserInput::doWrapMouse(const G3D::Vector2& delta, G3D::Vector2& wrapMouseDelta)
{
	RBX::Vector2 savedPos = getGameCursorPositionInternal();
	RBX::UserInputService* userInputService = RBX::ServiceProvider::find<RBX::UserInputService>(dataModel.get());
	
	switch (userInputService->getMouseWrapMode())
	{ 
	case RBX::UserInputService::WRAP_NONE:
	case RBX::UserInputService::WRAP_NONEANDCENTER: 
	case RBX::UserInputService::WRAP_CENTER: // intentional fall-thru
		{
            UserInputUtil::wrapMouseCenter(delta,
				wrapMouseDelta,
				this->wrapMousePosition);
			break;
		}
	case RBX::UserInputService::WRAP_HYBRID:
		{
			UserInputUtil::wrapMousePos(delta,
										wrapMouseDelta,
										wrapMousePosition,
										getWindowSize(),
										posToWrapTo,
										autoMouseMove);
			break;
		}
	case RBX::UserInputService::WRAP_AUTO:
		{
			if (movementKeysDown() || isMouseCaptured) {		// 1. If movement keys are down - keep the mouse in the window
				UserInputUtil::wrapMouseBorderLock(delta,			// 2. If the left mouse button is down (we are dragging) - keep in the window
					wrapMouseDelta, 
					this->wrapMousePosition, 
					getWindowSize());
			}
			else if (preventWrapMouse()) {							// 3. If using toolbox, prevent wrapping
				UserInputUtil::wrapMouseNone(delta, 
					wrapMouseDelta, 
					this->wrapMousePosition);
			}
			else if (isFullScreenMode()) {							// 4. OK - we're in PlayMode (i.e. character)
				UserInputUtil::wrapFullScreen(delta,
					wrapMouseDelta, 
					this->wrapMousePosition, 
					getWindowSize());
			}
			else {
				// We no longer want mouse wrap and camera auto-pan at the horizontal window extents.
				UserInputUtil::wrapMouseNone(delta, 
					wrapMouseDelta, 
					this->wrapMousePosition);
			}
			break;
		}
	}
	
	if (userInputService->getMouseWrapMode() != RBX::UserInputService::WRAP_HYBRID)
	{
		RBX::Vector2 pos = getGameCursorPositionInternal();
		wnd->setCursorPos(&pos, leftMouseButtonDown, pos == savedPos);
	}	
}
