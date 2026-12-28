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
Flag::Flag()
{
	setName(sFlag);
}
}

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
#include "Util/BrickColor.h"
namespace RBX {
static Reflection::PropDescriptor<Flag, RBX::BrickColor> prop_Color("TeamColor", "Data", &Flag::getTeamColor, &Flag::setTeamColor);

// FUNCTION: PLAYER 0x008d99c0
// FUNCTION: STUDIO 0x009456e0
RBX::BrickColor Flag::getTeamColor() const
{
	return teamColor;
}

// STUB: PLAYER 0x008d99d0
// STUB: STUDIO 0x009456f0
void Flag::setTeamColor(RBX::BrickColor color)
{
	this->teamColor = color;
	raisePropertyChanged(prop_Color);
}
}

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX {

}
