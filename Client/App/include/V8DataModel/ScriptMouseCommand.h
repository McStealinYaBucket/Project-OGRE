/* ScriptMouseCommand.h -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2007 ROBLOX Corporation, All Rights Reserved */

#pragma once
#include "V8Tree/Instance.h"
#include "Util/ContentId.h"

#include "V8DataModel/MouseCommand.h"

namespace RBX {

class Mouse;

// A command to interface the generic, scriptable HopperBin to the RBX command architecture
class ScriptMouseCommand : public MouseCommand
{
private:
	shared_ptr<Mouse> mouse;		// A scriptable representation of the Mouse

public:
	ScriptMouseCommand(Workspace* workspace);
	~ScriptMouseCommand();

	shared_ptr<Mouse> getMouse() {return mouse;}

	virtual TextureId getCursorId() const;

	/*override*/ shared_ptr<MouseCommand> onMouseDown(const UIEvent& uiEvent);

	/*override*/ void onMouseHover(const UIEvent& uiEvent);

	/*override*/ void onMouseIdle(const UIEvent& uiEvent);
		
	/*override*/ shared_ptr<MouseCommand> onMouseWheelForward(const UIEvent& uiEvent);
	/*override*/ shared_ptr<MouseCommand> onMouseWheelBackward(const UIEvent& uiEvent);

	/*override*/ shared_ptr<MouseCommand> onRightMouseDown(const UIEvent& uiEvent);
	/*override*/ shared_ptr<MouseCommand> onRightMouseUp(const UIEvent& uiEvent);

	/*override*/ shared_ptr<MouseCommand> onMouseUp(const UIEvent& uiEvent);

	/*override*/ shared_ptr<MouseCommand> onPeekKeyDown(const UIEvent& uiEvent);
	/*override*/ shared_ptr<MouseCommand> onPeekKeyUp(const UIEvent& uiEvent);

	/*override*/ const Name& getName() const;
};

} // namespace