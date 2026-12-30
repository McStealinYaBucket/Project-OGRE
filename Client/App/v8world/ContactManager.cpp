/* App/v8world/ContactManager.cpp -- October 2013 (ctor/dtor shell).
   Bodies are stubs: the sizes, the (World*) ctor signature and the World+184
   raw-pointer wiring are binary-proven; the SpatialHash / pair-callback work
   is not decompiled yet (see include/V8World/ContactManager.h). */

#include "stdafx.h"
#include "decomp.h"

#include "V8World/ContactManager.h"
#include "FastLog.h"
DYNAMIC_FASTFLAG(ContactManagerOptimizedQueryExtents)
FASTFLAG(DeferredContacts)
FASTINT(IntersectingOthersCallsAllowedOnSpawn)
#include "V8World/ContactManagerSpatialHash.h"
#include "V8World/Primitive.h"
#include "V8World/Geometry.h"
#include "V8World/Contact.h"
#include "V8World/BallPolyContact.h"
#include "V8World/PolyPolyContact.h"
#include "V8World/World.h"
#include "Util/Extents.h"
#include "Util/FastFlags.h"
#include "G3D/Array.h"
#include "rbx/Debug.h"
#include <algorithm>

namespace RBX {

	// mac: 0x563FAC (62B) -- defined below; used by getPrimitivesTouchingExtents.
	static void appendIfTouching(Primitive* prim, const Extents& extents,
		G3D::Array<Primitive*, 10, 32>& out);

	// mac: 0x563626 (C1 0x56361C is the 9-byte C1 thunk).
	// FUNCTION: PLAYER 0x007b63a0
	// FUNCTION: STUDIO 0x008d2550
	ContactManager::ContactManager(World* world)
		: spatialHash(new ContactManagerSpatialHash(world, this))
		, myMegaClusterPrim(NULL)
		, world(world)
		, byte52(0)
		, profiler(new Profiling::CodeProfiler("Broadphase"))
	{
	}

	// mac: 0x563774: vptr reset (implicit), ~SpatialHash + delete spatialHash,
	// profiler via vtab, delete both sets, ~ConcurrencyValidator.
	// FUNCTION: PLAYER 0x007bb5e0
	// FUNCTION: STUDIO 0x008d7f80
	ContactManager::~ContactManager()
	{
		delete spatialHash;
	}

	// STUB: PLAYER 0x007bb6c0
	// STUB: STUDIO 0x008d8060
	void ContactManager::terrainCellChanged(const Voxel::CellChangeInfo& info)
	{
		STUB(0x007bb6c0);
	}

	// mac: 0x565536 (190B).  MEGACLUSTER prims (type 10) land in myMegaClusterPrim
	// (+20); the terrain FastLog line + Voxel::Grid::connectListener hookup
	// are unported (voxel/log modules -- only reachable for megacluster
	// prims, which no green path creates).  Every prim then enters the hash
	// with createContacts = (FFlag::DeferredContacts == 0).
	// STUB: PLAYER 0x007bc270
	// STUB: STUDIO 0x008d8c10
	void ContactManager::onPrimitiveAdded(Primitive* prim)
	{
		if (prim->getGeometryType() == Primitive::GEOMETRY_MEGACLUSTER)
		{
			myMegaClusterPrim = prim;
			// DELTA: FastLog terrain line + Voxel::Grid::connectListener.
		}
		spatialHash->onPrimitiveAdded(prim, FFlag::DeferredContacts == 0);
	}

	// mac: 0x565616 (186B).
	// STUB: PLAYER 0x007bc2f0
	// STUB: STUDIO 0x008d8ce0
	void ContactManager::onPrimitiveRemoved(Primitive* prim)
	{
		if (prim->getGeometryType() == Primitive::GEOMETRY_MEGACLUSTER)
		{
			// DELTA: FastLog terrain line + Voxel::Grid::disconnectListener
			// (same gate/modules as onPrimitiveAdded).
			myMegaClusterPrim = NULL;
		}
		spatialHash->primitiveRemoved(prim);
	}

