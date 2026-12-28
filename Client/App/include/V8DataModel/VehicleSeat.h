/* V8DataModel/VehicleSeat.h -- October 2013 STUB (minimal shell).
   Evidence: SIMPLIFIED parent (true FactoryProduct<VehicleSeat, SeatImpl<PartInstance>>); SeatImpl TODO;
     sVehicleSeat = "VehicleSeat" (0.125 metadata class list).
   TODO: full decompile.
   Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8datamodel/VehicleSeat.h */

#pragma once

#include "V8DataModel/BasicPartInstance.h"

namespace RBX {

	extern const char* const sVehicleSeat;

	class VehicleSeat
		: public DescribedCreatable<VehicleSeat, BasicPartInstance, sVehicleSeat>
	{
	public:
		VehicleSeat();
	public:
		// Named from the reflection descriptors that bind them (offsets from the 2013 getters).
		char unk_170[0xd0];
		float maxSpeed;	// +0x240
		float turnSpeed;	// +0x244
		float torque;	// +0x248
		bool headsUpDisplay;	// +0x24c
		char unk_24d[0x3];
		int throttle;	// +0x250
		int steer;	// +0x254
		char unk_258[0x48];

	public:
		bool getDisabled() const;
		void setDisabled(bool value);
		int getThrottle() const;
		void setThrottle(int value);
		int getSteer() const;
		void setSteer(int value);
		float getMaxSpeed() const;
		void setMaxSpeed(float value);
		float getTurnSpeed() const;
		void setTurnSpeed(float value);
		float getTorque() const;
		void setTorque(float value);
		bool getHeadsUpDisplay() const;
		void setHeadsUpDisplay(bool value);
		int getAreHingesDetected() const;
	};

} // namespace RBX
