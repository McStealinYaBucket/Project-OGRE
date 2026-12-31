/* App/gui/GuiDrawImage.cpp -- October 2013 (image-draw member bodies). */

#include "stdafx.h"

#include "Gui/GuiDrawImage.h"
#include "Util/FastFlags.h"

#include <cstring>

FASTFLAG(ImageRectEnabled)

namespace RBX {

	// mac: 0x3A671A (batch338: stores + setImageFromName tail).
	GuiDrawImage::GuiDrawImage(Adorn* adorn, const std::string& name, unsigned int unknown)
		: size(0.0f, 0.0f)
	{
		setImageFromName(adorn, name, unknown);
	}

	// STUB: PLAYER 0x008b6dc0
	// STUB: STUDIO 0x009c8160
	bool GuiDrawImage::setImage(Adorn* adorn, const TextureId& textureId, unsigned int imageState, G3D::Vector2* outSize)
	{
		if (textureId.toString() != currentTexture.toString())
		{
			currentTexture = TextureId();
			// 2013 also connects onUnbindResourceSignalHint here, to a signal at Adorn+0x18; Adorn.h
			// does not declare or construct that signal yet.
			if (textureId.toString() != loadingTexture.toString())
			{
				normal.reset();
				hover.reset();
				down.reset();
				disable.reset();
				selected.reset();
				selectedHover.reset();
				selectedDown.reset();
				size.x = 0.0f;
				size.y = 0.0f;
				loadingTexture = textureId;
			}

			if (textureId.toString().empty())
			{
				currentTexture = textureId;
			}
			else
			{
				bool waiting = false;
				if (!normal)
					normal = adorn->createTextureProxy(textureId, waiting);

				if (textureId.toString().compare(0, 4, "http") != 0 && imageState != 1)
				{
					std::string name = textureId.toString();
					std::string base = name.substr(0, name.size() - 4);
					bool hoverWaiting = false;
					bool downWaiting = false;
					bool disableWaiting = false;
					bool selectedWaiting = false;
					bool selectedHoverWaiting = false;
					bool selectedDownWaiting = false;

					if (!hover && (imageState & 2))
						hover = adorn->createTextureProxy(ContentId(base + "_ovr.png"), hoverWaiting);
					if (!down && (imageState & 4))
						down = adorn->createTextureProxy(ContentId(base + "_dn.png"), downWaiting);
					if (!disable && (imageState & 8))
						disable = adorn->createTextureProxy(ContentId(base + "_ds.png"), disableWaiting);
					if (!selected && (imageState & 0x10))
						selected = adorn->createTextureProxy(ContentId(base + "_sel.png"), selectedWaiting);
					if (!selectedHover && (imageState & 0x20))
						selectedHover = adorn->createTextureProxy(ContentId(base + "_sovr.png"), selectedHoverWaiting);
					if (!selectedDown && (imageState & 0x40))
						selectedDown = adorn->createTextureProxy(ContentId(base + "_sdn.png"), selectedDownWaiting);

					if (normal && (hover || !hoverWaiting) && (down || !downWaiting) && (disable || !disableWaiting)
						&& (selected || !selectedWaiting) && (selectedHover || !selectedHoverWaiting)
						&& (selectedDown || !selectedDownWaiting))
					{
						currentTexture = textureId;
					}
				}
				else if (normal)
				{
					currentTexture = textureId;
				}
			}
		}

		if (outSize && normal)
			*outSize = normal->getOriginalSize();
		return normal != 0;
	}

	// STUB: STUDIO 0x009c7ac0
	void GuiDrawImage::draw(Adorn* adorn, boost::shared_ptr<TextureProxyBase> texture, const Rect& rect,
		const Rect& clipRect, const G3D::Vector2& texul, const G3D::Vector2& texbr, const G3D::Color4& behind,
		const G3D::Color4& inFront)
	{
		G3D::Rect2D clip = clipRect.toRect2D();
		G3D::Rect2D rect2D = rect.toRect2D();

		if (clip.intersects(rect2D))
		{
			if (texture)
			{
				adorn->setTexture(0, texture);
				adorn->rect2d(rect2D, clip, texul, texbr, G3D::Color4(1.0f, 1.0f, 1.0f, 1.0f));
				adorn->setTexture(0, TextureProxyBaseRef());
			}
			else if (normal)
			{
				// the state's image is not loaded: the normal one, tinted
				G3D::Rect2D intersection = rect2D.intersect(clip);
				adorn->rect2d(intersection, texul, texbr, behind);
				draw(adorn, normal, rect, clipRect, texul, texbr, G3D::Color4::clear(), G3D::Color4::clear());
				adorn->rect2d(intersection, texul, texbr, inFront);
			}
		}
	}

