// RBX::RbxParticleEmitter: the particle systems drawing one Fire, Smoke, Sparkles or Explosion (RTTI vftables
// 0x00bc7e84 and 0x00bc7eb4).
#pragma once

#include "RbxFastCluster.h"

#include "V8Tree/Instance.h"

#include <boost/shared_ptr.hpp>

namespace RBX
{
	class SceneUpdater;

	class RbxParticleEmitter : public SceneNode2013, public GfxAttachment
	{
	public:
		void bind(const boost::shared_ptr<PartInstance>& part, const boost::shared_ptr<Instance>& instance);

		/*override*/ void invalidateEntity();
		/*override*/ void updateEntity(bool assetsUpdated);
		/*override*/ void unbind();
		/*override*/ void updateCoordinateFrame(bool recalcLocalBounds);

	protected:
		/*override*/ void onSleepingChanged(bool sleeping);

	private:
		void onCombinedSignal(Instance::CombinedSignalType type, const Instance::ICombinedSignalData* data);
		void onAncestorChangedEx();

		SceneUpdater* getSceneUpdater();

		boost::shared_ptr<Instance> mInstance;		// 0x1b8
	};
}
