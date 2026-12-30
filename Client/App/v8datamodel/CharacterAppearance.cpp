/* CharacterAppearance.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2007 ROBLOX Corporation, All Rights Reserved */
#include "stdafx.h"
#include "V8DataModel/ContentIdProperty.h"

#include "V8DataModel/CharacterAppearance.h"
#include "V8DataModel/Decal.h"
#include "V8DataModel/PartInstance.h"
#include "V8DataModel/ModelInstance.h"
#include "Humanoid/Humanoid.h"
#include "Network/Players.h"
#include "V8DataModel/BodyColors.h"
#include "decomp.h"
#include "Util/BrickColor.h"
#include "V8DataModel/Clothing.h"
#include "V8DataModel/LegacyCharacterAppearance.h"
#include "V8DataModel/Pants.h"
#include "decomp.h"
#include "V8DataModel/Shirt.h"
#include "decomp.h"
#include "V8DataModel/ShirtGraphic.h"
#include "decomp.h"
#include "V8DataModel/Skin.h"
#include "decomp.h"
#include "Util/BrickColor.h"
#include "decomp.h"

// More descriptors read from the 2013 initializers
namespace RBX {
Reflection::BoundProp<TextureId> Clothing::prop_outfit1("Outfit1", "Appearance", &Clothing::outfit1, &Clothing::dataChanged);
Reflection::BoundProp<TextureId> Clothing::prop_outfit2("Outfit2", "Appearance", &Clothing::outfit2, &Clothing::dataChanged);
}


// Reflection descriptors, from the 2013 initializers
namespace RBX {
const char* const sLegacyCharacterAppearance = "LegacyCharacterAppearance";
static Reflection::BoundProp<RBX::BrickColor> prop_HeadColor("HeadColor", "Appearance", &BodyColors::headColor, &BodyColors::dataChanged);
static Reflection::BoundProp<RBX::BrickColor> prop_LeftArmColor("LeftArmColor", "Appearance", &BodyColors::leftArmColor, &BodyColors::onLeftArmColorChanged);
static Reflection::BoundProp<RBX::BrickColor> prop_RightArmColor("RightArmColor", "Appearance", &BodyColors::rightArmColor, &BodyColors::onRightArmColorChanged);
static Reflection::BoundProp<RBX::BrickColor> prop_TorsoColor("TorsoColor", "Appearance", &BodyColors::torsoColor, &BodyColors::onTorsoColorChanged);
static Reflection::BoundProp<RBX::BrickColor> prop_LeftLegColor("LeftLegColor", "Appearance", &BodyColors::leftLegColor, &BodyColors::onLeftLegColorChanged);
static Reflection::BoundProp<RBX::BrickColor> prop_RightLegColor("RightLegColor", "Appearance", &BodyColors::rightLegColor, &BodyColors::onRightLegColorChanged);
static Reflection::PropDescriptor<Pants, RBX::TextureId> prop_PantsTemplate("PantsTemplate", "Appearance", &Pants::getTemplate, &Pants::setTemplate);
static Reflection::PropDescriptor<Shirt, RBX::TextureId> prop_ShirtTemplate("ShirtTemplate", "Appearance", &Shirt::getTemplate, &Shirt::setTemplate);
static Reflection::BoundProp<RBX::TextureId> prop_Graphic("Graphic", "Appearance", &ShirtGraphic::graphic, &ShirtGraphic::dataChanged);
static Reflection::BoundProp<RBX::BrickColor> prop_skinColor("SkinColor", "Appearance", &Skin::skinColor, &Skin::dataChanged);
}

DYNAMIC_FASTFLAG(UseR15Character)

