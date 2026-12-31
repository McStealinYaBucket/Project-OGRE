// RBX::RbxParticleEmitter (Client\Rendering\RbxOgre\RbxParticleEmitter.cpp by its assert strings). Not written yet:
// updateEntity (STUDIO 0x005b1e50) and updateCoordinateFrame (STUDIO 0x005b1af0).
#include "RbxParticleEmitter.h"

#include "../GfxAdapters/SceneUpdater.h"
#include "V8DataModel/PartInstance.h"

#include <boost/bind.hpp>
#include <boost/thread/recursive_mutex.hpp>

namespace FFlag
{
	extern bool RenderNoDMLock;
}

namespace RBX
{
	inline SceneUpdater* RbxParticleEmitter::getSceneUpdater()
	{
		return reinterpret_cast<VisualEngine2013*>(*reinterpret_cast<void**>(sceneManager + 0x4740))->getSceneUpdater();
	}

	// STUB: STUDIO 0x005b1bf0
	void RbxParticleEmitter::invalidateEntity()
	{
		if (partInstance && mInstance)
			getSceneUpdater()->queueInvalidateAttachement(this);
	}

	// FUNCTION: STUDIO 0x005b1a10
	void RbxParticleEmitter::unbind()
	{
		GfxAttachment::unbind();
	}

	// STUB: STUDIO 0x005b2630
	void RbxParticleEmitter::onSleepingChanged(bool sleeping)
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

	// FUNCTION: STUDIO 0x005b2820
	void RbxParticleEmitter::onCombinedSignal(Instance::CombinedSignalType type, const Instance::ICombinedSignalData* data)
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

	// STUB: STUDIO 0x005b2710
	void RbxParticleEmitter::onAncestorChangedEx()
	{
		if (!GfxBinding::isInWorkspace(mInstance.get()))
		{
			zombify();
		}
		else if (mInstance->getParent() != partInstance.get())
		{
			GfxAttachment::unbind();

			if (PartInstance* part = Instance::fastDynamicCast<PartInstance>(mInstance->getParent()))
				bind(shared_from(part), mInstance);
			else
				zombify();
		}
	}









































	// STUB: STUDIO 0x005b2850
	void RbxParticleEmitter::bind(const boost::shared_ptr<PartInstance>& part,
		const boost::shared_ptr<Instance>& instance)
	{
		RBXASSERT(!this->partInstance || connections.empty());
		RBXASSERT(!this->mInstance || this->mInstance == instance);

		partInstance = part;
		mInstance = instance;

		connections.push_back(getSceneUpdater()->getUnbindSignal().connect(boost::bind(&RbxParticleEmitter::zombify, this)));
		connections.push_back(part->onDemandWrite()->sleepingChangedSignal.connect(
			boost::bind(&RbxParticleEmitter::onSleepingChanged, this, _1)));
		connections.push_back(instance->combinedSignal.connect(
			boost::bind(&RbxParticleEmitter::onCombinedSignal, this, _1, _2)));

		onSleepingChanged(*reinterpret_cast<void**>(reinterpret_cast<char*>(part.get()) + 0x70) == NULL);
	}
}
