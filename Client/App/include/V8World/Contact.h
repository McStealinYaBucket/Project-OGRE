/* V8World/Contact.h -- October 2013 (broadphase contact edge).
   Evidence: Contact C2 0x55DCAC / D2 0x55DD38; layout = Edge base + 16B
     (+32=-2, +36=-1, +40=0, +44 heap ptr); SpatialHash<Primitive,Contact,
     ContactManager,4> instantiation (TreeNode/SpatialNode messages).
   +36 is the SleepStage stepping/touching index (IndexArray slot,
   SleepStage::changeContactState 0x59Fxxx fastRemoves/appends by it,
   C2 -1): named steppingIndex. Edge base is now the binary 32B, so
   member offsets below are binary-exact (pads shrunk accordingly).
   DELTAS: member NAMES unmapped except steppingIndex (values exact);
   D2 heap-free unmapped (default dtor; no heap set in tree).
   Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8world/Contact.h (path inferred) */

#pragma once
#include "V8Tree/Instance.h"

#ifndef CONTACT_ARRAY_SIZE
#define CONTACT_ARRAY_SIZE 40	// FixedArray<..., 40ul> in the iOS names
#endif
namespace RBX { class ContactConnector; class GeoPairConnector; class Ball; class Block; class Poly; }
#include "V8World/Edge.h"
#include "decomp.h"
#include "V8Kernel/ContactConnector.h"
#include "Util/FixedArray.h"
#include "Util/G3DCore.h"
#include "Util/NormalId.h"
#include "Util/Math.h"

namespace RBX {

	class SleepStage;

	// mac: 0x55DFEC (batch250: clamp 0..2 pair + same-side min / split
	// sum-1; 2016-verbatim, disasm-identical; fminf spelled via
	// ternaries per the VS2012 toolchain rule).
	float calculateFriction(float c0, float c1);

	// 12B heap triple written by onPrimitiveContactParametersChanged
	// (0x55E06E, batch248): [0] min override elasticity, [1] scaled by
	// the elastic multiplier, [2] combined friction. Owned by the
	// Contact (news on first generateData, freed in D2).
	struct ContactData {
		float elasticBase;
		float elasticScaled;
		float friction;
	};

	class RBXBaseClass Contact : public Edge
	{
	public:
		typedef bool (Contact::*ProximityTest)(float);

	public:
		Contact(Primitive* p0, Primitive* p1)
			: Edge(p0, p1)
			, contactFlagA(-2)
			, steppingIndex(-1)
			, numTouchCycles(0)
			, heapData(NULL)
		{}
		virtual ~Contact();

		// Edge vtbl+20 (Primitive::insertEdge 0x590516 routes CONTACT to the
		// contacts lists). Body here so Contact stays concrete under the
		// new pure-virtual base.
		virtual int getEdgeType() const { return CONTACT; }

		// SleepStage IndexArray slot (+36; changeContactState 0x59Fxxx).
		// Private with SleepStage friendship (same pattern as
		// Body::leafBodyIndex/KernelData).
		int getSteppingIndex() const { return steppingIndex; }
		// 2016 shape (IndexArray hook for the Sleep stepping/touching
		// lists; binary instantiation 0x5A0532).
		int& steppingIndexFunc() { return steppingIndex; }
		// Collision-signal gate (SleepStage::changeContactState fires
		// World::onPrimitiveCollided only while this is < 3; 2016 name;
		// binary reads +40 as int16 <= 2 -- same values. Incremented by
		// the contact generate-data path (section 123+); C2 0 here).
		int getNumTouchCycles() const { return numTouchCycles; }
		// mac: 0x55DDBA (108B, batch276: count/getter loop calling reset()
		// per linked connector; recounts each iteration; void return
		// per the return-value DELTA precedent -- binary returns the
		// last count, unobserved by the sole caller
		// (notifyAssemblyPrimitiveMoved)).
		void primitiveMovedExternally();
		// Binary vtbl slots 13/14 (batch283; base holds
		// __cxa_pure_virtual there). Non-pure 0/NULL defaults here
		// (LOUD DELTA): purity would brick direct construction until
		// the Poly era completes the override set (BallPoly/
		// PolyPoly inherit these defaults -- queued with PolyContact
		// + PolyConnector). Our vtable also lacks the 4 stepper
		// virtuals between generateData and these (deleteAllConnectors/
		// stepContact/computeIsCollidingUi/computeIsColliding --
		// stepper era), so slot numbers differ; by-name dispatch is
		// unaffected (Edge.h precedent).
		virtual int numConnectors() const { return 0; }
		virtual ContactConnector* getConnector(int i) { (void)i; return NULL; }
		// mac: 0x55E1AC (51B, batch584: getKernel + Kernel::removeConnector
		// + virtual-D0 free if non-null; NON-virtual, direct-called).
		// Requires a staged contact (binary-identical AV on NULL
		// kernel -- Kernel-stage era owns live-delete tests).
		void deleteConnector(ContactConnector* connector);
		// Binary vtbl slot 9 (base pure; BallPoly/PolyPoly inherit this
		// default -- Poly era queued). Empty default (LOUD DELTA vs
		// pure, same precedent as the count/getter pair).
		virtual void deleteAllConnectors() {}
		// mac: 0x562AA8 (127B, batch596: staged-assert :57 + virtual
		// deleteAllConnectors + IPipelined::removeFromKernel).
		// Binary vtbl slot 5 (our position differs -- stepper slots
		// missing; by-name dispatch unaffected). Defined here as in 2013
		// (assert Contact.h:57; the prior tree had it in Contact.cpp).
		// STUB: PLAYER 0x007b8ec0
		// STUB: STUDIO 0x008d5860
		virtual void removeFromKernel()
		{
			RBXASSERT(getKernel() != NULL);  // Contact.h:57 "getKernel()"
			deleteAllConnectors();
			IPipelined::removeFromKernel();
		}
		// mac: 0x55E1E0 (batch275: heap triple alloc + onParam; all
		// per-type overrides except BlockBlock forward here).
		virtual void generateDataForMovingAssemblyStage();
		// mac: 0x55E06E (317B, batch248: friction/elasticity combine into
		// the heap triple; +316/+320 override arms).
		void onPrimitiveContactParametersChanged();
		// Test view of the heap triple (NULL until generateData runs).
		const ContactData* getContactData() const { return heapData; }

