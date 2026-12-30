/* V8DataModel/DebuggerBreakpoint.h -- October 2013 STUB (minimal shell).
   Evidence: SIMPLIFIED FactoryProduct<Scripting::DebuggerBreakpoint, Instance> 0x3661EE (Creator 0x72E806; flattened from Scripting ns);
     sDebuggerBreakpoint = "DebuggerBreakpoint".
   TODO: full decompile.
   Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8datamodel/DebuggerBreakpoint.h */

#pragma once

#include "V8Tree/Instance.h"

namespace RBX { namespace Scripting {

	extern const char* const sDebuggerBreakpoint;

	class DebuggerBreakpoint
		: public DescribedCreatable<DebuggerBreakpoint, Instance, sDebuggerBreakpoint, Reflection::ClassDescriptor::PERSISTENT_HIDDEN, (Security::Permissions)2>
	{
	public:
		DebuggerBreakpoint() : isEnabled(true), line(0) {}
		DebuggerBreakpoint(int line);

		bool isEnabled;			// 0x60
	private:
		int line;				// 0x64
	public:
		std::string condition;	// 0x68
		int getLine() const;
	public:
		void verifyAddChild(const Instance* newChild) const;
		void verifySetParent(const Instance* newParent) const;
	};

}} // namespace RBX::Scripting
