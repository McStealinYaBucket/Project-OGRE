/* GroupDragTool.h -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2005 ROBLOX Corporation, All Rights Reserved */

#pragma once
#include "Util/G3DCore.h"
#include "V8Tree/Instance.h"

#include "V8DataModel/MouseCommand.h"
#include "Tool/DragUtilities.h"

namespace RBX {

	class MegaDragger;

	extern const char* const sGroupDragTool;
	class GroupDragTool : public Named<MouseCommand, sGroupDragTool>
	{
	protected:
		std::auto_ptr<MegaDragger> megaDragger;
		Vector2 downPoint;
		bool dragging;
		Vector3 lastHit;

		/*override*/ bool drawConnectors() const {return true;}			// default mouse command no draw connectors

	public:
		/////////////////////////////////////////////////////////
		// MouseCommand
		//
		/*override*/ shared_ptr<MouseCommand> onKeyDown(const UIEvent& uiEvent);
		/*override*/ shared_ptr<MouseCommand> onMouseDown(const UIEvent& uiEvent);
		/*override*/ void onMouseIdle(const UIEvent& uiEvent);
		/*override*/ void onMouseMove(const UIEvent& uiEvent);
		/*override*/ shared_ptr<MouseCommand> onMouseUp(const UIEvent& uiEvent);
		/*override*/ const std::string getCursorName() const {
			return dragging ? "GrabRotateCursor" : "DragCursor";
		}

		GroupDragTool(	PartInstance* mousePart,
						const Vector3& hitPointWorld,
						const PartArray& partArray,
						Workspace* workspace);

		~GroupDragTool();
	};

} // namespace RBX