/* Copyright 2003-2005 ROBLOX Corporation, All Rights Reserved */
#include "stdafx.h"

#include "V8Tree/Instance.h"
#include "decomp.h"
#include "RbxAssert.h"
#include "V8Xml/Serializer.h"
#include "V8Tree/Service.h"
#include "util/standardout.h"
#include "security/ApiSecurity.h"
#include "V8DataModel/HackDefines.h"
#include "Util/FastFlags.h"
/* 2013: no VMProtectSDK.h include, no DYNAMIC_FASTFLAG system (0 hits in the Oct 2013
   function list); 2016-era includes (ScriptService/DataModel) removed pending the
   2013 decompile of their use sites. */

LOGVARIABLE(InstanceTreeManipulation, 0)

namespace RBX {

///////////////////////////////////

const char* const sInstance = "Instance";

REFLECTION_BEGIN();
Reflection::PropDescriptor<Instance, bool> Instance::propArchivable("Archivable", category_Behavior, &Instance::getIsArchivable,  &Instance::setIsArchivable, Reflection::PropertyDescriptor::SCRIPTING);
Reflection::PropDescriptor<Instance, bool> propArchivableDeprecated("archivable", category_Behavior, &Instance::getIsArchivable,  &Instance::setIsArchivable, Reflection::PropertyDescriptor::LEGACY_SCRIPTING);
static Reflection::BoundFuncDesc<Instance, bool(std::string)> func_isA(&Instance::isA, "IsA",  "className", Security::None);
static Reflection::BoundFuncDesc<Instance, bool(std::string)> func_isA_deprecated(&Instance::isA, "isA",  "className", Security::None);
static Reflection::BoundFuncDesc<Instance, shared_ptr<Instance>(std::string, bool)> findFirstChild(&Instance::findFirstChildByName2, "FindFirstChild", "name", "recursive", false, Security::None);
static Reflection::BoundFuncDesc<Instance, shared_ptr<Instance>(std::string, bool)> findFirstChildDeprecated(&Instance::findFirstChildByName2, "findFirstChild", "name", "recursive", false, Security::None);
static Reflection::BoundFuncDesc<Instance, shared_ptr<Instance>()> func_clone(&Instance::luaClone, "Clone", Security::None);
static Reflection::BoundFuncDesc<Instance, shared_ptr<Instance>()> func_cloneDeprecated(&Instance::luaClone, "clone", Security::None);
static Reflection::BoundFuncDesc<Instance, void()> func_Remove(&Instance::remove, "Remove", Security::None);
static Reflection::BoundFuncDesc<Instance, void()> func_RemoveDeprecated(&Instance::remove, "remove", Security::None);
static Reflection::BoundFuncDesc<Instance, void()> func_RemoveAllChildren(&Instance::destroyAllChildrenLua, "ClearAllChildren", Security::None);
static Reflection::BoundFuncDesc<Instance, void()> func_Destroy(&Instance::destroy, "Destroy", Security::None);
static Reflection::BoundFuncDesc<Instance, void()> dep_Destroy(&Instance::destroy, "destroy", Security::None, Reflection::PropertyDescriptor::Attributes::deprecated(func_Destroy));
static Reflection::BoundFuncDesc<Instance, shared_ptr<const Instances>()> func_childrenOld(&Instance::getChildren2, "children", Security::None);
static Reflection::BoundFuncDesc<Instance, shared_ptr<const Instances>()> func_childrenOld2(&Instance::getChildren2, "getChildren", Security::None);
static Reflection::BoundFuncDesc<Instance, shared_ptr<const Instances>()> func_children(&Instance::getChildren2, "GetChildren", Security::None);
static Reflection::BoundFuncDesc<Instance, std::string()> func_GetFullName(&Instance::getFullNameForReflection, "GetFullName", Security::None);
static Reflection::BoundFuncDesc<Instance, bool(shared_ptr<Instance>)> func_isDescendantOf(&Instance::isDescendantOf2, "IsDescendantOf", "ancestor", Security::None);
static Reflection::BoundFuncDesc<Instance, bool(shared_ptr<Instance>)> dep_isDescendantOf(&Instance::isDescendantOf2, "isDescendantOf", "ancestor", Security::None, Reflection::PropertyDescriptor::Attributes::deprecated(func_isDescendantOf));
static Reflection::BoundFuncDesc<Instance, bool(shared_ptr<Instance>)> func_isAncestorOf(&Instance::isAncestorOf2, "IsAncestorOf", "descendant", Security::None);
static Reflection::BoundFuncDesc<Instance, std::string(int)> func_GetReadableId(&Instance::getReadableDebugId, "GetDebugId", "scopeLength", 4, Security::LocalUser);
static Reflection::PropDescriptor<Instance, std::string> prop_className("ClassName", category_Data, &Instance::getClassNameStr, NULL, Reflection::PropertyDescriptor::UI);
static Reflection::PropDescriptor<Instance, std::string> prop_classNameDeprecated("className", category_Data, &Instance::getClassNameStr, NULL, Reflection::PropertyDescriptor::Attributes::deprecated(prop_className));
static Reflection::PropDescriptor<Instance, int> prop_dataCost("DataCost", category_Data, &Instance::getPersistentDataCost, NULL, Reflection::PropertyDescriptor::UI, Security::RobloxPlace);

static Reflection::BoundYieldFuncDesc<Instance, shared_ptr<Instance>(std::string)> func_WaitForChild(&Instance::waitForChild, "WaitForChild", "childName", Security::None);

const Reflection::PropDescriptor<Instance, std::string> Instance::desc_Name("Name", category_Data, &Instance::getName, &Instance::setName);
const Reflection::RefPropDescriptor<Instance, Instance> Instance::propParent("Parent", category_Data, &Instance::getParentDangerous, &Instance::setParent, Reflection::PropertyDescriptor::UI);
const Reflection::PropDescriptor<Instance, bool> Instance::propRobloxLocked("RobloxLocked", category_Data, &Instance::getRobloxLocked, &Instance::setRobloxLocked, Reflection::PropertyDescriptor::SCRIPTING, Security::LocalUser);

Reflection::EventDesc<
	Instance, 
	void(shared_ptr<Instance>), 
	rbx::signal<void(shared_ptr<Instance>)>, 
	rbx::signal<void(shared_ptr<Instance>)>* (Instance::*)(bool)>
	event_childAdded(&Instance::getOrCreateChildAddedSignal, "ChildAdded", "child");
Reflection::EventDesc<
	Instance, 
	void(shared_ptr<Instance>), 
	rbx::signal<void(shared_ptr<Instance>)>, 
	rbx::signal<void(shared_ptr<Instance>)>* (Instance::*)(bool)>
	dep_childAdded(&Instance::getOrCreateChildAddedSignal, "childAdded", "child", Reflection::Descriptor::Attributes::deprecated(event_childAdded));
Reflection::EventDesc<
Instance, 
void(shared_ptr<Instance>), 
rbx::signal<void(shared_ptr<Instance>)>, 
rbx::signal<void(shared_ptr<Instance>)>* (Instance::*)(bool)>
event_childRemoved(&Instance::getOrCreateChildRemovedSignal, "ChildRemoved", "child");
Reflection::EventDesc<
Instance, 
void(shared_ptr<Instance>), 
rbx::signal<void(shared_ptr<Instance>)>, 
rbx::signal<void(shared_ptr<Instance>)>* (Instance::*)(bool)>
event_descendantAdded(&Instance::getOrCreateDescendantAddedSignal, "DescendantAdded", "descendant");
Reflection::EventDesc<
Instance, 
void(shared_ptr<Instance>), 
rbx::signal<void(shared_ptr<Instance>)>, 
rbx::signal<void(shared_ptr<Instance>)>* (Instance::*)(bool)>
event_descendantRemoving(&Instance::getOrCreateDescendantRemovingSignal, "DescendantRemoving", "descendant");
Reflection::EventDesc<Instance, void(shared_ptr<Instance>, shared_ptr<Instance>)> event_ancestryChanged(&Instance::ancestryChangedSignal, "AncestryChanged", "child", "parent");
Reflection::EventDesc<Instance, void(const Reflection::PropertyDescriptor*)> event_propertyChanged(&Instance::propertyChangedSignal, "Changed", "property");
REFLECTION_END();
shared_ptr<Instance> Instance::createChild(const RBX::Name& className, RBX::CreatorRole creatorRole)
{
	return Creatable<Instance>::createByName(className, creatorRole);
}
void Instance::readChild(const XmlElement* childElement, IReferenceBinder& binder, CreatorRole creatorRole)
// mac: 0x541FAA: class attr -> createChild (vtable+44) -> read -> setParentInternal(false);
// else announceID(referent, NULL). Matches.
{
	const RBX::Name* className = NULL;
	if (!childElement->findAttributeValue(*tag_class, className))
		return;
	shared_ptr<Instance> childInstance = createChild(*className, creatorRole);
	if (childInstance!=NULL) {
		// First read the data before setting parent. This is more efficient and makes programming easier,
		// because an Instance's data is set *before* being added
		childInstance->read(childElement, binder, creatorRole);
		if (childInstance!=NULL)
			childInstance->setParent(this);
	} else {
#ifdef _DEBUG
		std::string message;
		message = "Instance::readChild: Ignoring unrecognized class \"";
		std::string text;
		if (className)
			message += className->c_str();
		message += "\"";
		RBX::StandardOut::singleton()->print(RBX::MESSAGE_WARNING, message.c_str());
#endif
		// Read the referent attribute, if it exists
		// We do this here because instance is NULL and therefore can't read it!
		const XmlAttribute* referentAttribute = childElement->findAttribute(*name_referent);
		if (referentAttribute!=NULL)
			binder.announceID(referentAttribute, NULL);
	}
}
void Instance::readChildren(const XmlElement* element, IReferenceBinder& binder, RBX::CreatorRole creatorRole)
// mac: 0x542168: findFirstChildByTag(Item) + findNextChildWithSameTag loop. Matches.
{
	if (!element)
		return;
	const XmlElement* childElement = element->findFirstChildByTag(*tag_Item);
	while (childElement)
	{
		readChild(childElement, binder, creatorRole);
		childElement = element->findNextChildWithSameTag(childElement);
	}
}
// FUNCTION: PLAYER 0x00619f10
// FUNCTION: STUDIO 0x006eeba0
void Instance::readProperty(const XmlElement* propertyElement, IReferenceBinder& binder)
// mac: 0x5421D0: name attr -> descriptor lookup -> read. Matches.
{
	std::string name;
	if (propertyElement->findAttributeValue(*name_name, name))
	{
		if (Reflection::PropertyDescriptor* desc = this->findPropertyDescriptor(name.c_str()))
			if (!desc->isReadOnly())
				Reflection::Property(*desc, this).read(propertyElement, binder);
	}
}
void Instance::readProperties(const XmlElement* container, IReferenceBinder& binder)
// mac: 0x542398: firstChild/nextChild loop over readProperty. Matches.
{
	const XmlElement* propertyElement = container->firstChild();
	while (propertyElement) {
		this->readProperty(propertyElement, binder);
		propertyElement = container->nextChild(propertyElement);
	}
}
void Instance::read(const XmlElement* element, IReferenceBinder& binder, RBX::CreatorRole creatorRole)
// mac: 0x5420C6: referent announceID; Item tag -> Properties + readChildren; else readProperty.
// Matches.
{
	// Read the referent attribute, if it exists
	const XmlAttribute* referentAttribute = element->findAttribute(*name_referent);
	if (referentAttribute!=NULL)
	{
		binder.announceID(referentAttribute, this);
	}
	if (element->getTag()==*tag_Item)
	{
		// Read the Properties and Attributes
		const XmlElement* propertiesElement = element->findFirstChildByTag(*tag_Properties);
		if (propertiesElement!=NULL)
			readProperties(propertiesElement, binder);
		// Read the child Instances
		readChildren(element, binder, creatorRole);
	}
	else
	{
		// Assume that we are reading a Property of this Instance
		this->readProperty(element, binder);
	}
}
static bool itIsInScope(Instance*)
{
	return true;
}
void Instance::writeChildren(XmlElement* container, RBX::CreatorRole creatorRole, const SaveFilter saveFilter)
{
	writeChildren(container, itIsInScope, creatorRole, saveFilter);
}
void Instance::writeChildren(XmlElement* container, const boost::function<bool(Instance*)>& isInScope, RBX::CreatorRole creatorRole, const SaveFilter saveFilter)
{
	if (children)
	{
		const Instances& c(*children);
		for (Instances::const_iterator iter = c.begin(); iter!=c.end(); ++iter)
		{
			// mac: 0x542444: Serializer::canWriteChild gate (XML and binary share it).
			if (!Serializer::canWriteChild(*iter, saveFilter))
				continue;
			if (XmlElement* child = (*iter)->writeXml(isInScope, creatorRole))
				container->addChild(child);
		}
	}
}
void Instance::writeProperties(XmlElement* container) const
{
	// Write each Property, provided it wants to be streamed
	RBX::Reflection::ConstPropertyIterator iter = properties_begin();
	while (iter!=properties_end())
	{
		const Reflection::PropertyDescriptor& descriptor = (*iter).getDescriptor();
		XmlElement* element = descriptor.write(this);
		if (element!=NULL)
			container->addChild(element);
		++iter;
	}
}
// STUB: PLAYER 0x00622270
// STUB: STUDIO 0x006f6a30
XmlElement* Instance::writeXml(const boost::function<bool(Instance*)>& isInScope, RBX::CreatorRole creatorRole)
{
	// mac: 0x542612: FW+23 inclusion gate (and null-classname gate).
	// TODO(unify): archivable bool vs FW+23 — both default true; setIsArchivable
	// must sync FW+23 when the name migration lands (see FeatherweightDict.h).
	if (!fwBase || !fw()->b23)
		return NULL;
	if (!getIsArchivable() || (getClassName()==RBX::Name::getNullName()))
		return NULL;
	switch(creatorRole)
	{
	// mac: 0x542612-verified: ReplicationCreator=0 hits ReleaseAssert
	// (Instance.cpp:239); SerializationCreator=1 tests desc+476 bit 0x4
	// (bCanXmlWrite); ScriptingCreator=2 tests desc+476 bit 0x8
	// (bIsScriptable); EngineCreator falls through. Enum order above matches
	// Util/Object.h (Replication/Serialization/Scripting/Engine = 0/1/2/3).
	case ReplicationCreator:	
		RBXASSERT(0); 
		break;
	case SerializationCreator:
		if(!getDescriptor().isSerializable()) 
			return NULL;
		break;
	case ScriptingCreator:
		if(!getDescriptor().isScriptCreatable()) 
			return NULL;
		break;
	case EngineCreator:
		break;
	}

	XmlElement* element = new XmlElement(*tag_Item);

	element->addAttribute(*tag_class, &getClassName());

	// Write the referent GUID if it exists
	element->addAttribute(*name_referent, InstanceHandle(this));

	// Write properties and attributes
	writeProperties(element->addChild(*tag_Properties));
	
	// Write child items. 0x542612 passes SAVE_ALL here: the caller's filter
	// applies at this level only; subtrees always serialize fully (FW-gated).
	writeChildren(element, isInScope, creatorRole, SAVE_ALL);
	
	return element;
}

static void computeChildCost(shared_ptr<Instance> instance, int* result)
{
	(*result) += instance->getPersistentDataCost();
}
int Instance::getPersistentDataCost() const
{
	int total = 4;
	visitChildren(boost::bind(&computeChildCost, _1, &total));
	return total;
}

void Instance::onChildChanged(Instance* instance, const PropertyChanged& event)
{
	if (getParent()!=NULL)
		getParent()->onChildChanged(instance, event);
}

int Instance::findChildIndex(const Instance* instance) const
{
	RBXASSERT(children);
    Instances::const_iterator it;
	const Instances& c(*children);
	it = std::find( c.begin(), c.end(), instance->shared_from_this() );
	debugAssertM((it != c.end()), "Trying to find child not in the Instance child list");
	return (it - c.begin());
}

void Instance::waitForChild(std::string childName, boost::function<void(shared_ptr<Instance>)> resumeFunction, boost::function<void(std::string)> errorFunction)
{
	if (childName == "")
	{
		errorFunction("WaitForChild called with an empty child name.");
		return;
	}
	if (findFirstChildByName(childName) != NULL)
	{
		resumeFunction(shared_from(findFirstChildByName(childName)));
		return;
	}

	OnDemandInstance* onDemand = onDemandWrite();
	OnDemandInstance::ThreadWaitingForChild thread;
	thread.childName = childName;
	thread.resumeFunction = resumeFunction;
	onDemand->threadsWaitingForChildren.push_back(thread);
}

void Instance::checkParentWaitingForChildren()
{
	if (!parent || !parent->onDemandRead())
		return;

	const std::string name = getName();
	std::vector<OnDemandInstance::ThreadWaitingForChild>& waitingThreads = parent->onDemandWrite()->threadsWaitingForChildren;
	std::vector<OnDemandInstance::ThreadWaitingForChild>::iterator iter = waitingThreads.begin();

	for (;iter != waitingThreads.end();)
	{
		if (iter->childName == name)
		{
			iter->resumeFunction(shared_from(this));
			iter = waitingThreads.erase(iter);
		}
		else
		{
			++iter;
		}
	}
}

Instance* Instance::findFirstChildByNameRecursive(const std::string& findName)
{
	// breadth-first search
	Instance* child = findFirstChildByName(findName);
	if (child!=NULL)
		return child;

	if (!children)
		return NULL;

	const Instances& c(*children);
	for (size_t i = 0; i < c.size(); ++i) {
		child = c[i]->findFirstChildByNameRecursive(findName);
		if (child!=NULL)
			return child;
	}

	return NULL;
}


const Instance* Instance::findConstFirstChildByName(const std::string& findName) const
{
	if (!children)
		return NULL;
	const Instances& c(*children);
	for (size_t i = 0; i < c.size(); ++i) {
		if (c[i]->getName() == findName) {
			return c[i].get();
		}
	}
	return NULL;
}

shared_ptr<Instance> Instance::findFirstAncestorOf(const Instance* descendant) const
{
	if (!children)
		return shared_ptr<Instance>();
	const Instances& c(*children);
	for (size_t i = 0; i < c.size(); ++i) {
		if (c[i]->isAncestorOf(descendant)) {
			return c[i];
		}
	}
	return shared_ptr<Instance>();
}



ChildAdded::ChildAdded(Instance* child):child(shared_from(child)) 
{
}
ChildAdded::ChildAdded(const ChildAdded& event):child(event.child)
{
}

ChildRemoved::ChildRemoved(Instance* child):child(shared_from(child)) {
}
ChildRemoved::ChildRemoved(const ChildRemoved& event):child(event.child) {
}

void Instance::securityCheck() const
{
	securityCheck(RBX::Security::Context::current());
}

void Instance::securityCheck(RBX::Security::Context& context) const
{
	context.requirePermission(getDescriptor().security, "Class security check");

	// Parents affect child security. The notion is that anything inside a secure object should also be secure
	if (const Instance* parent = getParent())
		parent->securityCheck(context);
}

void Instance::verifySetAncestor(const Instance* const newParent, const Instance* const instanceGettingNewParent) const
{
	visitChildren(boost::bind(&Instance::verifySetAncestor, _1, newParent, instanceGettingNewParent));
}

void Instance::verifyAddDescendant(const Instance* newParent, const Instance* instanceGettingNewParent) const {
	// recur with this = this.parent
	const Instance* parent = getParent();
	const Instance* oldParent = instanceGettingNewParent->getParent();
	if (parent!=NULL && (parent!=oldParent) && !parent->isAncestorOf(oldParent))
	{
		parent->verifyAddDescendant(parent, instanceGettingNewParent);
	}
}

class SetParentSentry 
{

public:
	SetParentSentry(Instance* instance) : mInstance(instance) { mInstance->isSettingParent = true; }
	~SetParentSentry() { mInstance->isSettingParent = false; }

private:
	SetParentSentry() {}

private:
	Instance* mInstance;
};

// An anti-exploit feature in this function assumes "newParent" is the first argument to the function.
// STUB: PLAYER 0x00620440
// STUB: STUDIO 0x006f4c80
bool Instance::setParentInternal(Instance* newParent, bool ignoreLock)
{
	
	if (newParent==parent) {
		return true;
	}

	

	//Things that have locked parents (not complete)
	//  All Services
	//  LuaDraggers (to prevent insertion)
	//  DataModel (to prevent parenting)
	//  Workspace (Service)
	//  GuiRoot
	//  GuiHooks
	//  ClientReplicators
	//  Player objects (when removed)
	//  Server Replicators
	if (!ignoreLock && getIsParentLocked()) {
		std::string message = RBX::format("The Parent property of %s is locked, current parent: %s, new parent %s", getFullName().c_str(), 
			parent ? parent->getName().c_str() : "NULL", 
			newParent ? newParent->getName().c_str() : "NULL");
		throw std::runtime_error(message);
	}

	if (this==newParent) {
		std::string message = RBX::format("Attempt to set %s as its own parent", getFullName().c_str());
		throw std::runtime_error(message);
	}

	if (this->isAncestorOf(newParent)) {
		RBXASSERT(newParent);
		std::string message = RBX::format("Attempt to set parent of %s to %s would result in circular reference", getFullName().c_str(), newParent->getFullName().c_str());
		throw std::runtime_error(message);
	}

	FASTLOG3(FLog::InstanceTreeManipulation, "Instance %p: Setting parent to: %p. Old parent: %p", this, newParent, parent);

	if (isSettingParent)
	{
		if (getParent() == newParent)
		{
			return true;
		}

		std::string parentName = parent ? parent->getName() : "NULL";
		std::string newParentName = newParent ? newParent->getName() : "NULL";
		std::string message = RBX::format("Something unexpectedly tried to set the parent of %s to %s while trying to set the parent of %s. Current parent is %s.", 
			getName().c_str(), newParentName.c_str(), getName().c_str(), parentName.c_str());
		RBX::StandardOut::singleton()->print(RBX::MESSAGE_WARNING, message.c_str());

		return false;
	}


shared_ptr<Instance> oldParent = shared_from(parent);
	// Keep a lock on ourself until we exit the function!
	shared_ptr<Instance> self = shared_from(this);

	SetParentSentry sentry(this);

	//May throw if the child doesn't like this

this->verifySetParent(newParent);
	// may throw if any descendant doesn't like this
	this->verifySetAncestor(newParent, this);
	if (newParent) {
		// may throw if an ancestor doesn't like this
		newParent->verifyAddChild(this);
		newParent->verifyAddDescendant(newParent, this);
	}

	if (oldParent)
	{
		if (!oldParent->contains(newParent))
			signalDescendantRemoving(self, oldParent.get(), newParent);

oldParent->onChildRemoving(this);
		
		{
			boost::shared_ptr<Instances>& c = oldParent->children.write();

			if (c->size() == 1)
			{
				c->clear();
				oldParent->children.reset();	// We never keep an empty list around
			}
			else
			{
				// TODO: It might be faster to search from back-to-front  (Since Instance::removeAllChildren starts at back)
				Instances::iterator iter = std::find(c->begin(), c->end(), self);

				if(iter != c->end())
				{
					if (c->size() > 20)
					{
						// Fast-remove. This can make a huge speed improvement over regular remove
						*iter = c->back();
						c->pop_back();
					}
					else
					{
						// TODO: We keep this around because hopper bins don't do well with re-ordering
						c->erase(iter);
					}
				}
			}
		}
		this->parent = NULL;

		
	}

	if (newParent!=NULL)
	{
		newParent->children.write()->push_back(self);
	}
	
	this->parent = newParent;

	// signals for the child being removed
	if (oldParent != NULL)
	{
		ChildRemovedSignalData data(self);
		oldParent->combinedSignal(CHILD_REMOVED, &data);
		oldParent->childRemovedSignal(self);

oldParent->onChildRemoved(this);
	// added by DB 4/3/07
	}

    /* 2013: no checkRbxCaller / ALX-exploit checks (absent from Oct 2013 binaries) */

	// signals for the child being added
	if (newParent != NULL)
	{
		newParent->onChildAdded(this);
		if (!newParent->contains(oldParent.get()))
			signalDescendantAdded(this, newParent, oldParent.get());

		const ChildAddedSignalData data(self);
		newParent->combinedSignal(CHILD_ADDED, &data);
		newParent->childAddedSignal(self);

		checkParentWaitingForChildren();
	}


	// TODO: Refactor this code - onAncestorChanged should happen BEFORE signalDescendantAdded
	this->onAncestorChanged(AncestorChanged(this, oldParent.get(), newParent));

	raiseChanged(propParent);

	
	return true;
}
void Instance::onAncestorChanged(const AncestorChanged& event)
{
	// Notify all children
	if (children)
	{
		shared_ptr<const Instances> c(children.read());
		for (Instances::const_iterator iter = c->begin(); iter!=c->end(); ++iter)
			(*iter)->onAncestorChanged(event);
	}
	if (!combinedSignal.empty()){
		AncestryChangedSignalData data(shared_from(event.child), shared_from(event.newParent));
		combinedSignal(ANCESTRY_CHANGED, &data);
	}
	if (!ancestryChangedSignal.empty())
		ancestryChangedSignal(shared_from(event.child), shared_from(event.newParent));
}
void Instance::signalDescendantAdded(Instance* instance, Instance* beginParent, Instance* oldParent)
{
	//Notify parents
	Instance* parent = beginParent;
	while (parent!=NULL && (parent!=oldParent) && !parent->isAncestorOf(oldParent))
	{
		parent->onDescendantAdded(instance);
		parent = parent->getParent();
	}
	// recurse through children
	shared_ptr<const Instances> c(instance->getChildren().read());
	if (c)
		for (Instances::const_iterator iter = c->begin(); iter!=c->end(); ++iter)
			signalDescendantAdded(iter->get(), beginParent, oldParent);
}
void Instance::onDescendantAdded(Instance* instance)
{
    if(onDemandRead())
        onDemandWrite()->descendantAddedSignal(shared_from(instance));
}
void Instance::signalDescendantRemoving(const shared_ptr<Instance>& instance, Instance* beginParent, Instance* newParent)
{
	//Notify parents
	Instance* parent = beginParent;
	while (parent!=NULL && (parent!=newParent) && !parent->isAncestorOf(newParent))
	{
		parent->onDescendantRemoving(instance);
		parent = parent->getParent();
	}
	// recurse through children
	shared_ptr<const Instances> c(instance->getChildren().read());
	if (c)
		for (Instances::const_iterator iter = c->begin(); iter!=c->end(); ++iter)
			signalDescendantRemoving(*iter, beginParent, newParent);
}
void Instance::onDescendantRemoving(const shared_ptr<Instance>& instance)
{
	descendantRemovingSignal(instance);
}
static bool isInScope(Instance* parent, Instance* child)
{
	if (parent == child)
		return true;
	return parent->isAncestorOf(child);
}
// DB 12/5/05 - added here to centralize the spawner behavior - to, from XML
XmlElement* Instance::toNewXmlRoot(Instance* instance, RBX::CreatorRole creatorRole)
{
	// TODO(decompile): Serializer::newRootElement — 2013 serializer pending
	XmlElement* answer = new XmlElement(*name_root);
	if(XmlElement* child = instance->writeXml(boost::bind(isInScope, instance, _1), creatorRole))
		answer->addChild(child);
	return answer;
}
// Clones an instance and all its children using Reflection. Ref properties
// are also managed to reference items within the cloned tree.
class Cloner : boost::noncopyable
{
	// Map of Source -> Destination
	typedef boost::unordered_map<const Instance*, shared_ptr<Instance> > Map;
	Map map;
	const CreatorRole creatorRole;
	shared_ptr<Instance> clone;
public:
	// The constructor does the cloning
	Cloner(const Instance* instance, CreatorRole creatorRole):creatorRole(creatorRole)
	{
		shared_ptr<const Instance> source = shared_from(instance);
		// First just duplicate all the objects
		clone = createClones(source);
		// Copy all the property values (except for Parent)
		std::for_each(map.begin(), map.end(), boost::bind(&Cloner::copyProperties, this, _1));
		// Now that all properties are copied, re-create the Instance tree
		setParent(source);
		// Notify cloning
		std::for_each(map.begin(), map.end(), boost::bind(&Cloner::notifyCloning, this, _1));
	}
	shared_ptr<Instance> getClone() const
	{
		return clone;
	}
private:
	// This function simply duplicates all the instances, but doesn't create the tree nor copy properties
	shared_ptr<Instance> createClones(shared_ptr<const Instance> instance)
	{
		RBXASSERT(instance);

		if (!instance->getDescriptor().isSerializable())
			return shared_ptr<Instance>();
		if (!instance->getIsArchivable())
			return shared_ptr<Instance>();
		shared_ptr<Instance> copy = Creatable<Instance>::createByName(instance->getDescriptor().name, creatorRole);
		if (!copy)
			throw std::runtime_error(RBX::format("%s cannot be cloned", instance->getFullName().c_str()));
		RBXASSERT(map.find(instance.get()) == map.end());
		map[instance.get()] = copy;
		instance->visitChildren(boost::bind(&Cloner::createClones, this, _1));
		return copy;
	}
	// Copy all non-Parent serializable properties of an Instance
	void copyProperties(const Map::value_type& value)
	{
		const Instance* source = value.first;
		std::for_each(
			source->properties_begin(), source->properties_end(), 
			boost::bind(&Cloner::copyProperty, this, _1, source, value.second.get())
			);
	}
	// Copy non-Parent serializable property
	void copyProperty(const RBX::Reflection::ConstProperty& prop, const Instance* source, Instance* destination)
	{
		if (!prop.getDescriptor().alwaysClone())
		{
			if (!prop.getDescriptor().canXmlRead())
				return;
			if (!prop.getDescriptor().canXmlWrite())
				return;
		}
		RBXASSERT (prop.getDescriptor() != Instance::propParent);

		RBXASSERT(source == prop.getInstance());
		if (Reflection::RefPropertyDescriptor::isRefPropertyDescriptor(prop.getDescriptor()))
		{
			const Reflection::RefPropertyDescriptor* refDesc = static_cast<const Reflection::RefPropertyDescriptor*>(&prop.getDescriptor());
			RBXASSERT(refDesc);

			Instance* value = static_cast<Instance*>(refDesc->getRefValue(source));
			Map::const_iterator iter = map.find(value);
			if (iter != map.end())
				value = iter->second.get();	// redirect to the cloned copy

			refDesc->setRefValue(destination, value);
		}
		else
			prop.getDescriptor().copyValue(source, destination);
	}

