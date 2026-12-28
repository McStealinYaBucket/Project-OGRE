/* V8DataModel/RemoteFunction.h -- October 2013 STUB (minimal shell).
   Evidence: FactoryProduct<RemoteFunction, Instance> 0x748C88;
     sRemoteFunction = "RemoteFunction".
   TODO: full decompile.
   Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8datamodel/RemoteFunction.h */

#pragma once

#include "V8Tree/Instance.h"
#include "reflection/Type.h"

namespace RBX {

	extern const char* const sRemoteFunction;

	class RemoteFunction
		: public DescribedCreatable<RemoteFunction, Instance, sRemoteFunction>
	{
	public:
		RemoteFunction();
	public:
		// Named from the reflection descriptors that bind them (offsets from the 2013 getters).
		char unk_60[0x40];
		rbx::remote_signal<void (int, boost::shared_ptr<RBX::Instance>, boost::shared_ptr<const RBX::Reflection::Tuple>)> remoteOnInvokeServerSignal;	// +0xa0
		char unk_a4[0x4];
		rbx::remote_signal<void (int, boost::shared_ptr<const RBX::Reflection::Tuple>)> remoteOnInvokeClientSignal;	// +0xa8
		char unk_ac[0x4];
		rbx::remote_signal<void (int, boost::shared_ptr<const RBX::Reflection::Tuple>)> remoteOnInvokeSuccessSignal;	// +0xb0
		char unk_b4[0x4];
		rbx::remote_signal<void (int, std::string)> remoteOnInvokeErrorSignal;	// +0xb8
		char unk_bc[0x2c];

	public:
		void invokeServer(boost::shared_ptr<const RBX::Reflection::Tuple> arg1, boost::function<void(boost::shared_ptr<const RBX::Reflection::Tuple>)> resumeFunction, boost::function<void(std::string)> errorFunction);
		void invokeClient(boost::shared_ptr<RBX::Instance> arg1, boost::shared_ptr<const RBX::Reflection::Tuple> arg2, boost::function<void(boost::shared_ptr<const RBX::Reflection::Tuple>)> resumeFunction, boost::function<void(std::string)> errorFunction);
	};

} // namespace RBX
