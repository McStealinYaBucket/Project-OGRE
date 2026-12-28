// Network/Replicator.GCJob.cpp -- October 2013: only its fast variables so far.
// Fast variables 2013 registers from this object (initializers from PLAYER 0x00a63b60, STUDIO 0x00b108f0).
#include "FastLog.h"

DYNAMIC_LOGVARIABLE(PartStreamingGCMinRegionLength, 2)
DYNAMIC_FASTFLAGVARIABLE(UseRenderingDistanceAsStreamingRadiusCap, true)
FASTINTVARIABLE(StreamOutCompressionIdListLengthThreshold, 250)
#ifdef OGRE_TARGET_PLAYER
DYNAMIC_FASTFLAGVARIABLE(DisableBatchPartHandlingInGC, false)
#endif
