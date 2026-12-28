/* RoundRobinPhysicsSender.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2008 ROBLOX Corporation, All Rights Reserved */

#include "RoundRobinPhysicsSender.h"
#include "decomp.h"
#include "Replicator.h"
#include "Compressor.h"

#include "Network/Player.h"

#include "GetTime.h"
#include "RakPeerInterface.h"
#include "NetworkSettings.h"
#include "ConcurrentRakPeer.h"
#include "Client.h"

#include "V8World/SendPhysics.h"
#include "V8World/World.h"
#include "V8World/Primitive.h"
#include "V8World/Assembly.h"

#include "V8DataModel/PartInstance.h"
#include "V8DataModel/ModelInstance.h"
#include "V8DataModel/Workspace.h"
#include "V8DataModel/PhysicsService.h"

#include "raknet/Source/RakNetStatistics.h"
#include "Network/Client.h"

using namespace RBX;
using namespace RBX::Network;

SYNCHRONIZED_FASTFLAG(PhysicsPacketSendWorldStepTimestamp)

/////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////

RoundRobinPhysicsSender::RoundRobinPhysicsSender(Replicator& replicator)
: PhysicsSender(replicator)
, lastCharacterSendTime(Time::now<Time::Fast>())
{
}


void RoundRobinPhysicsSender::sendPhysicsData(RakNet::BitStream& bitStream, const Assembly* assembly)
{
	STUB(0x7d00005f);
}


const SimJob* RoundRobinPhysicsSender::findTargetPlayerCharacterSimJob()
{
	STUB(0x7d00005e);
	return 0;
}

class RoundRobinPhysicsSender::JobSender : public boost::noncopyable
{
	// Hacky way to keep track of the first object sent, since it may be sent again after reportClosestMechanism
	const Assembly* firstA;
	const SimJob* firstM;

	RoundRobinPhysicsSender& sender;
	ConcurrentRakPeer* rakPeer;
	const int maxStreamSize;

	shared_ptr<RakNet::BitStream> bitStream;
	PacketPriority packetPriority;

	unsigned int emptySize;
	

	void openPacket()
	{
	STUB(0x7d00005d);
}

	void openPacketPhysicsOffset(RakNet::Time& newTimeStamp)
	{
	STUB(0x7d00005c);
}

	void closePacket()
	{
	STUB(0x7d00005b);
}
public:
	int packetCount;
	unsigned int itemCount;
	
	JobSender(RoundRobinPhysicsSender& sender, ConcurrentRakPeer *peer)
		:sender(sender)
		,rakPeer(peer)
		,firstA(NULL)
		,firstM(NULL)
		,packetPriority(sender.replicator.settings().getPhysicsSendPriority())
		,packetCount(0)
		,itemCount(0)
		,maxStreamSize(sender.replicator.getPhysicsMtuSize())
	{
	}
	void close()
	{
		if (bitStream)
			closePacket();
	}
	~JobSender()
	{
		close();
	}

	// Returns true if it wants another sample
	bool report(const SimJob& simJob)
	{
	STUB(0x7d00005a);
	return bool();
}

	bool operator()(SimJob& m)
	{
		return report(m);
	}
};


void RoundRobinPhysicsSender::step()
{
	STUB(0x7d000059);
}

//- int RoundRobinPhysicsSender::sendPacket(int maxPackets, PacketPriority packetPriority,
//- ReplicatorStats::PhysicsSenderStats* stats)
//- {
//- STUB(0x7d000058);
//- };