namespace RBX {

const char* const sCharacterAppearance	= "CharacterAppearance";

const char *const sShirt = "Shirt";
const char *const sPants = "Pants";
const char *const sShirtGraphic = "ShirtGraphic";
const char *const sClothing = "Clothing";





// FUNCTION: PLAYER 0x0076c910
// FUNCTION: STUDIO 0x008a1b10
ShirtGraphic::ShirtGraphic()
{
	setName("Shirt Graphic");
}

Clothing::Clothing()
{
	setName("Clothing");
}

// FUNCTION: PLAYER 0x0076cd10
// FUNCTION: STUDIO 0x008a1f20
Shirt::Shirt()
{
	// Don't remove this! Gcc needs it so that Creatable works
}
// FUNCTION: PLAYER 0x0076cdc0
// FUNCTION: STUDIO 0x008a1f90
Pants::Pants()
{
	// Don't remove this! Gcc needs it so that Creatable works
}

// FUNCTION: PLAYER 0x0076c5d0
// FUNCTION: STUDIO 0x008a17d0
void ShirtGraphic::applyByMyself(Humanoid* humanoid)
{
	if (PartInstance* torso = humanoid->getVisibleTorsoSlow())
		if (Decal* decal = torso->findFirstChildOfType<Decal>())
			decal->setTexture(graphic);
}

// FUNCTION: PLAYER 0x0076b010
// FUNCTION: STUDIO 0x008a0230
void Clothing::applyByMyself(Humanoid* humanoid)
{
	if (PartInstance* leftLeg = humanoid->getLeftLegSlow()) {
		leftLeg->fireOutfitChanged();
	}
	if (PartInstance* rightLeg = humanoid->getRightLegSlow()) {
		rightLeg->fireOutfitChanged();
	}
	if (PartInstance* torso = humanoid->getVisibleTorsoSlow()) {
		torso->fireOutfitChanged();
	}
	if (PartInstance* leftSleeve = humanoid->getLeftArmSlow()) {
		leftSleeve->fireOutfitChanged();
	}
	if (PartInstance* rightSleeve = humanoid->getRightArmSlow()) {
		rightSleeve->fireOutfitChanged();
	}
}

// STUB: PLAYER 0x0076b3e0
// STUB: STUDIO 0x008a0740
void Shirt::setTemplate(TextureId value)
{
	if (value != Clothing::outfit2)
	{
		raisePropertyChanged(RBX::prop_ShirtTemplate);
	}
}

// STUB: PLAYER 0x0076b440
// STUB: STUDIO 0x008a07a0
void Pants::setTemplate(TextureId value)
{
	if (value != Clothing::outfit1)
	{
		raisePropertyChanged(RBX::prop_PantsTemplate);
	}
}

const char *const sSkin = "Skin";


// FUNCTION: PLAYER 0x0076ca90
// FUNCTION: STUDIO 0x008a1c90
Skin::Skin()
:skinColor(BrickColor::brick_226)
{
	setName("Skin");
}

// FUNCTION: PLAYER 0x0076b080
// FUNCTION: STUDIO 0x008a02a0
void Skin::applyByMyself(Humanoid* humanoid)
{
	if (PartInstance* head = humanoid->getHeadSlow())
		head->setColor(skinColor);
	if (PartInstance* leftLeg = humanoid->getLeftLegSlow())
		leftLeg->setColor(skinColor);
	if (PartInstance* rightLeg = humanoid->getRightLegSlow())
		rightLeg->setColor(skinColor);
	if (PartInstance* torso = humanoid->getVisibleTorsoSlow())
		torso->setColor(skinColor);
	if (PartInstance* leftSleeve = humanoid->getLeftArmSlow())
		leftSleeve->setColor(skinColor);
	if (PartInstance* rightSleeve = humanoid->getRightArmSlow())
		rightSleeve->setColor(skinColor);
}

const char *const sBodyColors = "BodyColors";


// FUNCTION: PLAYER 0x0076cb80
// FUNCTION: STUDIO 0x008a1d40
BodyColors::BodyColors()
:headColor(BrickColor::brick_226)
,leftArmColor(BrickColor::brick_226)
,rightArmColor(BrickColor::brick_226)
,torsoColor(BrickColor::brick_28)
,leftLegColor(BrickColor::brick_23)
,rightLegColor(BrickColor::brick_23)
{
	setName("Body Colors");
}

// STUB: PLAYER 0x0076c430
// STUB: STUDIO 0x008a1630
void BodyColors::applyByMyself(Humanoid* humanoid)
{
	bool hasSkin = ModelInstance::findFirstModifierOfType<Skin>(getParent())!=0;
	if (hasSkin)
		return;

    if (humanoid->getUseR15())
	{
		Instance *pParent = getParent();
		if (pParent)
		{
			if (PartInstance* answer = Instance::fastDynamicCast<PartInstance>(pParent->findFirstChildByName("LowerTorso")))
				answer->setColor(torsoColor);
			if (PartInstance* answer = Instance::fastDynamicCast<PartInstance>(pParent->findFirstChildByName("UpperTorso")))
				answer->setColor(torsoColor);
			if (PartInstance* answer = Instance::fastDynamicCast<PartInstance>(pParent->findFirstChildByName("Head")))
				answer->setColor(headColor);
			if (PartInstance* answer = Instance::fastDynamicCast<PartInstance>(pParent->findFirstChildByName("RightUpperArm")))
				answer->setColor(rightArmColor);
			if (PartInstance* answer = Instance::fastDynamicCast<PartInstance>(pParent->findFirstChildByName("RightLowerArm")))
				answer->setColor(rightArmColor);
			if (PartInstance* answer = Instance::fastDynamicCast<PartInstance>(pParent->findFirstChildByName("RightHand")))
				answer->setColor(rightArmColor);
			if (PartInstance* answer = Instance::fastDynamicCast<PartInstance>(pParent->findFirstChildByName("LeftUpperArm")))
				answer->setColor(leftArmColor);
			if (PartInstance* answer = Instance::fastDynamicCast<PartInstance>(pParent->findFirstChildByName("LeftLowerArm")))
				answer->setColor(leftArmColor);
			if (PartInstance* answer = Instance::fastDynamicCast<PartInstance>(pParent->findFirstChildByName("LeftHand")))
				answer->setColor(leftArmColor);
			if (PartInstance* answer = Instance::fastDynamicCast<PartInstance>(pParent->findFirstChildByName("RightUpperLeg")))
				answer->setColor(rightLegColor);
			if (PartInstance* answer = Instance::fastDynamicCast<PartInstance>(pParent->findFirstChildByName("RightLowerLeg")))
				answer->setColor(rightLegColor);
			if (PartInstance* answer = Instance::fastDynamicCast<PartInstance>(pParent->findFirstChildByName("RightFoot")))
				answer->setColor(rightLegColor);
			if (PartInstance* answer = Instance::fastDynamicCast<PartInstance>(pParent->findFirstChildByName("LeftUpperLeg")))
				answer->setColor(leftLegColor);
			if (PartInstance* answer = Instance::fastDynamicCast<PartInstance>(pParent->findFirstChildByName("LeftLowerLeg")))
				answer->setColor(leftLegColor);
			if (PartInstance* answer = Instance::fastDynamicCast<PartInstance>(pParent->findFirstChildByName("LeftFoot")))
				answer->setColor(leftLegColor);

		}
	} else {
		if (PartInstance* head = humanoid->getHeadSlow())
			head->setColor(headColor);
		if (PartInstance* leftLeg = humanoid->getLeftLegSlow())
			leftLeg->setColor(leftLegColor);
		if (PartInstance* rightLeg = humanoid->getRightLegSlow())
			rightLeg->setColor(rightLegColor);
		if (PartInstance* torso = humanoid->getVisibleTorsoSlow())
			torso->setColor(torsoColor);
		if (PartInstance* leftSleeve = humanoid->getLeftArmSlow())
			leftSleeve->setColor(leftArmColor);
		if (PartInstance* rightSleeve = humanoid->getRightArmSlow())
			rightSleeve->setColor(rightArmColor);
	}
}

// FUNCTION: PLAYER 0x0076b260
// FUNCTION: STUDIO 0x008a0480
void LegacyCharacterAppearance::apply()
{
	if (Network::Players::backendProcessing(this, false))
		Super::apply();
}
// FUNCTION: PLAYER 0x0076b140
// FUNCTION: STUDIO 0x008a0360
void CharacterAppearance::apply()
{
	if (Humanoid* humanoid = Humanoid::modelIsCharacter(getParent()))
		applyByMyself(humanoid);
}

// FUNCTION: PLAYER 0x0076b160
// FUNCTION: STUDIO 0x008a0380
void CharacterAppearance::onAncestorChanged(const AncestorChanged& event)
{
	Super::onAncestorChanged(event);

	// Search for a Humanoid sibling:
	if (event.child==this) {

		if(event.newParent)
		{
			RBX::Humanoid* humanoid = Humanoid::modelIsCharacter(event.newParent);
			if(humanoid)
			{
				applyByMyself(humanoid);
			}
		}
		if(event.oldParent)
		{
			RBX::Humanoid* humanoid = Humanoid::modelIsCharacter(event.oldParent);
			if(humanoid)
			{
				applyByMyself(humanoid);
			}
		}
	}
}

bool CharacterAppearance::askSetParent(const Instance* instance) const
{
	return Instance::fastDynamicCast<ModelInstance>(instance)!=NULL;
}

}	// namespace

