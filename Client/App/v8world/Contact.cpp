/* App/v8world/Contact.cpp -- October 2013 (contact params + data).
   Bodies: calculateFriction 0x55DFEC (batch250) / generateData
   0x55E1E0 (batch275) / onPrimitiveContactParametersChanged 0x55E06E
   (batch248). */

#include "stdafx.h"

#include "V8World/Contact.h"
#include "V8World/Primitive.h"
#include "V8Kernel/Constants.h"
#include "V8Kernel/Kernel.h"
#include "Util/FastFlags.h"
#include "FastLog.h"
FASTFLAG(BlockBlockNarrowPhaseRefactor)

namespace RBX {

	// mac: 0x55DFEC (batch250).
	float calculateFriction(float c0, float c1)
	{
		c0 = c0 < 0.0f ? 0.0f : (c0 > 2.0f ? 2.0f : c0);
		c1 = c1 < 0.0f ? 0.0f : (c1 > 2.0f ? 2.0f : c1);
		if (((c0 <= 1.0f) && (c1 <= 1.0f))
			|| ((c0 >= 1.0f) && (c1 >= 1.0f)))
		{
			return c0 < c1 ? c0 : c1;
		}
		else
		{
			return c0 + c1 - 1.0f;
		}
	}

	// D2: heap triple + solver block free (binary 0x55DD38 shape;
	// NULL-guarded; nothing allocated until generateData runs).
	Contact::~Contact()
	{
		delete heapData;
		heapData = NULL;
	}

	// mac: 0x55DDBA (108B, batch276: virtual count/getter loop calling
	// ContactConnector::reset() per connector; recounts each pass;
	// no NULL guard on the connector -- binary-identical).
	void Contact::primitiveMovedExternally()
	{
		if (numConnectors() > 0)
		{
			for (int i = 0; i < numConnectors(); ++i)
			{
				ContactConnector* connector = getConnector(i);
				connector->reset();
			}
		}
	}

	// mac: 0x55E1AC (51B, batch584: getKernel + Kernel::removeConnector
	// + virtual-D0 free when non-null). Staged-contacts only
	// (binary-identical AV on NULL kernel -- Kernel-stage era owns
	// live-delete tests).
	void Contact::deleteConnector(ContactConnector* connector)
	{
		// 2013 pushes connector before calling getKernel(): one expression, not a local.
		getKernel()->removeConnector(connector);
		if (connector != NULL)
			delete connector;
	}

	// mac: 0x55E228 (42B, batch584: deleteConnector(+48) + null when live).
	// FUNCTION: PLAYER 0x00850a50 FOLDED
	// FUNCTION: STUDIO 0x009a8730 FOLDED
	void BallBallContact::deleteAllConnectors()
	{
		if (connector48 != NULL)
		{
			deleteConnector(connector48);
			connector48 = NULL;
		}
	}

	// mac: 0x55E4D0 (42B, batch584: identical twin of BallBall's).
	// FUNCTION: PLAYER 0x00850a50 FOLDED
	// FUNCTION: STUDIO 0x009a8730 FOLDED
	void BallBlockContact::deleteAllConnectors()
	{
		if (connector48 != NULL)
		{
			deleteConnector(connector48);
			connector48 = NULL;
		}
	}

	// mac: 0x562BDA (32B, batch584: FFlag dispatch).
	// STUB: PLAYER 0x00852260
	// STUB: STUDIO 0x009a9f10
	void BlockBlockContact::deleteAllConnectors()
	{
		if (FFlag::BlockBlockNarrowPhaseRefactor)
			deleteAllConnectorsFFlag();
		else
			deleteAllConnectorsOrig();
	}

	// mac: 0x55EA6C (172B, batch584: myData assert :381 + per-element
	// deleteConnector with per-pass recount + count zero; slots keep
	// stale pointers exactly like the binary (fastClear zeroes num)).
	void BlockBlockContact::deleteAllConnectorsOrig()
	{
		RBXASSERT(myData() != NULL);  // Contact.cpp:381 "myData"
		if (myData() != NULL)
		{
			if (myData()->connectors.size() > 0)
			{
				for (size_t i = 0; i < myData()->connectors.size(); ++i)
					deleteConnector(myData()->connectors[i]);
			}
			myData()->connectors.fastClear();
		}
	}

