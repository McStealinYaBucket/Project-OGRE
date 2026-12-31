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

	if (radSum > Math::longestVector3Component(delta))
		return radSumOverlapIgnored > delta.magnitude();

	return false;
}

// STUB: PLAYER 0x00852d30
// STUB: STUDIO 0x009aa9e0
bool BallBallContact::stepContact() 
{
	if (!getContactData())
		return false;

	if (computeIsColliding(0.0f))
	{
		if (inKernel())
		{
			if (!connector48)
			{
				connector48 = new BallBallConnector(getPrimitive(0)->getBody(), getPrimitive(1)->getBody(),
					reinterpret_cast<const ContactParams&>(*getContactData()));
				getKernel()->insertConnector(connector48);
			}

			connector48->setRadius(getPrimitive(0)->getGeometry()->getRadius(), getPrimitive(1)->getGeometry()->getRadius());
			connector48->updateContactPoint();
		}

		return true;
	}

	deleteAllConnectors();
	return false;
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

// STUB: PLAYER 0x00850d50
// STUB: STUDIO 0x009a8a60
bool BallBlockContact::computeIsColliding(int& onBorder, Vector3int16& clip, Vector3& projectionInBlock, float overlapIgnored)
{
	if (!Extents::overlapsOrTouches(getPrimitive(0)->getFastFuzzyExtents(), getPrimitive(1)->getFastFuzzyExtents()))
		return false;

	const CoordinateFrame& ballFrame = getPrimitive(0)->getBody()->getCoordinateFrameFast();
	const CoordinateFrame& blockFrame = getPrimitive(1)->getBody()->getCoordinateFrameFast();

	projectionInBlock = blockFrame.rotation.transpose() * (ballFrame.translation - blockFrame.translation);
	block()->projectToFace(projectionInBlock, clip, onBorder);

	Vector3 delta = blockFrame.pointToWorldSpace(projectionInBlock) - ballFrame.translation;
	float distance = delta.magnitude();

	return getPrimitive(0)->getGeometry()->getRadius() - overlapIgnored > distance;
}

// STUB: PLAYER 0x00851c40
// FUNCTION: STUDIO 0x009a98b0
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
	if (!getContactData())
		return false;

	int onBorder;
	Vector3int16 clip(0, 0, 0);
	Vector3 projectionInBlock(0.0f, 0.0f, 0.0f);

	if (computeIsColliding(onBorder, clip, projectionInBlock, 0.0f))
	{
		if (inKernel())
		{
			if (!connector48)
			{
				connector48 = new BallBlockConnector(getPrimitive(0)->getBody(), getPrimitive(1)->getBody(),
					reinterpret_cast<const ContactParams&>(*getContactData()));
				getKernel()->insertConnector(connector48);
			}

			const Vector3* offset;
			NormalId normalID;
			GeoPairType geoPairType = onBorder
				? block()->getBallBlockInfo(onBorder, clip, offset, normalID)
				: block()->getBallInsideInfo(projectionInBlock, offset, normalID);

			connector48->setBallBlock(ball()->getRadius(), offset, normalID, geoPairType);
			connector48->updateContactPoint();
		}

		return true;
	}

	deleteAllConnectors();
	return false;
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
#define myData (myData())
#line 454
	RBXASSERT(myData);
	if (myData != NULL)
		return myData->stepContact();
	return false;
#undef myData
}

// STUB: PLAYER 0x008520b0
// STUB: STUDIO 0x009a9e70
bool BlockBlockContact::computeIsColliding(float overlapIgnored, bool& planeContact)
{
	if (myData() == NULL)
		generateDataForMovingAssemblyStage();

	if (Extents::overlapsOrTouches(getPrimitive(0)->getFastFuzzyExtents(), getPrimitive(1)->getFastFuzzyExtents()))
	{
		if (myData() != NULL && myData()->getBestPlaneEdge(overlapIgnored, planeContact))
			return true;
	}

	return false;
}

////////////////////////////////////////////////////////////////////////////////////////

// STUB: STUDIO 0x009ac230
void BlockBlockContact::loadGeoPairEdgeEdge(
											ConnectorArray& out,
											int b0, 
											int b1, 
											int edge0, 
											int edge1) 
{
	NormalId normal0 = block(0)->getEdgeNormal(edge0);
	NormalId normal1 = block(0)->getEdgeNormal(edge1);

	GeoPairConnector* connector = findGeoPairConnector(getPrimitive(b0)->getBody(), getPrimitive(b1)->getBody(), EDGE_EDGE_PAIR, normal0, normal1);

	connector->setEdgeEdge(*block(b0)->getEdgeVertex(edge0), *block(b1)->getEdgeVertex(edge1), normal0, normal1);
	connector->updateContactPoint();

	out.push_back(connector);
}

