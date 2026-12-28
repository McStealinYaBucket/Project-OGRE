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

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::PropDescriptor<NetworkSettings, float> prop_DataSendRate("DataSendRate", "Network", &NetworkSettings::getDataSendRate, &NetworkSettings::setDataSendRate);
static Reflection::PropDescriptor<NetworkSettings, float> prop_DataGCRate("DataGCRate", "Network", &NetworkSettings::getDataGCRate, &NetworkSettings::setDataGCRate);
static Reflection::PropDescriptor<NetworkSettings, float> prop_PhysicsSendRate("PhysicsSendRate", "Network", &NetworkSettings::getPhysicsSendRate, &NetworkSettings::setPhysicsSendRate);
static Reflection::PropDescriptor<NetworkSettings, double> prop_ReceiveRate("ReceiveRate", "Network", &NetworkSettings::getReceiveRate, &NetworkSettings::setReceiveRate);
static Reflection::PropDescriptor<NetworkSettings, std::string> prop_ReportStatURL("ReportStatURL", "Network", &NetworkSettings::getReportStatURL, &NetworkSettings::setReportStatURL, Reflection::PropertyDescriptor::Attributes::deprecated(Reflection::PropertyDescriptor::HIDDEN_SCRIPTING));
static Reflection::EnumPropDescriptor<NetworkSettings, RBX::NetworkSettings::PhysicsSendMethod> prop_PhysicsSend("PhysicsSend", "Physics", &NetworkSettings::getPhysicsSend, &NetworkSettings::setPhysicsSend);
static Reflection::EnumPropDescriptor<NetworkSettings, RBX::NetworkSettings::PhysicsReceiveMethod> prop_PhysicsReceive("PhysicsReceive", "Physics", &NetworkSettings::getPhysicsReceive, &NetworkSettings::setPhysicsReceive);
static Reflection::EnumPropDescriptor<NetworkSettings, PacketPriority> prop_PhysicsSendPriority("PhysicsSendPriority", "Physics", &NetworkSettings::getPhysicsSendPriority, &NetworkSettings::setPhysicsSendPriority, Reflection::PropertyDescriptor::HIDDEN_SCRIPTING);
static Reflection::PropDescriptor<NetworkSettings, int> prop_PhysicsMtuAdjust("PhysicsMtuAdjust", "Physics", &NetworkSettings::getPhysicsMtuAdjust, &NetworkSettings::setPhysicsMtuAdjust);
static Reflection::PropDescriptor<NetworkSettings, int> prop_DataMtuAdjust("DataMtuAdjust", "Data", &NetworkSettings::getDataMtuAdjust, &NetworkSettings::setDataMtuAdjust);
// TODO (our getter returns int): static Reflection::EnumPropDescriptor<NetworkSettings, PacketPriority> prop_DataSendPriority("DataSendPriority", "Data", &NetworkSettings::getDataSendPriority, &NetworkSettings::setDataSendPriority, Reflection::PropertyDescriptor::HIDDEN_SCRIPTING);
static Reflection::PropDescriptor<NetworkSettings, int> prop_ExtraMemoryUsed("ExtraMemoryUsed", "Data", &NetworkSettings::getExtraMemoryUsed, &NetworkSettings::setExtraMemoryUsed, Reflection::PropertyDescriptor::HIDDEN_SCRIPTING, Security::LocalUser);
static Reflection::PropDescriptor<NetworkSettings, float> prop_FreeMemoryMBytes("FreeMemoryMBytes", "Data", &NetworkSettings::getFreeMemoryMBytes, NULL, Reflection::PropertyDescriptor::HIDDEN_SCRIPTING, Security::LocalUser);
static Reflection::PropDescriptor<NetworkSettings, float> prop_FreeMemoryPoolMBytes("FreeMemoryPoolMBytes", "Data", &NetworkSettings::getFreeMemoryPoolMBytes, NULL, Reflection::PropertyDescriptor::HIDDEN_SCRIPTING, Security::LocalUser);
static Reflection::PropDescriptor<NetworkSettings, bool> prop_RenderStreamedRegions("RenderStreamedRegions", "Appearance", &NetworkSettings::getRenderStreamedRegions, &NetworkSettings::setRenderStreamedRegions);

// STUB: STUDIO 0x00607c90
float NetworkSettings::getDataSendRate() const
{
	return float();
}

// STUB: STUDIO 0x006080e0
void NetworkSettings::setDataSendRate(float value)
{
}

// STUB: STUDIO 0x00607ca0
float NetworkSettings::getDataGCRate() const
{
	return float();
}

// STUB: STUDIO 0x00608150
void NetworkSettings::setDataGCRate(float value)
{
}

// STUB: STUDIO 0x00607cb0
float NetworkSettings::getPhysicsSendRate() const
{
	return float();
}

// STUB: STUDIO 0x006081c0
void NetworkSettings::setPhysicsSendRate(float value)
{
}

// STUB: STUDIO 0x00608230
void NetworkSettings::setReceiveRate(double value)
{
}

// STUB: STUDIO 0x00607c40
std::string NetworkSettings::getReportStatURL() const
{
	return std::string();
}

void NetworkSettings::setReportStatURL(std::string value)
{
}

RBX::NetworkSettings::PhysicsSendMethod NetworkSettings::getPhysicsSend() const
{
	return RBX::NetworkSettings::PhysicsSendMethod();
}

// STUB: STUDIO 0x00607ce0
void NetworkSettings::setPhysicsSend(RBX::NetworkSettings::PhysicsSendMethod value)
{
}

// STUB: STUDIO 0x00607c30
RBX::NetworkSettings::PhysicsReceiveMethod NetworkSettings::getPhysicsReceive() const
{
	return RBX::NetworkSettings::PhysicsReceiveMethod();
}

// STUB: STUDIO 0x00607d70
void NetworkSettings::setPhysicsReceive(RBX::NetworkSettings::PhysicsReceiveMethod value)
{
}

// STUB: STUDIO 0x00607c10
PacketPriority NetworkSettings::getPhysicsSendPriority() const
{
	return PacketPriority();
}

// STUB: STUDIO 0x00607d10
void NetworkSettings::setPhysicsSendPriority(PacketPriority value)
{
}

// STUB: STUDIO 0x00608020
void NetworkSettings::setPhysicsMtuAdjust(int value)
{
}

// STUB: STUDIO 0x00607c80
int NetworkSettings::getDataMtuAdjust() const
{
	return int();
}

// STUB: STUDIO 0x00608080
void NetworkSettings::setDataMtuAdjust(int value)
{
}

// STUB: STUDIO 0x00607d40
void NetworkSettings::setDataSendPriority(PacketPriority value)
{
}

// STUB: STUDIO 0x00607cc0
int NetworkSettings::getExtraMemoryUsed() const
{
	return int();
}

// STUB: STUDIO 0x00607dc0
void NetworkSettings::setExtraMemoryUsed(int value)
{
}

// STUB: STUDIO 0x00607df0
float NetworkSettings::getFreeMemoryMBytes() const
{
	return float();
}

// STUB: STUDIO 0x00607e30
float NetworkSettings::getFreeMemoryPoolMBytes() const
{
	return float();
}

// STUB: STUDIO 0x00607e80
bool NetworkSettings::getRenderStreamedRegions() const
{
	return bool();
}

// STUB: STUDIO 0x00607e50
void NetworkSettings::setRenderStreamedRegions(bool value)
{
}
}
