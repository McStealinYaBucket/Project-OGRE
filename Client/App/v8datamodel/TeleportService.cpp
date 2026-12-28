/* TeleportService.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
#include "stdafx.h"

#include "V8DataModel/DataModel.h"
#include "v8datamodel/TeleportService.h"
#include "v8datamodel/TeleportCallback.h"
#include "V8DataModel/GameBasicSettings.h"
//- #include "v8datamodel/HttpRbxApiService.h"
#include "V8DataModel/InsertService.h"
#include "V8DataModel/ContentProvider.h"
#include "V8DataModel/HttpService.h"
#include "script/LuaSourceContainer.h"
#include "Util/http.h"
#include "util/RbxStringTable.h"

//- #include "VMProtect/VMProtectSDK.h"
#include "V8DataModel/Workspace.h"
#include "network/Player.h"
#include "network/Players.h"

//- #include "Util/RobloxGoogleAnalytics.h"
#include "v8xml/WebParser.h"
#include "V8DataModel/Script.h"

//- #include "RobloxServicesTools.h"
#include "decomp.h"
#include "decomp.h"


// Reflection descriptors, from the 2013 initializers
namespace RBX {
//- static Reflection::BoundFuncDesc<TeleportService, void(int, std::string)> func_TeleportToSpawnByName(&TeleportService::TeleportToSpawnByName, "TeleportToSpawnByName", "placeId", "spawnName", Security::None);
//- static Reflection::BoundFuncDesc<TeleportService, void(int)> func_Teleport(&TeleportService::Teleport, "Teleport", "placeId", Security::None);
static Reflection::BoundFuncDesc<TeleportService, void(int, std::string)> func_TeleportImpl(&TeleportService::teleportImpl, "TeleportImpl", "placeId", "spawnName", Security::RobloxScript);
static Reflection::BoundFuncDesc<TeleportService, void()> func_TeleportCancel(&TeleportService::TeleportCancel, "TeleportCancel", Security::RobloxScript);
}



using namespace RBX;

const char* const RBX::sTeleportService	= "TeleportService";









TeleportCallback *TeleportService::_callback = NULL;
std::string TeleportService::_spawnName;
std::string TeleportService::_baseUrl;
std::string TeleportService::_browserTrackerId;
bool TeleportService::_waitingForUserInput = false;

HeapValue<int> TeleportService::previousPlaceId(0);
HeapValue<int> TeleportService::previousCreatorId(0);
HeapValue<int> TeleportService::previousCreatorType(0);
bool TeleportService::teleported = false;
shared_ptr<Instance> TeleportService::customTeleportLoadingGui = shared_ptr<Instance>();
Reflection::Variant TeleportService::dataTable = Reflection::Variant();
TeleportService::SettingsMap TeleportService::settingsTable = TeleportService::SettingsMap();


namespace {
static void sendTeleportStats(const char* label)
{
	STUB(0x7d00014c);
}
}

static bool defCallback(std::string message, int placeId, std::string spawnName)
{
	return false;
}

static void defErrorCallback(std::string message)
{
}

// STUB: PLAYER 0x0072a5a0
// STUB: STUDIO 0x007d06f0
TeleportService::TeleportService() :
    confirmationCallback(defCallback),
	showErrorCallback(defErrorCallback),
    requestingTeleport(false),
    url(""),
    customizedTeleportUI(false)
{
	setName("Teleport Service");
}

static std::string ReadStringValue(shared_ptr<const Reflection::ValueTable> jsonResult, std::string name) 
{
    Reflection::ValueTable::const_iterator itData = jsonResult->find(name);
    if (itData != jsonResult->end())
    {
        return itData->second.get<std::string>();
    }
    else
    {
        throw std::runtime_error(RBX::format("Unexpected string result for %s", name.c_str()));
    }
}

static int ReadIntValue(shared_ptr<const Reflection::ValueTable> jsonResult, std::string name)
{
    Reflection::ValueTable::const_iterator itData = jsonResult->find(name);
    if (itData != jsonResult->end())
    {
        return itData->second.get<int>();
    }
    else
    {
        throw std::runtime_error(RBX::format("Unexpected int result for %s", name.c_str()));
    }
}

static shared_ptr<Instance> sanitizeCustomLoadingGui(shared_ptr<Instance> customLoadingGUI)
{
	if (customLoadingGUI)
	{
		shared_ptr<Instance> sanitizedCustomLoadingGUI = customLoadingGUI->clone(EngineCreator);
		customLoadingGUI->destroyDescendantsOfType<LuaSourceContainer>();
		return sanitizedCustomLoadingGUI;
	} 
	return shared_ptr<Instance>();
}

std::string &TeleportService::GetSpawnName()
{
	return _spawnName;
}

void TeleportService::ResetSpawnName()
{
	_spawnName = "";
}

void TeleportService::SetBaseUrl(const char *baseUrl)
{
	_baseUrl = std::string(baseUrl);
}

void TeleportService::SetBrowserTrackerId(const std::string& browserTrackerId)
{
	_browserTrackerId = browserTrackerId;
}

void TeleportService::SetCallback(TeleportCallback *callback) 
{ 
	_callback = callback; 
}

// STUB: PLAYER 0x00728440
// STUB: STUDIO 0x007ce420
void TeleportService::TeleportCancel()
{
    _waitingForUserInput = false;
    requestingTeleport = false;
}

void TeleportService::TeleportImpl(shared_ptr<const Reflection::ValueTable> teleportInfo, shared_ptr<Instance> customLoadingGUI)
{
	STUB(0x7d000053);
}

void TeleportService::TeleportThreadImpl(shared_ptr<const Reflection::ValueTable> teleportInfo)
{
	STUB(0x7d00014a);
}

void TeleportService::ServerTeleport(shared_ptr<Instance> characterOrPlayerInstance, shared_ptr<Reflection::ValueTable> teleportInfo, shared_ptr<Instance> customLoadingGUI)
{
	STUB(0x7d000149);
}

void TeleportService::Teleport(int placeId, shared_ptr<Instance> characterOrPlayerInstance, Reflection::Variant teleportData, shared_ptr<Instance> customLoadingGUI)
{
    TeleportToSpawnByName(placeId, "", characterOrPlayerInstance, teleportData, customLoadingGUI);
}

void TeleportService::TeleportToSpawnByName(int placeId, std::string spawnName, shared_ptr<Instance> characterOrPlayerInstance, Reflection::Variant teleportData, shared_ptr<Instance> customLoadingGUI)
{
	if (placeId <= 0)
	{
		StandardOut::singleton()->printf(MESSAGE_WARNING, "Cannot teleport to invalid place id %d. Aborting teleport.", placeId);
		return;
	}
	shared_ptr<Reflection::ValueTable> teleportInfo(new Reflection::ValueTable);
	(*teleportInfo)["placeId"]					= placeId;
	(*teleportInfo)["spawnName"]				= spawnName;
	(*teleportInfo)["instanceId"]				= std::string();
	(*teleportInfo)["reservedServerAccessCode"] = std::string();
	(*teleportInfo)["teleportType"]				= TeleportType_ToPlace;
	(*teleportInfo)["teleportData"]				= teleportData;

    bool isServer = Workspace::serverIsPresent(this);
    if (isServer)
    {
        ServerTeleport(characterOrPlayerInstance, teleportInfo, customLoadingGUI);
        return;
    }

    // client implementation begins

    if (!isServer)
    {
		customLoadingGUI = sanitizeCustomLoadingGui(customLoadingGUI);
        TeleportImpl(teleportInfo, customLoadingGUI);
    }
}

void TeleportService::ProcessGetPlayerPlaceInstanceResultsSuccess(std::string response, 
											boost::function<void(shared_ptr<const Reflection::Tuple>)> resumeFunction, boost::function<void(std::string)> errorFunction)
{
	STUB(0x7d000148);
}
void TeleportService::ProcessGetPlayerPlaceInstanceResultsError(std::string error, boost::function<void(std::string)> errorFunction)
{
	// if user is offline or the response will be HTTP 500 which will be treated as exception
	DataModel* dm = DataModel::get(this);
	dm->submitTask(boost::bind(errorFunction, error), DataModelJob::Write);
}

void TeleportService::GetPlayerPlaceInstanceAsync(int playerId, boost::function<void(shared_ptr<const Reflection::Tuple>)> resumeFunction, boost::function<void(std::string)> errorFunction)
{
	STUB(0x7d000147);
}

void TeleportService::TeleportToPlaceInstance(int placeId, std::string instanceId, shared_ptr<Instance> characterOrPlayerInstance, std::string spawnName, Reflection::Variant teleportData, shared_ptr<Instance> customLoadingGUI)
{
	shared_ptr<Reflection::ValueTable> teleportInfo(new Reflection::ValueTable);
	(*teleportInfo)["placeId"]					= placeId;
	(*teleportInfo)["spawnName"]				= spawnName;
	(*teleportInfo)["instanceId"]				= instanceId;
	(*teleportInfo)["reservedServerAccessCode"] = std::string();
	(*teleportInfo)["teleportType"]				= TeleportType_ToInstance;
	(*teleportInfo)["teleportData"]				= teleportData;

    bool isServer = Workspace::serverIsPresent(this);
    if (isServer)
    {
        ServerTeleport(characterOrPlayerInstance, teleportInfo, customLoadingGUI);
        return;
    }

    // client implementation begins
    if (!isServer)
    {
		customLoadingGUI = sanitizeCustomLoadingGui(customLoadingGUI);
        TeleportImpl(teleportInfo, customLoadingGUI);
    }
}

void TeleportService::ProcessGrantAccessSuccess(shared_ptr<const Instances> players, shared_ptr<Reflection::ValueTable> teleportInfo, shared_ptr<Instance> customLoadingGUI, std::string response)
{
	for (Instances::const_iterator iter = players->begin(); iter != players->end(); ++iter)
	{
		if (Network::Player* player = (*iter)->fastDynamicCast<Network::Player>())
		{
			ServerTeleport(shared_from(player), teleportInfo, customLoadingGUI);
		}
	}
}

void TeleportService::ProcessGrantAccessError(shared_ptr<const Instances> players, shared_ptr<Reflection::ValueTable> teleportInfo, std::string error)
{
	STUB(0x7d000146);
}

void TeleportService::TeleportToPrivateServer(int placeId, std::string reservedServerAccessCode, shared_ptr<const Instances> players, std::string spawnName, Reflection::Variant teleportData, shared_ptr<Instance> customLoadingGUI)
{
	STUB(0x7d000145);
}


void TeleportService::ProcessReserveServerResultsSuccess(std::string response, boost::function<void(std::string)> resumeFunction, boost::function<void(std::string)> errorFunction)
{
	STUB(0x7d000144);
}

void TeleportService::ProcessReserveServerResultsError(std::string error, boost::function<void(std::string)> errorFunction)
{
	DataModel* dm = DataModel::get(this);
	dm->submitTask(boost::bind(errorFunction, error), DataModelJob::Write);
}

void TeleportService::ReserveServer(int placeId, boost::function<void(std::string)> resumeFunction, boost::function<void(std::string)> errorFunction)
{
	STUB(0x7d000143);
}

void TeleportService::SetTeleportSetting(std::string key, Reflection::Variant value)
{
	TeleportService::settingsTable[key] = value;
}

Reflection::Variant TeleportService::GetTeleportSetting(std::string key)
{
	TeleportService::SettingsMap::iterator iter = TeleportService::settingsTable.find(key);
	if (iter != TeleportService::settingsTable.end())
	{
		return (*iter).second;
	}
	return Reflection::Variant();
}

Reflection::Variant TeleportService::getLocalPlayerTeleportData()
{
	{
		throw std::runtime_error("GetLocalPlayerTeleportData is not currently enabled");
	}
}

namespace RBX{
    namespace Reflection {
        //- template<>
//- EnumDesc<TeleportService::TeleportState>::EnumDesc()
//- :EnumDescriptor("TeleportState")
//- {
//- STUB(0x7d0001f9);
//- }

        template<>
        TeleportService::TeleportState& Variant::convert<TeleportService::TeleportState>(void)
        {
            return genericConvert<TeleportService::TeleportState>();
        }
		
        //- template<>
//- EnumDesc<TeleportService::TeleportType>::EnumDesc()
//- :EnumDescriptor("TeleportType")
//- {
//- STUB(0x7d0001f8);
//- }

		template<>
        TeleportService::TeleportType& Variant::convert<TeleportService::TeleportType>(void)
        {
            return genericConvert<TeleportService::TeleportType>();
        } 
    }

    template<>
    bool StringConverter<TeleportService::TeleportState>::convertToValue(const std::string& text, TeleportService::TeleportState& value)
    {
        return Reflection::EnumDesc<TeleportService::TeleportState>::singleton().convertToValue(text.c_str(),value);
    }

    template<>
    bool StringConverter<TeleportService::TeleportType>::convertToValue(const std::string& text, TeleportService::TeleportType& value)
    {
        return Reflection::EnumDesc<TeleportService::TeleportType>::singleton().convertToValue(text.c_str(),value);
    }
}//namespace RBX::Reflection

// Ours only (not in the 2016 file)
namespace RBX {
// STUB: PLAYER 0x007287e0
// STUB: STUDIO 0x007ce910
//- void TeleportService::TeleportToSpawnByName(int arg1, std::string arg2)
//- {
//- STUB(0x7ce910);
//- }

// STUB: PLAYER 0x007288d0
// STUB: STUDIO 0x007cea00
//- void TeleportService::Teleport(int arg1)
//- {
//- STUB(0x7cea00);
//- }

// STUB: PLAYER 0x007294f0
// STUB: STUDIO 0x007cf6c0
void TeleportService::teleportImpl(int arg1, std::string arg2)
{
	STUB(0x7cf6c0);
}
}
