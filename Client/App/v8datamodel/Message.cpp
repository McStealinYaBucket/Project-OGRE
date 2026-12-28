/* App/v8datamodel/Message.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/Message.h"

namespace RBX {
	const char* const sMessage = "Message";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

namespace RBX {
// STUB: PLAYER 0x007f38a0
// STUB: STUDIO 0x008ed3b0
Message::Message()
	: DescribedCreatable<Message, Instance, sMessage>("Message")
{
}

Message::~Message()
{
}
}

#include "Gui/ProfanityFilter.h"
#include "V8DataModel/ContentFilter.h"
// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::PropDescriptor<Message, std::string> desc_Text("Text", "Appearance", &Message::getText, &Message::setText);

std::string Message::getText() const
{
	return text;
}

// STUB: PLAYER 0x007f2fb0
// STUB: STUDIO 0x008ecac0
void Message::setText(std::string value)
{
	if (text != value)
	{
		text = value;
		raisePropertyChanged(desc_Text);
	}
}
}

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX {


}
