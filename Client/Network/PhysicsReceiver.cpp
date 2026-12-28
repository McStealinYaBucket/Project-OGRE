/* PhysicsReceiver.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2008 ROBLOX Corporation, All Rights Reserved */

#include "PhysicsReceiver.h"
#include "decomp.h"

#include "Compressor.h"
#include "RakPeerInterface.h"
#include "NetworkSettings.h"

#include "Streaming.h"
#include "Replicator.h"
#include "Util.h"

#include "V8DataModel/PartInstance.h"
#include "V8DataModel/Workspace.h"
#include "V8DataModel/PhysicsService.h"

#include "V8World/World.h"
#include "V8World/Primitive.h"
#include "V8World/Assembly.h"
#include "V8World/Joint.h"
#include "v8world/Mechanism.h"

#include "util/standardout.h"

#include "PhysicsSender.h"

#include "AppDraw/DrawAdorn.h"
#include "Gui/Adorn.h"
#include <stack>
//- #include "util/MovementHistory.h"
#include "util/VarInt.h"
#include "Util/Quaternion.h"

using namespace RBX;
using namespace RBX::Network;

DYNAMIC_FASTFLAG(HumanoidFloorPVUpdateSignal)
DYNAMIC_FASTINTVARIABLE(DebugMovementPathNumTotalWayPoint, 1000)
DYNAMIC_FASTFLAG(SimpleHermiteSplineInterpolate)

namespace RBX { namespace Network {
	namespace PathBasedMovementDebug
	{
		NodeDebugInfo FirstNode = {Color3::blue(), 13, false};
		NodeDebugInfo CompressedBaselineCFrame = {Color3::orange(), 12, true};
		NodeDebugInfo PathNode = {Color3::yellow(), 6, true};
		NodeDebugInfo XPacketCompressedPathNode = {Color3::green(), 6, true};
		NodeDebugInfo InterpolateCFrameFromNode = {Color3::white(), 10, true};
		NodeDebugInfo InterpolateCFrame = {Color3::white(), 11, true};
		NodeDebugInfo VelocityNode = {Color3::red(), 5, false};
		NodeDebugInfo OldNode = {Color3::red(), 6, true};
		NodeDebugInfo CFrame = {Color3::white(), 5, true}; // regular cframe not from path based movement
	}
}}

//- void DeserializedTouchItem::process(Replicator& replicator)
//- {
//- STUB(0x7d000049);
//- }

//- PhysicsReceiver::PhysicsReceiver(Replicator* replicator, bool isServer)
//- {
//- STUB(0x7d00011d);
//- }

void PhysicsReceiver::setTime(Time now_)
{
    now = now_;
}

/*
	Format for a mechanism:

	>> MechanismAttributes
	>> PrimaryAssembly
	>> done
	while (!done)
	{
		>> ChildAssembly
		>> done
	}
*/

/*
void logItem(MechanismItem& item, RakNet::Time timeStamp)
{
	float y = item.getAssemblyItem(0).pv.position.translation.y;
	
	G3D::Log::common()->printf("%u\t", timeStamp);
	G3D::Log::common()->printf("%f", y);
	G3D::Log::common()->println("");
}
*/

void PhysicsReceiver::receiveMechanismCFrames(RakNet::BitStream& bitStream, RakNet::Time timeStamp, const RBX::RemoteTime& sendTime)
{
	STUB(0x7d000047);
}

void PhysicsReceiver::receiveMechanism(RakNet::BitStream& bitStream, PartInstance* rootPart, MechanismItem& item, RemoteTime remoteSendTime, int& numNodesInHistory)
{
	STUB(0x7d000046);
}

void PhysicsReceiver::readMovementHistory(RakNet::BitStream& bitStream, RemoteTime remoteSendTime, PartInstance* rootPart, MechanismItem& mechanismItem, int& numNodesInHistory)
{
	STUB(0x7d000045);
}


///////////////////////////////////////////////////////////////////////////////////////////////////////////

void PhysicsReceiver::readMechanismAttributes(RakNet::BitStream& bitStream, MechanismItem& historyItem)
{
	STUB(0x7d000044);
}

///////////////////////////////////////////////////////////////////////////////////////////////////////////

