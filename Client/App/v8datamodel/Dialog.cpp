/* App/v8datamodel/Dialog.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/Dialog.h"

namespace RBX {
	const char* const sDialogRoot = "Dialog";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

#include "reflection/EnumConverter.h"

namespace RBX {
namespace Reflection {
template<>
EnumDesc<DialogRoot::DialogPurpose>::EnumDesc()
	: EnumDescriptor("DialogPurpose", typeid(DialogRoot::DialogPurpose))
{
	addPair(DialogRoot::QUEST_DIALOG_PURPOSE, "Quest");
	addPair(DialogRoot::HELP_DIALOG_PURPOSE, "Help");
	addPair(DialogRoot::SHOP_DIALOG_PURPOSE, "Shop");
}

template<>
const Type& Type::getSingleton<DialogRoot::DialogPurpose>()
{
	return EnumDesc<DialogRoot::DialogPurpose>::singleton();
}

template<> EnumRegistrar<DialogRoot::DialogPurpose> EnumRegistrar<DialogRoot::DialogPurpose>::registrar(0);
template<> TypeRegistrar<DialogRoot::DialogPurpose> TypeRegistrar<DialogRoot::DialogPurpose>::registrar(0);
} // namespace Reflection
} // namespace RBX

namespace RBX {
namespace Reflection {
template<>
EnumDesc<DialogRoot::DialogTone>::EnumDesc()
	: EnumDescriptor("DialogTone", typeid(DialogRoot::DialogTone))
{
	addPair(DialogRoot::NEUTRAL_DIALOG_TONE, "Neutral");
	addPair(DialogRoot::FRIENDLY_DIALOG_TONE, "Friendly");
	addPair(DialogRoot::ENEMY_DIALOG_TONE, "Enemy");
}

template<>
const Type& Type::getSingleton<DialogRoot::DialogTone>()
{
	return EnumDesc<DialogRoot::DialogTone>::singleton();
}

template<> EnumRegistrar<DialogRoot::DialogTone> EnumRegistrar<DialogRoot::DialogTone>::registrar(0);
template<> TypeRegistrar<DialogRoot::DialogTone> TypeRegistrar<DialogRoot::DialogTone>::registrar(0);
} // namespace Reflection
} // namespace RBX

#include "Network/Player.h"
#include "V8DataModel/DialogChoice.h"
#include "decomp.h"
// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
#include "V8Tree/Instance.h"
namespace RBX {
static Reflection::PropDescriptor<DialogRoot, std::string> prop_InitialPrompt("InitialPrompt", "Data", &DialogRoot::getInitialPrompt, &DialogRoot::setInitialPrompt);
static Reflection::EnumPropDescriptor<DialogRoot, RBX::DialogRoot::DialogPurpose> prop_DialogPurpose("Purpose", "Data", &DialogRoot::getDialogPurpose, &DialogRoot::setDialogPurpose);
static Reflection::EnumPropDescriptor<DialogRoot, RBX::DialogRoot::DialogTone> prop_DialogTone("Tone", "Data", &DialogRoot::getDialogTone, &DialogRoot::setDialogTone);
static Reflection::PropDescriptor<DialogRoot, float> prop_ConversationDistance("ConversationDistance", "Data", &DialogRoot::getConversationDistance, &DialogRoot::setConversationDistance);
static Reflection::PropDescriptor<DialogRoot, bool> prop_InUse("InUse", "Data", &DialogRoot::getInUse, &DialogRoot::setInUse, Reflection::PropertyDescriptor::SCRIPTING);
static Reflection::BoundFuncDesc<DialogRoot, void(boost::shared_ptr<RBX::Instance>, boost::shared_ptr<RBX::Instance>)> func_signalDialogChoice(&DialogRoot::signalDialogChoice, "SignalDialogChoiceSelected", "player", "dialogChoice", Security::RobloxScript);

// STUB: PLAYER 0x009142e0
// STUB: STUDIO 0x0093f570
std::string DialogRoot::getInitialPrompt() const
{
	STUB(0x93f570);
	return std::string();
}

// STUB: PLAYER 0x009143c0
// STUB: STUDIO 0x0093f650
void DialogRoot::setInitialPrompt(std::string value)
{
	STUB(0x93f650);
}

RBX::DialogRoot::DialogPurpose DialogRoot::getDialogPurpose() const
{
	STUB(0x7f000003);
	return RBX::DialogRoot::DialogPurpose();
}

// STUB: PLAYER 0x00914310
// STUB: STUDIO 0x0093f5a0
void DialogRoot::setDialogPurpose(RBX::DialogRoot::DialogPurpose value)
{
	STUB(0x93f5a0);
}

RBX::DialogRoot::DialogTone DialogRoot::getDialogTone() const
{
	STUB(0x7f000004);
	return RBX::DialogRoot::DialogTone();
}

// STUB: PLAYER 0x00914340
// STUB: STUDIO 0x0093f5d0
void DialogRoot::setDialogTone(RBX::DialogRoot::DialogTone value)
{
	STUB(0x93f5d0);
}

// STUB: PLAYER 0x009142d0
// STUB: STUDIO 0x0093f560
float DialogRoot::getConversationDistance() const
{
	STUB(0x93f560);
	return float();
}

// STUB: PLAYER 0x00914370
// STUB: STUDIO 0x0093f600
void DialogRoot::setConversationDistance(float value)
{
	STUB(0x93f600);
}

// STUB: PLAYER 0x009142c0
// STUB: STUDIO 0x0093f550
bool DialogRoot::getInUse() const
{
	STUB(0x93f550);
	return bool();
}

// STUB: PLAYER 0x009143a0
// STUB: STUDIO 0x0093f630
void DialogRoot::setInUse(bool value)
{
	STUB(0x93f630);
}

// STUB: PLAYER 0x009153f0
// STUB: STUDIO 0x00940500
void DialogRoot::signalDialogChoice(boost::shared_ptr<RBX::Instance> arg1, boost::shared_ptr<RBX::Instance> arg2)
{
	STUB(0x940500);
}
}

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX {
}
