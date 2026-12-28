/* V8DataModel/TestService.h -- October 2013 STUB (minimal, unblocks DataModel).
   Evidence: referenced from DataModel::clearContents 0x2CF1D0 / doCloseDataModel
     0x2D3952 (clearContents 0x2CF1D0 references it.); "TestService" string check TODO per service.
   Functionality + Service base carried from March 2016 conventions.
   TODO: full decompile.
   Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8datamodel/TestService.h */

#pragma once

#include "V8Tree/Instance.h"
#include "V8Tree/Service.h"
#include "reflection/Type.h"

namespace RBX {

	extern const char* const sTestService;

	class TestService
		: public DescribedCreatable<TestService, Instance, sTestService>
		, public Service
	{
	public:
		TestService();
		~TestService();
	public:
		// Named from the reflection descriptors that bind them (offsets from the 2013 getters).
		char unk_64[0x30];
		int testCount;	// +0x94
		int warnCount;	// +0x98
		int errorCount;	// +0x9c
		char unk_a0[0xc];
		bool autoRuns;	// +0xac
		char unk_ad[0x3];
		std::string description;	// +0xb0
		char unk_cc[0x4];
		double timeout;	// +0xd0
		bool isPhysicsThrottled;	// +0xd8
		bool allowSleep;	// +0xd9
		bool is30FpsThrottleEnabled;	// +0xda
		char unk_db[0x1];
		int numberOfPlayers;	// +0xdc
		char unk_e0[0xc8];
		rbx::remote_signal<void (std::string, boost::shared_ptr<RBX::Instance>, int)> serverCollectResultSignal;	// +0x1a8
		char unk_1b0[0x10];

	public:
		void run(boost::function<void()> resumeFunction, boost::function<void(std::string)> errorFunction);
		void message(std::string arg1, boost::shared_ptr<RBX::Instance> arg2, int arg3);
		void checkpoint(std::string arg1, boost::shared_ptr<RBX::Instance> arg2, int arg3);
		void warn(bool arg1, std::string arg2, boost::shared_ptr<RBX::Instance> arg3, int arg4);
		void check(bool arg1, std::string arg2, boost::shared_ptr<RBX::Instance> arg3, int arg4);
		void require2(bool arg1, std::string arg2, boost::shared_ptr<RBX::Instance> arg3, int arg4);
		void error(std::string arg1, boost::shared_ptr<RBX::Instance> arg2, int arg3);
		void fail(std::string arg1, boost::shared_ptr<RBX::Instance> arg2, int arg3);
		void done();
		boost::shared_ptr<std::vector<RBX::Reflection::Variant> const> getCommandNames();
		void doCommand(std::string arg1);
		bool isCommandEnabled(std::string arg1);
		bool isCommandChecked(std::string arg1);
	public:
		Verb* getVerb(std::string name);
		void output(MessageType type, shared_ptr<Instance> source, int line, const std::string& message);
	};

} // namespace RBX
