/* DirectPhysicsReceiver.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2008 ROBLOX Corporation, All Rights Reserved */

#include "DirectPhysicsReceiver.h"
#include "decomp.h"
#include "Compressor.h"
#include "GetTime.h"
#include "NetworkSettings.h"

#include "Streaming.h"
#include "Replicator.h"

#include "V8DataModel/PartInstance.h"
#include "V8DataModel/Workspace.h"

#include "V8World/World.h"
#include "V8World/Primitive.h"
#include "V8World/Assembly.h"
#include "util/standardout.h"

#include <boost/utility/enable_if.hpp>
#include <boost/type_traits.hpp>

DYNAMIC_FASTFLAG(PhysicsSenderUseOwnerTimestamp)
DYNAMIC_FASTFLAG(CleanUpInterpolationTimestamps)
SYNCHRONIZED_FASTFLAG(PhysicsPacketSendWorldStepTimestamp)

using namespace RBX;
using namespace RBX::Network;

//- void DirectPhysicsReceiver::receivePacket(RakNet::BitStream& inBitstream, RakNet::Time timeStamp, ReplicatorStats::PhysicsReceiverStats* _stats)
//- {
//- STUB(0x7d000009);
//- }