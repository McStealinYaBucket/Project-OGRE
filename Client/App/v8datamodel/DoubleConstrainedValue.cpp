/* App/v8datamodel/DoubleConstrainedValue.cpp -- October 2013. */

#include "stdafx.h"

#include "V8DataModel/DoubleConstrainedValue.h"

namespace RBX {

	const char* const sDoubleConstrainedValue = "DoubleConstrainedValue";

	template<> Reflection::EventDesc<DoubleConstrainedValue, void(double)> DoubleConstrainedValue::event_Changed(&DoubleConstrainedValue::valueChangedSignal, "Changed", "value", Security::None);
	template<> Reflection::EventDesc<DoubleConstrainedValue, void(double)> DoubleConstrainedValue::event_changedDeprecated(&DoubleConstrainedValue::valueChangedSignal, "changed", "value", Security::None, Reflection::Descriptor::Attributes::deprecated(event_Changed));
	template<> Reflection::BoundProp<double> DoubleConstrainedValue::prop_MinValue("MinValue", category_Data, &DoubleConstrainedValue::minValue);
	template<> Reflection::BoundProp<double> DoubleConstrainedValue::prop_MaxValue("MaxValue", category_Data, &DoubleConstrainedValue::maxValue);
	template<> Reflection::PropDescriptor<DoubleConstrainedValue, double> DoubleConstrainedValue::prop_Value("Value", category_Data, &DoubleConstrainedValue::getValue, &DoubleConstrainedValue::setValue, Reflection::PropertyDescriptor::UI);
	template<> Reflection::PropDescriptor<DoubleConstrainedValue, double> DoubleConstrainedValue::prop_ValueRaw("ConstrainedValue", category_Data, &DoubleConstrainedValue::getValue, &DoubleConstrainedValue::setValue, Reflection::PropertyDescriptor::STREAMING);
	template<> Reflection::PropDescriptor<DoubleConstrainedValue, double> DoubleConstrainedValue::prop_valueDeprecated("value", category_Data, &DoubleConstrainedValue::getValue, &DoubleConstrainedValue::setValue, Reflection::PropertyDescriptor::Attributes::deprecated(prop_Value, Reflection::PropertyDescriptor::HIDDEN_SCRIPTING));

	template<>
	DoubleConstrainedValue::ConstrainedValue()
		: value(0)
		, minValue(0)
		, maxValue(1)
	{
		setName("Value");
	}

} // namespace RBX
