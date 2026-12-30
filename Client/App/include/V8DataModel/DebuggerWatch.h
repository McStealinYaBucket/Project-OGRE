/* V8DataModel/DebuggerWatch.h -- October 2013 STUB (minimal shell).
   Evidence: SIMPLIFIED FactoryProduct<Scripting::DebuggerWatch, Instance> 0x19B438 (Creator 0x19B708; flattened from Scripting ns);
     sDebuggerWatch = "DebuggerWatch".
   TODO: full decompile.
   Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8datamodel/DebuggerWatch.h */

#pragma once

#include "V8Tree/Instance.h"

namespace RBX { namespace Scripting {

	extern const char* const sDebuggerWatch;

	class DebuggerWatch
		: public DescribedCreatable<DebuggerWatch, Instance, sDebuggerWatch, Reflection::ClassDescriptor::PERSISTENT, (Security::Permissions)2>
	{
	public:
		DebuggerWatch() {}

		std::string expression;	// 0x60
	public:
		void checkExpressionSyntax();
	public:
		void verifyAddChild(const Instance* newChild) const;
		void verifySetParent(const Instance* newParent) const;
		bool askForbidChild(const Instance* instance) const;
	};

}} // namespace RBX::Scripting
