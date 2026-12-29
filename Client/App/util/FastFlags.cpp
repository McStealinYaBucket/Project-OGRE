/* App/util/FastFlags.cpp — October 2013 (static fast-flag storage).

   See include/Util/FastFlags.h for the symbol evidence and for the
   documented DELTA on the *values* (server-delivered at run time in the
   binary; fixed defaults here). */

#include "stdafx.h"

#include "Util/FastFlags.h"

namespace FFlag {

} // namespace FFlag

namespace DFFlag {

} // namespace DFFlag

namespace DFInt {

} // namespace DFInt

// Registered in 2013 by the files that use them (their own initializer blocks), not yet moved there.
// Defaults are the originals' .data/.bss values.
#include "FastLog.h"
FASTFLAGVARIABLE(PhysicsAllowAutoJointsWithSmallParts_DE6056, false)
FASTFLAGVARIABLE(RoundGuiAbsoluteSizeAndPosition, true)
FASTFLAGVARIABLE(CheckMouseOverWithClipping, true)
FASTFLAGVARIABLE(Physics60HZ, false)
FASTFLAGVARIABLE(LuaDebugger, false)
FASTFLAGVARIABLE(DebugCrashEnabled, true)
FASTFLAGVARIABLE(CamelCaseHackEnabled, true)
FASTFLAGVARIABLE(ImmediateYieldResultsEnabled, false)
FASTFLAGVARIABLE(AreSoundsFiltered, false)
FASTFLAGVARIABLE(DE4528Fixed, false)
FASTFLAGVARIABLE(FilterEmoteChat, false)
DYNAMIC_FASTFLAGVARIABLE(ShutdownScriptsThatGenerateSuperLongStrings, true)
DYNAMIC_FASTFLAGVARIABLE(LuaExceptionSignalEnabled, false)
DYNAMIC_FASTINTVARIABLE(LuaExceptionPlaceFilter, 0)
DYNAMIC_FASTINTVARIABLE(LuaExceptionThrottlingPercentage, 0)

FASTFLAGVARIABLE(US19829, true)
FASTFLAGVARIABLE(StopProcessingPacketsIfDataModelIsShuttingDown, false)
DYNAMIC_FASTFLAGVARIABLE(CrashIfDetectParentDesyncBug, false)
DYNAMIC_FASTFLAGVARIABLE(PartsStreamingEnabled, false)
FASTFLAGVARIABLE(DelayAddTopReplicationInstance, false)
DYNAMIC_FASTFLAGVARIABLE(PhysicsSenderUseTrySerializeId, true)
DYNAMIC_FASTFLAGVARIABLE(TouchSenderUseReliableOrdered, true)
FASTFLAGVARIABLE(SuppressSIGPIPEOnShutdown, false)
DYNAMIC_FASTFLAGVARIABLE(UseRenderingDistanceAsStreamingRadiusCap, true)
FASTFLAGVARIABLE(MarkRakNetSocketOnDelete, false)
FASTFLAGVARIABLE(ClickDrillDown, false)
DYNAMIC_FASTFLAGVARIABLE(DisableTaskSchedulerReflectedSettings, true)
FASTFLAGVARIABLE(DE4640Fixed, false)
DYNAMIC_FASTFLAGVARIABLE(ForceProdLoggingService, false)
DYNAMIC_FASTFLAGVARIABLE(DisableGetKeyframeSequence, false)
DYNAMIC_FASTFLAGVARIABLE(SanitizeKeyframeUrl, true)
DYNAMIC_FASTFLAGVARIABLE(CreateHumanoidRootNode, false)
DYNAMIC_FASTFLAGVARIABLE(UseCharacterRootForCameraTarget, false)
FASTFLAGVARIABLE(MouseCommandIdle, false)
FASTFLAGVARIABLE(TriggerIdleEventForPlayerMouse, true)
FASTFLAGVARIABLE(TriggerIdleEventForPlayerMouseFix, true)
FASTFLAGVARIABLE(ShowStreamingEnabledProp, false)
FASTFLAGVARIABLE(PlatformSkyboxEnable, true)
FASTFLAGVARIABLE(PhysicsLockGroupDraggerHitPointOntoSurface_DE6174, false)
FASTFLAGVARIABLE(PhysicsPreventGroupDraggerPlacementToMinus400_DE6267, false)
DYNAMIC_FASTFLAGVARIABLE(EnableNPCServerAnimation, false)
FASTFLAGVARIABLE(ResponsiveJump, false)
FASTFLAGVARIABLE(OptimizedDragger, false)
FASTFLAGVARIABLE(OptimizedDraggerEnableEdgeFaceCheck, false)
FASTFLAGVARIABLE(FlexibleTipping, false)
FASTFLAGVARIABLE(NoCollideLadderFilter, false)
FASTFLAGVARIABLE(QtFixToolDragging, false)