	void ContactManager::updatePrimitiveForTest(Primitive* prim)
	{
		spatialHash->primitiveExtentsChanged(prim, prim->getFastFuzzyExtents());
	}

	// mac: 0x5656D0 (32B).
	void ContactManager::onPrimitiveExtentsChanged(Primitive* prim)
	{
		spatialHash->onPrimitiveExtentsChanged(prim);
	}

	// mac: 0x563F30 (124B).  Scratch-clears, fills via the hash walk (maxCount 0
	// = unlimited), then re-filters every scratch member by fuzzy-extents
	// overlap into out.  The second loop walks scratch's own bucket chain in
	// the binary; public iterators follow the same chain in the same order
	// (see the LAYOUT_AUDIT note with the boost table proof).
	void ContactManager::getPrimitivesTouchingExtents(const Extents& extents,
		const Primitive* ignorePrim, int maxCount,
		G3D::Array<Primitive*, 10, 32>& out)
	{
		scratch.clear();
		spatialHash->getPrimitivesTouchingGrids(extents, ignorePrim,
			(unsigned long)maxCount, scratch);
		for (boost::unordered_set<Primitive*>::iterator it = scratch.begin();
			it != scratch.end();
			++it)
		{
			appendIfTouching(*it, extents, out);
		}
	}

	// mac: 0x563ABE (823B).  The MEGACLUSTER assert is ContactManager.cpp:534 in
	// the binary; the "0" asserts are :558 ( Ball-family fallthrough) and
	// :573 (Block-family fallthrough).  Ordering by collide type first (v6
	// holds the lower, v3 the higher) makes (2,1)-style inversions
	// unreachable -- the switch only ever sees t0 <= t1.


















































































































































































































































































































































































































	// FUNCTION: PLAYER 0x007b9120
	// STUB: STUDIO 0x008d5ac0
	Contact* ContactManager::createContact(Primitive* p0, Primitive* p1)
	{
		RBXASSERT(p0->getGeometryType() != Geometry::GEOMETRY_MEGACLUSTER && p1->getGeometryType() != Geometry::GEOMETRY_MEGACLUSTER);
		if (p0->getCollideType() > p1->getCollideType()) std::swap(p0, p1);
		int t0 = p0->getCollideType();
		int t1 = p1->getCollideType();
		switch (t0) {
		case 1:
			switch (t1)
			{
			case 1:
				return new BallBallContact(p0, p1);
			case 2:
				return new BallBlockContact(p0, p1);
			case 3:
				return new BallPolyContact(p0, p1);
			default:









				RBXASSERT(0);
				return NULL;
			}
		case 2:
			switch (t1)
			{
			case 2:
				return new BlockBlockContact(p0, p1);
			case 3:
				return new PolyPolyContact(p0, p1);
			default:




				RBXASSERT(0);
				return NULL;
			}
		case 3:
			return new PolyPolyContact(p0, p1);
		default:
			RBXCRASH("ContactManager::createContact");
			return NULL;
		}
	}
	// STUB: PLAYER 0x007b9490
	void ContactManager::onPrimitiveGeometryChanged(Primitive* prim)
	{
		STUB(0x007b9490);
	}

	// mac: 0x56539A (185B).  Verbatim for the shipped (flag-off) path.
	// DELTA: the flag-on path calls Assembly::getConstPrimitiveAssembly,
	// Assembly::computeIsGrounded, Mechanism::getConstMovingAssemblyRoot and
	// World::getSpatialFilter -- none of those types exist in the tree
	// (Assembly/Mechanism are whole unported modules), so with the flag on
	// this correctly does nothing yet.  The flag defaults off (see
	// FastFlags.cpp), matching the shipped 2013 client.
	void ContactManager::onNewPair(Primitive* p0, Primitive* p1)
	{
		if (!FFlag::DeferredContacts)
		{
			Contact* contact = createContact(p0, p1);
			world->insertContact(contact);
			return;
		}
		// Flag-on Assembly/Mechanism grounded dance: unported (see above).
	}










