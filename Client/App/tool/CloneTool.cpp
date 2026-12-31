/* CloneTool.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2005 ROBLOX Corporation, All Rights Reserved */
#include "stdafx.h"

#include "Tool/CloneTool.h"
#include "Tool/PartDragTool.h"
#include "V8DataModel/PartInstance.h"
#include "V8DataModel/Workspace.h"
#include "Util/SoundService.h"
#include "FastLog.h"
LOGGROUP(MouseCommandLifetime)

namespace RBX {

const char* const sCloneTool = "Clone";

// FUNCTION: PLAYER 0x009813d0
// FUNCTION: STUDIO 0x00a4b570
CloneTool::CloneTool(Workspace* workspace)
	: Named<MouseCommand, sCloneTool>(workspace)
{
	FASTLOG1(FLog::MouseCommandLifetime, "CloneTool created: %p", this);	
}

// FUNCTION: PLAYER 0x00981240
// FUNCTION: STUDIO 0x00a4b3e0
CloneTool::~CloneTool()
{
	FASTLOG1(FLog::MouseCommandLifetime, "CloneTool destroyed: %p", this);	
}

void CloneTool::onMouseIdle(const UIEvent& uiEvent)


{
	clonePart = shared_from(getUnlockedPartByLocalCharacter(uiEvent));
}


// STUB: PLAYER 0x009816a0
// STUB: STUDIO 0x00a4b840
shared_ptr<MouseCommand> CloneTool::onMouseDown(const UIEvent& uiEvent)
{
	if (clonePart.get()) {
		//Vector3 oldPosition = clonePart->getCoordinateFrame().translation;
		
		//Shouldn't be able to clone something you can't create in a script
		if(shared_ptr<PartInstance> newPart = shared_polymorphic_downcast<PartInstance>(clonePart->clone(ScriptingCreator))){

			Instances instances;
			instances.push_back(newPart);
			workspace->insertInstances(instances, workspace, INSERT_TO_TREE, SUPPRESS_PROMPTS);	// only move up for safety

			ServiceProvider::create<Soundscape::SoundService>(workspace)->playSound(PING_SOUND);

			shared_ptr<PartDragTool> partTool = Creatable<MouseCommand>::create<PartDragTool>(	newPart.get(),
														newPart->getCoordinateFrame().translation,
														workspace,
														shared_ptr<Instance>());
			return partTool->onMouseDown(uiEvent);
		}
	}
	return shared_ptr<MouseCommand>();
}


// FUNCTION: PLAYER 0x00981300
// FUNCTION: STUDIO 0x00a4b4a0
const std::string CloneTool::getCursorName() const
{
	if (clonePart) {
		return "CloneOverCursor";
	}
	else {
		return "CloneCursor";
	}
}

} // namespace
