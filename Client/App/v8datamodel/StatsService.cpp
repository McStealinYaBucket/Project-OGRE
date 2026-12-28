/* App/v8datamodel/StatsService.cpp -- October 2013 STUB (sName + empty reflection).
   TODO: full decompile (stat items era). */

#include "stdafx.h"

#include "V8DataModel/StatsService.h"

namespace RBX {
namespace Stats {
	const char* const sStats = "Stats";	// 2013 string (PLAYER doDeclare 0x00480f00 -> 0x00b509d8 -> 0x00b019b4)
}
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {
RBX_REGISTER_CLASS(RBX::Stats::StatsService);
}

namespace RBX { namespace Stats {
// STUB: PLAYER 0x0048d510
StatsService::StatsService() {}
} }

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
#include "rbx/TaskScheduler.Job.h"
namespace RBX { namespace Stats {
static Reflection::BoundFuncDesc<StatsService, void(bool)> func_ReportTaskScheduler(&StatsService::reportTaskScheduler, "ReportTaskScheduler", "includeJobs", false, Security::RobloxScript);
static Reflection::BoundFuncDesc<StatsService, void()> func_ReportJobsStepWindow(&StatsService::reportJobsStepWindow, "ReportJobsStepWindow", Security::RobloxScript);
static Reflection::BoundFuncDesc<StatsService, void(std::string)> func_SetReportUrl(&StatsService::setReportUrl, "SetReportUrl", "url", Security::RobloxScript);
static Reflection::BoundProp<std::string> prop_ReporterType("ReporterType", "Reporting", &StatsService::reporterType, Reflection::PropertyDescriptor::UI, Security::RobloxScript);
static Reflection::BoundProp<double> prop_MinReportInterval("MinReportInterval", "Reporting", &StatsService::minReportInterval, Reflection::PropertyDescriptor::UI, Security::RobloxScript);

// STUB: STUDIO 0x007c8d30
void StatsService::reportTaskScheduler(bool arg1)
{
}

// STUB: STUDIO 0x007c8940
void StatsService::reportJobsStepWindow()
{
}

void StatsService::setReportUrl(std::string arg1)
{
}
}}
