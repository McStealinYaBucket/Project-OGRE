/* Hopper.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2007 ROBLOX Corporation, All Rights Reserved */
#include "stdafx.h"
#include "V8DataModel/ContentIdProperty.h"

#include "V8DataModel/Hopper.h"
#include "V8DataModel/DataModel.h"
#include "V8DataModel/Backpack.h"
#include "V8DataModel/GuiBuilder.h"
#include "V8Tree/Verb.h"
//- #include "AppDraw/DrawPrimitives.h"
#include "V8DataModel/Mouse.h"
#include "V8DataModel/ScriptMouseCommand.h"
#include "V8DataModel/Workspace.h"
#include "Network/Player.h"
#include "Network/Players.h"
#include "V8DataModel/ContentProvider.h"
#include "Gui/ProfanityFilter.h"
#include "reflection/enumconverter.h"
#include "V8DataModel/HopperBin.h"
#include "V8DataModel/BackpackItem.h"
#include "decomp.h"
#include "V8DataModel/HopperBin.h"
#include "V8Tree/Service.h"
#include "decomp.h"
#include "V8Tree/Instance.h"
#include "V8DataModel/StarterGear.h"
#include "decomp.h"
#include "V8DataModel/StarterPackService.h"
#include "decomp.h"

// Descriptors read from the 2013 initializers
namespace RBX {
static Reflection::EventDesc<HopperBin, void()> event_Deselected(&HopperBin::deselectedSignal, "Deselected", Security::None);
static Reflection::RemoteEventDesc<HopperBin, void()> event_ReplicatedSelected(&HopperBin::replicatedSelectedSignal, "ReplicatedSelected", Security::None, Reflection::RemoteEventCommon::REPLICATE_ONLY, Reflection::RemoteEventCommon::CLIENT_SERVER);
}


// Reflection descriptors, from the 2013 initializers
namespace RBX {
const char* const sHopper = "Hopper";
static Reflection::PropDescriptor<BackpackItem, RBX::TextureId> desc_TextureId("TextureId", "Data", &BackpackItem::getTextureId, &BackpackItem::setTextureId);
static Reflection::EnumPropDescriptor<HopperBin, RBX::HopperBin::BinType> desc_BinType("BinType", "Data", &HopperBin::getBinType, &HopperBin::setBinType);
static Reflection::BoundFuncDesc<HopperBin, void()> func_toggleSelect(&HopperBin::onLocalClicked, "ToggleSelect", Security::RobloxScript);
static Reflection::BoundFuncDesc<HopperBin, void()> func_disable(&HopperBin::disable, "Disable", Security::RobloxScript);
}

