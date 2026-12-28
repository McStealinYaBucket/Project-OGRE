/* CloneTool.h -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2005 ROBLOX Corporation, All Rights Reserved */

#pragma once
#include "V8Tree/Instance.h"

#include "V8DataModel/MouseCommand.h"

namespace RBX {

	class PartInstance;

	extern const char* const sCloneTool;
	class CloneTool : public Named<MouseCommand, sCloneTool>
	{
	private:
		shared_ptr<PartInstance> clonePart;

		/*override*/ void onMouseIdle(const UIEvent& uiEvent);
		/*override*/ const std::string getCursorName() const;
		/*override*/ shared_ptr<MouseCommand> onMouseDown(const UIEvent& uiEvent);

	public:
		CloneTool(Workspace* workspace);
		~CloneTool();

		/*override*/ shared_ptr<MouseCommand> isSticky() const {return Creatable<MouseCommand>::create<CloneTool>(workspace);}
		/*override*/ bool drawConnectors() const {return true;}			// default mouse command no draw connectors
	};




} // namespace RBX