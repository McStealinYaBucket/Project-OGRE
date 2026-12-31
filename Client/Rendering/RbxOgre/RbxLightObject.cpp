// RBX::LightObject (Client\Rendering\RbxOgre\RbxLightObject.cpp by its assert strings). Not written yet:
// updateCoordinateFrame (STUDIO 0x005b4070) and the shadow map code.
#include "RbxLightObject.h"

#include "../GfxAdapters/SceneUpdater.h"
#include "V8DataModel/Light.h"
#include "V8DataModel/PartInstance.h"
#include "util/standardout.h"
#include "FastLog.h"

#include <OgreSceneNode.h>
#include <boost/bind.hpp>
#include <math.h>
#include <stdio.h>

namespace FFlag
{
	extern bool RenderLightGridShadows;
	extern bool RenderNoDMLock;
}

namespace RBX
{
	static int sLightNodeCounter;

	// 2013 offsets the tree's classes do not have yet.
	static inline bool getShadowsAt0x65(const Light* light)
	{
		return *(reinterpret_cast<const bool*>(light) + 0x65);
	}

	inline SceneUpdater* LightObject::getSceneUpdater()
	{
		return reinterpret_cast<VisualEngine2013*>(*reinterpret_cast<void**>(sceneManager + 0x4740))->getSceneUpdater();
	}































	// STUB: STUDIO 0x005b3a60
	static float getRange(Light* light)
	{
		if (PointLight* pointLight = Instance::fastDynamicCast<PointLight>(light))
			return pointLight->getRange();
		if (SpotLight* spotLight = Instance::fastDynamicCast<SpotLight>(light))
			return spotLight->getRange();


















		RBXASSERT(false);
		return 0.f;
	}

	// FUNCTION: STUDIO 0x005b3470
	LightObject::LightObject(Ogre::SceneManager* sceneManager_)
		: Ogre::RbxCullableSceneNode(sceneManager_, format("lightnode%d", sLightNodeCounter++))
		, m_unk0x22c(0.f, 0.f, 0.f)
		, mDirty(false)
	{
		setKind_unk0x1dc(2);
	}

	// STUB: STUDIO 0x005b3550
	LightObject::~LightObject()
	{
		Ogre::Node* node = reinterpret_cast<Ogre::Node*>(this);
		if (node->getParent())
			node->getParent()->removeChild(node);

		getSceneUpdater()->notifyDestroyed(this);
	}

	// STUB: STUDIO 0x005b2c10
	void LightObject::invalidateEntity()
	{
		if (!mDirty)
		{
			mDirty = true;
			getSceneUpdater()->queueInvalidatePart(this);
		}
	}

	// FUNCTION: STUDIO 0x005b33d0
	void LightObject::unbind()
	{
		GfxBinding::unbind();
		mPart.reset();
		mLight.reset();
	}

	// FUNCTION: STUDIO 0x005b3e10
	void LightObject::onCombinedSignal(Instance::CombinedSignalType type, const Instance::ICombinedSignalData* data)
	{
		switch (type)
		{
		case Instance::PROPERTY_CHANGED:
			invalidateEntity();
			break;
		case Instance::ANCESTRY_CHANGED:
			onAncestorChangedEx();
			break;
		}
	}

	// STUB: STUDIO 0x005b3860
	void LightObject::onSleepingChangedEx(bool sleeping)
	{
		if (sleeping)
		{
			void* visualEngine = *reinterpret_cast<void**>(sceneManager + 0x4740);
			getSceneUpdater()->notifySleeping(this);
			if (!FFlag::RenderNoDMLock)
			{
				// The data model the view draws is locked while the frame is read.
				boost::recursive_mutex& mutex = *reinterpret_cast<boost::recursive_mutex*>(
					*reinterpret_cast<char**>(static_cast<char*>(visualEngine) + 0x14) + 0x10);
				boost::unique_lock<boost::recursive_mutex> lock(mutex);
				updateCoordinateFrame(true);
			}
		}
		else
		{
			getSceneUpdater()->notifyAwake(this);
		}
	}

	// FUNCTION: STUDIO 0x005b3ae0
	void LightObject::onAncestorChangedEx()
	{
		boost::shared_ptr<Light> light = mLight;

		if (!GfxBinding::isInWorkspace(light.get()))
		{
			zombify();
		}
		else
		{
			unbind();
			boost::shared_ptr<PartInstance> part =
				shared_from(Instance::fastDynamicCast<PartInstance>(light->getParent()));
			bind(part, light);
		}
	}












































































	// STUB: STUDIO 0x005b3e40
	void LightObject::bind(const boost::shared_ptr<PartInstance>& part, const boost::shared_ptr<Light>& light)
	{
		RBXASSERT(!mPart && !mLight);
		RBXASSERT(light);

		mPart = part;
		mLight = light;

		connections.push_back(getSceneUpdater()->getUnbindSignal().connect(boost::bind(&LightObject::zombify, this)));
		connections.push_back(light->combinedSignal.connect(boost::bind(&LightObject::onCombinedSignal, this, _1, _2)));
		if (part)
		{
			connections.push_back(part->onDemandWrite()->sleepingChangedSignal.connect(
				boost::bind(&LightObject::onSleepingChangedEx, this, _1)));
			onSleepingChangedEx(*reinterpret_cast<void**>(reinterpret_cast<char*>(part.get()) + 0x70) == NULL);
		}

		invalidateEntity();
	}































	// STUB: STUDIO 0x005b3260
	void resizeShadowProjection(boost::scoped_array<unsigned char>& map, unsigned int oldSize, unsigned int newSize)
	{
		RBXASSERT(newSize > 0);
		RBXASSERT(newSize % 2 == 1);

		unsigned char* result = new unsigned char[newSize * newSize];
		memset(result, 0, newSize * newSize);

		if (oldSize)
		{
			// The centres line up.
			const unsigned int sharedSize = std::min(oldSize, newSize);
			RBXASSERT(sharedSize % 2 == 1);

			const unsigned int oldOffset = (oldSize - sharedSize) / 2;
			const unsigned int newOffset = (newSize - sharedSize) / 2;

			for (unsigned int y = 0; y < sharedSize; ++y)
				memcpy(&result[(newOffset + y) * newSize + newOffset], &map[(oldOffset + y) * oldSize + oldOffset], sharedSize);
		}

		map.reset(result);
	}

	// STUB: STUDIO 0x005b3c30
	void LightObject::updateEntity(bool assetsUpdated)
	{
		if (connections.empty())
		{
			unbind();
			setWorldAABB_unk0x005b2c50(reinterpret_cast<const char*>(this) + 0x14c);
			delete this;
			return;
		}

		updateCoordinateFrame(true);

		if (FFlag::RenderLightGridShadows && mLight && getShadowsAt0x65(mLight.get()))
		{
			if (!mShadowData)
				mShadowData.reset(new ShadowData());

			unsigned int size = 2 * (int)ceil(getRange(mLight.get()) * 0.25f) + 1;
			if (size > 31)
			{


				RBXASSERT(false);
				size = 31;
			}

			if (size != mShadowData->size)
			{
				for (int i = 0; i < 4; ++i)
					resizeShadowProjection(mShadowData->maps[i], mShadowData->size, size);
				mShadowData->size = size;
			}
		}
		else
		{
			mShadowData.reset();
		}

		mDirty = false;
	}
}
