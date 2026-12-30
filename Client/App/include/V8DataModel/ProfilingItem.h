/* V8DataModel/ProfilingItem.h -- October 2013, from the 2013 bytes (STUDIO 0x007c8360, 0x007c84c0, 0x007ca250).
   A stats line that follows a profiler. */

#pragma once

#include "V8DataModel/StatsItem.h"
#include "Util/Profiling.h"

namespace RBX { namespace Reflection { struct Tuple; } }

// Global namespace in 2013, name and s-name both (RTTI
// .?AV?$DescribedNonCreatable@VProfilingItem@@VItem@Stats@RBX@@$E?sProfilingItem@@3QBDB...).
extern const char* const sProfilingItem;

class ProfilingItem
	: public RBX::DescribedNonCreatable<ProfilingItem, RBX::Stats::Item, sProfilingItem>
{
	const RBX::Profiling::Profiler* profiler;	// 0x88

public:
	ProfilingItem(const RBX::Profiling::Profiler* profiler = NULL)
		: profiler(profiler)
	{
	}

	// sample time, wall time and frames of the last seconds or frames
	shared_ptr<const RBX::Reflection::Tuple> getTimes(double window);
	shared_ptr<const RBX::Reflection::Tuple> getTimesForFrames(int frames);

	/*override*/ void update();
};
