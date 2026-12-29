/* ContextActionService.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2013 ROBLOX Corporation, All Rights Reserved */
//
//  ContextActionService.cpp
//  App
//
//  Created by Ben Tkacheff on 1/17/13.
//
//
#include "stdafx.h"

#include "V8Datamodel/ContextActionService.h"

#include "v8datamodel/ModelInstance.h"
#include "V8DataModel/DataModel.h"
#include "v8datamodel/GuiService.h"
#include "V8Datamodel/Tool.h"
#include "V8Datamodel/UserInputService.h"
#include "v8datamodel/GuiObject.h"
#include "V8DataModel/ScriptContext.h"

#include "Network/Players.h"
#include "decomp.h"
#include "V8Tree/Instance.h"
#include "decomp.h"


// Reflection descriptors, from the 2013 initializers
namespace RBX {
static Reflection::PropDescriptor<ContextActionService, bool> prop_ContextButtonEnabled("ContextButtonEnabled", "Behavior", &ContextActionService::getContextButtonEnabled, &ContextActionService::setContextButtonEnabled, Reflection::PropertyDescriptor::SCRIPTING);
static Reflection::BoundFuncDesc<ContextActionService, std::string()> func_getCurrentLocalToolIcon(&ContextActionService::getCurrentLocalToolIcon, "GetCurrentLocalToolIcon", Security::None);
static Reflection::BoundFuncDesc<ContextActionService, void()> func_ActivateLocalTool(&ContextActionService::activateLocalTool, "ActivateLocalTool", Security::RobloxScript);
static Reflection::BoundFuncDesc<ContextActionService, void()> func_DeactivateLocalTool(&ContextActionService::deactivateLocalTool, "DeactivateLocalTool", Security::RobloxScript);
static Reflection::EventDesc<ContextActionService, void (boost::shared_ptr<RBX::Instance>)> event_LocalToolEquipped(&ContextActionService::equippedToolSignal, "LocalToolEquipped", "toolEquipped", Security::None);
static Reflection::EventDesc<ContextActionService, void (boost::shared_ptr<RBX::Instance>)> event_LocalToolUnequipped(&ContextActionService::unequippedToolSignal, "LocalToolUnequipped", "toolUnequipped", Security::None);
}


