/* V8DataModel/SpawnLocation.h -- October 2013 STUB (minimal shell).
   Evidence: FactoryProduct<SpawnLocation, BasicPartInstance> 0x366E72;
     sSpawnLocation = "SpawnLocation" (0.125 metadata class list).
   TODO: full decompile.
   Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8datamodel/SpawnLocation.h */

#pragma once

#include "V8DataModel/BasicPartInstance.h"
#include "Util/BrickColor.h"

namespace RBX {

	extern const char* const sSpawnLocation;

	class SpawnLocation
		: public DescribedCreatable<SpawnLocation, BasicPartInstance, sSpawnLocation>
	{
	public:
		SpawnLocation();
	public:
		// Named from the reflection descriptors that bind them (offsets from the 2013 getters).
		char unk_170[0x4];
		bool neutral;	// +0x174
		bool allowTeamChangeOnTouch;	// +0x175
		char unk_176[0x2];
		int forcefieldDuration;	// +0x178
		char unk_17c[0xc];

	public:
		void onAllowTeamChangeOnTouchChanged(const Reflection::PropertyDescriptor&);
		RBX::BrickColor getTeamColor() const;
		void setTeamColor(RBX::BrickColor value);
	};

} // namespace RBX
