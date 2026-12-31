// RBX::SceneUpdater (Client\Rendering\GfxAdapters\SceneUpdater.cpp by its assert strings). See SceneUpdater.h.
#include "SceneUpdater.h"

#include "GfxBase/GfxPart.h"
#include "GfxBase/Part.h"
#include "GfxBase/RenderStats.h"
#include "Util/Profiling.h"
#include "Util/Object.h"
#include "V8DataModel/Camera.h"
#include "V8DataModel/ContentProvider.h"
#include "V8DataModel/DataModel.h"
#include "V8DataModel/Effect.h"
#include "V8DataModel/MegaCluster.h"
#include "V8DataModel/PartInstance.h"
#include "V8DataModel/Workspace.h"
#include "V8World/Assembly.h"
#include "V8World/Joint.h"
#include "V8World/Primitive.h"
#include <set>
#include "Voxel/Grid.h"
#include "rbx/rbxtime.h"
#include "FastLog.h"

#include <algorithm>
#include <boost/bind.hpp>
#include <iterator>

LOGGROUP(ViewRbxInit)
LOGGROUP(GfxClusters)
LOGGROUP(GfxClustersFull)
LOGGROUP(MegaClusterInit)
LOGGROUP(MegaClusterDirty)
LOGGROUP(DisableInvalidateOnUnbind)
LOGGROUP(TerrainCellListener)
#ifdef OGRE_TARGET_STUDIO
FASTFLAG(VoxelGridInsideMegaCluster)
#endif

namespace RBX
{
	// Not yet written in the tree; only their calls are reproduced here.
	class TextureContentProvider
	{
	public:
		bool isFailed_unk0x0088e1f0(const ContentId& id);
	};
	TextureContentProvider* getTextureContentProvider_unk0x0051e320(ContentProvider* contentProvider);
	unsigned int computeCookie_unk0x006c5110(PartInstance* part);
	bool isUnk0x008936b0(Primitive* primitive);
	struct Unk0x00916e50
	{
		void unk0x00916e50();

		int m_unk0x00;
		void* m_unk0x04;
		int m_unk0x08;
	};
	struct MegaClusterListening
	{
		void disconnectListener(Voxel::CellChangeListener* listener);	// STUDIO 0x008646e0
	};

	// 2013 offsets the tree's PartInstance does not have yet.
	static inline Primitive* primitiveAt0xb8(const PartInstance* part)
	{
		return *reinterpret_cast<Primitive* const*>(reinterpret_cast<const char*>(part) + 0xb8);
	}
	static inline Voxel::Grid* voxelGridAt0x190(PartInstance* part)
	{
		return reinterpret_cast<Voxel::Grid*>(reinterpret_cast<char*>(part) + 0x190);
	}
	static inline bool getBulkExecution(const CRenderSettings* settings)
	{
		return *(reinterpret_cast<const bool*>(settings) + 0x3d);
	}

	namespace SpatialRegion { namespace _PrivateConstants {
		// A stud is four to a voxel's side, two more bits than the voxel shifts.
		const Vector3int16 kRegionDimensionInStudsAsBitShifts(
			Constants::kRegionXDimensionInVoxelsAsBitShift + 2,
			Constants::kRegionYDimensionInVoxelsAsBitShift + 2,
			Constants::kRegionZDimensionInVoxelsAsBitShift + 2);
	} }

	// STUB: STUDIO 0x008936b0
	bool isUnk0x008936b0(Primitive* primitive)
	{
		if (!*(reinterpret_cast<const char*>(primitive) + 0x114))
		{
			if (const Assembly* assembly = Assembly::getConstPrimitiveAssembly(primitive))
				return Joint::findConstJoint(assembly->getConstAssemblyPrimitive(), Joint::ANCHOR_JOINT) != NULL;
		}
		return false;
	}

	// The TextureContentProvider header does not declare the set of failed ids the 2013 body searches
	// (STUDIO 0x0088e1f0), so no asset is reported as failed yet.
	bool TextureContentProvider::isFailed_unk0x0088e1f0(const ContentId& id)
	{
		return false;
	}

