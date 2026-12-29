/* Animation.h -- October 2013. The March 2016 class; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2007 ROBLOX Corporation, All Rights Reserved */
#pragma once

#include "V8Tree/Instance.h"
#include "decomp.h"
#include "Util/ContentId.h"

namespace RBX {
	extern const char *const sAnimation;

	class KeyframeSequence;
	class Animation
		: public DescribedCreatable<Animation, Instance, sAnimation>
	{
	private:
		typedef DescribedCreatable<Animation, Instance, sAnimation> Super;
		AnimationId assetId;
	public:
		Animation();

		shared_ptr<const KeyframeSequence> getKeyframeSequence() const;

		shared_ptr<const KeyframeSequence> getKeyframeSequence(const Instance* context) const;

		AnimationId getAssetId() const { return assetId; }
		void setAssetId(AnimationId value);

		bool isEmbeddedAsset() const;

		/*override*/ bool askSetParent(const Instance* instance) const { return true; }
		/*override*/ int getPersistentDataCost() const 
		{
	STUB(0x7d000096);
	return int();
}
	};

} // namespace
