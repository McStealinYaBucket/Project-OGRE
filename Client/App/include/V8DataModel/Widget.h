/* V8DataModel/Widget.h -- October 2013 STUB (minimal shell).
   Evidence: BackpackItem parent (NonFactoryProduct<BackpackItem, Widget> 0x3EEEE0); Widget C2 0x5D2E3C;
     sWidget = "Widget" (0.125 metadata class list).
   TODO: full decompile.
   Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8datamodel/Widget.h */

#pragma once

#include "V8DataModel/Item.h"

namespace RBX {

	// 2013 RTTI: a plain GuiItem without a class descriptor of its own (BackpackItem's NonFactoryProduct base).
	// SIZE 0x78
	class Widget
		: public GuiItem
	{
	public:
		Widget() {}

		/*override*/ virtual GuiResponse process(const GuiEvent& event);	// STUDIO 0x009c69e0
	private:
		GuiResponse processMouse(const GuiEvent& event);	// STUDIO 0x009c6790

		int m_unk0x74;	// BackpackItem's GuiDrawImage starts at 0x78 (STUDIO 0x007aea25)
	public:
		G3D::Color4 getFontColor();
	};

} // namespace RBX