/////////////////////////////////////////////////////////////////////////////////////////

// STUB: STUDIO 0x009ac370
void BlockBlockContact::loadGeoPairPointPlane(	ConnectorArray& out,
												int pointBody,
												int planeBody, 
												int pointID, 
												NormalId pointFaceID, 
												NormalId planeFaceID) 
{
	GeoPairConnector* connector = findGeoPairConnector(getPrimitive(pointBody)->getBody(), getPrimitive(planeBody)->getBody(), POINT_PLANE_PAIR, pointID, planeFaceID);

	connector->setPointPlane(*block(pointBody)->getFaceVertex(pointFaceID, pointID), *block(planeBody)->getFaceVertex(planeFaceID, 0), pointID, planeFaceID);
	connector->updateContactPoint();

	if (connector->isIntersecting())
	{
		out.push_back(connector);
	}
	else
	{
		getKernel()->removeConnector(connector);
		delete connector;
	}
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
	bool planeContact = false;

	if (!owner->computeIsColliding(0.0f, planeContact))
	{
		owner->deleteAllConnectors();
		feature[0] = -1;
		feature[1] = -1;
		return false;
	}

	if (owner->inKernel())
	{
		BlockBlockContact::ConnectorArray newConnectors;

		if (planeContact)
			computePlaneContact(newConnectors);
		else
			owner->loadGeoPairEdgeEdge(newConnectors, 0, 1, feature[0] - 6, feature[1] - 6);

		owner->deleteAllConnectors();
		connectors = newConnectors;
	}

	return true;
}

// STUB: STUDIO 0x009ab750
void BlockBlockContactData::loadGeoPairEdgeEdgePlane(
													FixedArray<GeoPairConnector*, 8>& out,
													int edgeBody, 
													int planeBody, 
													int edge0, 
													int edge1) 
{
	NormalId normal0 = owner->block(0)->getEdgeNormal(edge0);
	NormalId normal1 = owner->block(0)->getEdgeNormal(edge1);

	GeoPairConnector* connector = findGeoPairConnector(owner->getPrimitive(edgeBody)->getBody(), owner->getPrimitive(planeBody)->getBody(), EDGE_EDGE_PLANE_PAIR, normal0, normal1);

	const Vector3& planeSize = owner->getPrimitive(planeBody)->getSize();
	const Vector3& edgeSize = owner->getPrimitive(edgeBody)->getSize();

	Block* planeBlock = owner->block(planeBody);
	Block* edgeBlock = owner->block(edgeBody);

	connector->setEdgeEdgePlane(*edgeBlock->getEdgeVertex(edge0), *planeBlock->getEdgeVertex(edge1), normal0, normal1, planeID,
		edgeSize[normal0 % 3], planeSize[normal1 % 3]);
	connector->updateContactPoint();

	out.push_back(connector);
}

// Two statistics counters (STUDIO 0x00f9b720, 0x00f9b724).
static int separatingFaceCount;
static int faceTestsPassedCount;

