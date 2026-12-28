/* CollectionService.h -- October 2013. The March 2016 class; 2013 bytes decide what stays (wave 25). */
#pragma once
#include "V8Tree/Instance.h"

#include "V8Tree/Service.h"
#include <queue>

namespace RBX {

extern const char* const sCollectionService;
class CollectionService
	: public DescribedNonCreatable<CollectionService, Instance, sCollectionService>
	, public Service
{
public:
	CollectionService();

	rbx::signal<void(shared_ptr<Instance>)> itemAddedSignal;
	rbx::signal<void(shared_ptr<Instance>)> itemRemovedSignal;

	shared_ptr<const Instances> getCollection(std::string type);
	shared_ptr<const Instances> getCollection(const Name& className);
	template<class T>
	shared_ptr<const Instances> getCollection()
	{
		return getCollection(T::classDescriptor());
	}

	void removeInstance(shared_ptr<Instance> instance);
	void addInstance(shared_ptr<Instance> instance);

private:
	// TODO: Lookup by const RBX::Name*
	typedef std::map<std::string, shared_ptr<copy_on_write_ptr<Instances> > > CollectionMap;
	CollectionMap collections;

};

}