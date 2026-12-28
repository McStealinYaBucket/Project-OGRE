/* Configuration.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
#include "stdafx.h"

#include "V8DataModel/Configuration.h"
#include "V8DataModel/CollectionService.h"
#include "V8DataModel/PartInstance.h"
#include "V8DataModel/ModelInstance.h"
#include "V8DataModel/Value.h"

#include "decomp.h"


// Reflection descriptors, from the 2013 initializers
namespace RBX {
}

namespace RBX {

const char* const sConfiguration = "Configuration";

// FUNCTION: PLAYER 0x007971a0
// FUNCTION: STUDIO 0x008bb870
Configuration::Configuration()
	:DescribedCreatable<Configuration, Instance, sConfiguration>()
{
	setName("Configuration");
}


// FUNCTION: PLAYER 0x00797070
// FUNCTION: STUDIO 0x008bb5b0
bool Configuration::askForbidChild(const Instance* instance) const
{
	return (dynamic_cast<const IValue*>(instance) == NULL);
}

// FUNCTION: PLAYER 0x00797290
// FUNCTION: STUDIO 0x008bb910
bool Configuration::askSetParent(const Instance* instance) const
{
	if (!fastDynamicCast<PartInstance>(instance))
		if (instance->getDescriptor() != ModelInstance::classDescriptor())	// ModelInstance, but not Workspace
			return false;
		
	if (instance->getChildren())
	{
		Instances::const_iterator end = instance->getChildren()->end();
		for (Instances::const_iterator iter = instance->getChildren()->begin(); iter != end; ++iter)
		{
			if (fastDynamicCast<Configuration>(iter->get()))
				//There can be only one Configuration object per part
				return false;
		}
	}
	return true;
}


void Configuration::onServiceProvider(ServiceProvider* oldProvider, ServiceProvider* newProvider)
{
	if(oldProvider){
		oldProvider->create<CollectionService>()->removeInstance(shared_from(this));
	}

	Super::onServiceProvider(oldProvider, newProvider);

	if(newProvider){
		newProvider->create<CollectionService>()->addInstance(shared_from(this));
	}
}
	
}
