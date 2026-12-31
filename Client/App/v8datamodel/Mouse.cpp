/* Mouse.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2007 ROBLOX Corporation, All Rights Reserved */
#include "stdafx.h"
#include "V8DataModel/ContentIdProperty.h"

#include "V8DataModel/Mouse.h"
#include "V8DataModel/Workspace.h"
#include "V8DataModel/MouseCommand.h"
#include "V8DataModel/PartInstance.h"
#include "V8DataModel/Filters.h"
#include "V8DataModel/GuiService.h"
#include "v8datamodel/UserInputService.h"
#include "Util/UIEvent.h"
#include "V8Tree/Service.h"
#include "decomp.h"
#include "V8DataModel/PVInstance.h"
#include "decomp.h"

// Descriptors read from the 2013 initializers
namespace RBX {
static Reflection::EventDesc<Mouse, void()> event_Move(&Mouse::moveSignal, "Move", Security::None);
static Reflection::EventDesc<Mouse, void()> event_Button1Down(&Mouse::button1DownSignal, "Button1Down", Security::None);
static Reflection::EventDesc<Mouse, void()> event_Button2Down(&Mouse::button2DownSignal, "Button2Down", Security::None);
static Reflection::EventDesc<Mouse, void()> event_Button1Up(&Mouse::button1UpSignal, "Button1Up", Security::None);
static Reflection::EventDesc<Mouse, void()> event_Button2Up(&Mouse::button2UpSignal, "Button2Up", Security::None);
static Reflection::EventDesc<Mouse, void()> event_WheelForward(&Mouse::wheelForwardSignal, "WheelForward", Security::None);
static Reflection::EventDesc<Mouse, void()> event_WheelBackward(&Mouse::wheelBackwardSignal, "WheelBackward", Security::None);
static Reflection::EventDesc<Mouse, void(std::string)> event_KeyDown(&Mouse::keyDownSignal, "KeyDown", "key", Security::None);
static Reflection::EventDesc<Mouse, void(std::string)> event_keyDownOld(&Mouse::keyDownSignal, "keyDown", "key", Security::None, Reflection::Descriptor::Attributes::deprecated(event_KeyDown));
static Reflection::EventDesc<Mouse, void(std::string)> event_KeyUp(&Mouse::keyUpSignal, "KeyUp", "key", Security::None);
static Reflection::RefPropDescriptor<Mouse, Instance> prop_TargetFilterRef("TargetFilter", "Data", &Mouse::getTargetFilterUnsafe, &Mouse::setTargetFilter);
}


// Reflection descriptors, from the 2013 initializers
namespace RBX {
static Reflection::PropDescriptor<Mouse, G3D::CoordinateFrame> desc_Hit("Hit", "Data", &Mouse::getHit, NULL);
static Reflection::PropDescriptor<Mouse, G3D::CoordinateFrame> dep_Hit("hit", "Data", &Mouse::getHit, NULL, Reflection::PropertyDescriptor::Attributes::deprecated(desc_Hit, Reflection::PropertyDescriptor::HIDDEN_SCRIPTING));
static Reflection::PropDescriptor<Mouse, G3D::CoordinateFrame> desc_Origin("Origin", "Data", &Mouse::getOrigin, NULL);
static Reflection::PropDescriptor<Mouse, RBX::RbxRay> desc_UnitRay("UnitRay", "Data", &Mouse::getUnitRay, NULL);
//- static Reflection::RefPropDescriptor<Mouse, RBX::PVInstance> desc_TargetFilter("TargetFilter", "Data", &Mouse::getTargetFilterUnsafe, &Mouse::setTargetFilter);
static Reflection::RefPropDescriptor<Mouse, RBX::PartInstance> desc_Target("Target", "Data", &Mouse::getTarget, NULL);
static Reflection::RefPropDescriptor<Mouse, RBX::PartInstance> dep_Target("target", "Data", &Mouse::getTarget, NULL, Reflection::PropertyDescriptor::Attributes::deprecated(desc_Target, Reflection::PropertyDescriptor::UI));
static Reflection::EnumPropDescriptor<Mouse, RBX::NormalId> desc_TargetSurface("TargetSurface", "Data", &Mouse::getTargetSurface, NULL);
static Reflection::PropDescriptor<Mouse, int> desc_Mouse_X("X", "Data", &Mouse::getX, NULL);
static Reflection::PropDescriptor<Mouse, int> desc_Mouse_Y("Y", "Data", &Mouse::getY, NULL);
static Reflection::PropDescriptor<Mouse, int> desc_Mouse_ViewSizeX("ViewSizeX", "Data", &Mouse::getViewSizeX, NULL);
static Reflection::PropDescriptor<Mouse, int> desc_Mouse_ViewSizeY("ViewSizeY", "Data", &Mouse::getViewSizeY, NULL);
static Reflection::PropDescriptor<Mouse, RBX::TextureId> desc_Mouse_Icon("Icon", "Data", &Mouse::getIcon, &Mouse::setIcon);
}

