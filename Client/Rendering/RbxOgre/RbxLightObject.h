// RBX::LightObject: the renderer's side of a PointLight or SpotLight (RTTI vftables 0x00bc86fc and 0x00bc8734).
#pragma once

#include "RbxCullableSceneNode.h"

#include "Util/G3DCore.h"
#include "V8Tree/Instance.h"

#include <boost/scoped_array.hpp>
#include <boost/scoped_ptr.hpp>
#include <boost/shared_ptr.hpp>

namespace RBX
{
	class Light;
	class PartInstance;

	// SIZE 0x23c
	class LightObject : public Ogre::RbxCullableSceneNode
	{
	public:
		LightObject(Ogre::SceneManager* sceneManager);
		~LightObject();

		void bind(const boost::shared_ptr<PartInstance>& part, const boost::shared_ptr<Light>& light);

		/*override*/ void invalidateEntity();
		/*override*/ void updateEntity(bool assetsUpdated);
		/*override*/ void unbind();

	private:
		// The light's four shadow projection maps, size by size.
		struct ShadowData
		{
			unsigned int size;
			boost::scoped_array<unsigned char> maps[4];

			ShadowData() : size(0) {}
		};

		void onCombinedSignal(Instance::CombinedSignalType type, const Instance::ICombinedSignalData* data);
		void onSleepingChangedEx(bool sleeping);
		void onAncestorChangedEx();

		SceneUpdater* getSceneUpdater();

		boost::shared_ptr<PartInstance> mPart;			// 0x1e8
		boost::shared_ptr<Light> mLight;				// 0x1f0
		boost::scoped_ptr<ShadowData> mShadowData;		// 0x1f8
		CoordinateFrame mFrame;							// 0x1fc
		G3D::Vector3 m_unk0x22c;
		bool mDirty;									// 0x238: queued for updateEntity
	};

	void resizeShadowProjection(boost::scoped_array<unsigned char>& map, unsigned int oldSize, unsigned int newSize);
}
