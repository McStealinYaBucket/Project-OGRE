/* include/Gui/Adorn.h -- October 2013. The draw interface the 3D views, the gui and the adornments share.
   Vtable: 34 slots. The names and argument lists are 2016's (GfxBase/Adorn.h) where they fit; the slot order, the
   argument counts and what 2016 changed (no rotations, no line3dAA/cylinder/cone, lineSegment and getRenderCaps still
   there, clip-rect overloads virtual) are read from AdornBillboarder's vtable, STUDIO 0x00c8f0d4: each override's
   ret N, and the two rect2d overloads that forward to slot +0x3c (0x00aa03c0, 0x00aa0350, 0x00a9fda0).
   MSVC lays a group of overloads out in reverse, so they are declared last slot first.
   Object: the base ends at +0x1c (AdornBillboarder's own members start there). */

#pragma once

#include <string>
#include "Util/G3DCore.h"
#include "Util/Rect.h"
#include "Util/ContentId.h"
#include "Util/Extents.h"
#include "G3D/AABox.h"
#include "G3D/LineSegment.h"
#include "G3D/Sphere.h"
#include "G3D/Vector4.h"
#include "RbxG3D/RbxRay.h"
#include "GfxBase/TextureProxyBase.h"

namespace RBX {

	class Camera;
	class I3DLinearFunc;
	class RenderCaps;

	namespace Text
	{
		// Both spellings: 2016's, and the ones the earlier waves used before it was at hand.
		enum Font
		{
			FONT_LEGACY = 0, font0 = 0,
			FONT_ARIAL, font1 = FONT_ARIAL,
			FONT_ARIALBOLD, font2 = FONT_ARIALBOLD,
			FONT_SOURCESANS, font3 = FONT_SOURCESANS,
			FONT_SOURCESANSBOLD, font4 = FONT_SOURCESANSBOLD,
			FONT_LAST = 5		// RbxFontFactory.cpp:25 "font < Text::FONT_LAST"
		};
		enum XAlign
		{
			XALIGN_RIGHT = 0, xaRight = 0,
			XALIGN_LEFT = 1, xaLeft = 1,
			XALIGN_CENTER = 2, xaCenter = 2
		};
		enum YAlign
		{
			YALIGN_TOP = 0, yaInvariant = 0,
			YALIGN_CENTER = 1, yaCenter = 1,
			YALIGN_BOTTOM = 2, yaBottom = 2		// TextService::ToTextYAlign 0x0073a780
		};
	}

	class Adorn
	{
	public:
		Adorn() : ignoreTexture(false) {}

		virtual const Camera* getCamera() const = 0;							// 0x00
		virtual ~Adorn() {}														// 0x04
		virtual TextureProxyBaseRef createTextureProxy(const ContentId& id,
			bool& waiting, bool bBlocking = false) = 0;							// 0x08

		// STUB: PLAYER 0x009d55f0
		// STUB: STUDIO 0x00aa1ec0
		virtual void prepareRenderPass() {}										// 0x0c
		// STUB: PLAYER 0x009d55f0
		// STUB: STUDIO 0x00aa1ec0
		virtual void finishRenderPass() {}										// 0x10
		// STUB: PLAYER 0x009d55f0
		// STUB: STUDIO 0x00aa1ec0
		virtual void preSubmitPass() {}											// 0x14
		// STUB: PLAYER 0x009d55f0
		// STUB: STUDIO 0x00aa1ec0
		virtual void postSubmitPass() {}										// 0x18

		virtual G3D::Rect2D getViewport() const = 0;							// 0x1c

		void setUserGuiInset(const G3D::Vector4& value) { userGuiInset = value; }
		G3D::Rect2D getUserGuiRect() const
		{
			G3D::Rect2D vp = getViewport();
			return G3D::Rect2D::xyxy(vp.x0() + userGuiInset.x, vp.y0() + userGuiInset.y, vp.x1() - userGuiInset.z,
				vp.y1() - userGuiInset.w);
		}
		void setIgnoreTexture(bool ignore) { ignoreTexture = ignore; }
		bool getIgnoreTexture() const { return ignoreTexture; }

		virtual void setTexture(int id, const TextureProxyBaseRef& texture) = 0;			// 0x20
		virtual G3D::Vector2 getTextureSize(const TextureProxyBaseRef& texture) const = 0;	// 0x24
		virtual void line2d(const G3D::Vector2& p0, const G3D::Vector2& p1, const G3D::Color4& color) = 0;	// 0x28

		virtual void outlineRect2d(const G3D::Rect2D& rect, float thick, const G3D::Color4& color) = 0;		// 0x30
		virtual void outlineRect2d(const G3D::Rect2D& rect, float thick, const G3D::Color4& color,
			const G3D::Rect2D& clipRect) = 0;																// 0x2c

