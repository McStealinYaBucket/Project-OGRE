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
FlagStand::FlagStand()
{
	setName(sFlagStand);
}

FlagStand::~FlagStand()
{
}
}

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
#include "Util/BrickColor.h"
#include "V8Tree/Instance.h"
namespace RBX {
static Reflection::PropDescriptor<FlagStand, RBX::BrickColor> prop_Color("TeamColor", "Data", &FlagStand::getTeamColor, &FlagStand::setTeamColor);
static Reflection::EventDesc<FlagStand, void (boost::shared_ptr<RBX::Instance>)> event_FlagCaptured(&FlagStand::flagCapturedSignal, "FlagCaptured", "player", Security::None);

// STUB: PLAYER 0x0091efb0
// STUB: STUDIO 0x00946820
RBX::BrickColor FlagStand::getTeamColor() const
{
	return teamColor;
}

// STUB: PLAYER 0x0091efc0
// STUB: STUDIO 0x00946830
void FlagStand::setTeamColor(RBX::BrickColor color)
{
	this->teamColor = color;
	raisePropertyChanged(prop_Color);
}
}

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX {


}
