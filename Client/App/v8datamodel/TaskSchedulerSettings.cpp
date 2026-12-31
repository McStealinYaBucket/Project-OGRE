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

#include "rbx/TaskScheduler.h"
#include "rbx/TaskScheduler.Job.h"

// The jobs AddDummyJob starts, and the arbiter they share (global classes in 2013's RTTI).
class DummyArbiter : public RBX::TaskScheduler::Arbiter
{
public:
	// FUNCTION: STUDIO 0x007748b0
	virtual std::string arbiterName() { return "DummyArbiter"; }

	// STUB: STUDIO 0x007736f0
	virtual bool areExclusive(RBX::TaskScheduler::Job* job1, RBX::TaskScheduler::Job* job2);

	virtual bool isThrottled() { return false; }
};

static boost::shared_ptr<DummyArbiter> dummyArbiter(new DummyArbiter);

class DummyJob : public RBX::TaskScheduler::Job
{
public:
	bool exclusive;		// 0x210
	double fps;			// 0x218

	// FUNCTION: STUDIO 0x007747a0
	DummyJob(bool exclusive, double fps)
		: Job(RBX::format("DummyJob%s %gfps", exclusive ? "Exclusive" : "", fps).c_str(), dummyArbiter)
		, exclusive(exclusive)
		, fps(fps)
	{
	}

	// FUNCTION: STUDIO 0x00774890
	virtual RBX::Time::Interval sleepTime(const Stats& stats) { return RBX::Time::Interval(0); }

	virtual Error error(const Stats& stats)
	{
		Error result;
		result.error = fps * stats.timespanSinceLastStep.seconds();
		return result;
	}

	virtual double getPriorityFactor() { return 1.0; }

	virtual RBX::TaskScheduler::StepResult step(const Stats& stats) { return RBX::TaskScheduler::Stepped; }
};