	namespace
	{
		// What +0x04 of an Unk0x00916e50 points to: a set of them and a cursor into it.
		struct MovingSet_unk0x00916e50
		{
			int m_unk0x00;
			std::set<Unk0x00916e50*> items;						// 0x04
			std::set<Unk0x00916e50*>::iterator current;			// 0x10
		};
	}

	// STUB: STUDIO 0x00916e50
	void Unk0x00916e50::unk0x00916e50()
	{
		m_unk0x08 = 0;

		if (MovingSet_unk0x00916e50* owner = reinterpret_cast<MovingSet_unk0x00916e50*>(m_unk0x04))
		{
			if (owner->current != owner->items.end() && *owner->current == this)
				owner->items.erase(owner->current++);
			else
				owner->items.erase(this);
		}
	}

// FUNCTION: STUDIO 0x006a6520
SceneUpdater::SceneUpdater(boost::shared_ptr<DataModel> dataModel, CRenderSettings* settings,
	FrameRateManager* frameRateManager, RenderStats* renderStats)
	: mSettings(settings)
	, mDataModel(dataModel)
	, mRenderStats(renderStats)
	, mFrameRateManager(frameRateManager)
	, mFrameNumber(0)
{
}

// STUB: STUDIO 0x006a6b30
SceneUpdater::~SceneUpdater()
{
}

// STUB: STUDIO 0x006a6110
void SceneUpdater::bind()
{
	FASTLOG(FLog::ViewRbxInit, "SceneUpdater bind - start");
	Workspace* workspace = mDataModel->getWorkspace();
	workspace->visitDescendants(boost::bind(&SceneUpdater::onWorkspaceDescendantAdded, this, _1));
	mDescendantAddedConnection = mDataModel->getWorkspace()->getOrCreateDescendantAddedSignal()->connect(
		boost::bind(&SceneUpdater::onWorkspaceDescendantAdded, this, _1));
	FASTLOG1(FLog::GfxClusters, "After initial bind, added parts: %u", mAddedParts.size());
	FASTLOG(FLog::ViewRbxInit, "SceneUpdater bind - end");
}

// STUB: STUDIO 0x006a7b60
void SceneUpdater::unbind()
{
	FASTLOG(FLog::ViewRbxInit, "SceneUpdater unbind - start");
	mUnbindSignal();

	if (!FLog::DisableInvalidateOnUnbind)
	{
		updateAllInvalidParts(true);
		updateAllInvalidAttachements(true);
	}

	for (unsigned int i = 0; i < mMegaClusters.size(); ++i)
	{
		if (boost::shared_ptr<MegaClusterInstance> cluster = mMegaClusters[i].lock())
		{
#ifdef OGRE_TARGET_STUDIO
			if (FFlag::VoxelGridInsideMegaCluster)
			{
				Voxel::Grid* grid = voxelGridAt0x190(cluster.get());
				FASTLOG2(FLog::TerrainCellListener, "SceneUpdater: disconnecting %p from vg %p", this, grid);
				grid->disconnectListener(this);
			}
			else
#endif
			{
				FASTLOG2(FLog::TerrainCellListener, "SceneUpdater: disconnecting %p from mci %p", this, cluster.get());
				reinterpret_cast<MegaClusterListening*>(cluster.get())->disconnectListener(this);
			}
		}
	}
	mMegaClusters.clear();

	for (unsigned int i = 0; i < mConnections.size(); ++i)
		mConnections[i].disconnect();
	mConnections.clear();

	FASTLOG(FLog::ViewRbxInit, "SceneUpdater unbind - end");
}



































































// STUB: STUDIO 0x006a37a0
void SceneUpdater::queueChunkInvalidateMegaCluster(GfxPart* part, const SpatialRegion::Id& pos, bool isWaterChunk)
{
	RBXASSERT(part->partInstance->getPartType() == RBX::MEGACLUSTER_PART);
	RBX::mutex::scoped_lock lock(mMutex);
	FASTLOG3(FLog::MegaClusterDirty, "Chunk queued for update: %u x %u x %u", pos.value().x, pos.value().y, pos.value().z);

	const G3D::Vector3 camera = mDataModel->getWorkspace()->getCamera()->getCameraCoordinateFrame().translation;
	const Vector3int32 center = SpatialRegion::centerOfRegionInGlobalCoordStuds(pos);
	float distance = (camera - G3D::Vector3((float)center.x, (float)center.y, (float)center.z)).squaredMagnitude();

	ChunkInvalidation chunk = { part, pos, isWaterChunk };
	if (distance < 256.f * 256.f)
		mNearChunks.push_back(chunk);
	else if (distance < 2048.f * 2048.f)
		mMiddleChunks.push_back(chunk);
	else
		mFarChunks.push_back(chunk);
}





// STUB: STUDIO 0x006a7080
void SceneUpdater::queueFullInvalidateMegaCluster(GfxPart* part)
{
	RBXASSERT(part->partInstance->getPartType() == RBX::MEGACLUSTER_PART);
	FASTLOG1(FLog::MegaClusterInit, "Full cluster queued for update - %p", part);

	RBX::mutex::scoped_lock lock(mMutex);
	mFullInvalidatedClusters.insert(part);
}

// STUB: STUDIO 0x006a79c0
void SceneUpdater::update(unsigned long frameNumber, const Frustum& frustum)
{
	mFrustum = frustum;
	mFrameNumber = frameNumber;
	FASTLOG2(FLog::GfxClusters, "Scene updater %p update cycle, current frame num: %u", this, frameNumber);

	Profiling::Mark sceneGraphMark(*mRenderStats->updateSceneGraph, true, true);
	{
		Profiling::Mark invalidPartsMark(*mRenderStats->updateAllInvalidParts, true, true);

		processPendingParts(false);
		processPendingMegaClusters();
		processPendingAttachements();
		updateMegaClusters();
		updateAllInvalidParts(getBulkExecution(mSettings));
		updateWaitingParts();
		updateAllInvalidAttachements(getBulkExecution(mSettings));
		checkFastClusters();
		processPendingParts(true);
		updateInvalidatedFastClusters(getBulkExecution(mSettings));
	}
	{
		Profiling::Mark dynamicsMark(*mRenderStats->updateDynamicsAndAggregateStatics, true, true);

		updateDynamicParts();
		updateDynamicAttachements();
	}
	computeLighting(getBulkExecution(mSettings));
	FASTLOG(FLog::GfxClusters, "Scene updater finish");
}

// STUB: STUDIO 0x006a5380
void SceneUpdater::onWorkspaceDescendantAdded(boost::shared_ptr<Instance> descendant)
{
	if (PartInstance* part = Instance::fastDynamicCast<PartInstance>(descendant.get()))
	{
		part->updatePrimitiveState();
		if (isUnk0x008936b0(primitiveAt0xb8(part)))
			reinterpret_cast<Unk0x00916e50*>(reinterpret_cast<char*>(part) + 0x68)->unk0x00916e50();
		queuePartToCreate(shared_from(part));
	}
	else if (dynamic_cast<Effect*>(descendant.get()))
	{
		queueAttachementToCreate(descendant);
	}
}

// STUB: STUDIO 0x006a4180
void SceneUpdater::queuePartToCreate(const boost::shared_ptr<PartInstance>& part)
{
	RBX::mutex::scoped_lock lock(mMutex);

	if (part->getPartType() == MEGACLUSTER_PART)
	{
		mAddedMegaClusters[part.get()] = part;
		FASTLOG2(FLog::GfxClustersFull, "Frame %u: Adding Megacluster to queue - %p", mFrameNumber, part.get());

		boost::shared_ptr<MegaClusterInstance> cluster = shared_polymorphic_downcast<MegaClusterInstance>(part);
		mMegaClusters.push_back(cluster);
#ifdef OGRE_TARGET_STUDIO
		if (FFlag::VoxelGridInsideMegaCluster)
		{
			Voxel::Grid* grid = voxelGridAt0x190(cluster.get());
			FASTLOG2(FLog::TerrainCellListener, "SceneUpdater: connecting %p to vg %p", this, grid);
			grid->connectListener(this);
		}
		else
#endif
		{
			FASTLOG2(FLog::TerrainCellListener, "SceneUpdater: connecting %p to mci %p", this, cluster.get());
			cluster->connectListener(this);
		}
	}
	else
	{
		FASTLOG2(FLog::GfxClustersFull, "Frame %u: Adding part to queue - %p", mFrameNumber, part.get());
		mAddedParts[part.get()] = part;
	}
}

// FUNCTION: STUDIO 0x006a4370
void SceneUpdater::queueAttachementToCreate(const boost::shared_ptr<Instance>& instance)
{
	RBX::mutex::scoped_lock lock(mMutex);
	mAddedAttachements[instance.get()] = instance;
}

// FUNCTION: STUDIO 0x006a7160
void SceneUpdater::queueInvalidatePart(GfxPart* part)
{
	FASTLOG2(FLog::GfxClustersFull, "Frame %u: Queue invalidate part: %p", mFrameNumber, part);

	RBX::mutex::scoped_lock lock(mMutex);
	mInvalidatedParts.insert(part);
}

// FUNCTION: STUDIO 0x006a7200
void SceneUpdater::queueInvalidateFastCluster(GfxPart* part)
{
	FASTLOG2(FLog::GfxClustersFull, "Frame %u: Queue invalidate fast cluster: %p", mFrameNumber, part);

	RBX::mutex::scoped_lock lock(mMutex);
	mInvalidatedFastClusters.insert(part);
}

// FUNCTION: STUDIO 0x006a72a0
void SceneUpdater::queuePriorityInvalidateFastCluster(GfxPart* part)
{
	FASTLOG2(FLog::GfxClustersFull, "Frame %u: Queue priority invalidate fast cluster: %p", mFrameNumber, part);
	mPriorityInvalidatedFastClusters.insert(part);
}

// FUNCTION: STUDIO 0x006a7390
void SceneUpdater::queueFastClusterCheck(GfxPart* part, bool isFW)
{
	FASTLOG2(FLog::GfxClustersFull, "Fast Cluster queued to check - %p, isFW - %u", part, isFW);

	if (isFW)
		mFastClusterChecksFW.insert(part);
	else
		mFastClusterChecks.insert(part);
}

// FUNCTION: STUDIO 0x006a4620
void SceneUpdater::queueInvalidateAttachement(GfxAttachment* attachement)
{
	FASTLOG2(FLog::GfxClustersFull, "Frame %u: Queue attachment: %p", mFrameNumber, attachement);

	RBX::mutex::scoped_lock lock(mMutex);
	mInvalidatedAttachements.insert(attachement);
}

// FUNCTION: STUDIO 0x006a7300
void SceneUpdater::notifyAwake(GfxPart* part)
{
	RBX::mutex::scoped_lock lock(mMutex);

	FASTLOG1(FLog::GfxClustersFull, "notifyAwake, adding cluster %p to dynamic nodes", part);
	mDynamicParts.insert(part);
}

// FUNCTION: STUDIO 0x006a5b50
void SceneUpdater::notifySleeping(GfxPart* part)
{
	RBX::mutex::scoped_lock lock(mMutex);

	PartSet::iterator it = mDynamicParts.find(part);
	if (it != mDynamicParts.end())
	{
		FASTLOG1(FLog::GfxClustersFull, "NotifySleeping for cluster %p, erasing from dynamic nodes", part);
		mDynamicParts.erase(it);
	}
}

// FUNCTION: STUDIO 0x006a4420
void SceneUpdater::notifyWaitingForAssets(GfxPart* part, const std::vector<ContentId>& ids)
{
	std::vector<ContentId> unique = ids;
	std::sort(unique.begin(), unique.end());
	unique.erase(std::unique(unique.begin(), unique.end()), unique.end());

	FASTLOG3(FLog::GfxClustersFull, "Cluster %p: notify waiting for %d assets (%d unique)", part, ids.size(), unique.size());

	RBX::mutex::scoped_lock lock(mMutex);
	mWaitingParts.erase(part);
	for (size_t i = 0; i < unique.size(); ++i)
		mWaitingParts.insert(std::make_pair(part, unique[i]));
}

// FUNCTION: STUDIO 0x006a5530
void SceneUpdater::removeMegaClusters()
{
	RBX::mutex::scoped_lock lock(mMutex);

	FASTLOG1(FLog::MegaClusterInit, "Remove MegaClusters, num full invalidates: %u", mFullInvalidatedClusters.size());
	mNearChunks.clear();
	mMiddleChunks.clear();
	mFarChunks.clear();
	mFullInvalidatedClusters.clear();
}








// STUB: STUDIO 0x006a5820
void SceneUpdater::updateInvalidatedFastClusters(bool bulkExecution)
{
	mRenderStats->lastFrameFast.clusters = 0;
	mRenderStats->lastFrameFast.parts = 0;

	Time start = Time::now<Time::Precise>();

	if (FLog::GfxClusters)
	{
		RBX::mutex::scoped_lock lock(mMutex);
		if (mPriorityInvalidatedFastClusters.size() || mInvalidatedFastClusters.size())
			FASTLOG2(FLog::GfxClusters, "Invalidating Fast Clusters, PriorityInvalidatedClusters: %u, InvalidatedClusters: %u",
				mPriorityInvalidatedFastClusters.size(), mInvalidatedFastClusters.size());
	}

	do
	{
		GfxPart* cluster;
		if (mPriorityInvalidatedFastClusters.empty())
		{
			RBX::mutex::scoped_lock lock(mMutex);
			if (mInvalidatedFastClusters.empty())
				return;

			cluster = *mInvalidatedFastClusters.begin();
			mInvalidatedFastClusters.erase(mInvalidatedFastClusters.begin());
			FASTLOG3(FLog::GfxClusters, "Updating invalidated cluster %p (remaining: %u, bulkExecution: %u)",
				cluster, mPriorityInvalidatedFastClusters.size(), bulkExecution);
		}
		else
		{
			cluster = *mPriorityInvalidatedFastClusters.begin();
			mPriorityInvalidatedFastClusters.erase(mPriorityInvalidatedFastClusters.begin());
		}

		RBXASSERT(cluster);
		++mRenderStats->lastFrameFast.clusters;
		mRenderStats->lastFrameFast.parts += cluster->getPartCount();
		cluster->updateEntity(false);
	} while (bulkExecution || !mPriorityInvalidatedFastClusters.empty() ||
		(Time::now<Time::Precise>() - start).msec() <= 4.0);
}

// STUB: STUDIO 0x006a4730
void SceneUpdater::processPendingParts(bool priority)
{
	PartMap parts;
	{
		RBX::mutex::scoped_lock lock(mMutex);
		parts.swap(mAddedParts);
	}

	if (!parts.empty())
		FASTLOG2(FLog::GfxClusters, "Added parts to process: %u, priority: %u", parts.size(), priority);

	for (PartMap::iterator it = parts.begin(); it != parts.end(); ++it)
	{
		boost::shared_ptr<PartInstance> part = it->second.lock();
		if (part && GfxBinding::isInWorkspace(part.get()))
		{
			part->setCookie(computeCookie_unk0x006c5110(part.get()));
			bool isFW = *(reinterpret_cast<const bool*>(primitiveAt0xb8(part.get())) + 0x115) ||
				!*reinterpret_cast<void**>(reinterpret_cast<char*>(part.get()) + 0x70);
			addFastPart(part, isFW, priority);
		}
		else
		{
			FASTLOG2(FLog::GfxClustersFull, "Part %p died or removed from workspace before we could process it (died: %u)",
				it->first, !part);
		}
	}
}

// STUB: STUDIO 0x006a5ce0
void SceneUpdater::processPendingMegaClusters()
{
	if (!mAddedMegaClusters.empty())
		FASTLOG1(FLog::GfxClusters, "Processing %u new MegaClusters", mAddedMegaClusters.size());

	PartMap parts;
	{
		RBX::mutex::scoped_lock lock(mMutex);
		std::swap(parts, mAddedMegaClusters);
	}

	for (PartMap::iterator it = parts.begin(); it != parts.end(); ++it)
	{
		boost::shared_ptr<PartInstance> part = it->second.lock();
		if (part)
			addMegaCluster(part);
	}
}

// STUB: STUDIO 0x006a6230
void SceneUpdater::processPendingAttachements()
{
	InstanceMap instances;
	{
		RBX::mutex::scoped_lock lock(mMutex);
		std::swap(instances, mAddedAttachements);
	}

	for (InstanceMap::iterator it = instances.begin(); it != instances.end(); ++it)
	{
		boost::shared_ptr<Instance> instance = it->second.lock();
		if (instance && GfxBinding::isInWorkspace(instance.get()))
			createAttachement(instance);
	}
}

// FUNCTION: STUDIO 0x006a5c20
void SceneUpdater::notifyDestroyed(GfxPart* part)
{
	RBX::mutex::scoped_lock lock(mMutex);

	mInvalidatedParts.erase(part);
	mWaitingParts.erase(part);
	mDynamicParts.erase(part);
	mFastClusterChecks.erase(part);
	mFastClusterChecksFW.erase(part);
	mPriorityInvalidatedFastClusters.erase(part);
	mInvalidatedFastClusters.erase(part);
}

// FUNCTION: STUDIO 0x006a46c0
void SceneUpdater::notifyAwake(GfxAttachment* attachement)
{
	RBX::mutex::scoped_lock lock(mMutex);

	mDynamicAttachements.insert(attachement);
}

// FUNCTION: STUDIO 0x006a3080
void SceneUpdater::notifySleeping(GfxAttachment* attachement)
{
	RBX::mutex::scoped_lock lock(mMutex);

	AttachementSet::iterator it = mDynamicAttachements.find(attachement);
	if (it != mDynamicAttachements.end())
		mDynamicAttachements.erase(it);
}

// STUB: STUDIO 0x006a3cb0
void SceneUpdater::moveChunks(unsigned int limit, ChunkList& from, ChunkList& to)
{
	if (to.size() < limit)
	{
		do
		{
			if (from.empty())
				break;
			to.push_back(from.back());
			from.pop_back();
		} while (to.size() < limit);
	}
}

// STUB: STUDIO 0x006a7760
void SceneUpdater::updateMegaClusters()
{
	PartSet fullClusters;
	ChunkList chunks;
	{
		RBX::mutex::scoped_lock lock(mMutex);
		std::swap(fullClusters, mFullInvalidatedClusters);
		moveChunks(5, mNearChunks, chunks);
		moveChunks(7, mMiddleChunks, chunks);
		moveChunks(8, mFarChunks, chunks);
		moveChunks(8, mNearChunks, chunks);
		moveChunks(8, mMiddleChunks, chunks);
		moveChunks(8, mFarChunks, chunks);
	}

	if (!fullClusters.empty())
		FASTLOG1(FLog::GfxClusters, "Updating %u Full clusters", fullClusters.size());

	for (PartSet::iterator it = fullClusters.begin(); it != fullClusters.end(); ++it)
		(*it)->updateEntity(false);

	if (chunks.size())
		FASTLOG1(FLog::GfxClusters, "Updating %u cluster chunks", chunks.size());

	mRenderStats->lastFrameMegaClusterChunks = 0;
	for (ChunkList::iterator it = chunks.begin(); it != chunks.end(); ++it)
	{
		it->part->updateChunk(it->pos, it->isWaterChunk);
		++mRenderStats->lastFrameMegaClusterChunks;
	}
}

// STUB: STUDIO 0x006a74c0
void SceneUpdater::updateAllInvalidParts(bool bulkExecution)
{
	PartSet parts;
	{
		RBX::mutex::scoped_lock lock(mMutex);

		if (!mInvalidatedParts.empty())
			FASTLOG2(FLog::GfxClusters, "Total invalidated parts: %u, bulkExecution: %u", mInvalidatedParts.size(), bulkExecution);

		if (mInvalidatedParts.size() >= 64 && !bulkExecution)
		{
			PartSet::iterator it = mInvalidatedParts.begin();
			while (parts.size() < 64)
			{
				parts.insert(*it);
				it = mInvalidatedParts.erase(it);
			}
		}
		else
		{
			std::swap(parts, mInvalidatedParts);
		}
	}

	if (!parts.empty())
		FASTLOG1(FLog::GfxClusters, "Invalidating entities: %u", parts.size());

	for (PartSet::iterator it = parts.begin(); it != parts.end(); ++it)
	{
		mWaitingParts.erase(*it);
		FASTLOG1(FLog::GfxClustersFull, "Updating entity on part cluster: %p", *it);
		(*it)->updateEntity(false);
	}
}

// STUB: STUDIO 0x006a5640
void SceneUpdater::updateWaitingParts()
{
	if (!mWaitingParts.empty())
		FASTLOG1(FLog::GfxClusters, "Waiting parts, pass begin: %u", mWaitingParts.size());

	ContentProvider* contentProvider = ServiceProvider::create<ContentProvider>(mDataModel.get());
	TextureContentProvider* textureContentProvider = getTextureContentProvider_unk0x0051e320(contentProvider);

	for (std::multimap<GfxPart*, ContentId>::iterator it = mWaitingParts.begin(); it != mWaitingParts.end(); )
	{
		GfxPart* part = it->first;
		bool ready = false;

		do
		{
			if (contentProvider->hasContent(it->second) || contentProvider->isUrlBad(it->second) ||
				textureContentProvider->isFailed_unk0x0088e1f0(it->second))
			{
				ready = true;
				mWaitingParts.erase(it++);
			}
			else
			{
				++it;
			}
		} while (it != mWaitingParts.end() && it->first == part);

		if (ready)
		{
			GfxPart* next = it != mWaitingParts.end() ? it->first : NULL;
			part->updateEntity(true);
			it = mWaitingParts.lower_bound(next);
		}
	}
}

// FUNCTION: STUDIO 0x006a5080
void SceneUpdater::updateAllInvalidAttachements(bool bulkExecution)
{
	AttachementSet attachements;
	{
		RBX::mutex::scoped_lock lock(mMutex);
		std::swap(attachements, mInvalidatedAttachements);
	}

	for (AttachementSet::iterator it = attachements.begin(); it != attachements.end(); ++it)
	{
		FASTLOG2(FLog::GfxClustersFull, "Frame %u: SceneUpdater::updateAllInvalidAttachements().updateEntity - %p",
			mFrameNumber, *it);
		(*it)->updateEntity(false);
	}
}

// FUNCTION: STUDIO 0x006a4c10
void SceneUpdater::updateDynamicParts()
{
	Profiling::Mark mark(*mRenderStats->updateDynamicParts, true, true);

	std::vector<GfxPart*> parts;
	parts.reserve(mDynamicParts.size());
	{
		RBX::mutex::scoped_lock lock(mMutex);
		std::copy(mDynamicParts.begin(), mDynamicParts.end(), std::back_inserter(parts));
	}

	if (mDynamicParts.size())
		FASTLOG1(FLog::GfxClusters, "Dynamic parts to update: %u", mDynamicParts.size());

	for (std::vector<GfxPart*>::iterator it = parts.begin(); it != parts.end(); ++it)
		(*it)->updateCoordinateFrame(false);
}

// FUNCTION: STUDIO 0x006a4d70
void SceneUpdater::updateDynamicAttachements()
{
	std::vector<GfxAttachment*> attachements;
	attachements.reserve(mDynamicAttachements.size());
	{
		RBX::mutex::scoped_lock lock(mMutex);
		std::copy(mDynamicAttachements.begin(), mDynamicAttachements.end(), std::back_inserter(attachements));
	}

	if (mDynamicAttachements.size())
		FASTLOG1(FLog::GfxClusters, "Dynamic attachments to update: %u", mDynamicAttachements.size());

	for (std::vector<GfxAttachment*>::iterator it = attachements.begin(); it != attachements.end(); ++it)
		(*it)->updateCoordinateFrame(false);
}
}