	private:
		friend class SleepStage;
		int contactFlagA;    // +32 (-2).
		int steppingIndex;   // +36 (-1).
		short numTouchCycles;  // 0x24, 16-bit (Contact ctor 0x008507e4 mov word; changeContactState cmp word)
		ContactData* heapData;  // +44 (news on generateData; D2 frees).
	public:	// --- 2016 members 2013 code calls (wave 25; no data, no new virtual slots) ---
		void putInKernel(Kernel* _kernel) {
	STUB(0x7d00000f);
}
		Body* getBody(int i);
		enum ContactType
			{
			Contact_Simple,
			Contact_Cell,
			Contact_Buoyancy,
			};
		bool computeIsAdjacentUi(float spaceAllowed);
		bool computeIsCollidingUi(float overlapIgnored);
		static bool isContact(Edge* e) {return (e->getEdgeType() == Edge::CONTACT);}
		bool step(int uiStepId);
		void invalidateContactCache();
		ContactParams* getContactParams(void) {
	STUB(0x7d00000e);
	return 0;
}
		bool isInContact() {
	STUB(0x7d00000d);
	return bool();
}
		ContactType getContactType() const { return Contact_Simple; }
	// --- end of 2016 members ---
	};

	// All five concrete contacts below are sized by their construction sites
	// in ContactManager::createContact (session 111/115 evidence) and carry
	// the binary's exact init values.  Offsets are binary-exact (Edge is
	// the binary 32B); VALUES and TOTALS are exact.  Solver/stepper
	// behavior is unported (nothing in the tree steps contacts).

	// BlockBlock pair store (overlays the 0x94 solver block at +48:
	// 76B unmapped + FixedArray<GeoPairConnector*,8> @+76 (whose num
	// doubles as the +108 count) + 32B unmapped + owner @+144).
	// generateData value-inits the whole block (num 0, owner set).
	class BlockBlockContact;
	struct BlockBlockContactData
	{
		char unknown0[76];
		FixedArray<GeoPairConnector*, 8> connectors;
		char unknown112[32];
		BlockBlockContact* owner;  // +144 (owner+44 = ContactParams).
		// mac: 0x55EC88 (389B, batch308: match-hit fastRemove + rebind,
		// else pool-new + ContactConnector C2 + kernel insert).
		GeoPairConnector* findGeoPairConnector(Body* b0, Body* b1,
			GeoPairType pairType, int id0, int id1);
		int numConnectors() const { return (int)connectors.size(); }
		ContactConnector* getConnector(int i) { return connectors[i]; }
	public:	// --- 2016 members 2013 code calls (wave 25; no data, no new virtual slots) ---
		void clearConnectors( void );
		bool stepContact();
		void loadGeoPairEdgeEdgePlane( int edgeBody, int planeBody, int edge0, int edge1 );
		bool getBestPlaneEdge(float overlapIgnored, bool& planeContact);
		int computePlaneContact(void);
		int intersectRectQuad(Vector2& planeRect, Vector2 (&otherQuad)[4]);
	// --- end of 2016 members ---
	};

