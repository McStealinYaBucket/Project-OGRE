/* CacheableContentProvider.h -- October 2013 STUB. Bases, class name and functionality are from the 2013 RTTI and class
   registration (STUDIO); the behaviour is not decompiled. */

#pragma once

#include "V8Tree/Instance.h"
#include "V8Tree/Service.h"
#include "Util/HeartbeatInstance.h"

namespace RBX {

	extern const char* const sCacheableContentProvider;

	class CacheableContentProvider
		: public DescribedNonCreatable<CacheableContentProvider, Instance, sCacheableContentProvider, Reflection::ClassDescriptor::RUNTIME_LOCAL>
		, public Service
		, public HeartbeatInstance
	{
	public:
		CacheableContentProvider();
		/*override*/ void onHeartbeat(const Heartbeat& event) {}
	public:
		void ErrorTask(const std::string& id);
		void markContentFailed(const std::string& id);
	};

} // namespace RBX
