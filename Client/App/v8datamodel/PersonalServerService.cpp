/* App/v8datamodel/PersonalServerService.cpp -- October 2013 STUB (sName + empty reflection).
   TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/PersonalServerService.h"

namespace RBX {
	const char* const sPersonalServerService = "PersonalServerService";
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

// FUNCTION: PLAYER 0x007a71d0
// FUNCTION: STUDIO 0x008c3790
template<>
EnumDesc<PersonalServerService::PrivilegeType>::EnumDesc()
	: EnumDescriptor("PrivilegeType", typeid(PersonalServerService::PrivilegeType))
{
	addPair(PersonalServerService::PRIVILEGE_OWNER, "Owner");
	addPair(PersonalServerService::PRIVILEGE_ADMIN, "Admin");
	addPair(PersonalServerService::PRIVILEGE_MEMBER, "Member");
	addPair(PersonalServerService::PRIVILEGE_VISITOR, "Visitor");
	addPair(PersonalServerService::PRIVILEGE_BANNED, "Banned");
}

template<>
const Type& Type::getSingleton<PersonalServerService::PrivilegeType>()
{
	return EnumDesc<PersonalServerService::PrivilegeType>::singleton();
}

template<> EnumRegistrar<PersonalServerService::PrivilegeType> EnumRegistrar<PersonalServerService::PrivilegeType>::registrar(0);
template<> TypeRegistrar<PersonalServerService::PrivilegeType> TypeRegistrar<PersonalServerService::PrivilegeType>::registrar(0);

} // namespace Reflection
} // namespace RBX

#include "Network/Player.h"
#include "decomp.h"
// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
#include "V8Tree/Instance.h"
namespace RBX {
static Reflection::BoundFuncDesc<PersonalServerService, void(std::string)> func_SetPersonalServerGetRankUrl(&PersonalServerService::setPersonalServerGetRankUrl, "SetPersonalServerGetRankUrl", "personalServerGetRankUrl", Security::LocalUser);
static Reflection::BoundFuncDesc<PersonalServerService, void(std::string)> func_SetPersonalServerSetRankUrl(&PersonalServerService::setPersonalServerSetRankUrl, "SetPersonalServerSetRankUrl", "personalServerSetRankUrl", Security::LocalUser);
static Reflection::BoundFuncDesc<PersonalServerService, void(std::string)> func_SetPersonalServerBuildToolsUrl(&PersonalServerService::setPersonalServerRoleSetsUrl, "SetPersonalServerRoleSetsUrl", "personalServerRoleSetsUrl", Security::LocalUser);
static Reflection::BoundFuncDesc<PersonalServerService, void(boost::shared_ptr<RBX::Instance>)> func_Promote(&PersonalServerService::promote, "Promote", "player", Security::RobloxScript);
static Reflection::BoundFuncDesc<PersonalServerService, void(boost::shared_ptr<RBX::Instance>)> func_Demote(&PersonalServerService::demote, "Demote", "player", Security::RobloxScript);
static Reflection::BoundYieldFuncDesc<PersonalServerService, std::string(int)> func_GetRoleSets(&PersonalServerService::getWebRoleSets, "GetRoleSets", "placeId", Security::RobloxScript);
static Reflection::PropDescriptor<PersonalServerService, std::string> prop_roleSets("RoleSets", "Behavior", &PersonalServerService::getRoleSets, &PersonalServerService::setRoleSets, Reflection::PropertyDescriptor::SCRIPTING, Security::RobloxScript);

void PersonalServerService::setPersonalServerGetRankUrl(std::string arg1)
{
	STUB(0x7f000035);
}

void PersonalServerService::setPersonalServerSetRankUrl(std::string arg1)
{
	STUB(0x7f000036);
}

void PersonalServerService::setPersonalServerRoleSetsUrl(std::string arg1)
{
	STUB(0x7f000037);
}

// STUB: PLAYER 0x007a6f80
// STUB: STUDIO 0x008c3530
void PersonalServerService::promote(boost::shared_ptr<RBX::Instance> arg1)
{
	STUB(0x8c3530);
}

// STUB: PLAYER 0x007a7030
// STUB: STUDIO 0x008c35e0
void PersonalServerService::demote(boost::shared_ptr<RBX::Instance> arg1)
{
	STUB(0x8c35e0);
}

// STUB: PLAYER 0x007a7c30
// STUB: STUDIO 0x008c4120
void PersonalServerService::getWebRoleSets(int arg1, boost::function<void(std::string)> resumeFunction, boost::function<void(std::string)> errorFunction)
{
	STUB(0x8c4120);
}

void PersonalServerService::setRoleSets(std::string value)
{
	STUB(0x7f000038);
}

std::string PersonalServerService::getRoleSets() const
{
	STUB(0x7f000039);
	return std::string();
}
}

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX {

}