	// mac: 0x56BF20 (95B) / 0x56BD48 (95B): Contact(p0,p1) + ptr@+48 = NULL.
	// Total 52B (52B CHECK pinned).
	class BallBallContact : public Contact, public Allocator<BallBallContact>
	{
	public:
		// STUB: PLAYER 0x007b8e40
		BallBallContact(Primitive* p0, Primitive* p1)
			: Contact(p0, p1)
			, connector48(NULL)
		{}
		// mac: 0x55E4BA (batch275: forwards to the base).
		virtual void generateDataForMovingAssemblyStage()
		{
			Contact::generateDataForMovingAssemblyStage();
		}
		// mac: 0x562B74 (count = ptr != 0) / 0x55E21C (get = ptr, index
		// ignored -- binary-verbatim). Single-connector store at +48
		// (was int48; same 0 bits, pointer-typed per the bodies).
		// FUNCTION: PLAYER 0x007b9050 FOLDED
		// FUNCTION: STUDIO 0x008d59f0 FOLDED
		virtual int numConnectors() const { return connector48 != NULL; }
		// FUNCTION: PLAYER 0x00850a40 FOLDED
		// FUNCTION: STUDIO 0x009a8770 FOLDED
		virtual ContactConnector* getConnector(int i) { (void)i; return connector48; }
		// mac: 0x55E228 (42B, batch584: deleteConnector(+48) + null).
		virtual void deleteAllConnectors();
	private:
		GeoPairConnector* connector48;  // +48 (NULL).
	public:	// --- 2016 members 2013 code calls (wave 25; no data, no new virtual slots) ---
		Ball* ball(int i);
		bool computeIsColliding(float overlapIgnored);
		bool stepContact();
	// --- end of 2016 members ---
	};

	class BallBlockContact : public Contact, public Allocator<BallBlockContact>
	{
	public:
		// STUB: PLAYER 0x007b8fe0
		BallBlockContact(Primitive* p0, Primitive* p1)
			: Contact(p0, p1)
			, connector48(NULL)
		{}
		// Batch275: forwards to the base.
		virtual void generateDataForMovingAssemblyStage()
		{
			Contact::generateDataForMovingAssemblyStage();
		}
		// mac: 0x562BC8 / 0x55E4C4 (batch582: same single-pointer shape as
		// BallBall).
		// FUNCTION: PLAYER 0x007b9050 FOLDED
		// FUNCTION: STUDIO 0x008d59f0 FOLDED
		virtual int numConnectors() const { return connector48 != NULL; }
		// FUNCTION: PLAYER 0x00850a40 FOLDED
		// FUNCTION: STUDIO 0x009a8770 FOLDED
		virtual ContactConnector* getConnector(int i) { (void)i; return connector48; }
		// mac: 0x55E4D0 (42B, batch584: identical twin of BallBall's).
		virtual void deleteAllConnectors();
	private:
		GeoPairConnector* connector48;  // +48 (NULL).
	public:	// --- 2016 members 2013 code calls (wave 25; no data, no new virtual slots) ---
		Primitive* ballPrim();
		Primitive* blockPrim();
		Ball* ball();
		Block* block();
		bool computeIsColliding(
			int& onBorder, 
			Vector3int16& clip, 
			Vector3& projectionInBlock, 
			float overlapIgnored);
		bool computeIsColliding(float overlapIgnored);
		bool stepContact();
	// --- end of 2016 members ---
	};

