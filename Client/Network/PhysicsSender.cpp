/* PhysicsSender.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2008 ROBLOX Corporation, All Rights Reserved */

#include "PhysicsSender.h"
#include "decomp.h"
#include "Replicator.h"
#include "Compressor.h"
#include "RakNetStatistics.h"
#include "ConcurrentRakPeer.h"
#include "Util.h"

#include "util/profiling.h"
#include "util/ObscureValue.h"

#include "V8Kernel/Constants.h"
#include "V8DataModel/Workspace.h"
#include "V8DataModel/PartInstance.h"

#include "V8World/World.h"
#include "V8World/Primitive.h"
#include "V8World/Assembly.h"
#include "V8World/Mechanism.h"
#include "V8DataModel/DataModel.h"
#include "RoundRobinPhysicsSender.h"
#include "V8DataModel/PhysicsService.h"

using namespace RBX;
using namespace RBX::Network;

FASTINTVARIABLE(NumPhysicsTouchPacketsPerStep, 1)
DYNAMIC_FASTINTVARIABLE(NumPhysicsPacketsPerStep, 1)
DYNAMIC_FASTINTVARIABLE(PhysicsSenderRate, 15)
DYNAMIC_FASTFLAG(CleanUpInterpolationTimestamps)

class PhysicsSender::Job : public ReplicatorJob
{
	weak_ptr<PhysicsSender> physicsSender;
	ObscureValue<float> physicsSendRate;
	PacketPriority packetPriority;
	unsigned int skipSteps;

public:
	Job(shared_ptr<PhysicsSender> physicsSender)
		:ReplicatorJob("Replicator SendPhysics", physicsSender->replicator, DataModelJob::PhysicsOut) 
		,physicsSender(physicsSender)
		,physicsSendRate(replicator->settings().getPhysicsSendRate())
		,packetPriority(replicator->settings().getPhysicsSendPriority())
		,skipSteps(0)
	{
	STUB(0x7d000013);
}

private:

	Time::Interval sleepTime(const Stats& stats)
	{
		return computeStandardSleepTime(stats, physicsSendRate);
	}

	virtual Error error(const Stats& stats)
	{
	STUB(0x7d000012);
	return Error();
}

	virtual TaskScheduler::StepResult stepDataModelJob(const Stats& stats) 
	{
	STUB(0x7d000011);
	return TaskScheduler::StepResult();
}
};


class PhysicsSender::TouchJob : public ReplicatorJob
{
	weak_ptr<PhysicsSender> physicsSender;
	float sendRate;
	PacketPriority packetPriority;
public:
	//- TouchJob(shared_ptr<PhysicsSender> physicsSender)
//- :ReplicatorJob("Replicator SendTouches", physicsSender->replicator, DataModelJob::PhysicsOut)
//- ,physicsSender(physicsSender)
//- ,sendRate(replicator->settings().touchSendRate)
//- ,packetPriority(replicator->settings().getPhysicsSendPriority())
//- {
//- STUB(0x7d000010);
//- }

private:

	Time::Interval sleepTime(const Stats& stats)
	{
		return computeStandardSleepTime(stats, sendRate);
	}

	//- virtual Error error(const Stats& stats)
//- {
//- if (canSendPacket(replicator, packetPriority))
//- if(shared_ptr<PhysicsSender> safePhysicsSender = physicsSender.lock())
//- if (safePhysicsSender->pendingTouchCount() > 0)
//- return computeStandardErrorCyclicExecutiveSleeping(stats, sendRate);
//- Error error;
//- return error;
//- }

	virtual TaskScheduler::StepResult stepDataModelJob(const Stats& stats) 
	{
		if(shared_ptr<PhysicsSender> safePhysicsSender = physicsSender.lock()){
			safePhysicsSender->sendTouches(packetPriority);
			return TaskScheduler::Stepped;
		}
		return TaskScheduler::Done;
	}
};

size_t PhysicsSender::pendingTouchCount()
{ 
	return physicsService->pendingTouchCount();
}

