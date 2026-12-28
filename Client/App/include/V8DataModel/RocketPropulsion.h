/* V8DataModel/RocketPropulsion.h -- October 2013 STUB (minimal shell).
   Evidence: FactoryProduct<Rocket, BodyMover> 0x3DBDF8 (Creator 0x3DD6FA; setTarget/fire/abort semantics); sRocket="RocketPropulsion";
     sRocket = "RocketPropulsion".
   TODO: full decompile.
   Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8datamodel/RocketPropulsion.h */

#pragma once

#include "V8DataModel/BodyMover.h"
#include "V8DataModel/PartInstance.h"

namespace RBX {

	extern const char* const sRocket;

	class Rocket
		: public DescribedCreatable<Rocket, BodyMover, sRocket>
	{
	public:
		Rocket() {}

	public:
		RBX::PartInstance* getTargetDangerous() const;
		void setTarget(RBX::PartInstance* value);
		void fire();
		void fire_2013();
		void abort();
	};

} // namespace RBX