	// mac: 0x5611DA (127B): the binary chains Edge (skipping Contact C2), but its
	// five words (+32=-2, +36=-1, +40w=0, +44=0, +48=0) are EXACTLY our
	// Contact ctor inits plus connector48 -- same net state through our chain.
	// Total 52B.
	class BlockBlockContact : public Contact, public Allocator<BlockBlockContact>
	{
	public:
		// FUNCTION: PLAYER 0x00853750
		// FUNCTION: STUDIO 0x009ab400
		BlockBlockContact(Primitive* p0, Primitive* p1)
			: Contact(p0, p1)
			, solverData(NULL)
		{}
		~BlockBlockContact();
		// Batch275: base triple + 148B solver block at +48 (sparse
		// init pattern transcribed verbatim; padding memset-zeroed for
		// determinism -- binary leaves it fresh-heap garbage, which no
		// reader may depend on).
		virtual void generateDataForMovingAssemblyStage();
		// mac: 0x55EBD6 (178B, batch308: myData && contactParams assert,
		// then the Data find; NULL when ungenerated).
		GeoPairConnector* findGeoPairConnector(Body* b0, Body* b1,
			GeoPairType pairType, int id0, int id1);
		// mac: 0x5612CC / 0x55EA20 (batches 302/582: myData null -> 0/NULL;
		// FFlag::BlockBlockNarrowPhaseRefactor true arm reads the
		// refactor-layout count (layout unmapped -- loud RBXASSERT +
		// legacy fallthrough; flag BSS-false). Binary vtbl slots 13/14.
		virtual int numConnectors() const;
		virtual ContactConnector* getConnector(int i);
		// mac: 0x562BDA (32B, batch584: FFlag dispatch to Orig/FFlag arms
		// below). Binary vtbl slot 9.
		virtual void deleteAllConnectors();
		static int pairMisses;
		// Typed myData overlay (public: tests reach it the way
		// generate-data code does; binary has no access control).
		BlockBlockContactData* myData()
		{
			return reinterpret_cast<BlockBlockContactData*>(solverData);
		}
		const BlockBlockContactData* myData() const
		{
			return reinterpret_cast<const BlockBlockContactData*>(solverData);
		}
	private:
		// mac: 0x55EA6C Orig / 0x55EB18 FFlag (batch584: per-element
		// deleteConnector + count zero; FFlag arm reads the unmapped
		// refactor layout -- loud assert + Orig fallthrough).
		void deleteAllConnectorsOrig();
		void deleteAllConnectorsFFlag();
		// 148B solver block (binary operator new(0x94) at +48):
		// [18]=0, [30]=[31]=-1 (indices), [36]=this (back-pointer);
		// rest unmapped solver state.
		char* solverData;  // +48 (NULL until generateData).
	public:	// --- 2016 members 2013 code calls (wave 25; no data, no new virtual slots) ---
		typedef RBX::FixedArray<GeoPairConnector*, 8> ConnectorArray;
		Block* block(int i);
		void loadGeoPairEdgeEdge(
			int b0, 
			int b1, 
			int edge0, 
			int edge1);
		void loadGeoPairPointPlane(
			int pointBody, 
			int planeBody, int pointID, 
			NormalId pointFaceID, 
			NormalId planeFaceID);
		bool getBestPlaneEdge(float overlapIgnored, bool& planeContact);
		int intersectRectQuad(Vector2& planeRect, Vector2 (&otherQuad)[4]);
		bool computeIsColliding(float overlapIgnored, bool& planeContact);
		bool computeIsColliding(float overlapIgnored);
		bool stepContact();
		static float pairHitRatio();
		static float featureHitRatio();
		inline static void boxProjection(const Vector3& normal0, const Matrix3& R1, const Vector3& extent1, float& projectedExtent) 
			{
			Vector3 temp = Math::vectorToObjectSpace(normal0, R1);
			projectedExtent =		std::abs(	extent1[0] * temp[0]	)
			+	std::abs(	extent1[1] * temp[1]	)
			+	std::abs(	extent1[2] * temp[2]	);
			}
		inline static bool updateBestAxis(float proj0, float p0p1, float proj1, float& _overlap, float overlapIgnored) 
			{
			// no overlap along this axis - bail, not in contact
			_overlap =  proj0 + proj1 - std::abs(p0p1);
			return (_overlap > overlapIgnored);
			}
		bool geoFeaturesOverlap(
			int pointBody,
			int planeBody, 
			int pointID, 
			NormalId pointFaceID, 
			NormalId planeFaceID);
	// --- end of 2016 members ---
	};

	// BallPolyContact and PolyPolyContact derive from PolyContact, in headers of their own (V8World/PolyContact.h:
	// its FixedArray<PolyConnector*,40> is the 160 bytes at +0x30 and the count at +0xd0).

	// Each contact class's pool operator new, called by ContactManager::createContact (PLAYER 0x007b9120).

	// TEMPLATE: PLAYER 0x007b7170
	// ??2?$Allocator@VBallBallContact@RBX@@@RBX@@SAPAXI@Z

	// TEMPLATE: PLAYER 0x007b71f0
	// ??2?$Allocator@VBallBlockContact@RBX@@@RBX@@SAPAXI@Z

	// TEMPLATE: PLAYER 0x007b7270
	// ??2?$Allocator@VBlockBlockContact@RBX@@@RBX@@SAPAXI@Z

	// TEMPLATE: PLAYER 0x007b72f0
	// ??2?$Allocator@VBallPolyContact@RBX@@@RBX@@SAPAXI@Z

	// TEMPLATE: PLAYER 0x007b7370
	// ??2?$Allocator@VPolyPolyContact@RBX@@@RBX@@SAPAXI@Z

	// TEMPLATE: PLAYER 0x007b89e0
	// ??0?$Allocator@VBallBallContact@RBX@@@RBX@@QAE@XZ

	// TEMPLATE: PLAYER 0x007b8ac0
	// ??0?$Allocator@VBallBlockContact@RBX@@@RBX@@QAE@XZ

} // namespace RBX
