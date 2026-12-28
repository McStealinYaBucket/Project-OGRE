/* GroupDropTool.h -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2005 ROBLOX Corporation, All Rights Reserved */

#pragma once
#include "V8Tree/Instance.h"

#include "Tool/GroupDragTool.h"
#include "Tool/ICancelableTool.h"
#include "Tool/DragUtilities.h"

namespace RBX {

	class MegaDragger;

	extern const char* const sGroupDropTool;
	class GroupDropTool 
		: public Named<GroupDragTool, sGroupDropTool>
		, public ICancelableTool
	{
	private:
		typedef Named<GroupDragTool, sGroupDropTool> Super;
	public:
		/////////////////////////////////////////////////////////
		// MouseCommand
		//
		///*override*/ void onMouseDelta(const UIEvent& uiEvent);
		/*override*/ shared_ptr<MouseCommand> onKeyDown(const UIEvent& uiEvent);
		/*override*/ shared_ptr<MouseCommand> onMouseDown(const UIEvent& uiEvent);
		/*override*/ shared_ptr<MouseCommand> onMouseUp(const UIEvent& uiEvent);
		/*override*/const std::string getCursorName() const	{return MouseCommand::isAdvArrowToolEnabled() ? "advClosed-hand" : "DropCursor";}
		
		/////////////////////////////////////////////////////////
		// ICancelableTool
		//
		/*override*/ shared_ptr<MouseCommand> onCancelOperation();

		GroupDropTool(	PartInstance* mousePart,
						const PartArray& partArray,
						Workspace* workspace,
						bool suppressPartsAlign = false);

		~GroupDropTool();
	};

} // namespace RBX