	// mac: 0x55EB18 (189B, batch584): refactor-layout twin of Orig (36B
	// stride at a rebind offset). Layout unmapped -- loud assert +
	// Orig fallthrough (same precedent as numConnectors).
	// STUB: PLAYER 0x00852050
	// STUB: STUDIO 0x009a9d00
	void BlockBlockContact::deleteAllConnectorsFFlag()
	{
		RBXASSERT(false && "BlockBlockNarrowPhaseRefactor true arm: refactor delete layout unmapped");
		deleteAllConnectorsOrig();
	}

	// mac: 0x55E1E0 (batch275).
	void Contact::generateDataForMovingAssemblyStage()
	{
		if (heapData == NULL)
		{
			heapData = new ContactData();
			heapData->elasticBase = 0.0f;
			heapData->elasticScaled = 0.0f;
			heapData->friction = 0.0f;
		}
		onPrimitiveContactParametersChanged();
	}

	// mac: 0x55EC88 (389B, batch308: cp assert :741; match-hit
	// fastRemove + body rebind; else pairMisses++ + pool-new +
	// ContactConnector C2 + kernel insert. Pool-new modeled as
	// plain new (pool DELTA, as with the D0)).
	// STUB: PLAYER 0x008537d0
	// STUB: STUDIO 0x009ab480
	GeoPairConnector* BlockBlockContactData::findGeoPairConnector(Body* b0, Body* b1,
		GeoPairType pairType, int id0, int id1)
	{
		// owner+44 is the heap triple, passed byte-blind as the
		// ContactParams (see Contact.h note; C2 copies 12B verbatim).
		const ContactData* triple = owner->getContactData();
		RBXASSERT(triple != NULL);  // Contact.cpp:741 "cp"
		GeoPairConnector* found = NULL;
		if (triple != NULL)
		{
			for (size_t n = 0; n < connectors.size(); ++n)
			{
				GeoPairConnector* c = connectors[n];
				if (c->match(b0, b1, pairType, id0, id1))
				{
					// dword_A4A786 hit stat unmapped (DELTA).
					connectors.fastRemove(n);
					c->rebindBodies(b0, b1);  // +144/+148 stores.
					return c;
				}
			}
			++BlockBlockContact::pairMisses;
			GeoPairConnector* fresh = new GeoPairConnector(b0, b1,
				reinterpret_cast<const ContactParams&>(*triple));
			Kernel* kernel = owner->getKernel();
			kernel->insertConnector(fresh);
			found = fresh;
		}
		return found;
	}
































































































































































































































#define myData (myData())  // 2013 assert text "myData && contactParams" (2013 had members by these names)
#define contactParams (getContactData())
	// mac: 0x55EBD6 (178B, batch308: :414 myData && contactParams assert,
	// then the Data find; NULL when ungenerated).
	// FUNCTION: PLAYER 0x00854510
	// FUNCTION: STUDIO 0x009ac1c0
	GeoPairConnector* BlockBlockContact::findGeoPairConnector(Body* b0, Body* b1,
		GeoPairType pairType, int id0, int id1)
	{
		RBXASSERT(myData && contactParams);
		if (myData != NULL && contactParams != NULL)
			return myData->findGeoPairConnector(b0, b1, pairType, id0, id1);
		return NULL;
	}
#undef myData
	int BlockBlockContact::pairMisses = 0;
#undef contactParams
	// mac: 0x5612CC (batch302: myData null -> 0; FFlag true arm reads the
	// refactor-layout count (*(myData + 36*[myData+72] + 32)) whose
	// layout is unmapped -- loud assert + legacy fallthrough. Flag is
	// BSS-false; parsetest 256 pins it off).
	// STUB: PLAYER 0x008511e0
	// STUB: STUDIO 0x009a8ef0
	int BlockBlockContact::numConnectors() const
	{
		const BlockBlockContactData* data = myData();
		if (data == NULL)
			return 0;
		if (FFlag::BlockBlockNarrowPhaseRefactor)
		{
			RBXASSERT(false && "BlockBlockNarrowPhaseRefactor true arm: refactor count layout unmapped");
		}
		return data->numConnectors();
	}

