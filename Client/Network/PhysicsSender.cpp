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
#include "Network/CompactCFrame.h"
#include <boost/bind.hpp>
using namespace RBX;
using namespace RBX::Network;
FASTINTVARIABLE(NumPhysicsTouchPacketsPerStep, 1)
DYNAMIC_FASTINTVARIABLE(NumPhysicsPacketsPerStep, 1)
DYNAMIC_FASTINTVARIABLE(PhysicsSenderRate, 15)
DYNAMIC_FASTFLAG(CleanUpInterpolationTimestamps)
DYNAMIC_FASTFLAG(PhysicsSenderUseTrySerializeId)
class PhysicsSender::Job : public ReplicatorJob
{
	weak_ptr<PhysicsSender> physicsSender;
	float physicsSendRate;
	PacketPriority packetPriority;
public:
	// STUB: PLAYER 0x005df070
	// STUB: STUDIO 0x00676c50
	Job(shared_ptr<PhysicsSender> physicsSender)
		:ReplicatorJob("Net SendPhysics", physicsSender->replicator, DataModelJob::PhysicsOut)
		,physicsSender(physicsSender)
		,physicsSendRate(replicator->settings().m_unk0x108)
		,packetPriority(static_cast<PacketPriority>(replicator->settings().m_unk0xd4))
	{
	}
private:
	// FUNCTION: PLAYER 0x005df150
	// FUNCTION: STUDIO 0x00676d30
	Time::Interval sleepTime(const Stats& stats)
	{
		return computeStandardSleepTime(stats, physicsSendRate);
	}
	// FUNCTION: PLAYER 0x005df180
	// FUNCTION: STUDIO 0x00676d60
	virtual Error error(const Stats& stats)
	{
		if (canSendPacket(replicator, packetPriority))
			return computeStandardError(stats, physicsSendRate);
		Error result;
		return result;
	}
	// FUNCTION: PLAYER 0x005df430
	// FUNCTION: STUDIO 0x00677080
	virtual TaskScheduler::StepResult stepDataModelJob(const Stats&)
	{
		if (shared_ptr<PhysicsSender> safePhysicsSender = physicsSender.lock())
		{
			safePhysicsSender->step();
			ReplicatorStats::PhysicsSenderStats* senderStats = &safePhysicsSender->replicator.physicsSenderStats();
			const int bufferLimit = replicator->settings().m_unk0xec;
			if (bufferLimit == -1)
			{
				safePhysicsSender->sendPacket(safePhysicsSender->sendPacketsPerStep, packetPriority, senderStats);
				senderStats->m_unk0x80.sample(0.0);
			}
			else if (replicator)
			{
				const int available = replicator->getBufferCountAvailable(bufferLimit, packetPriority);
				safePhysicsSender->sendPacket(available, packetPriority, senderStats);
				senderStats->m_unk0x80.sample(1.0 - static_cast<double>(available / bufferLimit));
			}
			return TaskScheduler::Stepped;
		}
		return TaskScheduler::Done;
	}
};
class PhysicsSender::TouchJob : public ReplicatorJob
{
	weak_ptr<PhysicsSender> physicsSender;
	float sendRate;
	PacketPriority packetPriority;
public:
	// FUNCTION: PLAYER 0x005ded50
	// FUNCTION: STUDIO 0x006769a0
	TouchJob(shared_ptr<PhysicsSender> physicsSender)
		:ReplicatorJob("Net SendTouches", physicsSender->replicator, DataModelJob::PhysicsOut)
		,physicsSender(physicsSender)
		,sendRate(replicator->settings().m_unk0xe4)
		,packetPriority(static_cast<PacketPriority>(replicator->settings().m_unk0xd4))
	{
	}
private:
	Time::Interval sleepTime(const Stats& stats)
	{
		return computeStandardSleepTime(stats, sendRate);
	}
	// FUNCTION: PLAYER 0x005df200
	// FUNCTION: STUDIO 0x00676e70
	virtual Error error(const Stats& stats)
	{
		if (canSendPacket(replicator, packetPriority))
			if (shared_ptr<PhysicsSender> safePhysicsSender = physicsSender.lock())
				if (safePhysicsSender->pendingTouchCount() > 0)
					return computeStandardError(stats, sendRate);
		Error result;
		return result;
	}
	// FUNCTION: PLAYER 0x005df320
	// FUNCTION: STUDIO 0x00676f90
	virtual TaskScheduler::StepResult stepDataModelJob(const Stats&)
	{
		if (shared_ptr<PhysicsSender> safePhysicsSender = physicsSender.lock())
		{
			safePhysicsSender->sendTouches(packetPriority);
			return TaskScheduler::Stepped;
		}
		return TaskScheduler::Done;
	}
};
size_t PhysicsSender::pendingTouchCount()
{ 
	return touchPairs.size();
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
// STUB: STUDIO 0x00678b30
PhysicsSender::PhysicsSender(Replicator& replicator)
	: touchPairsId(0)
	, replicator(replicator)
	, sendPacketsPerStep(1)
{
	// The running average 2013 keeps here, not declared as such in the header: weight, then zeroes.
	m_unk0x58[0] = 0.05;
	m_unk0x58[1] = 0.0;
	m_unk0x58[2] = 0.0;
	m_unk0x58[3] = 0.0;
	m_unk0x58[4] = 0.0;
}

// The bound target is a PhysicsSender member in 2013; the header does not declare it yet.
static void addTouchPair(std::list<TouchPair>* touchPairs, const TouchPair& pair)
{
	touchPairs->push_back(pair);
}

// STUB: PLAYER 0x005e11d0
// STUB: STUDIO 0x00678c30
void PhysicsSender::connectTouchSignal()
{
	Workspace* workspace = ServiceProvider::find<Workspace>(&replicator);
	// Workspace's touch signal (+0x24c) is not declared in Workspace.h yet.
	rbx::signals::signal<void(const TouchPair&)>& touchSignal =
		*reinterpret_cast<rbx::signals::signal<void(const TouchPair&)>*>(reinterpret_cast<char*>(workspace) + 0x24c);
	touchConnection = touchSignal.connect(boost::bind(&addTouchPair, &touchPairs, _1));
}

// FUNCTION: PLAYER 0x005e1280
// FUNCTION: STUDIO 0x00678ce0
void PhysicsSender::start(shared_ptr<PhysicsSender> physicsSender)
{
	physicsSender->connectTouchSignal();
	physicsSender->job = shared_ptr<Job>(new Job(physicsSender));
	TaskScheduler::singleton().add(physicsSender->job);
	physicsSender->touchJob = shared_ptr<TouchJob>(new TouchJob(physicsSender));
	TaskScheduler::singleton().add(physicsSender->touchJob);
}
PhysicsSender::~PhysicsSender()
{
	TaskScheduler::singleton().remove(job);
	job.reset();
	TaskScheduler::singleton().remove(touchJob);
	touchJob.reset();
}
Compressor::CompressionType PhysicsSender::getCompressionType(const Assembly* assembly, bool detailed)
{
	STUB(0x7d000090);
	return Compressor::CompressionType();
}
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
void PhysicsSender::addChildRotationError(const Assembly* assembly, float& accumulatedError)
{
    const PartInstance* part = PartInstance::fromConstAssembly(assembly);
    RBXASSERT(part);
    accumulatedError += part->getRotationalVelocity().magnitude();
}
void PhysicsSender::writePV(RakNet::BitStream& bitStream, const Assembly* a, Compressor::CompressionType compressionType, bool crossPacketCompression)
{
	STUB(0x7d00008c);
}
template<class Func>
static void visitChildAssemblies(IndexedMesh* mesh, Func func)
{
	for (int i = 0; i < mesh->numChildren(); ++i)
		mesh->getTypedChild<Assembly>(i)->visitAssemblies(func);
}
// the mechanism walk (Mechanism.h asserts "root" at its line 68)
template<class Func>
static void visitAssemblyTree(Assembly* assembly, Func func)
{
	assembly->visitPrimitives(func);
	for (int i = 0; i < assembly->numChildren(); ++i)
		visitAssemblyTree(assembly->getTypedChild<Assembly>(i), func);
}
template<class Func>
static void visitMechanismPrimitives(Mechanism* mechanism, Func func)
{
	Assembly* root = mechanism->getRootAssembly();
	RBXASSERT(root);
	visitAssemblyTree(root, func);
}
// FUNCTION: STUDIO 0x00676320
void PhysicsSender::writeCoordinateFrame(RakNet::BitStream& bitStream, const CoordinateFrame& cFrame)
{
	Compressor::writeTranslation(bitStream, cFrame.translation, compressionType);
	Compressor::writeRotation(bitStream, cFrame.rotation, compressionType);
}
// STUB: STUDIO 0x006763f0
void PhysicsSender::sendChildPrimitiveCoordinateFrame(Primitive* prim, RakNet::BitStream* bitStream, Replicator* replicator)
{
	RBXASSERT(replicator->isStreamingEnabled());
	PartInstance* part = PartInstance::fromPrimitive(prim);
	if (part && replicator->isReplicationContainer(part) && replicator->trySerializeId(*bitStream, part))
		writeCoordinateFrame(*bitStream, prim->getCoordinateFrame());
}








// STUB: STUDIO 0x00677990
void PhysicsSender::sendMechanismCFrames(RakNet::BitStream& bitStream, const PartInstance* part, bool detailed)
{
	RBXASSERT(replicator.isStreamingEnabled());
	Primitive* prim = const_cast<PartInstance*>(part)->getPartPrimitive();
	Mechanism* mechanism = Mechanism::getPrimitiveMechanism(prim);
	Assembly* assembly = prim->getAssembly();


	RBXASSERT(mechanism);
	compressionType = replicator.settings().distributedPhysicsEnabled && Mechanism::isComplexMovingMechanism(assembly)
		? Compressor::UNCOMPRESSED : (detailed ? Compressor::RAKNET_COMPRESSED : Compressor::HEAVILY_COMPRESSED);
	if (replicator.isReplicationContainer(part) && replicator.trySerializeId(bitStream, part))
	{
		const CoordinateFrame& cFrame = part->getCoordinateFrame();
		Compressor::writeTranslation(bitStream, cFrame.translation, compressionType);
		Compressor::writeRotation(bitStream, cFrame.rotation, compressionType);
	}
	visitMechanismPrimitives(mechanism, boost::bind(&PhysicsSender::sendChildPrimitiveCoordinateFrame, this, _1, &bitStream, &replicator));
	replicator.serializeId(bitStream, static_cast<const Instance*>(NULL));
}




// STUB: STUDIO 0x00677790
void PhysicsSender::sendMechanism(RakNet::BitStream& bitStream, const PartInstance* part, bool detailed)
{
	Assembly* assembly = const_cast<PartInstance*>(part)->getPartPrimitive()->getAssembly();
	RBXASSERT(assembly);
	compressionType = replicator.settings().distributedPhysicsEnabled && Mechanism::isComplexMovingMechanism(assembly)
		? Compressor::UNCOMPRESSED : (detailed ? Compressor::RAKNET_COMPRESSED : Compressor::HEAVILY_COMPRESSED);
	// Assembly+0x3d: the humanoid state the owner sends along
	const unsigned char* state = reinterpret_cast<const unsigned char*>(assembly) + 0x3d;
	const bool hasState = *state != 0;
	bitStream << hasState;
	if (hasState)
		bitStream << *state;
	writeAssembly(bitStream, assembly);
	visitChildAssemblies(assembly, boost::bind(&PhysicsSender::sendChildAssembly, this, &bitStream, _1));
	bitStream << true;
}















// STUB: STUDIO 0x00676280
void PhysicsSender::sendChildAssembly(RakNet::BitStream* bitStream, const Assembly* assembly)
{
	const PartInstance* part = PartInstance::fromConstAssembly(assembly);
	RBXASSERT(part);
	if (!DFFlag::PhysicsSenderUseTrySerializeId || replicator.canSerializeId(part))
	{
		*bitStream << false;		// not done with child assemblies
		replicator.serializeId(*bitStream, part);
		writeAssembly(*bitStream, assembly);
	}
}

// STUB: STUDIO 0x00678ab0
void PhysicsSender::writeAssembly(RakNet::BitStream& bitStream, const Assembly* assembly)
{
	const PV& pv = *assembly->getConstAssemblyPrimitive()->getPV();
	Compressor::writeTranslation(bitStream, pv.position.translation, compressionType);
	Compressor::writeRotation(bitStream, pv.position.rotation, compressionType);
	writeVelocity(bitStream, pv.velocity);
	writeMotorAngles(bitStream, assembly);
	// the low four bits of Primitive+0x94
	const unsigned char bits = *(reinterpret_cast<const unsigned char*>(assembly->getConstAssemblyPrimitive()) + 0x94) & 0xf;
	bitStream.WriteBits(&bits, 4, true);
}

// not written yet: 2013's (STUDIO 0x00678460) takes a compressed path under AllowPhysicsPacketCompression
__declspec(noinline) void PhysicsSender::writeVelocity(RakNet::BitStream& bitStream, const Velocity& velocity)
{
	STUB(0x7d00008a);
	RBX::Name::getNullName();
}

void PhysicsSender::writeCompactCFrame(RakNet::BitStream& bitStream, const CompactCFrame& cFrame)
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







// STUB: STUDIO 0x00678990
void PhysicsSender::writeMotorAngles(RakNet::BitStream& bitStream, const Assembly* assembly)
{
	tempMotorAngles.fastClear();
	assembly->getPhysics(tempMotorAngles);
	RBXASSERT(tempMotorAngles.size() < 255);
	bitStream << static_cast<unsigned char>(tempMotorAngles.size());
	for (int i = 0; i < tempMotorAngles.size(); ++i)
		writeCompactCFrame(bitStream, tempMotorAngles[i]);
}






















































// STUB: STUDIO 0x00676490
bool PhysicsSender::canSend(const PartInstance* part, const Assembly* assembly, RakNet::BitStream& bitStream)
{
	RBXASSERT(!assembly || !part || (assembly->getConstAssemblyPrimitive() == part->getConstPartPrimitive()));
	if (assembly && part)
	{
		if (replicator.settings().distributedPhysicsEnabled && !replicator.checkDistributedSend(part))
			return false;
		if (!replicator.isStreamingEnabled() && replicator.isSerializePending(part))
			return false;
		return true;
	}
	return false;
}




// STUB: STUDIO 0x00677b10
bool PhysicsSender::sendPhysicsData(RakNet::BitStream& bitStream, const PartInstance* part, bool detailed)
{
	RBXASSERT(part);
	if (!part || !Assembly::isAssemblyRootPrimitive(part->getConstPartPrimitive()))
		return false;
	if (!canSend(part, const_cast<PartInstance*>(part)->getPartPrimitive()->getAssembly(), bitStream))
		return false;
	if (replicator.isStreamingEnabled())
	{
		bitStream << false;
		if (!replicator.isInStreamedRegions(part->getConstPartPrimitive()->getExtentsWorld()))
		{
			bitStream << true;
			sendMechanismCFrames(bitStream, part, detailed);
			return true;
		}
		bitStream << false;
		if (replicator.trySerializeId(bitStream, part))
		{
			sendMechanism(bitStream, part, detailed);
			return true;
		}
		replicator.serializeId(bitStream, static_cast<const Instance*>(NULL));
		return false;
	}
	if (DFFlag::PhysicsSenderUseTrySerializeId)
	{
		if (!replicator.trySerializeId(bitStream, part))
			return false;
	}
	else
		replicator.serializeId(bitStream, part);
	sendMechanism(bitStream, part, detailed);
	return true;
}
