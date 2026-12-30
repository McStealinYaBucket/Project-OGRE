#pragma once

#include <Ogre.h>
#include <map>

namespace RBX
{
	class DataModel;
	class Instance;
	class PartInstance;
}

namespace Ogre
{
	class VisualEngine;

	// Interim. The 2013 renderer batches parts into FastClusters with generated materials (RbxFastCluster.cpp,
	// RbxMaterialGenerator.cpp and SceneUpdater.cpp, none written yet). Until then this keeps one entity a part, drawn from a
	// shared unit mesh in the part's own colour, so a place can be seen.
	class InterimSceneUpdater
	{
	public:
		InterimSceneUpdater(VisualEngine* visualEngine, RBX::DataModel* dataModel);
		~InterimSceneUpdater();

		// Matches the scene to the workspace. The caller holds the data model.
		void update();

		size_t getPartCount() const { return mParts.size(); }

	private:
		struct PartEntry
		{
			SceneNode* node;
			Entity* entity;
			int shape;
			unsigned int color;		// RGBA
			unsigned int frame;		// the update that last saw the part
		};
		typedef std::map<RBX::PartInstance*, PartEntry> PartMap;

		void updateLighting();
		void updateCamera();
		void visit(RBX::Instance* instance);
		void updatePart(RBX::PartInstance* part);
		void createEntity(PartEntry& entry, int shape);
		void destroyEntity(PartEntry& entry);

		VisualEngine* mVisualEngine;
		RBX::DataModel* mDataModel;
		SceneManager* mSceneManager;
		Light* mSun;
		PartMap mParts;
		unsigned int mFrame;
		unsigned int mEntityCount;
	};
}
