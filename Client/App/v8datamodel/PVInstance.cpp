/* App/v8datamodel/PVInstance.cpp — October 2013 (ctor shell).
   Evidence: PVInstance ctor 0x4687C8 (FWBase::init<FWPVInstance> +
     Instance(name, fw) + classDescriptor/registrar wiring).
   TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/PVInstance.h"
#include "decomp.h"

namespace RBX {
	const char* const sPVInstance = "PVInstance";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

namespace RBX {

	// OnDemandPVInstance source (C2 0x48E8B8, pool 24).
	// FUNCTION: PLAYER 0x006d32c0
	// FUNCTION: STUDIO 0x00788d50
	OnDemandInstance* PVInstance::initOnDemand()
	{
		return new OnDemandPVInstance();
	}

	// mac: 0x4687C8 shape: fresh FWPVInstance through the Instance(name, fw) path.
	// (Direct Described base init — PVInstance is only an indirect base.)
	typedef Reflection::Described<PVInstance, sPVInstance, Instance, Reflection::ClassDescriptor::PERSISTENT> PVSuper;

	PVInstance::PVInstance()
		: PVSuper((const char*)NULL, FWBase::init<FWPVInstance>((FWPVInstance*)NULL))
	{
	}

	PVInstance::PVInstance(const char* name, FWPVInstance* fw)
		: PVSuper(name, fw != NULL ? fw : FWBase::init<FWPVInstance>((FWPVInstance*)NULL))
	{
	}


	// vtable+0x6c (2013 vftables 0x00b3f6bc, 0x00b4c784). Body not written yet.
	// STUB: PLAYER 0x0076a8e0
	// STUB: STUDIO 0x0086adc0
	void PVInstance::readProperty(const XmlElement* propertyElement, IReferenceBinder& binder)
	{
		if (propertyElement->getTag() == "Feature")
		{
			const RBX::Name* featureType = NULL;
			bool foundNameAttribute = propertyElement->findAttributeValue(*name_name, featureType);
			RBXASSERT(foundNameAttribute);
			if (*featureType == "Part")
			{
				readProperties(propertyElement, binder);
				return;
			}
			if (*featureType == "Item")
			{
				readProperties(propertyElement, binder);
				return;
			}
		}
		Instance::readProperty(propertyElement, binder);
	}

} // namespace RBX

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX {
// STUB: PLAYER 0x0076ac30
// STUB: STUDIO 0x0086b0e0
void PVInstance::setPVGridOffsetLegacy(const CoordinateFrame& _offset)
{
	throw RBX::runtime_error("CoordinateFrame is not a valid member of %s", getDescriptor().name.c_str());
}
}
