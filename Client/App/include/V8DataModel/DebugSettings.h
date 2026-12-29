/* V8DataModel/DebugSettings.h -- October 2013 STUB (minimal shell).
   Evidence: SIMPLIFIED FactoryProduct<DebugSettings, GlobalAdvancedSettings::Item> 0x31F5EC (Item 0x2E5DB8, Creator 0x2FBED0; Item template TODO);
     sDebugSettings = "DebugSettings".
   TODO: full decompile.
   Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8datamodel/DebugSettings.h */

#pragma once
#include "V8Tree/Instance.h"

#include "V8DataModel/GlobalAdvancedSettings.h"
#include "decomp.h"
#include "Util/Limits.h"
#include "reflection/Type.h"
#include "rbx/rbxtime.h"
#include "Util/G3DCore.h"
#include "Util/NormalId.h"

namespace RBX {

	extern const char* const sDebugSettings;

	// 2013 base: GlobalAdvancedSettingsItem<DebugSettings, sDebugSettings> (0x64 bytes; ctor PLAYER
	// 0x0065ebf0). Layout from the 2013 ctor 0x0065fa10; size 0x7c (Creator::create 0x0040d690).
	// SIZE 0x7c
	class DebugSettings
		: public GlobalAdvancedSettingsItem<DebugSettings, sDebugSettings>
	{
	public:
		enum ErrorReporting
		{
			DontReport = 0,
			Prompt = 1,
			Report = 2,
		};

		DebugSettings();

		// 2016 names; View::calcDefaultResolution 0x00467dd0 calls both (DebugSettings.cpp).
		std::string gfxcard() const;	// PLAYER 0x00659170
		int videoMemory() const;		// PLAYER 0x00659910

		// printCallStack reads this byte at +0x64 (ScriptContext 2013); the ctor stores 1.
		// Name from the 2016 "IsScriptStackTracingEnabled" property.
		bool stackTracingEnabled;	// 0x64
		bool getStackTracingEnabled() const { return stackTracingEnabled; }

		float m_unk0x68;			// 0x68  ctor movss 0
		float m_unk0x6c;			// 0x6c  ctor movss 0
		bool m_unk0x70;				// 0x70
		bool m_unk0x71;				// 0x71
		// openFmod reads it (Mac +0x6a; the Mac bytes 0x68..0x6b are these four flags). Name from
		// the settings string "IsFmodProfilingEnabled" (0xB46641).
		bool isFmodProfilingEnabled;	// 0x72
		bool getIsFmodProfilingEnabled() const { return isFmodProfilingEnabled; }
		bool m_unk0x73;				// 0x73
		int m_unk0x74;				// 0x74  ctor stores 2
		bool m_unk0x78;				// 0x78

		// mac: 0x31A710 / 0x31A73A: instance-count limiter setters.
		void setInstanceCountLimit(int n) { RBX::Limits::Counter::countLimit = n; }
		int getInstanceCountLimit() const { return RBX::Limits::Counter::countLimit; }
		void setEnforceInstanceCountLimit(bool b) { RBX::Limits::Counter::globallyEnforcedLimit = b; }
		bool getEnforceInstanceCountLimit() const { return RBX::Limits::Counter::globallyEnforcedLimit; }
		// (Spacing: getRobloxVersion's assert sits on 2013 line 85.)













		// Pushed by ScriptContext::version (0x18E942, section 249).
		// 2016-carry ("?" default); the RobloxVersion property queues
		static std::string robloxVersion;
		// FUNCTION: PLAYER 0x00658b40
		// FUNCTION: STUDIO 0x007735a0
		std::string getRobloxVersion() const
		{
			RBXASSERT(!robloxVersion.empty());
			return robloxVersion; } static std::string robloxProductName; std::string getRobloxProductName() const { RBXASSERT(!robloxProductName.empty()); return robloxProductName;
		}

	public:
		float getVertexShaderModel() const;
		float getPixelShaderModel() const;
		int getVideoMemory() const;
		int cpuSpeed() const;
		int cpuCount() const;
		int osPlatformId() const;
		std::string osPlatform() const;
		std::string osVer() const;
		bool osIs64Bit() const;
		std::string systemProductName() const;
		std::string getGfxCard() const;
		std::string cpu() const;
		std::string simd() const;
		int totalPhysicalMemory() const;
		int getTotalPhysicalMemory() const;
		std::string resolution() const;
		int nameDatabaseSize() const;
		int nameDatabaseBytes() const;
		int availablePhysicalMemory() const;
		double getElapsedTime() const;
		double processCores() const;
		int totalProcessorTime() const;
		int processorTime() const;
		int privateBytes() const;
		int privateWorkingSetBytes() const;
		int GetVirtualBytes() const;
		int GetPageFileBytes() const;
		int GetPageFaultsPerSecond() const;
		int instanceCount() const;
		int getPlayerCount() const;
		int getDataModelCount() const;
		int jobCount() const;
		int getCdnSuccessCount() const;
		int getCdnFailureCount() const;
		int getAlternateCdnSuccessCount() const;
		int getAlternateCdnFailureCount() const;
		int getBlockMeshMapCount() const;
		double getLastCdnFailureTimeSpan() const;
		int getRobloxSuccessCount() const;
		int getRobloxFalureCount() const;
		double getRobloxResponce() const;
		double getCdnRespoce() const;
		boost::shared_ptr<const RBX::Reflection::Tuple> resetCdnFailureCounts();
		RBX::DebugSettings::ErrorReporting getErrorReporting() const;
		void setErrorReporting(RBX::DebugSettings::ErrorReporting value);
		void noOpt();
		void setBlockingRemove(bool arg1);
		bool getIsProfilingEnabled() const;
		void setIsProfilingEnabled(bool value);
		double getProfilingWindow() const;
		void setProfilingWindow(double value);
		RBX::Time::SampleMethod getTickCountPreciseOverride() const;
		void setTickCountPreciseOverride(RBX::Time::SampleMethod value);
		int getLuaRamLimit() const;
		void setLuaRamLimit(int value);
	public:	// --- 2016 members 2013 code calls (wave 25; no data, no new virtual slots) ---
		bool getReportExtendedMachineConfiguration() const {
	STUB(0x7d000002);
	return bool();
}
		void setVertexShaderModel(float);
		void setPixelShaderModel(float);
		std::string deviceName() const;
	// --- end of 2016 members ---
	};

} // namespace RBX

