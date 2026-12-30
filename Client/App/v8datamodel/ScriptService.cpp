/* App/v8datamodel/ScriptService.cpp -- October 2013. Holds the scripts blocked in WaitForChild. From STUDIO 0x00934190..0x00934a4c. */
#include "stdafx.h"

#include "V8DataModel/ScriptService.h"

#include <boost/bind.hpp>
#include <algorithm>
#include <stdio.h>
#include <string.h>

namespace RBX {

const char* const sScriptService = "ScriptService";

static bool isDone(const boost::shared_ptr<void>& info)
{
	return !info;
}

// STUB: PLAYER 0x00823710
// STUB: STUDIO 0x009347d0
void ScriptService::waitForChild(boost::weak_ptr<Instance> weakParent, std::string childName,
	boost::function<void(boost::shared_ptr<Instance>)> resumeFunction, boost::function<void(std::string)> errorFunction)
{
	boost::shared_ptr<Instance> parent = weakParent.lock();
	boost::shared_ptr<Info> info(new Info());
	info->parent = weakParent;
	info->childName = childName;
	info->resumeFunction = resumeFunction;
	info->errorFunction = errorFunction;
	info->connection = parent->onDemandWrite()->childAddedSignal.connect(boost::bind(&ScriptService::onChildAdded, this, _1));
	waiting.push_back(info);
}

// Resumes everyone waiting for this child, and fails those whose instance has gone.
// STUB: PLAYER 0x008233d0
// STUB: STUDIO 0x00934490
void ScriptService::onChildAdded(boost::shared_ptr<Instance> child)
{
	Instance* childParent = child->getParent();
	for (std::vector<boost::shared_ptr<Info> >::iterator iter = waiting.begin(); iter != waiting.end(); ++iter)
	{
		boost::shared_ptr<Instance> parent = (*iter)->parent.lock();
		if (parent)
		{
			if (childParent == parent.get() && (*iter)->childName == child->getName())
			{
				(*iter)->resumeFunction(child);
				(*iter)->connection.disconnect();
				iter->reset();
			}
		}
		else
		{
			char name[64];
			char message[512];
			strncpy(name, (*iter)->childName.c_str(), sizeof(name) - 1);
			name[sizeof(name) - 1] = 0;
			sprintf(message, "An instance was deleted while a script was waiting for it to acquire a child named %s.", name);
			(*iter)->errorFunction(message);
			iter->reset();
		}
	}
	waiting.erase(std::remove_if(waiting.begin(), waiting.end(), isDone), waiting.end());
}

} // namespace RBX