	// mac: 0x55E06E (317B, batch248: heap triple fill; the +324/+328/+332
	// per-prim callback triple queues with custom physical properties
	// -- flags stay false in-tree, so only the else arms run).
	// STUB: PLAYER 0x00851ae0
	// STUB: STUDIO 0x009a9790
	void Contact::onPrimitiveContactParametersChanged()
	{
		if (heapData == NULL)
		{
			generateDataForMovingAssemblyStage();
			if (heapData == NULL)
				return;
		}
		Primitive* p0 = getPrim0();
		Primitive* p1 = getPrim1();
		heapData->friction = calculateFriction(p0->getFriction(), p1->getFriction());
		float minElastic = p0->getElasticity() < p1->getElasticity()
			? p0->getElasticity() : p1->getElasticity();
		// The Mac reads two more per-primitive fields here (Mac +316/+320); their 2013 Primitive
		// counterparts are not identified (Primitive is 0x170 in 2013 and has no room left for
		// the bring-up stand-ins), so the elasticities are used directly.
		float e0 = p0->getElasticity();
		float e1 = p1->getElasticity();





		float combined = e0 < e1 ? e0 : e1;
		heapData->elasticBase = combined;
		heapData->elasticScaled = combined * Constants::getElasticMultiplier(minElastic);
	}

	// Batch275: base triple + 148B solver block.
	// STUB: PLAYER 0x00851c90
	// STUB: STUDIO 0x009a9940
	void BlockBlockContact::generateDataForMovingAssemblyStage()
	{
		Contact::generateDataForMovingAssemblyStage();
		if (solverData == NULL)
		{
			solverData = new char[0x94]();
			int* block = reinterpret_cast<int*>(solverData);
			block[8] = 0;
			block[17] = 0;
			block[27] = 0;
			block[28] = 0;
			block[29] = 0;
			block[36] = reinterpret_cast<int>(this);
			block[30] = -1;
			block[31] = -1;
			block[18] = 0;
		}
	}

	// D2: solver block free (NULL-guarded).
	BlockBlockContact::~BlockBlockContact()
	{
		delete[] solverData;
		solverData = NULL;
	}

	// STUB: PLAYER 0x00851f40
	// STUB: STUDIO 0x009a9bf0
	ContactConnector* BlockBlockContact::getConnector(int i)
	{
		return myData()->getConnector(i);
	}

} // namespace RBX

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX {












}

// --- 2016 members 2013 code calls: functions ours lacked (wave 25; from the March 2016 source, STUB until the bytes agree) ---

