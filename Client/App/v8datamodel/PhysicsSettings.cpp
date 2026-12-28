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
static Reflection::PropDescriptor<PhysicsSettings, bool> prop_AreAnchorsShown("AreAnchorsShown", "Display", &PhysicsSettings::getAreAnchorsShown, &PhysicsSettings::setAreAnchorsShown);
static Reflection::PropDescriptor<PhysicsSettings, bool> prop_ArePartCoordsShown("ArePartCoordsShown", "Display", &PhysicsSettings::getArePartCoordsShown, &PhysicsSettings::setArePartCoordsShown);
static Reflection::PropDescriptor<PhysicsSettings, bool> prop_AreUnalignedPartsShown("AreUnalignedPartsShown", "Display", &PhysicsSettings::getAreUnalignedPartsShown, &PhysicsSettings::setAreUnalignedPartsShown);
static Reflection::PropDescriptor<PhysicsSettings, bool> prop_AreModelCoordsShown("AreModelCoordsShown", "Display", &PhysicsSettings::getAreModelCoordsShown, &PhysicsSettings::setAreModelCoordsShown);
static Reflection::PropDescriptor<PhysicsSettings, bool> prop_AreWorldCoordsShown("AreWorldCoordsShown", "Display", &PhysicsSettings::getAreWorldCoordsShown, &PhysicsSettings::setAreWorldCoordsShown);
static Reflection::PropDescriptor<PhysicsSettings, bool> prop_AreOwnersShown("AreOwnersShown", "Display", &PhysicsSettings::getAreOwnersShown, &PhysicsSettings::setAreOwnersShown);
static Reflection::PropDescriptor<PhysicsSettings, bool> prop_AreRegionsShown("AreRegionsShown", "Display", &PhysicsSettings::getAreRegionsShown, &PhysicsSettings::setAreRegionsShown);
static Reflection::PropDescriptor<PhysicsSettings, bool> prop_AreAwakePartsHighlighted("AreAwakePartsHighlighted", "Display", &PhysicsSettings::getAreAwakePartsHighlighted, &PhysicsSettings::setAreAwakePartsHighlighted);
static Reflection::PropDescriptor<PhysicsSettings, bool> prop_AreBodyTypesShown("AreBodyTypesShown", "Display", &PhysicsSettings::getAreBodyTypesShown, &PhysicsSettings::setAreBodyTypesShown);
static Reflection::PropDescriptor<PhysicsSettings, bool> prop_IsReceiveAgeShown("IsReceiveAgeShown", "Display", &PhysicsSettings::getIsReceiveAgeShown, &PhysicsSettings::setIsReceiveAgeShown);
static Reflection::PropDescriptor<PhysicsSettings, bool> prop_AreContactPointsShown("AreContactPointsShown", "Display", &PhysicsSettings::getAreContactPointsShown, &PhysicsSettings::setAreContactPointsShown);
static Reflection::PropDescriptor<PhysicsSettings, bool> prop_AreJointCoordinatesShown("AreJointCoordinatesShown", "Display", &PhysicsSettings::getAreJointCoordinatesShown, &PhysicsSettings::setAreJointCoordinatesShown);
static Reflection::PropDescriptor<PhysicsSettings, bool> prop_AreMechanismsShown("AreMechanismsShown", "Display", &PhysicsSettings::getAreMechanismsShown, &PhysicsSettings::setAreMechanismsShown);
static Reflection::PropDescriptor<PhysicsSettings, bool> prop_AreAssembliesShown("AreAssembliesShown", "Display", &PhysicsSettings::getAreAssembliesShown, &PhysicsSettings::setAreAssembliesShown);
static Reflection::PropDescriptor<PhysicsSettings, bool> prop_IsTreeShown("IsTreeShown", "Display", &PhysicsSettings::getIsTreeShown, &PhysicsSettings::setIsTreeShown);
static Reflection::PropDescriptor<PhysicsSettings, bool> prop_AllowSleep("AllowSleep", "Performance", &PhysicsSettings::getAllowSleep, &PhysicsSettings::setAllowSleep);
static Reflection::PropDescriptor<PhysicsSettings, bool> prop_ParallelPhysics("ParallelPhysics", "Performance", &PhysicsSettings::getParallelPhysics, &PhysicsSettings::setParallelPhysics);
static Reflection::EnumPropDescriptor<PhysicsSettings, RBX::EThrottle::EThrottleType> prop_PhysicsEnvironmentalThrottle("PhysicsEnvironmentalThrottle", "Performance", &PhysicsSettings::getPhysicsEnvironmentalThrottle, &PhysicsSettings::setPhysicsEnvironmentalThrottle);
static Reflection::PropDescriptor<PhysicsSettings, double> prop_ThrottleAdjustTime("ThrottleAdjustTime", "Performance", &PhysicsSettings::getThrottleAdjustTime, &PhysicsSettings::setThrottleAdjustTime);

