/* V8DataModel/ScriptDebugger.h -- October 2013 STUB (minimal shell).
   Evidence: SIMPLIFIED FactoryProduct<Scripting::ScriptDebugger, Instance> 0x178F80 (flattened from Scripting ns);
     sScriptDebugger = "ScriptDebugger".
   TODO: full decompile.
   Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8datamodel/ScriptDebugger.h */

#pragma once

#include "V8Tree/Instance.h"
#include "V8DataModel/Script.h"
#include "reflection/Type.h"

namespace RBX { namespace Scripting {

	extern const char* const sScriptDebugger;

	class ScriptDebugger
		: public DescribedCreatable<ScriptDebugger, Instance, sScriptDebugger>
	{
	public:
		ScriptDebugger() {}

	public:
		boost::shared_ptr<RBX::Instance> setBreakpoint(int arg1);
		boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const> getBreakpoints();
		boost::shared_ptr<RBX::Instance> addWatch(std::string arg1);
		boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const> getWatches();
		RBX::Reflection::Variant getWatchValue(boost::shared_ptr<RBX::Instance> arg1);
		void resume();
		void stepOver();
		void stepIn();
		void stepOut();
		boost::shared_ptr<std::vector<RBX::Reflection::Variant> const> getStack();
		void setLocal(std::string arg1, RBX::Reflection::Variant arg2, int arg3);
		void setUpvalue(std::string arg1, RBX::Reflection::Variant arg2, int arg3);
		void setGlobal(std::string arg1, RBX::Reflection::Variant arg2);
		RBX::Script* getScript() const;
		std::string getScriptPath() const;
		void setScriptPath(std::string value);
		bool getIsDebugging() const;
		bool getIsPaused() const;
		int getCurrentLine() const;
	};

}} // namespace RBX::Scripting