// The FactoryProduct base's out-of-line members; their names spell the 2013 base
// GlobalAdvancedSettings::Item (RTTI), so they pair through these markers.
// clang-format off
// TEMPLATE: PLAYER 0x004091b0
// TEMPLATE: STUDIO 0x00421060
// ?getClassName@Creator@?$FactoryProduct@VDebugSettings@RBX@@VItem@GlobalAdvancedSettings@2@$E?sDebugSettings@2@3QBDBVInstance@2@@RBX@@QBEABVName@3@XZ

// TEMPLATE: PLAYER 0x0065a010
// TEMPLATE: STUDIO 0x007749a0
// ?static_getCreator@?$FactoryProduct@VDebugSettings@RBX@@VItem@GlobalAdvancedSettings@2@$E?sDebugSettings@2@3QBDBVInstance@2@@RBX@@KAABVCreator@12@XZ

// TEMPLATE: PLAYER 0x0065a840
// TEMPLATE: STUDIO 0x00775190
// ?getClassName@?$FactoryProduct@VDebugSettings@RBX@@VItem@GlobalAdvancedSettings@2@$E?sDebugSettings@2@3QBDBVInstance@2@@RBX@@UBEABVName@2@XZ

// TEMPLATE: PLAYER 0x005abcb0
// TEMPLATE: STUDIO 0x0060a7c0
// ?getRobloxProductName@DebugSettings@RBX@@QBE?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ

// SYNTHETIC: PLAYER 0x0065fac0
// SYNTHETIC: STUDIO 0x00778a40
// ??_E?$GlobalAdvancedSettingsItem@VDebugSettings@RBX@@$E?sDebugSettings@2@3QBDB@RBX@@OBM@AEPAXI@Z
// clang-format on
