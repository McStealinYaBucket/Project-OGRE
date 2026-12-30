// RBX::SceneUpdater, the engine-independent half of the 2013 scene updater (STUDIO vftable 0x00be0278): it keeps
// the queues of parts, clusters, attachments and terrain chunks that changed, and drains them once a frame.
// Ogre::RbxSceneUpdater derives it and supplies the pure virtuals. Layout from the constructor (STUDIO 0x006a6520),
// SIZE 0x1c8.
#pragma once

#include "rbx/threadsafe.h"
#include "rbx/signal.h"
#include "Util/ContentId.h"
#include "Util/SpatialRegion.h"
#include "Voxel/CellChangeListener.h"
#include "RbxG3D/Frustum.h"

#include <boost/unordered_map.hpp>
#include <boost/unordered_set.hpp>
#include <boost/pool/pool_alloc.hpp>
#include <boost/shared_ptr.hpp>
#include <boost/weak_ptr.hpp>
#include <map>
#include <vector>

namespace RBX
{
	class CRenderSettings;
	class ContentProvider;
	class DataModel;
	class FrameRateManager;
	class GfxAttachment;
	class GfxPart;
	class Instance;
	class MegaClusterInstance;
	class PartInstance;
	class RenderStats;

	// SIZE 0x1c8
	class SceneUpdater : public Voxel::CellChangeListener
	{
	public:
		SceneUpdater(boost::shared_ptr<DataModel> dataModel, CRenderSettings* settings,
			FrameRateManager* frameRateManager, RenderStats* renderStats);
		~SceneUpdater();

		virtual void bind();
		virtual void unbind();
		virtual void addMegaCluster(const boost::shared_ptr<PartInstance>& part) = 0;
		virtual void addFastPart(const boost::shared_ptr<PartInstance>& part, bool isFW, bool priority) = 0;
		virtual void createAttachement(const boost::shared_ptr<Instance>& instance) = 0;
		virtual void checkFastClusters() {}
		virtual void computeLighting(bool bulkExecution) {}

		void update(unsigned long frameNumber, const Frustum& frustum);

		void queuePartToCreate(const boost::shared_ptr<PartInstance>& part);
		void queueAttachementToCreate(const boost::shared_ptr<Instance>& instance);
		void queueChunkInvalidateMegaCluster(GfxPart* part, const SpatialRegion::Id& pos, bool isWaterChunk);
		void queueFullInvalidateMegaCluster(GfxPart* part);
		void queueInvalidatePart(GfxPart* part);
		void queueInvalidateFastCluster(GfxPart* part);
		void queuePriorityInvalidateFastCluster(GfxPart* part);
		void queueFastClusterCheck(GfxPart* part, bool isFW);
		void queueInvalidateAttachement(GfxAttachment* attachement);
		void notifyAwake(GfxPart* part);
		void notifySleeping(GfxPart* part);
		void notifyAwake(GfxAttachment* attachement);		// STUDIO 0x006a46c0
		void notifySleeping(GfxAttachment* attachement);	// STUDIO 0x006a3080
		void notifyWaitingForAssets(GfxPart* part, const std::vector<ContentId>& ids);
		void removeMegaClusters();
		// Drops a part that is about to be destroyed from every queue (STUDIO 0x006a5c20).
		void notifyDestroyed(GfxPart* part);
		rbx::signal<void()>& getUnbindSignal() { return mUnbindSignal; }

	protected:
		typedef boost::unordered_set<GfxPart*, boost::hash<GfxPart*>, std::equal_to<GfxPart*>,
			boost::fast_pool_allocator<GfxPart*> > PartSet;
		typedef boost::unordered_set<GfxAttachment*> AttachementSet;
		typedef boost::unordered_map<PartInstance*, boost::weak_ptr<PartInstance> > PartMap;
		typedef boost::unordered_map<Instance*, boost::weak_ptr<Instance> > InstanceMap;

		struct ChunkInvalidation
		{
			GfxPart* part;
			SpatialRegion::Id pos;
			bool isWaterChunk;
		};
		typedef std::vector<ChunkInvalidation> ChunkList;

		void onWorkspaceDescendantAdded(boost::shared_ptr<Instance> descendant);
		void processPendingParts(bool priority);
		void processPendingMegaClusters();
		void processPendingAttachements();
		void updateMegaClusters();
		void updateAllInvalidParts(bool bulkExecution);
		void updateWaitingParts();
		void updateAllInvalidAttachements(bool bulkExecution);
		void updateInvalidatedFastClusters(bool bulkExecution);
		void updateDynamicParts();
		void updateDynamicAttachements();

		static void moveChunks(unsigned int limit, ChunkList& from, ChunkList& to);

		RBX::mutex mMutex;												// 0x004
		CRenderSettings* mSettings;										// 0x01c
		std::vector<rbx::signals::connection> mConnections;				// 0x020
		boost::shared_ptr<DataModel> mDataModel;						// 0x030
		RenderStats* mRenderStats;										// 0x038
		FrameRateManager* mFrameRateManager;							// 0x03c
		unsigned long mFrameNumber;										// 0x040
		Frustum mFrustum;												// 0x044
		rbx::signal<void()> mUnbindSignal;								// 0x054
		rbx::signals::scoped_connection mDescendantAddedConnection;		// 0x058
		PartSet mFastClusterChecks;										// 0x05c
		PartSet mFastClusterChecksFW;									// 0x074
		PartSet mDynamicParts;											// 0x08c
		PartSet mInvalidatedParts;										// 0x0a4
		PartSet mInvalidatedFastClusters;								// 0x0bc
		PartSet mPriorityInvalidatedFastClusters;						// 0x0d4
		PartMap mAddedParts;											// 0x0ec
		PartMap mAddedMegaClusters;										// 0x104
		std::vector<boost::weak_ptr<MegaClusterInstance> > mMegaClusters;	// 0x11c
		PartSet mFullInvalidatedClusters;								// 0x12c
		ChunkList mNearChunks;											// 0x144
		ChunkList mMiddleChunks;										// 0x154
		ChunkList mFarChunks;											// 0x164
		InstanceMap mAddedAttachements;									// 0x174
		AttachementSet mDynamicAttachements;							// 0x18c
		AttachementSet mInvalidatedAttachements;						// 0x1a4
		std::multimap<GfxPart*, ContentId> mWaitingParts;				// 0x1bc
	};
}
