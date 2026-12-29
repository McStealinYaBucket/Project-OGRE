/* App/v8world/IMoving.cpp -- October 2013. Asserts: makeMoving :18, checkSleep :40/:50, IMovingManager :87-88/:109; the
   dtor's is inline at IMoving.h:33. FLog::GfxClustersFull is PLAYER 0x00de3f58 (registered in FastLogSettings.cpp). */
#include "stdafx.h"
#include "V8World/IMoving.h"
#include "rbx/Debug.h"
#include "FastLog.h"
#include "FastLog.h"
LOGGROUP(GfxClusters)
LOGGROUP(GfxClustersFull)
namespace RBX {
	IMoving::IMoving()
		: iMovingManager(NULL)
		, stepsToSleep(0) {
	}
	// FUNCTION: PLAYER 0x00822e00
	// FUNCTION: STUDIO 0x00916d20
	void IMoving::makeMoving() {
		RBXASSERT(stepsToSleep > 0);  // IMoving.cpp:18
		onSleepingChanged(false);
		if (iMovingManager != NULL)
			iMovingManager->moving.insert(this);
	}

	// STUB: PLAYER 0x00822e80
	// STUB: STUDIO 0x00916da0
	void IMoving::setMovingManager(IMovingManager* manager)
	{
		if (iMovingManager != NULL)
			iMovingManager->remove(this);
		iMovingManager = manager;
		if (manager != NULL && stepsToSleep > 0)
			makeMoving();
	}


	// FUNCTION: PLAYER 0x00822bc0
	// FUNCTION: STUDIO 0x00916960
	bool IMoving::checkSleep()
	{
		RBXASSERT(stepsToSleep > 0);  // IMoving.cpp:40
		if (!isInContinousMotion())
		{
			if (stepsToSleep > 1)
			{
				--stepsToSleep;
				return false;
			}


			RBXASSERT(stepsToSleep == 1);  // IMoving.cpp:50
			stepsToSleep = 0;
			onSleepingChanged(true);
			return true;
		}
		return false;
	}

	// FUNCTION: PLAYER 0x00822ef0
	// FUNCTION: STUDIO 0x00916e10
	void IMoving::notifyMoved()
	{
		FASTLOG1(FLog::GfxClustersFull, "notifyMoved on part %p", this);
		if (stepsToSleep == 0) {
			stepsToSleep = 30;
			makeMoving();
		}
		else {
			stepsToSleep = 30;
		}
	}

	void IMoving::forceSleep()
	{
		stepsToSleep = 0;
		if (iMovingManager != NULL)
			iMovingManager->remove(this);
	}

	IMovingManager::IMovingManager()
		: moving()
		, current(moving.end())
	{
	}

	// STUB: PLAYER 0x00822f80
	// STUB: STUDIO 0x00916ed0
	IMovingManager::~IMovingManager()
	{
	}

	void IMovingManager::remove(IMoving* m)
	{
		if (current != moving.end() && *current == m)
			++current;
		moving.erase(m);
	}

	bool IMovingManager::contains(IMoving* m) const
	{
		return moving.find(m) != moving.end();
	}

} // namespace RBX

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX {
}

// --- 2016 members 2013 code calls: functions ours lacked (wave 25; from the March 2016 source, STUB until the bytes agree) ---
#include "v8datamodel/PartInstance.h"

#include "v8world/Assembly.h"
#include "network/NetworkOwner.h"
#include "decomp.h"
namespace RBX {
//- IMoving::~IMoving()
//- {
//- STUB(0x7d000155);
//- }

/////////////////////////////////////////////////////////
//- const MovementHistory& IMoving::getMovementHistory() const
//- {
//- STUB(0x7d0000ab);
//- static MovementHistory value; return value;
//- }

void IMoving::clearMovementHistory()
{
	STUB(0x7d0000aa);
}

void IMoving::addMovementNode(const CoordinateFrame& cFrame, const Velocity& velocity, const Time& timeStamp)
{
	STUB(0x7d0000a9);
}

void IMoving::setLastCFrame(const CoordinateFrame& cFrame)
{
	STUB(0x7d0000a8);
}

const CoordinateFrame& IMoving::getLastCFrame(const CoordinateFrame& defaultCFrame) const
{
	STUB(0x7d0000a7);
	static CoordinateFrame value; return value;
}

void IMoving::setLastUpdateTime(const Time& time)
{
	STUB(0x7d0000a6);
}

const Time& IMoving::getLastUpdateTime() const
{
	STUB(0x7d0000a5);
	static Time value; return value;
}

void IMovingManager::moved(IMoving* iMoving)
{
	moving.insert(iMoving);
}

// STUB: PLAYER 0x00822cc0
// STUB: STUDIO 0x00916be0
void IMovingManager::onMovingHeartbeat()		// put parts to sleep here if not moving for a long time, notify
{
    if(moving.size() > 0)
        FASTLOG(FLog::GfxClusters, "Moving heartbeat!");
    
	RBXASSERT(current == moving.end());
	current = moving.begin();
	while (current != moving.end()) 
	{
		IMoving* iMoving = *current;
		if (iMoving->checkSleep())
			remove(iMoving);
		else
			++current;
	}
}

void IMovingManager::updateHistory()
{
	STUB(0x7d0000a4);
}
}
// --- end of 2016 members ---
