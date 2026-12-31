/* Surface.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2005 ROBLOX Corporation, All Rights Reserved */
#include "stdafx.h"

#include "V8DataModel/Surface.h"
#include "V8DataModel/PartInstance.h"
#include "V8World/Primitive.h"
#include "Util/Hash.h"

#include "decomp.h"


// Reflection descriptors, from the 2013 initializers
namespace RBX {
}


namespace RBX {

////////////////////////////////////////////////////////////////
//
// Surface


Surface::Surface(
			PartInstance* partInstance,
			NormalId surfId
			)
: partInstance(partInstance)
, surfId(surfId)
{
}

Surface::Surface() : partInstance(NULL), surfId(NORM_X)
{

}

Surface::Surface(const Surface& lhs) : partInstance(lhs.partInstance), surfId(lhs.surfId)
{
}

SurfaceType Surface::getSurfaceType() const
{
	return partInstance->getSurfaceType(surfId);
}

void Surface::setSurfaceType(SurfaceType type) 
{
	partInstance->setSurfaceType(surfId, type);
}

LegacyController::InputType Surface::getInput() const
{
	return partInstance->getInput(surfId);
}


void Surface::setSurfaceInput(RBX::LegacyController::InputType value) 
{
	partInstance->setSurfaceInput(surfId, value);
}

float Surface::getParamA() const
{
	return partInstance->getParamA(surfId);
}


float Surface::getParamB() const
{
	return partInstance->getParamB(surfId);
}


void Surface::setParamA(float value) 
{
	partInstance->setParamA(surfId, value);
}

void Surface::setParamB(float value)
{
	partInstance->setParamB(surfId, value);
}

void Surface::toggleSurfaceType()
{
	if (this->getSurfaceType() == NO_SURFACE) {
		this->setSurfaceType(GLUE);
	}
	else {
		this->setSurfaceType(NO_SURFACE);
	}
}


void Surface::flat()
{
	setSurfaceType(NO_SURFACE);
	setSurfaceInput(SurfaceData::empty().inputType);
	setParamA(SurfaceData::empty().paramA);
	setParamB(SurfaceData::empty().paramB);
}

namespace Reflection {
	template<>
	const Type& Type::getSingleton<Surface>()
	{
		static TType<Surface> type("Surface", "Complex");
		return type;
	}
}//namespace Reflection

template<RBX::NormalId face, typename V, typename Get, typename Set>
class SurfaceGetSet : public Reflection::TypedPropertyDescriptor<V>::GetSet
{
	Get get;
	Set set;
public:
	SurfaceGetSet(Get get, Set set):get(get),set(set)
	{}

	virtual bool isReadOnly() const {
		return false;
	}

	virtual bool isWriteOnly() const {
		return false;
	}

