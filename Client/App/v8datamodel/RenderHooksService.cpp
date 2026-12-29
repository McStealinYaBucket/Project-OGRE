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

#include "decomp.h"
// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::BoundFuncDesc<RenderHooksService, void()> func_ReloadShaders(&RenderHooksService::reloadShaders, "ReloadShaders", Security::LocalUser);
static Reflection::BoundFuncDesc<RenderHooksService, void(int)> func_EnableQueue(&RenderHooksService::enableQueue, "EnableQueue", "qId", Security::LocalUser);
static Reflection::BoundFuncDesc<RenderHooksService, void(int)> func_DisableQueue(&RenderHooksService::disableQueue, "DisableQueue", "qId", Security::LocalUser);
static Reflection::BoundFuncDesc<RenderHooksService, void()> printMetrics(&RenderHooksService::captureMetrics, "CaptureMetrics", Security::LocalUser);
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

// FUNCTION: PLAYER 0x00737600
// FUNCTION: STUDIO 0x00882ba0
void RenderHooksService::reloadShaders()
{
	reloadShadersSignal();
}

// FUNCTION: PLAYER 0x00737610
// FUNCTION: STUDIO 0x00882bb0
void RenderHooksService::enableQueue(int arg1)
{
	enableQueueSignal(arg1);
}

// FUNCTION: PLAYER 0x00737620
// FUNCTION: STUDIO 0x00882bc0
void RenderHooksService::disableQueue(int arg1)
{
	disableQueueSignal(arg1);
}

// FUNCTION: PLAYER 0x00737300
// FUNCTION: STUDIO 0x00882b20
void RenderHooksService::captureMetrics()
{
	if (renderHooks)
		renderHooks->captureMetrics(metrics);
}

// FUNCTION: PLAYER 0x007372e0
// FUNCTION: STUDIO 0x00882b00
void RenderHooksService::resizeWindow(int arg1, int arg2)
{
	if (windowHooks)
		windowHooks->resizeWindow(arg1, arg2);
}

// FUNCTION: PLAYER 0x00737270
// FUNCTION: STUDIO 0x00882a90
double RenderHooksService::getPresentTime()
{
	return metrics.presentTime;
}

// FUNCTION: PLAYER 0x00737280
// FUNCTION: STUDIO 0x00882aa0
double RenderHooksService::getGPUDelay()
{
	return metrics.gpuDelay;
}

// FUNCTION: PLAYER 0x00737290
// FUNCTION: STUDIO 0x00882ab0
double RenderHooksService::getRenderAve()
{
	return metrics.renderAve;
}

// FUNCTION: PLAYER 0x007372a0
// FUNCTION: STUDIO 0x00882ac0
double RenderHooksService::getRenderConfMin()
{
	return metrics.renderConfMin;
}

// FUNCTION: PLAYER 0x007372b0
// FUNCTION: STUDIO 0x00882ad0
double RenderHooksService::getRenderConfMax()
{
	return metrics.renderConfMax;
}

// FUNCTION: PLAYER 0x007372c0
// FUNCTION: STUDIO 0x00882ae0
double RenderHooksService::getRenderStd()
{
	return metrics.renderStd;
}

// FUNCTION: PLAYER 0x007372d0
// FUNCTION: STUDIO 0x00882af0
double RenderHooksService::getDeltaAve()
{
	return metrics.deltaAve;
}

// FUNCTION: PLAYER 0x00737340
// FUNCTION: STUDIO 0x00882b60
void RenderHooksService::enableAdorns(bool arg1)
{
	if (renderHooks)
		renderHooks->enableAdorns(arg1);
}

// FUNCTION: PLAYER 0x00737320
// FUNCTION: STUDIO 0x00882b40
void RenderHooksService::printScene()
{
	if (renderHooks)
		renderHooks->printScene();
}
}
