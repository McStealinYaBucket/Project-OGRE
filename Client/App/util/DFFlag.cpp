/* App/util/DFFlag.cpp — October 2013 (see header). */

#include "stdafx.h"

#include "Util/DFFlag.h"

namespace DFFlag {

} // namespace DFFlag

// Registered in 2013 by the files that use them (their own initializer blocks), not yet moved there.
// Defaults are the originals' .data/.bss values.
#include "FastLog.h"
DYNAMIC_FASTFLAGVARIABLE(PromoteAssemblyModifications, false)
DYNAMIC_FASTFLAGVARIABLE(GetAccurateScriptInfoResultsFromScriptContext, false)
