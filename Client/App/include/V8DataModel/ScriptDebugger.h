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
		: public DescribedCreatable<ScriptDebugger, Instance, sScriptDebugger, Reflection::ClassDescriptor::PERSISTENT_HIDDEN, (Security::Permissions)2>
	{
	public:
		ScriptDebugger() {}

	public:
		boost::shared_ptr<RBX::Instance> setBreakpoint_Reflection(int arg1);
		boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const> getBreakpoints_Reflection();
		boost::shared_ptr<RBX::Instance> addWatch_Reflection(std::string arg1);
		boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const> getWatches_Reflection();
		RBX::Reflection::Variant getWatchValue_Reflection(boost::shared_ptr<RBX::Instance> arg1);
		void resume();
		void stepOver();
		void stepInto();
		void stepOut();
		boost::shared_ptr<std::vector<RBX::Reflection::Variant> const> getStack_Reflection();
		void setLocal(std::string arg1, RBX::Reflection::Variant arg2, int arg3);
		void setUpvalue(std::string arg1, RBX::Reflection::Variant arg2, int arg3);
		void setGlobal(std::string arg1, RBX::Reflection::Variant arg2);
		RBX::Script* getScript() const;
		std::string getScriptPath() const;
		void setScriptPath(std::string value);
		bool isDebugging() const;
		bool isPaused() const;
		int getCurrentLine() const;
	public:
		void verifyAddChild(const Instance* newChild) const;
	};

}} // namespace RBX::Scripting
