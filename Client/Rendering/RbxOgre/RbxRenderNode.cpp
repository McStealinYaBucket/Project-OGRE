// RBX::RenderEntity, RBX::RenderNode and RBX::VertexDeclarationManager (STUDIO 0x00589930..0x0058a500).
#include "RbxLightGrid.h"
#include "Util/Extents.h"
#include <OgreAxisAlignedBox.h>
#include "RbxRenderNode.h"

#include "rbx/Debug.h"

#include <OgreCamera.h>
#include <OgreHardwareBufferManager.h>
#include <OgreRenderQueue.h>
#include <OgreRenderQueueSortingGrouping.h>
#include <OgreSceneManager.h>
#include <OgreSceneNode.h>
#include <OgreTechnique.h>

#include <algorithm>

namespace RBX
{
	// What RenderNode and RenderEntity read from the 2013 scene manager.
	struct RenderSettings2013
	{
		char m_unk0x00[0x3a];
		bool drawDebugMaterials;					// 0x3a
	};
	struct VisualEngineRenderView
	{
		char m_unk0x00[0x74];
		RenderSettings2013* settings;				// 0x74
	};
	struct FrameRateManager2013
	{
		float getDetailDistance_unk0x006c3b20();
	};


	static Ogre::SceneNode* ogreNode(const RenderNode* node)
	{
		return reinterpret_cast<Ogre::SceneNode*>(static_cast<RBX::SceneNode2013*>(const_cast<RenderNode*>(node)));
	}

	// STUB: STUDIO 0x00589930
	void RenderEntity::updateRenderQueue(Ogre::RenderQueue* queue, unsigned short lodIndex)
	{
		VisualEngineRenderView* visualEngine = *reinterpret_cast<VisualEngineRenderView**>(node->getSceneManager2013() + 0x4740);
		const Ogre::MaterialPtr& current = visualEngine->settings->drawDebugMaterials ? getDebugMaterial() : material;

		current->touch();

		if (Ogre::Technique* technique = current->getBestTechnique(lodIndex, this))
			queue->getQueueGroup(queueGroup)->addRenderable(this, technique, 100);
	}

	// STUB: STUDIO 0x005899a0
	void RenderEntity::setActualMaterial(const Ogre::MaterialPtr& value)
	{
		RBXASSERT(!value.isNull());

		material = value;
	}

	// FUNCTION: STUDIO 0x00589a00
	const Ogre::MaterialPtr& RenderEntity::getDebugMaterial() const
	{
		return material;
	}

	// FUNCTION: STUDIO 0x00589a10
	void RenderEntity::getWorldTransforms(Ogre::Matrix4* xform) const
	{
		*xform = ogreNode(node)->_getFullTransform();
	}

	// FUNCTION: STUDIO 0x00589a40
	Ogre::Real RenderEntity::getSquaredViewDepth(const Ogre::Camera* camera) const
	{
		const Ogre::Vector3& cameraPosition = camera->getDerivedPosition();
		return (ogreNode(node)->_getDerivedPosition() - cameraPosition).squaredLength();
	}

	// FUNCTION: STUDIO 0x00589a80
	const Ogre::LightList& RenderEntity::getLights() const
	{
		return reinterpret_cast<Ogre::SceneManager*>(node->getSceneManager2013())->_getLightsAffectingFrustum();
	}

	// STUB: STUDIO 0x00589ad0
	const Ogre::MaterialPtr& RenderEntity::getMaterial() const
	{
		static Ogre::MaterialPtr nullMaterial;
		return nullMaterial;
	}

	// FUNCTION: STUDIO 0x00589b30
	void RenderEntity::getRenderOperation(Ogre::RenderOperation& op)
	{
		op.useIndexes = indexData.get() != 0;
		op.indexData = indexData.get();
		op.operationType = Ogre::RenderOperation::OT_TRIANGLE_LIST;
		op.vertexData = vertexData.get();
	}

	// STUB: STUDIO 0x00589b60
	void RenderNode::updateRenderQueue(Ogre::Camera* camera, Ogre::RenderQueue* queue, void* bounds, void* debugRenderables,
		void* includeChildren, bool onlyShadowCasters)
	{
		if (cull_unk0x005b15e0(camera, onlyShadowCasters))
			return;

		float distance = viewDistance_unk0x1e0();
		FrameRateManager2013* frameRateManager = reinterpret_cast<FrameRateManager2013*>(getSceneManager2013() + 0x4630);
		unsigned short lodIndex = distance >= frameRateManager->getDetailDistance_unk0x006c3b20() ? 1 : 0;
		unsigned int lodBit = 1 << lodIndex;

		for (size_t i = 0; i < entities.size(); ++i)
		{
			if (entities[i]->getLodMask() & lodBit)
				entities[i]->updateRenderQueue(queue, lodIndex);
		}

		if (reinterpret_cast<Ogre::SceneManager*>(getSceneManager2013())->getShowBoundingBoxes())
			ogreNode(this)->_addBoundingBoxToQueue(queue);
	}

