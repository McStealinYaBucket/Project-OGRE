// RBX::FastCluster and FastClusterBinding. Not written yet: the constructor and destructor, updateEntity, checkCluster,
// updateCoordinateFrame, updateClumpGrouping and the mesh generator.
#include "RbxFastCluster.h"

#include "../GfxAdapters/SceneUpdater.h"
#include "GfxBase/Part.h"
#include "GfxBase/RenderStats.h"
#include "V8DataModel/PartInstance.h"
#include "FastLog.h"
#include "V8World/Primitive.h"
#include <boost/functional/hash.hpp>
#include <algorithm>

LOGGROUP(RenderFastCluster)

namespace RBX
{
	inline SceneUpdater* FastCluster::getSceneUpdater()
	{
		return reinterpret_cast<VisualEngine2013*>(*reinterpret_cast<void**>(sceneManager + 0x4740))->getSceneUpdater();
	}

	inline void FastCluster::queueCheck()
	{
		getSceneUpdater()->queueFastClusterCheck(this, isFW());
	}

	// STUB: STUDIO 0x0053c630
	FastClusterBinding::FastClusterBinding(FastCluster* cluster, const boost::shared_ptr<PartInstance>& part)
		: GfxBinding(part)
		, mCluster(cluster)
	{
		bindProperties(part);
		RBXASSERT(part->getGfxPart() == NULL);
		part->setGfxPart(mCluster);
		FASTLOG4(FLog::RenderFastCluster, "FastCluster[%p]: bound part %p to binding %p (%d connections)",
			mCluster, part.get(), this, connections.size());
	}

	// STUB: STUDIO 0x005333d0
	void FastClusterBinding::unbind()
	{
		FASTLOG4(FLog::RenderFastCluster, "FastCluster[%p]: unbind part %p from binding %p (%d connections)",
			mCluster, partInstance.get(), this, connections.size());

		RBXASSERT(partInstance->getGfxPart() == mCluster || partInstance->getGfxPart() == NULL);
		GfxBinding::unbind();
	}

	// FUNCTION: STUDIO 0x005331d0
	void FastClusterBinding::invalidateEntity()
	{
		FASTLOG3(FLog::RenderFastCluster, "FastCluster[%p]: part %p with binding %p requests invalidateEntity",
			mCluster, partInstance.get(), this);
		mCluster->invalidateEntity();
	}

	// STUB: STUDIO 0x00533210
	void FastClusterBinding::onCoordinateFrameChanged()
	{
		if (mCluster->fw)
		{
			FASTLOG3(FLog::RenderFastCluster, "FastCluster[%p]: part %p with binding %p requests coordinate frame change",
				mCluster, partInstance.get(), this);
			mCluster->invalidateEntity();
			if (mCluster->spatialGrid)
				mCluster->queueCheck();
			mCluster->dirty = true;
		}
	}

	// STUB: STUDIO 0x005332a0
	void FastClusterBinding::onSizeChanged()
	{
		FASTLOG3(FLog::RenderFastCluster, "FastCluster[%p]: part %p with binding %p requests size change",
			mCluster, partInstance.get(), this);
		mCluster->invalidateEntity();
		if (mCluster->spatialGrid)
			mCluster->queueCheck();
		mCluster->dirty = true;
	}

	// FUNCTION: STUDIO 0x00533330
	void FastClusterBinding::onTransparencyChanged()
	{
		FASTLOG3(FLog::RenderFastCluster, "FastCluster[%p]: part %p with binding %p requests transparency change",
			mCluster, partInstance.get(), this);
		mCluster->invalidateEntity();
		mCluster->dirty = true;
	}

	// FUNCTION: STUDIO 0x00533380
	void FastClusterBinding::onSpecialShapeChanged()
	{
		FASTLOG3(FLog::RenderFastCluster, "FastCluster[%p]: part %p with binding %p requests special shape change",
			mCluster, partInstance.get(), this);
		mCluster->invalidateEntity();
		mCluster->dirty = true;
	}

	// FUNCTION: STUDIO 0x00533470
	ClusterStats& FastCluster::getStats()
	{
		RenderStats* stats = *reinterpret_cast<RenderStats**>(*reinterpret_cast<char**>(sceneManager + 0x4740) + 0x90);
		if (humanoid)
			return stats->clusterFastHumanoid;
		return fw ? stats->clusterFastFW : stats->clusterFast;
	}

	// STUB: STUDIO 0x00531be0
	void FastCluster::invalidateEntity()
	{
		FASTLOG1(FLog::RenderFastCluster, "FastCluster[%p]: invalidateEntity", this);
		if (!invalidated)
		{
			invalidated = true;
			getSceneUpdater()->queueInvalidateFastCluster(this);
		}
	}

	// STUB: STUDIO 0x00531c40
	void FastCluster::priorityInvalidateEntity()
	{
		FASTLOG1(FLog::RenderFastCluster, "FastCluster[%p]: priorityInvalidateEntity", this);
		invalidated = true;
		getSceneUpdater()->queuePriorityInvalidateFastCluster(this);
	}

