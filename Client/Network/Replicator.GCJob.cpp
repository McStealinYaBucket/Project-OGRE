/* Replicator.GCJob.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
#include "Replicator.GCJob.h"
#include "decomp.h"

#include "ClientReplicator.h"
#include "Compressor.h"
#include "Network/Player.h"
#include "Util.h"

#include "AppDraw/DrawAdorn.h"
#include "rbx/DenseHash.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/datamodel.h"
#include "V8DataModel/PartInstance.h"
#include "v8world/ContactManager.h"
#include "v8world/ContactManagerSpatialHash.h"
#include "util/ScopedAssign.h"
#include "util/StreamRegion.h"
#include "Gui/Adorn.h"
#include "v8datamodel/JointsService.h"
#include "Humanoid/Humanoid.h"
#include "rbx/DenseHashSet.h"

//#include "v8world/Contact.h"
//#include "v8kernel/Body.h"
//#include "v8kernel/SimBody.h"

DYNAMIC_LOGGROUP(PartStreamingRequests)
DYNAMIC_FASTINTVARIABLE(PartStreamingGCMinRegionLength, 2);
// Default value: each id takes about 5 bytes (1 byte for scope, 4 bytes for id)
// and expected mtu size ~1500, so a little less than 300 ids fit in one mtu.
FASTINTVARIABLE(StreamOutCompressionIdListLengthThreshold, 250);
DYNAMIC_FASTINTVARIABLE(JoinDataCompressionLevel, 1)
DYNAMIC_FASTINTVARIABLE(JoinDataBonus, 0)

using namespace RBX;
using namespace RBX::Network;

namespace {
    bool compRegionDistance(const RegionsMap::iterator a, const RegionsMap::iterator b)
    {
        // far to near, in axis
        return a->second.streamDistance > b->second.streamDistance;
    }
}

class ClientReplicator::GCJob::RegionRemovalItem : public Item
{
	StreamRegion::Id region;
	std::vector<Guid::Data> collectedInstanceGuids;

public:
	RegionRemovalItem(Replicator* replicator, StreamRegion::Id id) : Item(*replicator), region(id) {}
	bool addInstance(shared_ptr<Instance> partInstance)
	{
        Guid::Data data;
        partInstance->getGuid().extract(data);
        if(std::find(collectedInstanceGuids.begin(), collectedInstanceGuids.end(), data)==collectedInstanceGuids.end())
        {
		    collectedInstanceGuids.push_back(data);
            return true;
        }
        return false;
	}
	bool write(RakNet::BitStream& bitStream) 
	{
		writeItemType(bitStream, ItemTypeRegionRemoval); 
		bitStream << region;
		boost::uint32_t numberOfCollectedGuids = collectedInstanceGuids.size();
		bitStream << numberOfCollectedGuids;

		bool useCompression = FInt::StreamOutCompressionIdListLengthThreshold >= 0 &&
			numberOfCollectedGuids > ((unsigned int)FInt::StreamOutCompressionIdListLengthThreshold);

		bitStream << useCompression;

		if (useCompression)
		{
			RakNet::BitStream uncompressedBuffer;

			for (boost::uint32_t i = 0; i < collectedInstanceGuids.size(); ++i)
			{
				replicator.serializeId(uncompressedBuffer, collectedInstanceGuids[i]);
			}

            Replicator::compressBitStream(uncompressedBuffer, bitStream, DFInt::JoinDataCompressionLevel);
		}
		else
		{
			for (boost::uint32_t i = 0; i < collectedInstanceGuids.size(); ++i)
			{
				replicator.serializeId(bitStream, collectedInstanceGuids[i]);
			}
		}

		return true;
	}
};

class ClientReplicator::GCJob::InstanceRemovalItem : public Item
{
public:
	InstanceRemovalItem(Replicator* replicator, Guid::Data id) : Item(*replicator), id(id) {}
	bool write(RakNet::BitStream& bitStream)
	{
		writeItemType(bitStream, ItemTypeInstanceRemoval);
		replicator.serializeId(bitStream, id);
		return true;
	}
private:
	Guid::Data id;
};

ClientReplicator::GCJob::GCJob(Replicator& replicator) 
: ReplicatorJob("Replicator GC Job", replicator, DataModelJob::Write)
, numSorted(0)
, numRegionToGC(0)
, renderingDistance(NULL)
, renderingRegionDistance(0x7FFF)
, gcRegionDistance(0x7FFF)
, maxRegionDistance(0x7FFF)
, lastPlayerPosition(Vector3::zero())
, centerRegion(Vector3int32::maxInt())
{
	STUB(0x7d00004f);
}

ClientReplicator::GCJob::~GCJob() {
    unregisterCoarseMovementCallback();
}

void ClientReplicator::GCJob::unregisterCoarseMovementCallback()
{
	STUB(0x7d00004e);
}

TaskScheduler::Job::Error ClientReplicator::GCJob::error( const Stats& stats)
{
	// TODO: compute error based on need to gc
	return computeStandardError(stats, replicator->settings().getDataGCRate());
}

void ClientReplicator::GCJob::evaluateNumRegionToGC()
{
    if (numRegionToGC <= 0)
    {
        numRegionToGC = streamedRegionList.size() / 2;
        int minGcSize = StreamRegion::Constants::kMinNumPlayableRegion;
        if (numRegionToGC < minGcSize)
        {
            numRegionToGC = streamedRegionList.size()-minGcSize;
            if (numRegionToGC < 0)
            {
                numRegionToGC = 0;
            }
        }
    }
}

TaskScheduler::StepResult ClientReplicator::GCJob::stepDataModelJob(const Stats& stats) 
{
	STUB(0x7d00004d);
	return TaskScheduler::StepResult();
}

void ClientReplicator::GCJob::insertRegion(const StreamRegion::Id& id)
{
	std::pair<RegionsMap::iterator, bool> result = streamedRegions.insert(std::make_pair(id, RegionInfo(id)));
	if (result.second)
	{
		// new region
		streamedRegionList.push_back(result.first);
	}
}

void ClientReplicator::GCJob::setMaxSimulationRadius(float radius)
{
	STUB(0x7d00004c);
}

//- void ClientReplicator::GCJob::coarsePrimitiveMovement(Primitive* p, const UpdateInfo& info) {
//- STUB(0x7d00004b);
//- }

void ClientReplicator::GCJob::gcRegion(const StreamRegion::Id& regionId, RegionRemovalItem* removeItem)
{
	STUB(0x7d00004a);
}

void ClientReplicator::GCJob::gcPartInstance(PartInstance* part, RegionRemovalItem* removeItem) {
	RBXASSERT_SLOW(!replicator->isInstanceAChildOfClientsCharacterModel(part));

    pendingRemovalPartInstances.push_back(shared_from(part));

    if (removeItem->addInstance(shared_from(part)))
    {
        part->visitDescendants(boost::bind(&RegionRemovalItem::addInstance, removeItem, _1));
        replicator->fastDynamicCast<ClientReplicator>()->streamOutInstance(part, false);
    }
}

void ClientReplicator::GCJob::render3dAdorn(Adorn* adorn)
{
	for (RegionList::reverse_iterator iter = streamedRegionList.rbegin(); iter != streamedRegionList.rend(); iter++)
	{
		Extents ext = StreamRegion::extentsFromRegionId((*iter)->second.id);
		DrawAdorn::outlineBox(adorn, AABox(ext.min(), ext.max()), Color4(Color3::red(), 0.5f));
	}
}

bool ClientReplicator::GCJob::updateMaxRegionDistance()
{
    if (renderingDistanceUpdateTimer.delta().seconds() > kRenderingDistanceUpdateInterval)
    {
        renderingDistanceUpdateTimer.reset();
		short newMaxRegionDistance = (renderingRegionDistance < gcRegionDistance ? renderingRegionDistance : gcRegionDistance);
        if (maxRegionDistance != newMaxRegionDistance)
        {
            maxRegionDistance = newMaxRegionDistance;
            return true;
        }
        else
            return false;
    }
    else
    {
        return false;
    }
}

void ClientReplicator::GCJob::updateGcRegionDistance()
{
    if (maxRegionExpansionTimer.delta().seconds() > kMaxRegionExpansionTimerLimit)
    {
        maxRegionExpansionTimer.reset();
        if (gcRegionDistance < 0x7FFF)
            gcRegionDistance++;
    }
}

void ClientReplicator::GCJob::notifyServerGcingInstanceAndDescendants(shared_ptr<Instance> instance)
{
	Guid::Data data;
	instance->getGuid().extract(data);
	InstanceRemovalItem* instanceRemovalItem = new InstanceRemovalItem(replicator.get(), data);
	ClientReplicator* clientRep = replicator->fastDynamicCast<ClientReplicator>();
	clientRep->pendingItems.push_back(instanceRemovalItem);

	// important: use visit children (_not_ visitDescendants) because this function
	// is recurring down one step at a time. If visitDescendants is called we can queue
	// multiple removal items for grandchildren and great-grandchildren.
	instance->visitChildren(boost::bind(&ClientReplicator::GCJob::notifyServerGcingInstanceAndDescendants,
		this, _1));
}
