#include "GfxBase/RenderStats.h"
#include "Util/Profiling.h"

namespace RBX {

// FUNCTION: STUDIO 0x006c4020
RenderStats::RenderStats()
	: cpuRenderTotal(new Profiling::CodeProfiler("3D CPU Total"))
	, culling(new Profiling::CodeProfiler("Culling"))
	, flip(new Profiling::CodeProfiler("Flipping Backbuffer"))
	, renderObjects(new Profiling::CodeProfiler("Render Objects"))
	, updateLighting(new Profiling::CodeProfiler("Update Lighting"))
	, adorn2D(new Profiling::CodeProfiler("Adorn 2D"))
	, adorn3D(new Profiling::CodeProfiler("Adorn 3D"))
	, visualEngineSceneUpdater(new Profiling::CodeProfiler("Visual Engine Scene Updater"))
	, finishRendering(new Profiling::CodeProfiler("Finish Rendering"))
	, renderTargetUpdate(new Profiling::CodeProfiler("RenderTarget Update"))
	, frameRateManager(new Profiling::CodeProfiler("Frame Rate Manager"))
	, textureCompositor(new Profiling::CodeProfiler("Texture Compositor"))
	, updateSceneGraph(new Profiling::CodeProfiler("Update SceneGraph"))
	, updateAllInvalidParts(new Profiling::CodeProfiler("updateAllInvalidParts"))
	, updateDynamicsAndAggregateStatics(new Profiling::CodeProfiler("updateDynamicsAndAggregateStatics"))
	, updateDynamicParts(new Profiling::CodeProfiler("updateDynamicParts"))
{
}

// FUNCTION: STUDIO 0x006c48f0
RenderStats::~RenderStats()
{
}

} // namespace RBX
