/* App/v8datamodel/PhysicsInstructions.cpp -- October 2013. See include/V8DataModel/PhysicsInstructions.h
   for evidence. The two radius changers assert on lines 55 and 63 (strings PLAYER 0x00b79d90/0x00b79e68);
   VC9 emits them before the constructor. */

#include "stdafx.h"

#include "V8DataModel/PhysicsInstructions.h"
#include "V8DataModel/PhysicsSettings.h"
#include "Network/Player.h"
#include "FastLog.h"
LOGGROUP(CyclicExecutiveThrottling)
#include "V8DataModel/Humanoid.h"
#include "V8DataModel/TeleportService.h"

namespace RBX {

// FUNCTION: PLAYER 0x0084d2f0
// FUNCTION: STUDIO 0x009a4fe0
PhysicsInstructions::PhysicsInstructions()
	: averageDt(30, 1.0)
	, averageDutyDt(30, 1.0)
	, timeSinceLastRadiusChange(0.0)
	, throttleTimer(0.0)
	, throttleAdjustTime(PhysicsSettings::singleton().getThrottleAdjustTime())
	, requestedDutyPercent(0.0)
	, bandwidthExceeded(false)
	, networkBufferHealth(1.0)
{
}




















// FUNCTION: PLAYER 0x0084cb70
// FUNCTION: STUDIO 0x009a4b40
void PhysicsInstructions::changeSimulationRadius(Network::Player* dPhysPlayer, float change)
{
	timeSinceLastRadiusChange = 0.0;
	RBXASSERT(dPhysPlayer);
	dPhysPlayer->setSimulationRadius(dPhysPlayer->simulationRadius * change);
}

// FUNCTION: PLAYER 0x0084cbe0
// FUNCTION: STUDIO 0x009a4bb0
void PhysicsInstructions::changeMaxSimulationRadius(Network::Player* dPhysPlayer, float change)
{
	RBXASSERT(dPhysPlayer);
	dPhysPlayer->setMaxSimulationRadius(dPhysPlayer->maxSimulationRadius * change);
}

} // namespace RBX

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX {
}

// --- 2016 members 2013 code calls: functions ours lacked (wave 25; from the March 2016 source, STUB until the bytes agree) ---
#include "V8DataModel/PhysicsInstructions.h"		// TODO - minimize these includes, and in the .h file
#include "V8DataModel/Workspace.h"
#include "V8World/World.h"
#include "decomp.h"
namespace RBX {
double PhysicsInstructions::dPhysicsServerDutyPercent()
{
	// 3/11/09 - changed from 0.15 to 0.10
	// 11/28/12 - changed from 0.10 to 0.40 under a FASTFLAG to ease up iPad players' lives
	return 0.60;
}


double PhysicsInstructions::dPhysicsClientDutyPercent() {return 0.40;}

// note this is higher than normal
double PhysicsInstructions::dPhysicsClientEThrottleDutyPercent() {return 0.60;}

// note this is higher than normal

// dt	  : timespanSinceLastStep.seconds();
// dutyDt : timespanOfLastStep.seconds();

//- void PhysicsInstructions::setThrottlesBase(RBX::Network::Player* dPhysPlayer, Workspace* workspace, bool realTimePerfOK, bool dutyPerfOK, double avgDutyPercent, double dt)
//- {
//- STUB(0x7d00000c);
//- }

//- void PhysicsInstructions::setCyclicThrottles(RBX::Network::Player* dPhysPlayer, Workspace* workspace, double cyclicDt, double dt, double dutyDt)
//- {
//- STUB(0x7d00000b);
//- }

//- void PhysicsInstructions::setThrottles(RBX::Network::Player* dPhysPlayer, Workspace* workspace, double dt, double dutyDt)
//- {
//- STUB(0x7d00000a);
//- }
}
// --- end of 2016 members ---