	// STUB: STUDIO 0x005334b0
	void FastCluster::onSleepingChanged(bool sleeping, PartInstance* part)
	{
		if (!spatialGrid)
			return;

		if ((fw && !sleeping) || (!fw && sleeping))
		{
			const bool newFw = isFastWeld_unk0x006a1090(part);
			if (newFw != fw)
			{
				FASTLOG4(FLog::RenderFastCluster, "FastCluster[%p]: part %p, sleeping %d (fw %d -> %d)",
					this, part, sleeping, fw);
				updateSleepingGroup();
			}
		}
	}

	// STUB: STUDIO 0x00533530
	void FastCluster::onClumpChanged(PartInstance* part)
	{
		if (spatialGrid)
			queueCheck();
		if (!fw)
			invalidateEntity();
	}

	// FUNCTION: STUDIO 0x00533580
	unsigned int FastCluster::getPartCount()
	{
		return parts.size();
	}

	// FUNCTION: STUDIO 0x0053c730
	void FastCluster::addPart(const boost::shared_ptr<PartInstance>& part)
	{
		FASTLOG3(FLog::RenderFastCluster, "FastCluster[%p]: addPart %p (part count was %d)", this, part.get(), parts.size());
		if (FLog::RenderFastCluster)
			FASTLOGS(FLog::RenderFastCluster, "FastCluster part: %s", part->getFullName().c_str());

		Binding entry;
		entry.part = part.get();
		entry.binding = new FastClusterBinding(this, part);
		parts.push_back(entry);

		++getStats().parts;
		dirty = true;
	}

	// STUB: STUDIO 0x0053b460
	void FastCluster::checkBindings()
	{
		SceneUpdater* updater = getSceneUpdater();

		for (size_t i = 0; i < parts.size(); ++i)
		{
			Binding& entry = parts[i];

			if (!entry.binding->isBound())
			{
				FASTLOG2(FLog::RenderFastCluster, "FastCluster[%p]: part %p is no longer in workspace", this, entry.part);
				delete entry.binding;
				entry.binding = NULL;
			}
			else
			{
				Humanoid* partHumanoid = Ogre::getHumanoid(entry.part);
				if (partHumanoid != humanoid)
				{
					FASTLOG4(FLog::RenderFastCluster, "FastCluster[%p]: part %p changed humanoid from %p to %p",
						this, entry.part, humanoid, partHumanoid);
					boost::shared_ptr<PartInstance> part = shared_from(entry.part);
					entry.binding->unbind();
					delete entry.binding;
					entry.binding = NULL;
					updater->queuePartToCreate(part);
				}
			}

			if (!entry.binding)
			{
				--getStats().parts;
				dirty = true;
			}
		}

		std::vector<Binding>::iterator end = parts.begin();
		for (std::vector<Binding>::iterator it = parts.begin(); it != parts.end(); ++it)
			if (it->binding)
				*end++ = *it;
		parts.erase(end, parts.end());
	}

	// STUB: STUDIO 0x0053b750
	void FastCluster::unbind()
	{
		FASTLOG3(FLog::RenderFastCluster, "FastCluster[%p]: unbind (%d parts, %d own connections)",
			this, parts.size(), connections.size());

		GfxBinding::unbind();

		getStats().parts -= parts.size();

		for (size_t i = 0; i < parts.size(); ++i)
		{
			parts[i].binding->unbind();
			delete parts[i].binding;
		}

		geometry.clear();
		parts.clear();
	}

	// FUNCTION: STUDIO 0x008bb9d0
	SceneUpdater* VisualEngine2013::getSceneUpdater()
	{
		return *reinterpret_cast<SceneUpdater**>(reinterpret_cast<char*>(this) + 0x60);
	}

	// Ogre::SceneNode's first virtuals in the 2013 Ogre; nothing of Roblox's is in them.
	SceneNode2013::~SceneNode2013() {}
	void SceneNode2013::m_unkVirtual0() {}
	void SceneNode2013::m_unkVirtual1() {}
	void SceneNode2013::m_unkVirtual2() {}
	void SceneNode2013::m_unkVirtual3() {}
	void SceneNode2013::m_unkVirtual4() {}

	// STUB: STUDIO 0x006a1090
	bool isFastWeld_unk0x006a1090(PartInstance* part)
	{
		const char* primitive = *reinterpret_cast<const char* const*>(reinterpret_cast<const char*>(part) + 0xb8);
		return primitive[0x115] || !*(reinterpret_cast<const char*>(part) + 0x70);
	}

	// FUNCTION: STUDIO 0x005439b0
	std::size_t hash_value(const SpatialGridIndex& index)
	{
		std::size_t seed = 0;
		boost::hash_combine(seed, index.position.x);
		boost::hash_combine(seed, index.position.y);
		boost::hash_combine(seed, index.position.z);
		boost::hash_combine(seed, index.flags);
		return seed;
	}

