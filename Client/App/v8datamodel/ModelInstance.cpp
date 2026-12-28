/* App/v8datamodel/ModelInstance.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/ModelInstance.h"
#include "decomp.h"

namespace RBX {
	const char* const sModel = "Model";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

namespace RBX {
	// Instance vtable+0x50. Body not written yet.
	// STUB: PLAYER 0x006d1bb0
	// STUB: STUDIO 0x00817360
	void ModelInstance::onDescendantAdded(Instance* instance)
	{
		STUB(0x006d1bb0);
	}

	// CameraSubject vtable+0x18. Body not written yet.
	// STUB: PLAYER 0x006d1be0
	// STUB: STUDIO 0x008173b0
	void ModelInstance::getCameraIgnorePrimitives(std::vector<const Primitive*>& primitives)
	{
		STUB(0x006d1be0);
	}

	// Instance vtable+0x18. Body not written yet.
	// STUB: PLAYER 0x006d1c50
	// STUB: STUDIO 0x00787ba0
	int ModelInstance::getPersistentDataCost() const
	{
		STUB(0x006d1c50);
		return 0;
	}

	// STUB: PLAYER 0x006d2060
	// STUB: STUDIO 0x00817720
	void ModelInstance::legacyTraverseState(const G3D::CoordinateFrame& cf)
	{
		STUB(0x006d2060);
	}

	// STUB: PLAYER 0x006d2120
	// STUB: STUDIO 0x008177e0
	bool ModelInstance::hitTestImpl(const RbxRay& worldRay, G3D::Vector3& worldHitPoint)
	{
		STUB(0x006d2120);
		return false;
	}

	// IAdornable vtable+0x04. Body not written yet.
	// STUB: PLAYER 0x006d21c0
	// STUB: STUDIO 0x00817880
	bool ModelInstance::shouldRender3dAdorn() const
	{
		STUB(0x006d21c0);
		return false;
	}

	// IAdornable vtable+0x20. Body not written yet.
	// STUB: PLAYER 0x006d2210
	// STUB: STUDIO 0x008178d0
	void ModelInstance::render3dAdorn(RBX::Adorn* adorn)
	{
		STUB(0x006d2210);
	}

	// CameraSubject vtable+0x14. Body not written yet.
	// STUB: PLAYER 0x006d2260
	// STUB: STUDIO 0x00817920
	void ModelInstance::onCameraNear(float distance)
	{
		STUB(0x006d2260);
	}

	// Instance vtable+0x54. Body not written yet.
	// STUB: PLAYER 0x006d2490
	// STUB: STUDIO 0x00817af0
	void ModelInstance::onDescendantRemoving(const shared_ptr<Instance>& instance)
	{
		STUB(0x006d2490);
	}

	// IHasLocation vtable+0x00 (vtordisp thunk 0x006d2960 / STUDIO 0x00817ef0). Body not written yet.
	// STUB: PLAYER 0x006d2580
	// STUB: STUDIO 0x00817be0
	G3D::CoordinateFrame ModelInstance::getLocation()
	{
		STUB(0x006d2580);
		return G3D::CoordinateFrame();
	}

	// CameraSubject vtable+0x0c: a virtual call to getLocation through the vbase.
	// STUB: PLAYER 0x006d28d0
	// STUB: STUDIO 0x00787bb0
	G3D::CoordinateFrame ModelInstance::getRenderLocation()
	{
		return getLocation();
	}

	// Instance vtable+0x14. Body not written yet.
	// STUB: PLAYER 0x006d2c60
	// STUB: STUDIO 0x008181c0
	void ModelInstance::setName(const std::string& value)
	{
		STUB(0x006d2c60);
	}

	// Instance vtable+0x58. Body not written yet.
	// STUB: PLAYER 0x006d3640
	// STUB: STUDIO 0x008188c0
	void ModelInstance::onChildAdded(Instance* child)
	{
		STUB(0x006d3640);
	}

	// Instance vtable+0x5c. Body not written yet.
	// STUB: PLAYER 0x006d36d0
	// STUB: STUDIO 0x00818950
	void ModelInstance::onChildRemoving(Instance* child)
	{
		STUB(0x006d36d0);
	}

	// Instance vtable+0x64. Body not written yet.
	// STUB: PLAYER 0x006d3790
	// STUB: STUDIO 0x00818a10
	void ModelInstance::onChildChanged(Instance* instance, const PropertyChanged& event)
	{
		STUB(0x006d3790);
	}

	// STUB: PLAYER 0x006d3bc0
	// STUB: STUDIO 0x00818e40
	Extents ModelInstance::computeExtentsWorld() const
	{
		STUB(0x006d3bc0);
		return Extents();
	}

	// IAdornable vtable+0x28. Body not written yet.
	// STUB: PLAYER 0x006d44c0
	// STUB: STUDIO 0x00819740
	void ModelInstance::render3dSelect(RBX::Adorn* adorn, SelectState selectState)
	{
		STUB(0x006d44c0);
	}

	// CameraSubject vtable+0x10 (calls 0x006d3fd0 on the ModelInstance). Body not written yet.
	// STUB: PLAYER 0x006d4620
	// STUB: STUDIO 0x00787bd0
	G3D::Vector3 ModelInstance::getRenderSize()
	{
		STUB(0x006d4620);
		return G3D::Vector3();
	}

	// IHasPrimaryPart vtable+0x00. Body not written yet.
	// STUB: PLAYER 0x006d48b0
	// STUB: STUDIO 0x00819b40
	PartInstance* ModelInstance::getPrimaryPart()
	{
		STUB(0x006d48b0);
		return NULL;
	}

	// Instance vtable+0x48: the same body as PartInstance::askSetParent, which /OPT:ICF folds with
	// it at PLAYER 0x006de360 (STUDIO 0x007c08d0), so the marker lives on PartInstance's copy.
	bool ModelInstance::askSetParent(const Instance* parent) const
	{
		if (parent == NULL)
			return false;
		return Instance::fastDynamicCast<ModelInstance>(parent) != NULL;
	}

}

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

#include "Util/FastFlags.h"
// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
#include "V8DataModel/PartInstance.h"
namespace RBX {
static Reflection::PropDescriptor<ModelInstance, G3D::CoordinateFrame> desc_ModelInPrimary("ModelInPrimary", "Data", &ModelInstance::getModelInPrimary, &ModelInstance::setModelInPrimary, Reflection::PropertyDescriptor::STREAMING);
static Reflection::RefPropDescriptor<ModelInstance, RBX::PartInstance> desc_primaryPartSetByUserProp("PrimaryPart", "Data", &ModelInstance::getPrimaryPart, &ModelInstance::setPrimaryPartSetByUser);
static Reflection::BoundFuncDesc<ModelInstance, void()> desc_BreakJoints(&ModelInstance::breakJoints, "BreakJoints", Security::None);
static Reflection::BoundFuncDesc<ModelInstance, void()> dep_breakJoints(&ModelInstance::breakJoints_2013, "breakJoints", Security::None, Reflection::Descriptor::Attributes::deprecated(desc_BreakJoints));
static Reflection::BoundFuncDesc<ModelInstance, void()> desc_makeJoints(&ModelInstance::makeJoints, "MakeJoints", Security::None);
static Reflection::BoundFuncDesc<ModelInstance, void()> desc_makeJointsOld(&ModelInstance::makeJoints_2013, "makeJoints", Security::None);
static Reflection::BoundFuncDesc<ModelInstance, G3D::Vector3()> model_getModelSize(&ModelInstance::calculateModelSize, "GetModelSize", Security::None);
static Reflection::BoundFuncDesc<ModelInstance, G3D::CoordinateFrame()> model_getModelCFrame(&ModelInstance::calculateModelCFrame, "GetModelCFrame", Security::None);
static Reflection::BoundFuncDesc<ModelInstance, void(G3D::Vector3)> model_moveFunctionOld(&ModelInstance::moveToPointAndJoin, "move", "location", Security::None);
static Reflection::BoundFuncDesc<ModelInstance, void(G3D::Vector3)> model_moveFunction(&ModelInstance::moveTo, "MoveTo", "location", Security::None);
static Reflection::BoundFuncDesc<ModelInstance, void(G3D::Vector3)> dep_moveFunction(&ModelInstance::moveTo_2013, "moveTo", "location", Security::None, Reflection::Descriptor::Attributes::deprecated(model_moveFunction));
static Reflection::BoundFuncDesc<ModelInstance, void(G3D::Vector3)> model_translateByFunc(&ModelInstance::translateBy, "TranslateBy", "offset", Security::None);
static Reflection::BoundFuncDesc<ModelInstance, void()> model_setIdentityOrientation(&ModelInstance::setIdentityOrientation, "SetIdentityOrientation", Security::None);
static Reflection::BoundFuncDesc<ModelInstance, void()> model_resetOrientationToIdentity(&ModelInstance::resetOrientationToIdentity, "ResetOrientationToIdentity", Security::None);

// STUB: PLAYER 0x006d1ba0
// STUB: STUDIO 0x00817350
G3D::CoordinateFrame ModelInstance::getModelInPrimary() const
{
	STUB(0x817350);
	return G3D::CoordinateFrame();
}

// STUB: PLAYER 0x006d1b70
// STUB: STUDIO 0x00817320
void ModelInstance::setModelInPrimary(G3D::CoordinateFrame value)
{
	STUB(0x817320);
}

// STUB: PLAYER 0x006d47e0
// STUB: STUDIO 0x00819a70
void ModelInstance::setPrimaryPartSetByUser(RBX::PartInstance* value)
{
	STUB(0x819a70);
}

void ModelInstance::breakJoints()
{
	STUB(0x7f000041);
}

void ModelInstance::breakJoints_2013()
{
	STUB(0x7f000042);
}

void ModelInstance::makeJoints()
{
	STUB(0x7f000043);
}

void ModelInstance::makeJoints_2013()
{
	STUB(0x7f000044);
}

// STUB: PLAYER 0x006d3fd0
// STUB: STUDIO 0x00819250
G3D::Vector3 ModelInstance::calculateModelSize()
{
	STUB(0x819250);
	return G3D::Vector3();
}

// STUB: PLAYER 0x006d3e70
// STUB: STUDIO 0x008190f0
G3D::CoordinateFrame ModelInstance::calculateModelCFrame()
{
	STUB(0x8190f0);
	return G3D::CoordinateFrame();
}

void ModelInstance::moveToPointAndJoin(G3D::Vector3 arg1)
{
	STUB(0x7f000045);
}

void ModelInstance::moveTo(G3D::Vector3 arg1)
{
	STUB(0x7f000046);
}

void ModelInstance::moveTo_2013(G3D::Vector3 arg1)
{
	STUB(0x7f000047);
}

// STUB: PLAYER 0x006d3430
// STUB: STUDIO 0x008186b0
void ModelInstance::translateBy(G3D::Vector3 arg1)
{
	STUB(0x8186b0);
}

// STUB: PLAYER 0x006d4110
// STUB: STUDIO 0x00819390
void ModelInstance::setIdentityOrientation()
{
	STUB(0x819390);
}

// STUB: PLAYER 0x006d4070
// STUB: STUDIO 0x008192f0
void ModelInstance::resetOrientationToIdentity()
{
	STUB(0x8192f0);
}
}

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX {


}