#ifdef OGRE_TARGET_STUDIO
FASTFLAGVARIABLE(RenderThumbnailSuppressOutput, false)
FASTFLAGVARIABLE(RenderThumbnailReuseContext, false)
FASTFLAGVARIABLE(DebugAdornsDisabled, false)
LOGVARIABLE(OutlineBrightnessMin, 255)
LOGVARIABLE(OutlineBrightnessMax, 255)
LOGVARIABLE(OutlineThickness, 30)
FASTFLAGVARIABLE(OutlineControlEnabled, false)
FASTFLAGVARIABLE(FRMFogEnabled, false)
FASTINTVARIABLE(FRMFogMinDistance, 1000)
FASTFLAGVARIABLE(RenderSoftParticles, false)
FASTFLAGVARIABLE(SSAOEnable, true)
FASTFLAGVARIABLE(SSAOForce, false)
FASTFLAGVARIABLE(SSAO_p1_downsample, true)
FASTFLAGVARIABLE(SSAO_p2_SSAO, true)
FASTFLAGVARIABLE(SSAO_p3_bx, true)
FASTFLAGVARIABLE(SSAO_p4_by, true)
FASTFLAGVARIABLE(SSAO_p5_composite, true)
FASTFLAGVARIABLE(RenderUseNPOTCaps, false)
LOGVARIABLE(RenderFastCluster, 0)
FASTFLAGVARIABLE(RenderFastClusterMergeBuffers, false)
FASTFLAGVARIABLE(RenderNewMegaCluster, false)
LOGVARIABLE(RenderTextureCompositor, 0)
LOGVARIABLE(RenderTextureCompositorBudget, 0)
FASTFLAGVARIABLE(RenderTextureCompositorDumpTextures, false)
FASTFLAGVARIABLE(RenderTextureCompositorUse32Bit, false)
LOGVARIABLE(RenderLightGrid, 0)
LOGVARIABLE(RenderLightGridPerf, 0)
FASTFLAGVARIABLE(RenderLightGridEnabled, true)
FASTFLAGVARIABLE(RenderLightGridSIMD, true)
FASTFLAGVARIABLE(RenderLightGridShadows, false)
FASTFLAGVARIABLE(RenderLightGridShadowsSmooth, false)
LOGVARIABLE(RenderLightGridAgeProportion, 5)
LOGVARIABLE(RenderLightGridBorderGlobalCutoff, 32)
LOGVARIABLE(RenderLightGridBorderSkylightCutoff, 32)
FASTFLAGVARIABLE(NewWaterMaterialEnable, false)
FASTFLAGVARIABLE(RenderNewFonts, false)
#else
DYNAMIC_FASTFLAGVARIABLE(DisableBatchPartHandlingInGC, false)
FASTFLAGVARIABLE(LogWhenNoMacAddressesCollectedInMachineIdUploader, false)
FASTFLAGVARIABLE(LoadPluginIconsAsAssets, true)
FASTFLAGVARIABLE(RenderInterpolateBillboardGui, true)
DYNAMIC_FASTFLAGVARIABLE(TrimExtraSlashesAfterRobloxDomain, true)
#endif
