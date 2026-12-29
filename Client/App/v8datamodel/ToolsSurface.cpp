/* App/v8datamodel/ToolsSurface.cpp -- October 2013, from the 2013 bytes (2013 path V8DataModel\ToolsSurface.cpp).
   TToolVerb<T>'s ctor (CommonVerbs.obj) reads each one through Name::declare<sT>(). */

#include "stdafx.h"

#include "V8DataModel/ToolsSurface.h"
#include "V8DataModel/ChangeHistory.h"
#include "V8DataModel/PartInstance.h"
#include "V8DataModel/Workspace.h"
#include "AppDraw/DrawAdorn.h"
#include "Util/SoundService.h"
#include "FastLog.h"

LOGGROUP(MouseCommandLifetime)


namespace RBX {

	// GLOBAL: PLAYER 0x00b8d388
	// GLOBAL: STUDIO 0x00c637a8
	const char* const sFlatTool = "Flat";

	// GLOBAL: PLAYER 0x00b8d38c
	// GLOBAL: STUDIO 0x00c637ac
	const char* const sGlueTool = "Glue";

	// GLOBAL: PLAYER 0x00b8d390
	// GLOBAL: STUDIO 0x00c637b0
	const char* const sWeldTool = "Weld";

	// GLOBAL: PLAYER 0x00b8d394
	// GLOBAL: STUDIO 0x00c637b4
	const char* const sStudsTool = "Studs";

	// GLOBAL: PLAYER 0x00b8d398
	// GLOBAL: STUDIO 0x00c637b8
	const char* const sInletTool = "Inlet";

	// GLOBAL: PLAYER 0x00b8d39c
	// GLOBAL: STUDIO 0x00c637bc
	const char* const sUniversalTool = "Universal";

	// GLOBAL: PLAYER 0x00b8d3a0
	// GLOBAL: STUDIO 0x00c637c0
	const char* const sHingeTool = "Hinge";

	// GLOBAL: PLAYER 0x00b8d3a4
	// GLOBAL: STUDIO 0x00c637c4
	const char* const sRightMotorTool = "RightMotor";

	// GLOBAL: PLAYER 0x00b8d3a8
	// GLOBAL: STUDIO 0x00c637c8
	const char* const sLeftMotorTool = "LeftMotor";

	// GLOBAL: PLAYER 0x00b8d3ac
	// GLOBAL: STUDIO 0x00c637cc
	const char* const sOscillateMotorTool = "OscillateMotor";

