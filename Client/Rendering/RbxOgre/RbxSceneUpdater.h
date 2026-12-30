// Ogre::RbxSceneUpdater (STUDIO vftable 0x00bbdd6c): the Ogre side of RBX::SceneUpdater. It puts parts into
// FastClusters (one per humanoid, the rest by cell of a spatial grid), and keeps the light grid up to date.
// Not used by the view yet: InterimSceneUpdater draws until FastCluster and its mesh generator are written.
#pragma once

#include "../GfxAdapters/SceneUpdater.h"
#include "RbxFastCluster.h"

#include <boost/circular_buffer.hpp>
#include <boost/scoped_ptr.hpp>
#include <map>
#include <vector>

namespace Ogre
{
	class VisualEngine;

	class RbxSceneUpdater : public RBX::SceneUpdater
	{
	public:
		RbxSceneUpdater(boost::shared_ptr<RBX::DataModel> dataModel, VisualEngine* visualEngine);
		~RbxSceneUpdater();

		/*override*/ void terrainCellChanged(const RBX::Voxel::CellChangeInfo& info);
		/*override*/ void bind();
		/*override*/ void unbind();
		/*override*/ void addMegaCluster(const boost::shared_ptr<RBX::PartInstance>& part);
		/*override*/ void addFastPart(const boost::shared_ptr<RBX::PartInstance>& part, bool isFW, bool priority);
		/*override*/ void createAttachement(const boost::shared_ptr<RBX::Instance>& instance);
		/*override*/ void checkFastClusters();
		/*override*/ void computeLighting(bool bulkExecution);

		void destroyFastCluster(RBX::FastCluster* cluster);

	private:
		static const unsigned int FAST_CLUSTER_PRIORITY_INVALIDATE_BUDGET = 4;

		typedef std::map<RBX::Humanoid*, RBX::FastCluster*> HumanoidClusterMap;

		VisualEngine* mVisualEngine;											// 0x1c8
		HumanoidClusterMap mHumanoidClusters;									// 0x1cc
		boost::scoped_ptr<RBX::SpatialGrid<RBX::FastCluster> > mSpatialGrid;	// 0x1d8
		std::vector<RBX::SpatialGridIndex> mSeenFastClusters;					// 0x1dc
		boost::circular_buffer<double> m_unk0x1ec;								// 0x1ec, 15 entries
		unsigned int mOccupancyUpdates;											// 0x204
		unsigned int m_unk0x208;
		unsigned int m_unk0x20c;
		bool mLightingActive;													// 0x210
	};
}
