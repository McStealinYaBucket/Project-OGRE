/* App/v8datamodel/SocialService.cpp -- October 2013 STUB (sName + empty reflection).
   TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/SocialService.h"

namespace RBX {
	const char* const sSocialService = "SocialService";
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

// FUNCTION: PLAYER 0x007a5450
// FUNCTION: STUDIO 0x008b9b70
template<>
EnumDesc<SocialService::StuffType>::EnumDesc()
	: EnumDescriptor("Stuff", typeid(SocialService::StuffType))
{
	addPair(SocialService::HEADS_STUFF, "Heads");
	addPair(SocialService::FACES_STUFF, "Faces");
	addPair(SocialService::HATS_STUFF, "Hats");
	addPair(SocialService::T_SHIRTS_STUFF, "TShirts");
	addPair(SocialService::SHIRTS_STUFF, "Shirts");
	addPair(SocialService::PANTS_STUFF, "Pants");
	addPair(SocialService::GEARS_STUFF, "Gears");
	addPair(SocialService::TORSOS_STUFF, "Torsos");
	addPair(SocialService::LEFT_ARMS_STUFF, "LeftArms");
	addPair(SocialService::RIGHT_ARMS_STUFF, "RightArms");
	addPair(SocialService::LEFT_LEGS_STUFF, "LeftLegs");
	addPair(SocialService::RIGHT_LEGS_STUFF, "RightLegs");
	addPair(SocialService::BODIES_STUFF, "Bodies");
	addPair(SocialService::COSTUMES_STUFF, "Costumes");
}

template<>
const Type& Type::getSingleton<SocialService::StuffType>()
{
	return EnumDesc<SocialService::StuffType>::singleton();
}

template<> EnumRegistrar<SocialService::StuffType> EnumRegistrar<SocialService::StuffType>::registrar(0);
template<> TypeRegistrar<SocialService::StuffType> TypeRegistrar<SocialService::StuffType>::registrar(0);

} // namespace Reflection
} // namespace RBX

#include "decomp.h"
// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::BoundFuncDesc<SocialService, void(std::string)> func_SetFriendUrl(&SocialService::setFriendUrl, "SetFriendUrl", "friendUrl", Security::LocalUser);
static Reflection::BoundFuncDesc<SocialService, void(std::string)> func_SetBestFriendUrl(&SocialService::setBestFriendUrl, "SetBestFriendUrl", "bestFriendUrl", Security::LocalUser);
static Reflection::BoundFuncDesc<SocialService, void(std::string)> func_SetGroupUrl(&SocialService::setGroupUrl, "SetGroupUrl", "groupUrl", Security::LocalUser);
static Reflection::BoundFuncDesc<SocialService, void(std::string)> func_SetGroupRankUrl(&SocialService::setGroupRankUrl, "SetGroupRankUrl", "groupRankUrl", Security::LocalUser);
static Reflection::BoundFuncDesc<SocialService, void(std::string)> func_SetGroupRoleUrl(&SocialService::setGroupRoleUrl, "SetGroupRoleUrl", "groupRoleUrl", Security::LocalUser);
static Reflection::BoundFuncDesc<SocialService, void(std::string)> func_SetStuffUrl(&SocialService::setStuffUrl, "SetStuffUrl", "stuffUrl", Security::LocalUser);
static Reflection::BoundFuncDesc<SocialService, void(std::string)> func_SetPackageContentsUrl(&SocialService::setPackageContentsUrl, "SetPackageContentsUrl", "stuffUrl", Security::LocalUser);

void SocialService::setFriendUrl(std::string arg1)
{
	STUB(0x7f000059);
}

void SocialService::setBestFriendUrl(std::string arg1)
{
	STUB(0x7f00005a);
}

void SocialService::setGroupUrl(std::string arg1)
{
	STUB(0x7f00005b);
}

void SocialService::setGroupRankUrl(std::string arg1)
{
	STUB(0x7f00005c);
}

// STUB: PLAYER 0x007a5310
// STUB: STUDIO 0x008b9a60
void SocialService::setGroupRoleUrl(std::string arg1)
{
	STUB(0x8b9a60);
}

// STUB: PLAYER 0x007a5360
// STUB: STUDIO 0x008b9ab0
void SocialService::setStuffUrl(std::string arg1)
{
	STUB(0x8b9ab0);
}

// STUB: PLAYER 0x007a53b0
// STUB: STUDIO 0x008b9b00
void SocialService::setPackageContentsUrl(std::string arg1)
{
	STUB(0x8b9b00);
}
}

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX {




}
