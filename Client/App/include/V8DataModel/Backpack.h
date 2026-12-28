/* Backpack.h -- October 2013. The March 2016 class; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2007 ROBLOX Corporation, All Rights Reserved */

#pragma once
#include "V8Tree/Instance.h"

#include "V8DataModel/Hopper.h"
#include "Script/IScriptFilter.h"

namespace RBX {

	extern const char *const sBackpack;
	class Backpack 
		: public DescribedCreatable<Backpack, Hopper, sBackpack>
		, public IScriptFilter
	{
	private:
		// IScriptOwner
		/*override*/ bool scriptShouldRun(BaseScript* script);

	public:
		Backpack();
	};


}	// namespace 