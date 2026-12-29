/* Backpack.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2007 ROBLOX Corporation, All Rights Reserved */
#include "stdafx.h"

#include "V8DataModel/Backpack.h"
#include "V8DataModel/Hopper.h"
#include "V8DataModel/Workspace.h"
#include "Network/Player.h"
#include "Network/Players.h"
#include "V8DataModel/Script.h"
#include "V8DataModel/LocalScript.h"

#include "decomp.h"


// Reflection descriptors, from the 2013 initializers
namespace RBX {
}

namespace RBX {

const char* const sBackpack = "Backpack";		// STUB: PLAYER 0x007a2590
// FUNCTION: STUDIO 0x008a2b10
// rename class ultimately

Backpack::Backpack() 
{
	setName("Backpack");
}



/*	When scripts run in the backpack

	BaseScript:		1.	In HopperBin if local backpack		(runs local)
				2.	If backend Processing				(runs backend)

	LocalScript:3.	If local backpack					(runs local)
*/

// STUB: PLAYER 0x007a2640
// STUB: STUDIO 0x008a2c00
bool Backpack::scriptShouldRun(BaseScript* script)
{
	STUB(0x7d00000e);
	return bool();
}


}	// namespace
