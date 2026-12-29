#include "AdornRbxGfx.h"
#include "RbxGraphics.h"

#include "GfxBase/RenderCaps.h"
#include "V8DataModel/Camera.h"
#include "V8DataModel/DataModel.h"
#include "V8DataModel/Workspace.h"

#include <math.h>

namespace RBX
{
	static const float kPi = 3.14159265f;
	static const char* const kMaterial3d = "rbxAdorn3D";
	static const char* const kMaterialOnTop = "rbxAdornOnTop";

	static void createMaterial(const char* name, bool depthCheck)
	{
		if (Ogre::MaterialManager::getSingleton().resourceExists(name))
			return;
		Ogre::MaterialPtr material = Ogre::MaterialManager::getSingleton().create(name, Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME);
		material->setLightingEnabled(false);		// unlit passes take the vertex colour
		material->setSceneBlending(Ogre::SBT_TRANSPARENT_ALPHA);
		material->setDepthWriteEnabled(false);
		material->setDepthCheckEnabled(depthCheck);
		material->setCullingMode(Ogre::CULL_NONE);
	}

	static Ogre::ManualObject* createObject(Ogre::SceneManager* sceneManager, Ogre::SceneNode* node, unsigned char queue)
	{
		static int count = 0;
		Ogre::ManualObject* object = sceneManager->createManualObject("rbxAdorn" + Ogre::StringConverter::toString(++count));
		object->setDynamic(true);
		object->setCastShadows(false);
		object->setRenderQueueGroup(queue);
		object->setBoundingBox(Ogre::AxisAlignedBox::BOX_INFINITE);
		node->attachObject(object);
		return object;
	}

	AdornRbxGfx::AdornRbxGfx(Ogre::VisualEngine* visualEngine, const DataModel* dataModel)
		: visualEngine(visualEngine)
		, dataModel(dataModel)
	{
		createMaterial(kMaterial3d, true);
		createMaterial(kMaterialOnTop, false);

		Ogre::SceneManager* sceneManager = visualEngine->getSceneManager();
		node = sceneManager->getRootSceneNode()->createChildSceneNode();
		object3d = createObject(sceneManager, node, Ogre::RENDER_QUEUE_8);
		objectOnTop = createObject(sceneManager, node, Ogre::RENDER_QUEUE_9);
		object2d = createObject(sceneManager, node, Ogre::RENDER_QUEUE_OVERLAY);
		object2d->setUseIdentityProjection(true);
		object2d->setUseIdentityView(true);
	}

	AdornRbxGfx::~AdornRbxGfx()
	{
		Ogre::SceneManager* sceneManager = visualEngine->getSceneManager();
		node->detachAllObjects();
		sceneManager->destroyManualObject(object3d);
		sceneManager->destroyManualObject(objectOnTop);
		sceneManager->destroyManualObject(object2d);
		sceneManager->destroySceneNode(node);
	}

	const Camera* AdornRbxGfx::getCamera() const
	{
		return dataModel->getWorkspace()->getConstCamera();
	}

	TextureProxyBaseRef AdornRbxGfx::createTextureProxy(const ContentId& id, bool& waiting, bool bBlocking)
	{
		waiting = false;
		return TextureProxyBaseRef();
	}

	void AdornRbxGfx::submit(Ogre::ManualObject* object, const Vertices& triangles, const Vertices& lines, const char* material)
	{
		object->clear();
		if (!triangles.empty())
		{
			object->begin(material, Ogre::RenderOperation::OT_TRIANGLE_LIST);
			for (size_t i = 0; i < triangles.size(); ++i)
			{
				object->position(triangles[i].position.x, triangles[i].position.y, triangles[i].position.z);
				object->colour(triangles[i].color.r, triangles[i].color.g, triangles[i].color.b, triangles[i].color.a);
			}
			object->end();
		}
		if (!lines.empty())
		{
			object->begin(material, Ogre::RenderOperation::OT_LINE_LIST);
			for (size_t i = 0; i < lines.size(); ++i)
			{
				object->position(lines[i].position.x, lines[i].position.y, lines[i].position.z);
				object->colour(lines[i].color.r, lines[i].color.g, lines[i].color.b, lines[i].color.a);
			}
			object->end();
		}
		object->setBoundingBox(Ogre::AxisAlignedBox::BOX_INFINITE);
	}

