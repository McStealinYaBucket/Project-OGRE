/* Replicator.StatsItem.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
#include "Replicator.StatsItem.h"
#include "decomp.h"
#include "V8DataModel/ScriptContext.h"
#include "ClientReplicator.h"
#include "V8DataModel/DataModel.h"


using namespace RBX;
using namespace Network;

struct JobInfo
{
	double dutyCycle;
	double stepsPerSecond;
	double stepTime;
	int count;

	JobInfo() : dutyCycle(0), stepTime(0), stepsPerSecond(0), count(0) {}
};

void DeserializedStatsItem::process(Replicator& replicator) 
{
	ClientReplicator* rep = rbx_static_cast<ClientReplicator*>(&replicator);
	rep->statsReceivedSignal(stats);
}

void writeTaskSchedulerStats(DataModel* dm, RakNet::BitStream& bitStream)
{
	std::vector<boost::shared_ptr<const TaskScheduler::Job> > jobs;
	TaskScheduler::singleton().getJobsInfo(jobs);

	boost::unordered_map<std::string, JobInfo> aggregatedJobInfos;

	// BitStream:
	// end flag (bool)
	// job name (string)
	// duty cycle (float)
	// steps per second (float)
	// step time (float)

	for (std::vector<boost::shared_ptr<const TaskScheduler::Job> >::iterator iter = jobs.begin(); iter != jobs.end(); iter++)
	{
		shared_ptr<const TaskScheduler::Job> job = *iter;
		if (job->getArbiter().get() != dm)
			continue;

		const std::string& name = job->name;

		JobInfo& info = aggregatedJobInfos[name];
		info.dutyCycle += job->averageDutyCycle();
		info.stepsPerSecond += job->averageStepsPerSecond();
		info.stepTime += job->averageStepTime();
		info.count++;
	}

	// calculate replicator job averages and write to bit stream
	for (boost::unordered_map<std::string, JobInfo>::iterator iter = aggregatedJobInfos.begin(); iter != aggregatedJobInfos.end(); iter++)
	{
		bitStream << false; // more items

		bitStream << iter->first;
		bitStream << (float)(iter->second.dutyCycle / iter->second.count);
		bitStream << (float)(iter->second.stepsPerSecond / iter->second.count);
		bitStream << (float)(iter->second.stepTime / iter->second.count);
	}
	bitStream << true; // done with jobs
}

void writeScriptStats(DataModel*dm, RakNet::BitStream& bitStream)
{
	STUB(0x7d000057);
}

bool Replicator::StatsItem::write(RakNet::BitStream& bitStream)
{
	STUB(0x7d000095);
	return bool();
}

//- shared_ptr<DeserializedItem> Replicator::StatsItem::read(Replicator& replicator, RakNet::BitStream& bitStream)
//- {
//- STUB(0x7d000094);
//- }


