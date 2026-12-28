/* ChatService.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
#include "stdafx.h"

#include "V8DataModel/ChatService.h"
#include "V8DataModel/PartInstance.h"
#include "V8DataModel/Workspace.h"
//- #include "V8Datamodel/HttpRbxApiService.h"
#include "v8xml/WebParser.h"
#include "V8DataModel/DataModel.h"
#include "Util/Http.h"

//- #include "Util/RobloxGoogleAnalytics.h"

//- #include "network/WebChatFilter.h"
#include "Network/Players.h"
#include "decomp.h"
#include "V8Tree/Instance.h"
#include "decomp.h"


// Reflection descriptors, from the 2013 initializers
namespace RBX {
static Reflection::BoundFuncDesc<ChatService, void(boost::shared_ptr<RBX::Instance>, std::string, RBX::ChatService::ChatColor)> func_chat(&ChatService::chat_reflected, "Chat", "partOrCharacter", "message", "color", (RBX::ChatService::ChatColor)0, Security::None);
}

DYNAMIC_FASTFLAG(UseComSiftUpdatedWebChatFilterParamsAndHeader)

namespace RBX
{
const char* const sChatService = "Chat";




namespace Reflection {
//- template<>
//- EnumDesc<ChatService::ChatColor>::EnumDesc()
//- :EnumDescriptor("ChatColor")
//- {
//- STUB(0x7d00026e);
//- }

template<>
ChatService::ChatColor& Variant::convert<ChatService::ChatColor>(void)
{
	return genericConvert<ChatService::ChatColor>();
}
}//namespace Reflection

template<>
bool RBX::StringConverter<ChatService::ChatColor>::convertToValue(const std::string& text, ChatService::ChatColor& value)
{
	return Reflection::EnumDesc<ChatService::ChatColor>::singleton().convertToValue(text.c_str(),value);
}
ChatService::ChatService()
{
	setName(sChatService);
}

// STUB: PLAYER 0x008024b0
// STUB: STUDIO 0x008f1660
void ChatService::chat(shared_ptr<Instance> instance, std::string message, ChatService::ChatColor chatColor)
{
	STUB(0x7d00000f);
}

//- void ChatService::gotFilteredStringSuccess(std::string response, Network::Player* player, boost::function<void(std::string)> resumeFunction, boost::function<void(std::string)> errorFunction)
//- {
//- STUB(0x7d00026c);
//- }

void ChatService::gotFilterStringError(std::string error, boost::function<void(std::string)> errorFunction)
{
	errorFunction(error);
}

static void sendFilterChatStats(int placeId)
{
	STUB(0x7d000081);
}

void ChatService::filterStringForPlayer(std::string stringToFilter, shared_ptr<Instance> playerToFilterFor, boost::function<void(std::string)> resumeFunction, boost::function<void(std::string)> errorFunction)
{
	STUB(0x7d000080);
}

}

// Ours only (not in the 2016 file)
namespace RBX {
void ChatService::chat_reflected(boost::shared_ptr<RBX::Instance> arg1, std::string arg2, RBX::ChatService::ChatColor arg3)
{
	STUB(0x7f000002);
}
}

#include "reflection/EnumConverter.h"
namespace RBX { namespace Reflection {

template<> EnumRegistrar<RBX::ChatService::ChatColor> EnumRegistrar<RBX::ChatService::ChatColor>::registrar(0);
template<> TypeRegistrar<RBX::ChatService::ChatColor> TypeRegistrar<RBX::ChatService::ChatColor>::registrar(0);
} }
