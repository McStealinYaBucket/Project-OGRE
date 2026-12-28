/* FlagStandService.h -- October 2013 STUB. Bases, class name and functionality are from the 2013 RTTI and class
   registration (STUDIO); the behaviour is not decompiled. */

#pragma once

#include "V8Tree/Instance.h"
#include "V8Tree/Service.h"
#include "Util/IStepped.h"

namespace RBX {

	extern const char* const sFlagStandService;

	class FlagStandService
		: public DescribedNonCreatable<FlagStandService, Instance, sFlagStandService>
		, public IStepped
		, public Service
	{
	public:
		FlagStandService();
		/*override*/ void onStepped(const Stepped& event) {}
	};

} // namespace RBX
