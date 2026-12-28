/* ActionStation.h -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2005 ROBLOX Corporation, All Rights Reserved */

#pragma once
#include "V8Tree/Instance.h"

#include "V8DataModel/JointInstance.h"
#include "decomp.h"
#include "V8DataModel/Workspace.h"
#include "Humanoid/Humanoid.h"
#include "V8World/Primitive.h"
#include "V8World/Assembly.h"
#include "rbx/rbxTime.h"


namespace RBX {


template<class Base>
class ActionStation : public Base
{
	private:			
		typedef Base Super;
	protected:
		Time sleepTime;

		bool sleepTimeUp() const {
			return (Time::now<Time::Fast>() - sleepTime).seconds() > 3.0;
		}

		bool debounceTimeUp() const {
				return (Time::now<Time::Fast>() - sleepTime).seconds() > 3.0;
		}

		// Instance
		// TODO: Ultra mega super hack - setName is setting the internal Primitive::sizeMultiplier
		void setName(const std::string& value) {
	STUB(0x7d000022);
}

	public:
		ActionStation() : sleepTime(Time::now<Time::Fast>() - Time::Interval(4.0))
		{
	STUB(0x7d000023);
}

		virtual ~ActionStation() {}
};


} // namespace