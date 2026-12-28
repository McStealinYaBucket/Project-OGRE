/* VirtualUser.h -- October 2013 STUB. Bases, class name and functionality are from the 2013 RTTI and class
   registration (STUDIO); the behaviour is not decompiled. */

#pragma once

#include "V8Tree/Instance.h"
#include "V8Tree/Service.h"

namespace RBX {

	extern const char* const sVirtualUser;

	class VirtualUser
		: public DescribedCreatable<VirtualUser, Instance, sVirtualUser, Reflection::ClassDescriptor::RUNTIME_LOCAL>
		, public Service
	{
	public:
		VirtualUser();

	public:
		void startRecording();
		std::string stopRecording();
		void captureInputDevice();
		void pressKey(std::string arg1);
		void setKeyDown(std::string arg1);
		void setKeyUp(std::string arg1);
	};

} // namespace RBX
