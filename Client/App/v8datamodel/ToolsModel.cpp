/* App/v8datamodel/ToolsModel.cpp -- October 2013, from the 2013 bytes (no 2013 __FILE__; 2016 path).
   TToolVerb<T>'s ctor (CommonVerbs.obj) reads each one through Name::declare<sT>(). */

#include "stdafx.h"

#include "V8DataModel/ToolsModel.h"
#include "V8DataModel/ChangeHistory.h"
#include "V8DataModel/PartInstance.h"
#include "V8DataModel/Workspace.h"
#include "Util/SoundService.h"
#include "FastLog.h"

LOGGROUP(MouseCommandLifetime)


namespace RBX {

	// GLOBAL: PLAYER 0x00bafd68
	// GLOBAL: STUDIO 0x00c71fac
	const char* const sAnchorTool = "Anchor";

	// GLOBAL: PLAYER 0x00bafd6c
	// GLOBAL: STUDIO 0x00c71fb0
	const char* const sLockTool = "Lock";


// FUNCTION: STUDIO 0x00a4a450
ModelTool::ModelTool(Workspace* workspace)
	: MouseCommand(workspace)
{
	FASTLOG1(FLog::MouseCommandLifetime, "ModelTool created: %p", this);
}

// FUNCTION: STUDIO 0x00a4a2c0
ModelTool::~ModelTool()
{
	FASTLOG1(FLog::MouseCommandLifetime, "ModelTool destroyed: %p", this);
}

// STUB: STUDIO 0x00a4a370
void ModelTool::render3dAdorn(Adorn* adorn)
{
	if (IAdornable* adornable = dynamic_cast<IAdornable*>(topInstance.get()))
		adornable->render3dSelect(adorn, SELECT_NORMAL);
}

// STUB: STUDIO 0x00a4a4d0
void ModelTool::onMouseHover(const UIEvent& uiEvent)
{
	if (PartInstance* part = getPart(workspace, uiEvent))
		topInstance = shared_from(Workspace::findTopInstance(part));
}

// STUB: STUDIO 0x00a4a590
static void setAnchored(shared_ptr<Instance> instance, const bool& anchored);

struct AnchorVisitor
{
	bool anchored;
	void operator()(shared_ptr<Instance> instance)
	{
		if (PartInstance* part = Instance::fastDynamicCast<PartInstance>(instance.get()))
			part->setAnchored(anchored);
		else
			instance->visitChildren(*this);
	}
};

// FUNCTION: STUDIO 0x00a4a640
static void setAnchored(shared_ptr<Instance> instance, const bool& anchored)
{
	AnchorVisitor visitor;
	visitor.anchored = anchored;
	visitor(instance);
}

// STUB: STUDIO 0x00a4a6f0
static PartInstance* findUnanchoredPart(Instance* instance)
{
	if (PartInstance* part = Instance::fastDynamicCast<PartInstance>(instance))
		if (!part->getAnchored())
			return part;

	if (shared_ptr<const Instances> children = instance->getChildren2())
		for (Instances::const_iterator iter = children->begin(); iter != children->end(); ++iter)
			if (PartInstance* part = findUnanchoredPart(iter->get()))
				return part;
	return NULL;
}

// STUB: STUDIO 0x00a4a830
void AnchorTool::onMouseHover(const UIEvent& uiEvent)
{
	shared_ptr<Instance> previous = topInstance;
	ModelTool::onMouseHover(uiEvent);
	if (previous != topInstance)
		allAnchored = topInstance && !findUnanchoredPart(topInstance.get());
}

// FUNCTION: STUDIO 0x00a4a8f0
shared_ptr<MouseCommand> AnchorTool::onMouseDown(const UIEvent& uiEvent)
{
	if (topInstance && !PartInstance::getLocked(topInstance.get()))
	{
		setAnchored(topInstance, !allAnchored);
		ChangeHistoryService::requestWaypoint("Anchor", workspace);
		allAnchored = !findUnanchoredPart(topInstance.get());
		ServiceProvider::create<Soundscape::SoundService>(workspace)->playStockSound(PING_SOUND);
	}
	return shared_from(this);
}

// STUB: STUDIO 0x00a4a3b0
const std::string AnchorTool::getCursorName() const
{
	return topInstance && allAnchored ? "UnAnchorCursor" : "AnchorCursor";
}

// STUB: STUDIO 0x00a4aa20
shared_ptr<MouseCommand> LockTool::onMouseDown(const UIEvent& uiEvent)
{
	if (topInstance)
	{
		PartInstance::setLocked(topInstance.get(), !PartInstance::getLocked(topInstance.get()));
		ChangeHistoryService::requestWaypoint("Lock", workspace);
		ServiceProvider::create<Soundscape::SoundService>(workspace)->playStockSound(PING_SOUND);
	}
	return shared_from(this);
}

// STUB: STUDIO 0x00a4a400
const std::string LockTool::getCursorName() const
{
	return topInstance && PartInstance::getLocked(topInstance.get()) ? "UnlockCursor" : "LockCursor";
}

} // namespace RBX