// returns true if in contact
// STUB: PLAYER 0x00851200
// STUB: STUDIO 0x009a8f10
bool BlockBlockContactData::getBestPlaneEdge(float overlapIgnored, bool& planeContact)
{
#line 931
	RBXASSERT(planeContact == false);

	float bestFaceOverlap = Math::inf();
	float bestEdgeOverlap = Math::inf();
	float lastFeatureOverlap = Math::inf();

	int oldFeature[2] = { feature[0], feature[1] };
	bool wasFaceContact = (oldFeature[0] >= 0 && oldFeature[0] < 6) || (oldFeature[1] >= 0 && oldFeature[1] < 6);

	// Face axes, starting with the one that separated the blocks last time.
	for (int b = separatingBody; b < separatingBody + 2; ++b)
	{
		int i0 = b % 2;
		int i1 = (b + 1) % 2;

		const CoordinateFrame& c0 = owner->getPrimitive(i0)->getBody()->getCoordinateFrameFast();
		const CoordinateFrame& c1 = owner->getPrimitive(i1)->getBody()->getCoordinateFrameFast();

		Vector3 p0p1 = Math::vectorToObjectSpace(c1.translation - c0.translation, c0.rotation);

		const Vector3& extent0 = owner->block(i0)->getExtent();
		const Vector3& extent1 = owner->block(i1)->getExtent();

		for (int a = separatingAxis; a < separatingAxis + 3; ++a)
		{
			int axis = a % 3;

			float projected1;
			BlockBlockContact::boxProjection(c0.rotation.column(axis), c1.rotation, extent1, projected1);

			float overlap;
			if (!BlockBlockContact::updateBestAxis(extent0[axis], p0p1[axis], projected1, overlap, overlapIgnored))
			{
				separatingBody = i0;
				separatingAxis = axis;
				++separatingFaceCount;
				return false;
			}

			if (wasFaceContact && oldFeature[i0] % 3 == axis)
				lastFeatureOverlap = overlap;

			if (bestFaceOverlap > overlap)
			{
				bestFaceOverlap = overlap;
				feature[i0] = p0p1[axis] > 0.0f ? axis : axis + 3;
				feature[i1] = -1;
				separatingBody = i0;
				separatingAxis = axis;
				planeContact = true;
			}
		}
	}

	++faceTestsPassedCount;

	// Keep the previous face unless the new one is clearly better.
	if (wasFaceContact && (feature[0] != oldFeature[0] || feature[1] != oldFeature[1]))
	{
		if (lastFeatureOverlap <= bestFaceOverlap * 1.01f)
		{
			bestFaceOverlap = lastFeatureOverlap;
			feature[0] = oldFeature[0];
			feature[1] = oldFeature[1];
		}
	}

	const CoordinateFrame& c0 = owner->getPrimitive(0)->getBody()->getCoordinateFrameFast();
	const CoordinateFrame& c1 = owner->getPrimitive(1)->getBody()->getCoordinateFrameFast();

	Vector3 p0p1 = c1.translation - c0.translation;

	const Vector3& extent0 = owner->block(0)->getExtent();
	const Vector3& extent1 = owner->block(1)->getExtent();

	// Edge-edge axes.
	for (int i = 0; i < 3; ++i)
	{
		for (int j = 0; j < 3; ++j)
		{
			Vector3 cross = c0.rotation.column(i).cross(c1.rotation.column(j));

			if (cross.unitize() <= 0.001f)
				return planeContact;

			float projected0;
			BlockBlockContact::boxProjection(cross, c0.rotation, extent0, projected0);
			float projected1;
			BlockBlockContact::boxProjection(cross, c1.rotation, extent1, projected1);

			float distance = p0p1.dot(cross);

			float overlap;
			if (!BlockBlockContact::updateBestAxis(projected0, distance, projected1, overlap, overlapIgnored))
				return false;

			if (bestEdgeOverlap > overlap)
			{
				bestEdgeOverlap = overlap;

				if (bestFaceOverlap > overlap * 10.0f)
				{
					if (distance > 0.0f)
					{
						feature[0] = owner->block(0)->getClosestEdge(c0.rotation, static_cast<NormalId>(i), cross) + 6;
						feature[1] = owner->block(1)->getClosestEdge(c1.rotation, static_cast<NormalId>(j), -cross) + 6;
					}
					else
					{
						feature[0] = owner->block(0)->getClosestEdge(c0.rotation, static_cast<NormalId>(i), -cross) + 6;
						feature[1] = owner->block(1)->getClosestEdge(c1.rotation, static_cast<NormalId>(j), cross) + 6;
					}

					planeContact = false;
				}
			}
		}
	}

	return true;
}

////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////
//
//
//	BlockBlock::computePlaneContact (& helper functions)
//

