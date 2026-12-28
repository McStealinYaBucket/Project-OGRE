/* App/v8datamodel/Flag.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/Flag.h"

namespace RBX {
	const char* const sFlag = "Flag";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

namespace RBX {
// STUB: PLAYER 0x008da910
// STUB: STUDIO 0x009466d0
Flag::Flag() {}
}

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
#include "Util/BrickColor.h"
namespace RBX {
static Reflection::PropDescriptor<Flag, RBX::BrickColor> prop_TeamColor("TeamColor", "Data", &Flag::getTeamColor, &Flag::setTeamColor);

// FUNCTION: STUDIO 0x009456e0
RBX::BrickColor Flag::getTeamColor() const
{
	return teamColor;
}

// STUB: STUDIO 0x009456f0
void Flag::setTeamColor(RBX::BrickColor value)
{
	if (teamColor != value)
	{
		teamColor = value;
		raisePropertyChanged(prop_TeamColor);
	}
}
}
