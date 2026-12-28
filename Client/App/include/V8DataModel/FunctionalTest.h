/* V8DataModel/FunctionalTest.h -- October 2013 STUB (minimal shell).
   Evidence: FactoryProduct<FunctionalTest, Instance> 0x369D52 (Result enum TODO);
     sFunctionalTest = "FunctionalTest".
   TODO: full decompile.
   Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8datamodel/FunctionalTest.h */

#pragma once

#include "V8Tree/Instance.h"

namespace RBX {

	extern const char* const sFunctionalTest;

	class FunctionalTest
		: public DescribedCreatable<FunctionalTest, Instance, sFunctionalTest>
	{
	public:
		FunctionalTest();
		~FunctionalTest();
	public:
		// Named from the reflection descriptors that bind them (offsets from the 2013 getters).
		char unk_60[0x8];
		bool hasMigratedSettingsToTestService;	// +0x68
		char unk_69[0x3];
		std::string description;	// +0x6c
		double timeout;	// +0x88
		bool isPhysicsThrottled;	// +0x90
		bool allowSleep;	// +0x91
		bool is30FpsThrottleEnabled;	// +0x92
		char unk_93[0x5];

	public:
		void warn(std::string arg1);
		void pass(std::string arg1);
		void error(std::string arg1);
		void passed(std::string arg1);
		void failed(std::string arg1);
	};

} // namespace RBX
