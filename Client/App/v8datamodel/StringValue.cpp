/* App/v8datamodel/StringValue.cpp — October 2013.
   Evidence: StringValue C2 0x3497D0.
   TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/StringValue.h"

namespace RBX {
	const char* const sStringValue = "StringValue";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

namespace RBX {

	const std::string StringValue::defaultValue("");

	Reflection::BoundProp<std::string> StringValue::desc_Value("Value", category_Data, &StringValue::value, &StringValue::onValueChanged);
	Reflection::EventDesc<StringValue, void(std::string)> StringValue::desc_ValueChanged(&StringValue::valueChangedSignal, "Changed", "value");
	Reflection::EventDesc<StringValue, void(std::string)> StringValue::desc_changedDeprecated(&StringValue::valueChangedSignal, "changed", "value", Security::None, Reflection::Descriptor::Attributes::deprecated(desc_ValueChanged));

	StringValue::StringValue()
		: value(defaultValue)
	{
		setName("Value");
	}

} // namespace RBX

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX {
// FUNCTION: PLAYER 0x00526a00
// FUNCTION: STUDIO 0x005fca80
int StringValue::getPersistentDataCost() const
{
			return Super::getPersistentDataCost() + computeStringCost(getValue());

}
}
