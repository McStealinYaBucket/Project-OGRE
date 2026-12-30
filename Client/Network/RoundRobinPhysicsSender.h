/* RoundRobinPhysicsSender.h -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
#pragma once

#include "PhysicsSender.h"
#include "V8World/SimJob.h"
#include "rbx/rbxTime.h"

namespace RBX { 

	namespace Network {

	class RoundRobinPhysicsSender : public PhysicsSender
	{
	private:
		class JobSender;
		friend class JobSender;

		SimJobTracker jobStagePos;
		Time lastCharacterSendTime;
		
		Time lastBufferCheckTime;

		const SimJob* findTargetPlayerCharacterSimJob();

    protected:

	public:
		RoundRobinPhysicsSender(Replicator& replicator);

		virtual int sendPacket(int maxPackets, PacketPriority packetPriority,
			ReplicatorStats::PhysicsSenderStats* stats); // not written yet
		
		virtual void step();
		void sendPhysicsData(RakNet::BitStream& bitStream, const Assembly* assembly);
	};

} }