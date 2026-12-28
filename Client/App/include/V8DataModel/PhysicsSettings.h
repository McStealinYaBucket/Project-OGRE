/* V8DataModel/PhysicsSettings.h -- October 2013 (the "Physics" settings item).
   Layout from the PLAYER ctor 0x0085da60 (STUDIO 0x009424e0) and Creatable::create<PhysicsSettings>
   0x00653fd0 (`new 0x70`): GlobalAdvancedSettingsItem<PhysicsSettings, sPhysicsSettings> (item ctor
   0x0085d920, 0x64 bytes with Service::isPublic at 0x60), then one double at 0x68 that the ctor sets
   to 1.0 and PhysicsInstructions' ctor 0x0084d2f0 reads (2016: throttleAdjustTime). The 2013
   properties (PropDescriptor vftables 0x00b7ca44...) keep their values outside the object; they are
   not written yet. */

#pragma once

#include "V8DataModel/GlobalAdvancedSettings.h"
#include "V8World/World.h"

namespace RBX {

	extern const char* const sPhysicsSettings;

	// SIZE 0x70
	class PhysicsSettings
		: public GlobalAdvancedSettingsItem<PhysicsSettings, sPhysicsSettings>
	{
		double throttleAdjustTime;	// 0x68

	public:
		PhysicsSettings();

		double getThrottleAdjustTime() const { return throttleAdjustTime; }

	public:
		bool getAreAnchorsShown() const;
		void setAreAnchorsShown(bool value);
		bool getArePartCoordsShown() const;
		void setArePartCoordsShown(bool value);
		bool getAreUnalignedPartsShown() const;
		void setAreUnalignedPartsShown(bool value);
		bool getAreModelCoordsShown() const;
		void setAreModelCoordsShown(bool value);
		bool getAreWorldCoordsShown() const;
		void setAreWorldCoordsShown(bool value);
		bool getAreOwnersShown() const;
		void setAreOwnersShown(bool value);
		bool getAreRegionsShown() const;
		void setAreRegionsShown(bool value);
		bool getAreAwakePartsHighlighted() const;
		void setAreAwakePartsHighlighted(bool value);
		bool getAreBodyTypesShown() const;
		void setAreBodyTypesShown(bool value);
		bool getIsReceiveAgeShown() const;
		void setIsReceiveAgeShown(bool value);
		bool getAreContactPointsShown() const;
		void setAreContactPointsShown(bool value);
		bool getAreJointCoordinatesShown() const;
		void setAreJointCoordinatesShown(bool value);
		bool getAreMechanismsShown() const;
		void setAreMechanismsShown(bool value);
		bool getAreAssembliesShown() const;
		void setAreAssembliesShown(bool value);
		bool getIsTreeShown() const;
		void setIsTreeShown(bool value);
		bool getAllowSleep() const;
		void setAllowSleep(bool value);
		bool getParallelPhysics() const;
		void setParallelPhysics(bool value);
		RBX::EThrottle::EThrottleType getPhysicsEnvironmentalThrottle() const;
		void setPhysicsEnvironmentalThrottle(RBX::EThrottle::EThrottleType value);
		void setThrottleAdjustTime(double value);
	};

} // namespace RBX

// clang-format off
// TEMPLATE: PLAYER 0x00654470
// TEMPLATE: STUDIO 0x007cce30
// ?singleton@?$GlobalAdvancedSettingsItem@VPhysicsSettings@RBX@@$E?sPhysicsSettings@2@3QBDB@RBX@@SAAAVPhysicsSettings@2@XZ

// The item ctor pushes the "PhysicsSettings" literal: it is instantiated only in PhysicsSettings.obj,
// where the out-of-line PhysicsSettings ctor sees sPhysicsSettings' definition.
// TEMPLATE: PLAYER 0x0085d920
// TEMPLATE: STUDIO 0x00942410
// ??0?$GlobalAdvancedSettingsItem@VPhysicsSettings@RBX@@$E?sPhysicsSettings@2@3QBDB@RBX@@IAE@XZ
// clang-format on
