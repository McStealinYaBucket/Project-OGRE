/* V8DataModel/Pose.h -- October 2013 STUB (minimal shell).
   Evidence: FactoryProduct<Pose, Instance> 0x421694;
     sPose = "Pose".
   TODO: full decompile.
   Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8datamodel/Pose.h */

#pragma once

#include "V8Tree/Instance.h"

namespace RBX {

	extern const char* const sPose;

	class Pose
		: public DescribedCreatable<Pose, Instance, sPose>
	{
	public:
		Pose();
	public:
		// Named from the reflection descriptors that bind them (offsets from the 2013 getters).
		G3D::CoordinateFrame coordinateFrame;	// +0x60
		float weight;	// +0x90
		float maskWeight;	// +0x94

	public:
		boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const> getSubPoses();
		void addSubPose(boost::shared_ptr<RBX::Instance> arg1);
		void removeSubPose(boost::shared_ptr<RBX::Instance> arg1);
		G3D::CoordinateFrame getCoordinateFrame() const;
		void setCoordinateFrame(G3D::CoordinateFrame value);
		float getWeight() const;
		void setWeight(float value);
		float getMaskWeight() const;
		void setMaskWeight(float value);
	public:
		bool askAddChild(const Instance* instance) const;
	};

} // namespace RBX