	// GLOBAL: PLAYER 0x00b8d3b0
	// GLOBAL: STUDIO 0x00c637d0
	const char* const sSmoothNoOutlinesTool = "SmoothNoOutlines";


// STUB: STUDIO 0x009f93f0
SurfaceTool::SurfaceTool(Workspace* workspace)
	: MouseCommand(workspace)
{
	FASTLOG1(FLog::MouseCommandLifetime, "Surface Tool created: %p", this);
}

// STUB: STUDIO 0x009f9270
SurfaceTool::~SurfaceTool()
{
	FASTLOG1(FLog::MouseCommandLifetime, "Surface Tool destroyed: %p", this);
}

// STUB: STUDIO 0x009f9520
void SurfaceTool::onMouseHover(const UIEvent& uiEvent)
{
	PartInstance* part;
	surface = getSurface(workspace, uiEvent, NULL, part, surfaceId);
	partInstance = shared_from(surface.getPartInstance() ? part : NULL);
}

// STUB: STUDIO 0x009f96c0
shared_ptr<MouseCommand> SurfaceTool::onMouseDown(const UIEvent& uiEvent)
{
	onMouseHover(uiEvent);

	if (surface.getPartInstance())
	{
		doAction(&surface);
		ServiceProvider::create<Soundscape::SoundService>(workspace)->playStockSound(PING_SOUND);
		ChangeHistoryService::requestWaypoint(name.c_str(), workspace);
		workspace->getDataState().setDirty(true);
	}
	return shared_ptr<MouseCommand>();
}

// STUB: STUDIO 0x009f9330
void SurfaceTool::render3dAdorn(Adorn* adorn)
{
	if (partInstance)
	{
		RBXASSERT(surface.getPartInstance());
		DrawAdorn::partSurface(partInstance->getPart(), surface.getNormalId(), adorn);
	}
}

// FUNCTION: STUDIO 0x009f9150
void FlatTool::doAction(Surface* surface)
{
	surface->getPartInstance()->destroyImplicitJoints();
	surface->flat();
	surface->getPartInstance()->join();
}

// FUNCTION: STUDIO 0x009f9750
void GlueTool::doAction(Surface* surface)
{
	surface->getPartInstance()->destroyImplicitJoints();
	surface->flat();
	surface->setSurfaceType(GLUE);
	surface->getPartInstance()->join();
	ServiceProvider::create<Soundscape::SoundService>(workspace)->playStockSound(PING_SOUND);
}

// FUNCTION: STUDIO 0x009f97a0
void WeldTool::doAction(Surface* surface)
{
	surface->getPartInstance()->destroyImplicitJoints();
	surface->flat();
	surface->setSurfaceType(WELD);
	surface->getPartInstance()->join();
	ServiceProvider::create<Soundscape::SoundService>(workspace)->playStockSound(PING_SOUND);
}

// FUNCTION: STUDIO 0x009f97f0
void StudsTool::doAction(Surface* surface)
{
	surface->getPartInstance()->destroyImplicitJoints();
	surface->flat();
	surface->setSurfaceType(STUDS);
	surface->getPartInstance()->join();
	ServiceProvider::create<Soundscape::SoundService>(workspace)->playStockSound(PING_SOUND);
}

// FUNCTION: STUDIO 0x009f9840
void InletTool::doAction(Surface* surface)
{
	surface->getPartInstance()->destroyImplicitJoints();
	surface->flat();
	surface->setSurfaceType(INLET);
	surface->getPartInstance()->join();
	ServiceProvider::create<Soundscape::SoundService>(workspace)->playStockSound(PING_SOUND);
}

// FUNCTION: STUDIO 0x009f9890
void UniversalTool::doAction(Surface* surface)
{
	surface->getPartInstance()->destroyImplicitJoints();
	surface->flat();
	surface->setSurfaceType(UNIVERSAL);
	surface->getPartInstance()->join();
	ServiceProvider::create<Soundscape::SoundService>(workspace)->playStockSound(PING_SOUND);
}

// FUNCTION: STUDIO 0x009f98e0
void SmoothNoOutlinesTool::doAction(Surface* surface)
{
	surface->getPartInstance()->destroyImplicitJoints();
	surface->flat();
	surface->setSurfaceType(NO_SURFACE_NO_OUTLINES);
	surface->getPartInstance()->join();
	ServiceProvider::create<Soundscape::SoundService>(workspace)->playStockSound(PING_SOUND);
}

// FUNCTION: STUDIO 0x009f9180
void HingeTool::doAction(Surface* surface)
{
	surface->getPartInstance()->destroyImplicitJoints();
	surface->setSurfaceType(ROTATE);
	surface->setSurfaceInput(LegacyController::NO_INPUT);
	surface->setParamA(0.0f);
	surface->setParamB(0.0f);
	surface->getPartInstance()->join();
}

// FUNCTION: STUDIO 0x009f91d0
void LeftMotorTool::doAction(Surface* surface)
{
	surface->getPartInstance()->destroyImplicitJoints();
	surface->setSurfaceType(ROTATE_V);
	surface->setSurfaceInput(LegacyController::CONSTANT_INPUT);
	surface->setParamA(-0.1f);
	surface->setParamB(0.1f);
	surface->getPartInstance()->join();
}

// FUNCTION: STUDIO 0x009f9220
void OscillateMotorTool::doAction(Surface* surface)
{
	surface->getPartInstance()->destroyImplicitJoints();
	surface->setSurfaceType(ROTATE_V);
	surface->setSurfaceInput(LegacyController::SIN_INPUT);
	surface->setParamA(-0.1f);
	surface->setParamB(0.1f);
	surface->getPartInstance()->join();
}

void RightMotorTool::doAction(Surface* surface)
{
	surface->getPartInstance()->destroyImplicitJoints();
	surface->setSurfaceType(ROTATE_V);
	surface->setSurfaceInput(LegacyController::CONSTANT_INPUT);
	surface->setParamA(-0.1f);
	surface->setParamB(0.1f);
	surface->getPartInstance()->join();
}

} // namespace RBX
