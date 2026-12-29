/* App/v8tree/VariantConvert.cpp -- October 2013. Variant::convert for the types whose own file does not define it yet.
   The ones without a text form just insist on the type, as 2013's genericConvert does when no string conversion exists. */
#include "stdafx.h"

#include "reflection/reflection.h"
#include "reflection/EnumConverter.h"
#include "Network/Player.h"
#include "Network/Players.h"
#include "script/ThreadRef.h"
#include "Util/Region3.h"
#include "Util/Region3int16.h"
#include "Util/SoundService.h"
#include "V8DataModel/GuiService.h"
#include "V8DataModel/StarterGuiService.h"
#include "V8Tree/Instance.h"
#include "Util/NormalId.h"

namespace RBX { namespace Reflection {

template<typename T>
static T& castOrThrow(Variant& value)
{
	if (value.isType<T>())
		return value.cast<T>();
	throw RBX::runtime_error("Unable to cast %s to %s", value.type().tag.str.c_str(), typeid(T).name());
}

template<>
G3D::Vector3int16& Variant::convert<G3D::Vector3int16>(void)
{
	return genericConvert<G3D::Vector3int16>();
}

template<>
Region3& Variant::convert<Region3>(void)
{
	return genericConvert<Region3>();
}

template<>
Region3int16& Variant::convert<Region3int16>(void)
{
	return genericConvert<Region3int16>();
}

template<>
G3D::Vector3::Axis& Variant::convert<G3D::Vector3::Axis>(void)
{
	return genericConvert<G3D::Vector3::Axis>();
}

template<>
GuiService::CenterDialogType& Variant::convert<GuiService::CenterDialogType>(void)
{
	return castOrThrow<GuiService::CenterDialogType >(*this);
}

template<>
GuiService::SpecialKey& Variant::convert<GuiService::SpecialKey>(void)
{
	return castOrThrow<GuiService::SpecialKey >(*this);
}

template<>
Instance::SaveFilter& Variant::convert<Instance::SaveFilter>(void)
{
	return castOrThrow<Instance::SaveFilter >(*this);
}

template<>
Network::Player::MembershipType& Variant::convert<Network::Player::MembershipType>(void)
{
	return castOrThrow<Network::Player::MembershipType >(*this);
}

template<>
Network::Players::ChatOption& Variant::convert<Network::Players::ChatOption>(void)
{
	return castOrThrow<Network::Players::ChatOption >(*this);
}

template<>
NormalId& Variant::convert<NormalId>(void)
{
	return genericConvert<NormalId>();
}

template<>
SoundType& Variant::convert<SoundType>(void)
{
	return castOrThrow<SoundType >(*this);
}

template<>
StarterGuiService::CoreGuiType& Variant::convert<StarterGuiService::CoreGuiType>(void)
{
	return castOrThrow<StarterGuiService::CoreGuiType >(*this);
}


template<>
G3D::Rect2D& Variant::convert<G3D::Rect2D >(void)
{
	return castOrThrow<G3D::Rect2D >(*this);
}

template<>
Lua::WeakFunctionRef& Variant::convert<Lua::WeakFunctionRef >(void)
{
	return castOrThrow<Lua::WeakFunctionRef >(*this);
}

template<>
shared_ptr<const Instances>& Variant::convert<shared_ptr<const Instances> >(void)
{
	return castOrThrow<shared_ptr<const Instances> >(*this);
}

template<>
shared_ptr<const Tuple>& Variant::convert<shared_ptr<const Tuple> >(void)
{
	return castOrThrow<shared_ptr<const Tuple> >(*this);
}

} }
