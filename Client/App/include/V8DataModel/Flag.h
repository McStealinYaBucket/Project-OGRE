/* V8DataModel/Flag.h -- October 2013 STUB (minimal shell).
   Evidence: FactoryProduct<Flag, Tool> 0x37BACC;
     sFlag = "Flag".
   TODO: full decompile.
   Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8datamodel/Flag.h */

#pragma once

#include "V8DataModel/Tool.h"
#include "Util/BrickColor.h"

namespace RBX {

	extern const char* const sFlag;

	class Flag
		: public DescribedCreatable<Flag, Tool, sFlag>
	{
	public:
		Flag();
	public:
		// Named from the reflection descriptors that bind them (offsets from the 2013 getters).
		char unk_60[0x20c];
		RBX::BrickColor teamColor;	// +0x26c

	public:
		RBX::BrickColor getTeamColor() const;
		void setTeamColor(RBX::BrickColor value);
	};

} // namespace RBX