	void AdornRbxGfx::clear()
	{
		triangles3d.clear();
		lines3d.clear();
		trianglesOnTop.clear();
		triangles2d.clear();
		lines2d.clear();
	}

	void AdornRbxGfx::preSubmitPass()
	{
		clear();
		objectToWorld = G3D::CoordinateFrame();
	}

	void AdornRbxGfx::prepareRenderPass()
	{
		submit(object3d, triangles3d, lines3d, kMaterial3d);
		submit(objectOnTop, trianglesOnTop, Vertices(), kMaterialOnTop);
		submit(object2d, triangles2d, lines2d, kMaterialOnTop);
	}

	G3D::Rect2D AdornRbxGfx::getViewport() const
	{
		const Ogre::RenderWindow* window = visualEngine->getRenderWindow();
		return G3D::Rect2D::xywh(0, 0, float(window->getWidth()), float(window->getHeight()));
	}

	void AdornRbxGfx::setTexture(int id, const TextureProxyBaseRef& texture)
	{
		currentTexture = texture;
	}

	G3D::Vector2 AdornRbxGfx::getTextureSize(const TextureProxyBaseRef& texture) const
	{
		return texture ? texture->getOriginalSize() : G3D::Vector2::zero();
	}

	// ---- 2D, in pixels from the top left

	void AdornRbxGfx::screen(Vertices& target, float x, float y, const G3D::Color4& color)
	{
		const G3D::Rect2D viewport = getViewport();
		target.push_back(Vertex(G3D::Vector3(x / viewport.width() * 2.0f - 1.0f, 1.0f - y / viewport.height() * 2.0f, 0.0f), color));
	}

	void AdornRbxGfx::line2d(const G3D::Vector2& p0, const G3D::Vector2& p1, const G3D::Color4& color)
	{
		screen(lines2d, p0.x, p0.y, color);
		screen(lines2d, p1.x, p1.y, color);
	}

	void AdornRbxGfx::rect2d(const G3D::Rect2D& rect, const G3D::Color4& color)
	{
		if (color.a <= 0.0f)
			return;
		const G3D::Vector2 corners[4] = { rect.x0y0(), rect.x1y0(), rect.x1y1(), rect.x0y1() };
		convexPolygon2d(corners, 4, color, 0);
	}

	void AdornRbxGfx::rect2d(const G3D::Rect2D& rect, const G3D::Vector2& texul, const G3D::Vector2& texbr, const G3D::Color4& color)
	{
		// An image: nothing to draw it with yet.
	}

	void AdornRbxGfx::rect2d(const G3D::Rect2D& rect, const G3D::Rect2D& clipRect, const G3D::Color4& color)
	{
		const float x0 = std::max(rect.x0(), clipRect.x0()), y0 = std::max(rect.y0(), clipRect.y0());
		const float x1 = std::min(rect.x1(), clipRect.x1()), y1 = std::min(rect.y1(), clipRect.y1());
		if (x0 < x1 && y0 < y1)
			rect2d(G3D::Rect2D::xyxy(x0, y0, x1, y1), color);
	}

	void AdornRbxGfx::rect2d(const G3D::Rect2D& rect, const G3D::Rect2D& clipRect, const G3D::Vector2& texul, const G3D::Vector2& texbr, const G3D::Color4& color)
	{
	}

	void AdornRbxGfx::outlineRect2d(const G3D::Rect2D& rect, float thick, const G3D::Color4& color)
	{
		rect2d(G3D::Rect2D::xyxy(rect.x0(), rect.y0(), rect.x1(), rect.y0() + thick), color);
		rect2d(G3D::Rect2D::xyxy(rect.x0(), rect.y1() - thick, rect.x1(), rect.y1()), color);
		rect2d(G3D::Rect2D::xyxy(rect.x0(), rect.y0(), rect.x0() + thick, rect.y1()), color);
		rect2d(G3D::Rect2D::xyxy(rect.x1() - thick, rect.y0(), rect.x1(), rect.y1()), color);
	}

