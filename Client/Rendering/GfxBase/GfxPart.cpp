/* GfxBase/GfxPart.cpp -- October 2013, written from the STUDIO bytes 0x006c50e0-0x006c6260. */
#include "GfxBase/GfxPart.h"

#include "V8DataModel/PartInstance.h"
#include "V8DataModel/Workspace.h"
#include "V8DataModel/Humanoid.h"
#include "V8DataModel/Decal.h"
#include "V8DataModel/DataModelMesh.h"
#include "V8DataModel/SpecialMesh.h"
#include "V8DataModel/FileMesh.h"
#include "V8DataModel/Surface.h"
#include "Util/Extents.h"

#include <boost/bind.hpp>

namespace RBX {

	unsigned int computeCookie_unk0x006c5110(PartInstance* part);

	static void updateCookie(PartInstance* part)
	{
		if (part)
			part->setCookie(computeCookie_unk0x006c5110(part));
	}

	// STUB: PLAYER 0x009c8d70
	// STUB: STUDIO 0x006c5110
	unsigned int computeCookie_unk0x006c5110(PartInstance* part)
	{
		unsigned int cookie = 0;

		const copy_on_write_ptr<Instances>& children = part->getChildren();
		if (children)
		{
			for (size_t i = 0; i < children->size(); ++i)
			{
				Instance* child = (*children)[i].get();

				if (Instance::fastDynamicCast<DataModelMesh>(child))
				{
					cookie |= 4;
					cookie &= ~0x18;

					if (SpecialShape* shape = Instance::fastDynamicCast<SpecialShape>(child))
					{
						if (shape->getMeshType() == SpecialShape::FILE_MESH)
							cookie |= 8;
						else if (shape->getMeshType() == SpecialShape::HEAD_MESH)
							cookie |= 0x10;
					}
					else if (Instance::fastDynamicCast<FileMesh>(child))
						cookie |= 8;
				}
				else if (Decal* decal = Instance::fastDynamicCast<Decal>(child))
				{
					if (!decal->getTexture().isNull())
					{
						cookie |= 1;

						if (decal->getFace() == NORM_Z_NEG)
							cookie |= 0x20;
					}
				}
			}
		}

		Instance* parent = part->getParent();
		if (parent && Humanoid::modelIsCharacter(parent) && !Instance::fastDynamicCast<Workspace>(parent))
			cookie |= 2;

		return cookie;
	}









	// FUNCTION: PLAYER 0x009c8ff0
	// FUNCTION: STUDIO 0x006c5390
	GfxBinding::~GfxBinding()
	{
		RBXASSERT(!isBound());
	}

	// STUB: PLAYER 0x009c90d0
	// STUB: STUDIO 0x006c5470
	void GfxBinding::bindProperties(const shared_ptr<RBX::PartInstance>& part)
	{
		updateCookie(part.get());

		connections.push_back(part->combinedSignal.connect(boost::bind(&GfxBinding::onCombinedSignal, this, _1, _2)));

		part->visitChildren(boost::bind(&GfxBinding::onChildAdded, this, _1));
	}

	// FUNCTION: PLAYER 0x009c9230
	// FUNCTION: STUDIO 0x006c55d0
	void GfxBinding::unbind()
	{
		if (partInstance)
			partInstance->setGfxPart(NULL);

		for (unsigned int i = 0; i < connections.size(); ++i)
			connections[i].disconnect();

		connections.clear();
	}

	// FUNCTION: PLAYER 0x009c9200
	// FUNCTION: STUDIO 0x006c55a0
	void GfxBinding::zombify()
	{
		unbind();
		invalidateEntity();
	}

	// FUNCTION: PLAYER 0x009c92f0
	// FUNCTION: STUDIO 0x006c5690
	bool GfxBinding::isBound()
	{
		return !connections.empty();
	}

