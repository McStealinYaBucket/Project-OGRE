/* V8DataModel/SkateboardPlatform.h -- October 2013 STUB (minimal shell).
   Evidence: SIMPLIFIED (true FactoryProduct<SkateboardPlatform, PlatformImpl<BasicPartInstance>>); PlatformImpl TODO;
     sSkateboardPlatform = "SkateboardPlatform".
   TODO: full decompile.
   Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8datamodel/SkateboardPlatform.h */

#pragma once

#include "V8DataModel/BasicPartInstance.h"
#include "V8DataModel/Humanoid.h"
#include "V8DataModel/SkateboardController.h"

namespace RBX {

	extern const char* const sSkateboardPlatform;

	class SkateboardPlatform
		: public DescribedCreatable<SkateboardPlatform, BasicPartInstance, sSkateboardPlatform>
	{
	public:
		enum MoveState
		{
			STOPPED = 0,
			COASTING = 1,
			PUSHING = 2,
			STOPPING = 3,
			AIR_FREE = 4,
		};

		SkateboardPlatform() {}

	public:
		int getThrottle() const;
		void setThrottle(int value);
		int getSteer() const;
		void setSteer(int value);
		bool getStickyWheels() const;
		void setStickyWheels(bool value);
		RBX::SkateboardPlatform::MoveState getMoveState() const;
		void setMoveState(RBX::SkateboardPlatform::MoveState value);
		RBX::SkateboardController* getController() const;
		RBX::Humanoid* getControllingHumanoid() const;
		void applySpecificImpulse(G3D::Vector3 arg1);
	};

} // namespace RBX
