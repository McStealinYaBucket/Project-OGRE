/* App/v8world/MutilJoint.cpp -- October 2013 (MultiJoint bodies; the file name's typo is the
   2013 assert path, see V8World/MultiJoint.h).
   PLAYER's MultiJoint::putInKernel body is identical to Contact::putInKernel, and the 2013 linker
   folded the two at 0x007b8eb0 (STUDIO keeps its own copy at 0x009bf480). */

#include "stdafx.h"

#include "V8World/MultiJoint.h"
#include "V8Kernel/Kernel.h"
#include "V8Kernel/Connector.h"
#include "decomp.h"

namespace RBX {

	// FUNCTION: PLAYER 0x007b8eb0
	// FUNCTION: STUDIO 0x009bf480
	void MultiJoint::putInKernel(Kernel* kernel)
	{
		IPipelined::putInKernel(kernel);
	}
















	// D2 0x587A2A (+ Joint D2 via base). STUDIO emits it before putInKernel
	// (0x009bf480); placed here for PLAYER's order, where putInKernel is folded onto Contact's copy.
	// STUB: PLAYER 0x009741c0
	// STUB: STUDIO 0x009bf3a0
	MultiJoint::~MultiJoint()
	{
		RBXASSERT(connector[0] == NULL);
		RBXASSERT(numConnector == 0);
	}

	// STUB: PLAYER 0x00974340
	// STUB: STUDIO 0x009bf530
	void MultiJoint::removeFromKernel()
	{
		RBXASSERT(this->inKernel());

		for (int i = 0; i < numConnector; ++i)
		{
			RBXASSERT(connector[i]);
			getKernel()->removeConnector(connector[i]);
			delete connector[i];
			getKernel()->deletePoint(point[2 * i]);
			getKernel()->deletePoint(point[2 * i + 1]);
			point[2 * i] = NULL;
			point[2 * i + 1] = NULL;
			connector[i] = NULL;
		}
		numConnector = 0;

		Joint::removeFromKernel();

		RBXASSERT(!this->inKernel());
	}

	// STUB: PLAYER 0x009744c0
	// STUB: STUDIO 0x009bf6b0
	bool MultiJoint::isBroken() const
	{
		RBXASSERT(numBreakingConnectors <= numConnector);
		RBXASSERT(this->inKernel());

		for (int i = 0; i < numBreakingConnectors; ++i)
		{
			RBXASSERT(connector[i]);
			if (connector[i]->getBroken())
				return true;
		}
		return false;
	}

} // namespace RBX

DECOMP_SIZE_ASSERT(RBX::MultiJoint, 0xcc);

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX {
}

// --- 2016 members 2013 code calls: functions ours lacked (wave 25; from the March 2016 source, STUB until the bytes agree) ---
#include "V8World/Primitive.h"
#include "V8World/Tolerance.h"
#include "V8Kernel/Kernel.h"
#include "V8Kernel/Connector.h"
#include "V8Kernel/Point.h"
#include "decomp.h"
namespace RBX {
//- void MultiJoint::init(int numBreaking)
//- {
//- STUB(0x7d000018);
//- }

//- MultiJoint::MultiJoint(int numBreaking)
//- {
//- STUB(0x7d000116);
//- }

//- float MultiJoint::getJointK()
//- {
//- STUB(0x7d000016);
//- }

//- void MultiJoint::addToMultiJoint(Point* point0, Point* point1, Connector* _connector)
//- {
//- STUB(0x7d000015);
//- }

//- Point* MultiJoint::getPoint(int id)
//- {
//- STUB(0x7d000014);
//- return 0;
//- }

//- Connector* MultiJoint::getConnector(int id)
//- {
//- STUB(0x7d000013);
//- return 0;
//- }

//- bool MultiJoint::pointsAligned() const
//- {
//- STUB(0x7d000012);
//- }



//- bool MultiJoint::validateMultiJoint()
//- {
//- STUB(0x7d000011);
//- }
}
// --- end of 2016 members ---

namespace RBX {

// FUNCTION: STUDIO 0x009bf490
void MultiJoint::addToMultiJoint(Point* point0, Point* point1, Connector* _connector)
{
#line 58
	RBXASSERT(numConnector < 4);

	point[2 * numConnector] = point0;
	point[2 * numConnector + 1] = point1;
	connector[numConnector] = _connector;
	getKernel()->insertConnector(_connector);
	++numConnector;
}

// STUB: STUDIO 0x009bf7d0
float MultiJoint::getJointK()
{
	return std::min(getPrimitive(0)->getJointK(), getPrimitive(1)->getJointK());
}

} // namespace RBX
