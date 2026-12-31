/* App/v8datamodel/ToolsPart.cpp -- October 2013, from the 2013 bytes (no 2013 __FILE__; 2016 path).
   TToolVerb<T>'s ctor (CommonVerbs.obj) reads each one through Name::declare<sT>(). */

#include "stdafx.h"

#include "V8DataModel/ToolsPart.h"
#include "V8DataModel/PartInstance.h"
#include "V8DataModel/ChangeHistory.h"
#include "V8DataModel/Workspace.h"
#include "Util/SoundService.h"
#include "FastLog.h"

LOGGROUP(MouseCommandLifetime)


namespace RBX {

	// GLOBAL: PLAYER 0x00bafc88
	// GLOBAL: STUDIO 0x00c1c2bc
	const char* const sFillTool = "Fill";

	// GLOBAL: PLAYER 0x00bafc8c
	// GLOBAL: STUDIO 0x00c1c2c0
	const char* const sMaterialTool = "Material";

	// GLOBAL: PLAYER 0x00bafc90
	// GLOBAL: STUDIO 0x00c1c2c4
	const char* const sDropperTool = "Dropper";

} // namespace RBX

namespace RBX {
// GLOBAL: STUDIO 0x00ee763c
PartMaterial MaterialTool::material = PLASTIC_MATERIAL;
// GLOBAL: STUDIO 0x00ee7640
FillToolColor FillTool::color;
FillToolColor::FillToolColor() : color(BrickColor(194)) {}
}

namespace RBX {

// FUNCTION: STUDIO 0x008511e0
PartTool::PartTool(Workspace* workspace)
	: MouseCommand(workspace)
{
	FASTLOG1(FLog::MouseCommandLifetime, "PartTool created: %p", this);
}

// FUNCTION: STUDIO 0x00851070
PartTool::~PartTool()
{
	FASTLOG1(FLog::MouseCommandLifetime, "PartTool destroyed: %p", this);
}

// FUNCTION: STUDIO 0x00851130
void PartTool::render3dAdorn(Adorn* adorn)
{
	if (partInstance)
		partInstance->render3dSelect(adorn, SELECT_NORMAL);
}

// STUB: STUDIO 0x00851510
void PartTool::onMouseHover(const UIEvent& uiEvent)
{
	partInstance = shared_from(getPart(workspace, uiEvent));
}

// STUB: STUDIO 0x008515b0
shared_ptr<MouseCommand> FillTool::onMouseDown(const UIEvent& uiEvent)
{
	if (PartInstance* part = getPart(workspace, uiEvent))
	{
		part->setColor(color.get());
		ServiceProvider::create<Soundscape::SoundService>(workspace)->playStockSound(SPLAT_SOUND);
		ChangeHistoryService::requestWaypoint(getName().c_str(), workspace);
		workspace->getDataState().setDirty(true);
	}
	return shared_ptr<MouseCommand>();
}

// STUB: STUDIO 0x00851650
shared_ptr<MouseCommand> MaterialTool::onMouseDown(const UIEvent& uiEvent)
{
	if (PartInstance* part = getPart(workspace, uiEvent))
	{
		part->setRenderMaterial(material);
		ServiceProvider::create<Soundscape::SoundService>(workspace)->playStockSound(SPLAT_SOUND);
		ChangeHistoryService::requestWaypoint(getName().c_str(), workspace);
		workspace->getDataState().setDirty(true);
	}
	return shared_ptr<MouseCommand>();
}

// STUB: STUDIO 0x008516f0
shared_ptr<MouseCommand> DropperTool::onMouseDown(const UIEvent& uiEvent)
{
	if (PartInstance* part = getPart(workspace, uiEvent))
		FillTool::color.set(part->getColor());

	ServiceProvider::create<Soundscape::SoundService>(workspace)->playStockSound(CLICK_SOUND);
	return Creatable<MouseCommand>::create<FillTool>(workspace);
}

} // namespace RBX