bool DummyArbiter::areExclusive(RBX::TaskScheduler::Job* job1, RBX::TaskScheduler::Job* job2)
{
	if (static_cast<DummyJob*>(job1)->exclusive)
		return true;
	return static_cast<DummyJob*>(job2)->exclusive;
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

#include "decomp.h"
// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
#include "V8DataModel/DataModelJob.h"
#include "rbx/TaskScheduler.Job.h"
#include "rbx/TaskScheduler.h"
#include "FastLog.h"

FASTFLAGVARIABLE(DisableThreadCountSetting, false)

// Always set (STUDIO 0x00ec1dc0): these settings read as ever but no longer change anything.
static const volatile bool isTaskSchedulerLocked = true;

namespace RBX {
static Reflection::PropDescriptor<TaskSchedulerSettings, int> prop_ThreadPoolSize("ThreadPoolSize", "Diagnostics", &TaskSchedulerSettings::threadPoolSize, NULL);
static Reflection::PropDescriptor<TaskSchedulerSettings, double> prop_threadAffinity("ThreadAffinity", "Diagnostics", &TaskSchedulerSettings::threadAffinity, NULL);
static Reflection::PropDescriptor<TaskSchedulerSettings, double> prop_numSleepingJobs("NumSleepingJobs", "Diagnostics", &TaskSchedulerSettings::numSleepingJobs, NULL);
static Reflection::PropDescriptor<TaskSchedulerSettings, double> prop_numWaitingJobs("NumWaitingJobs", "Diagnostics", &TaskSchedulerSettings::numWaitingJobs, NULL);
static Reflection::PropDescriptor<TaskSchedulerSettings, double> prop_numRunningJobs("NumRunningJobs", "Diagnostics", &TaskSchedulerSettings::numRunningJobs, NULL);
static Reflection::PropDescriptor<TaskSchedulerSettings, double> prop_messageRate("SchedulerRate", "Diagnostics", &TaskSchedulerSettings::schedulerRate, NULL);
static Reflection::PropDescriptor<TaskSchedulerSettings, double> prop_messageDutyCycle("SchedulerDutyCycle", "Diagnostics", &TaskSchedulerSettings::schedulerDutyCyclePerThread, NULL);
static Reflection::BoundFuncDesc<TaskSchedulerSettings, void(bool, double)> func_AddDummyJob(&TaskSchedulerSettings::addDummyJob, "AddDummyJob", "exclusive", true, "fps", 30.0, Security::LocalUser);
static Reflection::EnumPropDescriptor<TaskSchedulerSettings, RBX::TaskScheduler::ThreadPoolConfig> prop_ThreadPool("ThreadPoolConfig", "Configuration", &TaskSchedulerSettings::getThreadPoolConfig, &TaskSchedulerSettings::setThreadPoolConfig);
static Reflection::BoundFuncDesc<TaskSchedulerSettings, void(double, int)> func_ThreadShare(&TaskSchedulerSettings::setThreadShare, "SetThreadShare", "timeSlice", "numShare", Security::LocalUser);
static Reflection::EnumPropDescriptor<TaskSchedulerSettings, RBX::TaskScheduler::PriorityMethod> prop_PriorityMethod("PriorityMethod", "Configuration", &TaskSchedulerSettings::getPriorityMethod, &TaskSchedulerSettings::setPriorityMethod);
static Reflection::EnumPropDescriptor<TaskSchedulerSettings, RBX::TaskScheduler::Job::SleepAdjustMethod> prop_SleepAdjustMethod("SleepAdjustMethod", "Configuration", &TaskSchedulerSettings::getSleepAdjustMethod, &TaskSchedulerSettings::setSleepAdjustMethod);
static Reflection::EnumPropDescriptor<TaskSchedulerSettings, RBX::DataModelArbiter::ConcurrencyModel> prop_ConcurrencyModel("Concurrency", "Configuration", &TaskSchedulerSettings::getConcurrencyModel, &TaskSchedulerSettings::setConcurrencyModel);
static Reflection::PropDescriptor<TaskSchedulerSettings, bool> prop_IsArbiterThrottled("AreArbitersThrottled", "Configuration", &TaskSchedulerSettings::getIsArbiterThrottled, &TaskSchedulerSettings::setIsArbiterThrottled);
static Reflection::PropDescriptor<TaskSchedulerSettings, double> prop_ThrottledJobSleepTime("ThrottledJobSleepTime", "Configuration", &TaskSchedulerSettings::getThrottledJobSleepTime, &TaskSchedulerSettings::setThrottledJobSleepTime);

// FUNCTION: PLAYER 0x00659890
// FUNCTION: STUDIO 0x007742c0
int TaskSchedulerSettings::threadPoolSize() const
{
	return TaskScheduler::singleton().threadPoolSize();
}

// FUNCTION: PLAYER 0x006598b0
// FUNCTION: STUDIO 0x007742e0
double TaskSchedulerSettings::threadAffinity() const
{
	return TaskScheduler::singleton().threadAffinity();
}

// FUNCTION: PLAYER 0x006598c0
// FUNCTION: STUDIO 0x007742f0
double TaskSchedulerSettings::numSleepingJobs() const
{
	return TaskScheduler::singleton().numSleepingJobs();
}

// FUNCTION: PLAYER 0x006598d0
// FUNCTION: STUDIO 0x00774300
double TaskSchedulerSettings::numWaitingJobs() const
{
	return TaskScheduler::singleton().numWaitingJobs();
}

// FUNCTION: PLAYER 0x006598e0
// FUNCTION: STUDIO 0x00774310
double TaskSchedulerSettings::numRunningJobs() const
{
	return TaskScheduler::singleton().numRunningJobs();
}

// FUNCTION: PLAYER 0x0065a7e0
// FUNCTION: STUDIO 0x00775130
double TaskSchedulerSettings::schedulerRate() const
{
	return TaskScheduler::singleton().schedulerRate();
}

// FUNCTION: PLAYER 0x00658bd0
// FUNCTION: STUDIO 0x00773630
double TaskSchedulerSettings::schedulerDutyCyclePerThread() const
{
	return TaskScheduler::singleton().getSchedulerDutyCyclePerThread();
}

// STUB: PLAYER 0x0065a960
// STUB: STUDIO 0x00775350
void TaskSchedulerSettings::addDummyJob(bool exclusive, double fps)
{
	if (!isTaskSchedulerLocked)
	{
		shared_ptr<DummyJob> job(new DummyJob(exclusive, fps));
		TaskScheduler::singleton().add(job);
	}
}

// STUB: STUDIO 0x00798e50
RBX::TaskScheduler::ThreadPoolConfig TaskSchedulerSettings::getThreadPoolConfig() const
{
	return (RBX::TaskScheduler::ThreadPoolConfig)m_unk0x64;
}

// FUNCTION: PLAYER 0x00658cc0
// FUNCTION: STUDIO 0x00773720
void TaskSchedulerSettings::setThreadPoolConfig(RBX::TaskScheduler::ThreadPoolConfig value)
{
	if (FFlag::DisableThreadCountSetting)
		return;
	TaskScheduler::singleton().setThreadCount(value);
	if (m_unk0x64 != value)
	{
		m_unk0x64 = value;
		raisePropertyChanged(prop_ThreadPool);
	}
}

// STUB: PLAYER 0x0066ee10
// STUB: STUDIO 0x00773760
void TaskSchedulerSettings::setThreadShare(double arg1, int arg2)
{
}

// FUNCTION: PLAYER 0x00658c00
// FUNCTION: STUDIO 0x00773660
RBX::TaskScheduler::PriorityMethod TaskSchedulerSettings::getPriorityMethod() const
{
	return TaskScheduler::priorityMethod;
}

// STUB: PLAYER 0x00658d40
// STUB: STUDIO 0x007737b0
void TaskSchedulerSettings::setPriorityMethod(RBX::TaskScheduler::PriorityMethod value)
{
	if (isTaskSchedulerLocked)
		return;
	if (TaskScheduler::priorityMethod != value)
	{
		TaskScheduler::priorityMethod = value;
		raisePropertyChanged(prop_PriorityMethod);
	}
}

// FUNCTION: PLAYER 0x00658c10
// FUNCTION: STUDIO 0x00773670
RBX::TaskScheduler::Job::SleepAdjustMethod TaskSchedulerSettings::getSleepAdjustMethod() const
{
	return TaskScheduler::Job::sleepAdjustMethod;
}

// STUB: PLAYER 0x00658d70
// STUB: STUDIO 0x007737e0
void TaskSchedulerSettings::setSleepAdjustMethod(RBX::TaskScheduler::Job::SleepAdjustMethod value)
{
	if (isTaskSchedulerLocked)
		return;
	if (TaskScheduler::Job::sleepAdjustMethod != value)
	{
		TaskScheduler::Job::sleepAdjustMethod = value;
		raisePropertyChanged(prop_SleepAdjustMethod);
	}
}

// FUNCTION: PLAYER 0x00658c20
// FUNCTION: STUDIO 0x00773680
RBX::DataModelArbiter::ConcurrencyModel TaskSchedulerSettings::getConcurrencyModel() const
{
	return DataModelArbiter::concurrencyModel;
}

// STUB: PLAYER 0x00658da0
// STUB: STUDIO 0x00773810
void TaskSchedulerSettings::setConcurrencyModel(RBX::DataModelArbiter::ConcurrencyModel value)
{
	if (isTaskSchedulerLocked)
		return;
	if (DataModelArbiter::concurrencyModel != value)
	{
		DataModelArbiter::concurrencyModel = value;
		raisePropertyChanged(prop_ConcurrencyModel);
	}
}

// FUNCTION: PLAYER 0x00658be0
// FUNCTION: STUDIO 0x00773640
bool TaskSchedulerSettings::getIsArbiterThrottled() const
{
	return SimpleThrottlingArbiter::isThrottlingEnabled;
}

// STUB: PLAYER 0x00658d00
// STUB: STUDIO 0x00773770
void TaskSchedulerSettings::setIsArbiterThrottled(bool value)
{
	if (!isTaskSchedulerLocked)
		SimpleThrottlingArbiter::isThrottlingEnabled = value;
}

// FUNCTION: PLAYER 0x00658bf0
// FUNCTION: STUDIO 0x00773650
double TaskSchedulerSettings::getThrottledJobSleepTime() const
{
	return TaskScheduler::Job::throttledSleepTime;
}

// STUB: PLAYER 0x00658d20
// STUB: STUDIO 0x00773790
void TaskSchedulerSettings::setThrottledJobSleepTime(double value)
{
	if (!isTaskSchedulerLocked)
		TaskScheduler::Job::throttledSleepTime = value;
}
}
