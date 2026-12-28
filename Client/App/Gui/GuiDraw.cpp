/* GuiDraw.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2005 ROBLOX Corporation, All Rights Reserved */
#include "stdafx.h"
#include "decomp.h"

#include "Gui/GuiDraw.h"
#include "V8Kernel/Constants.h"
#include "V8DataModel/PVInstance.h"
#include "AppDraw/Draw.h"
#include "Util/Utilities.h"
#include "Util/Math.h"
//- #include "AppDraw/DrawPrimitives.h"

#include "Gui/Adorn.h"
#include "v8datamodel/contentprovider.h"

namespace RBX {

/////////////////////////////////////////////////////////////
//
// GuiDrawImage
//

//- void GuiDrawImage::tryCreateTextureProxy(Adorn *adorn, const std::string& contentString, const std::string& context, RBX::TextureProxyBaseRef& textureRef, bool& isWaiting)
//- {
//- STUB(0x7d00003c);
//- }

//- bool GuiDrawImage::setImage(Adorn *adorn, const TextureId& textureId, unsigned imageState, Vector2* outSize, Instance* contextInstance, const char* context)
//- {
//- STUB(0x7d00003b);
//- }

//- bool GuiDrawImage::setImageFromName(Adorn *adorn, const std::string& textureName, unsigned imageState, Instance* contextInstance, const char* context)
//- {
//- STUB(0x7d00003a);
//- }


//- void GuiDrawImage::setImageSize(const Vector2& _size)
//- {
//- STUB(0x7d000039);
//- }

//- Vector2 GuiDrawImage::getImageSize() const
//- {
//- STUB(0x7d000038);
//- }

//- void GuiDrawImage::draw(Adorn* adorn, const RBX::TextureProxyBaseRef& texture, const Rect& rect, const Vector2& texul, const Vector2& texbr, const Color4& color,
//- const Rect& clipRect, const Color4& behind, const Color4& inFront)
//- {
//- Rect2D rect2D = rect.toRect2D();
//- Rect2D clipRect2D = clipRect.toRect2D();

//- if( clipRect2D.intersects(rect2D) )
//- {
//- if (texture) {
//- adorn->setTexture(0, texture);
//- adorn->rect2d(rect2D, texul, texbr, color, clipRect2D);
//- adorn->setTexture(0, TextureProxyBaseRef());
//- }
//- else if (normal) {		// backup - use the normal texture
//- RBX::Rect2D intersectRect = clipRect2D.intersect(rect2D);
//- adorn->rect2d(intersectRect, texul, texbr, behind);
//- draw(adorn, normal, rect, texul, texbr, color, clipRect, Color4::clear(), Color4::clear());
//- adorn->rect2d(intersectRect, texul, texbr, inFront);
//- }
//- }
//- }

//- void GuiDrawImage::draw(Adorn* adorn, const RBX::TextureProxyBaseRef& texture, const Rect& rect, const Vector2& texul, const Vector2& texbr, const Color4& color,
//- const Rotation2D& rotation, const Color4& behind, const Color4& inFront)
//- {
//- STUB(0x7d000037);
//- }

//- template <typename Modifier>
//- void GuiDrawImage::render2dImpl(Adorn* adorn, bool enabled, const Rect& rect, const Vector2& texul, const Vector2& texbr, const Color4& color, const Modifier& modifier,
//- Gui::WidgetState state, bool isSelected)
//- {
//- STUB(0x7d000036);
//- }

//- void GuiDrawImage::render2d(Adorn* adorn, bool enabled, const Rect& rect,
//- Gui::WidgetState state, bool isSelected)
//- {
//- STUB(0x7d000035);
//- }

//- void GuiDrawImage::render2d(Adorn* adorn, bool enabled, const Rect& rect, const Vector2& texul, const Vector2& texbr, const Color4& color, const Rotation2D& rotation,
//- Gui::WidgetState state, bool isSelected)
//- {
//- render2dImpl(adorn, enabled, rect, texul, texbr, color, rotation, state, isSelected);
//- }

//- void GuiDrawImage::render2d(Adorn* adorn, bool enabled, const Rect& rect, const Vector2& texul, const Vector2& texbr, const Color4& color, const Rect& clipRect,
//- Gui::WidgetState state, bool isSelected)
//- {
//- STUB(0x7d000034);
//- }

//- void GuiDrawImage::OnUnbindResourceSignalHint()
//- {
//- STUB(0x7d000033);
//- }

//- void GuiDrawImage::computeUV(Vector2& uvtl, Vector2& uvbr, const Vector2& imageRectOffset, const Vector2& imageRectSize, const Vector2& imageSize)
//- {
//- STUB(0x7d000032);
//- }

} // namespace