	// Recursively re-create the Instance tree on the copied items (bottom-up)
	void setParent(shared_ptr<const Instance> source)
	{
		Map::const_iterator iter = map.find(source.get());
		if (iter == map.end())
			return;	// This item didn't get cloned, probably because it wasn't serializable

		const shared_ptr<Instance>& destination = iter->second;

		// First iterate down to the children, since we want to set the parents bottom-up
		source->visitChildren(boost::bind(&Cloner::setParent, this, _1));

		// Now set this node's parent
		if (destination == clone)
			return;	// don't set the root's parent

		RBXASSERT(source->getParent());
		RBXASSERT(map.find(source->getParent()) != map.end());

		Instance* parent = map[source->getParent()].get();
		RBXASSERT(parent);

		destination->setParent(parent);
	}

	void notifyCloning(const Map::value_type& value)
	{
		const Instance* source = value.first;
		if(source->onDemandRead())
			const_cast<RBX::Instance*>(source)->onDemandWrite()->instanceClonedSignal(value.second);
	}
};

shared_ptr<Instance> Instance::clone(CreatorRole creatorRole)
{
    return Cloner(this, creatorRole).getClone();
}

shared_ptr<Instance> Instance::luaClone()
{
	return clone(RBX::ScriptingCreator);
}


// Declare some dictionary entries
static const RBX::Name* const nameName = RBX::Name::declare("Name");
static const RBX::Name* const nameParent = RBX::Name::declare("Parent");

// 2013: Limits::Countable() 0x009b94d0 and the Diagnostics::Countable<Instance> increment
// (RbxInterlockedIncrement 0x009b8f10 on 0x00de31b0) come first, as the bases declared first.
// FUNCTION: PLAYER 0x00620da0
// FUNCTION: STUDIO 0x006f55e0
Instance::Instance(FWInstance* fw)
	:parent(NULL)
	,isSettingParent(false)
	,fwBase(FWBase::init<FWInstance>(fw))
{
	FASTLOG2(FLog::FWLifetime, "New Instance %p, fw ref: %p", this, &fwBase);
}

// No NULL check on name in 2013: a default-constructed string assigned from it, then copied
// over fw+0x1c.
// FUNCTION: PLAYER 0x00620ed0
// FUNCTION: STUDIO 0x006f5710
Instance::Instance(const char* name, FWInstance* fw)
	:parent(NULL)
	,isSettingParent(false)
	,fwBase(FWBase::init<FWInstance>(fw))
{
	static_cast<FWInstance*>(fwBase.get())->name = FWStringValue(name);
	FASTLOG2(FLog::FWLifetime, "New Instance %p, fw ref: %p", this, &fwBase);
}













// FUNCTION: PLAYER 0x0061d510
// FUNCTION: STUDIO 0x006f1f40
Instance::~Instance() 
{
	RBXASSERT(parent==NULL);
	FASTLOG1(FLog::FWLifetime, "Instance %p destroyed", this);
}
void Instance::remove()
{
		boost::shared_ptr<const Instances> c(children.read());
		setParent(NULL);
		if (c)
			// To expedite garbage collection, we recursively call remove on the children
			std::for_each(c->begin(), c->end(), boost::bind(&Instance::remove, _1));
}
void Instance::destroy()
{
	if (getIsParentLocked() && getParent())
		throw RBX::runtime_error("The Parent property of %s is locked", getFullName().c_str());
	// This method will remove this object from the DataModel, possibly
	// removing the last shared_ptr reference to this. Make a local
	// self shared_ptr to make sure that 'this' remains valid inside this method.
	boost::shared_ptr<const Instances> c(children.read());
	boost::shared_ptr<Instance> self = shared_from(this);
	// Set the parent
	setAndLockParent(NULL);
	if (c)
		// To expedite garbage collection, we recursively call remove on the children
		std::for_each(c->begin(), c->end(), boost::bind(&Instance::destroy, _1));
	// Clear all events to help prevent memory leaks. Without this code, the following Lua will leak: while true do local i = Instance.new("Part") local c = i.Changed:connect(function () print(i) -- this closure prevents i from being collected end) wait(0.1) i:Remove() end
	std::for_each(
		getDescriptor().begin<Reflection::EventDescriptor>(), getDescriptor().end<Reflection::EventDescriptor>(), 
		boost::bind(&Reflection::EventDescriptor::disconnectAll, _1, this)
		);
}
/* mac: 0x5451F8 — evidence: setname_asm.txt (disasm) + Instance_name.txt.
   compare(fw+24, value); equal -> return (no raise). Else: len < 101 ->
   FWValue<string>::set(fw+24, value, this+68); else substr(0, 100) temp +
   set. Then raisePropertyChanged(desc_Name). NOTE: no
   checkParentWaitingForChildren (2016 addition — our setName carried it;
   the binary has no such call). */
// STUB: PLAYER 0x0061d6d0
// STUB: STUDIO 0x006f2100
void Instance::setName(const std::string& value)
{
	const std::string& current = static_cast<FWInstance*>(fwBase.get())->name.value;
	if (current.compare(value) != 0)
	{
	FWRef ref;
		ref.fwPtr = fwBase;
		if (value.size() < 101)
		{
			FWValue<std::string>::set(
				static_cast<FWInstance*>(fwBase.get())->name.value, value, &ref);
		}
		else
		{
			std::string truncated = value.substr(0, 100);
			FWValue<std::string>::set(
				static_cast<FWInstance*>(fwBase.get())->name.value, truncated, &ref);
		}
		this->raisePropertyChanged(desc_Name);
	}
}
// FUNCTION: PLAYER 0x0061d780
// FUNCTION: STUDIO 0x006f21b0
void Instance::setRobloxLocked(bool value)
{
	// 2013 0x0061d780: FWValue<bool>::set on fw+0x19, then raise; no caller check.
	if (fw()->b22 != value)
	{
		fw()->b22.set(value, fwRef());
		raisePropertyChanged(propRobloxLocked);
	}
}
// FUNCTION: PLAYER 0x0061d7b0
// FUNCTION: STUDIO 0x006f21e0
void Instance::setIsArchivable(bool value)
{
	// 2013 0x0061d7b0: FWValue<bool>::set on fw+0x1a, then raise.
	if (fw()->b23 != value)
	{
		fw()->b23.set(value, fwRef());
		raisePropertyChanged(propArchivable);
	}
}
void Instance::removeAllChildren()
{
	while (children) {
		// Note: this is using "->" which implies a read, but the reference returned from back() is used to perform updates (removal).
		shared_ptr<Instance> child(children->back());
		child->remove();
	}
}
void Instance::destroyAllChildrenLua()
{
    /* 2013: no checkRbxCaller security (absent from Oct 2013 binaries) */
	while (children) 
	{
		shared_ptr<Instance> child(children->back());
		child->destroy();
	}
}
void Instance::predelete(Instance* instance)
{
	instance->predelete();
}
void Instance::predelete()
{	
	RBXASSERT(parent==NULL);

	while (children)
	{
		shared_ptr<Instance> child;
		{
			// get the last element and pop it off (more efficient that way)
			shared_ptr<Instances> c(children.write());
			child = c->back();
			
			// TODO: Can we nuke this:
			child->signalDescendantRemoving(child, this, NULL);
			// TODO: Can we nuke this:
			onChildRemoving(child.get());

			child->parent = NULL;
			
			c->pop_back();

			if (c->size()==0)
				children.reset();
		}

		{
			// TODO: Can we nuke this:
			ChildRemovedSignalData data(child);
			combinedSignal(CHILD_REMOVED, &data);
		}
		// TODO: **** Can we nuke this:
		childRemovedSignal(child);

		// TODO: Can we nuke this:
		child->onAncestorChanged(AncestorChanged(child.get(), this, NULL));
		// TODO: Can we nuke this:
		child->raiseChanged(propParent);
	}

}



bool Instance::contains(const Instance* child) const
{
	while (child!=NULL)
	{
		if (child==this)
			return true;
		child = child->getParent();
	}
	return false;
}

bool Instance::askSetParent(const Instance* instance) const
{
	return false;
}
bool Instance::askForbidParent(const Instance* instance) const
{
	return false;
}

bool Instance::askAddChild(const Instance* instance) const
{
	return false;
}
bool Instance::askForbidChild(const Instance* instance) const
{
	return false;
}


// Moves all children to the same level as this
void Instance::promoteChildren()
{
	while (numChildren()!=0)
		this->getChild(0)->setParent(getParent());
}

/* mac: 0x5450AC: FWValue<bool>::set(fw+21, true, this+68), then
   setParentInternal(parent, ignoreLock=true).
   FFlag::NoThrowOnReparenting variant (from the same decompile): save old b21;
   result = wasLocked | setParentInternal(...); restore b21=0 whenUnlocked AND
   the call failed. Default false (TODO: verify 2013 default — the flag is
   2013-only, gone by 2016; false preserves the long-tested throw path).
   NOTE: the macro lives at file scope below (global ::FFlag, matching the
   FastFlags.h convention), NOT inside namespace RBX. */

void Instance::setAndLockParent(Instance* instance)
{
	if (FFlag::NoThrowOnReparenting)
	{
		bool wasLocked = fw()->b21 != 0;
		FWRef ref;
		ref.fwPtr = fwBase;
		bool locked = true;
		FWValue<bool>::set(*reinterpret_cast<bool*>(&fw()->b21), locked, &ref);
		bool ok = setParentInternal(instance, true);
		if (!wasLocked && !ok)
		{
			bool unlocked = false;
			FWValue<bool>::set(*reinterpret_cast<bool*>(&fw()->b21), unlocked, &ref);
		}
		return;
	}
	FWRef ref;
	ref.fwPtr = fwBase;
	bool locked = true;
	FWValue<bool>::set(*reinterpret_cast<bool*>(&fw()->b21), locked, &ref);
	setParentInternal(instance, true);
}

// Render up to (but not including) the root node
std::string Instance::getFullName() const
{
	if (getParent() && !Instance::fastDynamicCast<ServiceProvider>(getParent()))
		return getParent()->getFullName() + "." + getName();
	else
		return getName();
}

// FUNCTION: PLAYER 0x006be9e0
// FUNCTION: STUDIO 0x00836ef0
const OnDemandInstance* Instance::onDemandRead() const
{
	return onDemandPtr.get();
}




// FUNCTION: PLAYER 0x00619a00
// FUNCTION: STUDIO 0x006ee6d0
OnDemandInstance* Instance::onDemandWrite()
{
	OnDemandInstance* onDemand = onDemandPtr.get();
	if(onDemand == NULL)
	{
		onDemandPtr.reset(initOnDemand());
		onDemand = onDemandPtr.get();
		RBXASSERT(onDemand);
	}

	return onDemand;
}

OnDemandInstance* Instance::initOnDemand()
{
	return new OnDemandInstance();
}

static FORCEINLINE void validateThreadAccess(Instance* inst)
{
    // this is actually useful for combating exploits.
    // TODO(decompile): DataModel::currentThreadHasWriteLock — 2013 DataModel pending;
    // forward-declared weak check for now.
    (void)inst;
}

void Instance::raisePropertyChanged(const RBX::Reflection::PropertyDescriptor& descriptor)
{
    PropertyChanged event(RBX::Reflection::Property(descriptor, this));
    this->onPropertyChanged(descriptor);
    // security (This ensures the caller has a data model lock)
    if (this->parent && false /* TODO(decompile): DFFlag system is 2014+; 2013 used none here */) // fast-path for replication and serialization
    {
        validateThreadAccess(this);
    }

    const PropertyChangedSignalData data(&descriptor);
    combinedSignal(PROPERTY_CHANGED, &data);
    propertyChangedSignal(&descriptor);
    if (getParent()!=NULL)
        getParent()->onChildChanged(this, event);
}

void Instance::raiseEventInvocation(const RBX::Reflection::EventDescriptor& descriptor, const RBX::Reflection::EventArguments& args, const SystemAddress* target)
{
    if (this->parent && false /* TODO(decompile): DFFlag system is 2014+; 2013 used none here */) // fast-path for replication and serialization
    {
        validateThreadAccess(this);
    }

	const EventInvocationSignalData data(&descriptor, &args, target);
	combinedSignal(EVENT_INVOCATION, &data);
}

void Instance::humanoidChanged()
{
	Instance::HumanoidChangedSignalData data;
	combinedSignal(Instance::HUMANOID_CHANGED, &data);
}

// No Instance::onGuidChanged override in 2013: the GuidItem<Instance> slot of Instance's vftable
// (PLAYER 0x00b2a6e0) holds GuidItem<Instance>::onGuidChanged 0x0040b950 (ios name).


const void* Instance::getSetParentAddr()
{
#ifdef _WIN32
    // VS2012 allows this code here, but not in member functions.
    // This code becomes invalid if setParentInternal becomes virtual.
    bool (RBX::Instance::*thisPmfn)(RBX::Instance*, bool) = &setParentInternal;
    const void* thisCodeStruct = (const void*&)(thisPmfn);
    return thisCodeStruct;
#else
    return NULL;
#endif
}

}	// namespace RBX