	bool operator==(const SpatialGridIndex& a, const SpatialGridIndex& b)
	{
		return a.position.x == b.position.x && a.position.y == b.position.y && a.position.z == b.position.z &&
			a.flags == b.flags;
	}

	// STUB: STUDIO 0x005335b0
	template<class Cluster>
	SpatialGridIndex SpatialGrid<Cluster>::getIndexUnsafe(const PartInstance* part, unsigned int flags) const
	{
		const Primitive* primitive = *reinterpret_cast<Primitive* const*>(reinterpret_cast<const char*>(part) + 0xb8);
		const G3D::Vector3& position = primitive->getCoordinateFrame().translation;
		const G3D::Vector3 size = primitive->getSize();

		const G3D::Vector3 cell = position * inverseCellSize;

		SpatialGridIndex result;
		result.position.x = static_cast<short>(static_cast<int>(cell.x < 0 ? cell.x - 1.0f : cell.x));
		result.position.y = static_cast<short>(static_cast<int>(cell.y < 0 ? cell.y - 1.0f : cell.y));
		result.position.z = static_cast<short>(static_cast<int>(cell.z < 0 ? cell.z - 1.0f : cell.z));

		const bool large = !(size.x < largeSize.x && size.y < largeSize.y && size.z < largeSize.z);
		result.flags = static_cast<unsigned short>(static_cast<unsigned int>(large) | flags);
		return result;
	}

	template SpatialGridIndex SpatialGrid<FastCluster>::getIndexUnsafe(const PartInstance*, unsigned int) const;

	// STUB: STUDIO 0x00531d40
	void FastCluster::updateSleepingGroup()
	{
		if (spatialGrid)
			getSceneUpdater()->queueFastClusterCheck(this, fw);
	}

	namespace
	{
		// The 2013 updater (RbxSceneUpdater, STUDIO 0x00544700) lets four cells a frame break up: its vector at +0x1dc
		// holds the ones it has seen.
		bool checkAddSpatialIndex(SceneUpdater* updater, const SpatialGridIndex& index)
		{
			std::vector<SpatialGridIndex>& seen =
				*reinterpret_cast<std::vector<SpatialGridIndex>*>(reinterpret_cast<char*>(updater) + 0x1dc);

			if (std::find(seen.begin(), seen.end(), index) != seen.end())
				return true;

			if (seen.size() >= 4)
				return false;

			seen.push_back(index);
			return true;
		}

	}

	// STUB: STUDIO 0x0053c870
	void FastCluster::checkCluster()
	{
		if (!spatialGrid)
			return;

		FASTLOG5(FLog::RenderFastCluster, "FastCluster[%p]: checking cluster (spatial index %dx%dx%d-%u)",
			this, spatialIndex.position.x, spatialIndex.position.y, spatialIndex.position.z, spatialIndex.flags);

		SceneUpdater* updater = getSceneUpdater();
		bool selfInvalidate = false;

		for (size_t i = 0; i < parts.size(); ++i)
		{
			Binding& entry = parts[i];

			if (!entry.binding->isBound())
				continue;

			const SpatialGridIndex index = spatialGrid->getIndexUnsafe(entry.part, isFastWeld_unk0x006a1090(entry.part) ? 2 : 0);
			if (index == spatialIndex)
				continue;

			if (!selfInvalidate)
			{
				const bool result = checkAddSpatialIndex(updater, spatialIndex);
				RBXASSERT(result);
				priorityInvalidateEntity();
			}

			if (checkAddSpatialIndex(updater, index))
			{
				if (index.flags != spatialIndex.flags)
					FASTLOG4(FLog::RenderFastCluster, "FastCluster[%p]: part %p changed FW status from %d to %d",
						this, entry.part, spatialIndex.flags, index.flags);
				else
					FASTLOG5(FLog::RenderFastCluster, "FastCluster[%p]: part %p changed spatial index to %dx%dx%d",
						this, entry.part, index.position.x, index.position.y, index.position.x);

				boost::shared_ptr<PartInstance> part = shared_from(entry.part);
				entry.binding->unbind();
				delete entry.binding;
				entry.binding = NULL;
				getSceneUpdater()->queuePartToCreate(part);

				--getStats().parts;
				selfInvalidate = true;
				dirty = true;
			}
			else
			{
				RBXASSERT(selfInvalidate == true);
				if (spatialGrid)
					getSceneUpdater()->queueFastClusterCheck(this, fw);
				break;
			}
		}

		if (selfInvalidate)
		{
			std::vector<Binding>::iterator end = parts.begin();
			for (std::vector<Binding>::iterator it = parts.begin(); it != parts.end(); ++it)
				if (it->binding)
					*end++ = *it;
			parts.erase(end, parts.end());
		}
	}
}
