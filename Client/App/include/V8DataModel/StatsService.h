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
#include <boost/unordered_map.hpp>
#include <sstream>
#include "rbx/signal.h"
#include "rbx/rbxtime.h"
#include "rbx/TaskScheduler.Job.h"

namespace RBX {
namespace Stats {

	extern const char* const sStats;

	// The JSON text writer (0x007c8620 and neighbours), also used by HttpService::encodeJSON.
	struct JsonWriter_unk0x007c8620
	{
		std::stringstream* data;
		bool* written;		// a comma is due before the next entry

		void writeTable(const Reflection::ValueTable& table);
		void writeArray(const Reflection::ValueArray& array);
		void writeEntry(const std::pair<std::string, Reflection::Variant>& entry);
		__declspec(noinline) void writeElement(const Reflection::Variant& value);
		void writeKeyValue(const std::pair<std::string, Reflection::Variant>& entry);
		void writeValue(const Reflection::Variant& value);
	};

	class StatsService
		: public DescribedNonCreatable<StatsService, Instance, sStats, Reflection::ClassDescriptor::INTERNAL_LOCAL, Security::LocalUser>
		, public Service
	{
	public:
		StatsService();
		~StatsService();

		// ScriptContext::reportError reports through this. The 2013 Windows body takes two
		// arguments (ret 0x24); the third one here is what the caller still passes.
		void report(std::string name,
			boost::shared_ptr<const Reflection::ValueTable> values,
			int throttlePercentage)
		{
			(void)throttlePercentage;
			report(name, values);
		}

		void report(std::string name, boost::shared_ptr<const Reflection::ValueTable> values);
		static void report_BypassThrottlingAndCustomUrl(std::string category,
			const Reflection::ValueTable& values, const char* shard);
	public:
		// Named from the reflection descriptors that bind them (offsets from the 2013 getters).
		std::string reportUrl;		// +0x64
		boost::unordered_map<std::string, RBX::Time> lastReportTime;	// +0x80
		rbx::signals::connection heartbeatConnection;	// +0x98
		std::string reporterType;	// +0x9c
		double minReportInterval;	// +0xb8

	public:
		void reportTaskScheduler(bool arg1);
		void reportJobsStepWindow();
		void setReportUrl(std::string arg1);
	public:
		static std::string getDefaultReportUrl(const std::string& baseUrlInput, const std::string& shard);
		std::string getReportUrl() const;
		void postReport(boost::shared_ptr<std::stringstream> data);
		static void postReportWithUrl(const std::string& url, boost::shared_ptr<std::stringstream> data);
		bool checkLastReport(const std::string& name);
		bool addHeader(boost::shared_ptr<std::stringstream> data);
	};

} // namespace Stats
} // namespace RBX
