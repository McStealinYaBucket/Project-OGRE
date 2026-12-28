/* SelectionBox.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2009 ROBLOX Corporation, All Rights Reserved */
#include "stdafx.h"

#include "V8DataModel/SelectionBox.h"
#include "V8DataModel/PartInstance.h"
#include "V8DataModel/ModelInstance.h"
#include "AppDraw/DrawAdorn.h"
#include "AppDraw/Draw.h"

#include "decomp.h"
#include "Gui/Adorn.h"


// Reflection descriptors, from the 2013 initializers
namespace RBX {
}

DYNAMIC_FASTFLAG(GuiBase3dReplicateColor3WithBrickColor)

namespace RBX {

const char* const sSelectionBox = "SelectionBox";



// FUNCTION: PLAYER 0x009306b0
// FUNCTION: STUDIO 0x00958b90
SelectionBox::SelectionBox()
	: DescribedCreatable<SelectionBox, PVAdornment, sSelectionBox>("SelectionBox")
{
}

static void renderPart(Adorn* adorn, const Part& part, Color3 color, float transparency, Color3 surfaceColor, float surfaceTransparency, float lineThickness)
{
	if (transparency < 1)
	{
		Color4 alphaColor(color, 1.0f - transparency);

		Draw::selectionBox(part, adorn, alphaColor, lineThickness);
	}

	if (surfaceTransparency < 1)
	{
		Color4 alphaColor(surfaceColor, 1.0f - surfaceTransparency);

		adorn->setObjectToWorldMatrix(part.coordinateFrame);
		adorn->box(Extents(-part.gridSize * 0.5f, part.gridSize * 0.5f), alphaColor);
	}
}

void SelectionBox::render3dAdorn(Adorn* adorn)
{
	STUB(0x7d000133);
}

void SelectionBox::setSurfaceBrickColor(BrickColor value)
{
	setSurfaceColor(value.color3());
}

void SelectionBox::setSurfaceColor(Color3 value)
{
	STUB(0x7d000132);
}

void SelectionBox::setSurfaceTransparency(float value)
{
	STUB(0x7d000131);
}

void SelectionBox::setLineThickness(float value)
{
	STUB(0x7d000130);
}


}
