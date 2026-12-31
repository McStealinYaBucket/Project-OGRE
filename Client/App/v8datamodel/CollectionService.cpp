/* CollectionService.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
#include "stdafx.h"
#include "V8DataModel/CollectionService.h"
#include "V8DataModel/Configuration.h"
#include "decomp.h"
#include "V8Tree/Instance.h"
#include "decomp.h"
// Reflection descriptors, from the 2013 initializers
namespace RBX {
static Reflection::BoundFuncDesc<CollectionService, boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const>(std::string)> func_GetCollection(&CollectionService::getCollection, "GetCollection", "class", Security::None);
static Reflection::EventDesc<CollectionService, void (boost::shared_ptr<RBX::Instance>)> event_collectionItemAdded(&CollectionService::itemAddedSignal, "ItemAdded", "instance", Security::None);
static Reflection::EventDesc<CollectionService, void (boost::shared_ptr<RBX::Instance>)> event_collectionItemRemoved(&CollectionService::itemRemovedSignal, "ItemRemoved", "instance", Security::None);
}
namespace RBX
{
const char* const sCollectionService = "CollectionService";
// FUNCTION: PLAYER 0x00843560
// FUNCTION: STUDIO 0x00989ad0
CollectionService::CollectionService()
	:DescribedNonCreatable<CollectionService, Instance, sCollectionService>(sCollectionService)
{
}
shared_ptr<const Instances> CollectionService::getCollection(const Name& className)
{
	return getCollection(className.toString());
}
shared_ptr<const Instances> CollectionService::getCollection(std::string className)
{
	const CollectionMap::iterator iter = collections.find(className);
	if(iter != collections.end()){
		return iter->second->read();
	}
	return shared_ptr<const Instances>();
}
// FUNCTION: PLAYER 0x00843140
// FUNCTION: STUDIO 0x009896b0
void CollectionService::removeInstance(shared_ptr<Instance> instance)
{
	const std::string& className = instance->getDescriptor().name.toString();
	CollectionMap::iterator collectionIter = collections.find(className);
	RBXASSERT(collectionIter != collections.end());
	Instances::iterator iter;
	shared_ptr<Instances> c(collectionIter->second->write());

	iter = std::find( c->begin(), c->end(), instance);
	if(iter != c->end()){
		// Fast-remove. This can make a huge speed improvement over regular remove
		*iter = c->back();
		c->pop_back();

		itemRemovedSignal(instance);
	}
	else{
		RBXASSERT(0);
	}
}
void CollectionService::addInstance(shared_ptr<Instance> instance)
{
	const std::string& className = instance->getDescriptor().name.toString();

	CollectionMap::iterator collectionIter = collections.find(className);
	if(collectionIter == collections.end()){
		collections[className].reset(new copy_on_write_ptr<Instances>());
	}

	shared_ptr<Instances> c(collections[className]->write());
	c->push_back(instance);

	itemAddedSignal(instance);
}



}

// Ours only (not in the 2016 file)
namespace RBX {
// FUNCTION: PLAYER 0x00842e20
// FUNCTION: STUDIO 0x00988ea0
//- boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const> CollectionService::getCollection(std::string arg1)
//- {
//- STUB(0x988ea0);
//- return boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const>();
//- }
}
