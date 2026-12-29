#include "RbxSceneUpdater.h"
#include "RbxGraphics.h"

#include "V8DataModel/Camera.h"
#include "V8DataModel/DataModel.h"
#include "V8DataModel/Lighting.h"
#include "V8DataModel/PartInstance.h"
#include "V8DataModel/Workspace.h"

#include <OgreManualObject.h>
#include <math.h>
#include <stdio.h>

namespace Ogre
{
	enum Shape { SHAPE_BLOCK, SHAPE_BALL, SHAPE_CYLINDER, SHAPE_WEDGE, SHAPE_COUNT };
	static const char* const kShapeMesh[SHAPE_COUNT] = { "rbxBlock", "rbxBall", "rbxCylinder", "rbxWedge" };
	static const float kPi = 3.14159265f;

	static int shapeFromPart(RBX::PartInstance* part)
	{
		switch (part->getPartType())
		{
		case RBX::BALL_PART:		return SHAPE_BALL;
		case RBX::CYLINDER_PART:	return SHAPE_CYLINDER;
		case RBX::WEDGE_PART:		return SHAPE_WEDGE;
		default:					return SHAPE_BLOCK;
		}
	}

	static void quad(ManualObject* o, unsigned int& base, const Vector3& a, const Vector3& b, const Vector3& c, const Vector3& d)
	{
		Vector3 normal = (b - a).crossProduct(c - a);
		normal.normalise();
		const Vector3 corners[4] = { a, b, c, d };
		for (int i = 0; i < 4; ++i)
		{
			o->position(corners[i]);
			o->normal(normal);
		}
		o->quad(base, base + 1, base + 2, base + 3);
		base += 4;
	}

	static void triangle(ManualObject* o, unsigned int& base, const Vector3& a, const Vector3& b, const Vector3& c)
	{
		Vector3 normal = (b - a).crossProduct(c - a);
		normal.normalise();
		const Vector3 corners[3] = { a, b, c };
		for (int i = 0; i < 3; ++i)
		{
			o->position(corners[i]);
			o->normal(normal);
		}
		o->triangle(base, base + 1, base + 2);
		base += 3;
	}

	// One stud a side, centred. The node scales it to the part.
	static void buildShape(ManualObject* o, int shape)
	{
		const float h = 0.5f;
		unsigned int base = 0;
		switch (shape)
		{
		case SHAPE_BLOCK:
			quad(o, base, Vector3(h, -h, h), Vector3(h, -h, -h), Vector3(h, h, -h), Vector3(h, h, h));
			quad(o, base, Vector3(-h, -h, -h), Vector3(-h, -h, h), Vector3(-h, h, h), Vector3(-h, h, -h));
			quad(o, base, Vector3(-h, h, h), Vector3(h, h, h), Vector3(h, h, -h), Vector3(-h, h, -h));
			quad(o, base, Vector3(-h, -h, -h), Vector3(h, -h, -h), Vector3(h, -h, h), Vector3(-h, -h, h));
			quad(o, base, Vector3(-h, -h, h), Vector3(h, -h, h), Vector3(h, h, h), Vector3(-h, h, h));
			quad(o, base, Vector3(h, -h, -h), Vector3(-h, -h, -h), Vector3(-h, h, -h), Vector3(h, h, -h));
			break;
		case SHAPE_WEDGE:	// slopes up from the front (-Z) to the back
			quad(o, base, Vector3(-h, -h, -h), Vector3(h, -h, -h), Vector3(h, -h, h), Vector3(-h, -h, h));
			quad(o, base, Vector3(-h, -h, h), Vector3(h, -h, h), Vector3(h, h, h), Vector3(-h, h, h));
			quad(o, base, Vector3(h, -h, -h), Vector3(-h, -h, -h), Vector3(-h, h, h), Vector3(h, h, h));
			triangle(o, base, Vector3(h, -h, h), Vector3(h, -h, -h), Vector3(h, h, h));
			triangle(o, base, Vector3(-h, -h, -h), Vector3(-h, -h, h), Vector3(-h, h, h));
			break;
		case SHAPE_BALL:
			{
				const int rings = 12, segments = 24;
				for (int r = 0; r <= rings; ++r)
					for (int s = 0; s <= segments; ++s)
					{
						const float v = kPi * r / rings, u = 2 * kPi * s / segments;
						const Vector3 n(sinf(v) * cosf(u), cosf(v), sinf(v) * sinf(u));
						o->position(n * h);
						o->normal(n);
					}
				for (int r = 0; r < rings; ++r)
					for (int s = 0; s < segments; ++s)
					{
						const unsigned int i = r * (segments + 1) + s, j = i + segments + 1;
						o->triangle(i, i + 1, j);
						o->triangle(i + 1, j + 1, j);
					}
			}
			break;
		case SHAPE_CYLINDER:	// along X
			{
				const int segments = 24;
				for (int s = 0; s < segments; ++s)
				{
					const float a = 2 * kPi * s / segments, b = 2 * kPi * (s + 1) / segments;
					const Vector3 na(0, cosf(a), sinf(a)), nb(0, cosf(b), sinf(b)), x(h, 0, 0);
					const Vector3 corners[4] = { na * h - x, nb * h - x, nb * h + x, na * h + x };
					const Vector3 normals[4] = { na, nb, nb, na };
					for (int i = 0; i < 4; ++i)
					{
						o->position(corners[i]);
						o->normal(normals[i]);
					}
					o->quad(base, base + 1, base + 2, base + 3);
					base += 4;
					triangle(o, base, x, na * h + x, nb * h + x);
					triangle(o, base, -x, nb * h - x, na * h - x);
				}
			}
			break;
		}
	}

