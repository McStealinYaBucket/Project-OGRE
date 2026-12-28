/* App/v8datamodel/RenderHooksService.cpp -- October 2013 STUB (sName + empty reflection).
   TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/RenderHooksService.h"

namespace RBX {
	const char* const sRenderHooksService = "RenderHooksService";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

namespace RBX {
// STUB: PLAYER 0x00737ad0
// STUB: STUDIO 0x008830a0
RenderHooksService::RenderHooksService() {}
}

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::BoundFuncDesc<RenderHooksService, void()> func_ReloadShaders(&RenderHooksService::reloadShaders, "ReloadShaders", Security::LocalUser);
static Reflection::BoundFuncDesc<RenderHooksService, void(int)> func_EnableQueue(&RenderHooksService::enableQueue, "EnableQueue", "qId", Security::LocalUser);
static Reflection::BoundFuncDesc<RenderHooksService, void(int)> func_DisableQueue(&RenderHooksService::disableQueue, "DisableQueue", "qId", Security::LocalUser);
static Reflection::BoundFuncDesc<RenderHooksService, void()> func_CaptureMetrics(&RenderHooksService::captureMetrics, "CaptureMetrics", Security::LocalUser);
static Reflection::BoundFuncDesc<RenderHooksService, void(int, int)> func_ResizeWindow(&RenderHooksService::resizeWindow, "ResizeWindow", "width", "height", Security::LocalUser);
static Reflection::BoundFuncDesc<RenderHooksService, double()> func_GetPresentTime(&RenderHooksService::getPresentTime, "GetPresentTime", Security::LocalUser);
static Reflection::BoundFuncDesc<RenderHooksService, double()> func_GetGPUDelay(&RenderHooksService::getGPUDelay, "GetGPUDelay", Security::LocalUser);
static Reflection::BoundFuncDesc<RenderHooksService, double()> func_GetRenderAve(&RenderHooksService::getRenderAve, "GetRenderAve", Security::LocalUser);
static Reflection::BoundFuncDesc<RenderHooksService, double()> func_GetRenderConfMin(&RenderHooksService::getRenderConfMin, "GetRenderConfMin", Security::LocalUser);
static Reflection::BoundFuncDesc<RenderHooksService, double()> func_GetRenderConfMax(&RenderHooksService::getRenderConfMax, "GetRenderConfMax", Security::LocalUser);
static Reflection::BoundFuncDesc<RenderHooksService, double()> func_GetRenderStd(&RenderHooksService::getRenderStd, "GetRenderStd", Security::LocalUser);
static Reflection::BoundFuncDesc<RenderHooksService, double()> func_GetDeltaAve(&RenderHooksService::getDeltaAve, "GetDeltaAve", Security::LocalUser);
static Reflection::BoundFuncDesc<RenderHooksService, void(bool)> func_EnableAdorns(&RenderHooksService::enableAdorns, "EnableAdorns", "enabled", Security::LocalUser);
static Reflection::BoundFuncDesc<RenderHooksService, void()> func_PrintScene(&RenderHooksService::printScene, "PrintScene", Security::LocalUser);

// STUB: STUDIO 0x00882ba0
void RenderHooksService::reloadShaders()
{
}

// STUB: STUDIO 0x00882bb0
void RenderHooksService::enableQueue(int arg1)
{
}

// STUB: STUDIO 0x00882bc0
void RenderHooksService::disableQueue(int arg1)
{
}

// STUB: STUDIO 0x00882b20
void RenderHooksService::captureMetrics()
{
}

// STUB: STUDIO 0x00882b00
void RenderHooksService::resizeWindow(int arg1, int arg2)
{
}

// STUB: STUDIO 0x00882a90
double RenderHooksService::getPresentTime()
{
	return double();
}

// STUB: STUDIO 0x00882aa0
double RenderHooksService::getGPUDelay()
{
	return double();
}

// STUB: STUDIO 0x00882ab0
double RenderHooksService::getRenderAve()
{
	return double();
}

// STUB: STUDIO 0x00882ac0
double RenderHooksService::getRenderConfMin()
{
	return double();
}

// STUB: STUDIO 0x00882ad0
double RenderHooksService::getRenderConfMax()
{
	return double();
}

// STUB: STUDIO 0x00882ae0
double RenderHooksService::getRenderStd()
{
	return double();
}

// STUB: STUDIO 0x00882af0
double RenderHooksService::getDeltaAve()
{
	return double();
}

// STUB: STUDIO 0x00882b60
void RenderHooksService::enableAdorns(bool arg1)
{
}

// STUB: STUDIO 0x00882b40
void RenderHooksService::printScene()
{
}
}
