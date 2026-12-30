/* App/v8datamodel/IntConstrainedValue.cpp -- October 2013. */

#include "stdafx.h"

#include "V8DataModel/IntConstrainedValue.h"

namespace RBX {

	const char* const sIntConstrainedValue = "IntConstrainedValue";

	template<> Reflection::EventDesc<IntConstrainedValue, void(int)> IntConstrainedValue::event_Changed(&IntConstrainedValue::valueChangedSignal, "Changed", "value", Security::None);
	template<> Reflection::EventDesc<IntConstrainedValue, void(int)> IntConstrainedValue::event_changedDeprecated(&IntConstrainedValue::valueChangedSignal, "changed", "value", Security::None, Reflection::Descriptor::Attributes::deprecated(event_Changed));
	template<> Reflection::BoundProp<int> IntConstrainedValue::prop_MinValue("MinValue", category_Data, &IntConstrainedValue::minValue);
	template<> Reflection::BoundProp<int> IntConstrainedValue::prop_MaxValue("MaxValue", category_Data, &IntConstrainedValue::maxValue);
	template<> Reflection::PropDescriptor<IntConstrainedValue, int> IntConstrainedValue::prop_Value("Value", category_Data, &IntConstrainedValue::getValue, &IntConstrainedValue::setValue, Reflection::PropertyDescriptor::UI);
	template<> Reflection::PropDescriptor<IntConstrainedValue, int> IntConstrainedValue::prop_ValueRaw("ConstrainedValue", category_Data, &IntConstrainedValue::getValue, &IntConstrainedValue::setValue, Reflection::PropertyDescriptor::STREAMING);
	template<> Reflection::PropDescriptor<IntConstrainedValue, int> IntConstrainedValue::prop_valueDeprecated("value", category_Data, &IntConstrainedValue::getValue, &IntConstrainedValue::setValue, Reflection::PropertyDescriptor::Attributes::deprecated(prop_Value, Reflection::PropertyDescriptor::HIDDEN_SCRIPTING));

	template<>
	IntConstrainedValue::ConstrainedValue()
		: value(0)
		, minValue(0)
		, maxValue(10)
	{
		setName("Value");
	}

} // namespace RBX