	static void createShapeMeshes(SceneManager* sceneManager)
	{
		if (MeshManager::getSingleton().resourceExists(kShapeMesh[0]))
			return;
		for (int shape = 0; shape < SHAPE_COUNT; ++shape)
		{
			ManualObject* o = sceneManager->createManualObject(String(kShapeMesh[shape]) + "Source");
			o->begin("BaseWhite", RenderOperation::OT_TRIANGLE_LIST);
			buildShape(o, shape);
			o->end();
			o->convertToMesh(kShapeMesh[shape]);
			sceneManager->destroyManualObject(o);
		}
	}

	static String materialForColor(unsigned int rgba)
	{
		char name[24];
		_snprintf(name, sizeof(name), "rbxPart%08x", rgba);
		if (!MaterialManager::getSingleton().resourceExists(name))
		{
			const ColourValue color(((rgba >> 24) & 0xff) / 255.0f, ((rgba >> 16) & 0xff) / 255.0f, ((rgba >> 8) & 0xff) / 255.0f, (rgba & 0xff) / 255.0f);
			MaterialPtr material = MaterialManager::getSingleton().create(name, ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME);
			material->setAmbient(color);
			material->setDiffuse(color);
			if (color.a < 1.0f)
			{
				material->setSceneBlending(SBT_TRANSPARENT_ALPHA);
				material->setDepthWriteEnabled(false);
			}
		}
		return name;
	}

	static unsigned int toByte(float value)
	{
		return static_cast<unsigned int>(std::min(std::max(value, 0.0f), 1.0f) * 255.0f + 0.5f);
	}

	static Quaternion toOgre(const G3D::Matrix3& m)
	{
		return Quaternion(Matrix3(m[0][0], m[0][1], m[0][2], m[1][0], m[1][1], m[1][2], m[2][0], m[2][1], m[2][2]));
	}

	RbxSceneUpdater::RbxSceneUpdater(VisualEngine* visualEngine, RBX::DataModel* dataModel)
		: mVisualEngine(visualEngine)
		, mDataModel(dataModel)
		, mSceneManager(visualEngine->getSceneManager())
		, mSun(NULL)
		, mFrame(0)
		, mEntityCount(0)
	{
		createShapeMeshes(mSceneManager);
		mSun = mSceneManager->createLight("rbxlight0");
		mSun->setType(Light::LT_DIRECTIONAL);
	}

	RbxSceneUpdater::~RbxSceneUpdater()
	{
		for (PartMap::iterator it = mParts.begin(); it != mParts.end(); ++it)
			destroyEntity(it->second);
		mSceneManager->destroyLight(mSun);
	}

	void RbxSceneUpdater::update()
	{
		if (!mDataModel || !mDataModel->getWorkspace())
			return;

		++mFrame;
		updateCamera();
		updateLighting();
		visit(mDataModel->getWorkspace());

		if (mFrame == 100 || mFrame == 400) {	//DBG
			char b[600]; const RBX::Camera* c = mDataModel->getWorkspace()->getConstCamera(); const G3D::CoordinateFrame& f = c->getCameraCoordinateFrame(); const G3D::Vector3 l = f.lookVector();	//DBG
			_snprintf(b, 600, "DBG frame %d parts %d children %d cam %f %f %f look %f %f %f fov %f", mFrame, (int)mParts.size(), (int)mDataModel->getWorkspace()->numChildren(), f.translation.x, f.translation.y, f.translation.z, l.x, l.y, l.z, c->getFieldOfView()); LogManager::getSingleton().logMessage(b);	//DBG
			for (PartMap::iterator it = mParts.begin(); it != mParts.end(); ++it) { G3D::Vector3 z = it->first->getPartSizeXml(); Vector3 q = it->second.node->getPosition(); _snprintf(b, 600, "DBG part shape %d color %08x size %f %f %f pos %f %f %f type %d", it->second.shape, it->second.color, z.x, z.y, z.z, q.x, q.y, q.z, (int)it->first->getPartType()); LogManager::getSingleton().logMessage(b); }	//DBG
			for (size_t i = 0; i < mDataModel->getWorkspace()->numChildren(); ++i) { RBX::Instance* k = mDataModel->getWorkspace()->getChild(i); _snprintf(b, 600, "DBG child %s %s", k->getName().c_str(), k->getClassName().c_str()); LogManager::getSingleton().logMessage(b); }	//DBG
		}	//DBG
		for (PartMap::iterator it = mParts.begin(); it != mParts.end();)
		{
			if (it->second.frame != mFrame)
			{
				destroyEntity(it->second);
				mParts.erase(it++);
			}
			else
				++it;
		}
	}

