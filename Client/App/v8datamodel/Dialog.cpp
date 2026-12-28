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

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
#include "V8Tree/Instance.h"
namespace RBX {
static Reflection::PropDescriptor<DialogRoot, std::string> prop_InitialPrompt("InitialPrompt", "Data", &DialogRoot::getInitialPrompt, &DialogRoot::setInitialPrompt);
static Reflection::EnumPropDescriptor<DialogRoot, RBX::DialogRoot::DialogPurpose> prop_Purpose("Purpose", "Data", &DialogRoot::getPurpose, &DialogRoot::setPurpose);
static Reflection::EnumPropDescriptor<DialogRoot, RBX::DialogRoot::DialogTone> prop_Tone("Tone", "Data", &DialogRoot::getTone, &DialogRoot::setTone);
static Reflection::PropDescriptor<DialogRoot, float> prop_ConversationDistance("ConversationDistance", "Data", &DialogRoot::getConversationDistance, &DialogRoot::setConversationDistance);
static Reflection::PropDescriptor<DialogRoot, bool> prop_InUse("InUse", "Data", &DialogRoot::getInUse, &DialogRoot::setInUse, Reflection::PropertyDescriptor::SCRIPTING);
static Reflection::BoundFuncDesc<DialogRoot, void(boost::shared_ptr<RBX::Instance>, boost::shared_ptr<RBX::Instance>)> func_SignalDialogChoiceSelected(&DialogRoot::signalDialogChoiceSelected, "SignalDialogChoiceSelected", "player", "dialogChoice", Security::RobloxScript);

// STUB: STUDIO 0x0093f570
std::string DialogRoot::getInitialPrompt() const
{
	return std::string();
}

// STUB: STUDIO 0x0093f650
void DialogRoot::setInitialPrompt(std::string value)
{
}

RBX::DialogRoot::DialogPurpose DialogRoot::getPurpose() const
{
	return RBX::DialogRoot::DialogPurpose();
}

// STUB: STUDIO 0x0093f5a0
void DialogRoot::setPurpose(RBX::DialogRoot::DialogPurpose value)
{
}

RBX::DialogRoot::DialogTone DialogRoot::getTone() const
{
	return RBX::DialogRoot::DialogTone();
}

// STUB: STUDIO 0x0093f5d0
void DialogRoot::setTone(RBX::DialogRoot::DialogTone value)
{
}

// STUB: STUDIO 0x0093f560
float DialogRoot::getConversationDistance() const
{
	return float();
}

// STUB: STUDIO 0x0093f600
void DialogRoot::setConversationDistance(float value)
{
}

// STUB: STUDIO 0x0093f550
bool DialogRoot::getInUse() const
{
	return bool();
}

// STUB: STUDIO 0x0093f630
void DialogRoot::setInUse(bool value)
{
}

// STUB: STUDIO 0x00940500
void DialogRoot::signalDialogChoiceSelected(boost::shared_ptr<RBX::Instance> arg1, boost::shared_ptr<RBX::Instance> arg2)
{
}
}
