/* App/v8datamodel/FastLogSettings.cpp -- October 2013.
   2013 registers most of its log groups and fast flags from this one TU, as the 2016 tree does: the
   dynamic initializers run in one block at PLAYER 0x00a65060..0x00a663b0 (STUDIO 0x00b1c230..0x00b1d790),
   each `Register*(name, &var, NULL, kind)`. Names, order and kinds are those calls'; defaults are the
   variables' .data/.bss values, equal in both targets. A name missing from the run below is still
   defined in its user's file (ScriptContext, World, Primitive, Instance, Sound, ...). */

#include "stdafx.h"
#include "FastLog.h"
#include "V8DataModel/GlobalSettings.h"

LOGVARIABLE(VideoCapture, 0)
namespace FLog {
	// GLOBAL: PLAYER 0x00de3f41
	// GLOBAL: STUDIO 0x00f84e19
	Channel Verbs = 0;
	int VerbsIniter = RegisterLogGroup("Verbs", &Verbs, NULL, FASTVARTYPE_STATIC);
}
LOGVARIABLE(Plugins, 0)
LOGVARIABLE(COMCalls, 1)
LOGVARIABLE(FullWindowMessages, 0)
namespace FLog {
	// GLOBAL: PLAYER 0x00d30edd
	// GLOBAL: STUDIO 0x00ec17c9
	Channel RobloxWndInit = 1;
	int RobloxWndInitIniter = RegisterLogGroup("RobloxWndInit", &RobloxWndInit, NULL, FASTVARTYPE_STATIC);
}
namespace FLog {
	// GLOBAL: PLAYER 0x00d30ede
	// GLOBAL: STUDIO 0x00ec17ca
	Channel CrashReporterInit = 1;
	int CrashReporterInitIniter = RegisterLogGroup("CrashReporterInit", &CrashReporterInit, NULL, FASTVARTYPE_STATIC);
}
LOGVARIABLE(Explorer, 0)
LOGVARIABLE(HardwareMouse, 2)
LOGVARIABLE(UserInputProfile, 0)
LOGVARIABLE(DragProfile, 0)
namespace FLog {
	// GLOBAL: PLAYER 0x00de3f47
	// GLOBAL: STUDIO 0x00f84e1f
	Channel GuiTargetLifetime = 0;
	int GuiTargetLifetimeIniter = RegisterLogGroup("GuiTargetLifetime", &GuiTargetLifetime, NULL, FASTVARTYPE_STATIC);
}
LOGVARIABLE(MouseCommandLifetime, 0)
LOGVARIABLE(RCCServiceInit, 1)
LOGVARIABLE(RCCDataModelInit, 1)
LOGVARIABLE(RCCServiceJobs, 1)
LOGVARIABLE(GoldenHashes, 1)
LOGVARIABLE(DeviceLost, 0)
LOGVARIABLE(FRM, 0)
LOGVARIABLE(AdornableLifetime, 0)
LOGVARIABLE(AdornRenderStats, 0)
LOGVARIABLE(ViewRbxBase, 2)
LOGVARIABLE(ViewRbxInit, 1)
LOGVARIABLE(ThumbnailRender, 0)
LOGVARIABLE(OgreEntityLifetime, 0)
LOGVARIABLE(AdornVB, 0)
LOGVARIABLE(SSAO, 0)
LOGVARIABLE(PushPixels, 0)
LOGVARIABLE(RenderStatsOnLogs, 2)
LOGVARIABLE(VisualEngineInit, 0)
LOGVARIABLE(PartInstanceLifetime, 0)
LOGVARIABLE(JointInstanceLifetime, 0)
LOGVARIABLE(JointLifetime, 0)
LOGVARIABLE(RenderBreakdown, 2)
LOGVARIABLE(RenderBreakdownDetails, 2)
namespace FLog {
	// GLOBAL: PLAYER 0x00d30ee9
	// GLOBAL: STUDIO 0x00ec17d5
	Channel DataModelJobs = 2;
	int DataModelJobsIniter = RegisterLogGroup("DataModelJobs", &DataModelJobs, NULL, FASTVARTYPE_STATIC);
}
LOGVARIABLE(FullRenderObjects, 0)
LOGVARIABLE(RbxMegaClustersUpdate, 2)
LOGVARIABLE(RbxMegaClusterInit, 2)
LOGVARIABLE(GfxClusters, 2)
LOGVARIABLE(GfxClustersFull, 0)
LOGVARIABLE(MegaClusters, 1)
LOGVARIABLE(MegaClusterInit, 1)
LOGVARIABLE(MegaClusterDirty, 0)
LOGVARIABLE(MegaClusterDecodeStream, 0)
LOGVARIABLE(MegaClusterNetwork, 2)
LOGVARIABLE(MegaClusterNetworkInit, 1)
LOGVARIABLE(DisableInvalidateOnUnbind, 0)
FASTFLAGVARIABLE(SettingsHackProtectionEnabled, true)
FASTFLAGVARIABLE(UseNewEquippedSignal, true)
FASTFLAGVARIABLE(QtHardwareMouse, true)
FASTFLAGVARIABLE(LockedPartBlocksMouse, true)
FASTFLAGVARIABLE(NewStudioEditCamera, true)
FASTFLAGVARIABLE(CheckNetworkSecurityKey, true)
FASTFLAGVARIABLE(CheckNetworkProtocolVersion, true)
#ifdef OGRE_TARGET_STUDIO
FASTFLAGVARIABLE(VoxelGridInsideMegaCluster, false)
#endif
FASTFLAGVARIABLE(DebugHumanoidRendering, false)
DYNAMIC_FASTFLAGVARIABLE(DebugDisableTimeoutDisconnect, false)
FASTFLAGVARIABLE(EnableOgreFileListFromStaticArray, true)
FASTFLAGVARIABLE(DisableMFCChangeHistoryForTesting, false)
namespace FFlag {
	// GLOBAL: PLAYER 0x00de3f5f
	// GLOBAL: STUDIO 0x00f84e38
	bool DebugLocalRccServerConnection = false;
	int DebugLocalRccServerConnectionIniter = FLog::RegisterFlag("DebugLocalRccServerConnection", &DebugLocalRccServerConnection, NULL, FASTVARTYPE_STATIC);
}
FASTFLAGVARIABLE(RenderNoDMLock, false)
FASTFLAGVARIABLE(NewRaknetTimestamp, false)
FASTFLAGVARIABLE(InGamePurchases, false)
FASTFLAGVARIABLE(EThrottleBumpUp, true)
FASTFLAGVARIABLE(SkipBroadPhaseWhenThrottling, true)
FASTFLAGVARIABLE(BlockBlockNarrowPhaseRefactor, true)
FASTFLAGVARIABLE(FreeFallOptimization, true)
FASTFLAGVARIABLE(ImpulseSolverForContact, true)
FASTFLAGVARIABLE(PolyPolyFaceFacePairUsesAlternativeFace, true)
FASTFLAGVARIABLE(ClampEdgeEdgeConnectorPointsToEdges, true)
FASTFLAGVARIABLE(ReduceToleranceToEdgeEdgeParallelism, true)
FASTFLAGVARIABLE(FixNoPhysicsGlitchWithGyro, true)
FASTFLAGVARIABLE(FixFirstPersonToolLag, true)
FASTFLAGVARIABLE(FixUphillClimb, false)
FASTFLAGVARIABLE(UseAveragedFloorHeight, false)
FASTFLAGVARIABLE(ReduceThumbnailerRenderCalls, true)
FASTFLAGVARIABLE(ExcludeContactWithInteriorTerrainMinusYFace, true)
FASTFLAGVARIABLE(ClampControllerVelocityMag, true)
FASTFLAGVARIABLE(SymmetricContact, true)
FASTFLAGVARIABLE(DeferredContacts, false)
FASTFLAGVARIABLE(AutoJumpForTouchDevices, false)
FASTFLAGVARIABLE(UseStrongerBalancer, true)
FASTFLAGVARIABLE(DoNotPassSunkEventsToPlayerMouse, true)
FASTFLAGVARIABLE(NoRunSteepSlope, false)
FASTFLAGVARIABLE(FixDownhillFreefall, true)
DYNAMIC_FASTFLAGVARIABLE(UseSpatialHashUnorderedPool, true)
FASTFLAGVARIABLE(TurnOffUnthrottledLogs, true)
FASTFLAGVARIABLE(SegregatedLuaEnvironments, false)
FASTFLAGVARIABLE(LuaProfilerHooks, false)
FASTFLAGVARIABLE(NativeChatRendering, false)
FASTFLAGVARIABLE(NativeSafeChatRendering, true)
FASTFLAGVARIABLE(LocalTextFiltering, true)
LOGVARIABLE(CrispFiltering, 0)
namespace FFlag {
	// GLOBAL: PLAYER 0x00d30f10
	// GLOBAL: STUDIO 0x00ec17fc
	bool CrispFilteringEnabled = true;
	int CrispFilteringEnabledIniter = FLog::RegisterFlag("CrispFilteringEnabled", &CrispFilteringEnabled, NULL, FASTVARTYPE_STATIC);
}
FASTFLAGVARIABLE(UpdateTargetPointBeforeMouseDown, true)
namespace FFlag {
	// GLOBAL: PLAYER 0x00de3f6c
	// GLOBAL: STUDIO 0x00f84e45
	bool ImmediateCrashUploadEnabled = false;
	int ImmediateCrashUploadEnabledIniter = FLog::RegisterFlag("ImmediateCrashUploadEnabled", &ImmediateCrashUploadEnabled, NULL, FASTVARTYPE_STATIC);
}
namespace FFlag {
	// GLOBAL: PLAYER 0x00de3f6d
	// GLOBAL: STUDIO 0x00f84e46
	bool ImmediateHangUploadEnabled = false;
	int ImmediateHangUploadEnabledIniter = FLog::RegisterFlag("ImmediateHangUploadEnabled", &ImmediateHangUploadEnabled, NULL, FASTVARTYPE_STATIC);
}
FASTFLAGVARIABLE(FRMUsePerformanceLockstepTable, false)
FASTFLAGVARIABLE(FRMDisableSSAO, false)
FASTFLAGVARIABLE(ServerScriptProtection, false)
FASTFLAGVARIABLE(BasicNetworkFiltering, true)
FASTFLAGVARIABLE(BasicNetworkCharacterFiltering, false)
FASTFLAGVARIABLE(DebugRenderForcePlayMode, true)
FASTFLAGVARIABLE(OnScreenProfiler, false)
FASTFLAGVARIABLE(LockedCameraFocusCallbackDisabled, true)
FASTFLAGVARIABLE(UseNewCameraZoomPath, true)
FASTFLAGVARIABLE(UseNewCameraOcclusionZoom, true)
FASTFLAGVARIABLE(ScaleExplosionLifetime, false)
namespace FLog {
	// GLOBAL: PLAYER 0x00d30f17
	// GLOBAL: STUDIO 0x00ec1803
	Channel CloseDataModel = 1;
	int CloseDataModelIniter = RegisterLogGroup("CloseDataModel", &CloseDataModel, NULL, FASTVARTYPE_STATIC);
}
LOGVARIABLE(TouchedSignal, 0)
LOGVARIABLE(TextureContentProvider, 0)
namespace FLog {
	// GLOBAL: PLAYER 0x00de3f76
	// GLOBAL: STUDIO 0x00f84e4f
	Channel LegacyLock = 0;
	int LegacyLockIniter = RegisterLogGroup("LegacyLock", &LegacyLock, NULL, FASTVARTYPE_STATIC);
}
FASTFLAGVARIABLE(ValidateAssetUrlEnabled, true)
LOGVARIABLE(MouseCommand, 0)
namespace FLog {
	// GLOBAL: PLAYER 0x00d30f1a
	// GLOBAL: STUDIO 0x00ec1806
	Channel CoreScripts = 1;
	int CoreScriptsIniter = RegisterLogGroup("CoreScripts", &CoreScripts, NULL, FASTVARTYPE_STATIC);
}
LOGVARIABLE(UseLuaMemoryPool, 0)
LOGVARIABLE(LuaMemoryPool, 0)
LOGVARIABLE(Player, 1)
LOGVARIABLE(ReplicationDataLifetime, 0)
LOGVARIABLE(NetworkInstances, 0)
LOGVARIABLE(MaxNetworkReadTimeInCS, 0)
FASTFLAGVARIABLE(ProcessAllPacketsPerStep, false)
#ifdef OGRE_TARGET_STUDIO
FASTFLAGVARIABLE(CharAnimationStats, false)
#endif
namespace DFFlag {
	// GLOBAL: PLAYER 0x00de3f88
	// GLOBAL: STUDIO 0x00f84e62
	bool UseClusterCache = false;
	int UseClusterCacheIniter = FLog::RegisterFlag("UseClusterCache", &UseClusterCache, NULL, FASTVARTYPE_DYNAMIC);
}
DYNAMIC_FASTFLAGVARIABLE(UseJoinDataItem, false)
DYNAMIC_LOGVARIABLE(MaxJoinDataSizeKB, 100)
FASTFLAGVARIABLE(ModelCloneFix, false)
DYNAMIC_FASTFLAGVARIABLE(LogNetworkErrorToDB, true)
LOGVARIABLE(US14116, 0)
LOGVARIABLE(MachineIdUploader, 1)
FASTFLAGVARIABLE(ActOnUS15526, false)
LOGVARIABLE(RakNetDisconnect, 0)
LOGVARIABLE(Http, 0)
LOGVARIABLE(Legacy, 0)
LOGVARIABLE(ScriptPrint, 3)
LOGVARIABLE(ClientSettings, 1)
// GLOBAL: PLAYER 0x00de3f92
LOGVARIABLE(PlayerShutdownLuaTimeoutSeconds, 0)