	// FUNCTION: STUDIO 0x009c7da0
	void GuiDrawImage::render2d(Adorn* adorn, bool enabled, const Rect& rect, const Rect& clipRect,
		const G3D::Vector2& texul, const G3D::Vector2& texbr, int state, bool isSelected)
	{
		if (!enabled)
		{
			draw(adorn, disable, rect, clipRect, texul, texbr, G3D::Color4::clear(),
				G3D::Color4(1.0f, 1.0f, 1.0f, 0.5f));
		}
		else if (!isSelected)
		{
			if (state == 0)
				draw(adorn, normal, rect, clipRect, texul, texbr, G3D::Color4::clear(), G3D::Color4::clear());
			else if (state == 1 || state == 3)
				draw(adorn, hover, rect, clipRect, texul, texbr, G3D::Color4::clear(), G3D::Color4::clear());
			else if (state == 2)
				draw(adorn, down, rect, clipRect, texul, texbr, G3D::Color4::clear(), G3D::Color4::clear());
		}
		else
		{
			if (state == 0)
				draw(adorn, selected, rect, clipRect, texul, texbr, G3D::Color4::clear(), G3D::Color4::clear());
			else if (state == 1)
				draw(adorn, hover, rect, clipRect, texul, texbr, G3D::Color4::clear(), G3D::Color4::clear());
			else if (state == 3)
				draw(adorn, selectedHover, rect, clipRect, texul, texbr, G3D::Color4::clear(), G3D::Color4::clear());
			else if (state == 2)
				draw(adorn, selectedDown, rect, clipRect, texul, texbr, G3D::Color4::clear(), G3D::Color4::clear());
		}
	}

	// FUNCTION: STUDIO 0x009c7fb0
	void GuiDrawImage::render2d(Adorn* adorn, bool enabled, const Rect& rect, const G3D::Vector2& texul,
		const G3D::Vector2& texbr, int state, bool isSelected)
	{
		render2d(adorn, enabled, rect, rect, texul, texbr, state, isSelected);
	}

	// STUB: STUDIO 0x009c7fe0
	void GuiDrawImage::onUnbindResourceSignalHint()
	{
		currentTexture = TextureId();
		normal.reset();
		hover.reset();
		down.reset();
		disable.reset();
		selected.reset();
		selectedHover.reset();
		selectedDown.reset();
		unbindResourceSignalHint.disconnect();
	}

	// STUB: STUDIO 0x009c7950
	void GuiDrawImage::computeUV(G3D::Vector2& uvtl, G3D::Vector2& uvbr, const G3D::Vector2& imageRectOffset,
		const G3D::Vector2& imageRectSize, const G3D::Vector2& imageSize)
	{
		if (!FFlag::ImageRectEnabled
			|| (imageRectOffset.x == 0.0f && imageRectOffset.y == 0.0f && imageRectSize.x == 0.0f && imageRectSize.y == 0.0f)
			|| (imageSize.x == 0.0f && imageSize.y == 0.0f))
		{
			uvtl = G3D::Vector2(0.0f, 0.0f);
			uvbr = G3D::Vector2(1.0f, 1.0f);
			return;
		}

		uvtl.x = G3D::clamp(imageRectOffset.x / imageSize.x, 0.0f, 1.0f);
		uvtl.y = G3D::clamp(imageRectOffset.y / imageSize.y, 0.0f, 1.0f);
		uvbr.x = G3D::clamp((imageRectSize.x + imageRectOffset.x) / imageSize.x, 0.0f, 1.0f);
		uvbr.y = G3D::clamp((imageRectSize.y + imageRectOffset.y) / imageSize.y, 0.0f, 1.0f);
	}

	// mac: 0x5D0CFE (batch339: "Textures/"+name+".png" -> fromAssets -> setImage).
	// FUNCTION: PLAYER 0x008b74d0
	// FUNCTION: STUDIO 0x009c8870
	bool GuiDrawImage::setImageFromName(Adorn* adorn, const std::string& name, unsigned int unknown)
	{
		std::string path = "Textures/" + name + ".png";
		ContentId contentId = ContentId::fromAssets(path.c_str());
		return setImage(adorn, contentId, unknown, NULL);
	}

} // namespace RBX
