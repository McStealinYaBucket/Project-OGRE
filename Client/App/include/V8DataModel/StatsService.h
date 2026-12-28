/* V8DataModel/StatsService.h -- October 2013 (StatsService shell).
   Evidence: ScriptContext::stats 0x18E89C (batch579) calls
     ServiceProvider::create<RBX::Stats::StatsService>(Instance*) +
     shared_from + SharedPtrBridge<Instance>::push, returning 1 --
     so the class exists in namespace RBX::Stats and is service-
     creatable. NO C2/D2/vtable symbols DB-wide (implicit trivial
     type -- same shape as the other thin services here).
   2013 RTTI: DescribedNonCreatable<Stats::StatsService, Instance, &Stats::sStats, 1, 2>
   (INTERNAL_LOCAL, Security::RobloxPlace); sStats = "Stats".
   Functionality (stat items/children) queues with the Stats era
   (LuaStatsItem + Stats::Item machinery).
   Original file: (2013 path TODO). */

#pragma once

#include "V8Tree/Instance.h"
#include "V8Tree/Service.h"
#include "reflection/Type.h"
#include "rbx/TaskScheduler.Job.h"

namespace RBX {
namespace Stats {

	extern const char* const sStats;

	class StatsService
		: public DescribedNonCreatable<StatsService, Instance, sStats, Reflection::ClassDescriptor::INTERNAL_LOCAL, Security::LocalUser>
		, public Service
	{
	public:
		StatsService();
		~StatsService();

		// ScriptContext::reportError 0x196093 calls the 3-arg overload
		// (mangled __ZN3RBX5Stats12StatsService6reportESsN5boost10shared_ptrIKNS2_9unordered13unordered_mapISsNS_10Reflection7VariantENS2_4hashISsEESt8equal_toISsESaISt4pairIKSsS7_EEEEEEi
		// @0x4A1974, batch718): report(std::string, shared_ptr<const
		// ValueTable>, int).  2-arg overload 0x49F572 exists too.
		// DELTA: the binary body (throttle + checkLastReport +
		// addHeader/addCategoryAndTable + the postReport network send)
		// queues with the Stats-report era -- no-op here, so the call is
		// exercised but nothing is sent (tests must never hit network).
		// STUB: PLAYER 0x00741320
		// STUB: STUDIO 0x007c9230
		void report(std::string name,
			boost::shared_ptr<const Reflection::ValueTable> values,
			int throttlePercentage)
		{
			(void)name; (void)values; (void)throttlePercentage;
		}
	public:
		// Named from the reflection descriptors that bind them (offsets from the 2013 getters).
		char unk_64[0x38];
		std::string reporterType;	// +0x9c
		double minReportInterval;	// +0xb8

	public:
		void reportTaskScheduler(bool arg1);
		void reportJobsStepWindow();
		void setReportUrl(std::string arg1);
	public:
		std::string getDefaultReportUrl(const std::string& baseUrlInput, const std::string& shard);
	};

} // namespace Stats
} // namespace RBX
