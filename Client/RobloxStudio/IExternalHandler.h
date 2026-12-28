/* RobloxStudio/IExternalHandler.h -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/**
 * IExternalHandler.h
 * Copyright (c) 2013 ROBLOX Corp. All Rights Reserved.
 */

#pragma once

// 3rd Party Headers
#include "boost/shared_ptr.hpp"

class QString;

namespace RBX {
	class DataModel;
}

class IExternalHandler
{
public:
	virtual QString className() = 0;
	virtual QString handlerId() = 0;
	virtual void setDataModel(boost::shared_ptr<RBX::DataModel> pDataModel) = 0;
	virtual bool handle() = 0;
};
