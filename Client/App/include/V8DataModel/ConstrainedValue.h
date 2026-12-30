/* V8DataModel/ConstrainedValue.h -- October 2013, from the 2013 bytes (STUDIO 0x0073b150, 0x0073b290, 0x0073b3d0, 0x008bdcb0).
   A value kept between MinValue and MaxValue. */

#pragma once

#include "V8Tree/Instance.h"
#include "V8DataModel/Configuration.h"

namespace RBX {

	template<class ValueType, const char* const& sName>
	class ConstrainedValue
		: public DescribedCreatable<ConstrainedValue<ValueType, sName>, Instance, sName>
	{
		ValueType value;
		ValueType minValue;
		ValueType maxValue;

	public:
		rbx::signal<void(ValueType)> valueChangedSignal;

		static Reflection::BoundProp<ValueType> prop_MinValue;
		static Reflection::BoundProp<ValueType> prop_MaxValue;
		static Reflection::PropDescriptor<ConstrainedValue, ValueType> prop_Value;
		static Reflection::PropDescriptor<ConstrainedValue, ValueType> prop_ValueRaw;
		static Reflection::PropDescriptor<ConstrainedValue, ValueType> prop_valueDeprecated;
		static Reflection::EventDesc<ConstrainedValue, void(ValueType)> event_Changed;
		static Reflection::EventDesc<ConstrainedValue, void(ValueType)> event_changedDeprecated;

		ConstrainedValue();

		ValueType getValue() const { return value; }
		void setValue(ValueType newValue)
		{
			newValue = std::min(std::max(newValue, minValue), maxValue);
			if (value != newValue)
			{
				value = newValue;
				this->raisePropertyChanged(prop_ValueRaw);
				this->raisePropertyChanged(prop_Value);
				valueChangedSignal(value);
			}
		}

	protected:
		/*override*/ bool askSetParent(const Instance* instance) const
		{
			return Instance::fastDynamicCast<Configuration>(instance) != NULL;
		}
	};

} // namespace RBX
