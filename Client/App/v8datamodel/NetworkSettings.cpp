/* App/v8datamodel/NetworkSettings.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/NetworkSettings.h"

namespace RBX {
	const char* const sNetworkSettings = "NetworkSettings";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {
// NetworkSettings is registered in Network/API.cpp (2013 API.obj carries its classDescriptor copy).
}



// EnumDesc<T> ctors, 2013 bytes (registration order, values and legacy names); they sit
// at the end of the file so no 2013 assert line above them moves.
#include "reflection/enumconverter.h"

namespace RBX {
namespace Reflection {

// FUNCTION: PLAYER 0x005b6640
// FUNCTION: STUDIO 0x006087d0
template<>
EnumDesc<NetworkSettings::PhysicsSendMethod>::EnumDesc()
	: EnumDescriptor("PhysicsSendMethod", typeid(NetworkSettings::PhysicsSendMethod))
{
	addPair(NetworkSettings::ErrorComputation, "ErrorComputation");
	addPair(NetworkSettings::ErrorComputation2, "ErrorComputation2");
	addPair(NetworkSettings::RoundRobin, "RoundRobin");
	addPair(NetworkSettings::TopNErrors, "TopNErrors");
}

template<>
const Type& Type::getSingleton<NetworkSettings::PhysicsSendMethod>()
{
	return EnumDesc<NetworkSettings::PhysicsSendMethod>::singleton();
}

template<> EnumRegistrar<NetworkSettings::PhysicsSendMethod> EnumRegistrar<NetworkSettings::PhysicsSendMethod>::registrar(0);
template<> TypeRegistrar<NetworkSettings::PhysicsSendMethod> TypeRegistrar<NetworkSettings::PhysicsSendMethod>::registrar(0);

// FUNCTION: PLAYER 0x005b6770
// FUNCTION: STUDIO 0x00608900
template<>
EnumDesc<NetworkSettings::PhysicsReceiveMethod>::EnumDesc()
	: EnumDescriptor("PhysicsReceiveMethod", typeid(NetworkSettings::PhysicsReceiveMethod))
{
	addPair(NetworkSettings::Direct, "Direct");
	addPair(NetworkSettings::Interpolation, "Interpolation");
}

template<>
const Type& Type::getSingleton<NetworkSettings::PhysicsReceiveMethod>()
{
	return EnumDesc<NetworkSettings::PhysicsReceiveMethod>::singleton();
}

template<> EnumRegistrar<NetworkSettings::PhysicsReceiveMethod> EnumRegistrar<NetworkSettings::PhysicsReceiveMethod>::registrar(0);
template<> TypeRegistrar<NetworkSettings::PhysicsReceiveMethod> TypeRegistrar<NetworkSettings::PhysicsReceiveMethod>::registrar(0);

} // namespace Reflection
} // namespace RBX

namespace RBX {

// FUNCTION: PLAYER 0x005b7cf0
// FUNCTION: STUDIO 0x00609e80
NetworkSettings::NetworkSettings()
	: printSplitMessages(false)
	, m_unk0x65(false)
	, printInstances(false)
	, printStreamInstanceQuota(false)
	, m_unk0x68(false)
	, m_unk0x69(false)
	, printEvents(false)
	, m_unk0x6b(false)
	, trackDataTypes(false)
#ifdef OGRE_TARGET_PLAYER	// STUDIO's ctor 0x00609e80 stores only 0x64-0x6c (older revision, 2 days apart)
	, m_unk0x6d(false)
#endif
	, m_unk0x70(0)
	, isQueueErrorComputed(true)
	, usePhysicsPacketCache(false)
	, useInstancePacketCache(false)
	, m_unk0x7b(false)
	, m_unk0x7c(false)
	, m_unk0x7d(false)
	, m_unk0x80("127.0.0.1")
	, m_unk0x9c(0x94eb)
	, m_unk0xa0("")
	, m_unk0xc0(0)
	, m_unk0xc8(true)
	, physicsSendMethod(ErrorComputation)
	, m_unk0xd0(1)
	, m_unk0xd4(1)
	, dataSendPriority(2)
	, distributedPhysicsEnabled(true)
	, m_unk0xe0(0)
	, m_unk0xe4(10.0f)
	, m_unk0xe8(1)
	, m_unk0xec(-1)
	, networkOwnerRate(10.0f)
	, m_unk0xf4(false)
	, m_unk0xf5(false)
	, physicsMtuAdjust(-200)
	, replicationMtuAdjust(-200)
	, m_unk0x104(30.0f)
	, m_unk0x108(20.0f)
	, m_unk0x10c(20.0f)
	, receiveRate(60.0)
	, m_unk0x118(0)
{
	Instance::setName("Network");
}

} // namespace RBX

DECOMP_SIZE_ASSERT(RBX::NetworkSettings, 0x120);

#include "V8DataModel/Workspace.h"
#include "decomp.h"
#include "V8DataModel/Workspace.h"
// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::PropDescriptor<NetworkSettings, float> prop_DataSendRate("DataSendRate", "Network", &NetworkSettings::getDataSendRate, &NetworkSettings::setDataSendRate);
static Reflection::PropDescriptor<NetworkSettings, float> prop_DataGCRate("DataGCRate", "Network", &NetworkSettings::getDataGCRate, &NetworkSettings::setDataGCRate);
static Reflection::PropDescriptor<NetworkSettings, float> prop_PhysicsSendRate("PhysicsSendRate", "Network", &NetworkSettings::getPhysicsSendRate, &NetworkSettings::setPhysicsSendRate);
static Reflection::PropDescriptor<NetworkSettings, double> prop_ReceiveRate("ReceiveRate", "Network", &NetworkSettings::getReceiveRate, &NetworkSettings::setReceiveRate);
static Reflection::PropDescriptor<NetworkSettings, std::string> prop_ReportStatUrl("ReportStatURL", "Network", &NetworkSettings::getReportStatURL, &NetworkSettings::setReportStatURL, Reflection::PropertyDescriptor::Attributes::deprecated(Reflection::PropertyDescriptor::HIDDEN_SCRIPTING));
static Reflection::EnumPropDescriptor<NetworkSettings, RBX::NetworkSettings::PhysicsSendMethod> prop_PhysicsSend("PhysicsSend", "Physics", &NetworkSettings::getPhysicsSend, &NetworkSettings::setPhysicsSendMethod);
static Reflection::EnumPropDescriptor<NetworkSettings, RBX::NetworkSettings::PhysicsReceiveMethod> prop_PhysicsReceive("PhysicsReceive", "Physics", &NetworkSettings::dummyGetPhysicsReceiveMethod, &NetworkSettings::dummySetPhysicsReceiveMethod);
static Reflection::EnumPropDescriptor<NetworkSettings, PacketPriority> prop_PhysicsSendPriority("PhysicsSendPriority", "Physics", &NetworkSettings::getPhysicsSendPriority, &NetworkSettings::setPhysicsSendPriority, Reflection::PropertyDescriptor::HIDDEN_SCRIPTING);
static Reflection::PropDescriptor<NetworkSettings, int> prop_PhysicsMtuAdjust("PhysicsMtuAdjust", "Physics", &NetworkSettings::getPhysicsMtuAdjust, &NetworkSettings::setPhysicsMtuAdjust);
static Reflection::PropDescriptor<NetworkSettings, int> prop_ReplicationMtuAdjust("DataMtuAdjust", "Data", &NetworkSettings::getDataMtuAdjust, &NetworkSettings::setReplicationMtuAdjust);
static Reflection::EnumPropDescriptor<NetworkSettings, PacketPriority> prop_DataSendPriority("DataSendPriority", "Data", &NetworkSettings::getDataSendPriority, &NetworkSettings::setDataSendPriority, Reflection::PropertyDescriptor::HIDDEN_SCRIPTING);
static Reflection::PropDescriptor<NetworkSettings, int> prop_extraMemoryUsed("ExtraMemoryUsed", "Data", &NetworkSettings::getExtraMemoryUsedInMB, &NetworkSettings::setExtraMemoryUsedInMB, Reflection::PropertyDescriptor::HIDDEN_SCRIPTING, Security::LocalUser);
static Reflection::PropDescriptor<NetworkSettings, float> prop_freeMemoryMBytes("FreeMemoryMBytes", "Data", &NetworkSettings::getFreeMemoryMBytes, NULL, Reflection::PropertyDescriptor::HIDDEN_SCRIPTING, Security::LocalUser);
static Reflection::PropDescriptor<NetworkSettings, float> prop_freeMemoryPoolMBytes("FreeMemoryPoolMBytes", "Data", &NetworkSettings::getFreeMemoryPoolMBytes, NULL, Reflection::PropertyDescriptor::HIDDEN_SCRIPTING, Security::LocalUser);
static Reflection::PropDescriptor<NetworkSettings, bool> prop_RenderRegions("RenderStreamedRegions", "Appearance", &NetworkSettings::getRenderStreamedRegions, &NetworkSettings::setRenderStreamedRegions);

// FUNCTION: PLAYER 0x00580440
// FUNCTION: STUDIO 0x00607c90
float NetworkSettings::getDataSendRate() const
{
	return m_unk0x104;
}

// STUB: PLAYER 0x005b5e60
// STUB: STUDIO 0x006080e0
void NetworkSettings::setDataSendRate(float value)
{
	value = std::max(5.0f, std::min(value, 120.0f));
	if (m_unk0x104 != value)
	{
		m_unk0x104 = value;
		raisePropertyChanged(prop_DataSendRate);
	}
}

// FUNCTION: PLAYER 0x005b59a0
// FUNCTION: STUDIO 0x00607ca0
float NetworkSettings::getDataGCRate() const
{
	return m_unk0x10c;
}

// STUB: PLAYER 0x005b5ed0
// STUB: STUDIO 0x00608150
void NetworkSettings::setDataGCRate(float value)
{
	value = std::max(2.0f, std::min(value, 60.0f));
	if (m_unk0x10c != value)
	{
		m_unk0x10c = value;
		raisePropertyChanged(prop_DataGCRate);
	}
}

// FUNCTION: PLAYER 0x005b59b0
// FUNCTION: STUDIO 0x00607cb0
float NetworkSettings::getPhysicsSendRate() const
{
	return m_unk0x108;
}

// STUB: PLAYER 0x005b5f40
// STUB: STUDIO 0x006081c0
void NetworkSettings::setPhysicsSendRate(float value)
{
	value = std::max(5.0f, std::min(value, 120.0f));
	if (m_unk0x108 != value)
	{
		m_unk0x108 = value;
		raisePropertyChanged(prop_PhysicsSendRate);
	}
}

// STUB: PLAYER 0x005b5fb0
// STUB: STUDIO 0x00608230
void NetworkSettings::setReceiveRate(double value)
{
	value = std::max(5.0, std::min(value, 120.0));
	if (receiveRate != value)
	{
		receiveRate = value;
		raisePropertyChanged(prop_ReceiveRate);
	}
}

// FUNCTION: PLAYER 0x005b5970
// FUNCTION: STUDIO 0x00607c40
std::string NetworkSettings::getReportStatURL() const
{
	return "";
}

void NetworkSettings::setReportStatURL(std::string value)
{
	STUB(0x7f000006);
}

RBX::NetworkSettings::PhysicsSendMethod NetworkSettings::getPhysicsSend() const
{
	STUB(0x7f000007);
	return RBX::NetworkSettings::PhysicsSendMethod();
}

// STUB: PLAYER 0x005b59d0
// STUB: STUDIO 0x00607ce0
void NetworkSettings::setPhysicsSendMethod(RBX::NetworkSettings::PhysicsSendMethod value)
{
		if (value != physicsSendMethod)
		{
			physicsSendMethod = value;
			raiseChanged(prop_PhysicsSend);
		}

}

// FUNCTION: PLAYER 0x005b5960
// FUNCTION: STUDIO 0x00607c30
RBX::NetworkSettings::PhysicsReceiveMethod NetworkSettings::dummyGetPhysicsReceiveMethod() const
{
	return (RBX::NetworkSettings::PhysicsReceiveMethod)m_unk0xd0;
}

// STUB: PLAYER 0x005b5a60
// STUB: STUDIO 0x00607d70
void NetworkSettings::dummySetPhysicsReceiveMethod(RBX::NetworkSettings::PhysicsReceiveMethod value)
{
	if (m_unk0xd0 != value)
	{
		m_unk0xd0 = value;
		raisePropertyChanged(prop_PhysicsReceive);
	}
}

// FUNCTION: PLAYER 0x005b5950
// FUNCTION: STUDIO 0x00607c10
PacketPriority NetworkSettings::getPhysicsSendPriority() const
{
	return (PacketPriority)m_unk0xd4;
}

// STUB: PLAYER 0x005b5a00
// STUB: STUDIO 0x00607d10
void NetworkSettings::setPhysicsSendPriority(PacketPriority value)
{
	if (m_unk0xd4 != value)
	{
		m_unk0xd4 = value;
		raisePropertyChanged(prop_PhysicsSendPriority);
	}
}

// FUNCTION: PLAYER 0x005b5da0
// FUNCTION: STUDIO 0x00608020
void NetworkSettings::setPhysicsMtuAdjust(int value)
{
	value = std::max(-1000, std::min(value, 0));
	if (physicsMtuAdjust != value)
	{
		physicsMtuAdjust = value;
		raisePropertyChanged(prop_PhysicsMtuAdjust);
	}
}

// FUNCTION: PLAYER 0x00580430
// FUNCTION: STUDIO 0x00607c80
int NetworkSettings::getDataMtuAdjust() const
{
	return replicationMtuAdjust;
}

// FUNCTION: PLAYER 0x005b5e00
// FUNCTION: STUDIO 0x00608080
void NetworkSettings::setReplicationMtuAdjust(int value)
{
	value = std::max(-1000, std::min(value, 0));
	if (replicationMtuAdjust != value)
	{
		replicationMtuAdjust = value;
		raisePropertyChanged(prop_ReplicationMtuAdjust);
	}
}

// FUNCTION: PLAYER 0x005b5a30
// FUNCTION: STUDIO 0x00607d40
void NetworkSettings::setDataSendPriority(const PacketPriority& value)
{
	if (value != dataSendPriority)
	{
		dataSendPriority = value;
		raisePropertyChanged(prop_DataSendPriority);
	}
}

// FUNCTION: PLAYER 0x005b59c0
// FUNCTION: STUDIO 0x00607cc0
int NetworkSettings::getExtraMemoryUsedInMB() const
{
	return m_unk0x118;
}

// FUNCTION: PLAYER 0x005b5ab0
// FUNCTION: STUDIO 0x00607dc0
void NetworkSettings::setExtraMemoryUsedInMB(int value)
{
	if (value < 0)
		value = 0;
	if (m_unk0x118 != value)
	{
		m_unk0x118 = value;
		raisePropertyChanged(prop_extraMemoryUsed);
	}
}

// STUB: PLAYER 0x005b5ae0
// STUB: STUDIO 0x00607df0
float NetworkSettings::getFreeMemoryMBytes() const
{
	STUB(0x607df0);
	return float();
}

// STUB: PLAYER 0x005b5b20
// STUB: STUDIO 0x00607e30
float NetworkSettings::getFreeMemoryPoolMBytes() const
{
	STUB(0x607e30);
	return float();
}

// FUNCTION: PLAYER 0x005b5b70
// FUNCTION: STUDIO 0x00607e80
bool NetworkSettings::getRenderStreamedRegions() const
{
	return Workspace::showStreamedRegions;
}

// FUNCTION: PLAYER 0x005b5b40
// FUNCTION: STUDIO 0x00607e50
void NetworkSettings::setRenderStreamedRegions(bool value)
{
	if (Workspace::showStreamedRegions != value)
	{
		Workspace::showStreamedRegions = value;
		raisePropertyChanged(prop_RenderRegions);
	}
}
}

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::BoundProp<int> prop_PreferredClientPort("PreferredClientPort", "Network", &NetworkSettings::m_unk0xe0);
static Reflection::BoundProp<float> prop_NetworkOwnerRate("NetworkOwnerRate", "Network", &NetworkSettings::networkOwnerRate);
static Reflection::BoundProp<float> prop_TouchSendRate("TouchSendRate", "Network", &NetworkSettings::m_unk0xe4);
static Reflection::BoundProp<bool> prop_IsThrottledByOutgoingBandwidthLimit("IsThrottledByOutgoingBandwidthLimit", "Network", &NetworkSettings::m_unk0xf4);
static Reflection::BoundProp<bool> prop_IsThrottledByCongestionControl("IsThrottledByCongestionControl", "Network", &NetworkSettings::m_unk0xf5);
static Reflection::BoundProp<int> prop_WaitingForCharacterLogRate("WaitingForCharacterLogRate", "Network", &NetworkSettings::waitingForCharacterLogRate, Reflection::PropertyDescriptor::HIDDEN_SCRIPTING);
static Reflection::BoundProp<bool> prop_UsePhysicsPacketCache("UsePhysicsPacketCache", "Network", &NetworkSettings::usePhysicsPacketCache);
static Reflection::BoundProp<bool> prop_UseInstancePacketCache("UseInstancePacketCache", "Network", &NetworkSettings::useInstancePacketCache);
static Reflection::BoundProp<bool> prop_IsQueueErrorComputed("IsQueueErrorComputed", "Network", &NetworkSettings::isQueueErrorComputed);
static Reflection::BoundProp<bool> prop_TrackDataTypes("TrackDataTypes", "Diagnostics", &NetworkSettings::trackDataTypes);
static Reflection::BoundProp<bool> prop_PrintSplitMessage("PrintSplitMessage", "Diagnostics", &NetworkSettings::printSplitMessages);
static Reflection::BoundProp<bool> prop_PrintTouches("PrintTouches", "Diagnostics", &NetworkSettings::m_unk0x68);
static Reflection::BoundProp<bool> prop_PrintInstances("PrintInstances", "Diagnostics", &NetworkSettings::printInstances);
static Reflection::BoundProp<bool> prop_PrintStreamInstanceQuota("PrintStreamInstanceQuota", "Diagnostics", &NetworkSettings::printStreamInstanceQuota);
static Reflection::BoundProp<bool> prop_PrintProperties("PrintProperties", "Diagnostics", &NetworkSettings::m_unk0x69);
static Reflection::BoundProp<bool> prop_PrintPhysicsErrors("PrintPhysicsErrors", "Diagnostics", &NetworkSettings::m_unk0x65);
static Reflection::BoundProp<bool> prop_ArePhysicsRejectionsReported("ArePhysicsRejectionsReported", "Diagnostics", &NetworkSettings::m_unk0x6b);
static Reflection::BoundProp<bool> prop_PrintEvents("PrintEvents", "Diagnostics", &NetworkSettings::printEvents);
static Reflection::BoundProp<double> prop_IncommingReplicationLag("IncommingReplicationLag", "Diagnostics", &NetworkSettings::m_unk0x70);
static Reflection::BoundProp<bool> prop_ExperimentalPhysicsEnabled("ExperimentalPhysicsEnabled", "Physics", &NetworkSettings::distributedPhysicsEnabled);
static Reflection::BoundProp<int> prop_CanSendPacketBufferLimit("CanSendPacketBufferLimit", "Data", &NetworkSettings::m_unk0xe8);
static Reflection::BoundProp<int> prop_SendPacketBufferLimit("SendPacketBufferLimit", "Data", &NetworkSettings::m_unk0xec);
static Reflection::BoundProp<int> prop_MaxDataModelSendBuffer("MaxDataModelSendBuffer", "Data", &NetworkSettings::m_unk0xe8, Reflection::PropertyDescriptor::UI);
static Reflection::BoundProp<bool> prop_EnableHeavyCompression("EnableHeavyCompression", "Optimization", &NetworkSettings::m_unk0xc8, Reflection::PropertyDescriptor::HIDDEN_SCRIPTING);

}
