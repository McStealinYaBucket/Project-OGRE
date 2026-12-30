/* PhysicsSender.h -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
#pragma once

#include "Compressor.h"
#include "decomp.h"
#include "rbx/Declarations.h"
#include "Util/G3DCore.h"
#include "Util/PV.h"
#include "rbx/boost.hpp"
#include "rbx/signal.h"
#include "rbx/rbxTime.h"
#include <vector>
#include "Network/CompactCFrame.h"
#include <boost/unordered_set.hpp>
#include "PacketPriority.h"
#include "rbx/RunningAverage.h"
#include "ReplicatorStats.h"

namespace RakNet {
	class BitStream;
}

namespace RBX { 
	
	class Assembly;
	class Primitive;
	struct TouchPair;
	class PartInstance;
    class MovementHistory;
	class PhysicsService;

	namespace Network {

	class Replicator;

	class RBXBaseClass PhysicsSender : boost::noncopyable
	{
	private:
		class Job;	// The Job that sends physics
		shared_ptr<Job> job;
		class TouchJob;	// The Job that sends Touches
		shared_ptr<TouchJob> touchJob;

		std::list<TouchPair> touchPairs;
		int touchPairsId;
		undefined4 m_unk0x28[2];                               // 0x28
		rbx::signals::scoped_connection touchConnection;       // 0x30 connectTouchSignal

	private:

		G3D::Array<CompactCFrame> tempMotorAngles;          // 0x34
		Compressor::CompressionType compressionType;       // 0x44 writeAssembly 0x00678ab0

		void writeMechanismAttributes(RakNet::BitStream& bitStream, const Assembly* assembly);

		void sendChildAssembly(RakNet::BitStream* bitStream, const Assembly* assembly);
		void sendChildPrimitiveCoordinateFrame(Primitive *prim, RakNet::BitStream* bitStream, Replicator *replicator);
		
		void writeCompactCFrame(RakNet::BitStream& bitStream, const CompactCFrame& cFrame);
        void writeCoordinateFrame(RakNet::BitStream& bitStream, const CoordinateFrame& cFrame);

		Compressor::CompressionType getCompressionType(const Assembly* assembly, bool detailed);

        void addChildRotationError(const Assembly* assembly, float& accumulatedError);

	protected:
		Replicator& replicator;                            // 0x48
		undefined4 m_unk0x4c;                              // 0x4c
        //- ReplicatorStats::PhysicsSenderStats* senderStats;

		shared_ptr<PhysicsService> physicsService;

		// 0x58..0x80 of the ctor's writes: weight, last, mean, variance, unsampled (RunningAverage<int>
		// without the sample buffer ours has).
		double m_unk0x58[5];                               // 0x58
		int sendPacketsPerStep;

        Time currentStepTimestamp;

		bool canSend(const PartInstance* part, const Assembly* assembly, RakNet::BitStream& bitStream);
		bool sendPhysicsData(RakNet::BitStream& bitStream, const PartInstance* part, bool detailed);
		
		void sendMechanism(RakNet::BitStream& bitStream, const PartInstance* part, bool detailed);
		void sendMechanismCFrames(RakNet::BitStream& bitStream, const PartInstance* part, bool detailed);
        void writeVelocity(RakNet::BitStream& bitStream, const Velocity& velocity);
        void writeMotorAngles(RakNet::BitStream& bitStream, const Assembly* assembly);

        void writePV(RakNet::BitStream& bitStream, const Assembly* assembly, Compressor::CompressionType compressionType, bool crossPacketCompression);

		virtual void writeAssembly(RakNet::BitStream& bitStream, const Assembly* assembly);
        bool writeMovementHistory(RakNet::BitStream& bitStream, const MovementHistory& history, const Assembly* assembly, const Time& lastSendTime, CoordinateFrame& lastSendCFrame, bool& hasMovement, Compressor::CompressionType compressionType, float& accumulatedError, const PartInstance* playerHead);
		
		// STUDIO 0x00678c30: hooks the Workspace's touch signal; not written yet.
		void connectTouchSignal();

	public:
		PhysicsSender(Replicator& replicator);
		static void start(shared_ptr<PhysicsSender> physicsSender);
		virtual ~PhysicsSender();

		virtual void step() = 0;
		virtual void sendTouches(PacketPriority packetPriority);
		virtual int sendPacket(int maxPackets, PacketPriority packetPriority,
			ReplicatorStats::PhysicsSenderStats* stats) = 0;
		
		template <typename T> 
		void writeTouches(RakNet::BitStream& bitstream, unsigned int maxBitStreamSize, T& touchPairList);


		size_t pendingTouchCount();
	};

} }
