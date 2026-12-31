/* App/v8datamodel/StatsService.cpp -- October 2013 STUB (sName + empty reflection).
   TODO: full decompile (stat items era). */

#include "stdafx.h"

#include "V8DataModel/StatsService.h"
#include "V8DataModel/ContentProvider.h"
#include "V8DataModel/DataModel.h"
#include "Util/Http.h"
#include "Util/StandardOut.h"
#include "FastLog.h"

FASTFLAG(TurnOffUnthrottledLogs)

const std::string& GetBaseURL();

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
StatsService::StatsService()
	: DescribedNonCreatable<StatsService, Instance, sStats, Reflection::ClassDescriptor::INTERNAL_LOCAL, Security::LocalUser>("Stats")
	, minReportInterval(10)
{
}

StatsService::~StatsService()
{
}
} }

#include "decomp.h"
// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
#include "rbx/TaskScheduler.Job.h"
namespace RBX { namespace Stats {
static Reflection::BoundFuncDesc<StatsService, void(bool)> func_ReportTaskScheduler(&StatsService::reportTaskScheduler, "ReportTaskScheduler", "includeJobs", false, Security::RobloxScript);
static Reflection::BoundFuncDesc<StatsService, void()> func_ReportJobsStepWindow(&StatsService::reportJobsStepWindow, "ReportJobsStepWindow", Security::RobloxScript);
static Reflection::BoundFuncDesc<StatsService, void(std::string)> func_SetReportUrl(&StatsService::setReportUrl, "SetReportUrl", "url", Security::RobloxScript);
static Reflection::BoundProp<std::string> prop_ReporterType("ReporterType", "Reporting", &StatsService::reporterType, Reflection::PropertyDescriptor::UI, Security::RobloxScript);
static Reflection::BoundProp<double> prop_MinReportInterval("MinReportInterval", "Reporting", &StatsService::minReportInterval, Reflection::PropertyDescriptor::UI, Security::RobloxScript);

// STUB: PLAYER 0x00740e20
// STUB: STUDIO 0x007c8d30
void StatsService::reportTaskScheduler(bool arg1)
{
	STUB(0x7c8d30);
}

// STUB: PLAYER 0x00740a00
// STUB: STUDIO 0x007c8940
void StatsService::reportJobsStepWindow()
{
	STUB(0x7c8940);
}

void StatsService::setReportUrl(std::string arg1)
{
	STUB(0x7f000001);
}
}}

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX { namespace Stats {
// STUB: PLAYER 0x0073b190
// STUB: STUDIO 0x007c3830
std::string StatsService::getDefaultReportUrl(const std::string& baseUrlInput, const std::string& shard)
{

			std::string baseUrl = baseUrlInput;

			RBXASSERT(baseUrl.substr(0, 7) == "http://");
			if (baseUrl.find("www.roblox.com") != std::string::npos)
				baseUrl = "http://logging.service.roblox.com/";
			else
				baseUrl.insert(7, "logging.service.");
			return baseUrl + "Gatherer/LogEntry?Shard=" + shard;

}




}}

namespace RBX { namespace Stats {

__declspec(noinline) static void writeCategory_unk0x007c8670(const std::string& category, const Reflection::ValueTable* values,
	boost::shared_ptr<std::stringstream> data)
{
	STUB(0x7c8670);
}

// STUB: PLAYER 0x0073bd60
// FUNCTION: STUDIO 0x007c4340
static void reportResult(std::string* response, std::exception* exception)
{
	if (exception)
		StandardOut::singleton()->printf(MESSAGE_WARNING, "StatsService Report failed: %s", exception->what());
}

// STUB: PLAYER 0x0073be50
// STUB: STUDIO 0x007c4430
bool StatsService::addHeader(boost::shared_ptr<std::stringstream> data)
{
	*data << "{";
	bool written = false;

	if (DataModel* dataModel = DataModel::get(this))
	{
		if (int placeID = dataModel->getPlaceID())
		{
			*data << " \"placeId\":" << placeID;
			written = true;
		}
	}

	if (reporterType.size() > 0)
	{
		if (written)
			*data << ',';
		*data << " \"reporter\":\"" << reporterType << "\"";
		written = true;
	}
	return written;
}

// STUB: PLAYER 0x0073dc30
// FUNCTION: STUDIO 0x007c5d10
bool StatsService::checkLastReport(const std::string& name)
{
	Time now = Time::now<Time::Fast>();

	boost::unordered_map<std::string, Time>::iterator iter = lastReportTime.find(name);
	if (iter == lastReportTime.end())
	{
		lastReportTime[name] = now;
		return true;
	}

	if (now >= iter->second + Time::Interval(minReportInterval))
	{
		iter->second = now;
		return true;
	}

	StandardOut::singleton()->printf(MESSAGE_WARNING, "The report '%s' was throttled. Adhere to MinReportInterval", name.c_str());
	return false;
}

// STUB: PLAYER 0x0073e2b0
// FUNCTION: STUDIO 0x007c6280
void StatsService::postReportWithUrl(const std::string& url, boost::shared_ptr<std::stringstream> data)
{
	Http http(url);
	http.additionalHeaders["Content-type"] = "application/json";
	http.post(data, false, &reportResult);
}

// STUB: PLAYER 0x00740840
// FUNCTION: STUDIO 0x007c8780
std::string StatsService::getReportUrl() const
{
	if (reportUrl.size() > 0)
		return reportUrl;

	if (ContentProvider* contentProvider = ServiceProvider::find<ContentProvider>(this))
		return getDefaultReportUrl(contentProvider->getBaseUrl(), "Client");

	throw std::runtime_error("No logging url provided");
}

// STUB: PLAYER 0x00740930
// FUNCTION: STUDIO 0x007c8870
void StatsService::postReport(boost::shared_ptr<std::stringstream> data)
{
	postReportWithUrl(getReportUrl(), data);
}

// STUB: PLAYER 0x00741320
// STUB: STUDIO 0x007c9230
void StatsService::report(std::string name, boost::shared_ptr<const Reflection::ValueTable> values)
{
	if (!checkLastReport(name))
		return;

	boost::shared_ptr<std::stringstream> data(new std::stringstream);
	if (addHeader(data))
		*data << ',';
	writeCategory_unk0x007c8670(name, values.get(), data);
	*data << " }";
	postReport(data);
}

// STUB: PLAYER 0x00741570
// STUB: STUDIO 0x007c9480
void StatsService::report_BypassThrottlingAndCustomUrl(std::string category,
	const Reflection::ValueTable& values, const char* shard)
{
	if (!FFlag::TurnOffUnthrottledLogs)
	{
		boost::shared_ptr<std::stringstream> data(new std::stringstream);
		*data << "{ ";
		writeCategory_unk0x007c8670(category, &values, data);
		*data << " }";
		postReportWithUrl(getDefaultReportUrl(GetBaseURL(), shard), data);
	}
}

}}
