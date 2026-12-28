/* V8DataModel/FlagStand.h -- October 2013 STUB (minimal shell).
   Evidence: FactoryProduct<FlagStand, BasicPartInstance> 0x3697DE;
     sFlagStand = "FlagStand" (0.125 metadata class list).
   TODO: full decompile.
   Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8datamodel/FlagStand.h */

#pragma once

#include "V8DataModel/BasicPartInstance.h"
#include "Util/BrickColor.h"

namespace RBX {

	extern const char* const sFlagStand;

	class FlagStand
		: public DescribedCreatable<FlagStand, BasicPartInstance, sFlagStand>
	{
	public:
		FlagStand();
		~FlagStand();
	public:
		// Named from the reflection descriptors that bind them (offsets from the 2013 getters).
		char unk_170[0x10];
		rbx::signal<void (boost::shared_ptr<RBX::Instance>)> flagCapturedSignal;	// +0x180
		RBX::BrickColor teamColor;	// +0x184
		char unk_188[0x8];

	public:
		RBX::BrickColor getTeamColor() const;
		void setTeamColor(RBX::BrickColor value);
	};

} // namespace RBX