namespace RBX {


const char *const sMouse = "Mouse";



Mouse::Mouse()
	: workspace(NULL)
	, command(NULL)
{
}

Mouse::~Mouse()
{
}

// STUB: PLAYER 0x007ce1a0
// STUB: STUDIO 0x008eac20
CoordinateFrame Mouse::getHit() const
{
	checkActive();
	CoordinateFrame cf(getOrigin());
	if (lastEvent.eventType != UIEvent::NO_EVENT)
	{		
		FilterDescendents filter(getTargetFilter());
		MouseCommand::getPartByLocalCharacter(getWorkspace(), lastEvent, &filter, cf.translation);
	}
	return cf;
}
// STUB: PLAYER 0x007cda00
// STUB: STUDIO 0x008ea480
RBX::RbxRay Mouse::getUnitRay() const
{
	checkActive();

	RBX::RbxRay ray;
	if (lastEvent.eventType != UIEvent::NO_EVENT)
	{
		ray = MouseCommand::getUnitMouseRay(lastEvent, getWorkspace());
	}

	return ray;
}
// STUB: PLAYER 0x007cd640
// STUB: STUDIO 0x008ea0f0
CoordinateFrame Mouse::getOrigin() const
{
	checkActive();
	RBX::RbxRay ray;
	if (lastEvent.eventType != UIEvent::NO_EVENT)
	{
		ray = MouseCommand::getUnitMouseRay(lastEvent, getWorkspace());
	}
	CoordinateFrame cf(ray.origin());
	cf.lookAt(ray.origin()+ray.direction());	// TODO: I wish that Matrix3 had a "lookAt" function
	return cf;
}

shared_ptr<Instance> Mouse::getTargetFilter() const
{
	checkActive();

	return targetFilter.lock();
}
// STUB: PLAYER 0x007ce410
// STUB: STUDIO 0x008eae90
void Mouse::setTargetFilter(Instance* value)
{
	setTargetFilterUnsafe(value);
}

// STUB: PLAYER 0x007ce2c0
// STUB: STUDIO 0x008ead40
void Mouse::setTargetFilterUnsafe(Instance* value)
{
	if (targetFilter.lock().get() != shared_from(value).get())
	{
		targetFilter = shared_from(value);
		raisePropertyChanged(prop_TargetFilterRef);
	}
}

// STUB: PLAYER 0x007cdf40
// STUB: STUDIO 0x008ea9c0
PartInstance* Mouse::getTarget() const
{
	checkActive();

	FilterDescendents filter(getTargetFilter());
	return (lastEvent.eventType != UIEvent::NO_EVENT) ?
			MouseCommand::getPart(getWorkspace(), lastEvent, &filter) : NULL;
}

// STUB: PLAYER 0x007ce030
// STUB: STUDIO 0x008eaab0
NormalId Mouse::getTargetSurface() const
{
	checkActive();

	FilterDescendents filter(getTargetFilter());
	Surface surface = (lastEvent.eventType != UIEvent::NO_EVENT) ?
			MouseCommand::getSurface(getWorkspace(), lastEvent, &filter) : Surface();
	return surface.getNormalId();
}

// STUB: STUDIO 0x008ea230
void Mouse::cacheInputObject(const UIEvent& uiEvent)
{
	lastEvent = uiEvent;
	lastEvent.eventType = UIEvent::NO_EVENT;
}

// STUB: PLAYER 0x007ce430
// STUB: STUDIO 0x008eaeb0
void Mouse::update(const UIEvent& uiEvent)
{
	if (!workspace)
		return;

	switch (uiEvent.eventType)
	{
	case UIEvent::MOUSE_MOVE:
		cacheInputObject(uiEvent);
		moveSignal();
		break;
	case UIEvent::MOUSE_IDLE:
		cacheInputObject(uiEvent);
		idleSignal();
		break;
	case UIEvent::MOUSE_LEFT_BUTTON_DOWN:
		cacheInputObject(uiEvent);
		button1DownSignal();
		break;
	case UIEvent::MOUSE_LEFT_BUTTON_UP:
		cacheInputObject(uiEvent);
		button1UpSignal();
		break;
	case UIEvent::MOUSE_RIGHT_BUTTON_DOWN:
		cacheInputObject(uiEvent);
		button2DownSignal();
		break;
	case UIEvent::MOUSE_RIGHT_BUTTON_UP:
		cacheInputObject(uiEvent);
		button2UpSignal();
		break;
	case UIEvent::MOUSE_WHEEL_FORWARD:
		wheelForwardSignal();
		break;
	case UIEvent::MOUSE_WHEEL_BACKWARD:
		wheelBackwardSignal();
		break;
	case UIEvent::KEY_DOWN:
		keyDownSignal(std::string(1, static_cast<char>(uiEvent.key)));
		break;
	case UIEvent::KEY_UP:
		keyUpSignal(std::string(1, static_cast<char>(uiEvent.key)));
		break;
	}
}

void Mouse::setWorkspace(Workspace* workspace)
{
	if (workspace != this->workspace)
	{
		if (UserInputService* userInputService = ServiceProvider::find<UserInputService>(this->workspace))
		{
			userInputService->popMouseIcon(icon);
		}
	}

	this->workspace = workspace;
}

// STUB: PLAYER 0x007cd840
// STUB: STUDIO 0x008ea2f0
TextureId Mouse::getIcon() const
{
	checkActive();

	return icon;
}
// STUB: PLAYER 0x007cdc70
// STUB: STUDIO 0x008ea6f0
void Mouse::setIcon(const TextureId& value)
{
	if (icon != value)
	{
		if (UserInputService* userInputService = ServiceProvider::find<UserInputService>(workspace))
		{
			userInputService->popMouseIcon(icon);
			if (!value.toString().empty())
			{
				userInputService->pushMouseIcon(value);
			}
		}

		icon = value;
		raisePropertyChanged(desc_Mouse_Icon);
	}
}

// STUB: PLAYER 0x007cd980
// STUB: STUDIO 0x008ea400
int Mouse::getX() const
{
	checkActive();

    if (lastEvent.eventType != UIEvent::NO_EVENT)
    {
        return lastEvent.mousePosition.x;
    }
    
    return -1;
}
// STUB: PLAYER 0x007cd890
// STUB: STUDIO 0x008ea340
int Mouse::getY() const
{
	checkActive();
    
    if (lastEvent.eventType != UIEvent::NO_EVENT)
    {
        return lastEvent.mousePosition.y;
    }
    
    return -1;
}

// STUB: PLAYER 0x007cd8a0
// STUB: STUDIO 0x008ea350
int Mouse::getViewSizeX() const
{
	checkActive();

	if (GuiService* guiService = RBX::ServiceProvider::find<GuiService>(workspace))
	{
		return guiService->getScreenResolution().x - guiService->getGlobalGuiInset().x;
	}
    
    return 0;
}

// STUB: PLAYER 0x007cd8b0
// STUB: STUDIO 0x008ea360
int Mouse::getViewSizeY() const
{
	checkActive();

	if (GuiService* guiService = RBX::ServiceProvider::find<GuiService>(workspace))
	{
		return guiService->getScreenResolution().y - guiService->getGlobalGuiInset().y;
	}

    return 0;
}

// STUB: PLAYER 0x007b3180
// STUB: STUDIO 0x008cf210
void Mouse::checkActive() const {
	if (!workspace) 
	{
		RBXASSERT(0);
		throw std::runtime_error("This Mouse is no longer active");
	}
}

Workspace* Mouse::getWorkspace() const
{
	return workspace;
}


} // namespace

// Ours only (not in the 2016 file)
namespace RBX {
//- RBX::PVInstance* Mouse::getTargetFilterUnsafe() const
//- {
//- STUB(0x7f000063);
//- return NULL;
//- }
}
