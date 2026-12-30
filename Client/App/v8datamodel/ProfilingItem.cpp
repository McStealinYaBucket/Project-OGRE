/* App/v8datamodel/ProfilingItem.cpp -- October 2013, from the 2013 bytes. */

#include "stdafx.h"

#include "V8DataModel/ProfilingItem.h"
#include "reflection/reflection.h"
#include "rbx/Log.h"

const char* const sProfilingItem = "ProfilingItem";

using namespace RBX;

static Reflection::BoundFuncDesc<ProfilingItem, shared_ptr<const Reflection::Tuple>(double)> func_GetTimes(&ProfilingItem::getTimes, "GetTimes", "window", Security::LocalUser);
static Reflection::BoundFuncDesc<ProfilingItem, shared_ptr<const Reflection::Tuple>(int)> func_GetTimesForFrames(&ProfilingItem::getTimesForFrames, "GetTimesForFrames", "frames", 1, Security::LocalUser);

namespace RBX {
RBX_REGISTER_CLASS(ProfilingItem);
}

static shared_ptr<const Reflection::Tuple> toTuple(const Profiling::Bucket& bucket)
{
	shared_ptr<Reflection::Tuple> tuple(new Reflection::Tuple(3));
	tuple->values[0] = bucket.getSampleTime();
	tuple->values[1] = bucket.getWallTime();
	tuple->values[2] = bucket.getFrames();
	return tuple;
}

// STUB: STUDIO 0x007c8360
shared_ptr<const Reflection::Tuple> ProfilingItem::getTimes(double window)
{
	return toTuple(profiler->getWindow(window));
}

// STUB: STUDIO 0x007c84c0
shared_ptr<const Reflection::Tuple> ProfilingItem::getTimesForFrames(int frames)
{
	return toTuple(profiler->getFrames(frames));
}

// STUB: STUDIO 0x007ca250
void ProfilingItem::update()
{
	Profiling::Bucket bucket = profiler->getWindow(Profiling::Profiler::profilingWindow);
	if (bucket.wallTimeSpan > 0)
	{
		char buffer[256];
		const double share = bucket.sampleTimeElapsed / bucket.wallTimeSpan;
		if (bucket.frames > 0)
			sprintf(buffer, "%s %.3g/s nom%.3g/s %.3g%%", Log::formatTime(bucket.getNominalFramePeriod()).c_str(), bucket.getActualFPS(), bucket.getNominalFPS(), 100.0 * share);
		else
			sprintf(buffer, "%.3g%%", 100.0 * share);
		setValue(share, buffer);
	}
	else
		setValue(0, "");
}
