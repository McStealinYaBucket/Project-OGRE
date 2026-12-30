// RBX::FastCluster and the spatial grid that owns the static ones. Declarations only so far: what the 2013 scene
// updater (STUDIO 0x00543540..0x00547520) calls. RbxFastCluster.cpp is not written yet.
#pragma once

#include <OgreMemoryAllocatorConfig.h>
#include <OgreMemoryNedPooling.h>
#include <OgrePrerequisites.h>

#include "GfxBase/GfxPart.h"
#include "Util/Vector3int32.h"

#include "rbx/memory.h"

#include <boost/pool/pool_alloc.hpp>
#include <vector>
#include <boost/unordered_map.hpp>
#include <boost/shared_ptr.hpp>

namespace Ogre
{
	class RbxSceneUpdater;
}

namespace RBX
{
	class Humanoid;
	class PartInstance;
	class FastCluster;

	// Whether the part belongs in a FW cluster (STUDIO 0x006a1090).
	bool isFastWeld_unk0x006a1090(PartInstance* part);

	// Which cell of the grid a static cluster covers. 8 bytes.
	struct SpatialGridIndex
	{
		G3D::Vector3int16 position;		// 0x00
		unsigned short flags;			// 0x06: 1 for parts too big for one cell, 2 for FW clusters
	};
	std::size_t hash_value(const SpatialGridIndex& index);
	bool operator==(const SpatialGridIndex& a, const SpatialGridIndex& b);

	// Ties one part to the cluster that draws it. SIZE 0x24
	class FastClusterBinding : public GfxBinding, public Allocator<FastClusterBinding>
	{
	public:
		FastClusterBinding(FastCluster* cluster, const boost::shared_ptr<PartInstance>& part);

		/*override*/ void invalidateEntity();
		/*override*/ void onCoordinateFrameChanged();
		/*override*/ void onSizeChanged();
		/*override*/ void onTransparencyChanged();
		/*override*/ void onSpecialShapeChanged();
		/*override*/ void unbind();

	private:
		FastCluster* mCluster;				// 0x20
	};

	// A hash of cells, each holding one Cluster (STUDIO 0x00546f20 constructs it). SIZE 0x30
	template<class Cluster>
	class SpatialGrid
	{
	public:
		typedef boost::unordered_map<SpatialGridIndex, Cluster*, boost::hash<SpatialGridIndex>,
			std::equal_to<SpatialGridIndex>, boost::fast_pool_allocator<std::pair<const SpatialGridIndex, Cluster*> > > Map;

		SpatialGrid(const G3D::Vector3& cellSize, float largeRatio)
			: inverseCellSize(G3D::Vector3::one() / cellSize)
			, largeSize(cellSize * largeRatio)
		{
		}

		// STUDIO 0x00546d60: the grid owns its clusters.
		~SpatialGrid()
		{
			for (typename Map::iterator it = map.begin(); it != map.end(); ++it)
				delete it->second;
		}

		SpatialGridIndex getIndexUnsafe(const PartInstance* part, unsigned int flags) const;	// STUDIO 0x005335b0
		Cluster*& requestCluster(const SpatialGridIndex& index) { return map[index]; }
		std::size_t removeCluster(const SpatialGridIndex& index) { return map.erase(index); }

		Map map;							// 0x00
		G3D::Vector3 inverseCellSize;		// 0x18
		G3D::Vector3 largeSize;				// 0x24
	};

	class FastClusterBinding;
	class SceneUpdater;
	struct ClusterStats;

	// The view's 2013 VisualEngine, kept by the cluster's scene manager at +0x4740.
	class VisualEngine2013
	{
	public:
		SceneUpdater* getSceneUpdater();	// STUDIO 0x008bb9d0
	};

	// The Ogre::SceneNode base of 2013's clusters and emitters, 0x19c bytes with the destructor in slot 5. Stands in
	// for Ogre::SceneNode, which is larger in the Ogre build used here (0x1c4).
	class SceneNode2013 : public Ogre::NodeAlloc
	{
	public:
		virtual void m_unkVirtual0();
		virtual void m_unkVirtual1();
		virtual void m_unkVirtual2();
		virtual void m_unkVirtual3();
		virtual void m_unkVirtual4();
		virtual ~SceneNode2013();

		char m_unk0x004[0x148 - 4];
		char* sceneManager;					// 0x148 (SceneNode::mCreator)
		char m_unk0x14c[0x19c - 0x14c];
	};

	// SIZE 0x240. A scene node with its GfxPart at +0x19c.
	class FastCluster : public SceneNode2013, public GfxPart
	{
	public:
		FastCluster(Ogre::SceneManager* sceneManager, Humanoid* humanoid, SpatialGrid<FastCluster>* spatialGrid,
			const SpatialGridIndex& spatialIndex, bool fw);
		~FastCluster();

		void addPart(const boost::shared_ptr<PartInstance>& part);
		void priorityInvalidateEntity();
		void checkCluster();

		/*override*/ void invalidateEntity();
		/*override*/ void updateEntity(bool assetsUpdated);
		/*override*/ void unbind();
		/*override*/ unsigned int getPartCount();
		/*override*/ void onSleepingChanged(bool sleeping, PartInstance* part);
		/*override*/ void onClumpChanged(PartInstance* part);

		void checkBindings();
		void queueCheck();					// asks the updater to see whether it should break up

		bool isFW() const { return fw; }
		Humanoid* getHumanoid() const { return humanoid; }
		const SpatialGridIndex& getSpatialIndex() const { return spatialIndex; }

	private:
		friend class FastClusterBinding;

		// One batch of geometry. 0x64 bytes.
		struct Geometry
		{
			char m_unk0x00[0x20];
			void* data;						// 0x20, from Ogre's pool
			char m_unk0x24[0x64 - 0x24];

			~Geometry()
			{
				if (data)
					Ogre::NedPoolingImpl::deallocBytes(data);
			}
		};
		struct Binding
		{
			PartInstance* part;
			FastClusterBinding* binding;
		};

		SceneUpdater* getSceneUpdater();
		ClusterStats& getStats();
		void updateSleepingGroup();			// STUDIO 0x00531d40

		char m_unk0x1b0[0x1f8 - 0x19c - sizeof(GfxPart)];
		std::vector<Geometry> geometry;		// 0x1f8
		std::vector<Binding> parts;			// 0x208
		char m_unk0x218[0x22c - 0x218];
		Humanoid* humanoid;					// 0x22c
		SpatialGrid<FastCluster>* spatialGrid;	// 0x230
		SpatialGridIndex spatialIndex;		// 0x234
		bool fw;							// 0x23c
		bool invalidated;					// 0x23d: queued for updateEntity
		bool dirty;							// 0x23e
		char m_unk0x23f;
	};
}

namespace Ogre
{
	// The humanoid whose cluster draws the part, if any (STUDIO 0x00546630).
	RBX::Humanoid* getHumanoid(const RBX::PartInstance* part);
}
