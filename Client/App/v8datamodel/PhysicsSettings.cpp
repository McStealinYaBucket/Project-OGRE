/* App/v8datamodel/PhysicsSettings.cpp -- October 2013 (the "Physics" settings item): the ctor only.
   See include/V8DataModel/PhysicsSettings.h for evidence. No __FILE__ is recorded for this TU; the
   path is the 2016 tree's. */

#include "stdafx.h"

#include "V8DataModel/PhysicsSettings.h"
#include "decomp.h"

// Read by SleepStage::computeStateFromNeighbors.
// GLOBAL: STUDIO 0x00ef1b44
bool gAllowSleep_unk0x00ef1b44 = true;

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
#include "V8DataModel/PartInstance.h"
#include "V8DataModel/ModelInstance.h"
#include "V8DataModel/Workspace.h"
#include "V8DataModel/RunService.h"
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

// FUNCTION: PLAYER 0x0085cdf0
// FUNCTION: STUDIO 0x009418e0
bool PhysicsSettings::getShowAnchoredParts() const
{
	return PartInstance::showAnchoredParts;
}

// FUNCTION: PLAYER 0x0085cfa0
// FUNCTION: STUDIO 0x00941a90
void PhysicsSettings::setShowAnchoredParts(bool value)
{
	if (PartInstance::showAnchoredParts != value)
	{
		PartInstance::showAnchoredParts = value;
		raisePropertyChanged(prop_ShowAnchoredParts);
	}
}

// FUNCTION: PLAYER 0x0085ce00
// FUNCTION: STUDIO 0x009418f0
bool PhysicsSettings::getShowPartCoordinateFrames() const
{
	return PartInstance::showPartCoordinateFrames;
}

// FUNCTION: PLAYER 0x0085cfd0
// FUNCTION: STUDIO 0x00941ac0
void PhysicsSettings::setShowPartCoordinateFrames(bool value)
{
	if (PartInstance::showPartCoordinateFrames != value)
	{
		PartInstance::showPartCoordinateFrames = value;
		raisePropertyChanged(prop_ShowPartCoordinateFrames);
	}
}

// FUNCTION: PLAYER 0x0085ce10
// FUNCTION: STUDIO 0x00941900
bool PhysicsSettings::getShowUnalignedParts() const
{
	return PartInstance::showUnalignedParts;
}

// FUNCTION: PLAYER 0x0085d000
// FUNCTION: STUDIO 0x00941af0
void PhysicsSettings::setShowUnalignedParts(bool value)
{
	if (PartInstance::showUnalignedParts != value)
	{
		PartInstance::showUnalignedParts = value;
		raisePropertyChanged(prop_ShowUnalignedParts);
	}
}

// FUNCTION: PLAYER 0x0085ce20
// FUNCTION: STUDIO 0x00941910
bool PhysicsSettings::getShowModelCoordinateFrames() const
{
	return ModelInstance::showModelCoordinateFrames;
}

// FUNCTION: PLAYER 0x0085d030
// FUNCTION: STUDIO 0x00941b20
void PhysicsSettings::setShowModelCoordinateFrames(bool value)
{
	if (ModelInstance::showModelCoordinateFrames != value)
	{
		ModelInstance::showModelCoordinateFrames = value;
		raisePropertyChanged(prop_ShowModelCoordinateFrames);
	}
}

// FUNCTION: PLAYER 0x0085ce30
// FUNCTION: STUDIO 0x00941920
bool PhysicsSettings::getShowWorldCoordinateFrame() const
{
	return Workspace::showWorldCoordinateFrame;
}

// FUNCTION: PLAYER 0x0085d060
// FUNCTION: STUDIO 0x00941b50
void PhysicsSettings::setShowWorldCoordinateFrame(bool value)
{
	if (Workspace::showWorldCoordinateFrame != value)
	{
		Workspace::showWorldCoordinateFrame = value;
		raisePropertyChanged(prop_ShowWorldCoordinateFrame);
	}
}

// FUNCTION: PLAYER 0x0085ce40
// FUNCTION: STUDIO 0x00941930
bool PhysicsSettings::getShowEPhysicsOwners() const
{
	return Workspace::showEPhysicsOwners;
}

// FUNCTION: PLAYER 0x0085d090
// FUNCTION: STUDIO 0x00941b80
void PhysicsSettings::setShowEPhysicsOwners(bool value)
{
	if (Workspace::showEPhysicsOwners != value)
	{
		Workspace::showEPhysicsOwners = value;
		raisePropertyChanged(prop_ShowEPhysicsOwners);
	}
}

// FUNCTION: PLAYER 0x0085ce50
// FUNCTION: STUDIO 0x00941940
bool PhysicsSettings::getShowEPhysicsRegions() const
{
	return Workspace::showEPhysicsRegions;
}

// FUNCTION: PLAYER 0x0085d0c0
// FUNCTION: STUDIO 0x00941bb0
void PhysicsSettings::setShowEPhysicsRegions(bool value)
{
	if (Workspace::showEPhysicsRegions != value)
	{
		Workspace::showEPhysicsRegions = value;
		raisePropertyChanged(prop_ShowEPhysicsRegions);
	}
}

// FUNCTION: PLAYER 0x0085ce60
// FUNCTION: STUDIO 0x00941950
bool PhysicsSettings::getHighlightAwakeParts() const
{
	return PartInstance::highlightAwakeParts;
}

