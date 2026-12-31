/* DialogRoot.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
#include "stdafx.h"

#include "V8DataModel/DialogRoot.h"
#include "V8DataModel/DialogChoice.h"
#include "V8DataModel/PartInstance.h"
#include "V8DataModel/CollectionService.h"
#include "V8Tree/Service.h"
#include "Network/Player.h"


// for debugging of an exploit
#include "V8DataModel/Dialog.h"
#include "reflection/EnumConverter.h"
#include "decomp.h"
#include "V8Tree/Instance.h"
#include "decomp.h"

// Descriptors read from the 2013 initializers
namespace RBX {
static Reflection::RemoteEventDesc<DialogRoot, void(shared_ptr<Instance>, shared_ptr<Instance>)> event_DialogChoiceSelected(&DialogRoot::dialogChoiceSelected, "DialogChoiceSelected", "player", "dialogChoice", Security::None, Reflection::RemoteEventCommon::SCRIPTING, Reflection::RemoteEventCommon::CLIENT_SERVER);
}


// Reflection descriptors, from the 2013 initializers
namespace RBX {
static Reflection::PropDescriptor<DialogRoot, std::string> prop_InitialPrompt("InitialPrompt", "Data", &DialogRoot::getInitialPrompt, &DialogRoot::setInitialPrompt);
static Reflection::EnumPropDescriptor<DialogRoot, RBX::DialogRoot::DialogPurpose> prop_DialogPurpose("Purpose", "Data", &DialogRoot::getDialogPurpose, &DialogRoot::setDialogPurpose);
static Reflection::EnumPropDescriptor<DialogRoot, RBX::DialogRoot::DialogTone> prop_DialogTone("Tone", "Data", &DialogRoot::getDialogTone, &DialogRoot::setDialogTone);
static Reflection::PropDescriptor<DialogRoot, float> prop_ConversationDistance("ConversationDistance", "Data", &DialogRoot::getConversationDistance, &DialogRoot::setConversationDistance);
static Reflection::PropDescriptor<DialogRoot, bool> prop_InUse("InUse", "Data", &DialogRoot::getInUse, &DialogRoot::setInUse, Reflection::PropertyDescriptor::SCRIPTING);
static Reflection::BoundFuncDesc<DialogRoot, void(boost::shared_ptr<RBX::Instance>, boost::shared_ptr<RBX::Instance>)> func_signalDialogChoice(&DialogRoot::signalDialogChoice, "SignalDialogChoiceSelected", "player", "dialogChoice", Security::RobloxScript);
}


// Debug of a potential exploit.

namespace RBX
{

const char* const sDialogRoot= "Dialog";

//static Reflection::PropDescriptor<DialogRoot, bool> prop_PublicChat("Public", category_Data, &DialogRoot::getPublicChat, &DialogRoot::setPublicChat);



namespace Reflection {
//- template<>
//- EnumDesc<DialogRoot::DialogPurpose>::EnumDesc()
//- :EnumDescriptor("DialogPurpose")
//- {
//- STUB(0x7d000074);
//- }
//- template<>
//- EnumDesc<DialogRoot::DialogTone>::EnumDesc()
//- :EnumDescriptor("DialogTone")
//- {
//- STUB(0x7d000073);
//- }
}//namespace Reflection

DialogRoot::DialogRoot() 
	: DescribedCreatable<DialogRoot, Instance, sDialogRoot>()
	, publicChat(true)
	, inUse(false)
	, conversationDistance(25.0f)
	, dialogPurpose(DialogRoot::HELP_PURPOSE)
	, dialogTone(DialogRoot::NEUTRAL_TONE)
{
	this->setName(sDialogRoot);
}

DialogRoot::~DialogRoot() 
{
#ifdef RBX_RCC_SECURITY
    
#endif
}

// STUB: PLAYER 0x009153f0
// STUB: STUDIO 0x00940500
void DialogRoot::signalDialogChoice(shared_ptr<Instance> player, shared_ptr<Instance> dialogChoice)
{
	if (!Instance::fastDynamicCast<Network::Player>(player.get()))
		throw std::runtime_error("Player object expected as first argument");
	if (!Instance::fastDynamicCast<DialogChoice>(dialogChoice.get()))
		throw std::runtime_error("DialogChoice object expected as second argument");
	if (!(dialogChoice && (dialogChoice->getParent() == this || isAncestorOf(dialogChoice.get()))))
		throw std::runtime_error("DialogChoice must be a child of this dialog root");

	event_DialogChoiceSelected.fireAndReplicateEvent(this, player, dialogChoice);
}

// FUNCTION: PLAYER 0x00914310
// FUNCTION: STUDIO 0x0093f5a0
void DialogRoot::setDialogPurpose(DialogPurpose value)
{
	if(dialogPurpose != value)
	{
		dialogPurpose = value;
		raisePropertyChanged(prop_DialogPurpose);
	}
}
// FUNCTION: PLAYER 0x00914340
// FUNCTION: STUDIO 0x0093f5d0
void DialogRoot::setDialogTone(DialogTone value)
{
	if(dialogTone != value)
	{
		dialogTone = value;
		raisePropertyChanged(prop_DialogTone);
	}
}
void DialogRoot::setPublicChat(bool value)
{
	if(publicChat != value)
	{
		publicChat = value;
		//raisePropertyChanged(prop_PublicChat);
	}
}
// FUNCTION: PLAYER 0x00914370
// FUNCTION: STUDIO 0x0093f600
void DialogRoot::setConversationDistance(float value)
{
	if(conversationDistance != value)
	{
		conversationDistance = value;
		raisePropertyChanged(prop_ConversationDistance);
	}
}


// FUNCTION: PLAYER 0x009143a0
// FUNCTION: STUDIO 0x0093f630
void DialogRoot::setInUse(bool value)
{
	if(inUse != value)
	{
		inUse = value;
		raisePropertyChanged(prop_InUse);
	}
}

// FUNCTION: PLAYER 0x009143c0
// FUNCTION: STUDIO 0x0093f650
void DialogRoot::setInitialPrompt(std::string value)
{
#ifdef RBX_RCC_SECURITY
    
#endif
	if(initialPrompt != value)
	{
		initialPrompt = value;
		raisePropertyChanged(prop_InitialPrompt);
	}
#ifdef RBX_RCC_SECURITY
    
#endif
}

void DialogRoot::setGoodbyeDialog(std::string value)
{
	STUB(0x7d000071);
}

// FUNCTION: PLAYER 0x00914f00
// FUNCTION: STUDIO 0x008bb6c0
void DialogRoot::onServiceProvider(ServiceProvider* oldProvider, ServiceProvider* newProvider)
{
	if(oldProvider){
		oldProvider->create<CollectionService>()->removeInstance(shared_from(this));
	}

	Super::onServiceProvider(oldProvider, newProvider);

	if(newProvider){
		newProvider->create<CollectionService>()->addInstance(shared_from(this));
	}
}

bool DialogRoot::askSetParent(const Instance* instance) const
{
	return Instance::fastDynamicCast<PartInstance>(instance) != NULL;
}
	


}

// Ours only (not in the 2016 file)
namespace RBX {
// FUNCTION: PLAYER 0x009142e0
// FUNCTION: STUDIO 0x0093f570
//- std::string DialogRoot::getInitialPrompt() const
//- {
//- STUB(0x93f570);
//- return std::string();
//- }

//- RBX::DialogRoot::DialogPurpose DialogRoot::getDialogPurpose() const
//- {
//- STUB(0x7f000003);
//- return RBX::DialogRoot::DialogPurpose();
//- }

//- RBX::DialogRoot::DialogTone DialogRoot::getDialogTone() const
//- {
//- STUB(0x7f000004);
//- return RBX::DialogRoot::DialogTone();
//- }

// STUB: PLAYER 0x009142d0
// FUNCTION: STUDIO 0x0093f560
//- float DialogRoot::getConversationDistance() const
//- {
//- STUB(0x93f560);
//- return float();
//- }

// FUNCTION: PLAYER 0x009142c0
// FUNCTION: STUDIO 0x0093f550
//- bool DialogRoot::getInUse() const
//- {
//- STUB(0x93f550);
//- return bool();
//- }
}

#include "reflection/EnumConverter.h"
namespace RBX { namespace Reflection {

template<> EnumRegistrar<DialogRoot::DialogPurpose> EnumRegistrar<DialogRoot::DialogPurpose>::registrar(0);
template<> TypeRegistrar<DialogRoot::DialogPurpose> TypeRegistrar<DialogRoot::DialogPurpose>::registrar(0);
template<> EnumRegistrar<DialogRoot::DialogTone> EnumRegistrar<DialogRoot::DialogTone>::registrar(0);
template<> TypeRegistrar<DialogRoot::DialogTone> TypeRegistrar<DialogRoot::DialogTone>::registrar(0);
} }
