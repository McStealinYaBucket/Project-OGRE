/* App/v8datamodel/DebugSettings.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/DebugSettings.h"
#include "decomp.h"

namespace RBX {
	const char* const sDebugSettings = "DebugSettings";
	// 2016-carry ("?" default, written by the build stamp at startup).
	std::string DebugSettings::robloxVersion = "?";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

namespace RBX {
	// The graphics card description the Windows player sizes its window by (View::calcDefaultResolution
	// 0x00467dd0). Not written yet (1,000+ bytes of SetupDi/registry queries).
	// STUB: PLAYER 0x00659170
	// STUB: STUDIO 0x00773bf0
	std::string DebugSettings::gfxcard() const
	{
		STUB(0x00659170);
		return std::string();
	}

	// Not written yet: returns the first field of the video-card info struct (callee PLAYER 0x009eebb0).
	// STUB: PLAYER 0x00659910
	// STUB: STUDIO 0x00774340
	int DebugSettings::videoMemory() const
	{
		STUB(0x00659910);
		return 0;
	}
}



// EnumDesc<T> ctors, 2013 bytes (registration order, values and legacy names); they sit
// at the end of the file so no 2013 assert line above them moves.
#include "reflection/enumconverter.h"

namespace RBX {
namespace Reflection {

// FUNCTION: PLAYER 0x0065c640
// FUNCTION: STUDIO 0x00775d40
template<>
EnumDesc<TaskScheduler::ThreadPoolConfig>::EnumDesc()
	: EnumDescriptor("ThreadPoolConfig", typeid(TaskScheduler::ThreadPoolConfig))
{
	addPair(TaskScheduler::Auto, "Auto");
	addPair(TaskScheduler::PerCore1, "PerCore1");
	addPair(TaskScheduler::PerCore2, "PerCore2");
	addPair(TaskScheduler::PerCore3, "PerCore3");
	addPair(TaskScheduler::PerCore4, "PerCore4");
	addPair(TaskScheduler::Threads1, "Threads1");
	addPair(TaskScheduler::Threads2, "Threads2");
	addPair(TaskScheduler::Threads3, "Threads3");
	addPair(TaskScheduler::Threads4, "Threads4");
	addPair(TaskScheduler::Threads8, "Threads8");
	addPair(TaskScheduler::Threads16, "Threads16");
	addLegacy(201, "PartialThread", TaskScheduler::Auto);
}

template<>
const Type& Type::getSingleton<TaskScheduler::ThreadPoolConfig>()
{
	return EnumDesc<TaskScheduler::ThreadPoolConfig>::singleton();
}

template<> EnumRegistrar<TaskScheduler::ThreadPoolConfig> EnumRegistrar<TaskScheduler::ThreadPoolConfig>::registrar(0);
template<> TypeRegistrar<TaskScheduler::ThreadPoolConfig> TypeRegistrar<TaskScheduler::ThreadPoolConfig>::registrar(0);

// FUNCTION: PLAYER 0x0065c7e0
// FUNCTION: STUDIO 0x00775ee0
template<>
EnumDesc<TaskScheduler::PriorityMethod>::EnumDesc()
	: EnumDescriptor("PriorityMethod", typeid(TaskScheduler::PriorityMethod))
{
	addPair(TaskScheduler::LastError, "LastError");
	addPair(TaskScheduler::AccumulatedError, "AccumulatedError");
	addPair(TaskScheduler::FIFO, "FIFO");
}

template<>
const Type& Type::getSingleton<TaskScheduler::PriorityMethod>()
{
	return EnumDesc<TaskScheduler::PriorityMethod>::singleton();
}

template<> EnumRegistrar<TaskScheduler::PriorityMethod> EnumRegistrar<TaskScheduler::PriorityMethod>::registrar(0);
template<> TypeRegistrar<TaskScheduler::PriorityMethod> TypeRegistrar<TaskScheduler::PriorityMethod>::registrar(0);

// FUNCTION: PLAYER 0x0065c900
// FUNCTION: STUDIO 0x00776000
template<>
EnumDesc<TaskScheduler::Job::SleepAdjustMethod>::EnumDesc()
	: EnumDescriptor("SleepAdjustMethod", typeid(TaskScheduler::Job::SleepAdjustMethod))
{
	addPair(TaskScheduler::Job::None, "None");
	addPair(TaskScheduler::Job::LastSample, "LastSample");
	addPair(TaskScheduler::Job::AverageInterval, "AverageInterval");
}

template<>
const Type& Type::getSingleton<TaskScheduler::Job::SleepAdjustMethod>()
{
	return EnumDesc<TaskScheduler::Job::SleepAdjustMethod>::singleton();
}

template<> EnumRegistrar<TaskScheduler::Job::SleepAdjustMethod> EnumRegistrar<TaskScheduler::Job::SleepAdjustMethod>::registrar(0);
template<> TypeRegistrar<TaskScheduler::Job::SleepAdjustMethod> TypeRegistrar<TaskScheduler::Job::SleepAdjustMethod>::registrar(0);

// FUNCTION: PLAYER 0x0065ca20
// FUNCTION: STUDIO 0x00776120
template<>
EnumDesc<DebugSettings::ErrorReporting>::EnumDesc()
	: EnumDescriptor("ErrorReporting", typeid(DebugSettings::ErrorReporting))
{
	addPair(DebugSettings::DontReport, "DontReport");
	addPair(DebugSettings::Prompt, "Prompt");
	addPair(DebugSettings::Report, "Report");
}

template<>
const Type& Type::getSingleton<DebugSettings::ErrorReporting>()
{
	return EnumDesc<DebugSettings::ErrorReporting>::singleton();
}

template<> EnumRegistrar<DebugSettings::ErrorReporting> EnumRegistrar<DebugSettings::ErrorReporting>::registrar(0);
template<> TypeRegistrar<DebugSettings::ErrorReporting> TypeRegistrar<DebugSettings::ErrorReporting>::registrar(0);

// FUNCTION: PLAYER 0x0065cfd0
// FUNCTION: STUDIO 0x007763a0
template<>
EnumDesc<Time::SampleMethod>::EnumDesc()
	: EnumDescriptor("TickCountSampleMethod", typeid(Time::SampleMethod))
{
	addPair(Time::Fast, "Fast");
	addPair(Time::Benchmark, "Benchmark");
	addPair(Time::Precise, "Precise");
}

template<>
const Type& Type::getSingleton<Time::SampleMethod>()
{
	return EnumDesc<Time::SampleMethod>::singleton();
}

template<> EnumRegistrar<Time::SampleMethod> EnumRegistrar<Time::SampleMethod>::registrar(0);
template<> TypeRegistrar<Time::SampleMethod> TypeRegistrar<Time::SampleMethod>::registrar(0);

} // namespace Reflection
} // namespace RBX

namespace RBX {

// FUNCTION: PLAYER 0x0065fa10
// FUNCTION: STUDIO 0x00778980
DebugSettings::DebugSettings()
	: stackTracingEnabled(true)
	, m_unk0x68(0)
	, m_unk0x6c(0)
	, m_unk0x70(false)
	, m_unk0x71(false)
	, isFmodProfilingEnabled(false)
	, m_unk0x73(false)
	, m_unk0x74(2)
	, m_unk0x78(false)
{
	Instance::setName("Diagnostics");
}

} // namespace RBX

DECOMP_SIZE_ASSERT(RBX::DebugSettings, 0x7c);

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
#include "rbx/rbxtime.h"
namespace RBX {
static Reflection::PropDescriptor<DebugSettings, std::string> prop_RobloxVersion("RobloxVersion", "Profile", &DebugSettings::getRobloxVersion, NULL);
static Reflection::PropDescriptor<DebugSettings, std::string> prop_RobloxProductName("RobloxProductName", "Profile", &DebugSettings::getRobloxProductName, NULL);
static Reflection::PropDescriptor<DebugSettings, float> prop_VertexShaderModel("VertexShaderModel", "Profile", &DebugSettings::getVertexShaderModel, NULL);
static Reflection::PropDescriptor<DebugSettings, float> prop_PixelShaderModel("PixelShaderModel", "Profile", &DebugSettings::getPixelShaderModel, NULL);
static Reflection::PropDescriptor<DebugSettings, int> prop_VideoMemory("VideoMemory", "Profile", &DebugSettings::getVideoMemory, NULL);
static Reflection::PropDescriptor<DebugSettings, int> prop_CpuSpeed("CpuSpeed", "Profile", &DebugSettings::getCpuSpeed, NULL);
static Reflection::PropDescriptor<DebugSettings, int> prop_CpuCount("CpuCount", "Profile", &DebugSettings::getCpuCount, NULL);
static Reflection::PropDescriptor<DebugSettings, int> prop_OsPlatformId("OsPlatformId", "Profile", &DebugSettings::getOsPlatformId, NULL);
static Reflection::PropDescriptor<DebugSettings, std::string> prop_OsPlatform("OsPlatform", "Profile", &DebugSettings::getOsPlatform, NULL);
static Reflection::PropDescriptor<DebugSettings, std::string> prop_OsVer("OsVer", "Profile", &DebugSettings::getOsVer, NULL);
static Reflection::PropDescriptor<DebugSettings, bool> prop_OsIs64Bit("OsIs64Bit", "Profile", &DebugSettings::getOsIs64Bit, NULL);
static Reflection::PropDescriptor<DebugSettings, std::string> prop_SystemProductName("SystemProductName", "Profile", &DebugSettings::getSystemProductName, NULL);
static Reflection::PropDescriptor<DebugSettings, std::string> prop_GfxCard("GfxCard", "Profile", &DebugSettings::getGfxCard, NULL);
static Reflection::PropDescriptor<DebugSettings, std::string> prop_CPU("CPU", "Profile", &DebugSettings::getCPU, NULL);
static Reflection::PropDescriptor<DebugSettings, std::string> prop_SIMD("SIMD", "Profile", &DebugSettings::getSIMD, NULL);
static Reflection::PropDescriptor<DebugSettings, int> prop_RAM("RAM", "Profile", &DebugSettings::getRAM, NULL);
static Reflection::PropDescriptor<DebugSettings, int> prop_TotalPhysicalMemory("TotalPhysicalMemory", "Profile", &DebugSettings::getTotalPhysicalMemory, NULL);
static Reflection::PropDescriptor<DebugSettings, std::string> prop_Resolution("Resolution", "Profile", &DebugSettings::getResolution, NULL);
static Reflection::PropDescriptor<DebugSettings, int> prop_NameDatabaseSize("NameDatabaseSize", "Performance", &DebugSettings::getNameDatabaseSize, NULL);
static Reflection::PropDescriptor<DebugSettings, int> prop_NameDatabaseBytes("NameDatabaseBytes", "Performance", &DebugSettings::getNameDatabaseBytes, NULL);
static Reflection::PropDescriptor<DebugSettings, int> prop_AvailablePhysicalMemory("AvailablePhysicalMemory", "Performance", &DebugSettings::getAvailablePhysicalMemory, NULL);
static Reflection::PropDescriptor<DebugSettings, double> prop_ElapsedTime("ElapsedTime", "Performance", &DebugSettings::getElapsedTime, NULL);
static Reflection::PropDescriptor<DebugSettings, double> prop_ProcessCores("ProcessCores", "Performance", &DebugSettings::getProcessCores, NULL);
static Reflection::PropDescriptor<DebugSettings, int> prop_TotalProcessorTime("TotalProcessorTime", "Performance", &DebugSettings::getTotalProcessorTime, NULL);
static Reflection::PropDescriptor<DebugSettings, int> prop_ProcessorTime("ProcessorTime", "Performance", &DebugSettings::getProcessorTime, NULL);
static Reflection::PropDescriptor<DebugSettings, int> prop_PrivateBytes("PrivateBytes", "Performance", &DebugSettings::getPrivateBytes, NULL);
static Reflection::PropDescriptor<DebugSettings, int> prop_PrivateWorkingSetBytes("PrivateWorkingSetBytes", "Performance", &DebugSettings::getPrivateWorkingSetBytes, NULL);
static Reflection::PropDescriptor<DebugSettings, int> prop_VirtualBytes("VirtualBytes", "Performance", &DebugSettings::getVirtualBytes, NULL);
static Reflection::PropDescriptor<DebugSettings, int> prop_PageFileBytes("PageFileBytes", "Performance", &DebugSettings::getPageFileBytes, NULL);
static Reflection::PropDescriptor<DebugSettings, int> prop_PageFaultsPerSecond("PageFaultsPerSecond", "Performance", &DebugSettings::getPageFaultsPerSecond, NULL);
static Reflection::PropDescriptor<DebugSettings, int> prop_InstanceCount("InstanceCount", "Performance", &DebugSettings::getInstanceCount, NULL);
static Reflection::PropDescriptor<DebugSettings, int> prop_PlayerCount("PlayerCount", "Performance", &DebugSettings::getPlayerCount, NULL);
static Reflection::PropDescriptor<DebugSettings, int> prop_DataModel("DataModel", "Performance", &DebugSettings::getDataModel, NULL);
static Reflection::PropDescriptor<DebugSettings, int> prop_JobCount("JobCount", "Performance", &DebugSettings::getJobCount, NULL);
static Reflection::PropDescriptor<DebugSettings, int> prop_CdnSuccessCount("CdnSuccessCount", "Performance", &DebugSettings::getCdnSuccessCount, NULL);
static Reflection::PropDescriptor<DebugSettings, int> prop_CdnFailureCount("CdnFailureCount", "Performance", &DebugSettings::getCdnFailureCount, NULL);
static Reflection::PropDescriptor<DebugSettings, int> prop_AltCdnSuccessCount("AltCdnSuccessCount", "Performance", &DebugSettings::getAltCdnSuccessCount, NULL);
static Reflection::PropDescriptor<DebugSettings, int> prop_AltCdnFailureCount("AltCdnFailureCount", "Performance", &DebugSettings::getAltCdnFailureCount, NULL);
static Reflection::PropDescriptor<DebugSettings, int> prop_BlockMeshSize("BlockMeshSize", "Performance", &DebugSettings::getBlockMeshSize, NULL);
static Reflection::PropDescriptor<DebugSettings, double> prop_LastCdnFailureTimeSpan("LastCdnFailureTimeSpan", "Performance", &DebugSettings::getLastCdnFailureTimeSpan, NULL);
static Reflection::PropDescriptor<DebugSettings, int> prop_RobloxSuccessCount("RobloxSuccessCount", "Performance", &DebugSettings::getRobloxSuccessCount, NULL);
static Reflection::PropDescriptor<DebugSettings, int> prop_RobloxFailureCount("RobloxFailureCount", "Performance", &DebugSettings::getRobloxFailureCount, NULL);
static Reflection::PropDescriptor<DebugSettings, double> prop_RobloxRespoceTime("RobloxRespoceTime", "Performance", &DebugSettings::getRobloxRespoceTime, NULL);
static Reflection::PropDescriptor<DebugSettings, double> prop_CdnResponceTime("CdnResponceTime", "Performance", &DebugSettings::getCdnResponceTime, NULL);
static Reflection::BoundFuncDesc<DebugSettings, boost::shared_ptr<const RBX::Reflection::Tuple>()> func_ResetCdnFailureCounts(&DebugSettings::resetCdnFailureCounts, "ResetCdnFailureCounts", Security::LocalUser);
static Reflection::EnumPropDescriptor<DebugSettings, RBX::DebugSettings::ErrorReporting> prop_ErrorReporting("ErrorReporting", "Errors", &DebugSettings::getErrorReporting, &DebugSettings::setErrorReporting);
static Reflection::BoundFuncDesc<DebugSettings, void()> func_LegacyScriptMode(&DebugSettings::legacyScriptMode, "LegacyScriptMode", Security::LocalUser, Reflection::Descriptor::Attributes::deprecated());
static Reflection::BoundFuncDesc<DebugSettings, void(bool)> func_SetBlockingRemove(&DebugSettings::setBlockingRemove, "SetBlockingRemove", "value", Security::LocalUser);
static Reflection::PropDescriptor<DebugSettings, bool> prop_IsProfilingEnabled("IsProfilingEnabled", "Benchmarking", &DebugSettings::getIsProfilingEnabled, &DebugSettings::setIsProfilingEnabled);
static Reflection::PropDescriptor<DebugSettings, double> prop_ProfilingWindow("ProfilingWindow", "Benchmarking", &DebugSettings::getProfilingWindow, &DebugSettings::setProfilingWindow);
static Reflection::EnumPropDescriptor<DebugSettings, RBX::Time::SampleMethod> prop_TickCountPreciseOverride("TickCountPreciseOverride", "Benchmarking", &DebugSettings::getTickCountPreciseOverride, &DebugSettings::setTickCountPreciseOverride);
static Reflection::PropDescriptor<DebugSettings, int> prop_LuaRamLimit("LuaRamLimit", "Limits", &DebugSettings::getLuaRamLimit, &DebugSettings::setLuaRamLimit);
static Reflection::PropDescriptor<DebugSettings, int> prop_InstanceCountLimit("InstanceCountLimit", "Limits", &DebugSettings::getInstanceCountLimit, &DebugSettings::setInstanceCountLimit);
static Reflection::PropDescriptor<DebugSettings, bool> prop_EnforceInstanceCountLimit("EnforceInstanceCountLimit", "Limits", &DebugSettings::getEnforceInstanceCountLimit, &DebugSettings::setEnforceInstanceCountLimit);

// STUB: STUDIO 0x0060a7c0
std::string DebugSettings::getRobloxProductName() const
{
	return std::string();
}

float DebugSettings::getVertexShaderModel() const
{
	return float();
}

// STUB: STUDIO 0x00773910
float DebugSettings::getPixelShaderModel() const
{
	return float();
}

int DebugSettings::getVideoMemory() const
{
	return int();
}

// STUB: STUDIO 0x007739a0
int DebugSettings::getCpuSpeed() const
{
	return int();
}

// STUB: STUDIO 0x00773a00
int DebugSettings::getCpuCount() const
{
	return int();
}

int DebugSettings::getOsPlatformId() const
{
	return int();
}

// STUB: STUDIO 0x00773ad0
std::string DebugSettings::getOsPlatform() const
{
	return std::string();
}

// STUB: STUDIO 0x00773a60
std::string DebugSettings::getOsVer() const
{
	return std::string();
}

// STUB: STUDIO 0x00773b00
bool DebugSettings::getOsIs64Bit() const
{
	return bool();
}

// STUB: STUDIO 0x00773b30
std::string DebugSettings::getSystemProductName() const
{
	return std::string();
}

std::string DebugSettings::getGfxCard() const
{
	return std::string();
}

// STUB: STUDIO 0x00774030
std::string DebugSettings::getCPU() const
{
	return std::string();
}

// STUB: STUDIO 0x007740d0
std::string DebugSettings::getSIMD() const
{
	return std::string();
}

int DebugSettings::getRAM() const
{
	return int();
}

int DebugSettings::getTotalPhysicalMemory() const
{
	return int();
}

// STUB: STUDIO 0x00774220
std::string DebugSettings::getResolution() const
{
	return std::string();
}

// STUB: STUDIO 0x00773610
int DebugSettings::getNameDatabaseSize() const
{
	return int();
}

// STUB: STUDIO 0x00773620
int DebugSettings::getNameDatabaseBytes() const
{
	return int();
}

// STUB: STUDIO 0x007741c0
int DebugSettings::getAvailablePhysicalMemory() const
{
	return int();
}

// STUB: STUDIO 0x00775580
double DebugSettings::getElapsedTime() const
{
	return double();
}

// STUB: STUDIO 0x007754f0
double DebugSettings::getProcessCores() const
{
	return double();
}

// STUB: STUDIO 0x00775610
int DebugSettings::getTotalProcessorTime() const
{
	return int();
}

// STUB: STUDIO 0x007756a0
int DebugSettings::getProcessorTime() const
{
	return int();
}

// STUB: STUDIO 0x00775730
int DebugSettings::getPrivateBytes() const
{
	return int();
}

// STUB: STUDIO 0x007757c0
int DebugSettings::getPrivateWorkingSetBytes() const
{
	return int();
}

// STUB: STUDIO 0x00775850
int DebugSettings::getVirtualBytes() const
{
	return int();
}

// STUB: STUDIO 0x007758e0
int DebugSettings::getPageFileBytes() const
{
	return int();
}

// STUB: STUDIO 0x00775970
int DebugSettings::getPageFaultsPerSecond() const
{
	return int();
}

// STUB: STUDIO 0x007742a0
int DebugSettings::getInstanceCount() const
{
	return int();
}

// STUB: STUDIO 0x00774330
int DebugSettings::getPlayerCount() const
{
	return int();
}

// STUB: STUDIO 0x00774320
int DebugSettings::getDataModel() const
{
	return int();
}

// STUB: STUDIO 0x007742b0
int DebugSettings::getJobCount() const
{
	return int();
}

// STUB: STUDIO 0x00773840
int DebugSettings::getCdnSuccessCount() const
{
	return int();
}

// STUB: STUDIO 0x00773850
int DebugSettings::getCdnFailureCount() const
{
	return int();
}

// STUB: STUDIO 0x00773860
int DebugSettings::getAltCdnSuccessCount() const
{
	return int();
}

// STUB: STUDIO 0x00773870
int DebugSettings::getAltCdnFailureCount() const
{
	return int();
}

// STUB: STUDIO 0x00778aa0
int DebugSettings::getBlockMeshSize() const
{
	return int();
}

// STUB: STUDIO 0x007738a0
double DebugSettings::getLastCdnFailureTimeSpan() const
{
	return double();
}

// STUB: STUDIO 0x00773880
int DebugSettings::getRobloxSuccessCount() const
{
	return int();
}

// STUB: STUDIO 0x00773890
int DebugSettings::getRobloxFailureCount() const
{
	return int();
}

// STUB: STUDIO 0x00775450
double DebugSettings::getRobloxRespoceTime() const
{
	return double();
}

// STUB: STUDIO 0x007754a0
double DebugSettings::getCdnResponceTime() const
{
	return double();
}

// STUB: STUDIO 0x007778d0
boost::shared_ptr<const RBX::Reflection::Tuple> DebugSettings::resetCdnFailureCounts()
{
	return boost::shared_ptr<const RBX::Reflection::Tuple>();
}

RBX::DebugSettings::ErrorReporting DebugSettings::getErrorReporting() const
{
	return RBX::DebugSettings::ErrorReporting();
}

// STUB: STUDIO 0x007738f0
void DebugSettings::setErrorReporting(RBX::DebugSettings::ErrorReporting value)
{
}

void DebugSettings::legacyScriptMode()
{
}

// STUB: STUDIO 0x00773570
void DebugSettings::setBlockingRemove(bool arg1)
{
}

// STUB: STUDIO 0x007738b0
bool DebugSettings::getIsProfilingEnabled() const
{
	return bool();
}

// STUB: STUDIO 0x007738c0
void DebugSettings::setIsProfilingEnabled(bool value)
{
}

// STUB: STUDIO 0x007738d0
double DebugSettings::getProfilingWindow() const
{
	return double();
}

// STUB: STUDIO 0x007738e0
void DebugSettings::setProfilingWindow(double value)
{
}

// STUB: STUDIO 0x00773580
RBX::Time::SampleMethod DebugSettings::getTickCountPreciseOverride() const
{
	return RBX::Time::SampleMethod();
}

// STUB: STUDIO 0x00773590
void DebugSettings::setTickCountPreciseOverride(RBX::Time::SampleMethod value)
{
}

// STUB: STUDIO 0x00773690
int DebugSettings::getLuaRamLimit() const
{
	return int();
}

// STUB: STUDIO 0x007736a0
void DebugSettings::setLuaRamLimit(int value)
{
}
}
