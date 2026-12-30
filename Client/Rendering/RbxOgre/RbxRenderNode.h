// RBX::RenderNode and RBX::RenderEntity: a culled scene node and the vertex/index batches it draws (RTTI vftables
// 0x00bc3a94, 0x00bc3acc and 0x00bc3a44).
#pragma once

#include "RbxCullableSceneNode.h"

#include <OgreMaterial.h>
#include <OgreRenderable.h>
#include <OgreRenderOperation.h>
#include <OgreVertexIndexData.h>

#include <boost/scoped_ptr.hpp>

#include <map>
#include <string>
#include <utility>
#include <vector>

namespace Ogre
{
	class Camera;
	class RenderQueue;
}

namespace RBX
{
	class RenderNode;

	// SIZE 0x4c
	class RenderEntity : public Ogre::Renderable
	{
	public:
		RenderEntity(RenderNode* node, Ogre::VertexData* vertexData, Ogre::IndexData* indexData,
			const Ogre::MaterialPtr& material, unsigned char queueGroup, unsigned char lodMask);
		~RenderEntity();

		void setActualMaterial(const Ogre::MaterialPtr& value);
		void updateRenderQueue(Ogre::RenderQueue* queue, unsigned short lodIndex);

		/*override*/ const Ogre::MaterialPtr& getMaterial() const;
		/*override*/ Ogre::Technique* getTechnique() const { return 0; }
		/*override*/ void getRenderOperation(Ogre::RenderOperation& op);
		/*override*/ void getWorldTransforms(Ogre::Matrix4* xform) const;
		/*override*/ Ogre::Real getSquaredViewDepth(const Ogre::Camera* camera) const;
		/*override*/ const Ogre::LightList& getLights() const;
		virtual const Ogre::MaterialPtr& getDebugMaterial() const;

		unsigned char getLodMask() const { return lodMask; }

	private:
		RenderNode* node;								// 0x2c
		Ogre::MaterialPtr material;						// 0x30
		boost::scoped_ptr<Ogre::VertexData> vertexData;	// 0x40
		boost::scoped_ptr<Ogre::IndexData> indexData;	// 0x44
		unsigned char queueGroup;						// 0x48
		unsigned char lodMask;							// 0x49
	};

	// SIZE 0x1f8
	class RenderNode : public Ogre::RbxCullableSceneNode
	{
	public:
		RenderNode(Ogre::SceneManager* sceneManager, const std::string& name);
		~RenderNode();

		void addEntity(RenderEntity* entity);
		void removeEntity(RenderEntity* entity);

		virtual void updateRenderQueue(Ogre::Camera* camera, Ogre::RenderQueue* queue, void* bounds, void* debugRenderables,
			void* includeChildren, bool onlyShadowCasters);

		char* getSceneManager2013() const { return sceneManager; }

	private:
		std::vector<RenderEntity*> entities;			// 0x1e8
	};

	// Vertex declarations shared by name.
	class VertexDeclarationManager
	{
	public:
		// The declaration of that name, and whether this call created it.
		std::pair<Ogre::VertexDeclaration*, bool> get(const std::string& name);

	private:
		std::map<std::string, Ogre::VertexDeclaration*> declarations;
	};
}