	// mac: 0x565454 (226B).
	// FUNCTION: PLAYER 0x007b35f0
	// STUB: STUDIO 0x008cf670
	void ContactManager::releasePair(Primitive* p0, Primitive* p1)
	{
		if (p0 == NULL || p1 == NULL)
			return;
		if (p0->getGeometryType() == Primitive::GEOMETRY_MEGACLUSTER
			|| p1->getGeometryType() == Primitive::GEOMETRY_MEGACLUSTER)
		{
			Contact* contact;
			while ((contact = Primitive::getContact(p0, p1)) != NULL)
				world->destroyContact(contact);
			return;
		}
		Contact* contact = Primitive::getContact(p0, p1);
		if (contact != NULL)
		{
			world->destroyContact(contact);
			return;
		}
		RBXASSERT(0);
	}

	// mac: 0x563FAC (62B).  File-static in the binary (the symbol is literally
	// `sub_563FAC`), so the NAME is invented and the address is the identity.
	// The broadphase overlap filter used by getPrimitivesTouchingExtents'
	// MegaCluster path (0x563F93): append the candidate when the query
	// extents overlap-or-touch its cached fuzzy extents, else skip it.
	// G3D::Array<Primitive*,10,32>::append takes `const T&`, so the local
	// copy (var_4 in the disasm) is exactly what the binary builds.
	static void appendIfTouching(
		Primitive* prim,
		const Extents& extents,
		G3D::Array<Primitive*, 10, 32>& out)
	{
		if (extents.overlapsOrTouches(prim->getFastFuzzyExtents()))
			out.append(prim);
	}

} // namespace RBX

// Pool sizes pushed to each Allocator<T>::operator new in createContact (0x007b9120).
DECOMP_SIZE_ASSERT(RBX::BallBallContact, 0x30);
DECOMP_SIZE_ASSERT(RBX::BallBlockContact, 0x30);
DECOMP_SIZE_ASSERT(RBX::BlockBlockContact, 0x30);
DECOMP_SIZE_ASSERT(RBX::BallPolyContact, 0xd0);
DECOMP_SIZE_ASSERT(RBX::PolyPolyContact, 0xd4);

// Fast variables 2013 registers from this object (initializers from PLAYER 0x00a7ba70, STUDIO 0x00b2e630).
#include "FastLog.h"
FASTFLAGVARIABLE(PhysicsRemoveWorldAssemble_US16512, false)
FASTFLAGVARIABLE(ChunkAndDeferVoxelUpdates, true)
DYNAMIC_LOGVARIABLE(DeferredVoxelUpdates, 0)

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX {





}

// --- 2016 members 2013 code calls: functions ours lacked (wave 25; from the March 2016 source, STUB until the bytes agree) ---
#include "V8World/PolyCellContact.h"
#include "V8World/BallCellContact.h"




#include "V8World/Assembly.h"
#include "V8World/Joint.h"
#include "V8world/Mechanism.h"
#include "V8World/SpatialFilter.h"
#include "Util/Profiling.h"
#include "V8DataModel/MegaCluster.h"
#include "V8World/MegaClusterPoly.h"

#include "v8world/Buoyancy.h"
#include "Voxel/Grid.h"
#include "rbx/DenseHash.h"
#include "v8world/Tolerance.h"


#include <boost/math/special_functions/fpclassify.hpp>

