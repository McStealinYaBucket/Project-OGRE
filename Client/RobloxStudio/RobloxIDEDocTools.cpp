/* RobloxStudio/RobloxIDEDocTools.cpp -- October 2013. RobloxIDEDoc::preProcessVerb alone: it needs the real
   FillTool and MaterialTool of ToolsPart.h, whose names Commands.h (used by RobloxIDEDoc.cpp) still holds
   with stand-in classes. Moves into RobloxIDEDoc.cpp once Commands.h uses the real ones. */

#include "stdafx.h"
#include "RobloxIDEDoc.h"

#include <QStringList>

#include "V8DataModel/ToolsPart.h"
#include "V8DataModel/PartInstance.h"

// STUB: STUDIO 0x004cad90
void RobloxIDEDoc::preProcessVerb(const QStringList& tokens)
{
	if (tokens[0] == "actionFillColor")
	{
		RBX::FillTool::color.set(RBX::BrickColor::parse(tokens[1].toAscii().data()));
	}
	else if (tokens[0] == "actionMaterial")
	{
		if (tokens[1] == "Plastic")
			RBX::MaterialTool::material = RBX::PLASTIC_MATERIAL;
		else if (tokens[1] == "Slate")
			RBX::MaterialTool::material = RBX::SLATE_MATERIAL;
		else if (tokens[1] == "Wood")
			RBX::MaterialTool::material = RBX::WOOD_MATERIAL;
		else if (tokens[1] == "Concrete")
			RBX::MaterialTool::material = RBX::CONCRETE_MATERIAL;
		else if (tokens[1] == "CorrodedMetal")
			RBX::MaterialTool::material = RBX::RUST_MATERIAL;
		else if (tokens[1] == "DiamondPlate")
			RBX::MaterialTool::material = RBX::DIAMONDPLATE_MATERIAL;
		else if (tokens[1] == "Foil")
			RBX::MaterialTool::material = RBX::ALUMINUM_MATERIAL;
		else if (tokens[1] == "Grass")
			RBX::MaterialTool::material = RBX::GRASS_MATERIAL;
		else if (tokens[1] == "Ice")
			RBX::MaterialTool::material = RBX::ICE_MATERIAL;
	}
}