	// STUB: PLAYER 0x009c9330
	// STUB: STUDIO 0x006c56d0
	void GfxBinding::onChildAdded(const shared_ptr<RBX::Instance>& child)
	{
		if (DataModelMesh* mesh = Instance::fastDynamicCast<DataModelMesh>(child.get()))
		{
			connections.push_back(mesh->propertyChangedSignal.connect(boost::bind(&GfxBinding::onSpecialShapeChangedEx, this)));
			onSpecialShapeChangedEx();
		}
		else if (DecalTexture* texture = Instance::fastDynamicCast<DecalTexture>(child.get()))
		{
			connections.push_back(texture->propertyChangedSignal.connect(boost::bind(&GfxBinding::onTexturePropertyChanged, this, _1)));
			updateCookie(partInstance.get());
			invalidateEntity();
		}
		else if (Decal* decal = Instance::fastDynamicCast<Decal>(child.get()))
		{
			connections.push_back(decal->propertyChangedSignal.connect(boost::bind(&GfxBinding::onDecalPropertyChanged, this, _1)));
			updateCookie(partInstance.get());
			invalidateEntity();
		}
	}

	// STUB: PLAYER 0x009c96a0
	// STUB: STUDIO 0x006c5a40
	void GfxBinding::onChildRemoved(const shared_ptr<RBX::Instance>& child)
	{
		if (Instance::fastDynamicCast<DataModelMesh>(child.get()))
		{
			onSpecialShapeChangedEx();
		}
		else if (Instance::fastDynamicCast<Decal>(child.get()))
		{
			updateCookie(partInstance.get());
			invalidateEntity();
		}
		else if (Instance::fastDynamicCast<DecalTexture>(child.get()))
		{
			updateCookie(partInstance.get());
			invalidateEntity();
		}
	}

	// STUB: PLAYER 0x009c97b0
	// STUB: STUDIO 0x006c5b50
	bool GfxBinding::isInWorkspace(RBX::Instance* part)
	{
		Workspace* workspace = ServiceProvider::find<Workspace>(part);
		return (workspace && part->isDescendantOf(workspace)) ? true : false;
	}

	// FUNCTION: PLAYER 0x009c9820
	// FUNCTION: STUDIO 0x006c5bc0
	void GfxBinding::onAncestorChanged(const shared_ptr<RBX::Instance>& ancestor)
	{
		if (partInstance && !isInWorkspace(partInstance.get()))
		{
			zombify();
		}
		else
		{
			updateCookie(partInstance.get());
			invalidateEntity();
		}
	}

	// FUNCTION: PLAYER 0x009c9890
	// FUNCTION: STUDIO 0x006c5c30
	void GfxBinding::onSpecialShapeChangedEx()
	{
		updateCookie(partInstance.get());
		onSpecialShapeChanged();
	}

	// STUB: PLAYER 0x009c98c0
	// STUB: STUDIO 0x006c5c60
	void GfxBinding::onPropertyChanged(const RBX::Reflection::PropertyDescriptor* descriptor)
	{
		if (*descriptor == PartInstance::prop_CFrame)
			onCoordinateFrameChanged();
		else if (*descriptor == PartInstance::prop_Anchored)
			;
		else if (*descriptor == PartInstance::prop_Size)
			onSizeChanged();
		else if (*descriptor == PartInstance::prop_Transparency
			|| descriptor->name.toString() == "LocalTransparencyModifier")
			onTransparencyChanged();
		else if (*descriptor == PartInstance::prop_renderMaterial
			|| *descriptor == PartInstance::prop_Reflectance
			// "shape", "style" and both "sides" descriptors are file statics of their classes' files.
			|| descriptor->name.toString() == "shape"
			|| descriptor->name.toString() == "style"
			|| descriptor->name.toString() == "sides"
			|| Surface::isSurfaceDescriptor(*descriptor)
			|| *descriptor == PartInstance::prop_Color)
			invalidateEntity();
	}

