/* KeyframeSequenceProvider.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
#include "stdafx.h"

#include "V8DataModel/KeyframeSequenceProvider.h"
#include "V8DataModel/InsertService.h"
#include "V8DataModel/KeyframeSequence.h"
#include "V8DataModel/ContentProvider.h"
#include "Util/ContentId.h"
#include "V8Xml/Serializer.h"
#include "V8DataModel/DataModel.h"
#include "V8DataModel/DataModelJob.h"
#include "V8Xml/WebParser.h"
#include "V8Xml/XmlSerializer.h"
#include "V8Xml/SerializerBinary.h"
#include "V8Xml/SerializerV2.h"
#include "V8Xml/TextXmlParser.h"
#include "V8Xml/TextXmlWriter.h"
#include <boost/algorithm/string/predicate.hpp>
#include <sstream>
#include "Network/Players.h"
#include <boost/algorithm/string.hpp>

#include "rbx/Profiler.h"
#include "decomp.h"
#include "V8Tree/Instance.h"
#include "decomp.h"


// Reflection descriptors, from the 2013 initializers
namespace RBX {
static Reflection::BoundFuncDesc<KeyframeSequenceProvider, RBX::ContentId(boost::shared_ptr<RBX::Instance>)> func_setActiveKeyframeSequence(&KeyframeSequenceProvider::registerActiveKeyframeSequence, "RegisterActiveKeyframeSequence", "keyframeSequence", Security::None);
static Reflection::BoundFuncDesc<KeyframeSequenceProvider, RBX::ContentId(boost::shared_ptr<RBX::Instance>)> func_setKeyframeSequence(&KeyframeSequenceProvider::registerKeyframeSequence, "RegisterKeyframeSequence", "keyframeSequence", Security::None);
static Reflection::BoundFuncDesc<KeyframeSequenceProvider, boost::shared_ptr<RBX::Instance>(RBX::ContentId)> func_getKeyframeSequence(&KeyframeSequenceProvider::getKeyframeSequenceLua, "GetKeyframeSequence", "assetId", Security::None);
}


namespace RBX
{

const char* const sKeyframeSequenceProvider = "KeyframeSequenceProvider";



// FUNCTION: PLAYER 0x00840900
KeyframeSequenceProvider::KeyframeSequenceProvider()
	:activeKeyframeId(0)
	,keyframeSequenceCache(100)
{

}
// STUB: PLAYER 0x0083f5b0
// STUB: STUDIO 0x007fda10
ContentId KeyframeSequenceProvider::registerActiveKeyframeSequence(shared_ptr<Instance> instance)
{
	if(Network::Players::clientIsPresent(this, false) || Network::Players::serverIsPresent(this, false)){
		throw RBX::runtime_error("Usage error: RegisterActiveKeyframeSequence can only be used in Solo mode.");
	}

	if(shared_ptr<KeyframeSequence> keyframeSequence = Instance::fastSharedDynamicCast<KeyframeSequence>(instance)){
		std::string id = RBX::format("active://%d", activeKeyframeId++);
		activeKeyframeTable[id] = keyframeSequence;
		return ContentId(id);
	}
	throw std::runtime_error("Argument must be a 'KeyframeSequence' object");
}


static bool itIsInScope(Instance*)
{
	return true;
}

// STUB: PLAYER 0x0083f720
// STUB: STUDIO 0x007fdb80
ContentId KeyframeSequenceProvider::registerKeyframeSequence(shared_ptr<Instance> keyframeSequence)
{
	if (Network::Players::clientIsPresent(this, false) || Network::Players::serverIsPresent(this, false))
		throw RBX::runtime_error("Usage error: RegisterKeyframeSequence can only be used in Solo mode.");

	std::stringstream stream;
	boost::scoped_ptr<XmlElement> root(SerializerV2::newRootElement("animation"));
	root->addChild(keyframeSequence->writeXml(&itIsInScope, SerializationCreator));
	TextXmlWriter machine(stream);
	machine.serialize(root.get());
	stream.flush();
	return ContentProvider::registerContent(stream, *Name::lookup(sKeyframeSequence));
}

shared_ptr<Instance> KeyframeSequenceProvider::getKeyframeSequenceByIdLua(int assetId, bool useCache)
{
	if(assetId <= 0)
	{
		throw RBX::runtime_error("GetKeyframeSequenceById assetId is not a positive number!");
	}

	std::string parameters =  RBX::format("asset/?id=%d", assetId);
	std::string url = ServiceProvider::create<ContentProvider>(this)->getBaseUrl() + parameters;

	shared_ptr<KeyframeSequence> result = privateGetKeyframeSequence(ContentId::fromUrl(url), true, false, "KeyframeSequenceProvider:GetKeyframeSequenceById()");
	if(result){
		return result->clone(EngineCreator);
	}
	
	return shared_ptr<Instance>();
}


// STUB: PLAYER 0x00840a90
// STUB: STUDIO 0x007ff050
shared_ptr<Instance> KeyframeSequenceProvider::getKeyframeSequenceLua(ContentId assetId)
{
	shared_ptr<KeyframeSequence> result = privateGetKeyframeSequence(assetId, true, true, "KeyframeSequenceProvider:GetKeyframeSequence()");
	if(result){
		return result->clone(EngineCreator);
	}

	return shared_ptr<Instance>();
}

shared_ptr<const KeyframeSequence> KeyframeSequenceProvider::getKeyframeSequence(ContentId assetId, const Instance* context)
{
	return privateGetKeyframeSequence(assetId, false, true, "", context);
}


//Operates with a DataModel::write task
static void CopyKeyframeSequenceData(boost::weak_ptr<KeyframeSequence> weakKeyframeSequence, boost::shared_ptr<KeyframeSequence> keyframeSequenceData)
{
    RBXPROFILER_SCOPE("Animation", "copyKeyframeSequence");
    
	if(boost::shared_ptr<KeyframeSequence> keyframeSequence = weakKeyframeSequence.lock()){
		keyframeSequence->copyKeyframeSequence(keyframeSequenceData.get());
	}
}

static void copyLoadedData(const Instances instances,
	boost::weak_ptr<KeyframeSequenceProvider> keyframeSequenceProvider,
	boost::weak_ptr<KeyframeSequence> keyframeSequence,
	bool synchronous)
{
	if(instances.size() == 1){
		if(boost::shared_ptr<KeyframeSequence> newKeyframeSequence = Instance::fastSharedDynamicCast<KeyframeSequence>(instances[0])){
			if(boost::shared_ptr<KeyframeSequenceProvider> safeKeyframeSequenceProvider = keyframeSequenceProvider.lock()){
				if(synchronous){
					CopyKeyframeSequenceData(keyframeSequence, newKeyframeSequence);
				}
				else{
					if(DataModel* dataModel = DataModel::get(safeKeyframeSequenceProvider.get())){
						dataModel->submitTask(boost::bind(&CopyKeyframeSequenceData, keyframeSequence, newKeyframeSequence), DataModelJob::Write);
					}
				}
			}
		}
	}
}

static void loadDataFromInsertService(boost::shared_ptr<Instance> ist,
	boost::weak_ptr<KeyframeSequenceProvider> keyframeSequenceProvider,
	boost::weak_ptr<KeyframeSequence> keyframeSequence,
	bool synchronous, const std::string& context)
{
	if (shared_ptr<const Instances> children = ist->getChildren2())
	{
		copyLoadedData(*children, keyframeSequenceProvider, keyframeSequence, synchronous);
	}
	



    // Note: this cleanup isn't guaranteed to always work, if the client shuts down
    // before it can tell the server that the animation can be cleaned up, the server
    // will never clean up the animation.
    if (shared_ptr<KeyframeSequenceProvider> kp = keyframeSequenceProvider.lock())
    {
        if (InsertService* insertService = ServiceProvider::find<InsertService>(kp.get()))
        {
            insertService->internalDelete(ist);
        }
        else
        {
            // This callback was called from insert service when an asset loaded. How
            // can the insert service not exist?
            RBXASSERT(false);
        }
    }
}


// Runs on whichever thread the content arrived on, so an asynchronous load hands the copy to a write task.
// STUB: STUDIO 0x007fde10
static void KeyframeLoaderHelper(AsyncHttpQueue::RequestResult result, std::istream* stream,
								 boost::weak_ptr<KeyframeSequenceProvider> keyframeSequenceProvider, boost::weak_ptr<KeyframeSequence> keyframeSequence,
								 bool synchronous, const std::string& context)
{
	if (result != AsyncHttpQueue::Succeeded)
		return;

	TextXmlParser machine(stream->rdbuf());
	std::auto_ptr<XmlElement> root(machine.parse());
	const XmlAttribute* attribute = root->findAttribute(*tag_assettype);
	std::string type;
	if (attribute && attribute->getValue(type) && type == "animation")
	{
		Instances instances;
		SerializerV2().loadInstancesFromText(root.get(), instances);
		copyLoadedData(instances, keyframeSequenceProvider, keyframeSequence, synchronous);
	}
}

static void SyncKeyframeLoaderHelper(AsyncHttpQueue::RequestResult result, std::istream* stream, 
									 boost::weak_ptr<KeyframeSequenceProvider> keyframeSequenceProvider, boost::weak_ptr<KeyframeSequence> keyframeSequence, const std::string context)
{
	return KeyframeLoaderHelper(result, stream, keyframeSequenceProvider, keyframeSequence, true, context);
}

static void AsyncKeyframeLoaderHelper(AsyncHttpQueue::RequestResult result, std::istream* stream, 
									  boost::weak_ptr<KeyframeSequenceProvider> keyframeSequenceProvider, boost::weak_ptr<KeyframeSequence> keyframeSequence, const std::string context)
{
	return KeyframeLoaderHelper(result, stream, keyframeSequenceProvider, keyframeSequence, false, context);
}

static void doNothingErrorHandler(std::string err, const std::string context) 
{
	
}

shared_ptr<KeyframeSequence> KeyframeSequenceProvider::privateGetKeyframeSequence(ContentId assetId, bool blocking, bool useCache, const std::string& contextString, const Instance* contextInstance)
{
	// 2013 rebuilds asset addresses on the site's own base address first when a flag (0x00ed9e7c) is on; not written.
	if (boost::starts_with(assetId.toString(), "active://"))
	{
		std::map<std::string, shared_ptr<KeyframeSequence> >::iterator active = activeKeyframeTable.find(assetId.toString());
		if (active == activeKeyframeTable.end())
			throw std::runtime_error(RBX::format("Unknown 'active' animation: '%s'", assetId.c_str()));
		return active->second;
	}

	shared_ptr<KeyframeSequence> result;
	{
		boost::mutex::scoped_lock lock(keyframeSequenceCacheMutex);
		if (useCache && keyframeSequenceCache.fetch(assetId.toString(), &result))
			return result;
		result = Creatable<Instance>::create<KeyframeSequence>();
		keyframeSequenceCache.insert(assetId.toString(), result);
	}

	ContentProvider* contentProvider = ServiceProvider::create<ContentProvider>(this);
	if (blocking)
	{
		std::auto_ptr<std::istream> stream(contentProvider->getContent(assetId));
		SyncKeyframeLoaderHelper(AsyncHttpQueue::Succeeded, stream.get(), weak_from(this), result, contextString);
	}
	else
	{
		contentProvider->getContent(assetId, 50.0f, boost::bind(&AsyncKeyframeLoaderHelper, _1, _2, weak_from(this),
			boost::weak_ptr<KeyframeSequence>(result), contextString), AsyncHttpQueue::AsyncInline);
	}
	return result;
}

void KeyframeSequenceProvider::JSONHttpHelper(const std::string* response, const std::exception* exception, boost::function<void(shared_ptr<const Reflection::ValueTable>)> resumeFunction, boost::function<void(std::string)> errorFunction)
{
	STUB(0x7d0000ce);
}

void KeyframeSequenceProvider::getAnimations(int userId, int page, boost::function<void(shared_ptr<const Reflection::ValueTable>)> resumeFunction, boost::function<void(std::string)> errorFunction)
{
	STUB(0x7d0000cd);
}


}
