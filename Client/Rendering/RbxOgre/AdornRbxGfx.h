#pragma once

#include "Gui/Adorn.h"

#include <Ogre.h>
#include <OgreManualObject.h>
#include <vector>

namespace Ogre
{
	class VisualEngine;
}

namespace RBX
{
	class DataModel;

	// The Adorn the 3D view draws with (2013: 0xe0 bytes, STUDIO ctor 0x005264a0). Shapes are collected during the frame and handed
	// to Ogre by prepareRenderPass. Partial: no textures and no text yet, so textured rectangles and strings draw nothing.
	class AdornRbxGfx : public Adorn
	{
	public:
		AdornRbxGfx(Ogre::VisualEngine* visualEngine, const DataModel* dataModel);
		virtual ~AdornRbxGfx();

		virtual const Camera* getCamera() const;
		virtual TextureProxyBaseRef createTextureProxy(const ContentId& id, bool& waiting, bool bBlocking);
		virtual void prepareRenderPass();
		virtual void preSubmitPass();
		virtual G3D::Rect2D getViewport() const;
		virtual void setTexture(int id, const TextureProxyBaseRef& texture);
		virtual G3D::Vector2 getTextureSize(const TextureProxyBaseRef& texture) const;
		virtual void line2d(const G3D::Vector2& p0, const G3D::Vector2& p1, const G3D::Color4& color);
		virtual void outlineRect2d(const G3D::Rect2D& rect, float thick, const G3D::Color4& color);
		virtual void outlineRect2d(const G3D::Rect2D& rect, float thick, const G3D::Color4& color, const G3D::Rect2D& clipRect);
		virtual void rect2d(const G3D::Rect2D& rect, const G3D::Rect2D& clipRect, const G3D::Color4& color);
		virtual void rect2d(const G3D::Rect2D& rect, const G3D::Rect2D& clipRect, const G3D::Vector2& texul, const G3D::Vector2& texbr, const G3D::Color4& color);
		virtual void rect2d(const G3D::Rect2D& rect, const G3D::Color4& color);
		virtual void rect2d(const G3D::Rect2D& rect, const G3D::Vector2& texul, const G3D::Vector2& texbr, const G3D::Color4& color);
		virtual G3D::Vector2 get2DStringBounds(const std::string& s, float size, Text::Font font, const G3D::Vector2& availableSpace) const;
		virtual G3D::Vector2 drawFont2D(const std::string& s, const G3D::Vector2& position, float size, const G3D::Color4& color,
			const G3D::Color4& outline, Text::Font font, Text::XAlign xalign, Text::YAlign yalign,
			const G3D::Vector2& availableSpace, const G3D::Rect2D& clippingRect);
		virtual G3D::Vector2 drawFont2DImpl(Adorn* target, const std::string& s, const G3D::Vector2& position, float size,
			const G3D::Color4& color, const G3D::Color4& outline, Text::Font font, Text::XAlign xalign, Text::YAlign yalign,
			const G3D::Vector2& availableSpace, const G3D::Rect2D& clippingRect);
		virtual void line3d(const G3D::Vector3& startPoint, const G3D::Vector3& endPoint, const G3D::Color4& color);
		virtual void setObjectToWorldMatrix(const G3D::CoordinateFrame& c);
		virtual void box(const G3D::AABox& box, const G3D::Color4& solidColor);
		virtual void sphere(const G3D::Sphere& sphere, const G3D::Color4& solidColor);
		virtual void explosion(const G3D::Sphere& sphere);
		virtual void cylinderAlongX(float radius, float length, const G3D::Color4& solidColor, bool cap);
		virtual void ray(const RbxRay& ray, const G3D::Color4& color);
		virtual void lineSegment(const G3D::LineSegment& lineSegment, const G3D::Color4& color, float lineWidth);
		virtual void axes(const G3D::Color4& xColor, const G3D::Color4& yColor, const G3D::Color4& zColor, float scale);
		virtual void quad(const G3D::Vector3& v0, const G3D::Vector3& v1, const G3D::Vector3& v2, const G3D::Vector3& v3,
			const G3D::Color4& color, const G3D::Vector2& v0tex, const G3D::Vector2& v2tex, int zIndex, bool alwaysOnTop);
		virtual void convexPolygon(const G3D::Vector3* v, int countv, const G3D::Color4& color, int opt);
		virtual void convexPolygon2d(const G3D::Vector2* v, int countv, const G3D::Color4& color, int opt);
		virtual void extrusion(I3DLinearFunc* trajectory, int trajectorysegments, I3DLinearFunc* profile, int profilesegments,
			const G3D::Color4& color, bool closeTrajectory, bool closeProfile);
		virtual const RenderCaps* getRenderCaps() const;

	private:
		struct Vertex
		{
			G3D::Vector3 position;
			G3D::Color4 color;
			Vertex(const G3D::Vector3& position, const G3D::Color4& color) : position(position), color(color) {}
		};
		typedef std::vector<Vertex> Vertices;

		void world(Vertices& target, const G3D::Vector3& point, const G3D::Color4& color);
		void worldTriangle(const G3D::Vector3& a, const G3D::Vector3& b, const G3D::Vector3& c, const G3D::Color4& color, bool onTop = false);
		void screen(Vertices& target, float x, float y, const G3D::Color4& color);
		static void submit(Ogre::ManualObject* object, const Vertices& triangles, const Vertices& lines, const char* material);
		void clear();

		Ogre::VisualEngine* visualEngine;
		const DataModel* dataModel;
		G3D::CoordinateFrame objectToWorld;
		TextureProxyBaseRef currentTexture;
		Ogre::SceneNode* node;
		Ogre::ManualObject* object3d;
		Ogre::ManualObject* objectOnTop;
		Ogre::ManualObject* object2d;
		Vertices triangles3d, lines3d;
		Vertices trianglesOnTop;
		Vertices triangles2d, lines2d;
	};
}
