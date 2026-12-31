/* HammerTool.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2005 ROBLOX Corporation, All Rights Reserved */
#include "stdafx.h"

#include "Tool/HammerTool.h"
#include "V8DataModel/Workspace.h"
#include "V8DataModel/PartInstance.h"
#include "V8DataModel/Explosion.h"
#include "V8World/Primitive.h"
#include "Util/SoundService.h"
#include "FastLog.h"
LOGGROUP(MouseCommandLifetime)
#include "Util/SoundWorld.h"
#include "SelectState.h"

namespace RBX {

	
//////////////////////////////////////////////////////////////////////////////

const char* const sHammerTool = "Hammer";

// FUNCTION: PLAYER 0x00980b50
// FUNCTION: STUDIO 0x00a4acf0
HammerTool::HammerTool(Workspace* workspace)
	: Named<MouseCommand, sHammerTool>(workspace)
{
	FASTLOG1(FLog::MouseCommandLifetime, "HammerTool created: %p", this);
}

// FUNCTION: PLAYER 0x00980a40
// FUNCTION: STUDIO 0x00a4abe0
HammerTool::~HammerTool()
{
	FASTLOG1(FLog::MouseCommandLifetime, "HammerTool destroyed: %p", this);
}


// FUNCTION: PLAYER 0x00980cc0
// FUNCTION: STUDIO 0x00a4ae60
void HammerTool::onMouseIdle(const UIEvent& uiEvent)
{
	hammerPart = shared_from(getUnlockedPartByLocalCharacter(uiEvent));
}


// STUB: PLAYER 0x00980d60
// STUB: STUDIO 0x00a4af00
shared_ptr<MouseCommand> HammerTool::onMouseDown(const UIEvent& uiEvent)
{
	if (hammerPart) {
		shared_ptr<Explosion> explosion = Creatable<Instance>::create<Explosion>();
		explosion->setVisualOnly();
		explosion->setParent(workspace);

		hammerPart->setParent(NULL);
		ServiceProvider::create<Soundscape::SoundService>(workspace)->playSound(BOMB_SOUND);
	}
	return shared_ptr<MouseCommand>();
}

// FUNCTION: PLAYER 0x00980b00
// FUNCTION: STUDIO 0x00a4aca0
const std::string HammerTool::getCursorName() const
{
	return hammerPart ? "HammerOverCursor" : "HammerCursor";
}


void HammerTool::render3dAdorn(Adorn* adorn)
{
	Super::render3dAdorn(adorn);

	if (hammerPart) {
		hammerPart->render3dSelect(adorn, SELECT_LIMIT);
	}
}

} // Namespace