// FUNCTION: PLAYER 0x0085d0f0
// FUNCTION: STUDIO 0x00941be0
void PhysicsSettings::setHighlightAwakeParts(bool value)
{
	if (PartInstance::highlightAwakeParts != value)
	{
		PartInstance::highlightAwakeParts = value;
		raisePropertyChanged(prop_HighlightAwakeParts);
	}
}

// FUNCTION: PLAYER 0x0085ce70
// FUNCTION: STUDIO 0x00941960
bool PhysicsSettings::getShowBodyTypes() const
{
	return PartInstance::showBodyTypes;
}

// FUNCTION: PLAYER 0x0085d120
// FUNCTION: STUDIO 0x00941c10
void PhysicsSettings::setShowBodyTypes(bool value)
{
	if (PartInstance::showBodyTypes != value)
	{
		PartInstance::showBodyTypes = value;
		raisePropertyChanged(prop_ShowBodyTypes);
	}
}

// FUNCTION: PLAYER 0x0085ce80
// FUNCTION: STUDIO 0x00941970
bool PhysicsSettings::getShowReceiveAge() const
{
	return PartInstance::showReceiveAge;
}

// FUNCTION: PLAYER 0x0085d150
// FUNCTION: STUDIO 0x00941c40
void PhysicsSettings::setShowReceiveAge(bool value)
{
	if (PartInstance::showReceiveAge != value)
	{
		PartInstance::showReceiveAge = value;
		raisePropertyChanged(prop_ShowReceiveAge);
	}
}

// FUNCTION: PLAYER 0x0085ce90
// FUNCTION: STUDIO 0x00941980
bool PhysicsSettings::getShowContactPoints() const
{
	return PartInstance::showContactPoints;
}

// FUNCTION: PLAYER 0x0085d180
// FUNCTION: STUDIO 0x00941c70
void PhysicsSettings::setShowContactPoints(bool value)
{
	if (PartInstance::showContactPoints != value)
	{
		PartInstance::showContactPoints = value;
		raisePropertyChanged(prop_ShowContactPoints);
	}
}

// FUNCTION: PLAYER 0x0085cea0
// FUNCTION: STUDIO 0x00941990
bool PhysicsSettings::getShowJointCoordinates() const
{
	return PartInstance::showJointCoordinates;
}

// FUNCTION: PLAYER 0x0085d1b0
// FUNCTION: STUDIO 0x00941ca0
void PhysicsSettings::setShowJointCoordinates(bool value)
{
	if (PartInstance::showJointCoordinates != value)
	{
		PartInstance::showJointCoordinates = value;
		raisePropertyChanged(prop_ShowJointCoordinates);
	}
}

// FUNCTION: PLAYER 0x0085ceb0
// FUNCTION: STUDIO 0x009419a0
bool PhysicsSettings::getShowMechanisms() const
{
	return PartInstance::showMechanisms;
}

// FUNCTION: PLAYER 0x0085d1e0
// FUNCTION: STUDIO 0x00941cd0
void PhysicsSettings::setShowMechanisms(bool value)
{
	if (PartInstance::showMechanisms != value)
	{
		PartInstance::showMechanisms = value;
		raisePropertyChanged(prop_ShowMechanisms);
	}
}

// FUNCTION: PLAYER 0x0085cec0
// FUNCTION: STUDIO 0x009419b0
bool PhysicsSettings::getShowAssemblies() const
{
	return PartInstance::showAssemblies;
}

// FUNCTION: PLAYER 0x0085d210
// FUNCTION: STUDIO 0x00941d00
void PhysicsSettings::setShowAssemblies(bool value)
{
	if (PartInstance::showAssemblies != value)
	{
		PartInstance::showAssemblies = value;
		raisePropertyChanged(prop_ShowAssemblies);
	}
}

// FUNCTION: PLAYER 0x0085ced0
// FUNCTION: STUDIO 0x009419c0
bool PhysicsSettings::getShowSpanningTree() const
{
	return PartInstance::showSpanningTree;
}

// FUNCTION: PLAYER 0x0085d240
// FUNCTION: STUDIO 0x00941d30
void PhysicsSettings::setShowSpanningTree(bool value)
{
	if (PartInstance::showSpanningTree != value)
	{
		PartInstance::showSpanningTree = value;
		raisePropertyChanged(prop_ShowSpanningTree);
	}
}

// FUNCTION: PLAYER 0x0085cee0
// FUNCTION: STUDIO 0x009419d0
bool PhysicsSettings::getAllowSleep() const
{
	return gAllowSleep_unk0x00ef1b44;
}

// FUNCTION: PLAYER 0x0085d270
// FUNCTION: STUDIO 0x00941d60
void PhysicsSettings::setAllowSleep(bool value)
{
	if (value != gAllowSleep_unk0x00ef1b44)
	{
		gAllowSleep_unk0x00ef1b44 = value;
		raisePropertyChanged(prop_AllowSleep);
	}
}

// FUNCTION: PLAYER 0x0085cef0
// FUNCTION: STUDIO 0x009419e0
bool PhysicsSettings::getParallelPhysics() const
{
	return RunService::parallelPhysicsUserEnabled;
}

// FUNCTION: PLAYER 0x0085d2a0
// FUNCTION: STUDIO 0x00941d90
void PhysicsSettings::setParallelPhysics(bool value)
{
	if (RunService::parallelPhysicsUserEnabled != value)
	{
		RunService::parallelPhysicsUserEnabled = value;
		raisePropertyChanged(prop_ParallelPhysics);
	}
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
