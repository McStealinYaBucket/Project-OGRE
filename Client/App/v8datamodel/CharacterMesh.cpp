/* App/v8datamodel/CharacterMesh.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/CharacterMesh.h"

namespace RBX {
	const char* const sCharacterMesh = "CharacterMesh";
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

// FUNCTION: PLAYER 0x0076d660
// FUNCTION: STUDIO 0x008a23e0
template<>
EnumDesc<CharacterMesh::BodyPart>::EnumDesc()
	: EnumDescriptor("BodyPart", typeid(CharacterMesh::BodyPart))
{
	addPair(CharacterMesh::HEAD, "Head");
	addPair(CharacterMesh::TORSO, "Torso");
	addPair(CharacterMesh::LEFTARM, "LeftArm");
	addPair(CharacterMesh::RIGHTARM, "RightArm");
	addPair(CharacterMesh::LEFTLEG, "LeftLeg");
	addPair(CharacterMesh::RIGHTLEG, "RightLeg");
}

template<>
const Type& Type::getSingleton<CharacterMesh::BodyPart>()
{
	return EnumDesc<CharacterMesh::BodyPart>::singleton();
}

template<> EnumRegistrar<CharacterMesh::BodyPart> EnumRegistrar<CharacterMesh::BodyPart>::registrar(0);
template<> TypeRegistrar<CharacterMesh::BodyPart> TypeRegistrar<CharacterMesh::BodyPart>::registrar(0);

} // namespace Reflection
} // namespace RBX

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::EnumPropDescriptor<CharacterMesh, RBX::CharacterMesh::BodyPart> prop_bodyPart("BodyPart", "Data", &CharacterMesh::getBodyPart, &CharacterMesh::setBodyPart);
static Reflection::BoundProp<int> prop_baseTextureAssetId("BaseTextureId", "Data", &CharacterMesh::baseTextureAssetId);
static Reflection::BoundProp<int> prop_overlayTextureAssetId("OverlayTextureId", "Data", &CharacterMesh::overlayTextureAssetId);
static Reflection::BoundProp<int> prop_meshAssetId("MeshId", "Data", &CharacterMesh::meshAssetId);

RBX::CharacterMesh::BodyPart CharacterMesh::getBodyPart() const
{
	return bodyPart;
}

// FUNCTION: PLAYER 0x0076cea0
// FUNCTION: STUDIO 0x008a2000
void CharacterMesh::setBodyPart(RBX::CharacterMesh::BodyPart value)
{
	if(bodyPart != value){
		bodyPart = value;

		raisePropertyChanged(prop_bodyPart);
	}
}
}

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX {

}
