/* App/v8datamodel/TaskSchedulerSettings.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/TaskSchedulerSettings.h"

namespace RBX {
	const char* const sTaskSchedulerSettings = "TaskScheduler";	// 2013 string (pushed by GlobalAdvancedSettingsItem ctor 0x0065ecd0)
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {
RBX_REGISTER_CLASS(RBX::TaskSchedulerSettings);
}

namespace RBX {

// FUNCTION: PLAYER 0x0065fb60
// FUNCTION: STUDIO 0x00778ae0
TaskSchedulerSettings::TaskSchedulerSettings()
	: m_unk0x64(0)
{
	Instance::setName("Task Scheduler");
}

} // namespace RBX

DECOMP_SIZE_ASSERT(RBX::TaskSchedulerSettings, 0x68);

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
#include "V8DataModel/DataModelJob.h"
#include "rbx/TaskScheduler.Job.h"
namespace RBX {
static Reflection::PropDescriptor<TaskSchedulerSettings, int> prop_ThreadPoolSize("ThreadPoolSize", "Diagnostics", &TaskSchedulerSettings::getThreadPoolSize, NULL);
static Reflection::PropDescriptor<TaskSchedulerSettings, double> prop_ThreadAffinity("ThreadAffinity", "Diagnostics", &TaskSchedulerSettings::getThreadAffinity, NULL);
static Reflection::PropDescriptor<TaskSchedulerSettings, double> prop_NumSleepingJobs("NumSleepingJobs", "Diagnostics", &TaskSchedulerSettings::getNumSleepingJobs, NULL);
static Reflection::PropDescriptor<TaskSchedulerSettings, double> prop_NumWaitingJobs("NumWaitingJobs", "Diagnostics", &TaskSchedulerSettings::getNumWaitingJobs, NULL);
static Reflection::PropDescriptor<TaskSchedulerSettings, double> prop_NumRunningJobs("NumRunningJobs", "Diagnostics", &TaskSchedulerSettings::getNumRunningJobs, NULL);
static Reflection::PropDescriptor<TaskSchedulerSettings, double> prop_SchedulerRate("SchedulerRate", "Diagnostics", &TaskSchedulerSettings::getSchedulerRate, NULL);
static Reflection::PropDescriptor<TaskSchedulerSettings, double> prop_SchedulerDutyCycle("SchedulerDutyCycle", "Diagnostics", &TaskSchedulerSettings::getSchedulerDutyCycle, NULL);
static Reflection::BoundFuncDesc<TaskSchedulerSettings, void(bool, double)> func_AddDummyJob(&TaskSchedulerSettings::addDummyJob, "AddDummyJob", "exclusive", true, "fps", 30.0, Security::LocalUser);
static Reflection::EnumPropDescriptor<TaskSchedulerSettings, RBX::TaskScheduler::ThreadPoolConfig> prop_ThreadPoolConfig("ThreadPoolConfig", "Configuration", &TaskSchedulerSettings::getThreadPoolConfig, &TaskSchedulerSettings::setThreadPoolConfig);
static Reflection::BoundFuncDesc<TaskSchedulerSettings, void(double, int)> func_SetThreadShare(&TaskSchedulerSettings::setThreadShare, "SetThreadShare", "timeSlice", "numShare", Security::LocalUser);
static Reflection::EnumPropDescriptor<TaskSchedulerSettings, RBX::TaskScheduler::PriorityMethod> prop_PriorityMethod("PriorityMethod", "Configuration", &TaskSchedulerSettings::getPriorityMethod, &TaskSchedulerSettings::setPriorityMethod);
static Reflection::EnumPropDescriptor<TaskSchedulerSettings, RBX::TaskScheduler::Job::SleepAdjustMethod> prop_SleepAdjustMethod("SleepAdjustMethod", "Configuration", &TaskSchedulerSettings::getSleepAdjustMethod, &TaskSchedulerSettings::setSleepAdjustMethod);
static Reflection::EnumPropDescriptor<TaskSchedulerSettings, RBX::DataModelArbiter::ConcurrencyModel> prop_Concurrency("Concurrency", "Configuration", &TaskSchedulerSettings::getConcurrency, &TaskSchedulerSettings::setConcurrency);
static Reflection::PropDescriptor<TaskSchedulerSettings, bool> prop_AreArbitersThrottled("AreArbitersThrottled", "Configuration", &TaskSchedulerSettings::getAreArbitersThrottled, &TaskSchedulerSettings::setAreArbitersThrottled);
static Reflection::PropDescriptor<TaskSchedulerSettings, double> prop_ThrottledJobSleepTime("ThrottledJobSleepTime", "Configuration", &TaskSchedulerSettings::getThrottledJobSleepTime, &TaskSchedulerSettings::setThrottledJobSleepTime);

// STUB: STUDIO 0x007742c0
int TaskSchedulerSettings::getThreadPoolSize() const
{
	return int();
}

// STUB: STUDIO 0x007742e0
double TaskSchedulerSettings::getThreadAffinity() const
{
	return double();
}

// STUB: STUDIO 0x007742f0
double TaskSchedulerSettings::getNumSleepingJobs() const
{
	return double();
}

// STUB: STUDIO 0x00774300
double TaskSchedulerSettings::getNumWaitingJobs() const
{
	return double();
}

// STUB: STUDIO 0x00774310
double TaskSchedulerSettings::getNumRunningJobs() const
{
	return double();
}

// STUB: STUDIO 0x00775130
double TaskSchedulerSettings::getSchedulerRate() const
{
	return double();
}

// STUB: STUDIO 0x00773630
double TaskSchedulerSettings::getSchedulerDutyCycle() const
{
	return double();
}

// STUB: STUDIO 0x00775350
void TaskSchedulerSettings::addDummyJob(bool arg1, double arg2)
{
}

// STUB: STUDIO 0x00798e50
RBX::TaskScheduler::ThreadPoolConfig TaskSchedulerSettings::getThreadPoolConfig() const
{
	return RBX::TaskScheduler::ThreadPoolConfig();
}

// STUB: STUDIO 0x00773720
void TaskSchedulerSettings::setThreadPoolConfig(RBX::TaskScheduler::ThreadPoolConfig value)
{
}

// STUB: STUDIO 0x00773760
void TaskSchedulerSettings::setThreadShare(double arg1, int arg2)
{
}

// STUB: STUDIO 0x00773660
RBX::TaskScheduler::PriorityMethod TaskSchedulerSettings::getPriorityMethod() const
{
	return RBX::TaskScheduler::PriorityMethod();
}

// STUB: STUDIO 0x007737b0
void TaskSchedulerSettings::setPriorityMethod(RBX::TaskScheduler::PriorityMethod value)
{
}

// STUB: STUDIO 0x00773670
RBX::TaskScheduler::Job::SleepAdjustMethod TaskSchedulerSettings::getSleepAdjustMethod() const
{
	return RBX::TaskScheduler::Job::SleepAdjustMethod();
}

// STUB: STUDIO 0x007737e0
void TaskSchedulerSettings::setSleepAdjustMethod(RBX::TaskScheduler::Job::SleepAdjustMethod value)
{
}

// STUB: STUDIO 0x00773680
RBX::DataModelArbiter::ConcurrencyModel TaskSchedulerSettings::getConcurrency() const
{
	return RBX::DataModelArbiter::ConcurrencyModel();
}

// STUB: STUDIO 0x00773810
void TaskSchedulerSettings::setConcurrency(RBX::DataModelArbiter::ConcurrencyModel value)
{
}

// STUB: STUDIO 0x00773640
bool TaskSchedulerSettings::getAreArbitersThrottled() const
{
	return bool();
}

// STUB: STUDIO 0x00773770
void TaskSchedulerSettings::setAreArbitersThrottled(bool value)
{
}

// STUB: STUDIO 0x00773650
double TaskSchedulerSettings::getThrottledJobSleepTime() const
{
	return double();
}

// STUB: STUDIO 0x00773790
void TaskSchedulerSettings::setThrottledJobSleepTime(double value)
{
}
}