template<typename T> 
void PhysicsSender::writeTouches(RakNet::BitStream& bitStream, unsigned int maxBitStreamSize, T& touchPairList)
{
	RBX::SystemAddress addr = RakNetToRbxAddress(replicator.remotePlayerId);
	typename T::iterator iter;
	for (iter = touchPairList.begin(); iter != touchPairList.end(); ++iter)
	{
		if (iter->originator == addr)
			continue;

		const bool touched = iter->type == TouchPair::Touch;

		int byteStart = bitStream.GetNumberOfBytesUsed();

		replicator.serializeId(bitStream, iter->p1.get());
		replicator.serializeId(bitStream, iter->p2.get());
		bitStream << touched;

		if (replicator.settings().printTouches) {
			if (touched) {
				RBX::StandardOut::singleton()->printf(RBX::MESSAGE_SENSITIVE, 
					"Replication: Touch:%s->%s >> %s, bytes: %d", 
					iter->p1->getName().c_str(), 
					iter->p2->getName().c_str(), 
					RakNetAddressToString(replicator.remotePlayerId).c_str(),
					bitStream.GetNumberOfBytesUsed()-byteStart
					);
			} else {
				RBX::StandardOut::singleton()->printf(RBX::MESSAGE_SENSITIVE, 
					"Replication: Untouch:%s->%s >> %s, bytes: %d", 
					iter->p1->getName().c_str(), 
					iter->p2->getName().c_str(), 
					RakNetAddressToString(replicator.remotePlayerId).c_str() ,
					bitStream.GetNumberOfBytesUsed()-byteStart
					);
			}
		}

		if (bitStream.GetNumberOfBytesUsed() > maxBitStreamSize)
			break;
	}

	if (iter == touchPairList.end())	
		touchPairList.clear();
	else
		touchPairList.erase(touchPairList.begin(), iter);
}


void PhysicsSender::sendTouches(PacketPriority packetPriority)
{
	STUB(0x7d000093);
};

//- PhysicsSender::PhysicsSender(Replicator& replicator)
//- {
//- STUB(0x7d000138);
//- };

void PhysicsSender::start(shared_ptr<PhysicsSender> physicsSender) 
{
	STUB(0x7d000091);
}

PhysicsSender::~PhysicsSender()
{
	TaskScheduler::singleton().remove(job);
	job.reset();
	TaskScheduler::singleton().remove(touchJob);
	touchJob.reset();
}

/*
	Format for a mechanism:

	>> MechanismAttributes
	>> PrimaryAssembly
	>> done
	while (!done)
	{
		>> ChildPart
		>> ChildAssembly
		>> done
	}
*/


//////////////////////////////////////////////////////////////////////////////////////////////////////////////

Compressor::CompressionType PhysicsSender::getCompressionType(const Assembly* assembly, bool detailed)
{
	STUB(0x7d000090);
	return Compressor::CompressionType();
}

void PhysicsSender::sendChildPrimitiveCoordinateFrame(Primitive *prim, RakNet::BitStream* bitStream, Replicator *replicator, Compressor::CompressionType compressionType)
{
	STUB(0x7d00008f);
}

void PhysicsSender::sendMechanismCFrames(RakNet::BitStream& bitStream, const PartInstance* part, bool detailed)
{
	STUB(0x7d00008e);
}

