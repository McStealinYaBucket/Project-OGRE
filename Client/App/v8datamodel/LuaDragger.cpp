/* App/v8datamodel/LuaDragger.cpp -- October 2013 STUB. */

#include "stdafx.h"

#include "V8DataModel/LuaDragger.h"

namespace RBX {
	const char* const sLuaDragger = "Dragger";
	LuaDragger::LuaDragger() {}
}

#include "decomp.h"
// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
#include "V8Tree/Instance.h"
namespace RBX {
static Reflection::BoundFuncDesc<LuaDragger, void(boost::shared_ptr<RBX::Instance>, G3D::Vector3, boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const>)> func_MouseDown(&LuaDragger::mouseDownPublic, "MouseDown", "mousePart", "pointOnMousePart", "parts", Security::None);
static Reflection::BoundFuncDesc<LuaDragger, void(RBX::RbxRay)> func_MouseMove(&LuaDragger::mouseMove, "MouseMove", "mouseRay", Security::None);
static Reflection::BoundFuncDesc<LuaDragger, void()> func_MouseUp(&LuaDragger::mouseUp, "MouseUp", Security::None);
static Reflection::BoundFuncDesc<LuaDragger, void(G3D::Vector3::Axis)> func_AxisRotate(&LuaDragger::axisRotate, "AxisRotate", "axis", (G3D::Vector3::Axis)0, Security::None);

// STUB: PLAYER 0x009501a0
// STUB: STUDIO 0x0097e430
void LuaDragger::mouseDownPublic(boost::shared_ptr<RBX::Instance> arg1, G3D::Vector3 arg2, boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const> arg3)
{
	STUB(0x97e430);
}

// STUB: PLAYER 0x0094fd90
// STUB: STUDIO 0x0097e020
void LuaDragger::mouseMove(RBX::RbxRay arg1)
{
	STUB(0x97e020);
}

// STUB: PLAYER 0x0094feb0
// STUB: STUDIO 0x0097e140
void LuaDragger::mouseUp()
{
	STUB(0x97e140);
}

// STUB: PLAYER 0x0094f790
// STUB: STUDIO 0x0097da20
void LuaDragger::axisRotate(G3D::Vector3::Axis axis)
{
	STUB(0x97da20);
}
}

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX {



}
