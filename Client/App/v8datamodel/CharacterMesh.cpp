/* CharacterMesh.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
#include "stdafx.h"
#include "V8DataModel/ContentIdProperty.h"

#include "V8DataModel/CharacterMesh.h"
#include "Humanoid/Humanoid.h"
#include "reflection/enumconverter.h"
#include "decomp.h"


// Reflection descriptors, from the 2013 initializers
namespace RBX {
static Reflection::EnumPropDescriptor<CharacterMesh, RBX::CharacterMesh::BodyPart> prop_bodyPart("BodyPart", "Data", &CharacterMesh::getBodyPart, &CharacterMesh::setBodyPart);
static Reflection::BoundProp<int> prop_baseTextureAssetId("BaseTextureId", "Data", &CharacterMesh::baseTextureAssetId);
static Reflection::BoundProp<int> prop_overlayTextureAssetId("OverlayTextureId", "Data", &CharacterMesh::overlayTextureAssetId);
static Reflection::BoundProp<int> prop_meshAssetId("MeshId", "Data", &CharacterMesh::meshAssetId);
}

namespace RBX
{

const char* const sCharacterMesh = "CharacterMesh";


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
CharacterMesh::BodyPart& Variant::convert<CharacterMesh::BodyPart>(void)
{
	return genericConvert<CharacterMesh::BodyPart>();
}
}//namespace Reflection

template<>
bool StringConverter<CharacterMesh::BodyPart>::convertToValue(const std::string& text, CharacterMesh::BodyPart& value)
{
	return Reflection::EnumDesc<CharacterMesh::BodyPart>::singleton().convertToValue(text.c_str(),value);
}

CharacterMesh::CharacterMesh()
	:DescribedCreatable<CharacterMesh,CharacterAppearance,sCharacterMesh>()
	, bodyPart(HEAD)
	, baseTextureAssetId(0)
	, overlayTextureAssetId(0)
	, meshAssetId(0)
{
	setName(sCharacterMesh);
}

// FUNCTION: PLAYER 0x0076ce90
// FUNCTION: STUDIO 0x008a1ff0
void CharacterMesh::onPropertyChanged(const Reflection::PropertyDescriptor& descriptor)
{
	CharacterAppearance::apply();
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

// FUNCTION: PLAYER 0x0076cec0
// FUNCTION: STUDIO 0x008a2020
void CharacterMesh::applyByMyself(Humanoid* humanoid)
{
	// re-using fireOutfitChanged. consider: own event.
	// right now, both end up doing the exact same thing, so reuse for now.
	if (PartInstance* leftLeg = humanoid->getLeftLegSlow()) {
		leftLeg->fireOutfitChanged();
	}
	if (PartInstance* rightLeg = humanoid->getRightLegSlow()) {
		rightLeg->fireOutfitChanged();
	}
	if (PartInstance* torso = humanoid->getTorsoSlow()) {
		torso->fireOutfitChanged();
	}
	if (PartInstance* leftSleeve = humanoid->getLeftArmSlow()) {
		leftSleeve->fireOutfitChanged();
	}
	if (PartInstance* rightSleeve = humanoid->getRightArmSlow()) {
		rightSleeve->fireOutfitChanged();
	}
}

TextureId CharacterMesh::getBaseTextureId() const
{
	STUB(0x7d00007f);
	return TextureId();
}
TextureId CharacterMesh::getOverlayTextureId() const
{
	STUB(0x7d00007e);
	return TextureId();
}
//- MeshId CharacterMesh::getMeshId() const
//- {
//- STUB(0x7d000071);
//- }

}

// Ours only (not in the 2016 file)
namespace RBX {
//- RBX::CharacterMesh::BodyPart CharacterMesh::getBodyPart() const
//- {
//- STUB(0x7d000070);
//- }
}

#include "reflection/EnumConverter.h"
namespace RBX { namespace Reflection {

template<> EnumRegistrar<CharacterMesh::BodyPart> EnumRegistrar<CharacterMesh::BodyPart>::registrar(0);
template<> TypeRegistrar<CharacterMesh::BodyPart> TypeRegistrar<CharacterMesh::BodyPart>::registrar(0);
} }
