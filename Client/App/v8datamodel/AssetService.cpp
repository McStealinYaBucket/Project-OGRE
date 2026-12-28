/* App/v8datamodel/AssetService.cpp -- October 2013 STUB (sName + empty reflection).
   TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/AssetService.h"

namespace RBX {
	const char* const sAssetService = "AssetService";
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

// FUNCTION: PLAYER 0x00849670
// FUNCTION: STUDIO 0x009837e0
template<>
EnumDesc<AssetService::AccessType>::EnumDesc()
	: EnumDescriptor("AccessType", typeid(AssetService::AccessType))
{
	addPair(AssetService::ME, "Me");
	addPair(AssetService::FRIENDS, "Friends");
	addPair(AssetService::EVERYONE, "Everyone");
	addPair(AssetService::INVITEONLY, "InviteOnly");
}

template<>
const Type& Type::getSingleton<AssetService::AccessType>()
{
	return EnumDesc<AssetService::AccessType>::singleton();
}

template<> EnumRegistrar<AssetService::AccessType> EnumRegistrar<AssetService::AccessType>::registrar(0);
template<> TypeRegistrar<AssetService::AccessType> TypeRegistrar<AssetService::AccessType>::registrar(0);

} // namespace Reflection
} // namespace RBX

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::BoundFuncDesc<AssetService, void(std::string)> func_SetPlaceAccessUrl(&AssetService::setPlaceAccessUrl, "SetPlaceAccessUrl", "accessUrl", Security::LocalUser);
static Reflection::BoundFuncDesc<AssetService, void(std::string)> func_SetAssetRevertUrl(&AssetService::setAssetRevertUrl, "SetAssetRevertUrl", "revertUrl", Security::LocalUser);
static Reflection::BoundFuncDesc<AssetService, void(std::string)> func_SetAssetVersionsUrl(&AssetService::setAssetVersionsUrl, "SetAssetVersionsUrl", "versionsUrl", Security::LocalUser);
static Reflection::BoundYieldFuncDesc<AssetService, bool(int, int)> func_RevertAsset(&AssetService::revertAsset, "RevertAsset", "placeId", "versionNumber", Security::None);
static Reflection::BoundYieldFuncDesc<AssetService, bool(int, RBX::AssetService::AccessType, boost::shared_ptr<std::vector<RBX::Reflection::Variant> const>)> func_SetPlacePermissions(&AssetService::setPlacePermissions, "SetPlacePermissions", "placeId", "accessType", (RBX::AssetService::AccessType)2, "inviteList", boost::shared_ptr<std::vector<RBX::Reflection::Variant> const>(), Security::None);
static Reflection::BoundYieldFuncDesc<AssetService, int(int)> func_GetCreatorAssetID(&AssetService::getCreatorAssetID, "GetCreatorAssetID", "creationID", Security::None);

void AssetService::setPlaceAccessUrl(std::string arg1)
{
}

void AssetService::setAssetRevertUrl(std::string arg1)
{
}

void AssetService::setAssetVersionsUrl(std::string arg1)
{
}

// STUB: STUDIO 0x00984c40
void AssetService::revertAsset(int arg1, int arg2, boost::function<void(bool)> resumeFunction, boost::function<void(std::string)> errorFunction)
{
}

// STUB: STUDIO 0x00984f00
void AssetService::setPlacePermissions(int arg1, RBX::AssetService::AccessType arg2, boost::shared_ptr<std::vector<RBX::Reflection::Variant> const> arg3, boost::function<void(bool)> resumeFunction, boost::function<void(std::string)> errorFunction)
{
}

// STUB: STUDIO 0x009853c0
void AssetService::getCreatorAssetID(int arg1, boost::function<void(int)> resumeFunction, boost::function<void(std::string)> errorFunction)
{
}
}