// STUB: STUDIO 0x009418e0
bool PhysicsSettings::getAreAnchorsShown() const
{
	return bool();
}

// STUB: STUDIO 0x00941a90
void PhysicsSettings::setAreAnchorsShown(bool value)
{
}

// STUB: STUDIO 0x009418f0
bool PhysicsSettings::getArePartCoordsShown() const
{
	return bool();
}

// STUB: STUDIO 0x00941ac0
void PhysicsSettings::setArePartCoordsShown(bool value)
{
}

// STUB: STUDIO 0x00941900
bool PhysicsSettings::getAreUnalignedPartsShown() const
{
	return bool();
}

// STUB: STUDIO 0x00941af0
void PhysicsSettings::setAreUnalignedPartsShown(bool value)
{
}

// STUB: STUDIO 0x00941910
bool PhysicsSettings::getAreModelCoordsShown() const
{
	return bool();
}

// STUB: STUDIO 0x00941b20
void PhysicsSettings::setAreModelCoordsShown(bool value)
{
}

// STUB: STUDIO 0x00941920
bool PhysicsSettings::getAreWorldCoordsShown() const
{
	return bool();
}

// STUB: STUDIO 0x00941b50
void PhysicsSettings::setAreWorldCoordsShown(bool value)
{
}

// STUB: STUDIO 0x00941930
bool PhysicsSettings::getAreOwnersShown() const
{
	return bool();
}

// STUB: STUDIO 0x00941b80
void PhysicsSettings::setAreOwnersShown(bool value)
{
}

// STUB: STUDIO 0x00941940
bool PhysicsSettings::getAreRegionsShown() const
{
	return bool();
}

// STUB: STUDIO 0x00941bb0
void PhysicsSettings::setAreRegionsShown(bool value)
{
}

// STUB: STUDIO 0x00941950
bool PhysicsSettings::getAreAwakePartsHighlighted() const
{
	return bool();
}

// STUB: STUDIO 0x00941be0
void PhysicsSettings::setAreAwakePartsHighlighted(bool value)
{
}

// STUB: STUDIO 0x00941960
bool PhysicsSettings::getAreBodyTypesShown() const
{
	return bool();
}

// STUB: STUDIO 0x00941c10
void PhysicsSettings::setAreBodyTypesShown(bool value)
{
}

// STUB: STUDIO 0x00941970
bool PhysicsSettings::getIsReceiveAgeShown() const
{
	return bool();
}

// STUB: STUDIO 0x00941c40
void PhysicsSettings::setIsReceiveAgeShown(bool value)
{
}

// STUB: STUDIO 0x00941980
bool PhysicsSettings::getAreContactPointsShown() const
{
	return bool();
}

// STUB: STUDIO 0x00941c70
void PhysicsSettings::setAreContactPointsShown(bool value)
{
}

// STUB: STUDIO 0x00941990
bool PhysicsSettings::getAreJointCoordinatesShown() const
{
	return bool();
}

// STUB: STUDIO 0x00941ca0
void PhysicsSettings::setAreJointCoordinatesShown(bool value)
{
}

// STUB: STUDIO 0x009419a0
bool PhysicsSettings::getAreMechanismsShown() const
{
	return bool();
}

// STUB: STUDIO 0x00941cd0
void PhysicsSettings::setAreMechanismsShown(bool value)
{
}

// STUB: STUDIO 0x009419b0
bool PhysicsSettings::getAreAssembliesShown() const
{
	return bool();
}

// STUB: STUDIO 0x00941d00
void PhysicsSettings::setAreAssembliesShown(bool value)
{
}

// STUB: STUDIO 0x009419c0
bool PhysicsSettings::getIsTreeShown() const
{
	return bool();
}

// STUB: STUDIO 0x00941d30
void PhysicsSettings::setIsTreeShown(bool value)
{
}

// STUB: STUDIO 0x009419d0
bool PhysicsSettings::getAllowSleep() const
{
	return bool();
}

// STUB: STUDIO 0x00941d60
void PhysicsSettings::setAllowSleep(bool value)
{
}

// STUB: STUDIO 0x009419e0
bool PhysicsSettings::getParallelPhysics() const
{
	return bool();
}

// STUB: STUDIO 0x00941d90
void PhysicsSettings::setParallelPhysics(bool value)
{
}

// STUB: STUDIO 0x009419f0
RBX::EThrottle::EThrottleType PhysicsSettings::getPhysicsEnvironmentalThrottle() const
{
	return RBX::EThrottle::EThrottleType();
}

// STUB: STUDIO 0x00941a00
void PhysicsSettings::setPhysicsEnvironmentalThrottle(RBX::EThrottle::EThrottleType value)
{
}

// STUB: STUDIO 0x00941a60
void PhysicsSettings::setThrottleAdjustTime(double value)
{
}
}
