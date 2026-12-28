/* App/v8datamodel/FlagStand.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/FlagStand.h"

namespace RBX {
	const char* const sFlagStand = "FlagStand";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

namespace RBX {
// STUB: PLAYER 0x00920100
// STUB: STUDIO 0x009479b0
FlagStand::FlagStand() {}
}

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
#include "Util/BrickColor.h"
#include "V8Tree/Instance.h"
namespace RBX {
static Reflection::PropDescriptor<FlagStand, RBX::BrickColor> prop_TeamColor("TeamColor", "Data", &FlagStand::getTeamColor, &FlagStand::setTeamColor);
static Reflection::EventDesc<FlagStand, void (boost::shared_ptr<RBX::Instance>)> event_FlagCaptured(&FlagStand::flagCapturedSignal, "FlagCaptured", "player", Security::None);

// STUB: STUDIO 0x00946820
RBX::BrickColor FlagStand::getTeamColor() const
{
	return teamColor;
}

// STUB: STUDIO 0x00946830
void FlagStand::setTeamColor(RBX::BrickColor value)
{
	if (teamColor != value)
	{
		teamColor = value;
		raisePropertyChanged(prop_TeamColor);
	}
}
}