namespace RBX {

const char *const sBackpackItem = "BackpackItem";

// Two item types: HopperBin and Tool
const char *const sHopperBin = "HopperBin";

const char *const sStarterPackService = "StarterPack"; 

const char *const sLegacyHopperService = "Hopper"; // legacy name, not necessarily descriptive or apt.

const char *const sStarterGear = "StarterGear"; 
namespace Reflection {
// FUNCTION: PLAYER 0x006c9c40
// FUNCTION: STUDIO 0x007b1fa0
template<>
EnumDesc<HopperBin::BinType>::EnumDesc()
	: EnumDescriptor("BinType", typeid(HopperBin::BinType))
{
	addPair(HopperBin::SCRIPT_BIN, "Script");
	addPair(HopperBin::GAME_TOOL, "GameTool");
	addPair(HopperBin::GRAB_TOOL, "Grab");
	addPair(HopperBin::CLONE_TOOL, "Clone");
	addPair(HopperBin::HAMMER_TOOL, "Hammer");
	addLegacy(5, "Slingshot", HopperBin::SCRIPT_BIN);
	addLegacy(6, "Rocket", HopperBin::SCRIPT_BIN);
	addLegacy(7, "Laser", HopperBin::SCRIPT_BIN);
}
}// FUNCTION: PLAYER 0x006cb3e0
	// FUNCTION: STUDIO 0x007b33e0
	StarterGear::StarterGear()
	{
		setName(sStarterGear);
	}
bool StarterGear::askSetParent(const Instance* instance) const
{
	return false /*(Instance::fastDynamicCast<RBX::Network::Player>(instance) != NULL)*/;
}
bool StarterGear::askAddChild(const Instance* instance) const
{
	return (Instance::fastDynamicCast<BackpackItem>(instance)!=NULL);
}
/////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////
// FUNCTION: PLAYER 0x006c8840
// FUNCTION: STUDIO 0x007b0eb0
void BackpackItem::setName(const std::string& value)
{
	if (!ProfanityFilter::ContainsProfanity(value))
		Instance::setName(value);	
}
// STUB: PLAYER 0x006c8870
// STUB: STUDIO 0x007b0ee0
int BackpackItem::getBinId() const
{
	if (const Instance* parent = getParent()) {
		return parent->findChildIndex(this);
	}
	else {
		RBXASSERT(0);
		return -1;
	}
}

// FUNCTION: PLAYER 0x006c8f30
// FUNCTION: STUDIO 0x007b1260
void BackpackItem::setTextureId(const TextureId& value)
{
	if (value != textureId) {
		textureId = value;

		raisePropertyChanged(desc_TextureId);
	}
}

// FUNCTION: PLAYER 0x006c88c0
// FUNCTION: STUDIO 0x007b0f30
const TextureId BackpackItem::getTextureId() const
{
	return textureId;
}

bool BackpackItem::inBackpack()
{
	return Instance::fastDynamicCast<Backpack>(this->getParent()) != NULL;
}

bool BackpackItem::askAddChild(const Instance* instance) const
{
	return true;	// Anything is OK as a child
}

bool BackpackItem::askSetParent(const Instance* instance) const
{
	return true;
}

// STUB: PLAYER 0x006c88f0
// STUB: STUDIO 0x007b0f60
Vector2 BackpackItem::getSize(Canvas canvas) const
{
	float width = (canvas.x * 10 / 100.0f);
	return Vector2(width, width);
}

/////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////



HopperBin::HopperBin() 
	: binType(SCRIPT_BIN)
	, active(false)
	, replicationInitialized(false)
{
	Instance::setName("HopperBin");
}

void HopperBin::selectedConnectionShimFunction()
{
	onSelectScript();
}

void HopperBin::reverseSelectedConnectionShimFunction(shared_ptr<Instance>& instance)
{
	STUB(0x7d0000a5);
}



// STUB: PLAYER 0x006cb490
// STUB: STUDIO 0x007b3480
void HopperBin::onAncestorChanged(const AncestorChanged& event)
{
	const ServiceProvider* newProvider = ServiceProvider::findServiceProvider(event.newParent);

	Super::onAncestorChanged(event);










































	if(newProvider)
	{
		if(Workspace::serverIsPresent(this)){
			if(!replicationInitialized){
				//We're server, so replicate from our SHIM to the real event
				RBXASSERT(!selectedConnectionShim.connected());
				selectedConnectionShim = replicatedSelectedSignal.connect(boost::bind(&HopperBin::selectedConnectionShimFunction,this));
				
				replicationInitialized = true;
			}
		}
		else{
			if(!replicationInitialized){
				//We're client, so replicate from the real event to our SHIM
				RBXASSERT(!selectedConnectionShim.connected());
				selectedConnectionShim = selectedSignal.connect(boost::bind(&HopperBin::reverseSelectedConnectionShimFunction,this, _1));

				replicationInitialized = true;
			}
		}
	}
}

void HopperBin::onSelectScript()
{
	if(Workspace* workspace = ServiceProvider::find<Workspace>(this)){
		{
			//We're running on the client
			shared_ptr<ScriptMouseCommand> scriptMouseCommand = Creatable<MouseCommand>::create<ScriptMouseCommand>(workspace);
			workspace->setMouseCommand(scriptMouseCommand);
			selectedSignal(scriptMouseCommand->getMouse());
		}
	}
}
void HopperBin::dataChanged(const Reflection::PropertyDescriptor& prop) 
{
}
// STUB: PLAYER 0x006cadf0
// STUB: STUDIO 0x007b2e40
void HopperBin::onSelectCommand()
{
	RBXASSERT(binType != SCRIPT_BIN);
	
	DataModel* dataModel = rbx_static_cast<DataModel*>(getRootAncestor());

	std::string command = Reflection::EnumDesc<BinType>::singleton().convertToString(binType) + "Tool";

	Verb* verb = dataModel->getVerb(command);

	RBXASSERT(verb);

	if (verb && verb->isEnabled()) 
	{
		if (Workspace* workspace = ServiceProvider::find<Workspace>(this))
		{
			verb->doIt(&workspace->getDataState());
		}
		else
		{
			RBXASSERT(0);
		}
	}
}

// This is happening local only
// STUB: PLAYER 0x006cafa0
// STUB: STUDIO 0x007b2ff0
void HopperBin::onLocalClicked()
{
	if (!isEnabled())
		return;

	if (!active)
	{
		active = true;
		if (binType == SCRIPT_BIN)
		{
			onSelectScript();
		}
		else
		{
			onSelectCommand();
		}
	}
	else
	{
		onLocalOtherClicked();
	}
}

void HopperBin::onLocalOtherClicked()
{
	disable();
}

// STUB: PLAYER 0x006caff0
// STUB: STUDIO 0x007b36b0
void HopperBin::disable()
{
	if (active)
	{
		if (binType == SCRIPT_BIN)
		{
			deselectedSignal();
		}
		active = false;
		if (Workspace* workspace = ServiceProvider::find<Workspace>(this))
		{
			workspace->setDefaultMouseCommand();
		}
	}
}

// FUNCTION: PLAYER 0x006cb040
// FUNCTION: STUDIO 0x007b3040
void HopperBin::setBinType(const BinType value)
{
	if (value != binType) {
		binType = value;
		raisePropertyChanged(desc_BinType);
		if (binType != SCRIPT_BIN) 
		{
			std::string textureName = Reflection::EnumDesc<BinType>::singleton().convertToString(binType);
			setLegacyTextureName(textureName);
		}
	}
}

// LEGACY - 1/15/07 approximately
void HopperBin::setLegacyCommand(const std::string& text)
{
	BinType newBinType;
	if (!Reflection::EnumDesc<BinType>::singleton().convertToValue(text.c_str(), newBinType)) 
	{
		newBinType = SCRIPT_BIN;
	}
	setBinType(newBinType);
}


// FUNCTION: PLAYER 0x006c8f70
// FUNCTION: STUDIO 0x007b12a0
void HopperBin::setLegacyTextureName(const std::string& value)
{
	std::string asset = "Textures/" + value + ".png";
	TextureId textureId = ContentId::fromAssets(asset.c_str());
	setTextureId(textureId);
}


////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////

// FUNCTION: STUDIO 0x007b0fa0
Hopper::Hopper()
{
	yLocCode = Rect::BOTTOM;
	xLocCode = Rect::CENTER;
}

bool Hopper::askSetParent(const Instance* instance) const
{
	return true;
}

// FUNCTION: PLAYER 0x0084ca30
// FUNCTION: STUDIO 0x0099cab0
bool Hopper::askAddChild(const Instance* instance) const
{
	return (Instance::fastDynamicCast<BackpackItem>(instance)!=NULL);
}

// FUNCTION: PLAYER 0x006cb6c0
// FUNCTION: STUDIO 0x007b3700
////////////////////////////////////////////////////////////////////////////////////
    
StarterPackService::StarterPackService()
{
	setName(sStarterPackService);
}
    
////////////////////////////////////////////////////////////////////////////////////

LegacyHopperService::LegacyHopperService() 
{
	setName(sLegacyHopperService);
}

// Check - all children should be given to the StarterPackService before deletion
LegacyHopperService::~LegacyHopperService()
{
	RBXASSERT(this->numChildren() == 0);
}

// Assumes that children will be read and hooked up before the onServiceProvider call is made
void LegacyHopperService::onServiceProvider(ServiceProvider* oldProvider, ServiceProvider* newProvider)
{
	Super::onServiceProvider(oldProvider, newProvider);

	if (newProvider)
	{
		StarterPackService* starterPack = ServiceProvider::find<StarterPackService>(newProvider);
		RBXASSERT(starterPack);

		while (numChildren() > 0)
		{
			getChild(0)->setParent(starterPack);
		}

		this->setParent(NULL);		// delete myself
	}
}

}	// namespace

// Ours only (not in the 2016 file)
namespace RBX {
//- RBX::HopperBin::BinType HopperBin::getBinType() const
//- {
//- STUB(0x7f00004e);
//- return RBX::HopperBin::BinType();
//- }
}

#include "reflection/EnumConverter.h"
namespace RBX { namespace Reflection {

template<> EnumRegistrar<HopperBin::BinType> EnumRegistrar<HopperBin::BinType>::registrar(0);
template<> TypeRegistrar<HopperBin::BinType> TypeRegistrar<HopperBin::BinType>::registrar(0);
} }