#include "V8World/Ball.h"
#include "V8World/Block.h"
#include "v8World/Geometry.h"
#include "v8World/World.h"
#include "V8Kernel/ContactConnector.h"
#include "V8Kernel/Body.h"
#include "Util/StlExtra.h"
#include "decomp.h"
namespace RBX {
float BlockBlockContact::pairHitRatio()
{
	STUB(0x7d00009d);
	return float();
}

float BlockBlockContact::featureHitRatio()
{
	STUB(0x7d00009c);
	return float();
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////

Body* Contact::getBody(int i) 
{
	return getPrimitive(i)->getBody();
}

//- Contact::Contact(Primitive* p0,
//- Primitive* p1)
//- {
//- STUB(0x7d00021f);
//- }

/*
For every contact pair - maximum of one notification for every UI step.
In addition, the contact must leave contact to create another event
in the next UI step

							In Contact

						true		false
Last == This			last = this	ignore
Last == this-1			last = this	last-> -1
Last == this-2			last = this last-> -1
Last == -1				notify		ignore
*/

// STUB: PLAYER 0x008508d0
// STUB: STUDIO 0x009a85c0
bool Contact::step(int longStepId)
{
	RBXASSERT(longStepId >= 0);

	bool colliding = stepContact();
	if (colliding)
	{
		if (contactFlagA < 0)
		{
			Primitive::onNewOverlap(getPrimitive(0), getPrimitive(1));
			++numTouchCycles;
		}
		contactFlagA = longStepId;
	}
	else if (contactFlagA < longStepId)
	{
		if (contactFlagA != -1)
		{
			Primitive::onStopOverlap(getPrimitive(0), getPrimitive(1));
			contactFlagA = -1;
		}
		G3D::Vector3 delta = getPrimitive(0)->getCoordinateFrame().translation - getPrimitive(1)->getCoordinateFrame().translation;
		if (fabs(delta.squaredMagnitude()) > 484.0f)
			numTouchCycles = 0;
	}
	return colliding;
}

bool Contact::computeIsAdjacentUi(float spaceAllowed)
{
	bool isOverlapping = computeIsCollidingUi(spaceAllowed);
	if (isOverlapping) {
		return false;
	}
	else {
		bool isProximate = computeIsCollidingUi(-spaceAllowed);
		return isProximate;
	}
}

// FUNCTION: PLAYER 0x00850a10
// FUNCTION: STUDIO 0x009a8700
bool Contact::computeIsCollidingUi(float overlapIgnored)
{
	getPrimitive(0)->getFastFuzzyExtents();
	getPrimitive(1)->getFastFuzzyExtents();
	return computeIsColliding(overlapIgnored);
}

void Contact::invalidateContactCache()
{
}

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////

Ball* BallBallContact::ball(int i) 
{
	return rbx_static_cast<Ball*>(getPrimitive(i)->getGeometry());
}

//- ContactConnector* BallBallContact::getConnector(int i)
//- {
//- STUB(0x7d000098);
//- return 0;
//- }

// STUB: PLAYER 0x00851e30
// STUB: STUDIO 0x009a9ae0
bool BallBallContact::computeIsColliding(float overlapIgnored)
{
	float r0 = ball(0)->getRadius();
	float r1 = ball(1)->getRadius();

	Vector3 delta = getBody(1)->getPos() - getBody(0)->getPos();
	float radSum = r0 + r1;

	float radSumOverlapIgnored = radSum - overlapIgnored;

	return radSumOverlapIgnored > 0 && delta.squaredMagnitude() < radSumOverlapIgnored * radSumOverlapIgnored;
}

// STUB: PLAYER 0x00852d30
// STUB: STUDIO 0x009aa9e0
bool BallBallContact::stepContact() 
{
	STUB(0x7d000097);
	return bool();
}

//- void BallBallContact::generateDataForMovingAssemblyStage(void)
//- {
//- STUB(0x7d000096);
//- }

//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////
Primitive* BallBlockContact::ballPrim() {return getPrimitive(0);}

Primitive* BallBlockContact::blockPrim() {return getPrimitive(1);}

Ball* BallBlockContact::ball() {
	return rbx_static_cast<Ball*>(ballPrim()->getGeometry());
}

Block* BallBlockContact::block() {
	return rbx_static_cast<Block*>(blockPrim()->getGeometry());
}

//- ContactConnector* BallBlockContact::getConnector(int i)
//- {
//- STUB(0x7d000095);
//- return 0;
//- }

// STUB: PLAYER 0x00851c40
// STUB: STUDIO 0x009a98b0
bool BallBlockContact::computeIsColliding(float overlapIgnored)	
{
	int onBorder;
	Vector3int16 clip;
	Vector3 projectionInBlock;
	return computeIsColliding(onBorder, clip, projectionInBlock, overlapIgnored);
}

// STUB: PLAYER 0x00852e50
// STUB: STUDIO 0x009aab00
bool BallBlockContact::stepContact() 
{
	STUB(0x7d000094);
	return bool();
}

//- void BallBlockContact::generateDataForMovingAssemblyStage(void)
//- {
//- STUB(0x7d000093);
//- }

/////////////////////////////////////////////////////////////////
//
//	Match array - for every 8 steps (world step),
//
//	match new block contact pairs with ones from the previous eight steps
//

Block* BlockBlockContact::block(int i) {
	return rbx_static_cast<Block*>(getPrimitive(i)->getGeometry());
}

// STUB: PLAYER 0x00852280
// STUB: STUDIO 0x009a9f30
bool BlockBlockContact::computeIsColliding(float overlapIgnored)
{
	bool planeContact = false;
	return computeIsColliding(overlapIgnored, planeContact);
}

// STUB: PLAYER 0x00855300
// STUB: STUDIO 0x009acfb0
bool BlockBlockContact::stepContact() 
{
	STUB(0x7d000092);
	return bool();
}

////////////////////////////////////////////////////////////////////////////////////////

void BlockBlockContact::loadGeoPairEdgeEdge(
											int b0, 
											int b1, 
											int edge0, 
											int edge1) 
{
	STUB(0x7d000091);
}

/////////////////////////////////////////////////////////////////////////////////////////


void BlockBlockContact::loadGeoPairPointPlane(	int pointBody,
												int planeBody, 
												int pointID, 
												NormalId pointFaceID, 
												NormalId planeFaceID) 
{
	STUB(0x7d000090);
}

bool BlockBlockContact::geoFeaturesOverlap(	int pointBody,
											int planeBody, 
											int pointID, 
											NormalId pointFaceID, 
											NormalId planeFaceID) 
{
	Vector3 pVertexInWorld = getBody(pointBody)->getCoordinateFrameFast().pointToWorldSpace(*block(pointBody)->getFaceVertex(pointFaceID, pointID));
	Vector3 pVertexInPlaneBody = getBody(planeBody)->getCoordinateFrameFast().pointToObjectSpace(pVertexInWorld);
	Vector3 pPlaneVertexInPlanBody = *block(planeBody)->getFaceVertex(planeFaceID, 0);

	float overlap = normalIdToVector3(planeFaceID).dot(pVertexInPlaneBody - pPlaneVertexInPlanBody);

	return overlap < -ContactConnector::overlapGoal();
}

////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////


// returns true if in contact
bool BlockBlockContact::getBestPlaneEdge(float overlapIgnored, bool& planeContact)
{
	STUB(0x7d00008f);
	return bool();
}

///////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////

//- BlockBlockContact::BlockBlockContact(Primitive* p0, Primitive* p1)
//- {
//- STUB(0x7d0001f1);
//- }

//- BlockBlockContactData::BlockBlockContactData(BlockBlockContact* owner)
//- {
//- STUB(0x7d000151);
//- }

//- ContactConnector* BlockBlockContactData::getConnector(int i)
//- {
//- STUB(0x7d00008c);
//- return 0;
//- }

void BlockBlockContactData::clearConnectors()
{
	STUB(0x7d00008b);
}

// STUB: PLAYER 0x00855250
// STUB: STUDIO 0x009acf00
bool BlockBlockContactData::stepContact() 
{
	STUB(0x7d00008a);
	return bool();
}

void BlockBlockContactData::loadGeoPairEdgeEdgePlane(
													int edgeBody, 
													int planeBody, 
													int edge0, 
													int edge1) 
{
	STUB(0x7d000089);
}

// returns true if in contact
// STUB: PLAYER 0x00851200
// STUB: STUDIO 0x009a8f10
bool BlockBlockContactData::getBestPlaneEdge(float overlapIgnored, bool& planeContact)
{
	STUB(0x7d000110);
	return bool();
}

////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////
//
//
//	BlockBlock::computePlaneContact (& helper functions)
//

// returns number of contact points
int BlockBlockContactData::computePlaneContact(void) 
{
	STUB(0x7d00010f);
	return int();
}

///////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////

int BlockBlockContactData::intersectRectQuad(Vector2& planeRect, Vector2 (&otherQuad)[4])
{
	STUB(0x7d000150);
	return int();
}
}
// --- end of 2016 members ---