void PhysicsSender::sendMechanism(RakNet::BitStream& bitStream, const PartInstance* part, bool detailed, const Time& lastSendTime, CoordinateFrame& lastSendCFrame, float& accumulatedError, const PartInstance* playerHead)
{
	STUB(0x7d00008d);
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////

bool PhysicsSender::writeMovementHistory(RakNet::BitStream& bitStream, const MovementHistory& history, const Assembly* assembly, const Time& lastSendTime, CoordinateFrame& lastSendCFrame, bool& hasMovement, Compressor::CompressionType compressionType, float& accumulatedError, const PartInstance* playerHead)
{
    hasMovement = true;
    return false; // client will not use path based part movement
}

void PhysicsSender::writeMechanismAttributes(RakNet::BitStream& bitStream, const Assembly* assembly)
{
	bool hasState = (assembly->getNetworkHumanoidState() != 0);
	bitStream << hasState;
	if (hasState) {
		bitStream << assembly->getNetworkHumanoidState();
	}
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////











































































void PhysicsSender::sendChildAssembly(RakNet::BitStream* bitStream, const Assembly* assembly, Compressor::CompressionType compressionType)
{
	RakNet::BitStream& bitStreamRef = *bitStream;
	const PartInstance* part = PartInstance::fromConstAssembly(assembly);
	RBXASSERT(part);

	// send only if we can serialize the part id
	if (replicator.canSerializeId(part))
	{
		bitStreamRef << false;		// token - not done with child assemblies
		replicator.serializeId(bitStreamRef, part);
		writeAssembly(bitStreamRef, assembly, compressionType);
	}

}

void PhysicsSender::addChildRotationError(const Assembly* assembly, float& accumulatedError)
{
    const PartInstance* part = PartInstance::fromConstAssembly(assembly);
    RBXASSERT(part);
    accumulatedError += part->getRotationalVelocity().magnitude();
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////

void PhysicsSender::writeAssembly(RakNet::BitStream& bitStream, const Assembly* assembly, Compressor::CompressionType compressionType, bool crossPacketCompression)
{
    writePV(bitStream, assembly, compressionType, crossPacketCompression);
	writeMotorAngles(bitStream, assembly, compressionType);
}


///////////////////////////////////////////////////////////////////////////////////////////////////////
void PhysicsSender::writePV(RakNet::BitStream& bitStream, const Assembly* a, Compressor::CompressionType compressionType, bool crossPacketCompression)
{
	STUB(0x7d00008c);
}

void PhysicsSender::writeCoordinateFrame(RakNet::BitStream& bitStream, const CoordinateFrame& cFrame, Compressor::CompressionType compressionType)
{
	STUB(0x7d00008b);
}

void PhysicsSender::writeVelocity(RakNet::BitStream& bitStream, const Velocity& velocity)
{
	STUB(0x7d00008a);
}
///////////////////////////////////////////////////////////////////////////////////////////////////////

void PhysicsSender::writeMotorAngles(RakNet::BitStream& bitStream, const Assembly* assembly, Compressor::CompressionType compressionType)
{
	STUB(0x7d000089);
}

void PhysicsSender::writeCompactCFrame(RakNet::BitStream& bitStream, const CompactCFrame& cFrame, Compressor::CompressionType compressionType)
{
	bool hasTranslation = !cFrame.translation.isZero();
	bool isSimpleZAngle = G3D::fuzzyEq(fabs(cFrame.getAxis().z), 1.0f);
	bool hasRotation = !G3D::fuzzyEq(cFrame.getAngle(), 0.0f);

	// common simple surface normal motor
	if(!hasTranslation && hasRotation && isSimpleZAngle) 
	{
		bitStream.Write1();
		unsigned char byteAngle = Math::rotationToByte(cFrame.getAxis().z * cFrame.getAngle());
		bitStream << byteAngle;
	}
	else
	{
		bitStream.Write0();
		// two bits, has trans, and hasrot
		bitStream << hasTranslation;
		bitStream << hasRotation;

		if(hasTranslation)
		{
			Compressor::writeTranslation(bitStream, cFrame.translation, compressionType);
		}
		if(hasRotation)
		{
			Vector3 axis = cFrame.getAxis();
            bitStream.WriteVector(axis.x, axis.y, axis.z); // would be nice to use WriteNormVector, but it's broken. (gives out NANs in certain situations, it needs fixing)

			unsigned char byteAngle = Math::rotationToByte(cFrame.getAngle()); // todo: losing one bit here, angle is always positive.
			bitStream << byteAngle;
		}
	}

}



//////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////

bool PhysicsSender::canSend(const PartInstance* part, const Assembly* assembly, RakNet::BitStream& bitStream) 
{
	STUB(0x7d000088);
	return bool();
}

bool PhysicsSender::sendPhysicsData(RakNet::BitStream& bitStream, const PartInstance* part, bool detailed, const Time& lastSendTime, CoordinateFrame& lastSendCFrame, float& accumulatedError, const PartInstance* playerHead)
{
	STUB(0x7d000087);
	return bool();
}


