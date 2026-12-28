/* RobloxStudio/MachineConfig.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/**
 * MachineConfig.cpp
 * Copyright (c) 2013 ROBLOX Corp. All Rights Reserved.
 */

#include "decomp.h"
#include "stdafx.h"
#include "MachineConfig.h"

// Roblox Headers
//- #include "MachineConfiguration.h"

// Roblox Studio Headers
#include "RobloxSettings.h"

MachineConfig* MachineConfig::machineConfig = NULL;
////////////////////////////////////////////////////////////////////////////////////

void MachineConfig::PostMachineConfiguration(bool authSuccess)
{
	STUB(0x7d00001e);
}
/////////////////////////////////////////////////////////////////////////////////

void AuthenticationHelper::checkAuthenticationChanged(bool ok)
{
	STUB(0x7e000001);
}