	// STUB: STUDIO 0x00589c50
	RenderEntity::RenderEntity(RenderNode* node, Ogre::VertexData* vertexData, Ogre::IndexData* indexData,
		const Ogre::MaterialPtr& material, unsigned char queueGroup, unsigned char lodMask)
		: node(node)
		, material(material)
		, vertexData(vertexData)
		, indexData(indexData)
		, queueGroup(queueGroup)
		, lodMask(lodMask)
	{
		RBXASSERT(vertexData && indexData && !material.isNull());
	}

	// FUNCTION: STUDIO 0x00589d20
	RenderEntity::~RenderEntity()
	{
	}

	// FUNCTION: STUDIO 0x00589de0
	RenderNode::RenderNode(Ogre::SceneManager* sceneManager, const std::string& name)
		: Ogre::RbxCullableSceneNode(sceneManager, name)
	{
	}

	// STUB: STUDIO 0x00589e50
	RenderNode::~RenderNode()
	{
		RBXASSERT(ogreNode(this)->Ogre::SceneNode::numAttachedObjects() == 0);

		for (size_t i = 0; i < entities.size(); ++i)
			delete entities[i];

		if (ogreNode(this)->Ogre::Node::getParent())
			ogreNode(this)->Ogre::Node::getParent()->removeChild(ogreNode(this));
	}

	// STUB: STUDIO 0x00589f80
	void RenderNode::removeEntity(RenderEntity* entity)
	{
		std::vector<RenderEntity*>::iterator it = std::find(entities.begin(), entities.end(), entity);
		RBXASSERT(it != entities.end());

		entities.erase(it);
	}

	// STUB: STUDIO 0x0058a070
	void RenderNode::addEntity(RenderEntity* entity)
	{
		RBXASSERT(entity);

		entities.push_back(entity);
	}

	// FUNCTION: STUDIO 0x0058a4c0
	std::pair<Ogre::VertexDeclaration*, bool> VertexDeclarationManager::get(const std::string& name)
	{
		Ogre::VertexDeclaration*& declaration = declarations[name];
		if (declaration)
			return std::make_pair(declaration, false);

		declaration = Ogre::HardwareBufferManager::getSingleton().createVertexDeclaration();
		return std::make_pair(declaration, true);
	}
}

namespace Ogre
{
	// STUB: STUDIO 0x005b1970
	RbxCullableSceneNode::RbxCullableSceneNode(SceneManager* manager, const std::string& name)
	{
		// 2013 passes both on to Ogre::SceneNode; SceneNode2013 only keeps the manager.
		sceneManager = reinterpret_cast<char*>(manager);

		char* self = reinterpret_cast<char*>(this);
		*reinterpret_cast<int*>(self + 0x1d8) = 1;
		*reinterpret_cast<int*>(self + 0x1dc) = 1;
		*reinterpret_cast<float*>(self + 0x1e0) = 0.0f;
		*reinterpret_cast<int*>(self + 0x1e4) = 3;
	}

	RbxCullableSceneNode::~RbxCullableSceneNode()
	{
	}

	// STUB: STUDIO 0x005b2c50
	void RbxCullableSceneNode::setWorldAABB_unk0x005b2c50(const void* box)
	{
		const AxisAlignedBox& bounds = *static_cast<const AxisAlignedBox*>(box);
		char* visualEngine = *reinterpret_cast<char**>(sceneManager + 0x4740);
		if (bounds.isFinite())
		{
			const Vector3& low = bounds.getMinimum();
			const Vector3& high = bounds.getMaximum();
			const RBX::Extents extents(G3D::Vector3(low.x, low.y, low.z), G3D::Vector3(high.x, high.y, high.z));

			// The updater's part of it (STUDIO 0x00543a10).
			char* updater = reinterpret_cast<char*>(
				reinterpret_cast<RBX::VisualEngine2013*>(visualEngine)->getSceneUpdater());
			char* updaterEngine = *reinterpret_cast<char**>(updater + 0x1c8);
			if (RBX::LightGrid* lightGrid = *reinterpret_cast<RBX::LightGrid**>(updaterEngine + 0x70))
			{
				bool& lightGridStarted = *reinterpret_cast<bool*>(updater + 0x210);
				if (!lightGridStarted)
				{
					lightGridStarted = true;
					lightGrid->invalidateAll(0x40);
				}
				lightGrid->invalidateExtents(extents, 4);
			}
		}
	}

	// The 2013 body (STUDIO 0x005b15e0) asks the FrameRateManager at the scene manager's +0x4630, through functions not
	// written yet. Until then every node is drawn.
	bool RbxCullableSceneNode::cull_unk0x005b15e0(Camera* camera, bool onlyShadowCasters)
	{
		return false;
	}
}