// The settings' page of these: fast variables by name, the log and its dump (STUDIO 0x00770290..0x00772100)
namespace RBX {
extern const char* const sFastLogSettings;
const char* const sFastLogSettings = "FastLogSettings";
}

namespace FLog {

class FastLogSettingsItem : public RBX::GlobalAdvancedSettingsItem<FastLogSettingsItem, RBX::sFastLogSettings>
{
public:
	// FUNCTION: STUDIO 0x00771f90
	FastLogSettingsItem()
	{
		setName("FastLogSettings");
	}

	// STUB: STUDIO 0x00770290
	void setVariable(std::string group, std::string channel)
	{
		FLog::SetValue(group, channel);
	}

	// FUNCTION: STUDIO 0x00770300
	void print(std::string message)
	{
		FASTLOGS(FLog::ScriptPrint, "%s", message);
	}

	// FUNCTION: STUDIO 0x00770360
	void dumpLogs(std::string filename)
	{
		FLog::WriteFastLogDump(filename.c_str(), 2000);
	}
};

static RBX::Reflection::BoundFuncDesc<FastLogSettingsItem, void(std::string, std::string)> func_SetVariable(&FastLogSettingsItem::setVariable, "SetVariable", "group", "channel", std::string("ext"), RBX::Security::RobloxScript);
static RBX::Reflection::BoundFuncDesc<FastLogSettingsItem, void(std::string)> func_Print(&FastLogSettingsItem::print, "Print", "message", RBX::Security::LocalUser);
static RBX::Reflection::BoundFuncDesc<FastLogSettingsItem, void(std::string)> func_DumpLogs(&FastLogSettingsItem::dumpLogs, "DumpLogs", "filename", RBX::Security::LocalUser);

} // namespace FLog

namespace RBX {
RBX_REGISTER_CLASS(FLog::FastLogSettingsItem);

GlobalAdvancedSettings::Item& FastLogSettingsInstance()
{
	return FLog::FastLogSettingsItem::singleton();
}
}
