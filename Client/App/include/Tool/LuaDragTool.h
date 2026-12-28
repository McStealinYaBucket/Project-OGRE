/* LuaDragTool.h -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2005 ROBLOX Corporation, All Rights Reserved */

#pragma once
#include "Util/G3DCore.h"
#include "V8Tree/Instance.h"

#include "V8DataModel/MouseCommand.h"
#include "Tool/LuaDragger.h"
#include <boost/shared_ptr.hpp>

namespace RBX {

	class PartInstance;
	
	extern const char* const sLuaDragTool;
	class LuaDragTool : public Named<MouseCommand, sLuaDragTool>
	{
	private:
		boost::shared_ptr<LuaDragger> luaDragger;
		boost::weak_ptr<Instance> selectIfNoDrag;

		/////////////////////////////////////////////////////////
		// MouseCommand
		//
		/*override*/ void onMouseIdle(const UIEvent& uiEvent);
		/*override*/ void onMouseMove(const UIEvent& uiEvent);
		/*override*/ shared_ptr<MouseCommand> onMouseUp(const UIEvent& uiEvent);
		/*override*/ const std::string getCursorName() const;
		/*override*/ shared_ptr<MouseCommand> onKeyDown(const UIEvent& uiEvent);

	public:
		/*override*/ shared_ptr<MouseCommand> onMouseDown(const UIEvent& uiEvent);

		LuaDragTool(	PartInstance* mousePart,
						const Vector3& hitPointWorld,
						const std::vector<weak_ptr<PartInstance> >& partArray,
						Workspace* workspace,
						shared_ptr<Instance> selectIfNoDrag);

		~LuaDragTool();
	};

} // namespace RBX