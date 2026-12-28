/* PartDragTool.h -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2005 ROBLOX Corporation, All Rights Reserved */

#pragma once
#include "Util/G3DCore.h"
#include "V8Tree/Instance.h"

#include "V8DataModel/MouseCommand.h"

namespace RBX {

	class RunDragger;
	class MegaDragger;

	extern const char* const sPartDragTool;
	class PartDragTool : public Named<MouseCommand, sPartDragTool>
	{
	private:
		typedef Named<MouseCommand, sPartDragTool> Super;
	protected:
		std::auto_ptr<RunDragger> runDragger;		// does snapping
		std::auto_ptr<MegaDragger> megaDragger;		// does join / unJoin
		shared_ptr<Instance> selectIfNoDrag;
		Vector2 downPoint;
		bool dragging;
		Vector3 hitWorld;

		/*override*/ bool drawConnectors() const {return true;}			// default mouse command no draw connectors

	public:
		/////////////////////////////////////////////////////////
		// MouseCommand
		//
		/*override*/ shared_ptr<MouseCommand> onMouseDown(const UIEvent& uiEvent);
		/*override*/ void onMouseIdle(const UIEvent& uiEvent);
		/*override*/ void onMouseMove(const UIEvent& uiEvent);
		/*override*/ void onMouseDelta(const UIEvent& uiEvent);
		/*override*/ shared_ptr<MouseCommand> onMouseUp(const UIEvent& uiEvent);
		/*override*/ shared_ptr<MouseCommand> onKeyDown(const UIEvent& uiEvent);
		/*override*/ void render3dAdorn(Adorn* adorn);
		/*override*/ const std::string getCursorName() const {
			return dragging ? "GrabRotateCursor" : "DragCursor";
		}

		PartDragTool(	PartInstance* mousePart,
						const Vector3& hitPointWorld,
						Workspace* workspace,
						shared_ptr<Instance> selectIfNoDrag);

		~PartDragTool();
	};

} // namespace RBX