/* TweenService.h -- October 2013 STUB. Bases, class name and functionality are from the 2013 RTTI and class
   registration (STUDIO); the behaviour is not decompiled. */

#pragma once

#include "V8Tree/Instance.h"
#include "V8Tree/Service.h"
#include "Util/HeartbeatInstance.h"

namespace RBX {

	extern const char* const sTweenService;

	class TweenService
		: public DescribedNonCreatable<TweenService, Instance, sTweenService>
		, public HeartbeatInstance
		, public Service
	{
	public:
		TweenService();
		/*override*/ void onHeartbeat(const Heartbeat& event) {}
	};

} // namespace RBX
