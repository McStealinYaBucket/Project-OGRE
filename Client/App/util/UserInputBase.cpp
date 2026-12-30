/* App/util/UserInputBase.cpp -- October 2013 (2013 __FILE__: Client\App\Util\UserInputBase.cpp).
   The code runs PLAYER 0x0072aaf0..0x0072aff2 (STUDIO 0x0082a3e0..). getGameCursor is
   still a STUB body. */

#include "stdafx.h"

#include "Util/UserInputBase.h"
#include "Util/NavKeys.h"
#include "Gui/Adorn.h"
#include "decomp.h"

namespace RBX {

	/* Adorn slot 0x24: 2013 reads four floats from what Gui/Adorn.h declares as
	   getTextureSize returning a Vector2. Only the slot number matters here. */
	class AdornTextureRect_unk
	{
	public:
		virtual void slot00(); virtual void slot04(); virtual void slot08(); virtual void slot0c();
		virtual void slot10(); virtual void slot14(); virtual void slot18(); virtual void slot1c();
		virtual void slot20();
		virtual G3D::Rect2D getTextureRect(const TextureProxyBaseRef& texture) const = 0;	// 0x24
	};

	// STUB: PLAYER 0x0072aaf0
	// STUB: STUDIO 0x0082a3e0
	void UserInputBase::renderGameCursor(Adorn* adorn)
	{
		TextureProxyBaseRef cursor = getGameCursor(adorn);
		if (cursor)
		{
			G3D::Rect2D size = reinterpret_cast<AdornTextureRect_unk*>(adorn)->getTextureRect(cursor);
			G3D::Rect2D centered = size - size.center();
			G3D::Rect2D rect = centered + getCursorPosition();
			adorn->setTexture(0, cursor);
			adorn->rect2d(rect, G3D::Color4(1.0f, 1.0f, 1.0f, 1.0f));
			adorn->setTexture(0, TextureProxyBaseRef());
		}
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
