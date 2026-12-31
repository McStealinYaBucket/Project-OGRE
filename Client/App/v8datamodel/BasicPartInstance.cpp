/* BasicPartInstance.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2005 ROBLOX Corporation, All Rights Reserved */
#include "stdafx.h"

#include "V8DataModel/BasicPartInstance.h"
#include "V8World/Primitive.h"
#include "Util/FastFlags.h"
#include "V8World/Geometry.h"
#include "decomp.h"
#include "V8DataModel/FormFactorPart.h"
#include "decomp.h"
#include "V8DataModel/PartInstance.h"
#include "decomp.h"


// Reflection descriptors, from the 2013 initializers
namespace RBX {
static Reflection::EnumPropDescriptor<BasicPartInstance, RBX::BasicPartInstance::LegacyPartType> prop_shapeXml("shape", "Part ", &BasicPartInstance::getLegacyPartType, &BasicPartInstance::setLegacyPartTypeUi, Reflection::PropertyDescriptor::STREAMING);
static Reflection::EnumPropDescriptor<BasicPartInstance, RBX::BasicPartInstance::LegacyPartType> prop_shapeUi("Shape", "Part ", &BasicPartInstance::getLegacyPartType, &BasicPartInstance::setLegacyPartTypeUi, Reflection::PropertyDescriptor::UI);
static Reflection::EnumPropDescriptor<FormFactorPart, RBX::PartInstance::FormFactor> prop_formFactorUi("FormFactor", "Part ", &FormFactorPart::getFormFactor, &FormFactorPart::setFormFactorUi, Reflection::PropertyDescriptor::UI);
static Reflection::EnumPropDescriptor<FormFactorPart, RBX::PartInstance::FormFactor> prop_FormFactorLegacy("formFactor", "Part ", &FormFactorPart::getFormFactor, &FormFactorPart::setFormFactorUi, Reflection::PropertyDescriptor::LEGACY_SCRIPTING);
static Reflection::EnumPropDescriptor<FormFactorPart, RBX::PartInstance::FormFactor> prop_FormFactorData("formFactorRaw", "Part ", &FormFactorPart::getFormFactorRaw, &FormFactorPart::setFormFactorXml, Reflection::PropertyDescriptor::STREAMING);
}

DYNAMIC_FASTFLAG(FormFactorDeprecated)