namespace RBX{ namespace Security {
    // the .rdata section
    volatile const uintptr_t rbxTextEndNeg = 0x00400000;
    volatile const size_t rbxTextSizeNeg = 1024;
}
}

// Class registrar (2016 centralizes these in factoryregistration.cpp; defined
// here until that module is reconstructed).
namespace RBX {
RBX_REGISTER_CLASS(Instance);
}

namespace RBX {
	// Not inline in 2013 (declared in Instance.h). No marker: the kept copy (PLAYER 0x006beaa0,
	// STUDIO 0x006ede50) sits outside Instance.obj's range, folded with identical getters
	// (GuiText.h), and this copy's line records do not survive the fold in our link either.
	FWInstance* Instance::fw() const
	{
		return static_cast<FWInstance*>(fwBase.get());
	}
}

// FFlag::NoThrowOnReparenting at file scope (global ::FFlag per the
// FastFlags.h convention -- NOT inside namespace RBX).
FASTFLAGVARIABLE(NoThrowOnReparenting, false)

DECOMP_SIZE_ASSERT(RBX::Debugable, 0x4);
DECOMP_SIZE_ASSERT(RBX::GuidItem<RBX::Instance>, 0x14);
DECOMP_SIZE_ASSERT(RBX::Object, 0x4);
DECOMP_SIZE_ASSERT(RBX::AbstractFactoryProduct<RBX::Instance>, 0x4);
DECOMP_SIZE_ASSERT(RBX::Reflection::EventSource, 0x4);
DECOMP_SIZE_ASSERT(RBX::Reflection::DescribedBase, 0x10);
DECOMP_SIZE_ASSERT(RBX::Limits::Countable, 0x8);
DECOMP_SIZE_ASSERT(RBX::Instance, 0x60);

// Fast variables 2013 registers from this object (initializers from PLAYER 0x00a64490, STUDIO 0x00b15200).
#include "FastLog.h"
FASTFLAGVARIABLE(FastClone, false)
