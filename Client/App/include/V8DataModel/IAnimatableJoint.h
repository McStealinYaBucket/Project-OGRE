/* IAnimatableJoint.h -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
#pragma once
#include "Util/G3DCore.h"
#include "V8Tree/Instance.h"

#include "Pose.h"

namespace RBX 
{
	class Pose;

	struct CachedPose
	{
		CachedPose() 
			: weight(0.0)
			, maskWeight(1.0)
			, initialized(false)
		{};
		CachedPose(const Vector3& translation, const Vector3& rotaxisangle)
			: weight(1.0)
			, maskWeight(0.0)
			, translation(translation)
			, rotaxisangle(rotaxisangle)
			, initialized(true)
		{}

		Vector3 translation; 
		Vector3 rotaxisangle; 
		float weight;
		float maskWeight;
		bool initialized;

		CoordinateFrame getCFrame() const;
		void setCFrame(const CoordinateFrame& cframe); 

		static CachedPose interpolatePoses(const CachedPose& p0, const CachedPose& p1, float w0, float w1);
		static CachedPose blendPoses(const CachedPose& p0, const CachedPose& p1);
	};



	class  IAnimatableJoint
	{
    protected:
        IAnimatableJoint() {}
	public:
		static const std::string sNULL;
		static const std::string sROOT;

		virtual const std::string& getParentName() = 0;
		virtual const std::string& getPartName() = 0;
		virtual void applyPose(const CachedPose& pose) = 0;

	};



}
