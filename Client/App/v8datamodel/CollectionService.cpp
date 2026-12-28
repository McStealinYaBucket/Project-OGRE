/* App/v8datamodel/CollectionService.cpp -- October 2013 STUB (sName + empty reflection).
   TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/CollectionService.h"

namespace RBX {
	const char* const sCollectionService = "CollectionService";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

namespace RBX {
// STUB: PLAYER 0x00843560
// STUB: STUDIO 0x00989ad0
CollectionService::CollectionService() {}
}

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
#include "V8Tree/Instance.h"
namespace RBX {
static Reflection::BoundFuncDesc<CollectionService, boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const>(std::string)> func_GetCollection(&CollectionService::getCollection, "GetCollection", "class", Security::None);
static Reflection::EventDesc<CollectionService, void (boost::shared_ptr<RBX::Instance>)> event_ItemAdded(&CollectionService::itemAddedSignal, "ItemAdded", "instance", Security::None);
static Reflection::EventDesc<CollectionService, void (boost::shared_ptr<RBX::Instance>)> event_ItemRemoved(&CollectionService::itemRemovedSignal, "ItemRemoved", "instance", Security::None);

// STUB: STUDIO 0x00988ea0
boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const> CollectionService::getCollection(std::string arg1)
{
	return boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const>();
}
}
