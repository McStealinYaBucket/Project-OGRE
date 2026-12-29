/* DialogChoice.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
#include "stdafx.h"

#include "V8DataModel/DialogChoice.h"
#include "V8DataModel/DialogRoot.h"
#include "decomp.h"
#include "decomp.h"


// Reflection descriptors, from the 2013 initializers
namespace RBX {
static Reflection::PropDescriptor<DialogChoice, std::string> prop_UserDialog("UserDialog", "Data", &DialogChoice::getUserDialog, &DialogChoice::setUserDialog);
static Reflection::PropDescriptor<DialogChoice, std::string> prop_ResponseDialog("ResponseDialog", "Data", &DialogChoice::getResponseDialog, &DialogChoice::setResponseDialog);
}


namespace RBX
{

const char* const sDialogChoice= "DialogChoice";


// FUNCTION: PLAYER 0x009166a0
// FUNCTION: STUDIO 0x00941740
DialogChoice::DialogChoice() 
	: DescribedCreatable<DialogChoice, Instance, sDialogChoice>()
{
	this->setName(sDialogChoice);
}

// FUNCTION: PLAYER 0x00916220
// FUNCTION: STUDIO 0x009412c0
void DialogChoice::setUserDialog(std::string value)
{
	//16 character per line, max of 3 lines
	if(value.length() > 48)
		value = value.substr(0,48);

	if(userDialog != value)
	{
		userDialog = value;
		raisePropertyChanged(prop_UserDialog);
	}
}

// FUNCTION: PLAYER 0x009162e0
// FUNCTION: STUDIO 0x00941380
void DialogChoice::setResponseDialog(std::string value)
{
	if(responseDialog != value)
	{
		responseDialog = value;
		raisePropertyChanged(prop_ResponseDialog);
	}
}

void DialogChoice::setGoodbyeDialog(std::string value)
{
	STUB(0x7d00008b);
}


// FUNCTION: PLAYER 0x009165d0
// FUNCTION: STUDIO 0x00941670
bool DialogChoice::askSetParent(const Instance* instance) const
{
	return Instance::fastDynamicCast<DialogChoice>(instance) != NULL || Instance::fastDynamicCast<DialogRoot>(instance) != NULL;
}


}

// Ours only (not in the 2016 file)
namespace RBX {
// FUNCTION: PLAYER 0x009161c0
// FUNCTION: STUDIO 0x00941260
//- std::string DialogChoice::getUserDialog() const
//- {
//- STUB(0x941260);
//- return std::string();
//- }

// FUNCTION: PLAYER 0x009161f0
// FUNCTION: STUDIO 0x00941290
//- std::string DialogChoice::getResponseDialog() const
//- {
//- STUB(0x941290);
//- return std::string();
//- }
}
