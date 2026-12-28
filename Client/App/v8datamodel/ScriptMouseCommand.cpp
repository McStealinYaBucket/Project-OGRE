/* ScriptMouseCommand.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2007 ROBLOX Corporation, All Rights Reserved */
#include "stdafx.h"

#include "V8DataModel/ScriptMouseCommand.h"
#include "V8DataModel/Workspace.h"
#include "V8DataModel/Mouse.h"
#include "Network/Players.h"
#include "Network/Player.h"
#include "FastLog.h"
LOGGROUP(MouseCommandLifetime)


namespace RBX {

// STUB: PLAYER 0x008b7c30
// STUB: STUDIO 0x009c7730
ScriptMouseCommand::ScriptMouseCommand(Workspace* workspace)
	:MouseCommand(workspace)
{
	FASTLOG1(FLog::MouseCommandLifetime, "ScriptMouseCommand created: %p", this);
	mouse = Creatable<Instance>::create<Mouse>();
	mouse->setWorkspace(workspace);
}


// STUB: STUDIO 0x009c75d0
ScriptMouseCommand::~ScriptMouseCommand()
{
	FASTLOG1(FLog::MouseCommandLifetime, "ScriptMouseCommand destroyed: %p", this);
	mouse->setWorkspace(NULL);
}


// STUB: PLAYER 0x008b7ba0
// STUB: STUDIO 0x009c76a0
TextureId ScriptMouseCommand::getCursorId() const 
{
	return mouse->getIcon();
}

shared_ptr<MouseCommand> ScriptMouseCommand::onMouseDown(const UIEvent& uiEvent) 
{
	mouse->update(uiEvent);
	return shared_from(this);
}

void ScriptMouseCommand::onMouseHover(const UIEvent& uiEvent) 
{
	mouse->update(uiEvent);
}

// STUB: PLAYER 0x008b7bd0
// STUB: STUDIO 0x009c76d0
void ScriptMouseCommand::onMouseIdle(const UIEvent& uiEvent) 
{
	mouse->update(uiEvent);
}

shared_ptr<MouseCommand> ScriptMouseCommand::onMouseWheelForward(const UIEvent& uiEvent)
{
	mouse->update(uiEvent);
	return shared_from(this);
}

shared_ptr<MouseCommand> ScriptMouseCommand::onMouseWheelBackward(const UIEvent& uiEvent)
{
	mouse->update(uiEvent);
	return shared_from(this);
}

shared_ptr<MouseCommand> ScriptMouseCommand::onRightMouseDown(const UIEvent& uiEvent)
{
	mouse->update(uiEvent);
	return shared_from(this);
}

shared_ptr<MouseCommand> ScriptMouseCommand::onRightMouseUp(const UIEvent& uiEvent)
{
	mouse->update(uiEvent);
	return shared_from(this);
}

shared_ptr<MouseCommand> ScriptMouseCommand::onMouseUp(const UIEvent& uiEvent) 
{
	mouse->update(uiEvent);
	return shared_from(this);
}

shared_ptr<MouseCommand> ScriptMouseCommand::onPeekKeyDown(const UIEvent& uiEvent) 
{
	mouse->update(uiEvent);
	return shared_from(this);
}

// STUB: PLAYER 0x008b7e90
// STUB: STUDIO 0x009c7820
shared_ptr<MouseCommand> ScriptMouseCommand::onPeekKeyUp(const UIEvent& uiEvent) 
{
	mouse->update(uiEvent);
	return shared_from(this);
}

// FUNCTION: PLAYER 0x008b7c00
// FUNCTION: STUDIO 0x009c7700
const Name& ScriptMouseCommand::getName() const 
{
	// Just use the name of Mouse object
	return Mouse::className();
}

} // namespace
