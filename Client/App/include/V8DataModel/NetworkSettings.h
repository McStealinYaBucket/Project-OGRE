/* V8DataModel/NetworkSettings.h -- October 2013 STUB (minimal shell).
   Evidence: SIMPLIFIED FactoryProduct<NetworkSettings, GlobalAdvancedSettings::Item> 0x8703B2 (Item 0x86DF76, Creator 0x8396A0; Item template TODO);
     sNetworkSettings = "NetworkSettings".
   TODO: full decompile.
   Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8datamodel/NetworkSettings.h */

#pragma once

#include "V8DataModel/GlobalAdvancedSettings.h"
#include "decomp.h"
#include "../../../Network/raknet/Source/PacketPriority.h"

namespace RBX {

	extern const char* const sNetworkSettings;

	// 2013 base: GlobalAdvancedSettingsItem<NetworkSettings, sNetworkSettings> (ctor PLAYER 0x005b7790).
	// Members from the 2013 ctor 0x005b7cf0 (instance name "Network"); size 0x120 (Creator::create
	// 0x00521460). Types follow the stores (fstp qword = double, movss = float); names unknown.
	// SIZE 0x120
	class NetworkSettings
		: public GlobalAdvancedSettingsItem<NetworkSettings, sNetworkSettings>
	{
	public:
		enum PhysicsReceiveMethod
		{
			Direct = 0,
			Interpolation = 1,
		};

		enum PhysicsSendMethod
		{
			ErrorComputation = 0,
			ErrorComputation2 = 1,
			RoundRobin = 2,
			TopNErrors = 3,
		};

		NetworkSettings();

		// Replicator::OnInternalPacket 0x00581b50 reads 0x64 (2016 name).
		bool printSplitMessages;		// 0x64  false (one byte store each in the ctor)
	private:
		public: bool m_unk0x65; private:					// 0x65  false (one byte store each in the ctor)
	public:
		bool printInstances;			// 0x66  false (2016 name; ServerReplicator::processRequestCharacter 0x005723d0)
		bool printStreamInstanceQuota;	// 0x67  false (2016 name; StreamJob::updateClientQuota 0x005d1310)
	private:
		public: bool m_unk0x68; private:					// 0x68  false (one byte store each in the ctor)
		public: bool m_unk0x69; private:					// 0x69  false (one byte store each in the ctor)
	public:
		bool printEvents;				// 0x6a  false (2016 name; EventInvocationItem::write 0x005ea680)
	private:
		public: bool m_unk0x6b; private:					// 0x6b  false (one byte store each in the ctor)
	public:
		bool trackDataTypes;			// 0x6c  false (PingItem/PingBackItem stats gate)					// 0x6c  false (one byte store each in the ctor)
	private:
		bool m_unk0x6d;					// 0x6d  false (one byte store each in the ctor)
		public: double m_unk0x70; private:				// 0x70  0
	public:
		bool isQueueErrorComputed;		// 0x78  true (src2016 name; PacketJob ctor 0x005c5610 copies it)
		// Server::onServiceProvider 0x005b5310 reads 0x79/0x7a/0xdc (names: 2016, same use).
		bool usePhysicsPacketCache;		// 0x79  false
		bool useInstancePacketCache;	// 0x7a  false
	private:
		bool m_unk0x7b;					// 0x7b  false
		bool m_unk0x7c;					// 0x7c  false
		bool m_unk0x7d;					// 0x7d  false
		std::string m_unk0x80;			// 0x80  "127.0.0.1"
		int m_unk0x9c;					// 0x9c  0x94eb (38123)
		std::string m_unk0xa0;			// 0xa0  ""
		double m_unk0xc0;				// 0xc0  0
		public: bool m_unk0xc8; private:					// 0xc8  true
		PhysicsSendMethod physicsSendMethod;	// 0xcc  ErrorComputation (2016 name; ServerReplicator::onSentMarker 0x00572270)
		int m_unk0xd0;					// 0xd0  1
		public: int m_unk0xd4; private:				// 0xd4  1 (physics send priority)
	public:
		// ItemSender ctor 0x005da3f0 reads 0xd8 (2016: PacketPriority dataSendPriority).
		int dataSendPriority;			// 0xd8  2
		bool distributedPhysicsEnabled;	// 0xdc  true
	private:
		public: int m_unk0xe0; private:					// 0xe0  0
		public: float m_unk0xe4; private:				// 0xe4  10.0f
		public: int m_unk0xe8; private:					// 0xe8  1
	public:
		int m_unk0xec;					// 0xec  -1 (ServerReplicator::sendItemsPacket reads it)
		float networkOwnerRate;			// 0xf0  10.0f (NetworkOwnerJob ctor 0x005f7370)
	private:
		public: bool m_unk0xf4; private:					// 0xf4  false
		public: bool m_unk0xf5; private:					// 0xf5  false
		public: int waitingForCharacterLogRate; private:			// 0xf8  not stored by the ctor
		int physicsMtuAdjust;			// 0xfc  -200 (assert Replicator.cpp:3424)
		int replicationMtuAdjust;		// 0x100 -200 (assert Replicator.cpp:3418)
		float m_unk0x104;				// 0x104 30.0f
		public: float m_unk0x108; private:			// 0x108 (0x00b1ec54) (physics send rate)
		float m_unk0x10c;				// 0x10c (0x00b1ec54)
		double receiveRate;				// 0x110 (0x00b1ec60)
		int m_unk0x118;					// 0x118 0

	public:
		// PacketReceiveJob ctor 0x005b92c0: fld qword [eax+0x110].
		double getReceiveRate() const { return receiveRate; }
		// Replicator::getPhysicsMtuSize 0x00581ca0 / getAdjustedMtuSize 0x00581c10: cmp [eax+0xfc|0x100],0.
		int getPhysicsMtuAdjust() const { return physicsMtuAdjust; }
		int getReplicationMtuAdjust() const { return replicationMtuAdjust; }
		PacketPriority getDataSendPriority() const { return (PacketPriority)dataSendPriority; }
		// ServerReplicator::onSentMarker 0x00572270 passes it to Replicator::createPhysicsSender 0x0058b260.
		PhysicsSendMethod getPhysicsSendMethod() const { return physicsSendMethod; }

	public:
		float getDataSendRate() const;
		void setDataSendRate(float value);
		float getDataGCRate() const;
		void setDataGCRate(float value);
		float getPhysicsSendRate() const;
		void setPhysicsSendRate(float value);
		void setReceiveRate(double value);
		std::string getReportStatURL() const;
		void setReportStatURL(std::string value);
		RBX::NetworkSettings::PhysicsSendMethod getPhysicsSend() const;
		void setPhysicsSendMethod(RBX::NetworkSettings::PhysicsSendMethod value);
		RBX::NetworkSettings::PhysicsReceiveMethod dummyGetPhysicsReceiveMethod() const;
		void dummySetPhysicsReceiveMethod(RBX::NetworkSettings::PhysicsReceiveMethod value);
		PacketPriority getPhysicsSendPriority() const;
		void setPhysicsSendPriority(PacketPriority value);
		void setPhysicsMtuAdjust(int value);
		int getDataMtuAdjust() const;
		void setReplicationMtuAdjust(int value);
		void setDataSendPriority(const PacketPriority& value);
		int getExtraMemoryUsedInMB() const;
		void setExtraMemoryUsedInMB(int value);
		float getFreeMemoryMBytes() const;
		float getFreeMemoryPoolMBytes() const;
		bool getRenderStreamedRegions() const;
		void setRenderStreamedRegions(bool value);
	};

} // namespace RBX

// The FactoryProduct base's out-of-line members; their names spell the 2013 base
// GlobalAdvancedSettings::Item (RTTI), so they pair through these markers.
// clang-format off
// TEMPLATE: PLAYER 0x00520f80
// TEMPLATE: STUDIO 0x004770d0
// ?getClassName@Creator@?$FactoryProduct@VNetworkSettings@RBX@@VItem@GlobalAdvancedSettings@2@$E?sNetworkSettings@2@3QBDBVInstance@2@@RBX@@QBEABVName@3@XZ

// TEMPLATE: PLAYER 0x005b60a0
// TEMPLATE: STUDIO 0x00608300
// ?static_getCreator@?$FactoryProduct@VNetworkSettings@RBX@@VItem@GlobalAdvancedSettings@2@$E?sNetworkSettings@2@3QBDBVInstance@2@@RBX@@KAABVCreator@12@XZ

// TEMPLATE: PLAYER 0x005b64f0
// TEMPLATE: STUDIO 0x00608750
// ?getClassName@?$FactoryProduct@VNetworkSettings@RBX@@VItem@GlobalAdvancedSettings@2@$E?sNetworkSettings@2@3QBDBVInstance@2@@RBX@@UBEABVName@2@XZ
// clang-format on
