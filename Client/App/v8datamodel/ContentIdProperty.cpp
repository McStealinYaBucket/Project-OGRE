/* ContentIdProperty.cpp -- October 2013. The property code of the types derived from ContentId (STUDIO 0x007b1b20,
   0x007b1e70, 0x007fb230, 0x007fb300, 0x00803570, 0x009387c0 for TextureId; 0x007fa710, 0x007fa910 AnimationId;
   0x007ff7b0, 0x007ff920 MeshId). */

#include "stdafx.h"

#include "V8DataModel/ContentIdProperty.h"
#include "V8Xml/XmlElement.h"

namespace RBX { namespace Reflection {

template<> const Type& Type::getSingleton<RBX::TextureId>()
{
	return Type::getSingleton<RBX::ContentId>();
}

// STUB: STUDIO 0x007b1b20
template<> void TypedPropertyDescriptor<RBX::TextureId>::getVariant(const DescribedBase* instance, Variant& value) const
{
	value = RBX::ContentId(getset->getValue(instance));
}

// STUB: STUDIO 0x007b1e70
template<> void TypedPropertyDescriptor<RBX::TextureId>::setVariant(DescribedBase* instance, const Variant& value) const
{
	getset->setValue(instance, value.get<RBX::ContentId>());
}

// STUB: STUDIO 0x00803570
template<> int TypedPropertyDescriptor<RBX::TextureId>::getDataSize(const DescribedBase* instance) const
{
	return sizeof(RBX::TextureId) + getValue(instance).toString().size();
}

template<> bool TypedPropertyDescriptor<RBX::TextureId>::hasStringValue() const
{
	return true;
}

template<> std::string TypedPropertyDescriptor<RBX::TextureId>::getStringValue(const DescribedBase* instance) const
{
	return getValue(instance).toString();
}

// STUB: STUDIO 0x009387c0
template<> bool TypedPropertyDescriptor<RBX::TextureId>::setStringValue(DescribedBase* instance, const std::string& text) const
{
	setValue(instance, RBX::TextureId(text));
	return true;
}

// STUB: STUDIO 0x007fb230
template<> void TypedPropertyDescriptor<RBX::TextureId>::readValue(DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const
{
	if (!element->isXsiNil())
	{
		RBX::TextureId value;
		if (element->getValue(static_cast<RBX::ContentId&>(value)))
			setValue(instance, value);
	}
}

// STUB: STUDIO 0x007fb300
template<> void TypedPropertyDescriptor<RBX::TextureId>::writeValue(const DescribedBase* instance, XmlElement* element) const
{
	element->setValue(static_cast<const RBX::ContentId&>(getValue(instance)));
}

template<> const Type& Type::getSingleton<RBX::MeshId>()
{
	return Type::getSingleton<RBX::ContentId>();
}

// STUB: STUDIO 0x007ff7b0
template<> void TypedPropertyDescriptor<RBX::MeshId>::getVariant(const DescribedBase* instance, Variant& value) const
{
	value = RBX::ContentId(getset->getValue(instance));
}

// STUB: STUDIO 0x007ff920
template<> void TypedPropertyDescriptor<RBX::MeshId>::setVariant(DescribedBase* instance, const Variant& value) const
{
	getset->setValue(instance, value.get<RBX::ContentId>());
}

template<> int TypedPropertyDescriptor<RBX::MeshId>::getDataSize(const DescribedBase* instance) const
{
	return sizeof(RBX::MeshId) + getValue(instance).toString().size();
}

template<> bool TypedPropertyDescriptor<RBX::MeshId>::hasStringValue() const
{
	return true;
}

template<> std::string TypedPropertyDescriptor<RBX::MeshId>::getStringValue(const DescribedBase* instance) const
{
	return getValue(instance).toString();
}

template<> bool TypedPropertyDescriptor<RBX::MeshId>::setStringValue(DescribedBase* instance, const std::string& text) const
{
	setValue(instance, RBX::MeshId(text));
	return true;
}

template<> void TypedPropertyDescriptor<RBX::MeshId>::readValue(DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const
{
	if (!element->isXsiNil())
	{
		RBX::MeshId value;
		if (element->getValue(static_cast<RBX::ContentId&>(value)))
			setValue(instance, value);
	}
}

template<> void TypedPropertyDescriptor<RBX::MeshId>::writeValue(const DescribedBase* instance, XmlElement* element) const
{
	element->setValue(static_cast<const RBX::ContentId&>(getValue(instance)));
}

template<> const Type& Type::getSingleton<RBX::AnimationId>()
{
	return Type::getSingleton<RBX::ContentId>();
}

// STUB: STUDIO 0x007fa710
template<> void TypedPropertyDescriptor<RBX::AnimationId>::getVariant(const DescribedBase* instance, Variant& value) const
{
	value = RBX::ContentId(getset->getValue(instance));
}

// STUB: STUDIO 0x007fa910
template<> void TypedPropertyDescriptor<RBX::AnimationId>::setVariant(DescribedBase* instance, const Variant& value) const
{
	getset->setValue(instance, value.get<RBX::ContentId>());
}

template<> int TypedPropertyDescriptor<RBX::AnimationId>::getDataSize(const DescribedBase* instance) const
{
	return sizeof(RBX::AnimationId) + getValue(instance).toString().size();
}

template<> bool TypedPropertyDescriptor<RBX::AnimationId>::hasStringValue() const
{
	return true;
}

template<> std::string TypedPropertyDescriptor<RBX::AnimationId>::getStringValue(const DescribedBase* instance) const
{
	return getValue(instance).toString();
}

template<> bool TypedPropertyDescriptor<RBX::AnimationId>::setStringValue(DescribedBase* instance, const std::string& text) const
{
	setValue(instance, RBX::AnimationId(text));
	return true;
}

template<> void TypedPropertyDescriptor<RBX::AnimationId>::readValue(DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const
{
	if (!element->isXsiNil())
	{
		RBX::AnimationId value;
		if (element->getValue(static_cast<RBX::ContentId&>(value)))
			setValue(instance, value);
	}
}

template<> void TypedPropertyDescriptor<RBX::AnimationId>::writeValue(const DescribedBase* instance, XmlElement* element) const
{
	element->setValue(static_cast<const RBX::ContentId&>(getValue(instance)));
}

} } // namespace
