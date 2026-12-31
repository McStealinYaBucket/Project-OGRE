// Ogre::RbxSceneUpdater. computeLighting (STUDIO 0x00545610) is not written yet.
#include "RbxSceneUpdater.h"
#include "RbxLightGrid.h"
#include "RbxLightObject.h"
#include "RbxParticleEmitter.h"

#include "Util/Object.h"
#include "V8DataModel/DataModel.h"
#include "V8DataModel/ContentProvider.h"
#include "V8DataModel/Effect.h"
#include "V8DataModel/ForceField.h"
#include "V8DataModel/Humanoid.h"
#include "V8DataModel/Light.h"
#include "V8DataModel/PartInstance.h"
#include "V8DataModel/Accoutrement.h"
#include "V8DataModel/Tool.h"
#include "V8DataModel/TextureContentProvider.h"
#include "Voxel/CellChangeListener.h"
#include "FastLog.h"

#include <OgreSceneManager.h>

#include <algorithm>

LOGGROUP(GfxClusters)
#ifdef OGRE_TARGET_STUDIO
FASTFLAG(VoxelGridInsideMegaCluster)
#endif

namespace FFlag
{
	extern bool RenderNewMegaCluster;
}

namespace RBX
{
	// Stand-ins for classes not written yet.
	class MegaCluster : public GfxPart
	{
	public:
		MegaCluster(Ogre::SceneManager* sceneManager, const boost::shared_ptr<PartInstance>& part);	// STUDIO 0x0057df70
		char m_unk0x00[0x84 - sizeof(GfxPart)];
	};

	RbxParticleEmitter* createParticleEmitter_unk0x005429b0(Ogre::SceneManager* sceneManager);
	GfxPart* createMegaClusterLegacy_unk0x00543180(Ogre::SceneManager* sceneManager, const boost::shared_ptr<PartInstance>& part);
}

namespace RBX
{
	TextureContentProvider* getTextureContentProvider_unk0x0051e320(ContentProvider* contentProvider);

	// STUB: STUDIO 0x0051e320
	TextureContentProvider* getTextureContentProvider_unk0x0051e320(ContentProvider* contentProvider)
	{
		return ServiceProvider::create<TextureContentProvider>(contentProvider);
	}
}

namespace Ogre
{
	// The view's VisualEngine is still the interim one, so its 2013 members are read by offset.
	static inline SceneManager* sceneManagerAt0x1c(VisualEngine* ve)
	{
		return *reinterpret_cast<SceneManager**>(reinterpret_cast<char*>(ve) + 0x1c);
	}
	static inline RBX::LightGrid* lightGridAt0x70(VisualEngine* ve)
	{
		return *reinterpret_cast<RBX::LightGrid**>(reinterpret_cast<char*>(ve) + 0x70);
	}
	template<class T> static inline T* memberAt(VisualEngine* ve, int offset)
	{
		return *reinterpret_cast<T**>(reinterpret_cast<char*>(ve) + offset);
	}

	// STUB: STUDIO 0x00546630
	RBX::Humanoid* getHumanoid(const RBX::PartInstance* part)
	{
		RBX::Instance* parent = const_cast<RBX::Instance*>(part->getParent());
		if (part->getCookie() & 2)
			return RBX::Humanoid::modelIsCharacter(parent);

		if (RBX::Instance::fastDynamicCast<RBX::Accoutrement>(parent) || RBX::Instance::fastDynamicCast<RBX::Tool>(parent))
			return RBX::Humanoid::modelIsCharacter(parent->getParent());

		return NULL;
	}

	// FUNCTION: STUDIO 0x005471f0
	RbxSceneUpdater::RbxSceneUpdater(boost::shared_ptr<RBX::DataModel> dataModel, VisualEngine* visualEngine)
		: RBX::SceneUpdater(dataModel, memberAt<RBX::CRenderSettings>(visualEngine, 0x74),
			memberAt<RBX::FrameRateManager>(visualEngine, 0x8c), memberAt<RBX::RenderStats>(visualEngine, 0x90))
		, mVisualEngine(visualEngine)
		, m_unk0x1ec(15)
		, mOccupancyUpdates(0)
		, m_unk0x208(0)
		, m_unk0x20c(0)
		, mLightingActive(false)
	{
		mSeenFastClusters.reserve(FAST_CLUSTER_PRIORITY_INVALIDATE_BUDGET);
	}