namespace RBX {

const char* const sContextActionService = "ContextActionService";

// STUB: PLAYER 0x008419e0
// STUB: STUDIO 0x0099e3b0
// tool convenience functions (todo: remove these)
    



// lua function to action binding (user facing functions)


// touch button interface
    
// unbinding
    
// bound info get

// backend signals (for core scripts, not user exposed)
    
    

ContextActionService::ContextActionService() : Super()
{
    setName(sContextActionService);

	RBX::Guid::generateRBXGUID(activateGuid);
}
    
Tool* ContextActionService::getCurrentLocalTool()
{
    RBX::Network::Players* players = ServiceProvider::create<RBX::Network::Players>(this);
    if (RBX::Network::Player* player = players->getLocalPlayer())
        if(ModelInstance* character = player->getCharacter())
            if( RBX::Tool* activeTool = character->findFirstChildOfType<RBX::Tool>() )
                return activeTool;
    
    return NULL;
}
    
// FUNCTION: PLAYER 0x00841b60
// FUNCTION: STUDIO 0x0099e530
std::string ContextActionService::getCurrentLocalToolIcon()
{
   if(Tool* activeTool = getCurrentLocalTool())
       return activeTool->getTextureId().c_str();
            
    return "";
}
    
void ContextActionService::disconnectAllCharacterConnections()
{
    characterChildAddConnection.disconnect();
    characterChildRemoveConnection.disconnect();
}
    
Tool* ContextActionService::isTool(shared_ptr<Instance> instance)
{
    if (Instance* baldInstance = instance.get())
        if (Tool* tool = Instance::fastDynamicCast<Tool>(baldInstance))
            return tool;
    
    return NULL;

}
    
void ContextActionService::checkForNewTool(shared_ptr<Instance> newChildOfCharacter)
{
    if (Tool* newTool = isTool(newChildOfCharacter))
        equippedToolSignal( shared_from(newTool) );
}
    
void ContextActionService::checkForToolRemoval(shared_ptr<Instance> removedChildOfCharacter)
{
    if (Tool* removedTool = isTool(removedChildOfCharacter))
        unequippedToolSignal( shared_from(removedTool) );
}
    
void ContextActionService::setupLocalCharacterConnections(ModelInstance* character)
{
    characterChildAddConnection = character->onDemandWrite()->childAddedSignal.connect( boost::bind(&ContextActionService::checkForNewTool, this, _1) );
    characterChildRemoveConnection = character->onDemandWrite()->childRemovedSignal.connect( boost::bind(&ContextActionService::checkForToolRemoval, this, _1) );
}
    
void ContextActionService::localCharacterAdded(shared_ptr<Instance> character)
{
    disconnectAllCharacterConnections();
    if (ModelInstance* characterModel = Instance::fastDynamicCast<ModelInstance>(character.get()))
        setupLocalCharacterConnections(characterModel);
}
    
void ContextActionService::checkForLocalPlayer(shared_ptr<Instance> newPlayer)
{
    if ( RBX::Network::Players* players = ServiceProvider::create<RBX::Network::Players>(this) )
    {
        if ( RBX::Network::Player* player = Instance::fastDynamicCast<RBX::Network::Player>(newPlayer.get()) )
        {
            if ( player == players->getLocalPlayer() )
            {
                localPlayerAddConnection.disconnect();
                setupLocalPlayerConnections(player);
            }
        }
    }
}

void ContextActionService::setupLocalPlayerConnections(RBX::Network::Player* localPlayer)
{
    if(ModelInstance* character = localPlayer->getCharacter())
        localCharacterAdded(shared_from(character));
    else
        localPlayer->characterAddedSignal.connect( boost::bind(&ContextActionService::localCharacterAdded, this, _1) );
}
   
// STUB: PLAYER 0x00841cf0
// STUB: STUDIO 0x0099e6c0
void ContextActionService::onServiceProvider(ServiceProvider* oldProvider, ServiceProvider* newProvider)
{
    if(oldProvider)
    {
       // currently nothing needed to be done here (we disconnect on new adds)
    }
    
    Super::onServiceProvider(oldProvider, newProvider);

    if(newProvider)
    {
        RBX::Network::Players* players = ServiceProvider::create<RBX::Network::Players>(newProvider);
        if (RBX::Network::Player* player = players->getLocalPlayer())
            setupLocalPlayerConnections(player);
        else
            localPlayerAddConnection = players->onDemandWrite()->childAddedSignal.connect( boost::bind(&ContextActionService::checkForLocalPlayer,this,_1) );
    }
}

//- bool processInputForPlayerMovement(const PlayerActionType& playerMovement, const UIEvent& uiEvent)
//- {
//- STUB(0x7d00007c);
//- return bool();
//- }
    
//- bool tupleContainsInputObject(shared_ptr<const Reflection::Tuple> inputBindings, const UIEvent& uiEvent, bool &sinkInput)
//- {
//- STUB(0x7d00007b);
//- return bool();
//- }

//- void ContextActionService::callFunction(boost::function<void(shared_ptr<Reflection::Tuple>)> luaFunction, const std::string actionName, const InputObject::UserInputState state, const shared_ptr<Instance> uiEvent)
//- {
//- STUB(0x7d00007a);
//- }

//- void ContextActionService::callFunction(const std::string actionName, const InputObject::UserInputState state, const shared_ptr<Instance> uiEvent)
//- {
//- STUB(0x7d000079);
//- }

//- GuiResponse ContextActionService::tryProcess(shared_ptr<InputObject> uiEvent, FunctionVector& funcVector, bool menuIsOpen)
//- {
//- STUB(0x7d000078);
//- }

//- GuiResponse ContextActionService::processCoreBindings(const UIEvent& uiEvent)
//- {
//- STUB(0x7d000077);
//- }

//- GuiResponse ContextActionService::processDevBindings(const UIEvent& uiEvent, bool menuIsOpen)
//- {
//- STUB(0x7d000076);
//- }

static shared_ptr<Reflection::ValueTable> constructTableFromBoundFunctionData(const BoundFunctionData& functionData)
{
	shared_ptr<Reflection::ValueTable> functionTable = rbx::make_shared<Reflection::ValueTable>();
	if (!functionData.title.empty())
	{
		(*functionTable)["title"] = functionData.title;
	}
	if (!functionData.image.empty())
	{
		(*functionTable)["image"] = functionData.image;
	}
	if (!functionData.description.empty())
	{
		(*functionTable)["description"] = functionData.description;
	}
	if (functionData.hasTouchButton)
	{
		(*functionTable)["createTouchButton"] = functionData.hasTouchButton;
	}
	if (functionData.inputTypes)
	{
		shared_ptr<Reflection::ValueArray> inputArray = rbx::make_shared<Reflection::ValueArray>(functionData.inputTypes->values);
		(*functionTable)["inputTypes"] = Reflection::Variant(shared_ptr<const Reflection::ValueArray>(inputArray));
	}

	return functionTable;
}

void unbindActionInternal(const std::string actionName, FunctionMap& funcMap, FunctionVector& funcVector, rbx::signal<void(std::string, shared_ptr<const Reflection::ValueTable>)>& removedSignal)
{
	if (funcMap.find(actionName) != funcMap.end())
	{
		BoundFunctionData functionData = funcMap[actionName];

		shared_ptr<const Reflection::ValueTable> functionTable = constructTableFromBoundFunctionData(functionData);

		funcMap.erase(actionName);

		for (FunctionVector::iterator iter = funcVector.begin(); iter != funcVector.end(); ++iter)
		{
			if ( (*iter).first == actionName )
			{
				funcVector.erase(iter);
				break;
			}
		}

		// now fire a signal so we know a new function was removed (used at least by core scripts)
		removedSignal(actionName, functionTable);
	}
}

void ContextActionService::unbindCoreAction(const std::string actionName)
{
	unbindActionInternal(actionName, coreFunctionMap, coreFunctionVector, boundActionRemovedSignal);
}
    
void ContextActionService::unbindAction(const std::string actionName)
{
	unbindActionInternal(actionName, functionMap, functionVector, boundActionRemovedSignal);
}
    
void ContextActionService::unbindAll()
{
    for ( FunctionMap::iterator iter = functionMap.begin(); iter != functionMap.end(); ++iter )
    {
		shared_ptr<const Reflection::ValueTable> functionTable = constructTableFromBoundFunctionData(iter->second);

        boundActionRemovedSignal((iter->first),functionTable);
    }

    functionMap.clear();
	functionVector.clear();
}
static void InvokeCallback(weak_ptr<ContextActionService> weakActionService, Lua::WeakFunctionRef callback, shared_ptr<Reflection::Tuple> args)
{
	STUB(0x7d000086);
}

void ContextActionService::checkForInputOverride(const Reflection::Variant& newInputType, const FunctionVector& funcVector)
{
	STUB(0x7d000085);
}

void ContextActionService::bindActionInternal(const std::string actionName, Lua::WeakFunctionRef functionToBind, bool createTouchButton, shared_ptr<const Reflection::Tuple> hotkeys, FunctionMap& funcMap, FunctionVector& funcVector)
{
	if (!Network::Players::frontendProcessing(this))
	{
		throw RBX::runtime_error("ContextActionService:BindAction can only be called from a local script");
		return;
	}

	if (actionName.empty())
	{
		throw RBX::runtime_error("ContextActionService:BindAction called with an empty actionName");
		return;
	}

	if (hotkeys && !hotkeys->values.empty())
	{
		for(Reflection::ValueArray::const_iterator iter = hotkeys->values.begin(); iter != hotkeys->values.end(); ++iter)
		{
			if (!iter->isType<KeyCode>() && !iter->isString() && !iter->isType<InputObject::UserInputType>() && !iter->isType<PlayerActionType>())
			{
				throw RBX::runtime_error("ContextActionService:BindAction called with an invalid hotkey (should be either Enum.KeyCode, Enum.UserInputType or string)");
				return;
			}

			//Now check to see if this bind is overriding another bind action (so we can signal the action it is no longer active)

			// core ROBLOX overrides only happen when its another core bind
			if (funcVector == coreFunctionVector)
			{
				checkForInputOverride(*iter, coreFunctionVector);
			}
			// game developer overrides happen for all new binds
			checkForInputOverride(*iter, functionVector);
		}
	}

	if (funcMap.find(actionName) != funcMap.end())
	{
		if (funcMap == coreFunctionMap)
		{
			unbindCoreAction(actionName);
		}
		else
		{
			unbindAction(actionName);
		}
	}

	boost::function<void(shared_ptr<Reflection::Tuple>)> luaFunction = boost::bind(&InvokeCallback,shared_from(this),functionToBind, _1);

	BoundFunctionData data;
	if (hotkeys)
	{
		data = BoundFunctionData(hotkeys, luaFunction, createTouchButton);
	}
	else
	{
		data = BoundFunctionData(luaFunction, createTouchButton);
	}

	funcMap[actionName] = data;
	funcVector.push_back( std::pair<std::string, BoundFunctionData>(actionName,data) );

	// now fire a signal so we know a new function was bound (used by core scripts)
	shared_ptr<Reflection::ValueTable> functionTable(rbx::make_shared<Reflection::ValueTable>());

	(*functionTable)["title"] = RBX::Reflection::Variant();
	(*functionTable)["image"] = RBX::Reflection::Variant();
	(*functionTable)["description"] = RBX::Reflection::Variant();
	(*functionTable)["createTouchButton"] = RBX::Reflection::Variant(createTouchButton);
	if (hotkeys && !hotkeys->values.empty())
	{
		shared_ptr<Reflection::ValueArray> hotkeyArray = rbx::make_shared<Reflection::ValueArray>(hotkeys->values);
		(*functionTable)["inputTypes"] = shared_ptr<const RBX::Reflection::ValueArray>(hotkeyArray);
	}

	boundActionAddedSignal(actionName,createTouchButton,functionTable);
}

void ContextActionService::bindCoreActionForInputTypes(const std::string actionName, Lua::WeakFunctionRef functionToBind, bool createTouchButton, shared_ptr<const Reflection::Tuple> hotkeys)
{
	bindActionInternal(actionName, functionToBind, createTouchButton, hotkeys, coreFunctionMap, coreFunctionVector);
}


void ContextActionService::bindActionForInputTypes(const std::string actionName, Lua::WeakFunctionRef functionToBind, bool createTouchButton, shared_ptr<const Reflection::Tuple> hotkeys)
{
	bindActionInternal(actionName, functionToBind, createTouchButton, hotkeys, functionMap, functionVector);
}

//- void ContextActionService::bindActivate(InputObject::UserInputType inputType, KeyCode keyCode)
//- {
//- STUB(0x7d0001c3);
//- }

//- void ContextActionService::unbindActivate(InputObject::UserInputType inputType, KeyCode keyCode)
//- {
//- STUB(0x7d0001c2);
//- }
    
FunctionMap::iterator ContextActionService::findAction(const std::string actionName)
{
    FunctionMap::iterator iter = functionMap.find(actionName);
    if (iter == functionMap.end())
    {
        StandardOut::singleton()->printf(MESSAGE_WARNING, "ContextActionService could not find the function passed in, doing nothing.");
    }
    
    return iter;
}
    
void ContextActionService::fireBoundActionChangedSignal(FunctionMap::iterator iter, const std::string& changeName)
{
    if (iter == functionMap.end())
    {
        return;
    }
	
	shared_ptr<Reflection::ValueTable> functionTable = constructTableFromBoundFunctionData(iter->second);
    (*functionTable)["position"] = iter->second.position;
    
    boundActionChangedSignal((iter->first), changeName, functionTable);
}
    
void ContextActionService::setTitleForAction(const std::string actionName, std::string title)
{
    FunctionMap::iterator iter = findAction(actionName);
    if (iter == functionMap.end())
    {
        return;
    }
    
    iter->second.title = title;
    fireBoundActionChangedSignal(iter, "title");
}
void ContextActionService::setDescForAction(const std::string actionName, std::string description)
{
    FunctionMap::iterator iter = findAction(actionName);
    if (iter == functionMap.end())
    {
        return;
    }
    
    iter->second.description = description;
    fireBoundActionChangedSignal(iter, "description");
}
    
void ContextActionService::setImageForAction(const std::string actionName, std::string image)
{
    FunctionMap::iterator iter = findAction(actionName);
    if (iter == functionMap.end())
    {
        return;
    }
    
    iter->second.image = image;
    fireBoundActionChangedSignal(iter, "image");
}
    
void ContextActionService::setPositionForAction(const std::string actionName, UDim2 position)
{
    FunctionMap::iterator iter = findAction(actionName);
    if (iter == functionMap.end())
    {
        return;
    }
    
    iter->second.position = position;
    fireBoundActionChangedSignal(iter, "position");
}
    
void ContextActionService::getButton(const std::string actionName, boost::function<void(shared_ptr<Instance>)> resumeFunction, boost::function<void(std::string)> errorFunction)
{
    FunctionMap::iterator iter = findAction(actionName);
    if(iter == functionMap.end())
    {
        return;
    }
    
    yieldFunctionMap[actionName] = FunctionPair(resumeFunction,errorFunction);
    getActionButtonSignal(actionName);
}
    
void ContextActionService::fireActionButtonFoundSignal(const std::string actionName, shared_ptr<Instance> actionButton)
{
    try
    {
        yieldFunctionMap.at(actionName);
    }
    catch (std::exception& e)
    {
        StandardOut::singleton()->print(MESSAGE_ERROR, e.what());
        return;
    }
    
    FunctionPair functionPair = yieldFunctionMap[actionName];
    functionPair.first(actionButton);
}


shared_ptr<const Reflection::ValueTable> ContextActionService::getAllBoundActionData()
{
    shared_ptr<Reflection::ValueTable> reflectedFuncMap = rbx::make_shared<Reflection::ValueTable>();
    
    for(FunctionMap::iterator iter = functionMap.begin(); iter != functionMap.end(); ++ iter)
    {
        if (iter != functionMap.end())
        {
            shared_ptr<const Reflection::ValueTable> functionInfo = getBoundActionData(iter->first);

            Reflection::Variant variantValue = shared_ptr<const RBX::Reflection::ValueTable>(functionInfo);
            (*reflectedFuncMap)[iter->first] = variantValue;
        }
    }
    
    return  reflectedFuncMap;
}
    
shared_ptr<const Reflection::ValueTable> ContextActionService::getBoundCoreActionData(const std::string actionName)
{
    FunctionMap::iterator iter = coreFunctionMap.find(actionName);
    if (iter != coreFunctionMap.end())
    {
        return constructTableFromBoundFunctionData(iter->second);
    }
    
    return rbx::make_shared<Reflection::ValueTable>();
}
    
shared_ptr<const Reflection::ValueTable> ContextActionService::getBoundActionData(const std::string actionName)
{
    FunctionMap::iterator iter = functionMap.find(actionName);
    if (iter != functionMap.end())
    {
		return constructTableFromBoundFunctionData(iter->second);
    }
    
    return rbx::make_shared<Reflection::ValueTable>();
}

namespace Reflection {
	//- template<>
//- EnumDesc<PlayerActionType>::EnumDesc()
//- :EnumDescriptor("PlayerActions")
//- {
//- STUB(0x7d0001c1);
//- }
} // Namespace Reflection
    
} // Namespace RBX

// Ours only (not in the 2016 file)
namespace RBX {
bool ContextActionService::getContextButtonEnabled() const
{
	return contextButtonEnabled;
}

// FUNCTION: PLAYER 0x00840cd0
// FUNCTION: STUDIO 0x0099d5f0
void ContextActionService::setContextButtonEnabled(bool value)
{
	if (value != contextButtonEnabled)
	{
		contextButtonEnabled = value;
		raisePropertyChanged(prop_ContextButtonEnabled);
	}
}

// STUB: PLAYER 0x00841dd0
// STUB: STUDIO 0x0099e7a0
__declspec(noinline) void ContextActionService::setLocalToolActive(bool active)
{
	STUB(0x0099e7a0);
}

// FUNCTION: PLAYER 0x00841ee0
// FUNCTION: STUDIO 0x0099e8b0
void ContextActionService::activateLocalTool()
{
	setLocalToolActive(true);
}

// FUNCTION: PLAYER 0x00841ed0
// FUNCTION: STUDIO 0x0099e8a0
void ContextActionService::deactivateLocalTool()
{
	setLocalToolActive(false);
}
}
