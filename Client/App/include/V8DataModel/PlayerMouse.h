/* PlayerMouse.h -- October 2013 STUB. Bases, class name and functionality are from the 2013 RTTI and class
   registration (STUDIO); the behaviour is not decompiled. */

#pragma once

#include "V8DataModel/Mouse.h"

namespace RBX {

	extern const char* const sPlayerMouse;

	class PlayerMouse
		: public DescribedNonCreatable<PlayerMouse, Mouse, sPlayerMouse>
	{
	public:
		PlayerMouse();
	};

} // namespace RBX
