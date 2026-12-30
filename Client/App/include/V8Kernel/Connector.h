#include "decomp.h"
/* V8Kernel/Connector.h -- October 2013 (kernel connector base).
   Evidence: KernelData::addConnector/removeConnector dispatch via
   vtbl+0 (getConnectorKernelType) + vtbl+28 (getBody(0/1))
   (batch221b/222 disasm-pinned slots); 5 index members +4..+20
   (humanoid/realTime/secondPass/joint/contact, C2 -1 -- RotateConnector
   C2 0x5264CA inits them, batch244); no base C2 symbol (deriveds init
   directly -- ours provides a default C2 with the same values so a
   future derived can't leave garbage).
   Shapes: 2016 Connector.h carried (first-party) minus buoyancy
   (2013 has 5 lists/indices; KernelType CONTACT 0 / JOINT 1 /
   HUMANOID 2 / KERNEL_JOINT 3 -- usage-pinned: 3->secondPass,
   1->joint, 2->humanoid, 0->contact).
   Stepper virtuals (computeForce/computeImpulse/stepGoals): stepper
   flow, not declared here.
   Original file: Client/App/include/V8Kernel/Connector.h (path from
   2016 + KernelData.cpp assert strings). */

#pragma once
#include "Util/G3DCore.h"
#include "Util/NormalId.h"

namespace RBX {
	class Point;

	class Body;
	class Kernel;
	class KernelData;

	class RBXBaseClass Connector
	{
		friend class KernelData;
		friend class Kernel;

	public:
		typedef enum {
			CONTACT,
			JOINT,
			HUMANOID,
			KERNEL_JOINT,
			BUOYANCY	// BuoyancyConnector's slot 0 (PLAYER 0x00962a80) returns 4
		} KernelType;

		typedef enum { body0, body1 } BodyIndex;

		Connector()
			: humanoidIndex(-1)
			, realTimeIndex(-1)
			, secondPassIndex(-1)
			, jointIndex(-1)
			, contactIndex(-1)
		{}

		// 2013 vftable order (BallBallConnector 0x00b7b3dc, RotateConnector 0x00b87e14; 2016 order):
		virtual KernelType getConnectorKernelType() const = 0;    // vtable+0x00
		virtual ~Connector() {}                                    // vtable+0x04
		virtual bool computeCanThrottle();                         // vtable+0x08 (0x008b9d80)
		virtual void computeForce(bool throttling) = 0;            // vtable+0x0c
		virtual bool computeImpulse(float& residualVelocity) { return false; }  // vtable+0x10
		virtual bool getBroken() { return false; }                 // vtable+0x14
		virtual Body* getBody(BodyIndex id) = 0;                   // vtable+0x18
		virtual float potentialEnergy() { return 0.0f; }           // vtable+0x1c





		bool isHumanoid() const { return humanoidIndex >= 0; }
		bool isRealTime() const { return realTimeIndex >= 0; }
		bool isSecondPass() const { return secondPassIndex >= 0; }
		bool isJoint() const { return jointIndex >= 0; }
		bool isContact() const { return contactIndex >= 0; }
		// IndexArray<Connector, &getXIndex> slots of KernelData (2013 accessors 0x0082e5d0..0x0082e9d0).
		int& getHumanoidIndex() { return humanoidIndex; }
		int& getRealTimeIndex() { return realTimeIndex; }
		int& getSecondPassIndex() { return secondPassIndex; }
		int& getJointIndex() { return jointIndex; }
		int& getContactIndex() { return contactIndex; }
		bool isInKernel() const {
			return isHumanoid() || isRealTime() || isSecondPass()
				|| isJoint() || isContact();
		}

	private:
		int humanoidIndex;    // +4.
		int realTimeIndex;    // +8.
		int secondPassIndex;  // +12.
		int jointIndex;       // +16.
		int contactIndex;     // +20.
	public:	// --- 2016 members 2013 code calls (wave 25; no data, no new virtual slots) ---
		int& getBuoyancyIndex()	{
	STUB(0x7d00000c);
	static int value; return value;
}
		bool isBuoyancy()		{
	STUB(0x7d00000b);
	return bool();
}
	// --- end of 2016 members ---
	};

} // namespace RBX

// 2016 text of classes the 2013 RTTI also has (wave 25)
namespace RBX {
class JointConnector
		: public Connector
	{
	protected:
		/*override*/ virtual KernelType getConnectorKernelType() const {return JOINT;}
	};
}
namespace RBX {
//////////////////////////////////////////////////////////////////////////

	class PointToPointBreakConnector 
		: public JointConnector 
	{
	protected:
		Point*		point0;			// 0x18
		Point*		point1;			// 0x1c
		float		k;		// spring constant			
		float		breakForce;

		// state variable
		bool		broken;		

		void forceToPoints(const G3D::Vector3& force);

		/*override*/ Body* getBody(BodyIndex id);

	public:
		PointToPointBreakConnector(Point* point0, Point* point1, float k, float breakForce)
			: point0(point0), point1(point1), k(k), breakForce(breakForce), broken(false) {}

		// initialize 
//- PointToPointBreakConnector(Point* point0, Point* point1, float k, float breakForce) :
//- point0(point0),
//- point1(point1),
//- k(k),
//- breakForce(breakForce),
//- broken(false)
//- {
//- STUB(0x7d000003);
//- }
			
		/////////// Called by kernel //////////////////////////////
		/*override*/ virtual void computeForce(bool throttling);

		/*override*/ virtual bool getBroken() {	return broken;	}

		/* override */ virtual float potentialEnergy();

		///////// for breakage - one "Joint" may need to break all connectors
		inline void setBroken() {	broken = true;	}

		float getStiffness() const { return k; }
		void setStiffness( float value ) { k = value; }
	};
}
namespace RBX {
//////////////////////////////////////////////////////////////////////////

	// TODO: update normal very infrequently....

	class NormalBreakConnector 
		: public PointToPointBreakConnector 
		, public Allocator<NormalBreakConnector>
	{
	private:
		NormalId	normalIdBody0;

	public:
		NormalBreakConnector(Point* point0, Point* point1, float k, float breakForce, NormalId normalIdBody0)
			: PointToPointBreakConnector(point0, point1, k, breakForce)
			, normalIdBody0(normalIdBody0)
		{}

		//- NormalBreakConnector(
//- Point* point0,
//- Point* point1,
//- float k,
//- float breakForce,
//- NormalId normalIdBody0)
//- : PointToPointBreakConnector(point0, point1, k, breakForce)
//- , normalIdBody0(normalIdBody0)
//- {
//- STUB(0x7d000004);
//- }

		/////////// Called by kernel //////////////////////////////
		/*override*/ virtual void computeForce(bool throttling);
	};
}
