/* V8DataModel/DebugSettings.h -- October 2013 STUB (minimal shell).
   Evidence: SIMPLIFIED FactoryProduct<DebugSettings, GlobalAdvancedSettings::Item> 0x31F5EC (Item 0x2E5DB8, Creator 0x2FBED0; Item template TODO);
     sDebugSettings = "DebugSettings".
   TODO: full decompile.
   Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8datamodel/DebugSettings.h */

#pragma once

#include "V8DataModel/GlobalAdvancedSettings.h"
#include "Util/Limits.h"
#include "reflection/Type.h"
#include "rbx/rbxtime.h"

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
			return robloxVersion;
		}

	public:
		std::string getRobloxProductName() const;
		float getVertexShaderModel() const;
		float getPixelShaderModel() const;
		int getVideoMemory() const;
		int getCpuSpeed() const;
		int getCpuCount() const;
		int getOsPlatformId() const;
		std::string getOsPlatform() const;
		std::string getOsVer() const;
		bool getOsIs64Bit() const;
		std::string getSystemProductName() const;
		std::string getGfxCard() const;
		std::string getCPU() const;
		std::string getSIMD() const;
		int getRAM() const;
		int getTotalPhysicalMemory() const;
		std::string getResolution() const;
		int getNameDatabaseSize() const;
		int getNameDatabaseBytes() const;
		int getAvailablePhysicalMemory() const;
		double getElapsedTime() const;
		double getProcessCores() const;
		int getTotalProcessorTime() const;
		int getProcessorTime() const;
		int getPrivateBytes() const;
		int getPrivateWorkingSetBytes() const;
		int getVirtualBytes() const;
		int getPageFileBytes() const;
		int getPageFaultsPerSecond() const;
		int getInstanceCount() const;
		int getPlayerCount() const;
		int getDataModel() const;
		int getJobCount() const;
		int getCdnSuccessCount() const;
		int getCdnFailureCount() const;
		int getAltCdnSuccessCount() const;
		int getAltCdnFailureCount() const;
		int getBlockMeshSize() const;
		double getLastCdnFailureTimeSpan() const;
		int getRobloxSuccessCount() const;
		int getRobloxFailureCount() const;
		double getRobloxRespoceTime() const;
		double getCdnResponceTime() const;
		boost::shared_ptr<const RBX::Reflection::Tuple> resetCdnFailureCounts();
		RBX::DebugSettings::ErrorReporting getErrorReporting() const;
		void setErrorReporting(RBX::DebugSettings::ErrorReporting value);
		void legacyScriptMode();
		void setBlockingRemove(bool arg1);
		bool getIsProfilingEnabled() const;
		void setIsProfilingEnabled(bool value);
		double getProfilingWindow() const;
		void setProfilingWindow(double value);
		RBX::Time::SampleMethod getTickCountPreciseOverride() const;
		void setTickCountPreciseOverride(RBX::Time::SampleMethod value);
		int getLuaRamLimit() const;
		void setLuaRamLimit(int value);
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

// SYNTHETIC: PLAYER 0x0065fac0
// SYNTHETIC: STUDIO 0x00778a40
// ??_E?$GlobalAdvancedSettingsItem@VDebugSettings@RBX@@$E?sDebugSettings@2@3QBDB@RBX@@OBM@AEPAXI@Z
// clang-format on
