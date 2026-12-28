/* App/v8datamodel/Feature.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/Feature.h"

namespace RBX {
	const char* const sFeature = "Feature";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

// EnumDesc<T> ctors, 2013 bytes (registration order, values and legacy names); they sit
// at the end of the file so no 2013 assert line above them moves.
#include "reflection/enumconverter.h"

namespace RBX {
namespace Reflection {

// FUNCTION: PLAYER 0x0091d370
// FUNCTION: STUDIO 0x00943ac0
template<>
EnumDesc<Feature::TopBottom>::EnumDesc()
	: EnumDescriptor("TopBottom", typeid(Feature::TopBottom))
{
	addPair(Feature::TOP, "Top");
	addPair(Feature::CENTER_TB, "Center");
	addPair(Feature::BOTTOM, "Bottom");
}

template<>
const Type& Type::getSingleton<Feature::TopBottom>()
{
	return EnumDesc<Feature::TopBottom>::singleton();
}

template<> EnumRegistrar<Feature::TopBottom> EnumRegistrar<Feature::TopBottom>::registrar(0);
template<> TypeRegistrar<Feature::TopBottom> TypeRegistrar<Feature::TopBottom>::registrar(0);

// FUNCTION: PLAYER 0x0091d490
// FUNCTION: STUDIO 0x00943be0
template<>
EnumDesc<Feature::LeftRight>::EnumDesc()
	: EnumDescriptor("LeftRight", typeid(Feature::LeftRight))
{
	addPair(Feature::LEFT, "Left");
	addPair(Feature::CENTER_LR, "Center");
	addPair(Feature::RIGHT, "Right");
}

template<>
const Type& Type::getSingleton<Feature::LeftRight>()
{
	return EnumDesc<Feature::LeftRight>::singleton();
}

template<> EnumRegistrar<Feature::LeftRight> EnumRegistrar<Feature::LeftRight>::registrar(0);
template<> TypeRegistrar<Feature::LeftRight> TypeRegistrar<Feature::LeftRight>::registrar(0);

// FUNCTION: PLAYER 0x0091d5b0
// FUNCTION: STUDIO 0x00943d00
template<>
EnumDesc<Feature::InOut>::EnumDesc()
	: EnumDescriptor("InOut", typeid(Feature::InOut))
{
	addPair(Feature::EDGE, "Edge");
	addPair(Feature::INSET, "Inset");
	addPair(Feature::CENTER_IO, "Center");
}

template<>
const Type& Type::getSingleton<Feature::InOut>()
{
	return EnumDesc<Feature::InOut>::singleton();
}

template<> EnumRegistrar<Feature::InOut> EnumRegistrar<Feature::InOut>::registrar(0);
template<> TypeRegistrar<Feature::InOut> TypeRegistrar<Feature::InOut>::registrar(0);

} // namespace Reflection
} // namespace RBX

#include "decomp.h"
// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::EnumPropDescriptor<Feature, RBX::NormalId> prop_FaceId("FaceId", "Data", &Feature::getFaceId, &Feature::setFaceId);
static Reflection::EnumPropDescriptor<Feature, RBX::Feature::TopBottom> prop_TopBottom("TopBottom", "Data", &Feature::getTopBottom, &Feature::setTopBottom);
static Reflection::EnumPropDescriptor<Feature, RBX::Feature::LeftRight> prop_LeftRight("LeftRight", "Data", &Feature::getLeftRight, &Feature::setLeftRight);
static Reflection::EnumPropDescriptor<Feature, RBX::Feature::InOut> prop_InOut("InOut", "Data", &Feature::getInOut, &Feature::setInOut);

RBX::NormalId Feature::getFaceId() const
{
	STUB(0x7f00003c);
	return RBX::NormalId();
}

// STUB: PLAYER 0x0091c6b0
// STUB: STUDIO 0x00942b00
void Feature::setFaceId(RBX::NormalId value)
{
	STUB(0x942b00);
}

// STUB: PLAYER 0x0091c6a0
// STUB: STUDIO 0x00942ae0
RBX::Feature::TopBottom Feature::getTopBottom() const
{
	STUB(0x942ae0);
	return RBX::Feature::TopBottom();
}

// STUB: PLAYER 0x0091c6d0
// STUB: STUDIO 0x00942b20
void Feature::setTopBottom(RBX::Feature::TopBottom value)
{
	STUB(0x942b20);
}

// STUB: PLAYER 0x0051c4a0
// STUB: STUDIO 0x00942af0
RBX::Feature::LeftRight Feature::getLeftRight() const
{
	STUB(0x942af0);
	return RBX::Feature::LeftRight();
}

// STUB: PLAYER 0x0091c6f0
// STUB: STUDIO 0x00942b40
void Feature::setLeftRight(RBX::Feature::LeftRight value)
{
	STUB(0x942b40);
}

RBX::Feature::InOut Feature::getInOut() const
{
	STUB(0x7f00003d);
	return RBX::Feature::InOut();
}

// STUB: PLAYER 0x0091c720
// STUB: STUDIO 0x00942b70
void Feature::setInOut(RBX::Feature::InOut value)
{
	STUB(0x942b70);
}
}
