/* PartDropTool.h -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2005 ROBLOX Corporation, All Rights Reserved */

#pragma once
#include "Util/G3DCore.h"
#include "V8Tree/Instance.h"

#include "Tool/PartDragTool.h"
#include "Tool/ICancelableTool.h"
#include <boost/shared_ptr.hpp>

namespace RBX {

	extern const char* const sPartDropTool;
	class PartDropTool 
		: public Named<PartDragTool, sPartDropTool>
		, public ICancelableTool
	{
	private:
		typedef Named<PartDragTool, sPartDropTool> Super;
	public:
		/////////////////////////////////////////////////////////
		// MouseCommand
		//
		/*override*/ void onMouseDelta(const UIEvent& uiEvent);
		/*override*/ shared_ptr<MouseCommand> onMouseDown(const UIEvent& uiEvent);
		///*override*/ MouseCommand* onMouseUp(const UIEvent& uiEvent);
		/*override*/ shared_ptr<MouseCommand> onKeyDown(const UIEvent& uiEvent);
		/*override*/const std::string getCursorName() const	{return MouseCommand::isAdvArrowToolEnabled() ? "advClosed-hand" : "DropCursor";}

		/////////////////////////////////////////////////////////
		// ICancelableTool
		//
		/*override*/ shared_ptr<MouseCommand>  onCancelOperation();
	
		PartDropTool(	PartInstance* mousePart,
						const Vector3& hitPointWorld,
						Workspace* workspace,
						shared_ptr<Instance> selectIfNoDrag);

		~PartDropTool();

	private:
		Vector3 hitLocal;
	};

} // namespace RBX