	// 2013 compares descriptor addresses. Decal's, FaceInstance's and DecalTexture's descriptors are file statics in
	// this tree, so these compare names.
	// STUB: PLAYER 0x009c9a80
	// STUB: STUDIO 0x006c5e20
	void GfxBinding::onTexturePropertyChanged(const RBX::Reflection::PropertyDescriptor* descriptor)
	{
		if (descriptor->name.toString() == "Face")
		{
			updateCookie(partInstance.get());
			invalidateEntity();
		}
		else if (descriptor->name.toString() == "Texture")
		{
			updateCookie(partInstance.get());
			invalidateEntity();
		}
		else if (descriptor->name.toString() == "Specular")
			invalidateEntity();
		else if (descriptor->name.toString() == "Shiny")
			invalidateEntity();
		else if (descriptor->name.toString() == "StudsPerTileU")
			invalidateEntity();
		else if (descriptor->name.toString() == "StudsPerTileV")
			invalidateEntity();
		else if (descriptor->name.toString() == "Transparency")
			invalidateEntity();
	}

	// STUB: PLAYER 0x009c9bb0
	// STUB: STUDIO 0x006c5f50
	void GfxBinding::onDecalPropertyChanged(const RBX::Reflection::PropertyDescriptor* descriptor)
	{
		if (descriptor->name.toString() == "Face")
		{
			updateCookie(partInstance.get());
			invalidateEntity();
		}
		else if (descriptor->name.toString() == "Texture")
		{
			updateCookie(partInstance.get());
			invalidateEntity();
		}
		else if (descriptor->name.toString() == "Specular")
			invalidateEntity();
		else if (descriptor->name.toString() == "Shiny")
			invalidateEntity();
		else if (descriptor->name.toString() == "Transparency")
			invalidateEntity();
	}

	// FUNCTION: PLAYER 0x009c9c90
	// FUNCTION: STUDIO 0x006c6030
	void GfxBinding::onCombinedSignal(Instance::CombinedSignalType type, const Instance::ICombinedSignalData* data)
	{
		switch (type)
		{
		case Instance::OUTFIT_CHANGED:
			onOutfitChanged();
			break;
		case Instance::HUMANOID_CHANGED:
			onHumanoidChanged();
			break;
		case Instance::CHILD_ADDED:
			onChildAdded(static_cast<const Instance::ChildAddedSignalData*>(data)->child);
			break;
		case Instance::CHILD_REMOVED:
			onChildRemoved(static_cast<const Instance::ChildRemovedSignalData*>(data)->child);
			break;
		case Instance::ANCESTRY_CHANGED:
			onAncestorChanged(static_cast<const Instance::AncestryChangedSignalData*>(data)->child);
			break;
		case Instance::PROPERTY_CHANGED:
			onPropertyChanged(static_cast<const Instance::PropertyChangedSignalData*>(data)->propertyDescriptor);
			break;
		}
	}

	// FUNCTION: STUDIO 0x006c60d0
	void GfxBinding::onOutfitChanged()
	{
		invalidateEntity();
	}

	// FUNCTION: STUDIO 0x006c60f0
	void GfxBinding::onHumanoidChanged()
	{
		updateCookie(partInstance.get());
		invalidateEntity();
	}

	// FUNCTION: STUDIO 0x006c6120
	void GfxBinding::cleanupStaleConnections()
	{
		for (size_t i = connections.size(); i != 0; --i)
		{
			if (!connections[i - 1].connected())
				connections.erase(connections.begin() + (i - 1));
		}
	}

	// FUNCTION: PLAYER 0x009c9e20
	// FUNCTION: STUDIO 0x006c61c0
	void GfxAttachment::unbind()
	{
		for (unsigned int i = 0; i < connections.size(); ++i)
			connections[i].disconnect();

		connections.clear();
	}

	// STUB: PLAYER 0x004ed0d0
	// STUB: STUDIO 0x0057cb00
	Extents GfxPart::getFastFuzzyExtents()
	{
		RBXASSERT(false);
		return Extents(Vector3::maxFinite(), -Vector3::maxFinite());
	}

}
