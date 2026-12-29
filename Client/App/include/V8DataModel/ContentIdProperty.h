/* ContentIdProperty.h -- October 2013. TextureId, MeshId and AnimationId properties: included by the files that define some. */
#pragma once

#include "reflection/reflection.h"
#include "Util/ContentId.h"

namespace RBX { namespace Reflection {

	template<> void TypedPropertyDescriptor<RBX::TextureId>::getVariant(const DescribedBase* instance, Variant& value) const;
	template<> void TypedPropertyDescriptor<RBX::TextureId>::setVariant(DescribedBase* instance, const Variant& value) const;
	template<> int TypedPropertyDescriptor<RBX::TextureId>::getDataSize(const DescribedBase* instance) const;
	template<> bool TypedPropertyDescriptor<RBX::TextureId>::hasStringValue() const;
	template<> std::string TypedPropertyDescriptor<RBX::TextureId>::getStringValue(const DescribedBase* instance) const;
	template<> bool TypedPropertyDescriptor<RBX::TextureId>::setStringValue(DescribedBase* instance, const std::string& text) const;
	template<> void TypedPropertyDescriptor<RBX::TextureId>::readValue(DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const;
	template<> void TypedPropertyDescriptor<RBX::TextureId>::writeValue(const DescribedBase* instance, XmlElement* element) const;
	template<> const Type& Type::getSingleton<RBX::TextureId>();

	template<> void TypedPropertyDescriptor<RBX::MeshId>::getVariant(const DescribedBase* instance, Variant& value) const;
	template<> void TypedPropertyDescriptor<RBX::MeshId>::setVariant(DescribedBase* instance, const Variant& value) const;
	template<> int TypedPropertyDescriptor<RBX::MeshId>::getDataSize(const DescribedBase* instance) const;
	template<> bool TypedPropertyDescriptor<RBX::MeshId>::hasStringValue() const;
	template<> std::string TypedPropertyDescriptor<RBX::MeshId>::getStringValue(const DescribedBase* instance) const;
	template<> bool TypedPropertyDescriptor<RBX::MeshId>::setStringValue(DescribedBase* instance, const std::string& text) const;
	template<> void TypedPropertyDescriptor<RBX::MeshId>::readValue(DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const;
	template<> void TypedPropertyDescriptor<RBX::MeshId>::writeValue(const DescribedBase* instance, XmlElement* element) const;
	template<> const Type& Type::getSingleton<RBX::MeshId>();

	template<> void TypedPropertyDescriptor<RBX::AnimationId>::getVariant(const DescribedBase* instance, Variant& value) const;
	template<> void TypedPropertyDescriptor<RBX::AnimationId>::setVariant(DescribedBase* instance, const Variant& value) const;
	template<> int TypedPropertyDescriptor<RBX::AnimationId>::getDataSize(const DescribedBase* instance) const;
	template<> bool TypedPropertyDescriptor<RBX::AnimationId>::hasStringValue() const;
	template<> std::string TypedPropertyDescriptor<RBX::AnimationId>::getStringValue(const DescribedBase* instance) const;
	template<> bool TypedPropertyDescriptor<RBX::AnimationId>::setStringValue(DescribedBase* instance, const std::string& text) const;
	template<> void TypedPropertyDescriptor<RBX::AnimationId>::readValue(DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const;
	template<> void TypedPropertyDescriptor<RBX::AnimationId>::writeValue(const DescribedBase* instance, XmlElement* element) const;
	template<> const Type& Type::getSingleton<RBX::AnimationId>();

} } // namespace
