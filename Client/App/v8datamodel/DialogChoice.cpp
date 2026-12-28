/* App/v8datamodel/DialogChoice.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/DialogChoice.h"

namespace RBX {
	const char* const sDialogChoice = "DialogChoice";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

namespace RBX {
// STUB: PLAYER 0x009166a0
// STUB: STUDIO 0x00941740
DialogChoice::DialogChoice()
{
	this->setName(sDialogChoice);
}
}

#include "decomp.h"
// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::PropDescriptor<DialogChoice, std::string> prop_UserDialog("UserDialog", "Data", &DialogChoice::getUserDialog, &DialogChoice::setUserDialog);
static Reflection::PropDescriptor<DialogChoice, std::string> prop_ResponseDialog("ResponseDialog", "Data", &DialogChoice::getResponseDialog, &DialogChoice::setResponseDialog);

// STUB: PLAYER 0x009161c0
// STUB: STUDIO 0x00941260
std::string DialogChoice::getUserDialog() const
{
	STUB(0x941260);
	return std::string();
}

// STUB: PLAYER 0x00916220
// STUB: STUDIO 0x009412c0
void DialogChoice::setUserDialog(std::string value)
{
	STUB(0x9412c0);
}

// STUB: PLAYER 0x009161f0
// STUB: STUDIO 0x00941290
std::string DialogChoice::getResponseDialog() const
{
	STUB(0x941290);
	return std::string();
}

// STUB: PLAYER 0x009162e0
// STUB: STUDIO 0x00941380
void DialogChoice::setResponseDialog(std::string value)
{
	STUB(0x941380);
}
}

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX {
}
