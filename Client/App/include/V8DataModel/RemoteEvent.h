/* V8DataModel/RemoteEvent.h -- October 2013 STUB (minimal shell).
   Evidence: FactoryProduct<RemoteEvent, Instance> 0x7443A8;
     sRemoteEvent = "RemoteEvent".
   TODO: full decompile.
   Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8datamodel/RemoteEvent.h */

#pragma once

#include "V8Tree/Instance.h"
#include "reflection/Type.h"

namespace RBX {

	extern const char* const sRemoteEvent;

	class RemoteEvent
		: public DescribedCreatable<RemoteEvent, Instance, sRemoteEvent>
	{
	public:
		RemoteEvent();
	private:
		char unk_60[0x38];	// 2013 size 0x98 (create<RemoteEvent>, PLAYER 0x7829c0, STUDIO 0x72ef70); fields not decompiled

	public:
		void fireServer(boost::shared_ptr<const RBX::Reflection::Tuple> arg1);
		void fireClient(boost::shared_ptr<RBX::Instance> arg1, boost::shared_ptr<const RBX::Reflection::Tuple> arg2);
		void fireAllClients(boost::shared_ptr<const RBX::Reflection::Tuple> arg1);
	};

} // namespace RBX
