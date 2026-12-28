/* App/v8datamodel/BadgeService.cpp -- October 2013 STUB (sName + empty reflection).
   TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/BadgeService.h"

namespace RBX {
	const char* const sBadgeService = "BadgeService";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

namespace RBX {
// STUB: PLAYER 0x007f9950
// STUB: STUDIO 0x009036f0
BadgeService::BadgeService()
{
		setName("BadgeService");

}

BadgeService::~BadgeService()
{
}
}

#include "Network/Players.h"
#include "Util/Http.h"
#include "V8DataModel/Workspace.h"
#include "decomp.h"
// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::BoundYieldFuncDesc<BadgeService, bool(int, int)> func_UserHasBadge(&BadgeService::userHasBadge, "UserHasBadge", "userId", "badgeId", Security::None);
static Reflection::BoundYieldFuncDesc<BadgeService, bool(int, int)> func_AwardBadge(&BadgeService::awardBadge, "AwardBadge", "userId", "badgeId", Security::None);
static Reflection::BoundYieldFuncDesc<BadgeService, bool(int)> func_IsDisabled(&BadgeService::isDisabled, "IsDisabled", "badgeId", Security::None);
static Reflection::BoundYieldFuncDesc<BadgeService, bool(int)> func_IsLegal(&BadgeService::isLegal, "IsLegal", "badgeId", Security::None);
static Reflection::BoundFuncDesc<BadgeService, void(int)> func_SetHasBadgeCooldown(&BadgeService::setHasBadgeCooldown, "SetHasBadgeCooldown", "seconds", Security::LocalUser);
static Reflection::BoundFuncDesc<BadgeService, void(int)> func_SetPlaceId(&BadgeService::setPlaceId, "SetPlaceId", "placeId", Security::LocalUser);
static Reflection::BoundFuncDesc<BadgeService, void(std::string)> func_SetAwardBadgeUrl(&BadgeService::setAwardBadgeUrl, "SetAwardBadgeUrl", "url", Security::LocalUser);
static Reflection::BoundFuncDesc<BadgeService, void(std::string)> func_SetHasBadgeUrl(&BadgeService::setHasBadgeUrl, "SetHasBadgeUrl", "url", Security::LocalUser);
static Reflection::BoundFuncDesc<BadgeService, void(std::string)> func_SetDisabledUrl(&BadgeService::setIsBadgeDisabledUrl, "SetIsBadgeDisabledUrl", "url", Security::LocalUser);
static Reflection::BoundFuncDesc<BadgeService, void(std::string)> func_SetLegalUrl(&BadgeService::setIsBadgeLegalUrl, "SetIsBadgeLegalUrl", "url", Security::LocalUser);
static Reflection::RemoteEventDesc<BadgeService, void (std::string)> event_BadgeAwarded(&BadgeService::badgeAwardedSignal, "BadgeAwarded", "message", Security::RobloxScript, Reflection::RemoteEventCommon::SCRIPTING, (Reflection::RemoteEventCommon::Behavior)0);

// STUB: PLAYER 0x007f8e90
// STUB: STUDIO 0x00902c30
void BadgeService::userHasBadge(int arg1, int arg2, boost::function<void(bool)> resumeFunction, boost::function<void(std::string)> errorFunction)
{
	STUB(0x902c30);
}

// STUB: PLAYER 0x007f93a0
// STUB: STUDIO 0x00903140
void BadgeService::awardBadge(int arg1, int arg2, boost::function<void(bool)> resumeFunction, boost::function<void(std::string)> errorFunction)
{
	STUB(0x903140);
}

// STUB: PLAYER 0x007f8380
// STUB: STUDIO 0x00902120
void BadgeService::isDisabled(int arg1, boost::function<void(bool)> resumeFunction, boost::function<void(std::string)> errorFunction)
{
	STUB(0x902120);
}

// STUB: PLAYER 0x007f8780
// STUB: STUDIO 0x00902520
void BadgeService::isLegal(int arg1, boost::function<void(bool)> resumeFunction, boost::function<void(std::string)> errorFunction)
{
	STUB(0x902520);
}

// STUB: PLAYER 0x005f0fc0
// STUB: STUDIO 0x006896d0
void BadgeService::setHasBadgeCooldown(int arg1)
{
	STUB(0x6896d0);
}

// STUB: PLAYER 0x007f3a00
// STUB: STUDIO 0x008fd860
void BadgeService::setPlaceId(int arg1)
{
	STUB(0x8fd860);
}

void BadgeService::setAwardBadgeUrl(std::string arg1)
{
	STUB(0x7f0000c4);
}

void BadgeService::setHasBadgeUrl(std::string arg1)
{
	STUB(0x7f0000c5);
}

void BadgeService::setIsBadgeDisabledUrl(std::string arg1)
{
	STUB(0x7f0000c6);
}

void BadgeService::setIsBadgeLegalUrl(std::string arg1)
{
	STUB(0x7f0000c7);
}
}

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX {
}
