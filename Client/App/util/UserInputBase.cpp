/* App/util/UserInputBase.cpp -- October 2013 (2013 __FILE__: Client\App\Util\UserInputBase.cpp).
   The code runs PLAYER 0x0072aaf0..0x0072aff2 (STUDIO 0x0082a3e0..). renderGameCursor and
   getGameCursor need Adorn's texture interface (Rendering) and are STUB bodies for now. */

#include "stdafx.h"

#include "Util/UserInputBase.h"
#include "Util/NavKeys.h"
#include "decomp.h"

namespace RBX {

	// STUB: PLAYER 0x0072aaf0
	// STUB: STUDIO 0x0082a3e0
	void UserInputBase::renderGameCursor(Adorn* adorn)
	{
		STUB(0x0072aaf0);
	}

	// Asserts fallbackCursor at line 52 after loading Textures/ArrowCursor.png.
	// STUB: PLAYER 0x0072ad90
	// STUB: STUDIO 0x0082a680
	TextureProxyBaseRef UserInputBase::getGameCursor(Adorn* adorn)
	{
		STUB(0x0072ad90);
		return currentCursor;
	}

	// FUNCTION: PLAYER 0x0072af30
	// FUNCTION: STUDIO 0x0082a820
	bool UserInputBase::setCursorId(Adorn* adorn, const TextureId& id)
	{
		if (currentCursorId != id)
		{
			currentCursorId = id;
			currentCursor.reset();
			cursorIdChangedSignal();
			return true;
		}
		return false;
	}

	// STUB: STUDIO 0x0082a2c0
	void UserInputBase::getNavKeys(NavKeys& navKeys, bool shouldSuppressNavKeys) const
	{
		if (shouldSuppressNavKeys)
			return;

		navKeys.forward_arrow = keyDown(SDLK_UP);
		navKeys.backward_arrow = keyDown(SDLK_DOWN);
		navKeys.left_arrow = keyDown(SDLK_LEFT);
		navKeys.right_arrow = keyDown(SDLK_RIGHT);
		navKeys.strafe_right_e = keyDown(SDLK_e);
		navKeys.strafe_left_q = keyDown(SDLK_q);
		navKeys.forward_asdw = keyDown(SDLK_w);
		navKeys.backward_asdw = keyDown(SDLK_s);
		navKeys.left_asdw = keyDown(SDLK_a);
		navKeys.right_asdw = keyDown(SDLK_d);
		navKeys.space = keyDown(SDLK_SPACE);
		navKeys.backspace = keyDown(SDLK_BACKSPACE);
		navKeys.shift = keyDown(SDLK_LSHIFT) || keyDown(SDLK_RSHIFT);
	}

	// FUNCTION: PLAYER 0x0072af80
	// FUNCTION: STUDIO 0x0082a870
	UserInputBase::UserInputBase()
	{
	}

} // namespace RBX

DECOMP_SIZE_ASSERT(RBX::UserInputBase, 0x38);