#include "rbx/Profiler.h"
#include "decomp.h"
namespace RBX {
void ContactManager::fastClear()
{
	STUB(0x7d0001fc);
}

void ContactManager::doStats()			// spit out hash stats
{
	STUB(0x7d0001fb);
}

bool ContactManager::intersectingMySimulation(Primitive* check, RBX::SystemAddress myLocalAddress, float overlapIgnored)
{
	RBXASSERT_FISHING(check->getNetworkOwner() != myLocalAddress);

	if (Assembly* assembly = check->getAssembly()) {
		Contact* c = check->getFirstContact();
		while (c) {
			Primitive* other = c->otherPrimitive(check);
			
			if (Assembly* otherAssembly = other->getAssembly()) {
				if (	(otherAssembly != assembly)
					&&	(otherAssembly->getAssemblyPrimitive()->getNetworkOwner() == myLocalAddress)
					&&	(c->computeIsCollidingUi(overlapIgnored))	)
				{
					return true;
				}
			}
			c = check->getNextContact(c);
		}
	}
	return false;
}

bool ContactManager::intersectingOthers(Primitive* check, const std::set<Primitive*>& checkSet, float overlapIgnored)
{
	STUB(0x7d0001fa);
	return bool();
}

shared_ptr<const Instances> ContactManager::getPartCollisions(Primitive* check)
{
	STUB(0x7d0001f9);
	return shared_ptr<const Instances>();
}

//- void ContactManager::getPrimitivesOverlapping(const Extents& extents, DenseHashSet<Primitive*>& result)
//- {
//- STUB(0x7d0001f8);
//- }

//- Primitive* ContactManager::getSlowHit(	const G3D::Array<Primitive*>& primitives,
//- const RbxRay& unitRay,
//- const G3D::Array<const Primitive*>& ignorePrim,
//- const HitTestFilter* filter,
//- Vector3& hitPoint,
//- Vector3& surfaceNormal,
//- PartMaterial& surfaceMaterial,
//- float maxDistance,
//- bool& stopped) const
//- {
//- STUB(0x7d0001f7);
//- return 0;
//- }

// STUB: PLAYER 0x007b59d0
// STUB: STUDIO 0x008d1c70
Primitive* ContactManager::getHit(	const RbxRay& worldRay, 
									const std::vector<const Primitive*>* ignorePrim,
									const HitTestFilter* filter,
                                    Vector3& hitPoint,
									bool terrainCellsAreCubes,
                                    bool ignoreWater,
                                    Vector3& surfaceNormal,
                                    PartMaterial& surfaceMaterial) const
{
	// Partial: tests every primitive. 2013 walks the spatial hash along the ray (getFastHit, STUDIO 0x008d13f0) and cuts terrain cells.
	const G3D::Array<Primitive*>& primitives = world->getPrimitives();
	Primitive* best = NULL;
	float bestDistance = worldRay.direction().squaredLength();

	for (int i = 0; i < primitives.size(); ++i)
	{
		Primitive* primitive = primitives[i];
		if (primitive->getGeometryType() == Geometry::GEOMETRY_MEGACLUSTER)
			continue;
		if (ignorePrim && std::find(ignorePrim->begin(), ignorePrim->end(), primitive) != ignorePrim->end())
			continue;

		HitTestFilter::Result result = filter ? filter->filterResult(primitive) : HitTestFilter::INCLUDE_PRIM;
		if (result == HitTestFilter::IGNORE_PRIM)
			continue;

		Vector3 point, normal;
		if (!primitive->hitTest(worldRay, point, normal))
			continue;
		const float distance = (point - worldRay.origin()).squaredLength();
		if (distance < bestDistance)
		{
			bestDistance = distance;
			best = result == HitTestFilter::STOP_TEST ? NULL : primitive;
			hitPoint = point;
			surfaceNormal = normal;
		}
	}

	if (!best)
		hitPoint = Vector3::zero();
	return best;
}

// TODO: Refactor to user std::vector, begin/end iterators
//- Primitive* ContactManager::getFastHit(	const RbxRay& worldRay,
//- const G3D::Array<const Primitive*>& ignorePrim,
//- const HitTestFilter* filter,
//- Vector3& hitPointWorld,
//- bool& stopped,
//- bool terrainCellsAreCubes,
//- bool ignoreWater,
//- Vector3& surfaceNormal,
//- PartMaterial& surfaceMaterial) const
//- {
//- STUB(0x7d0001f5);
//- return 0;
//- }

bool ContactManager::terrainCellsInRegion3(Region3 region) const
{
	STUB(0x7d0001f4);
	return bool();
}

// Perform a linear scan up to find a place large enough in searchExtents to fit spaceNeeded.
Vector3 ContactManager::findUpNearestLocationWithSpaceNeeded(const float maxSearchDepth, const Vector3 &startCenter,
															 const Vector3 &spaceNeededToCorner)
{
	STUB(0x7d0001f3);
	return Vector3();
}

void ContactManager::onPrimitiveAssembled(Primitive* p)
{
	STUB(0x7d000216);
}

void ContactManager::onAssemblyMovedFromStep(Assembly& a)
{
	STUB(0x7d000215);
}

// STUB: PLAYER 0x007b5aa0
// STUB: STUDIO 0x008d1d40
Primitive* ContactManager::getHitLegacy(const RbxRay& originDirection, 
										const Primitive* ignorePrim,		// set to NULL to not use	
										const HitTestFilter* filter,				// set to NULL to not use
										Vector3& hitPointWorld,
										float& distanceToHit,
										const float& maxSearchDepth,
										bool ignoreWater) const
{
	RBXASSERT(originDirection.direction().isUnit());
	RbxRay worldRay = RbxRay::fromOriginAndDirection(originDirection.origin(), originDirection.direction());
	worldRay.direction() *= maxSearchDepth;

	std::vector<const Primitive*> ignorePrims;
	if (ignorePrim) {
		ignorePrims.push_back(ignorePrim);
	}

	Primitive* answer = getHit(worldRay,
							&ignorePrims,
							filter,
							hitPointWorld,
							false,
							ignoreWater);

	distanceToHit = answer ? (hitPointWorld - worldRay.origin()).magnitude() : 0.0f;
	return answer;
}

bool ContactManager::primitiveIsExcludedFromSpatialHash(Primitive* p)
{
    return p->getGeometry()->isTerrain();
}

// STUB: PLAYER 0x007b46f0
bool ContactManager::checkMegaClusterWaterContact(Primitive* otherPrim, const Vector3int16& extentStart,
												  const Vector3int16& extentEnd, const Vector3int16& extentSize)
{
	STUB(0x7d000214);
	return bool();
}

// TBD: Optimize this later
// STUB: PLAYER 0x007b7790
// STUB: STUDIO 0x008d4790
bool ContactManager::checkMegaClusterBigTerrainContact(Primitive* otherPrim)
{
	STUB(0x7d000213);
	return bool();
}

bool ContactManager::checkMegaClusterSmallTerrainContact(Primitive* otherPrim, const Vector3int16& extentStart, const Vector3int16& extentEnd,
														 const Vector3int16& extentSize, bool cellChanged)
{
	STUB(0x7d000212);
	return bool();
}

// STUB: PLAYER 0x007b8370
// STUB: STUDIO 0x008d4cc0
void ContactManager::checkMegaClusterContact(Primitive* otherPrim, bool checkTerrain, bool checkWater, bool cellChangd)
{
	STUB(0x7d000211);
}

void ContactManager::checkTerrainContact(Primitive* otherPrim)
{
	STUB(0x7d000210);
}

//- void ContactManager::onTerrainRegionChanged(const Voxel2::Region& region)
//- {
//- STUB(0x7d00020f);
//- }

// STUB: STUDIO 0x008d03f0
Voxel::Grid* ContactManager::getVoxelGrid()
{
	return getMegaClusterInstance()->getVoxelGrid();
}

//- Voxel2::Grid* ContactManager::getSmoothGrid()
//- {
//- STUB(0x7d00020e);
//- return 0;
//- }

void ContactManager::applyDeferredMegaClusterChanges()
{
	STUB(0x7d00020d);
}

// STUB: PLAYER 0x007b8740
// STUB: STUDIO 0x008d50f0
void ContactManager::applyDeferredTerrainChanges()
{
	STUB(0x7d00020c);
}
}
// --- end of 2016 members ---

namespace RBX {

// STUB: STUDIO 0x008d03d0
MegaClusterInstance* ContactManager::getMegaClusterInstance() const
{
	return static_cast<MegaClusterInstance*>(PartInstance::fromPrimitive(myMegaClusterPrim));
}

} // namespace
