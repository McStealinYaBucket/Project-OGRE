/* V8DataModel/DebuggerManager.h -- October 2013 STUB (minimal shell).
   Evidence: SIMPLIFIED NonFactoryProduct<Scripting::DebuggerManager, Instance> 0x732FAC (flattened from Scripting ns);
     sDebuggerManager = "DebuggerManager".
   TODO: full decompile.
   Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8datamodel/DebuggerManager.h */

#pragma once

#include "V8Tree/Instance.h"

namespace RBX { namespace Scripting {

	extern const char* const sDebuggerManager;

	class DebuggerManager
		: public DescribedNonCreatable<DebuggerManager, Instance, sDebuggerManager, Reflection::ClassDescriptor::INTERNAL_LOCAL, (Security::Permissions)2>
	{
	public:
		DebuggerManager() : debuggingEnabled(false) {}
		static boost::shared_ptr<DebuggerManager> singleton();

	public:
		boost::shared_ptr<RBX::Instance> addDebugger_Reflection(boost::shared_ptr<RBX::Instance> arg1);
		void enableDebugging();
		bool getEnabled() const;
		boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const> getDebuggers_Reflection();
	public:
		void verifyAddChild(const Instance* newChild) const;
	private:
		bool debuggingEnabled;	// 0x60
	};

}} // namespace RBX::Scripting