	virtual V getValue(const Reflection::DescribedBase* instance) const
	{
		{
			debugAssertM(dynamic_cast<const PartInstance*>(instance)!=NULL, typeid(*instance).name());
		}
		//return (static_cast<const PartInstance*>(instance)->getSurfaces()[face].*get)();
		const PartInstance* part = static_cast<const PartInstance*>(instance);
		return ((*part).*get)(face);
	}
	virtual void setValue(Reflection::DescribedBase* instance, const V& value) const
	{
		{
			debugAssertM(dynamic_cast<PartInstance*>(instance)!=NULL, typeid(*instance).name());
		}
		//(static_cast<PartInstance*>(instance)->getSurfaces()[face].*set)(value);
		PartInstance* part = static_cast<PartInstance*>(instance);
		((*part).*set)(face, value);
	}
};

// Specialized PropertyDescriptor use for referencing Surface Poperties of a PartInstance
// TODO: When we refactor Surface to be an Instance then this class can melt away (or be used for legacy reading only)
template<RBX::NormalId face, typename V >
class SurfacePropDescriptor : public Reflection::TypedPropertyDescriptor<V>
{
public:
	template<typename Get, typename Set>
	SurfacePropDescriptor(const char* name, const char* category, Get get, Set set, RBX::Reflection::PropertyDescriptor::Functionality flags = RBX::Reflection::PropertyDescriptor::STANDARD, Security::Permissions security = Security::None)
		:Reflection::TypedPropertyDescriptor<V>(
		PartInstance::classDescriptor(), 
		name, 
		category, 
		std::auto_ptr<typename Reflection::TypedPropertyDescriptor<V>::GetSet>(new SurfaceGetSet<face, V, Get, Set>(get, set)), 
		flags,
		security
		)
	{
	}

};

// TODO: This is almost identical to EnumPropDescriptor.  Perhaps we could use a Functor of some kind
// to make the GetFunc/SetFunc more generic. Then we could insert the "getSurfaces()[face]." bit into
// a common class.
template<RBX::NormalId face, typename V >
class SurfaceEnumPropDescriptor : public Reflection::EnumPropertyDescriptor
{
	std::auto_ptr<typename Reflection::TypedPropertyDescriptor<V>::GetSet> getset;
public:
	template<typename Get, typename Set>
	SurfaceEnumPropDescriptor(const char* name, const char* category, Get get, Set set, Functionality flags = STANDARD)
		:Reflection::EnumPropertyDescriptor(PartInstance::classDescriptor(), Reflection::EnumDesc<V>::singleton(), name, category, flags)
		,getset(new SurfaceGetSet<face, V, Get, Set>(get, set))
	{}

	virtual bool isReadOnly() const {
		return getset->isReadOnly();
	}

	virtual bool isWriteOnly() const {
		return getset->isWriteOnly();
	}
	/*implement*/ void get(const Reflection::DescribedBase* instance, Reflection::Variant& value) const 
	{
		value = getset->getValue(instance);
	}
	/*implement*/ void set(Reflection::DescribedBase* instance, const Reflection::Variant& value) const 
	{
		// TODO: This might be inefficient. How is the value stored in getset???
		getset->setValue(instance, value.get<V>());
	}
	V getValue(const Reflection::DescribedBase* object) const {
		return getset->getValue(object);
	}
	/*implement*/ void getVariant(const Reflection::DescribedBase* instance, Reflection::Variant& value) const 
	{
		value = getset->getValue(instance);
	}
	/*implement*/ void setVariant(Reflection::DescribedBase* instance, const Reflection::Variant& value) const 
	{
		// TODO: This might be inefficient. How is the value stored in getset???
		getset->setValue(instance, value.get<V>());
	}
	void setValue(Reflection::DescribedBase* object, const V& value) const {
		getset->setValue(object, value);
	}
	/*implement*/ void copyValue(const Reflection::DescribedBase* source, Reflection::DescribedBase* destination) const
	{
		setValue(destination, getValue(source));
	}
	/*implement*/ const Reflection::EnumDescriptor::Item* getEnumItem(const Reflection::DescribedBase* instance) const
	{
		const Reflection::EnumDescriptor::Item* result = Reflection::EnumDesc<V>::singleton().convertToItem(getValue(instance));
		return result;
	}
	/*implement*/ bool equalValues(const Reflection::DescribedBase* a, const Reflection::DescribedBase* b) const {
		return getValue(a) == getValue(b);
	}
	/*implement*/ int getEnumValue(const Reflection::DescribedBase* instance) const
	{
		return (int) getValue(instance);
	}
	/*implement*/ bool setEnumValue(Reflection::DescribedBase* instance, int intValue) const
	{
		if (Reflection::EnumDesc<V>::singleton().isValue(intValue))
		{
			setValue(instance, (V) intValue);
			return true;
		}
		else
			return false;
	}
	virtual size_t getIndexValue(const Reflection::DescribedBase* instance) const
	{
		return Reflection::EnumDesc<V>::singleton().convertToIndex(getValue(instance));
	}
	virtual bool setIndexValue(Reflection::DescribedBase* instance, size_t index) const
	{
		V value;
		if (Reflection::EnumDesc<V>::singleton().convertToValue(index, value))
		{
			setValue(instance, value);
			return true;
		}
		else
			return false;
	}
	// PropertyDescriptor implementation:
	virtual bool hasStringValue() const {
		return true;
	}
	virtual std::string getStringValue(const Reflection::DescribedBase* instance) const
	{
		return Reflection::EnumDesc<V>::singleton().convertToString(getValue(instance));
	}
	virtual bool setStringValue(Reflection::DescribedBase* instance, const std::string& text) const
	{
		V value;
		if (Reflection::EnumDesc<V>::singleton().convertToValue(text.c_str(), value))
		{
			setValue(instance, value);
			return true;
		}
		else
			return false;
	}
	// An alternate, more efficient version of setStringValue
	virtual bool setStringValue(Reflection::DescribedBase* instance, const RBX::Name& name) const
	{
		V value;
		if (Reflection::EnumDesc<V>::singleton().convertToValue(name, value))
		{
			setValue(instance, value);
			return true;
		}
		else
			return false;
	}
	virtual void readValue(Reflection::DescribedBase* instance, const XmlElement* element, RBX::IReferenceBinder& binder) const
	{
		if (!element->isXsiNil()) {
			if (element->isValueType<std::string>())
			{
				// Legacy code to handle files older than 10/29/05
				// TODO: Opt: Remove this legacy code sometime? It slows text XML down a bit
				std::string sValue;
				if (element->getValue(sValue))
				{
					V e;
					if (Reflection::EnumDesc<V>::singleton().convertToValue(sValue.c_str(), e))
					{
						setValue(instance, e);
						return;
					}
				}
			}
			int value;
			if (element->getValue(value))
			{
				setValue(instance, static_cast<V>(value));
				return;
			}
			RBXASSERT(false);
		}
	}
	virtual void writeValue(const Reflection::DescribedBase* instance, XmlElement* element) const
	{
		element->setValue(static_cast<int>(getValue(instance)));
	}
};

namespace Reflection {
	template<>
	SurfaceType& Variant::convert<SurfaceType>(void)
	{
		return genericConvert<SurfaceType>();
	}

