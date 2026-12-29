/* NullTool.h -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2005 ROBLOX Corporation, All Rights Reserved */

#pragma once
#include "Util/G3DCore.h"
#include "V8Tree/Instance.h"

#include "V8DataModel/MouseCommand.h"

namespace RBX {

	namespace Network {
		class Player;
	}

	// Super tool - combines click to move, etc.
	extern const char* const sNewNullTool;
	class NewNullTool : public Named<MouseCommand, sNewNullTool>
	{
	private:
		typedef Named<MouseCommand, sNewNullTool> Super;
		std::string cursor;
		bool hasWaypoint;
		Vector3 waypoint;

		bool isInFirstPerson();
		void getIndicatedPart(const UIEvent& uiEvent, const bool& clickEvent,
				PartInstance** instance, bool* clickable, Vector3* waypoint);
		/////////////////////////////////////////////////////////
		// MouseCommand
		//
		/*override*/ void onMouseIdle(const UIEvent& uiEvent);
		/*override*/ void onMouseHover(const UIEvent& uiEvent);
		/*override*/ shared_ptr<MouseCommand> onMouseDown(const UIEvent& uiEvent);
		/*override*/ shared_ptr<MouseCommand> onRightMouseDown(const UIEvent& uiEvent);
		/*override*/ const std::string getCursorName() const {return cursor;}
		/*override*/ shared_ptr<MouseCommand> isSticky() const {return Creatable<MouseCommand>::create<NewNullTool>(workspace);}
		/*override*/ shared_ptr<MouseCommand> onMouseUp(const UIEvent& uiEvent) {
			releaseCapture(); 
			return shared_from(this); 
		}
		/*override*/ shared_ptr<MouseCommand> onRightMouseUp(const UIEvent& uiEvent);

		/////////////////////////////////////////////////////////
		// IAdornable
		//
		/*override*/ bool shouldRender3dAdorn() const {return true;}
		/*override*/ void render3dAdorn(Adorn* adorn);

		void updateClickDetectorHover(const UIEvent& uiEvent);

	public:
		NewNullTool(Workspace* workspace);
		~NewNullTool();

	};

	// The plain one, for places without Lua clicks (STUDIO vtable 0x00c63a0c)
	extern const char* const sNullTool;
	class NullTool : public Named<MouseCommand, sNullTool>
	{
	private:
		/*override*/ shared_ptr<MouseCommand> onMouseUp(const UIEvent& uiEvent) {
			releaseCapture();
			return shared_from(this);
		}
		/*override*/ const std::string getCursorName() const {return "ArrowFarCursor";}
		/*override*/ shared_ptr<MouseCommand> isSticky() const {return Creatable<MouseCommand>::create<NullTool>(workspace);}
	public:
		NullTool(Workspace* workspace);
		~NullTool();
	};

} // namespace RBX