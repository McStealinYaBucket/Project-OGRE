/* V8DataModel/DoubleConstrainedValue.h -- October 2013. RTTI: ConstrainedValue<double, sDoubleConstrainedValue>. */

#pragma once

#include "V8DataModel/ConstrainedValue.h"

namespace RBX {

	extern const char* const sDoubleConstrainedValue;
	typedef ConstrainedValue<double, sDoubleConstrainedValue> DoubleConstrainedValue;

} // namespace RBX