	void RbxSceneUpdater::updateCamera()
	{
		const RBX::Camera* source = mDataModel->getWorkspace()->getConstCamera();
		if (!source)
			return;

		const G3D::CoordinateFrame& frame = source->getCameraCoordinateFrame();
		Camera* camera = mVisualEngine->getCamera();
		camera->setPosition(frame.translation.x, frame.translation.y, frame.translation.z);
		camera->setOrientation(toOgre(frame.rotation));
		camera->setFOVy(Radian(source->getFieldOfView()));
	}

	void RbxSceneUpdater::updateLighting()
	{
		RBX::Lighting* lighting = RBX::ServiceProvider::find<RBX::Lighting>(mDataModel);
		if (!lighting)
			return;

		const G3D::LightingParameters& sky = lighting->getSkyParameters();
		G3D::Vector3 toSun = sky.lightDirection;
		if (toSun.squaredMagnitude() < 0.01f)
			toSun = G3D::Vector3(0.4f, 1.0f, 0.6f);
		mSun->setDirection(-toSun.x, -toSun.y, -toSun.z);
		mSun->setDiffuseColour(0.7f, 0.7f, 0.7f);
		mSun->setSpecularColour(ColourValue::Black);

		const G3D::Color3 ambient = lighting->getGlobalAmbient().max(lighting->getGlobalOutdoorAmbient());
		mSceneManager->setAmbientLight(ColourValue(ambient.r, ambient.g, ambient.b));
		mVisualEngine->getViewport()->setBackgroundColour(ColourValue(0.53f, 0.70f, 0.92f));
	}

	void RbxSceneUpdater::visit(RBX::Instance* instance)
	{
		for (size_t i = 0; i < instance->numChildren(); ++i)
		{
			RBX::Instance* child = instance->getChild(i);
			if (RBX::PartInstance* part = RBX::Instance::fastDynamicCast<RBX::PartInstance>(child))
				updatePart(part);
			visit(child);
		}
	}

	void RbxSceneUpdater::updatePart(RBX::PartInstance* part)
	{
		const float alpha = part->alpha();
		if (alpha <= 0.0f || part->getPartType() == RBX::MEGACLUSTER_PART)
			return;		// not marked as seen, so an entity it had goes

		PartMap::iterator it = mParts.find(part);
		if (it == mParts.end())
		{
			PartEntry fresh = { NULL, NULL, -1, 0, 0 };
			it = mParts.insert(std::make_pair(part, fresh)).first;
		}
		PartEntry& entry = it->second;
		entry.frame = mFrame;

		const int shape = shapeFromPart(part);
		if (entry.shape != shape)
			createEntity(entry, shape);

		const G3D::Color3 color = part->getColor3();
		const unsigned int rgba = (toByte(color.r) << 24) | (toByte(color.g) << 16) | (toByte(color.b) << 8) | toByte(alpha);
		if (entry.color != rgba)
		{
			entry.color = rgba;
			entry.entity->setMaterialName(materialForColor(rgba), ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME);
		}

		const G3D::CoordinateFrame frame = part->calcRenderingCoordinateFrame();
		const G3D::Vector3 size = part->getPartSizeXml();
		entry.node->setPosition(frame.translation.x, frame.translation.y, frame.translation.z);
		entry.node->setOrientation(toOgre(frame.rotation));
		entry.node->setScale(size.x, size.y, size.z);
	}

	void RbxSceneUpdater::createEntity(PartEntry& entry, int shape)
	{
		destroyEntity(entry);
		entry.entity = mSceneManager->createEntity("rbxPart" + StringConverter::toString(++mEntityCount), kShapeMesh[shape]);
		entry.node = mSceneManager->getRootSceneNode()->createChildSceneNode();
		entry.node->attachObject(entry.entity);
		entry.shape = shape;
		entry.color = 0;
	}

	void RbxSceneUpdater::destroyEntity(PartEntry& entry)
	{
		if (!entry.node)
			return;
		entry.node->detachAllObjects();
		mSceneManager->destroyEntity(entry.entity);
		mSceneManager->destroySceneNode(entry.node);
		entry.node = NULL;
		entry.entity = NULL;
		entry.shape = -1;
	}
}
