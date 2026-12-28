/* GrabTool.h -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2005 ROBLOX Corporation, All Rights Reserved */

#pragma once
#include "V8Tree/Instance.h"

#include "V8DataModel/MouseCommand.h"

namespace RBX {

	extern const char* const sGrabTool;
	class GrabTool : public Named<MouseCommand, sGrabTool>
	{
	private:
		std::string cursor;

		/////////////////////////////////////////////////////////
		// MouseCommand
		//
		/*override*/ void onMouseIdle(const UIEvent& uiEvent);
		/*override*/ void onMouseHover(const UIEvent& uiEvent);
		/*override*/ shared_ptr<MouseCommand> onMouseDown(const UIEvent& uiEvent);
		/*override*/ const std::string getCursorName() const {return cursor;}

		/*override*/ bool drawConnectors() const {return true;}			// default mouse command no draw connectors

	public:
		GrabTool(Workspace* workspace);
		~GrabTool();

		/*override*/ shared_ptr<MouseCommand> isSticky() const {return Creatable<MouseCommand>::create<GrabTool>(workspace);}
	};

} // namespace RBX