	// FUNCTION: STUDIO 0x00547360
	RbxSceneUpdater::~RbxSceneUpdater()
	{
	}

	// STUB: STUDIO 0x00547470
	void RbxSceneUpdater::bind()
	{
		RBX::SceneUpdater::bind();
		mSpatialGrid.reset(new RBX::SpatialGrid<RBX::FastCluster>(G3D::Vector3(128.f, 64.f, 128.f), 1.5f));
	}

	// FUNCTION: STUDIO 0x00547520
	void RbxSceneUpdater::unbind()
	{
		RBX::SceneUpdater::unbind();

		for (HumanoidClusterMap::iterator it = mHumanoidClusters.begin(); it != mHumanoidClusters.end(); ++it)
			delete it->second;
		mHumanoidClusters.clear();
		mSpatialGrid.reset();
	}

	// STUB: STUDIO 0x00543540
	void RbxSceneUpdater::addMegaCluster(const boost::shared_ptr<RBX::PartInstance>& part)
	{
		RBX::GfxPart* gfxPart;
#ifdef OGRE_TARGET_STUDIO
		if (FFlag::RenderNewMegaCluster && FFlag::VoxelGridInsideMegaCluster)
			gfxPart = new RBX::MegaCluster(sceneManagerAt0x1c(mVisualEngine), part);
		else
#endif
			gfxPart = RBX::createMegaClusterLegacy_unk0x00543180(sceneManagerAt0x1c(mVisualEngine), part);

		queueFullInvalidateMegaCluster(gfxPart);
	}

	// FUNCTION: STUDIO 0x005436d0
	void RbxSceneUpdater::terrainCellChanged(const RBX::Voxel::CellChangeInfo& info)
	{
		// The centre of the 4 stud cell; terrain cells start 1024 cells-of-one-stud below the origin in x and z.
		const G3D::Vector3 corner(
			(float)(info.position.x * 4 - 1024),
			(float)(info.position.y * 4),
			(float)(info.position.z * 4 - 1024));
		const G3D::Vector3 position = corner + G3D::Vector3(2.f, 2.f, 2.f);

		RBX::LightGrid* lightGrid = lightGridAt0x70(mVisualEngine);
		if (lightGrid && mLightingActive)
			lightGrid->invalidatePoint(position, 0xda);
	}

	// STUB: STUDIO 0x00547020
	void RbxSceneUpdater::addFastPart(const boost::shared_ptr<RBX::PartInstance>& part, bool isFW, bool priority)
	{
		if (RBX::Humanoid* humanoid = getHumanoid(part.get()))
		{
			RBX::FastCluster*& cluster = mHumanoidClusters[humanoid];
			if (!cluster)
				cluster = OGRE_NEW RBX::FastCluster(sceneManagerAt0x1c(mVisualEngine), humanoid, NULL,
					RBX::SpatialGridIndex(), false);

			cluster->addPart(part);
			cluster->invalidateEntity();
		}
		else
		{
			const RBX::SpatialGridIndex index = mSpatialGrid->getIndexUnsafe(part.get(), isFW ? 2 : 0);

			RBX::FastCluster*& cluster = mSpatialGrid->requestCluster(index);
			if (!cluster)
				cluster = OGRE_NEW RBX::FastCluster(sceneManagerAt0x1c(mVisualEngine), NULL, mSpatialGrid.get(),
					index, isFW);

			cluster->addPart(part);
			if (priority)
				cluster->priorityInvalidateEntity();
			else
				cluster->invalidateEntity();
		}
	}

