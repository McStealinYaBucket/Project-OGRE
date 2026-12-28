/* App/v8datamodel/Widget.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/Widget.h"

namespace RBX {
	const char* const sWidget = "Widget";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {
RBX_REGISTER_CLASS(RBX::Widget);
}

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX {
// FUNCTION: PLAYER 0x006c8a20
// FUNCTION: STUDIO 0x007aa340
G3D::Color4 Widget::getFontColor()
{
return G3D::Color3::white();
}




}
