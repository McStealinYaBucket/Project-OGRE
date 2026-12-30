/* PersonalServerService.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
#include "stdafx.h"

#include "V8DataModel/PersonalServerService.h"
#include "Util/LuaWebService.h"
#include "Network/Players.h"
#include "reflection/enumconverter.h"
#include "Network/Player.h"
#include "decomp.h"
#include "V8Tree/Instance.h"
#include "decomp.h"


// Reflection descriptors, from the 2013 initializers
namespace RBX {
static Reflection::BoundFuncDesc<PersonalServerService, void(std::string)> func_SetPersonalServerGetRankUrl(&PersonalServerService::setPersonalServerGetRankUrl, "SetPersonalServerGetRankUrl", "personalServerGetRankUrl", Security::LocalUser);
static Reflection::BoundFuncDesc<PersonalServerService, void(std::string)> func_SetPersonalServerSetRankUrl(&PersonalServerService::setPersonalServerSetRankUrl, "SetPersonalServerSetRankUrl", "personalServerSetRankUrl", Security::LocalUser);
static Reflection::BoundFuncDesc<PersonalServerService, void(std::string)> func_SetPersonalServerBuildToolsUrl(&PersonalServerService::setPersonalServerRoleSetsUrl, "SetPersonalServerRoleSetsUrl", "personalServerRoleSetsUrl", Security::LocalUser);
static Reflection::BoundFuncDesc<PersonalServerService, void(boost::shared_ptr<RBX::Instance>)> func_Promote(&PersonalServerService::promote, "Promote", "player", Security::RobloxScript);
static Reflection::BoundFuncDesc<PersonalServerService, void(boost::shared_ptr<RBX::Instance>)> func_Demote(&PersonalServerService::demote, "Demote", "player", Security::RobloxScript);
static Reflection::BoundYieldFuncDesc<PersonalServerService, std::string(int)> func_GetRoleSets(&PersonalServerService::getWebRoleSets, "GetRoleSets", "placeId", Security::RobloxScript);
static Reflection::PropDescriptor<PersonalServerService, std::string> prop_roleSets("RoleSets", "Behavior", &PersonalServerService::getRoleSets, &PersonalServerService::setRoleSets, Reflection::PropertyDescriptor::SCRIPTING, Security::RobloxScript);
}

namespace RBX
{
const char* const sPersonalServerService = "PersonalServerService";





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
PersonalServerService::PrivilegeType& Variant::convert<PersonalServerService::PrivilegeType>(void)
{
	return genericConvert<PersonalServerService::PrivilegeType>();
}
}//namespace Reflection

template<>
bool StringConverter<PersonalServerService::PrivilegeType>::convertToValue(const std::string& text, PersonalServerService::PrivilegeType& value)
{
	return Reflection::EnumDesc<PersonalServerService::PrivilegeType>::singleton().convertToValue(text.c_str(),value);
}

PersonalServerService::PersonalServerService(void)
	: personalServerGetRankUrl("")
	, personalServerSetRankUrl("")
	, personalServerRoleSetsUrl("")
	, roleSets("")
{
	Instance::propArchivable.setValue(this, false);
}

void PersonalServerService::setPersonalServerGetRankUrl(std::string url)
{
	personalServerGetRankUrl = url;
}
void PersonalServerService::setPersonalServerSetRankUrl(std::string url)
{
	personalServerSetRankUrl = url;
}
void PersonalServerService::setPersonalServerRoleSetsUrl(std::string url)
{
	personalServerRoleSetsUrl = url;
}
template<typename ResultType>
void PersonalServerService::dispatchRequest(const std::string& url, boost::function<void(ResultType)> resumeFunction, boost::function<void(std::string)> errorFunction)
{
	STUB(0x7d000118);
}

// FUNCTION: PLAYER 0x007a7c30
// FUNCTION: STUDIO 0x008c4120
void PersonalServerService::getWebRoleSets(int placeId, boost::function<void(std::string)> resumeFunction, boost::function<void(std::string)> errorFunction)
{
	if(personalServerRoleSetsUrl.empty())
		errorFunction("No personalServerRoleSetsUrl set");
	else if(!Network::Players::backendProcessing(this))
		errorFunction("getWebRoleSets should only be called from gameserver");
	else
	{
		std::string url(RBX::format(personalServerRoleSetsUrl.c_str(), placeId));
		dispatchRequest(url, resumeFunction, errorFunction);
	}
}

void PersonalServerService::moveToRank(Network::Player* player, int rank)
{
	player->setPersonalServerRank(rank);
}

// FUNCTION: PLAYER 0x007a7e60
// FUNCTION: STUDIO 0x008c4350
void PersonalServerService::getRank(Network::Player* player, int placeId, boost::function<void(std::string)> resumeFunction, boost::function<void(std::string)> errorFunction)
{
	if(personalServerGetRankUrl.empty())
		errorFunction("No personalServerGetRankUrl set");
	else
	{
		std::string url(RBX::format(personalServerGetRankUrl.c_str(), placeId, player->getUserID()));
	    dispatchRequest(url, resumeFunction, errorFunction);
	}
}

// STUB: PLAYER 0x007a8060
// STUB: STUDIO 0x008c4550
void PersonalServerService::setRank(Network::Player* player, int placeId, int newRank, boost::function<void(bool)> resumeFunction, boost::function<void(std::string)> errorFunction)
{
	if(personalServerSetRankUrl.empty())
		errorFunction("No personalServerSetRankUrl set");
	else
	{
		std::string url(RBX::format(personalServerSetRankUrl.c_str(), placeId, player->getUserID(), newRank));
	    dispatchRequest(url, resumeFunction, errorFunction);
	}
}

void PersonalServerService::setPrivilege(Network::Player* player, PrivilegeType privilegeType)
{
	moveToRank(player,(int) privilegeType);
}

int PersonalServerService::getCurrentPrivilege(int rank)
{
	if(rank < PRIVILEGE_VISITOR)
		return PRIVILEGE_BANNED;
	else if( (rank >= PRIVILEGE_VISITOR) && (rank < PRIVILEGE_MEMBER) )
		return PRIVILEGE_VISITOR;
	else if( (rank >= PRIVILEGE_MEMBER) && (rank < PRIVILEGE_ADMIN) )
		return PRIVILEGE_MEMBER;
	else if( (rank >= PRIVILEGE_ADMIN) && (rank < PRIVILEGE_OWNER) )
		return PRIVILEGE_ADMIN;
	else if(rank >= PRIVILEGE_OWNER)
		return PRIVILEGE_OWNER;

	return rank;
}

int PersonalServerService::nextRankUp(int currentRank)
{
	switch(currentRank)
	{
	case PRIVILEGE_OWNER:
		return currentRank;
	case PRIVILEGE_ADMIN:
		return PRIVILEGE_OWNER;
	case PRIVILEGE_MEMBER:
		return PRIVILEGE_ADMIN;
	case PRIVILEGE_VISITOR:
		return PRIVILEGE_MEMBER;
	case PRIVILEGE_BANNED:
		return PRIVILEGE_VISITOR;
	default:
		return currentRank;
	}
}

int PersonalServerService::nextRankDown(int currentRank)
{
	switch(currentRank)
	{
	case PRIVILEGE_OWNER:
		return PRIVILEGE_ADMIN;
	case PRIVILEGE_ADMIN:
		return PRIVILEGE_MEMBER;
	case PRIVILEGE_MEMBER:
		return PRIVILEGE_VISITOR;
	case PRIVILEGE_VISITOR:
		return PRIVILEGE_BANNED;
	case PRIVILEGE_BANNED:
		return currentRank;
	default:
		return currentRank;
	}
}

// STUB: PLAYER 0x007a6f80
// STUB: STUDIO 0x008c3530
void PersonalServerService::promote(shared_ptr<Instance> instance)
{
	if(instance.get())
		if(Network::Player* player = dynamic_cast<Network::Player*>(instance.get()))
			moveToRank(player, nextRankUp(player->getPersonalServerRank()));
}
		
// STUB: PLAYER 0x007a7030
// STUB: STUDIO 0x008c35e0
void PersonalServerService::demote(shared_ptr<Instance> instance)
{
	if(instance.get())
		if(Network::Player* player = dynamic_cast<Network::Player*>(instance.get()))
			moveToRank(player, nextRankDown(player->getPersonalServerRank()));
}

}

// Ours only (not in the 2016 file)
namespace RBX {
//- void PersonalServerService::setRoleSets(std::string value)
//- {
//- STUB(0x7f000038);
//- }

//- std::string PersonalServerService::getRoleSets() const
//- {
//- STUB(0x7f000039);
//- return std::string();
//- }
}

#include "reflection/EnumConverter.h"
namespace RBX { namespace Reflection {

template<> EnumRegistrar<PersonalServerService::PrivilegeType> EnumRegistrar<PersonalServerService::PrivilegeType>::registrar(0);
template<> TypeRegistrar<PersonalServerService::PrivilegeType> TypeRegistrar<PersonalServerService::PrivilegeType>::registrar(0);
} }

// Template bodies this object emits that are the 2013 instructions (compared one by one, operands masked).

// TEMPLATE: PLAYER 0x008217f0
// TEMPLATE: STUDIO 0x00914ec0
// ?addPair@?$EnumDesc@W4PrivilegeType@PersonalServerService@RBX@@@Reflection@RBX@@AAEXW4PrivilegeType@PersonalServerService@3@PBD@Z

// TEMPLATE: STUDIO 0x00a61f60
// ?erase@?$_Tree@V?$_Tmap_traits@PBVName@RBX@@W4PrivilegeType@PersonalServerService@2@U?$less@PBVName@RBX@@@std@@V?$allocator@U?$pair@QBVName@RBX@@W4PrivilegeType@PersonalServerService@2@@std@@@6@$0A@@std@@@std@@QAE?AViterator@12@Vconst_iterator@12@0@Z

// TEMPLATE: STUDIO 0x00a623c0
// ?convertToValue@?$EnumDesc@W4PrivilegeType@PersonalServerService@RBX@@@Reflection@RBX@@UBE_NIAAVVariant@23@@Z

// TEMPLATE: PLAYER 0x009ac530
// TEMPLATE: STUDIO 0x00a635f0
// ?insert@?$_Tree@V?$_Tmap_traits@PBVName@RBX@@W4PrivilegeType@PersonalServerService@2@U?$less@PBVName@RBX@@@std@@V?$allocator@U?$pair@QBVName@RBX@@W4PrivilegeType@PersonalServerService@2@@std@@@6@$0A@@std@@@std@@QAE?AU?$pair@Viterator@?$_Tree@V?$_Tmap_traits@PBVName@RBX@@W4PrivilegeType@PersonalServerService@2@U?$less@PBVName@RBX@@@std@@V?$allocator@U?$pair@QBVName@RBX@@W4PrivilegeType@PersonalServerService@2@@std@@@6@$0A@@std@@@std@@_N@2@ABU?$pair@QBVName@RBX@@W4PrivilegeType@PersonalServerService@2@@2@@Z

// TEMPLATE: PLAYER 0x009ac5f0
// TEMPLATE: STUDIO 0x00a636b0
// ?insert@?$_Tree@V?$_Tmap_traits@PBVName@RBX@@W4PrivilegeType@PersonalServerService@2@U?$less@PBVName@RBX@@@std@@V?$allocator@U?$pair@QBVName@RBX@@W4PrivilegeType@PersonalServerService@2@@std@@@6@$0A@@std@@@std@@QAE?AViterator@12@Vconst_iterator@12@ABU?$pair@QBVName@RBX@@W4PrivilegeType@PersonalServerService@2@@2@@Z

// TEMPLATE: PLAYER 0x009ac760
// TEMPLATE: STUDIO 0x00a63850
// ??A?$map@PBVName@RBX@@W4PrivilegeType@PersonalServerService@2@U?$less@PBVName@RBX@@@std@@V?$allocator@U?$pair@QBVName@RBX@@W4PrivilegeType@PersonalServerService@2@@std@@@6@@std@@QAEAAW4PrivilegeType@PersonalServerService@RBX@@ABQBVName@4@@Z

// TEMPLATE: PLAYER 0x009aca10
// TEMPLATE: STUDIO 0x00a63b00
// ?push_back@?$vector@W4PrivilegeType@PersonalServerService@RBX@@V?$allocator@W4PrivilegeType@PersonalServerService@RBX@@@std@@@std@@QAEXABW4PrivilegeType@PersonalServerService@RBX@@@Z
