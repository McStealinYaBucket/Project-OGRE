/* V8DataModel/IntConstrainedValue.h -- October 2013. RTTI: ConstrainedValue<int, sIntConstrainedValue>. */

#pragma once

#include "V8DataModel/ConstrainedValue.h"

namespace RBX {

	extern const char* const sIntConstrainedValue;
	typedef ConstrainedValue<int, sIntConstrainedValue> IntConstrainedValue;

} // namespace RBX
