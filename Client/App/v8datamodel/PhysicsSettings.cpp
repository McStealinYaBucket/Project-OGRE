/* App/v8datamodel/PhysicsSettings.cpp -- October 2013 (the "Physics" settings item): the ctor only.
   See include/V8DataModel/PhysicsSettings.h for evidence. No __FILE__ is recorded for this TU; the
   path is the 2016 tree's. */

#include "stdafx.h"

#include "V8DataModel/PhysicsSettings.h"
#include "decomp.h"

namespace RBX {
	const char* const sPhysicsSettings = "PhysicsSettings";
}

using namespace RBX;

namespace RBX {

// FUNCTION: PLAYER 0x0085da60
// FUNCTION: STUDIO 0x009424e0
PhysicsSettings::PhysicsSettings()
	: throttleAdjustTime(1.0)
{
	Instance::setName("Physics");
}

} // namespace RBX

DECOMP_SIZE_ASSERT(RBX::PhysicsSettings, 0x70);

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
#include "V8World/World.h"
namespace RBX {
static Reflection::PropDescriptor<PhysicsSettings, bool> prop_ShowAnchoredParts("AreAnchorsShown", "Display", &PhysicsSettings::getShowAnchoredParts, &PhysicsSettings::setShowAnchoredParts);
static Reflection::PropDescriptor<PhysicsSettings, bool> prop_ShowPartCoordinateFrames("ArePartCoordsShown", "Display", &PhysicsSettings::getShowPartCoordinateFrames, &PhysicsSettings::setShowPartCoordinateFrames);
static Reflection::PropDescriptor<PhysicsSettings, bool> prop_ShowUnalignedParts("AreUnalignedPartsShown", "Display", &PhysicsSettings::getShowUnalignedParts, &PhysicsSettings::setShowUnalignedParts);
static Reflection::PropDescriptor<PhysicsSettings, bool> prop_ShowModelCoordinateFrames("AreModelCoordsShown", "Display", &PhysicsSettings::getShowModelCoordinateFrames, &PhysicsSettings::setShowModelCoordinateFrames);
static Reflection::PropDescriptor<PhysicsSettings, bool> prop_ShowWorldCoordinateFrame("AreWorldCoordsShown", "Display", &PhysicsSettings::getShowWorldCoordinateFrame, &PhysicsSettings::setShowWorldCoordinateFrame);
static Reflection::PropDescriptor<PhysicsSettings, bool> prop_ShowEPhysicsOwners("AreOwnersShown", "Display", &PhysicsSettings::getShowEPhysicsOwners, &PhysicsSettings::setShowEPhysicsOwners);
static Reflection::PropDescriptor<PhysicsSettings, bool> prop_ShowEPhysicsRegions("AreRegionsShown", "Display", &PhysicsSettings::getShowEPhysicsRegions, &PhysicsSettings::setShowEPhysicsRegions);
static Reflection::PropDescriptor<PhysicsSettings, bool> prop_HighlightAwakeParts("AreAwakePartsHighlighted", "Display", &PhysicsSettings::getHighlightAwakeParts, &PhysicsSettings::setHighlightAwakeParts);
static Reflection::PropDescriptor<PhysicsSettings, bool> prop_ShowBodyTypes("AreBodyTypesShown", "Display", &PhysicsSettings::getShowBodyTypes, &PhysicsSettings::setShowBodyTypes);
static Reflection::PropDescriptor<PhysicsSettings, bool> prop_ShowReceiveAge("IsReceiveAgeShown", "Display", &PhysicsSettings::getShowReceiveAge, &PhysicsSettings::setShowReceiveAge);
static Reflection::PropDescriptor<PhysicsSettings, bool> prop_ShowContactPoints("AreContactPointsShown", "Display", &PhysicsSettings::getShowContactPoints, &PhysicsSettings::setShowContactPoints);
static Reflection::PropDescriptor<PhysicsSettings, bool> prop_ShowJointCoordinates("AreJointCoordinatesShown", "Display", &PhysicsSettings::getShowJointCoordinates, &PhysicsSettings::setShowJointCoordinates);
static Reflection::PropDescriptor<PhysicsSettings, bool> prop_ShowMechanisms("AreMechanismsShown", "Display", &PhysicsSettings::getShowMechanisms, &PhysicsSettings::setShowMechanisms);
static Reflection::PropDescriptor<PhysicsSettings, bool> prop_ShowAssemblies("AreAssembliesShown", "Display", &PhysicsSettings::getShowAssemblies, &PhysicsSettings::setShowAssemblies);
static Reflection::PropDescriptor<PhysicsSettings, bool> prop_ShowSpanningTree("IsTreeShown", "Display", &PhysicsSettings::getShowSpanningTree, &PhysicsSettings::setShowSpanningTree);
static Reflection::PropDescriptor<PhysicsSettings, bool> prop_AllowSleep("AllowSleep", "Performance", &PhysicsSettings::getAllowSleep, &PhysicsSettings::setAllowSleep);
static Reflection::PropDescriptor<PhysicsSettings, bool> prop_ParallelPhysics("ParallelPhysics", "Performance", &PhysicsSettings::getParallelPhysics, &PhysicsSettings::setParallelPhysics);
static Reflection::EnumPropDescriptor<PhysicsSettings, RBX::EThrottle::EThrottleType> prop_enviromentalThrottle("PhysicsEnvironmentalThrottle", "Performance", &PhysicsSettings::getEThrottle, &PhysicsSettings::setEThrottle);
static Reflection::PropDescriptor<PhysicsSettings, double> prop_ThrottleAdjustTime("ThrottleAdjustTime", "Performance", &PhysicsSettings::getThrottleAdjustTime, &PhysicsSettings::setThrottleAdjustTime);

// STUB: PLAYER 0x0085cdf0
// STUB: STUDIO 0x009418e0
bool PhysicsSettings::getShowAnchoredParts() const
{
	STUB(0x9418e0);
	return bool();
}

// STUB: PLAYER 0x0085cfa0
// STUB: STUDIO 0x00941a90
void PhysicsSettings::setShowAnchoredParts(bool value)
{
	STUB(0x941a90);
}

// STUB: PLAYER 0x0085ce00
// STUB: STUDIO 0x009418f0
bool PhysicsSettings::getShowPartCoordinateFrames() const
{
	STUB(0x9418f0);
	return bool();
}

// STUB: PLAYER 0x0085cfd0
// STUB: STUDIO 0x00941ac0
void PhysicsSettings::setShowPartCoordinateFrames(bool value)
{
	STUB(0x941ac0);
}

// STUB: PLAYER 0x0085ce10
// STUB: STUDIO 0x00941900
bool PhysicsSettings::getShowUnalignedParts() const
{
	STUB(0x941900);
	return bool();
}

// STUB: PLAYER 0x0085d000
// STUB: STUDIO 0x00941af0
void PhysicsSettings::setShowUnalignedParts(bool value)
{
	STUB(0x941af0);
}

// STUB: PLAYER 0x0085ce20
// STUB: STUDIO 0x00941910
bool PhysicsSettings::getShowModelCoordinateFrames() const
{
	STUB(0x941910);
	return bool();
}

// STUB: PLAYER 0x0085d030
// STUB: STUDIO 0x00941b20
void PhysicsSettings::setShowModelCoordinateFrames(bool value)
{
	STUB(0x941b20);
}

// STUB: PLAYER 0x0085ce30
// STUB: STUDIO 0x00941920
bool PhysicsSettings::getShowWorldCoordinateFrame() const
{
	STUB(0x941920);
	return bool();
}

// STUB: PLAYER 0x0085d060
// STUB: STUDIO 0x00941b50
void PhysicsSettings::setShowWorldCoordinateFrame(bool value)
{
	STUB(0x941b50);
}

// STUB: PLAYER 0x0085ce40
// STUB: STUDIO 0x00941930
bool PhysicsSettings::getShowEPhysicsOwners() const
{
	STUB(0x941930);
	return bool();
}

// STUB: PLAYER 0x0085d090
// STUB: STUDIO 0x00941b80
void PhysicsSettings::setShowEPhysicsOwners(bool value)
{
	STUB(0x941b80);
}

// STUB: PLAYER 0x0085ce50
// STUB: STUDIO 0x00941940
bool PhysicsSettings::getShowEPhysicsRegions() const
{
	STUB(0x941940);
	return bool();
}

// STUB: PLAYER 0x0085d0c0
// STUB: STUDIO 0x00941bb0
void PhysicsSettings::setShowEPhysicsRegions(bool value)
{
	STUB(0x941bb0);
}

// STUB: PLAYER 0x0085ce60
// STUB: STUDIO 0x00941950
bool PhysicsSettings::getHighlightAwakeParts() const
{
	STUB(0x941950);
	return bool();
}

// STUB: PLAYER 0x0085d0f0
// STUB: STUDIO 0x00941be0
void PhysicsSettings::setHighlightAwakeParts(bool value)
{
	STUB(0x941be0);
}

// STUB: PLAYER 0x0085ce70
// STUB: STUDIO 0x00941960
bool PhysicsSettings::getShowBodyTypes() const
{
	STUB(0x941960);
	return bool();
}

// STUB: PLAYER 0x0085d120
// STUB: STUDIO 0x00941c10
void PhysicsSettings::setShowBodyTypes(bool value)
{
	STUB(0x941c10);
}

// STUB: PLAYER 0x0085ce80
// STUB: STUDIO 0x00941970
bool PhysicsSettings::getShowReceiveAge() const
{
	STUB(0x941970);
	return bool();
}

// STUB: PLAYER 0x0085d150
// STUB: STUDIO 0x00941c40
void PhysicsSettings::setShowReceiveAge(bool value)
{
	STUB(0x941c40);
}

// STUB: PLAYER 0x0085ce90
// STUB: STUDIO 0x00941980
bool PhysicsSettings::getShowContactPoints() const
{
	STUB(0x941980);
	return bool();
}

// STUB: PLAYER 0x0085d180
// STUB: STUDIO 0x00941c70
void PhysicsSettings::setShowContactPoints(bool value)
{
	STUB(0x941c70);
}

// STUB: PLAYER 0x0085cea0
// STUB: STUDIO 0x00941990
bool PhysicsSettings::getShowJointCoordinates() const
{
	STUB(0x941990);
	return bool();
}

// STUB: PLAYER 0x0085d1b0
// STUB: STUDIO 0x00941ca0
void PhysicsSettings::setShowJointCoordinates(bool value)
{
	STUB(0x941ca0);
}

// STUB: PLAYER 0x0085ceb0
// STUB: STUDIO 0x009419a0
bool PhysicsSettings::getShowMechanisms() const
{
	STUB(0x9419a0);
	return bool();
}

// STUB: PLAYER 0x0085d1e0
// STUB: STUDIO 0x00941cd0
void PhysicsSettings::setShowMechanisms(bool value)
{
	STUB(0x941cd0);
}

// STUB: PLAYER 0x0085cec0
// STUB: STUDIO 0x009419b0
bool PhysicsSettings::getShowAssemblies() const
{
	STUB(0x9419b0);
	return bool();
}

// STUB: PLAYER 0x0085d210
// STUB: STUDIO 0x00941d00
void PhysicsSettings::setShowAssemblies(bool value)
{
	STUB(0x941d00);
}

// STUB: PLAYER 0x0085ced0
// STUB: STUDIO 0x009419c0
bool PhysicsSettings::getShowSpanningTree() const
{
	STUB(0x9419c0);
	return bool();
}

// STUB: PLAYER 0x0085d240
// STUB: STUDIO 0x00941d30
void PhysicsSettings::setShowSpanningTree(bool value)
{
	STUB(0x941d30);
}

// STUB: PLAYER 0x0085cee0
// STUB: STUDIO 0x009419d0
bool PhysicsSettings::getAllowSleep() const
{
	STUB(0x9419d0);
	return bool();
}

// STUB: PLAYER 0x0085d270
// STUB: STUDIO 0x00941d60
void PhysicsSettings::setAllowSleep(bool value)
{
	STUB(0x941d60);
}

// STUB: PLAYER 0x0085cef0
// STUB: STUDIO 0x009419e0
bool PhysicsSettings::getParallelPhysics() const
{
	STUB(0x9419e0);
	return bool();
}

// STUB: PLAYER 0x0085d2a0
// STUB: STUDIO 0x00941d90
void PhysicsSettings::setParallelPhysics(bool value)
{
	STUB(0x941d90);
}

// FUNCTION: PLAYER 0x0085cf00
// FUNCTION: STUDIO 0x009419f0
RBX::EThrottle::EThrottleType PhysicsSettings::getEThrottle() const
{
	return EThrottle::globalDebugEThrottle;
}

// FUNCTION: PLAYER 0x0085cf10
// FUNCTION: STUDIO 0x00941a00
void PhysicsSettings::setEThrottle(RBX::EThrottle::EThrottleType value)
{
	if (value != getEThrottle()) {
		EThrottle::globalDebugEThrottle = value;
		raiseChanged(prop_enviromentalThrottle);
	}
}

// FUNCTION: PLAYER 0x0085cf70
// FUNCTION: STUDIO 0x00941a60
void PhysicsSettings::setThrottleAdjustTime(double value)
{
	if (value != throttleAdjustTime)
	{
		throttleAdjustTime = value;
		raiseChanged(prop_ThrottleAdjustTime);
	}
}
}