// returns number of contact points
// STUB: STUDIO 0x009acc50
int BlockBlockContactData::computePlaneContact(FixedArray<GeoPairConnector*, 8>& out) 
{
	if (feature[0] >= 0)
	{
		planeBody = 0;
		otherBody = 1;
		planeID = feature[0];
	}
	else
	{
		planeBody = 1;
		otherBody = 0;
		planeID = feature[1];
	}

	const CoordinateFrame& otherFrame = owner->getPrimitive(otherBody)->getBody()->getCoordinateFrameFast();
	const CoordinateFrame& planeFrame = owner->getPrimitive(planeBody)->getBody()->getCoordinateFrameFast();

	CoordinateFrame otherInPlane = planeFrame.inverse() * otherFrame;

	Block* otherBlock = owner->block(otherBody);
	Block* planeBlock = owner->block(planeBody);

	otherPlaneID = Math::getClosestObjectNormalId(-Math::getWorldNormal(static_cast<NormalId>(planeID), planeFrame), otherFrame.rotation);

	Vector2 planeRect = planeBlock->getProjectedVertex(*planeBlock->getFaceVertex(static_cast<NormalId>(planeID), 0), static_cast<NormalId>(planeID));

	Vector2 otherQuad[4];
	for (int i = 0; i < 4; ++i)
	{
		Vector3 vertex = otherInPlane.pointToWorldSpace(*otherBlock->getFaceVertex(static_cast<NormalId>(otherPlaneID), i));
		otherQuad[i] = planeBlock->getProjectedVertex(vertex, static_cast<NormalId>(planeID));
	}

	return intersectRectQuad(out, planeRect, otherQuad);
}

///////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////

// STUB: STUDIO 0x009ac730
int BlockBlockContactData::intersectRectQuad(FixedArray<GeoPairConnector*, 8>& out, Vector2& planeRect, Vector2 (&otherQuad)[4])
{
	bool quadInside[4] = { true, true, true, true };
	bool insideRectSide[4][4];

	for (int i = 3; i >= 0; --i)
	{
		if (otherQuad[i].y <= planeRect.y)
		{
			insideRectSide[0][i] = true;
		}
		else
		{
			insideRectSide[0][i] = false;
			quadInside[i] = false;
		}
		if (otherQuad[i].x >= -planeRect.x)
		{
			insideRectSide[1][i] = true;
		}
		else
		{
			insideRectSide[1][i] = false;
			quadInside[i] = false;
		}
		if (otherQuad[i].y >= -planeRect.y)
		{
			insideRectSide[2][i] = true;
		}
		else
		{
			insideRectSide[2][i] = false;
			quadInside[i] = false;
		}
		if (otherQuad[i].x <= planeRect.x)
		{
			insideRectSide[3][i] = true;
		}
		else
		{
			insideRectSide[3][i] = false;
			quadInside[i] = false;
		}
	}

	int found = 0;

	for (int i = 3; i >= 0; --i)
	{
		if (quadInside[i])
		{
			owner->loadGeoPairPointPlane(out, otherBody, planeBody, i, static_cast<NormalId>(otherPlaneID), static_cast<NormalId>(planeID));
			++found;
		}
	}

	if (found == 4)
		return 4;

	Vector2 rect[4];
	rect[0] = Vector2(planeRect.x, planeRect.y);
	rect[1] = Vector2(-planeRect.x, planeRect.y);
	rect[2] = Vector2(-planeRect.x, -planeRect.y);
	rect[3] = Vector2(planeRect.x, -planeRect.y);

	bool rectInside[4] = { true, true, true, true };
	bool insideQuadSide[4][4];

	for (int i = 3; i >= 0; --i)
	{
		Vector2 edge = otherQuad[(i + 3) % 4] - otherQuad[i];

		for (int j = 0; j < 4; ++j)
		{
			Vector2 delta = rect[j] - otherQuad[i];

			if (delta.y * edge.x - delta.x * edge.y >= 0.0f)
			{
				insideQuadSide[i][j] = true;
			}
			else
			{
				insideQuadSide[i][j] = false;
				rectInside[j] = false;
			}
		}
	}

	bool noQuadPoints = (found == 0);

	for (int j = 0; j < 4; ++j)
	{
		if (rectInside[j])
		{
			owner->loadGeoPairPointPlane(out, planeBody, otherBody, j, static_cast<NormalId>(planeID), static_cast<NormalId>(otherPlaneID));
			++found;
		}
	}

	if (noQuadPoints && found == 4)
		return 4;

	for (int i = 0; i < 4; ++i)
	{
		for (int v = 3; v >= 0; --v)
		{
			int k = (v + 3) % 4;

			if (insideRectSide[i][v] != insideRectSide[i][k] &&
				insideQuadSide[v][i] != insideQuadSide[v][(i + 1) % 4])
			{
				loadGeoPairEdgeEdgePlane(out, otherBody, planeBody,
					owner->block(otherBody)->faceVertexToEdge(static_cast<NormalId>(otherPlaneID), k),
					owner->block(planeBody)->faceVertexToEdge(static_cast<NormalId>(planeID), i));
				++found;
			}
		}
	}

#line 1250
	RBXASSERT(found <= 8);
	return found;
}
}
// --- end of 2016 members ---