		virtual void rect2d(const G3D::Rect2D& rect, const G3D::Rect2D& clipRect, const G3D::Color4& color) = 0;	// 0x40
		virtual void rect2d(const G3D::Rect2D& rect, const G3D::Rect2D& clipRect, const G3D::Vector2& texul,
			const G3D::Vector2& texbr, const G3D::Color4& color) = 0;												// 0x3c
		virtual void rect2d(const G3D::Rect2D& rect, const G3D::Color4& color) = 0;									// 0x38
		virtual void rect2d(const G3D::Rect2D& rect, const G3D::Vector2& texul, const G3D::Vector2& texbr,
			const G3D::Color4& color) = 0;																			// 0x34

		virtual G3D::Vector2 get2DStringBounds(const std::string& s, float size, Text::Font font = Text::FONT_LEGACY,
			const G3D::Vector2& availableSpace = G3D::Vector2::zero()) const = 0;			// 0x44

		virtual G3D::Vector2 drawFont2D(const std::string& s, const G3D::Vector2& position, float size,
			const G3D::Color4& color = G3D::Color3::black(), const G3D::Color4& outline = G3D::Color4::clear(),
			Text::Font font = Text::FONT_LEGACY, Text::XAlign xalign = Text::XALIGN_LEFT,
			Text::YAlign yalign = Text::YALIGN_TOP, const G3D::Vector2& availableSpace = G3D::Vector2::zero(),
			const G3D::Rect2D& clippingRect = G3D::Rect2D::xyxy(-1, -1, -1, -1)) = 0;		// 0x48
		virtual G3D::Vector2 drawFont2DImpl(Adorn* target, const std::string& s, const G3D::Vector2& position, float size,
			const G3D::Color4& color, const G3D::Color4& outline, Text::Font font, Text::XAlign xalign,
			Text::YAlign yalign, const G3D::Vector2& availableSpace, const G3D::Rect2D& clippingRect) = 0;	// 0x4c

		virtual void line3d(const G3D::Vector3& startPoint, const G3D::Vector3& endPoint, const G3D::Color4& color) = 0;	// 0x50
		virtual void setObjectToWorldMatrix(const G3D::CoordinateFrame& c) = 0;									// 0x54
		virtual void box(const G3D::AABox& box, const G3D::Color4& solidColor = G3D::Color4(1, .2f, .2f, .5f)) = 0;	// 0x58
		void box(const Extents& extents, const G3D::Color4& solidColor = G3D::Color4(1, .2f, .2f, .5f))
		{
			G3D::AABox aaBox(extents.min(), extents.max());
			box(aaBox, solidColor);
		}
		virtual void sphere(const G3D::Sphere& sphere, const G3D::Color4& solidColor = G3D::Color4(1, 1, 0, .5f)) = 0;	// 0x5c
		virtual void explosion(const G3D::Sphere& sphere) = 0;													// 0x60
		virtual void cylinderAlongX(float radius, float length, const G3D::Color4& solidColor, bool cap = true) = 0;	// 0x64
		virtual void ray(const RbxRay& ray, const G3D::Color4& color = G3D::Color3::orange()) = 0;				// 0x68
		virtual void lineSegment(const G3D::LineSegment& lineSegment, const G3D::Color4& color, float lineWidth) = 0;	// 0x6c
		virtual void axes(const G3D::Color4& xColor = G3D::Color3::red(), const G3D::Color4& yColor = G3D::Color3::green(),
			const G3D::Color4& zColor = G3D::Color3::blue(), float scale = 1.0f) = 0;							// 0x70
		virtual void quad(const G3D::Vector3& v0, const G3D::Vector3& v1, const G3D::Vector3& v2, const G3D::Vector3& v3,
			const G3D::Color4& color = G3D::Color3::blue(), const G3D::Vector2& v0tex = G3D::Vector2::zero(),
			const G3D::Vector2& v2tex = G3D::Vector2::zero(), int zIndex = -1, bool alwaysOnTop = false) = 0;	// 0x74
		virtual void convexPolygon(const G3D::Vector3* v, int countv, const G3D::Color4& color, int opt = 0) = 0;	// 0x78
		virtual void convexPolygon2d(const G3D::Vector2* v, int countv, const G3D::Color4& color, int opt = 0) = 0;	// 0x7c
		virtual void extrusion(I3DLinearFunc* trajectory, int trajectorysegments, I3DLinearFunc* profile,
			int profilesegments, const G3D::Color4& color, bool closeTrajectory = true, bool closeProfile = true) = 0;	// 0x80
		virtual const RenderCaps* getRenderCaps() const = 0;													// 0x84

		// The names the gui bodies used before the vtable was read.
		Rect get2DExtents() const { return Rect(getViewport()); }
		void drawRectangle(const Rect& rect, float lineWidth, const G3D::Color4& color)
		{ outlineRect2d(rect.toRect2D(), lineWidth, color); }
		void fillRectangle(const Rect& rect, const G3D::Color4& color) { rect2d(rect.toRect2D(), color); }

	protected:
		G3D::Vector4 userGuiInset;		// 0x04
		bool ignoreTexture;				// 0x14
		int unk18;						// 0x18
	};

} // namespace RBX
