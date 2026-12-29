/* App/Gui/Widget.cpp -- October 2013: Widget's two mouse handlers, STUDIO 0x009c6790 and 0x009c69e0. */

#include "stdafx.h"

#include "V8DataModel/Widget.h"
#include "decomp.h"

namespace RBX {

	// STUB: STUDIO 0x009c6790
	GuiResponse Widget::processMouse(const GuiEvent& event)
	{
		STUB(0x009c6790);
		return GuiResponse();
	}

	// STUB: STUDIO 0x009c69e0
	GuiResponse Widget::process(const GuiEvent& event)
	{
		if (isVisible() && event.isMouseEvent())
			return processMouse(event);
		return GuiResponse();
	}

}
