/* App/v8datamodel/Widget.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/Widget.h"
#include "V8DataModel/InputObject.h"
#include "Util/UIEvent.h"
#include "Gui/Adorn.h"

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

// --- 2016 members 2013 code calls: functions ours lacked (wave 25; from the March 2016 source, STUB until the bytes agree) ---
#include "Gui/Widget.h"
#include "AppDraw/Draw.h"

#include "decomp.h"
namespace RBX {
/////////////////////////////////////////////////////////////////////////////////////
//
// Widget
//


//- Widget::Widget()
//- {
//- STUB(0x7d000200);
//- }

//- GuiResponse Widget::processMouse(const UIEvent& uiEvent)
//- {
//- STUB(0x7d0000e6);
//- }

//- GuiResponse Widget::processKey(const UIEvent& uiEvent)
//- {
//- STUB(0x7d00017f);
//- }

//- GuiResponse Widget::process(const UIEvent& uiEvent)
//- {
//- STUB(0x7d00017e);
//- }

//- void Widget::render2d(Adorn* adorn)
//- {
//- STUB(0x7d00017d);
//- }
}
// --- end of 2016 members ---