	template<>
	LegacyController::InputType& Variant::convert<LegacyController::InputType>(void)
	{
		return genericConvert<LegacyController::InputType>();
	}
}//namespace Reflection

template<>
bool StringConverter<SurfaceType>::convertToValue(const std::string& text, SurfaceType& value)
{
	return false;
}

template<>
bool StringConverter<LegacyController::InputType>::convertToValue(const std::string& text, LegacyController::InputType& value)
{
	return false;
}









// This is already getting registered as an Enum in Factory Registration.cpp
// Enum also registers is as Type, so following is not required, complains as duplicate symbols on gcc
//RBX_REGISTER_TYPE(RBX::SurfaceType);

void Surface::registerSurfaceDescriptors()
{
	// Simply being here causes the descriptors to load
}
bool Surface::isSurfaceDescriptor(const Reflection::PropertyDescriptor& desc)
{
	for (int i = 0; i < 6; ++i)
	{
		NormalId face = static_cast<NormalId>(i);
		if (&desc == &getSurfaceTypeStatic(face) || &desc == &getSurfaceInputStatic(face) || &desc == &getParamAStatic(face) || &desc == &getParamBStatic(face))
			return true;
	}
	return false;
}

// Four descriptors a face, in the order of the 2013 initializers (STUDIO 0x00b31bc0..0x00b32460).
static SurfaceEnumPropDescriptor<NORM_Y, SurfaceType> prop_TopSurface("TopSurface", "Surface", &PartInstance::getSurfaceType, &PartInstance::setSurfaceType, Reflection::PropertyDescriptor::STANDARD);
static SurfaceEnumPropDescriptor<NORM_Y, LegacyController::InputType> prop_TopSurfaceInput("TopSurfaceInput", "Surface Inputs", &PartInstance::getInput, &PartInstance::setSurfaceInput, Reflection::PropertyDescriptor::STANDARD);
static SurfacePropDescriptor<NORM_Y, float> prop_TopParamA("TopParamA", "Surface Inputs", &PartInstance::getParamA, &PartInstance::setParamA, Reflection::PropertyDescriptor::STANDARD);
static SurfacePropDescriptor<NORM_Y, float> prop_TopParamB("TopParamB", "Surface Inputs", &PartInstance::getParamB, &PartInstance::setParamB, Reflection::PropertyDescriptor::STANDARD);
static SurfaceEnumPropDescriptor<NORM_Y_NEG, SurfaceType> prop_BottomSurface("BottomSurface", "Surface", &PartInstance::getSurfaceType, &PartInstance::setSurfaceType, Reflection::PropertyDescriptor::STANDARD);
static SurfaceEnumPropDescriptor<NORM_Y_NEG, LegacyController::InputType> prop_BottomSurfaceInput("BottomSurfaceInput", "Surface Inputs", &PartInstance::getInput, &PartInstance::setSurfaceInput, Reflection::PropertyDescriptor::STANDARD);
static SurfacePropDescriptor<NORM_Y_NEG, float> prop_BottomParamA("BottomParamA", "Surface Inputs", &PartInstance::getParamA, &PartInstance::setParamA, Reflection::PropertyDescriptor::STANDARD);
static SurfacePropDescriptor<NORM_Y_NEG, float> prop_BottomParamB("BottomParamB", "Surface Inputs", &PartInstance::getParamB, &PartInstance::setParamB, Reflection::PropertyDescriptor::STANDARD);
static SurfaceEnumPropDescriptor<NORM_X_NEG, SurfaceType> prop_LeftSurface("LeftSurface", "Surface", &PartInstance::getSurfaceType, &PartInstance::setSurfaceType, Reflection::PropertyDescriptor::STANDARD);
static SurfaceEnumPropDescriptor<NORM_X_NEG, LegacyController::InputType> prop_LeftSurfaceInput("LeftSurfaceInput", "Surface Inputs", &PartInstance::getInput, &PartInstance::setSurfaceInput, Reflection::PropertyDescriptor::STANDARD);
static SurfacePropDescriptor<NORM_X_NEG, float> prop_LeftParamA("LeftParamA", "Surface Inputs", &PartInstance::getParamA, &PartInstance::setParamA, Reflection::PropertyDescriptor::STANDARD);
static SurfacePropDescriptor<NORM_X_NEG, float> prop_LeftParamB("LeftParamB", "Surface Inputs", &PartInstance::getParamB, &PartInstance::setParamB, Reflection::PropertyDescriptor::STANDARD);
static SurfaceEnumPropDescriptor<NORM_X, SurfaceType> prop_RightSurface("RightSurface", "Surface", &PartInstance::getSurfaceType, &PartInstance::setSurfaceType, Reflection::PropertyDescriptor::STANDARD);
static SurfaceEnumPropDescriptor<NORM_X, LegacyController::InputType> prop_RightSurfaceInput("RightSurfaceInput", "Surface Inputs", &PartInstance::getInput, &PartInstance::setSurfaceInput, Reflection::PropertyDescriptor::STANDARD);
static SurfacePropDescriptor<NORM_X, float> prop_RightParamA("RightParamA", "Surface Inputs", &PartInstance::getParamA, &PartInstance::setParamA, Reflection::PropertyDescriptor::STANDARD);
static SurfacePropDescriptor<NORM_X, float> prop_RightParamB("RightParamB", "Surface Inputs", &PartInstance::getParamB, &PartInstance::setParamB, Reflection::PropertyDescriptor::STANDARD);
static SurfaceEnumPropDescriptor<NORM_Z_NEG, SurfaceType> prop_FrontSurface("FrontSurface", "Surface", &PartInstance::getSurfaceType, &PartInstance::setSurfaceType, Reflection::PropertyDescriptor::STANDARD);
static SurfaceEnumPropDescriptor<NORM_Z_NEG, LegacyController::InputType> prop_FrontSurfaceInput("FrontSurfaceInput", "Surface Inputs", &PartInstance::getInput, &PartInstance::setSurfaceInput, Reflection::PropertyDescriptor::STANDARD);
static SurfacePropDescriptor<NORM_Z_NEG, float> prop_FrontParamA("FrontParamA", "Surface Inputs", &PartInstance::getParamA, &PartInstance::setParamA, Reflection::PropertyDescriptor::STANDARD);
static SurfacePropDescriptor<NORM_Z_NEG, float> prop_FrontParamB("FrontParamB", "Surface Inputs", &PartInstance::getParamB, &PartInstance::setParamB, Reflection::PropertyDescriptor::STANDARD);
static SurfaceEnumPropDescriptor<NORM_Z, SurfaceType> prop_BackSurface("BackSurface", "Surface", &PartInstance::getSurfaceType, &PartInstance::setSurfaceType, Reflection::PropertyDescriptor::STANDARD);
static SurfaceEnumPropDescriptor<NORM_Z, LegacyController::InputType> prop_BackSurfaceInput("BackSurfaceInput", "Surface Inputs", &PartInstance::getInput, &PartInstance::setSurfaceInput, Reflection::PropertyDescriptor::STANDARD);
static SurfacePropDescriptor<NORM_Z, float> prop_BackParamA("BackParamA", "Surface Inputs", &PartInstance::getParamA, &PartInstance::setParamA, Reflection::PropertyDescriptor::STANDARD);
static SurfacePropDescriptor<NORM_Z, float> prop_BackParamB("BackParamB", "Surface Inputs", &PartInstance::getParamB, &PartInstance::setParamB, Reflection::PropertyDescriptor::STANDARD);

// FUNCTION: STUDIO 0x00917210
const Reflection::PropertyDescriptor& Surface::getSurfaceTypeStatic(NormalId face)
{
	switch (face)
	{
	case NORM_Y_NEG:	return prop_BottomSurface;
	case NORM_Z:	return prop_BackSurface;
	case NORM_Z_NEG:	return prop_FrontSurface;
	case NORM_X:	return prop_RightSurface;
	case NORM_X_NEG:	return prop_LeftSurface;
	default:	RBXASSERT(false);
	case NORM_Y:	return prop_TopSurface;
	}
}

// STUB: STUDIO 0x009172a0
const Reflection::PropertyDescriptor& Surface::getSurfaceInputStatic(NormalId face)
{
	switch (face)
	{
	case NORM_Y_NEG:	return prop_BottomSurfaceInput;
	case NORM_Z:	return prop_BackSurfaceInput;
	case NORM_Z_NEG:	return prop_FrontSurfaceInput;
	case NORM_X:	return prop_RightSurfaceInput;
	case NORM_X_NEG:	return prop_LeftSurfaceInput;
	default:	RBXASSERT(false);
	case NORM_Y:	return prop_TopSurfaceInput;
	}
}

// STUB: STUDIO 0x00917330
const Reflection::PropertyDescriptor& Surface::getParamAStatic(NormalId face)
{
	switch (face)
	{
	case NORM_Y_NEG:	return prop_BottomParamA;
	case NORM_Z:	return prop_BackParamA;
	case NORM_Z_NEG:	return prop_FrontParamA;
	case NORM_X:	return prop_RightParamA;
	case NORM_X_NEG:	return prop_LeftParamA;
	default:	RBXASSERT(false);
	case NORM_Y:	return prop_TopParamA;
	}
}

// STUB: STUDIO 0x009173c0
const Reflection::PropertyDescriptor& Surface::getParamBStatic(NormalId face)
{
	switch (face)
	{
	case NORM_Y_NEG:	return prop_BottomParamB;
	case NORM_Z:	return prop_BackParamB;
	case NORM_Z_NEG:	return prop_FrontParamB;
	case NORM_X:	return prop_RightParamB;
	case NORM_X_NEG:	return prop_LeftParamB;
	default:	RBXASSERT(false);
	case NORM_Y:	return prop_TopParamB;
	}
}


} // namespace