namespace RBX
{

const char* const sFormFactorPart = "FormFactorPart";
const char* const sBasicPart = "Part";

using namespace Reflection;

const char* category_BasicPart = "Part ";

/*
	Unfortunately, we have 3 FormFactor properties. The reason for this
	is legacy content. For a while "FormFactor" was the STREAMING version
	and "formFactor" was the scriptable version. To support legacy files
	we override readProperty so that old files with FormFactor use the raw
	XML version of set.
*/

FormFactorPart::FormFactorPart()
	: formFactor(PartInstance::BRICK)
{
}

FormFactorPart::~FormFactorPart()
{}

// FUNCTION: PLAYER 0x00794460
// FUNCTION: STUDIO 0x0079fb50
void FormFactorPart::readProperty(const XmlElement* propertyElement, IReferenceBinder& binder)
{
	std::string name;
	const XmlAttribute* attribute = propertyElement->findAttribute(*name_name);
	if (attribute && attribute->getValue(name) && name == "FormFactor")
		prop_FormFactorData.readValue(this, propertyElement, binder);
	else
		Super::readProperty(propertyElement, binder);
}

// FUNCTION: PLAYER 0x00793bf0
// FUNCTION: STUDIO 0x0079f160
void FormFactorPart::setFormFactorXml(FormFactor value)
{
	if (value != formFactor) {
		formFactor = value;
		raisePropertyChanged(prop_FormFactorData);
		raisePropertyChanged(prop_formFactorUi);
	}
}
// STUB: PLAYER 0x00793e00
// STUB: STUDIO 0x0079f4d0
void FormFactorPart::setFormFactorUi(FormFactor value)
{
	validateFormFactor(value);
	// Deprication of FormFactor
	RBX::StandardOut::singleton()->printf(RBX::MESSAGE_WARNING,"FormFactor is deprecated. You should no longer use this property.");
	if (value != formFactor) {
		destroyJoints();
			setFormFactorXml(value);
			if(value != CUSTOM)
			{
				// Snap to a valid size 
				Vector3 uiSize = getPartSizeUi();
				uiSize.y = std::max(1.0f, (float)Math::iRound(uiSize.y));	// trunc
				setPartSizeUnjoined(uiSize);
			}
		join();
	}
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// FUNCTION: STUDIO 0x007a03d0
BasicPartInstance::BasicPartInstance()
	: legacyPartType(PartInstance::BLOCK_LEGACY_PART)
{
}
BasicPartInstance::~BasicPartInstance()
{}
// STUB: PLAYER 0x00793c20
// STUB: STUDIO 0x0079f190
void BasicPartInstance::validateFormFactor(FormFactor& formFactor)
{
	if (!hasThreeDimensionalSize())
	{
		formFactor = PartInstance::SYMETRIC;
	}
}
// STUB: PLAYER 0x00793c40
// STUB: STUDIO 0x0079f1b0
PartType BasicPartInstance::getPartType() const
{
	switch(legacyPartType){
		case BLOCK_LEGACY_PART: return BLOCK_PART;
		case CYLINDER_LEGACY_PART: return CYLINDER_PART;
		case BALL_LEGACY_PART: return BALL_PART;
		default:
			RBXASSERT(0);
			return BLOCK_PART;
	}
}

void BasicPartInstance::setLegacyPartTypeXml(LegacyPartType _type)
{
	if (legacyPartType != _type) 
	{
		legacyPartType = _type;

		getPartPrimitive()->setGeometryType(legacyPartType == BLOCK_LEGACY_PART 
											? Geometry::GEOMETRY_BLOCK
                                            : legacyPartType == CYLINDER_LEGACY_PART
                                            ? Geometry::GEOMETRY_CYLINDER
											: Geometry::GEOMETRY_BALL);
		{
			if (!hasThreeDimensionalSize())
			{
				setFormFactorXml(PartInstance::SYMETRIC);
			}
		}
		raisePropertyChanged(RBX::prop_shapeXml);
		raisePropertyChanged(prop_shapeUi);
		shouldRenderSetDirty();
	}
}
// STUB: PLAYER 0x00793f70
// STUB: STUDIO 0x0079f640
void BasicPartInstance::setLegacyPartTypeUi(LegacyPartType _type)
{
    if (!hasThreeDimensionalSize()) {
		RBXASSERT(formFactor == PartInstance::SYMETRIC);
	}

	if (legacyPartType != _type) {
		destroyJoints();

			// 1.  Set the new type / Make form factor symetric for balls, cylinders (form factor may change)
			setLegacyPartTypeXml(_type);

			// 2.  Make the dimensions uniform for balls, cyclinders (size may change)
			if (!hasThreeDimensionalSize()) {
				setPartSizeUnjoined(getPartSizeUi());
			}
			safeMove();

		join();
	}
}


// STUB: PLAYER 0x00793ca0
// STUB: STUDIO 0x0079f210
bool BasicPartInstance::hasThreeDimensionalSize()
{
    return legacyPartType != BALL_LEGACY_PART;
}

} //namespace

// Ours only (not in the 2016 file)
namespace RBX {
//- RBX::BasicPartInstance::LegacyPartType BasicPartInstance::getLegacyPartType() const
//- {
//- STUB(0x7f0000c1);
//- return RBX::BasicPartInstance::LegacyPartType();
//- }

//- RBX::PartInstance::FormFactor FormFactorPart::getFormFactor() const
//- {
//- STUB(0x7f000086);
//- return RBX::PartInstance::FormFactor();
//- }

RBX::PartInstance::FormFactor FormFactorPart::getFormFactorRaw() const
{
	STUB(0x7f000088);
	return RBX::PartInstance::FormFactor();
}
}

namespace RBX {
	// FUNCTION: STUDIO 0x0079f220
	bool BasicPartInstance::partNeeds3dAdorn() const
	{
		return legacyPartType == CYLINDER_LEGACY_PART;
	}
}
