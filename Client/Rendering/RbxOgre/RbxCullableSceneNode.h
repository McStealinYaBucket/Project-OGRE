// Ogre::RbxCullableSceneNode: a scene node that lives in the renderer's spatial hash (RTTI vftables 0x00bc7c8c and
// 0x00bc7cc4). Declarations only so far; the node itself is not written yet.
#pragma once

#include "RbxFastCluster.h"

#include <string>

namespace Ogre
{
	// SIZE 0x1e8
	class RbxCullableSceneNode : public RBX::SceneNode2013, public RBX::GfxPart
	{
	public:
		RbxCullableSceneNode(SceneManager* sceneManager, const std::string& name);	// STUDIO 0x005b1970
		~RbxCullableSceneNode();													// STUDIO 0x005b13b0

		void setWorldAABB_unk0x005b2c50(const void* box);
		bool cull_unk0x005b15e0(class Camera* camera, bool onlyShadowCasters);	// true when the node is not drawn

		float viewDistance_unk0x1e0() const { return *reinterpret_cast<const float*>(reinterpret_cast<const char*>(this) + 0x1e0); }

		void setKind_unk0x1dc(int kind) { *reinterpret_cast<int*>(reinterpret_cast<char*>(this) + 0x1dc) = kind; }

	protected:
		// Spatial hash bookkeeping beyond GfxPart's: the node level is at 0x1d0, the kind of node at 0x1dc.
		char m_unk0x1b0[0x1e8 - 0x19c - sizeof(RBX::GfxPart)];
	};
}
