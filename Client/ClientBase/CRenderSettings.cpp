/* ClientBase/CRenderSettings.cpp -- GfxBase's RBX::CRenderSettings constructor, October 2013 (compiled into
   the GfxBase library, unoptimized as in 2013). It sits here beside the stand-in class declaration in
   RenderSettingsItem.h because Client/Rendering belongs to the other contributor. */

#include "RenderSettingsItem.h"

namespace RBX {

	// STUB: PLAYER 0x009c5ce0
	// FUNCTION: STUDIO 0x006c20b0
	CRenderSettings::CRenderSettings()
		: graphicsMode(AutoGraphicsMode)
		, antialiasingMode(AntialiasingOff)
		, shadowMode(c_shadowMode0)
		, frameRateManagerMode(FrameRateManagerAuto)
		, qualityLevel(QualityAuto)
		, resolutionPreference(ResolutionAuto)
		, autoQualityLevel(1)
		, maxQualityLevel(QualityLevelMax)
		, minCullDistance(50)
		, debugShowBoundingBoxes(false)
		, enableFRM(false)
		, m_unk0x2a(0, 0)
		, m_unk0x2e(0, 0)
		, fullscreenSize(800, 600)
		, windowSize(800, 600)
		, showAggregation(false)
		, drawConnectors(false)
		, m_unk0x3c(true)
		, eagerBulkExecution(false)
		, textureCacheSize(0x2000000)
		, meshCacheSize(0x2000000)
	{
	}

}
