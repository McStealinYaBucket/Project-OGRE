/* V8World/GlueJoint.h -- October 2013. GlueJoint is in MultiJoint.h; ManualGlueJoint starts from the 2016 source (RTTI .?AVManualGlueJoint@RBX@@). */
#pragma once
#include "V8World/MultiJoint.h"
#include "Util/G3DCore.h"
#include "Util/Face.h"
namespace RBX {
	class ManualGlueJoint : public GlueJoint
	{
	private:
		typedef GlueJoint Super;
		size_t surface0;	// surface from primitive 0
		size_t surface1;	// surface from primitive 1

		/*override*/ virtual JointType getJointType() const	{return MANUAL_GLUE_JOINT;}
		/*override*/ void putInKernel(Kernel* kernel);
		/*override*/ void computeIntersectingSurfacePoints(void);

	public:
		ManualGlueJoint()	{surface0 = (size_t)-1; surface1 = (size_t)-1;}
		ManualGlueJoint(size_t s0, size_t s1, Primitive* prim0, Primitive* prim1, const CoordinateFrame& c0, const CoordinateFrame &c1, const Face& faceInJointSpace) 
			: GlueJoint(prim0, prim1, c0, c1, faceInJointSpace)
		{surface0 = s0; surface1 = s1;}

		~ManualGlueJoint() {}
		
		size_t getSurface0(void) const {return surface0;}
		size_t getSurface1(void) const {return surface1;}
		void setSurface0(size_t surfId) {surface0 = surfId;}
		void setSurface1(size_t surfId) {surface1 = surfId;}
	};
}
