/* App/v8datamodel/DebugSettings.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/DebugSettings.h"
#include "decomp.h"
#include "V8DataModel/Humanoid.h"
#include "V8DataModel/TeleportService.h"

namespace RBX {
	const char* const sDebugSettings = "DebugSettings";
	// 2016-carry ("?" default, written by the build stamp at startup).
	std::string DebugSettings::robloxVersion = "?";
	std::string DebugSettings::robloxProductName = "?";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

#include "rbx/ProcessPerfCounter.h"
#include "rbx/RbxDbgInfo.h"
#include "util/RegistryUtil.h"
#include "v8world/Block.h"
#include <setupapi.h>
#pragma comment(lib, "setupapi.lib")
#include "Util/Http.h"

namespace RBX {
	// The machine facts the profile properties read (ctor PLAYER 0x009eebb0, a Base function not
	// written yet; layout from the 2013 readers below).
	struct SystemInfo_unk0x009eebb0
	{
		int videoMemory;					// 0x00 MB
		int cpuSpeed;						// 0x04
		int cpuCount;						// 0x08
		std::string cpu;					// 0x0c
		int totalPhysicalMemory;			// 0x28 MB
		int availablePhysicalMemory;		// 0x2c MB
		std::string resolution;				// 0x30
		SystemInfo_unk0x009eebb0();
	};

	// STUB: PLAYER 0x009eebb0
	// STUB: STUDIO 0x00a979f0
	__declspec(noinline) SystemInfo_unk0x009eebb0::SystemInfo_unk0x009eebb0()
	{
		STUB(0x009eebb0);
	}
}

namespace RBX {
	// The graphics card description the Windows player sizes its window by (View::calcDefaultResolution
	// 0x00467dd0).
	// STUB: PLAYER 0x00659170
	// STUB: STUDIO 0x00773bf0
	std::string DebugSettings::gfxcard() const
	{
		DISPLAY_DEVICEA display;
		memset(&display, 0, sizeof(display));
		display.cb = sizeof(display);
		EnumDisplayDevicesA(NULL, 0, &display, 0);

		SP_CLASSIMAGELIST_DATA imageList = {0};
		imageList.cbSize = sizeof(imageList);
		if (!SetupDiGetClassImageList(&imageList))
			return "";

		char name[64] = {0};
		HDEVINFO devices = SetupDiGetClassDevsA(NULL, 0, 0, DIGCF_PRESENT | DIGCF_ALLCLASSES | DIGCF_PROFILE);
		if (devices == INVALID_HANDLE_VALUE)
		{
			SetupDiDestroyDeviceInfoList(devices);
			return "";
		}

		SP_DEVINFO_DATA info = {0};
		info.cbSize = sizeof(info);
		for (short i = 0; SetupDiEnumDeviceInfo(devices, i, &info); ++i)
		{
			char className[260] = {0};
			DWORD regType = 0;
			if (SetupDiGetDeviceRegistryPropertyA(devices, &info, SPDRP_CLASS, &regType, (PBYTE)className, 259, NULL))
			{
				int imageIndex;
				DWORD requiredSize;
				if (SetupDiGetClassImageIndex(&imageList, &info.ClassGuid, &imageIndex)
					&& SetupDiGetClassDescriptionA(&info.ClassGuid, className, 260, &requiredSize))
				{
					if (SetupDiGetDeviceRegistryPropertyA(devices, &info, SPDRP_FRIENDLYNAME, NULL, (PBYTE)name, 63, NULL))
					{
						if (strcmp(name, display.DeviceString) == 0)
							break;
					}
					else if (SetupDiGetDeviceRegistryPropertyA(devices, &info, SPDRP_DEVICEDESC, NULL, (PBYTE)name, 63, NULL))
					{
						if (strcmp(name, display.DeviceString) == 0)
							break;
					}
				}
			}
		}

		std::string driver("unknown");
		char driverKey[64] = {0};
		info.cbSize = sizeof(info);
		if (SetupDiGetDeviceRegistryPropertyA(devices, &info, SPDRP_DRIVER, NULL, (PBYTE)driverKey, 63, NULL))
			driver = driverKey;
		SetupDiDestroyDeviceInfoList(devices);
		SetupDiDestroyClassImageList(&imageList);

		std::string version("");
		RegistryUtil::readString("HKEY_LOCAL_MACHINE\\SYSTEM\\CurrentControlSet\\Control\\Class\\" + driver + "\\DriverVersion", version);
		return std::string(display.DeviceString) + " drv=" + version;
	}

	// Not written yet: returns the first field of the video-card info struct (callee PLAYER 0x009eebb0).
	// FUNCTION: PLAYER 0x00659910
	// FUNCTION: STUDIO 0x00774340
	int DebugSettings::videoMemory() const
	{
		return SystemInfo_unk0x009eebb0().videoMemory;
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

#include "Network/Player.h"
#include "Util/Http.h"
#include "Util/Profiling.h"
#include "V8DataModel/DataModel.h"
#include "rbx/ProcessPerfCounter.h"
#include "rbx/SystemUtil.h"
// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
#include "rbx/rbxtime.h"
#include "Util/Http.h"
#include "Util/Name.h"
#include "Util/Profiling.h"
#include "script/LuaMemory.h"
#include "V8DataModel/DataModel.h"
#include "Network/Player.h"
namespace RBX {
static Reflection::PropDescriptor<DebugSettings, std::string> prop_RobloxVersion("RobloxVersion", "Profile", &DebugSettings::getRobloxVersion, NULL);
static Reflection::PropDescriptor<DebugSettings, std::string> prop_RobloxProductName("RobloxProductName", "Profile", &DebugSettings::getRobloxProductName, NULL);
static Reflection::PropDescriptor<DebugSettings, float> prop_getVertexShaderModel("VertexShaderModel", "Profile", &DebugSettings::getVertexShaderModel, NULL);
static Reflection::PropDescriptor<DebugSettings, float> prop_getPixelShaderModel("PixelShaderModel", "Profile", &DebugSettings::getPixelShaderModel, NULL);
static Reflection::PropDescriptor<DebugSettings, int> prop_videoMemory("VideoMemory", "Profile", &DebugSettings::getVideoMemory, NULL);
static Reflection::PropDescriptor<DebugSettings, int> prop_cpuSpeed("CpuSpeed", "Profile", &DebugSettings::cpuSpeed, NULL);
static Reflection::PropDescriptor<DebugSettings, int> prop_cpuCount("CpuCount", "Profile", &DebugSettings::cpuCount, NULL);
static Reflection::PropDescriptor<DebugSettings, int> prop_osPlatformId("OsPlatformId", "Profile", &DebugSettings::osPlatformId, NULL);
static Reflection::PropDescriptor<DebugSettings, std::string> prop_osPlatform("OsPlatform", "Profile", &DebugSettings::osPlatform, NULL);
static Reflection::PropDescriptor<DebugSettings, std::string> prop_osVer("OsVer", "Profile", &DebugSettings::osVer, NULL);
static Reflection::PropDescriptor<DebugSettings, bool> prop_osIs64Bit("OsIs64Bit", "Profile", &DebugSettings::osIs64Bit, NULL);
static Reflection::PropDescriptor<DebugSettings, std::string> prop_systemProductName("SystemProductName", "Profile", &DebugSettings::systemProductName, NULL);
static Reflection::PropDescriptor<DebugSettings, std::string> prop_gfxcard("GfxCard", "Profile", &DebugSettings::getGfxCard, NULL);
static Reflection::PropDescriptor<DebugSettings, std::string> prop_cpu("CPU", "Profile", &DebugSettings::cpu, NULL);
static Reflection::PropDescriptor<DebugSettings, std::string> prop_simd("SIMD", "Profile", &DebugSettings::simd, NULL);
static Reflection::PropDescriptor<DebugSettings, int> prop_ram("RAM", "Profile", &DebugSettings::totalPhysicalMemory, NULL);
static Reflection::PropDescriptor<DebugSettings, int> prop_totalPhysicalMemory("TotalPhysicalMemory", "Profile", &DebugSettings::getTotalPhysicalMemory, NULL);
static Reflection::PropDescriptor<DebugSettings, std::string> prop_resolution("Resolution", "Profile", &DebugSettings::resolution, NULL);
static Reflection::PropDescriptor<DebugSettings, int> prop_sfjsdlkfjlk("NameDatabaseSize", "Performance", &DebugSettings::nameDatabaseSize, NULL);
static Reflection::PropDescriptor<DebugSettings, int> prop_sfjsdlkgflk("NameDatabaseBytes", "Performance", &DebugSettings::nameDatabaseBytes, NULL);
static Reflection::PropDescriptor<DebugSettings, int> prop_availablePhysicalMemory("AvailablePhysicalMemory", "Performance", &DebugSettings::availablePhysicalMemory, NULL);
static Reflection::PropDescriptor<DebugSettings, double> prop_ElapsedTime("ElapsedTime", "Performance", &DebugSettings::getElapsedTime, NULL);
static Reflection::PropDescriptor<DebugSettings, double> prop_ProcessCores("ProcessCores", "Performance", &DebugSettings::processCores, NULL);
static Reflection::PropDescriptor<DebugSettings, int> prop_TotalProcessorTime("TotalProcessorTime", "Performance", &DebugSettings::totalProcessorTime, NULL);
static Reflection::PropDescriptor<DebugSettings, int> prop_ProcessorTime("ProcessorTime", "Performance", &DebugSettings::processorTime, NULL);
static Reflection::PropDescriptor<DebugSettings, int> prop_PrivateBytes("PrivateBytes", "Performance", &DebugSettings::privateBytes, NULL);
static Reflection::PropDescriptor<DebugSettings, int> prop_PrivateWorkingSetBytes("PrivateWorkingSetBytes", "Performance", &DebugSettings::privateWorkingSetBytes, NULL);
static Reflection::PropDescriptor<DebugSettings, int> prop_VirtualBytes("VirtualBytes", "Performance", &DebugSettings::GetVirtualBytes, NULL);
static Reflection::PropDescriptor<DebugSettings, int> prop_PageFileBytes("PageFileBytes", "Performance", &DebugSettings::GetPageFileBytes, NULL);
static Reflection::PropDescriptor<DebugSettings, int> prop_PageFaultsPerSecond("PageFaultsPerSecond", "Performance", &DebugSettings::GetPageFaultsPerSecond, NULL);
static Reflection::PropDescriptor<DebugSettings, int> prop_InstanceCount("InstanceCount", "Performance", &DebugSettings::instanceCount, NULL);
static Reflection::PropDescriptor<DebugSettings, int> prop_PlayerCount("PlayerCount", "Performance", &DebugSettings::getPlayerCount, NULL);
static Reflection::PropDescriptor<DebugSettings, int> prop_DataModelCount("DataModel", "Performance", &DebugSettings::getDataModelCount, NULL);
static Reflection::PropDescriptor<DebugSettings, int> prop_JobCount("JobCount", "Performance", &DebugSettings::jobCount, NULL);
static Reflection::PropDescriptor<DebugSettings, int> prop_CdnSuccesses("CdnSuccessCount", "Performance", &DebugSettings::getCdnSuccessCount, NULL);
static Reflection::PropDescriptor<DebugSettings, int> prop_CdnFailures("CdnFailureCount", "Performance", &DebugSettings::getCdnFailureCount, NULL);
static Reflection::PropDescriptor<DebugSettings, int> prop_AltCdnSuccesses("AltCdnSuccessCount", "Performance", &DebugSettings::getAlternateCdnSuccessCount, NULL);
static Reflection::PropDescriptor<DebugSettings, int> prop_AltCdnFailures("AltCdnFailureCount", "Performance", &DebugSettings::getAlternateCdnFailureCount, NULL);
static Reflection::PropDescriptor<DebugSettings, int> prop_blockMeshMapSize("BlockMeshSize", "Performance", &DebugSettings::getBlockMeshMapCount, NULL);
static Reflection::PropDescriptor<DebugSettings, double> prop_LastCdnFailureTimeSpan("LastCdnFailureTimeSpan", "Performance", &DebugSettings::getLastCdnFailureTimeSpan, NULL);
static Reflection::PropDescriptor<DebugSettings, int> prop_robloxSuccesses("RobloxSuccessCount", "Performance", &DebugSettings::getRobloxSuccessCount, NULL);
static Reflection::PropDescriptor<DebugSettings, int> prop_robloxFailures("RobloxFailureCount", "Performance", &DebugSettings::getRobloxFalureCount, NULL);
static Reflection::PropDescriptor<DebugSettings, double> prop_robloxResponce("RobloxRespoceTime", "Performance", &DebugSettings::getRobloxResponce, NULL);
static Reflection::PropDescriptor<DebugSettings, double> prop_cdnReponce("CdnResponceTime", "Performance", &DebugSettings::getCdnRespoce, NULL);
static Reflection::BoundFuncDesc<DebugSettings, boost::shared_ptr<const RBX::Reflection::Tuple>()> prop_ResetCdnFailures(&DebugSettings::resetCdnFailureCounts, "ResetCdnFailureCounts", Security::LocalUser);
static Reflection::EnumPropDescriptor<DebugSettings, RBX::DebugSettings::ErrorReporting> prop_errorReporting("ErrorReporting", "Errors", &DebugSettings::getErrorReporting, &DebugSettings::setErrorReporting);
static Reflection::BoundFuncDesc<DebugSettings, void()> func_LegacyScriptMode(&DebugSettings::noOpt, "LegacyScriptMode", Security::LocalUser, Reflection::Descriptor::Attributes::deprecated());
static Reflection::BoundFuncDesc<DebugSettings, void(bool)> func_BlockingRemove(&DebugSettings::setBlockingRemove, "SetBlockingRemove", "value", Security::LocalUser);
static Reflection::PropDescriptor<DebugSettings, bool> prop_Profiling("IsProfilingEnabled", "Benchmarking", &DebugSettings::getIsProfilingEnabled, &DebugSettings::setIsProfilingEnabled);
static Reflection::PropDescriptor<DebugSettings, double> prop_ProfilingWindow("ProfilingWindow", "Benchmarking", &DebugSettings::getProfilingWindow, &DebugSettings::setProfilingWindow);
static Reflection::EnumPropDescriptor<DebugSettings, RBX::Time::SampleMethod> prop_PrecisionOverride("TickCountPreciseOverride", "Benchmarking", &DebugSettings::getTickCountPreciseOverride, &DebugSettings::setTickCountPreciseOverride);
static Reflection::PropDescriptor<DebugSettings, int> prop_LuaRamLimit("LuaRamLimit", "Limits", &DebugSettings::getLuaRamLimit, &DebugSettings::setLuaRamLimit);
static Reflection::PropDescriptor<DebugSettings, int> prop_InstanceCountLimit("InstanceCountLimit", "Limits", &DebugSettings::getInstanceCountLimit, &DebugSettings::setInstanceCountLimit);
static Reflection::PropDescriptor<DebugSettings, bool> prop_EnforceInstanceCountLimit("EnforceInstanceCountLimit", "Limits", &DebugSettings::getEnforceInstanceCountLimit, &DebugSettings::setEnforceInstanceCountLimit);

float DebugSettings::getVertexShaderModel() const
{
	return m_unk0x6c;
}

// FUNCTION: PLAYER 0x00658ea0
// FUNCTION: STUDIO 0x00773910
float DebugSettings::getPixelShaderModel() const
{
	return m_unk0x68;
}

int DebugSettings::getVideoMemory() const
{
	STUB(0x7f00002d);
	return int();
}

// FUNCTION: PLAYER 0x00658f20
// FUNCTION: STUDIO 0x007739a0
int DebugSettings::cpuSpeed() const
{
	return SystemInfo_unk0x009eebb0().cpuSpeed;
}

// FUNCTION: PLAYER 0x00658f80
// FUNCTION: STUDIO 0x00773a00
int DebugSettings::cpuCount() const
{
	return SystemInfo_unk0x009eebb0().cpuCount;
}

int DebugSettings::osPlatformId() const
{
	STUB(0x7f00002e);
	return int();
}

// FUNCTION: PLAYER 0x00659050
// FUNCTION: STUDIO 0x00773ad0
std::string DebugSettings::osPlatform() const
{
	return "Win32";
}

// STUB: PLAYER 0x00658fe0
// STUB: STUDIO 0x00773a60
std::string DebugSettings::osVer() const
{
	OSVERSIONINFO osvi = {0};
	osvi.dwOSVersionInfoSize = sizeof(osvi);
	GetVersionEx(&osvi);
	return RBX::format("%d.%d.%d.%d", osvi.dwMajorVersion, osvi.dwMinorVersion, osvi.dwBuildNumber, osvi.dwPlatformId);
}

// FUNCTION: PLAYER 0x00659080
// FUNCTION: STUDIO 0x00773b00
bool DebugSettings::osIs64Bit() const
{
	BOOL isWow64 = FALSE;
	return IsWow64Process(GetCurrentProcess(), &isWow64) && isWow64;
}

// STUB: PLAYER 0x006590b0
// STUB: STUDIO 0x00773b30
std::string DebugSettings::systemProductName() const
{
	std::string result;
	if (RegistryUtil::readString("HKEY_LOCAL_MACHINE\\HARDWARE\\DESCRIPTION\\System\\BIOS\\SystemProductName", result))
		return result;
	return "";
}

std::string DebugSettings::getGfxCard() const
{
	STUB(0x7f00002f);
	return std::string();
}

// FUNCTION: PLAYER 0x006595b0
// FUNCTION: STUDIO 0x00774030
std::string DebugSettings::cpu() const
{
	std::string result = SystemInfo_unk0x009eebb0().cpu;
	RbxDbgInfo::SetCPUName(result.c_str());
	return result;
}

// FUNCTION: PLAYER 0x00659650
// FUNCTION: STUDIO 0x007740d0
std::string DebugSettings::simd() const
{
	if (G3D::System::hasSSE3())
		return "SSE3";
	if (G3D::System::hasSSE2())
		return "SSE2";
	if (G3D::System::hasSSE())
		return "SSE";
	return "None";
}

int DebugSettings::totalPhysicalMemory() const
{
	return 0;
}

// FUNCTION: PLAYER 0x006596e0
// FUNCTION: STUDIO 0x00774160
int DebugSettings::getTotalPhysicalMemory() const
{
	return SystemInfo_unk0x009eebb0().totalPhysicalMemory;
}

// FUNCTION: PLAYER 0x006597a0
// FUNCTION: STUDIO 0x00774220
std::string DebugSettings::resolution() const
{
	return SystemInfo_unk0x009eebb0().resolution;
}

// STUB: PLAYER 0x00658bb0
// STUB: STUDIO 0x00773610
int DebugSettings::nameDatabaseSize() const
{
	return Name::size();
}

// STUB: PLAYER 0x00658bc0
// STUB: STUDIO 0x00773620
int DebugSettings::nameDatabaseBytes() const
{
	return Name::approximateMemoryUsage();
}

// FUNCTION: PLAYER 0x00659740
// FUNCTION: STUDIO 0x007741c0
int DebugSettings::availablePhysicalMemory() const
{
	return SystemInfo_unk0x009eebb0().availablePhysicalMemory;
}

// FUNCTION: PLAYER 0x0065bcc0
// FUNCTION: STUDIO 0x00775580
double DebugSettings::getElapsedTime() const
{
	return CProcessPerfCounter::getInstance()->GetElapsedTime();
}

// FUNCTION: PLAYER 0x0065bc30
// FUNCTION: STUDIO 0x007754f0
double DebugSettings::processCores() const
{
	return CProcessPerfCounter::getInstance()->GetProcessCores();
}

// FUNCTION: PLAYER 0x0065bd50
// FUNCTION: STUDIO 0x00775610
int DebugSettings::totalProcessorTime() const
{
	return CProcessPerfCounter::getInstance()->GetTotalProcessorTime();
}

// FUNCTION: PLAYER 0x0065bde0
// FUNCTION: STUDIO 0x007756a0
int DebugSettings::processorTime() const
{
	return CProcessPerfCounter::getInstance()->GetProcessorTime();
}

// FUNCTION: PLAYER 0x0065be70
// FUNCTION: STUDIO 0x00775730
int DebugSettings::privateBytes() const
{
	return CProcessPerfCounter::getInstance()->GetPrivateBytes();
}

// FUNCTION: PLAYER 0x0065bf00
// FUNCTION: STUDIO 0x007757c0
int DebugSettings::privateWorkingSetBytes() const
{
	return CProcessPerfCounter::getInstance()->GetPrivateWorkingSetBytes();
}

// FUNCTION: PLAYER 0x0065bf90
// FUNCTION: STUDIO 0x00775850
int DebugSettings::GetVirtualBytes() const
{
	return CProcessPerfCounter::getInstance()->GetVirtualBytes();
}

// FUNCTION: PLAYER 0x0065c020
// FUNCTION: STUDIO 0x007758e0
int DebugSettings::GetPageFileBytes() const
{
	return CProcessPerfCounter::getInstance()->GetPageFileBytes();
}

// FUNCTION: PLAYER 0x0065c0b0
// FUNCTION: STUDIO 0x00775970
int DebugSettings::GetPageFaultsPerSecond() const
{
	return CProcessPerfCounter::getInstance()->GetPageFaultsPerSecond();
}

// FUNCTION: PLAYER 0x00659870
// FUNCTION: STUDIO 0x007742a0
int DebugSettings::instanceCount() const
{
	return Diagnostics::Countable<Instance>::getCount();
}

// FUNCTION: PLAYER 0x00659900
// FUNCTION: STUDIO 0x00774330
int DebugSettings::getPlayerCount() const
{
	return Diagnostics::Countable<Network::Player>::getCount();
}

// FUNCTION: PLAYER 0x006598f0
// FUNCTION: STUDIO 0x00774320
int DebugSettings::getDataModelCount() const
{
	return Diagnostics::Countable<DataModel>::getCount();
}

// FUNCTION: PLAYER 0x00659880
// FUNCTION: STUDIO 0x007742b0
int DebugSettings::jobCount() const
{
	return Diagnostics::Countable<TaskScheduler::Job>::getCount();
}

// FUNCTION: PLAYER 0x00658dd0
// FUNCTION: STUDIO 0x00773840
int DebugSettings::getCdnSuccessCount() const
{
	return Http::cdnSuccessCount;
}

// FUNCTION: PLAYER 0x00658de0
// FUNCTION: STUDIO 0x00773850
int DebugSettings::getCdnFailureCount() const
{
	return Http::cdnFailureCount;
}

// FUNCTION: PLAYER 0x00658df0
// FUNCTION: STUDIO 0x00773860
int DebugSettings::getAlternateCdnSuccessCount() const
{
	return Http::alternateCdnSuccessCount;
}

// FUNCTION: PLAYER 0x00658e00
// FUNCTION: STUDIO 0x00773870
int DebugSettings::getAlternateCdnFailureCount() const
{
	return Http::alternateCdnFailureCount;
}

// FUNCTION: PLAYER 0x0065fb20
// FUNCTION: STUDIO 0x00778aa0
int DebugSettings::getBlockMeshMapCount() const
{
	return Block::BlockMeshPool::getSize();
}

// FUNCTION: PLAYER 0x00658e30
// FUNCTION: STUDIO 0x007738a0
double DebugSettings::getLastCdnFailureTimeSpan() const
{
	return Http::lastCdnFailureTimeSpan;
}

// FUNCTION: PLAYER 0x00658e10
// FUNCTION: STUDIO 0x00773880
int DebugSettings::getRobloxSuccessCount() const
{
	return Http::robloxSuccessCount;
}

// FUNCTION: PLAYER 0x00658e20
// FUNCTION: STUDIO 0x00773890
int DebugSettings::getRobloxFalureCount() const
{
	return Http::robloxFailureCount;
}

// FUNCTION: PLAYER 0x0065aa60
// FUNCTION: STUDIO 0x00775450
double DebugSettings::getRobloxResponce() const
{
	if (!Http::getRobloxResponceLock())
		return 0.0;
	RBX::mutex::scoped_lock lock(*Http::getRobloxResponceLock());
	return Http::robloxResponce.getStats().average;
}

// FUNCTION: PLAYER 0x0065aab0
// FUNCTION: STUDIO 0x007754a0
double DebugSettings::getCdnRespoce() const
{
	if (!Http::getCdnResponceLock())
		return 0.0;
	RBX::mutex::scoped_lock lock(*Http::getCdnResponceLock());
	return Http::cdnResponce.getStats().average;
}

// FUNCTION: PLAYER 0x0065e830
// FUNCTION: STUDIO 0x007778d0
boost::shared_ptr<const RBX::Reflection::Tuple> DebugSettings::resetCdnFailureCounts()
{
	boost::shared_ptr<Reflection::Tuple> result(new Reflection::Tuple(9));
	result->values[0] = (int)RbxInterlockedExchange(&Http::cdnSuccessCount, 0);
	result->values[1] = (int)RbxInterlockedExchange(&Http::cdnFailureCount, 0);
	result->values[2] = (int)RbxInterlockedExchange(&Http::alternateCdnSuccessCount, 0);
	result->values[3] = (int)RbxInterlockedExchange(&Http::alternateCdnFailureCount, 0);
	result->values[4] = (int)RbxInterlockedExchange(&Http::robloxSuccessCount, 0);
	result->values[5] = (int)RbxInterlockedExchange(&Http::robloxFailureCount, 0);
	if (Http::getRobloxResponceLock())
	{
		RBX::mutex::scoped_lock lock(*Http::getRobloxResponceLock());
		result->values[6] = Http::robloxResponce.getStats().average;
		Http::robloxResponce.clear();
	}
	else
		result->values[6] = 0;
	if (Http::getCdnResponceLock())
	{
		RBX::mutex::scoped_lock lock(*Http::getCdnResponceLock());
		result->values[7] = Http::cdnResponce.getStats().average;
		Http::cdnResponce.clear();
	}
	else
		result->values[7] = 0;
	result->values[8] = Http::lastCdnFailureTimeSpan;
	Http::lastCdnFailureTimeSpan = 0;
	return result;
}

RBX::DebugSettings::ErrorReporting DebugSettings::getErrorReporting() const
{
	return (RBX::DebugSettings::ErrorReporting)m_unk0x74;
}

// FUNCTION: PLAYER 0x00658e80
// FUNCTION: STUDIO 0x007738f0
void DebugSettings::setErrorReporting(RBX::DebugSettings::ErrorReporting value)
{
	if (m_unk0x74 != value)
	{
		m_unk0x74 = value;
		raisePropertyChanged(prop_errorReporting);
	}
}

void DebugSettings::noOpt()
{
	STUB(0x7f000032);
}

// FUNCTION: PLAYER 0x00658b10
// FUNCTION: STUDIO 0x00773570
void DebugSettings::setBlockingRemove(bool arg1)
{
	m_unk0x78 = arg1;
}

// FUNCTION: PLAYER 0x00658e40
// FUNCTION: STUDIO 0x007738b0
bool DebugSettings::getIsProfilingEnabled() const
{
	return Profiling::isEnabled();
}

// FUNCTION: PLAYER 0x00658e50
// FUNCTION: STUDIO 0x007738c0
void DebugSettings::setIsProfilingEnabled(bool value)
{
	Profiling::setEnabled(value);
}

// FUNCTION: PLAYER 0x00658e60
// FUNCTION: STUDIO 0x007738d0
double DebugSettings::getProfilingWindow() const
{
	return Profiling::Profiler::profilingWindow;
}

// FUNCTION: PLAYER 0x00658e70
// FUNCTION: STUDIO 0x007738e0
void DebugSettings::setProfilingWindow(double value)
{
	Profiling::Profiler::profilingWindow = value;
}

// FUNCTION: PLAYER 0x00658b20
// FUNCTION: STUDIO 0x00773580
RBX::Time::SampleMethod DebugSettings::getTickCountPreciseOverride() const
{
			return Time::preciseOverride;

}

// FUNCTION: PLAYER 0x00658b30
// FUNCTION: STUDIO 0x00773590
void DebugSettings::setTickCountPreciseOverride(RBX::Time::SampleMethod value)
{
			Time::preciseOverride = value;

}

// FUNCTION: PLAYER 0x00658c30
// FUNCTION: STUDIO 0x00773690
int DebugSettings::getLuaRamLimit() const
{
	return LuaAllocator::heapLimit;
}

// FUNCTION: PLAYER 0x00658c40
// FUNCTION: STUDIO 0x007736a0
void DebugSettings::setLuaRamLimit(int value)
{
	LuaAllocator::heapLimit = value;
}
}

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::BoundProp<bool> prop_ReportSoundWarnings("ReportSoundWarnings", "Errors", &DebugSettings::m_unk0x71);
static Reflection::BoundProp<bool> prop_IsScriptStackTracingEnabled("IsScriptStackTracingEnabled", "Errors", &DebugSettings::stackTracingEnabled);
static Reflection::BoundProp<bool> prop_ReportExtendedMachineConfiguration("ReportExtendedMachineConfiguration", "Errors", &DebugSettings::m_unk0x70);
static Reflection::BoundProp<bool> prop_IsFmodProfilingEnabled("IsFmodProfilingEnabled", "Benchmarking", &DebugSettings::isFmodProfilingEnabled);

}

// --- 2016 members 2013 code calls: functions ours lacked (wave 25; from the March 2016 source, STUB until the bytes agree) ---
#include "Script/LuaMemory.h"
#include "v8world/Block.h"
#include "v8datamodel/BlockMesh.h"
#include "rbx/RbxDbgInfo.h"
#include "util/RegistryUtil.h"





#include "decomp.h"
namespace RBX {
//- bool DummyArbiter::areExclusive(TaskScheduler::Job* job1, TaskScheduler::Job* job2)
//- {
//- STUB(0x7d0000f1);
//- }

void DebugSettings::setPixelShaderModel(float v) 
{
	STUB(0x7d0000f0);
}

void DebugSettings::setVertexShaderModel(float v)
{
	STUB(0x7d0000ef);
}

std::string DebugSettings::deviceName() const
{
	STUB(0x7d0000ee);
	return std::string();
}
}
// --- end of 2016 members ---
