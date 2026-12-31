#pragma once

// Network/Replicator.ProcessPacketsJob.h -- October 2013, partial: the ctor, isAwake and sleepTime.
// error (0x00598fc0) and stepDataModelJob (0x0059eab0) are not written.

#include "Replicator.h"
#include "V8DataModel/NetworkSettings.h"
#include "decomp.h"
#include "Util/G3DCore.h"
#include "Util/NormalId.h"
#include "V8DataModel/DataModel.h"
#include "FastLog.h"

FASTFLAG(StopProcessingPacketsIfDataModelIsShuttingDown)
LOGGROUP(MaxNetworkReadTimeInCS)

namespace RBX {
namespace Network {

class Replicator::ProcessPacketsJob : public ReplicatorJob
{
	rbx::atomic<int> isAwake;                          // 0x220 Replicator::disableProcessPackets 0x00581d30
public:
	// 2013: no dm member and no cyclic-executive setup (2016). Assert on line 23.
	// STUB: PLAYER 0x00598e00
	// STUB: STUDIO 0x0063bef0
	ProcessPacketsJob(Replicator& replicator)
		: ReplicatorJob("Net ProcessPackets", replicator, DataIn)
	{
		RBXASSERT(getArbiter());
		isAwake = 1;
	}

	void sleep() { isAwake = false; }

private:
	// FUNCTION: PLAYER 0x00598f20
	// FUNCTION: STUDIO 0x0063c020
	virtual Time::Interval sleepTime(const Stats& stats)
	{
		if (!isAwake)
			return Time::Interval::max();

		if (replicator)
		{
			return replicator->incomingPacketsCount() > 0
				? computeStandardSleepTime(stats, replicator->settings().getReceiveRate())
				: Time::Interval(0.1);
		}
		return Time::Interval(0.1);
	}

	// STUB: PLAYER 0x00598fc0
	// STUB: STUDIO 0x0063c0c0
	// STUB: PLAYER 0x00598fc0
	// STUB: STUDIO 0x0063c0c0
	virtual Error error(const Stats& stats)
	{
		Error result;
		if (!isAwake)
			return Error();

		if (replicator)
		{
			if (FFlag::StopProcessingPacketsIfDataModelIsShuttingDown && DataModel::get(replicator.get())->isContentLoaded)
				return Error();

			if (replicator->settings().isQueueErrorComputed)
				result.error = replicator->settings().getReceiveRate() * replicator->incomingPackets.head_waittime().seconds();
			else
				result.error = replicator->incomingPacketsCount() * replicator->settings().getReceiveRate()
					* stats.timespanSinceLastStep.seconds();
		}
		return result;
	}

	// STUB: PLAYER 0x0059eab0
	// STUB: STUDIO 0x006420d0
	virtual TaskScheduler::StepResult stepDataModelJob(const Stats& stats)
	{
		if (!isAwake)
			return TaskScheduler::Stepped;
		if (!replicator)
			return TaskScheduler::Done;

		DataModel::scoped_write_request request(replicator.get());
		Time endTime = Time::now<(Time::SampleMethod)0>() + Time::Interval(1.0 / replicator->settings().getReceiveRate());
		Time maxReadTime = Time::now<(Time::SampleMethod)0>() + Time::Interval(FLog::MaxNetworkReadTimeInCS * 0.01);

		do
		{
			if (FFlag::StopProcessingPacketsIfDataModelIsShuttingDown && DataModel::get(replicator.get())->isContentLoaded)
				break;
			if (!replicator->processNextIncomingPacket())
				break;
		}
		while (replicator->processAllPacketsPerStep
			? (FLog::MaxNetworkReadTimeInCS <= 0 || Time::now<(Time::SampleMethod)0>() <= maxReadTime)
			: Time::now<(Time::SampleMethod)0>() <= endTime);

		replicator->postProcessPacket();
		return TaskScheduler::Stepped;
	}
	public:	// --- 2016 members 2013 code calls (wave 25; no data, no new virtual slots) ---
		void wake() { 
			if (!isAwake.compare_and_swap(1, 0)) 
			RBX::TaskScheduler::singleton().reschedule(shared_from_this());
			}
	// --- end of 2016 members ---
};

} // namespace Network
} // namespace RBX
