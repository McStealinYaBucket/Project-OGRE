/* App/util/FastFlags.cpp — October 2013 (static fast-flag storage).

   See include/Util/FastFlags.h for the symbol evidence and for the
   documented DELTA on the *values* (server-delivered at run time in the
   binary; fixed defaults here). */

#include "stdafx.h"

#include "Util/FastFlags.h"

namespace FFlag {

} // namespace FFlag

namespace DFFlag {

} // namespace DFFlag

namespace DFInt {

} // namespace DFInt

// Registered in 2013 by the files that use them (their own initializer blocks), not yet moved there.
// Defaults are the originals' .data/.bss values.
#include "FastLog.h"
FASTFLAGVARIABLE(PhysicsAllowAutoJointsWithSmallParts_DE6056, false)
FASTFLAGVARIABLE(RoundGuiAbsoluteSizeAndPosition, true)
FASTFLAGVARIABLE(CheckMouseOverWithClipping, true)
FASTFLAGVARIABLE(Physics60HZ, false)
FASTFLAGVARIABLE(LuaDebugger, false)
FASTFLAGVARIABLE(DebugCrashEnabled, true)
FASTFLAGVARIABLE(CamelCaseHackEnabled, true)
FASTFLAGVARIABLE(ImmediateYieldResultsEnabled, false)
FASTFLAGVARIABLE(AreSoundsFiltered, false)
FASTFLAGVARIABLE(DE4528Fixed, false)
FASTFLAGVARIABLE(FilterEmoteChat, false)
DYNAMIC_FASTFLAGVARIABLE(ShutdownScriptsThatGenerateSuperLongStrings, true)
DYNAMIC_FASTFLAGVARIABLE(LuaExceptionSignalEnabled, false)
DYNAMIC_FASTINTVARIABLE(LuaExceptionPlaceFilter, 0)
DYNAMIC_FASTINTVARIABLE(LuaExceptionThrottlingPercentage, 0)
