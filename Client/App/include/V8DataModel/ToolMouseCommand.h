/* ToolMouseCommand.h -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2007 ROBLOX Corporation, All Rights Reserved */

#pragma once
#include "V8Tree/Instance.h"

#include "V8DataModel/ScriptMouseCommand.h"

namespace RBX {

// A generic mouse command associated with a Tool - fires events to Tool for activation, etc.

	class Tool;
	class Mouse;

	extern const char* const sToolMouseCommand;
	class ToolMouseCommand : public Named<ScriptMouseCommand, sToolMouseCommand>
	{
	private:
		typedef Named<ScriptMouseCommand, sToolMouseCommand> Super;
		shared_ptr<Tool> tool;
		rbx::signals::scoped_connection toolUnequipped;	

		bool mouseIsDown;

		void onEvent_ToolUnequipped();

		void updateTargetPoint(const UIEvent& uiEvent, bool replicate);
		
		bool tryClickable(const UIEvent& uiEvent, shared_ptr<PartInstance> part);

	public:
		ToolMouseCommand(Workspace* workspace, Tool* tool);

		~ToolMouseCommand()
		{
		}

		/*override*/ shared_ptr<MouseCommand> onMouseDown(const UIEvent& uiEvent);
		/*override*/ shared_ptr<MouseCommand> onRightMouseDown(const UIEvent& uiEvent);

		/*override*/ void onMouseHover(const UIEvent& uiEvent); 

		/*override*/ void onMouseIdle(const UIEvent& uiEvent); 

		/*override*/ shared_ptr<MouseCommand> onMouseUp(const UIEvent& uiEvent); 
		/*override*/ shared_ptr<MouseCommand> onRightMouseUp(const UIEvent& uiEvent); 

	};

} // namespace