void PhysicsReceiver::readAssembly(RakNet::BitStream& bitstream, PartInstance* rootPart, MechanismItem& mechanismItem, bool crossPacketCompression)
{
	AssemblyItem& assemblyItem = mechanismItem.appendAssembly();
	assemblyItem.rootPart = shared_from<PartInstance>(rootPart);

    readPV(bitstream, assemblyItem, crossPacketCompression); 
    if (crossPacketCompression && rootPart)
    {
        // reuse the last translation (for now)
        assemblyItem.pv.position.translation = rootPart->getCoordinateFrame().translation;
    }

	readMotorAngles(bitstream, assemblyItem);

    if (rootPart)
    {
        addWayPointAdorn(assemblyItem.pv.position.translation, PathBasedMovementDebug::FirstNode);
    }

	if (rootPart)
	{
		RBXASSERT(rootPart->getPartPrimitive()->getAssembly());

		Primitive* primitive = rootPart->getPartPrimitive();
		Joint* toParent = rbx_static_cast<Joint*>(primitive->getEdgeToParent());

		// This joint could be null if the primitive still exists, but is no longer a child joint to parent

		if (toParent) {
			toParent->setPhysics();		// read on joint angles, etc.
		}
	}
}

void PhysicsReceiver::deserializeTouches(RakNet::BitStream& bitstream, const RakNet::SystemAddress& from, std::vector<TouchPair>& touchPairs)
{
	while (true)
	{
		TouchPair tp;
		if (!deserializeTouch(bitstream, from, tp))
			return;

		if (tp.p1 && tp.p2)
			touchPairs.push_back(tp);
	}
}

bool PhysicsReceiver::deserializeTouch(RakNet::BitStream& bitstream, const RakNet::SystemAddress& from, TouchPair& touchPair)
{
	STUB(0x7d000043);
	return bool();
}

void PhysicsReceiver::readTouches(RakNet::BitStream& bitstream, const RakNet::SystemAddress& from)
{
	while (true)
	{
		TouchPair tp;
		if (!deserializeTouch(bitstream, from, tp))
			return;

		if (tp.p1 && tp.p2)
			processTouchPair(tp);
	}
}

void PhysicsReceiver::processTouchPair(const TouchPair& tp)
{
	if (tp.type == TouchPair::Touch)
		tp.p1->reportTouch(tp.p2);
	else
		tp.p1->reportUntouch(tp.p2);

	// Send pair to other Replicators
	if (!physicsService)
		physicsService = shared_from(ServiceProvider::find<PhysicsService>(replicator));

	physicsService->onTouchStep(tp);
}

void PhysicsReceiver::readPV(RakNet::BitStream& bitStream, AssemblyItem& item, bool crossPacketCompression)
{
	STUB(0x7d000042);
}

void PhysicsReceiver::readCoordinateFrame(RakNet::BitStream& bitStream, CoordinateFrame& cFrame)
{
	STUB(0x7d000041);
}

void PhysicsReceiver::readVelocity(RakNet::BitStream& bitStream, Velocity& velocity)
{
	STUB(0x7d000040);
}

void PhysicsReceiver::readMotorAngles(RakNet::BitStream& bitStream, AssemblyItem& item)
{
	STUB(0x7d00003f);
}

void PhysicsReceiver::readCompactCFrame(RakNet::BitStream& bitStream, CompactCFrame& cFrame)
{
	STUB(0x7d00003e);
}

void PhysicsReceiver::setPhysics(const MechanismItem& item, const RBX::RemoteTime& remoteSendTime, const RakNet::TimeMS lagInMs, int numNodesInHistory)
{
	STUB(0x7d00003d);
}




////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////

void PhysicsReceiver::addWayPointAdorn(const Vector3& p, const PathBasedMovementDebug::NodeDebugInfo& info, const std::string& debugText)
{
	STUB(0x7d00003c);
}

void PhysicsReceiver::addVectorAdorn(const Vector3& start, const Vector3& end, const RBX::Color4& c)
{
	STUB(0x7d00003b);
}


bool PhysicsReceiver::okDistributedReceivePart(const shared_ptr<PartInstance>& part)
{
	STUB(0x7d000085);
	return bool();
}


bool PhysicsReceiver::receiveRootPart(shared_ptr<PartInstance>& part, RakNet::BitStream& inBitstream)
{
	bool answer = receivePart(part, inBitstream);

	if (part)
	{
		if (part->getPartPrimitive()->getAssembly()->computeIsGrounded())
		{
			part.reset();
		}
		else if (!okDistributedReceivePart(part))
		{
			part.reset();
		}
	}
	return answer;
}


bool PhysicsReceiver::receivePart(shared_ptr<PartInstance>& part, RakNet::BitStream& inBitstream)
{
	STUB(0x7d000084);
	return bool();
}


void PhysicsReceiver::renderPartMovementPath(Adorn* adorn)
{
	STUB(0x7d000083);
}

