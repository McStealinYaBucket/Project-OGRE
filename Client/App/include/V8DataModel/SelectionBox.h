/* SelectionBox.h -- October 2013. The March 2016 class; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2009 ROBLOX Corporation, All Rights Reserved */

#pragma once
#include "Util/G3DCore.h"
#include "V8Tree/Instance.h"
#include "Util/BrickColor.h"

#include "V8DataModel/Adornment.h"
#include "decomp.h"
#include "GfxBase/IAdornable.h"

namespace RBX
{
	extern const char* const sSelectionBox;

	class SelectionBox
		: public DescribedCreatable<SelectionBox, PVAdornment, sSelectionBox>
	{
	public:
		SelectionBox();

		void setSurfaceColor(Color3 value);
		Color3 getSurfaceColor() const {
	STUB(0x7d00000b);
	return Color3();
}

		void setSurfaceBrickColor(BrickColor value);
		BrickColor getSurfaceBrickColor() const {
	STUB(0x7d00000a);
	return BrickColor();
}

		void setSurfaceTransparency(float value);
		float getSurfaceTransparency() const {
	STUB(0x7d000009);
	return float();
}

		void setLineThickness(float value);
		float getLineThickness() const {
	STUB(0x7d000008);
	return float();
}

		////////////////////////////////////////////////////////////////////////////////////
		// 
		// IAdornable
		/*override*/ void render3dAdorn(Adorn* adorn);

		////////////////////////////////////////////////////////////////////////////////////
		// 
		// Instance
		/*override*/ bool askSetParent(const Instance* instance) const { return true; }

	private:
	};

}


