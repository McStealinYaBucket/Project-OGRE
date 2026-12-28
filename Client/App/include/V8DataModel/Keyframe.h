/* V8DataModel/Keyframe.h -- October 2013 STUB (minimal shell).
   Evidence: FactoryProduct<Keyframe, Instance> 0x41C58C;
     sKeyframe = "Keyframe".
   TODO: full decompile.
   Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8datamodel/Keyframe.h */

#pragma once

#include "V8Tree/Instance.h"

namespace RBX {

	extern const char* const sKeyframe;

	class Keyframe
		: public DescribedCreatable<Keyframe, Instance, sKeyframe>
	{
	public:
		Keyframe();
	public:
		// Named from the reflection descriptors that bind them (offsets from the 2013 getters).
		float time;	// +0x60

	public:
		boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const> getPoses();
		void addPose(boost::shared_ptr<RBX::Instance> arg1);
		void removePose(boost::shared_ptr<RBX::Instance> arg1);
		float getTime() const;
		void setTime(float value);
	};

} // namespace RBX
