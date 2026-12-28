// V8World/RotateJoint.h: 2016 spelling.
#pragma once
#include "Util/G3DCore.h"
#include "V8World/MultiJoint.h"
#include "decomp.h"

// 2016 text of classes the 2013 RTTI also has (wave 25)
namespace RBX {
class DynamicRotateJoint : public RotateJoint
	{
	private:
		typedef RotateJoint Super;
		/*override*/ bool canStepWorld() const {return true;}
		/*override*/ bool canStepUi() const {return true;}

		/*override*/ bool stepUi(double distributedGameTime);
		/*override*/ void setPhysics();			// occurs after networking read;


       	float getChannelValue(double distributedGameTime);

	protected:
        // Edge
        /*override*/ void putInKernel(Kernel* kernel);
        /*override*/ void removeFromKernel();

        float baseAngle;						// what is the initial assembled rotation angle
//- RotateConnector* rotateConnector;		// here when in kernel
		float uiValue;

	public:
		//- DynamicRotateJoint() : uiValue(0.0f), rotateConnector(NULL)
//- {
//- STUB(0x7d000002);
//- }

		DynamicRotateJoint(
			Primitive* axlePrim,
			Primitive* holePrim,
			const CoordinateFrame& c0,
			const CoordinateFrame& c1,
			float baseAngle);

		~DynamicRotateJoint();

		float getBaseAngle() const {		
			return baseAngle;
		}

        float getTorqueArmLength();

		void setBaseAngle(float value);
	};
}
