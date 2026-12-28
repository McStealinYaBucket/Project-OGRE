/* Util/IStepped.h -- October 2013. Same shape as HeartbeatInstance (0xc: vptr, scoped_connection); RTTI places it
   at +0x60 in Controller, Animator and FlagStandService. The 2013 path is not recorded. */

#pragma once

#include "rbx/signal.h"

namespace RBX {
	class Stepped;
	class ServiceProvider;

	class IStepped
	{
	private:
		rbx::signals::scoped_connection steppedConnection;	// +4
		int unk8;											// +8 (Service follows at +0x6c in FlagStandService)

	protected:
		void onServiceProviderIStepped(ServiceProvider* oldProvider, ServiceProvider* newProvider);

		/*implement*/ virtual void onStepped(const Stepped& event) = 0;

	public:
		IStepped()				{}
		virtual ~IStepped()		{}
	};
}	// namespace RBX