// Ours only (not in the 2016 file)
namespace RBX {
//- void BodyColors::dataChanged(const Reflection::PropertyDescriptor&)
//- {
//- STUB(0x7f00007e);
//- }

void BodyColors::onLeftArmColorChanged(const Reflection::PropertyDescriptor&)
{
	STUB(0x7f00007f);
}

void BodyColors::onRightArmColorChanged(const Reflection::PropertyDescriptor&)
{
	STUB(0x7f000080);
}

void BodyColors::onTorsoColorChanged(const Reflection::PropertyDescriptor&)
{
	STUB(0x7f000081);
}

void BodyColors::onLeftLegColorChanged(const Reflection::PropertyDescriptor&)
{
	STUB(0x7f000082);
}

void BodyColors::onRightLegColorChanged(const Reflection::PropertyDescriptor&)
{
	STUB(0x7f000083);
}

//- RBX::TextureId Pants::getTemplate() const
//- {
//- STUB(0x7f000085);
//- return RBX::TextureId();
//- }

//- RBX::TextureId Shirt::getTemplate() const
//- {
//- STUB(0x7f000024);
//- return RBX::TextureId();
//- }

//- void ShirtGraphic::dataChanged(const Reflection::PropertyDescriptor&)
//- {
//- STUB(0x7f00001f);
//- }

//- void Skin::dataChanged(const Reflection::PropertyDescriptor&)
//- {
//- STUB(0x7f000008);
//- }
}

// Class registrars
RBX_REGISTER_CLASS(RBX::LegacyCharacterAppearance);