	void AdornRbxGfx::outlineRect2d(const G3D::Rect2D& rect, float thick, const G3D::Color4& color, const G3D::Rect2D& clipRect)
	{
		rect2d(G3D::Rect2D::xyxy(rect.x0(), rect.y0(), rect.x1(), rect.y0() + thick), clipRect, color);
		rect2d(G3D::Rect2D::xyxy(rect.x0(), rect.y1() - thick, rect.x1(), rect.y1()), clipRect, color);
		rect2d(G3D::Rect2D::xyxy(rect.x0(), rect.y0(), rect.x0() + thick, rect.y1()), clipRect, color);
		rect2d(G3D::Rect2D::xyxy(rect.x1() - thick, rect.y0(), rect.x1(), rect.y1()), clipRect, color);
	}

	void AdornRbxGfx::convexPolygon2d(const G3D::Vector2* v, int countv, const G3D::Color4& color, int opt)
	{
		for (int i = 2; i < countv; ++i)
		{
			screen(triangles2d, v[0].x, v[0].y, color);
			screen(triangles2d, v[i - 1].x, v[i - 1].y, color);
			screen(triangles2d, v[i].x, v[i].y, color);
		}
	}

	G3D::Vector2 AdornRbxGfx::get2DStringBounds(const std::string& s, float size, Text::Font font, const G3D::Vector2& availableSpace) const
	{
		return G3D::Vector2(s.size() * size * 0.5f, size);		// an estimate until the typesetters are here
	}

	G3D::Vector2 AdornRbxGfx::drawFont2D(const std::string& s, const G3D::Vector2& position, float size, const G3D::Color4& color,
		const G3D::Color4& outline, Text::Font font, Text::XAlign xalign, Text::YAlign yalign, const G3D::Vector2& availableSpace, const G3D::Rect2D& clippingRect)
	{
		return drawFont2DImpl(this, s, position, size, color, outline, font, xalign, yalign, availableSpace, clippingRect);
	}

	G3D::Vector2 AdornRbxGfx::drawFont2DImpl(Adorn* target, const std::string& s, const G3D::Vector2& position, float size, const G3D::Color4& color,
		const G3D::Color4& outline, Text::Font font, Text::XAlign xalign, Text::YAlign yalign, const G3D::Vector2& availableSpace, const G3D::Rect2D& clippingRect)
	{
		return get2DStringBounds(s, size, font, availableSpace);
	}

	// ---- 3D, through objectToWorld

	void AdornRbxGfx::setObjectToWorldMatrix(const G3D::CoordinateFrame& c)
	{
		objectToWorld = c;
	}

	void AdornRbxGfx::world(Vertices& target, const G3D::Vector3& point, const G3D::Color4& color)
	{
		target.push_back(Vertex(objectToWorld.pointToWorldSpace(point), color));
	}

	void AdornRbxGfx::worldTriangle(const G3D::Vector3& a, const G3D::Vector3& b, const G3D::Vector3& c, const G3D::Color4& color, bool onTop)
	{
		Vertices& target = onTop ? trianglesOnTop : triangles3d;
		world(target, a, color);
		world(target, b, color);
		world(target, c, color);
	}

	void AdornRbxGfx::line3d(const G3D::Vector3& startPoint, const G3D::Vector3& endPoint, const G3D::Color4& color)
	{
		world(lines3d, startPoint, color);
		world(lines3d, endPoint, color);
	}

	void AdornRbxGfx::quad(const G3D::Vector3& v0, const G3D::Vector3& v1, const G3D::Vector3& v2, const G3D::Vector3& v3,
		const G3D::Color4& color, const G3D::Vector2& v0tex, const G3D::Vector2& v2tex, int zIndex, bool alwaysOnTop)
	{
		if (currentTexture)
			return;
		worldTriangle(v0, v1, v2, color, alwaysOnTop);
		worldTriangle(v0, v2, v3, color, alwaysOnTop);
	}

	void AdornRbxGfx::convexPolygon(const G3D::Vector3* v, int countv, const G3D::Color4& color, int opt)
	{
		for (int i = 2; i < countv; ++i)
			worldTriangle(v[0], v[i - 1], v[i], color);
	}