	// STUB: STUDIO 0x005466a0
	void RbxSceneUpdater::createAttachement(const boost::shared_ptr<RBX::Instance>& instance)
	{
		SceneManager* sceneManager = sceneManagerAt0x1c(mVisualEngine);

		RBX::PartInstance* part;
		if (RBX::Instance::fastDynamicCast<RBX::ForceField>(instance.get()))
		{
			// A force field on a character surrounds its torso.
			part = RBX::Instance::fastDynamicCast<RBX::PartInstance>(
				instance->getParent()->findFirstChildByName2("Torso", false).get());
		}
		else
		{
			part = RBX::Instance::fastDynamicCast<RBX::PartInstance>(instance->getParent());
		}

		if (dynamic_cast<RBX::Effect*>(instance.get()))
		{
			boost::shared_ptr<RBX::PartInstance> partPtr = shared_from(part);

			if (boost::shared_ptr<RBX::Light> light = boost::dynamic_pointer_cast<RBX::Light>(instance))
			{
				RBX::LightObject* lightObject = new RBX::LightObject(sceneManager);
				lightObject->bind(partPtr, light);
			}
			else if (part)
			{
				RBX::RbxParticleEmitter* emitter = RBX::createParticleEmitter_unk0x005429b0(sceneManager);
				sceneManager->getRootSceneNode()->attachObject(reinterpret_cast<MovableObject*>(emitter));
				emitter->bind(partPtr, instance);
				emitter->invalidateEntity();
			}
		}
	}





































































































































	// STUB: STUDIO 0x00546930
	void RbxSceneUpdater::checkFastClusters()
	{
		mSeenFastClusters.resize(0);

		if (!mFastClusterChecks.empty() || !mFastClusterChecksFW.empty())
			FASTLOG3(FLog::GfxClusters, "Fast clusters to check for break: %u, fw: %u",
				mFastClusterChecks.size(), mFastClusterChecksFW.size(), 0);

		while (!mFastClusterChecks.empty() || !mFastClusterChecksFW.empty())
		{
			RBX::FastCluster* gfxcluster;
			if (!mFastClusterChecksFW.empty())
			{
				gfxcluster = static_cast<RBX::FastCluster*>(*mFastClusterChecksFW.begin());
				RBXASSERT(gfxcluster->isFW());
			}
			else
			{
				RBXASSERT(!mFastClusterChecks.empty());
				gfxcluster = static_cast<RBX::FastCluster*>(*mFastClusterChecks.begin());
			}

			if (mSeenFastClusters.size() >= FAST_CLUSTER_PRIORITY_INVALIDATE_BUDGET)
				break;
			// The last of the budget only goes to a cell already seen this frame.
			if (mSeenFastClusters.size() >= FAST_CLUSTER_PRIORITY_INVALIDATE_BUDGET - 1 &&
				std::find(mSeenFastClusters.begin(), mSeenFastClusters.end(), gfxcluster->getSpatialIndex()) == mSeenFastClusters.end())
				break;

			if (gfxcluster->isFW())
			{

				RBXASSERT(!mFastClusterChecksFW.empty());
				mFastClusterChecksFW.erase(mFastClusterChecksFW.begin());
			}
			else
			{
				RBXASSERT(!mFastClusterChecks.empty());
				mFastClusterChecks.erase(mFastClusterChecks.begin());
			}

			gfxcluster->checkCluster();
		}
		RBXASSERT(mSeenFastClusters.size() <= FAST_CLUSTER_PRIORITY_INVALIDATE_BUDGET);
	}




























































































	// STUB: STUDIO 0x00546c90
	void RbxSceneUpdater::destroyFastCluster(RBX::FastCluster* cluster)
	{
		if (RBX::Humanoid* humanoid = cluster->getHumanoid())
		{
			std::size_t count = mHumanoidClusters.erase(humanoid);





			RBXASSERT(count == 1);
		}
		else
		{
			std::size_t count = mSpatialGrid->removeCluster(cluster->getSpatialIndex());
			RBXASSERT(count == 1);
		}

		delete cluster;
	}
}