	void AdornRbxGfx::box(const G3D::AABox& box, const G3D::Color4& solidColor)
	{
		const G3D::Vector3 lo = box.low(), hi = box.high();
		G3D::Vector3 c[8];
		for (int i = 0; i < 8; ++i)
			c[i] = G3D::Vector3(i & 1 ? hi.x : lo.x, i & 2 ? hi.y : lo.y, i & 4 ? hi.z : lo.z);
		static const int kFaces[6][4] = { {0, 2, 6, 4}, {1, 5, 7, 3}, {0, 4, 5, 1}, {2, 3, 7, 6}, {0, 1, 3, 2}, {4, 6, 7, 5} };
		for (int f = 0; f < 6; ++f)
		{
			worldTriangle(c[kFaces[f][0]], c[kFaces[f][1]], c[kFaces[f][2]], solidColor);
			worldTriangle(c[kFaces[f][0]], c[kFaces[f][2]], c[kFaces[f][3]], solidColor);
		}
	}

	static G3D::Vector3 onSphere(const G3D::Sphere& sphere, float v, float u)
	{
		return sphere.center + G3D::Vector3(sinf(v) * cosf(u), cosf(v), sinf(v) * sinf(u)) * sphere.radius;
	}

	void AdornRbxGfx::sphere(const G3D::Sphere& sphere, const G3D::Color4& solidColor)
	{
		const int rings = 8, segments = 16;
		for (int r = 0; r < rings; ++r)
			for (int s = 0; s < segments; ++s)
			{
				const float v0 = kPi * r / rings, v1 = kPi * (r + 1) / rings;
				const float u0 = 2 * kPi * s / segments, u1 = 2 * kPi * (s + 1) / segments;
				const G3D::Vector3 a = onSphere(sphere, v0, u0), b = onSphere(sphere, v0, u1), c = onSphere(sphere, v1, u1), d = onSphere(sphere, v1, u0);
				worldTriangle(a, b, c, solidColor);
				worldTriangle(a, c, d, solidColor);
			}
	}

	void AdornRbxGfx::explosion(const G3D::Sphere& sphere)
	{
		this->sphere(sphere, G3D::Color4(1.0f, 0.5f, 0.1f, 0.4f));		// 2013 runs a particle system
	}

	void AdornRbxGfx::cylinderAlongX(float radius, float length, const G3D::Color4& solidColor, bool cap)
	{
		const int segments = 12;
		const float x = length * 0.5f;
		for (int s = 0; s < segments; ++s)
		{
			const float a = 2 * kPi * s / segments, b = 2 * kPi * (s + 1) / segments;
			const G3D::Vector3 a0(-x, cosf(a) * radius, sinf(a) * radius), b0(-x, cosf(b) * radius, sinf(b) * radius);
			const G3D::Vector3 a1(x, a0.y, a0.z), b1(x, b0.y, b0.z);
			worldTriangle(a0, b0, b1, solidColor);
			worldTriangle(a0, b1, a1, solidColor);
			if (cap)
			{
				worldTriangle(G3D::Vector3(-x, 0, 0), b0, a0, solidColor);
				worldTriangle(G3D::Vector3(x, 0, 0), a1, b1, solidColor);
			}
		}
	}

	void AdornRbxGfx::ray(const RbxRay& ray, const G3D::Color4& color)
	{
		line3d(ray.origin(), ray.origin() + ray.direction(), color);
	}

	void AdornRbxGfx::lineSegment(const G3D::LineSegment& lineSegment, const G3D::Color4& color, float lineWidth)
	{
		line3d(lineSegment.point(0), lineSegment.point(1), color);
	}

	void AdornRbxGfx::axes(const G3D::Color4& xColor, const G3D::Color4& yColor, const G3D::Color4& zColor, float scale)
	{
		line3d(G3D::Vector3::zero(), G3D::Vector3(scale, 0, 0), xColor);
		line3d(G3D::Vector3::zero(), G3D::Vector3(0, scale, 0), yColor);
		line3d(G3D::Vector3::zero(), G3D::Vector3(0, 0, scale), zColor);
	}

	void AdornRbxGfx::extrusion(I3DLinearFunc* trajectory, int trajectorysegments, I3DLinearFunc* profile, int profilesegments,
		const G3D::Color4& color, bool closeTrajectory, bool closeProfile)
	{
		// 2013 builds these with GfxAdapters/ExtrusionMeshBuilder.cpp, not written yet.
	}

	const RenderCaps* AdornRbxGfx::getRenderCaps() const
	{
		static const RenderCaps caps("Unknown", 0x10000000);
		return &caps;
	}
}
