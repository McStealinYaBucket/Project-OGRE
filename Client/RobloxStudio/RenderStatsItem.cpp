/* RobloxStudio/RenderStatsItem.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/**
 * RenderStatsItem.cpp
 * Copyright (c) 2013 ROBLOX Corp. All Rights Reserved.
 */

#include "stdafx.h"
#include "decomp.h"
#include "RenderStatsItem.h"
#include "rbx/SystemUtil.h"

// Roblox Headers
#include "util/Profiling.h"

RenderStatsItem::RenderStatsItem(const RBX::RenderStats& renderStats)
: m_renderStats(renderStats)
{
}

// 2013 makes a live profiling item here (STUDIO 0x007ca600); this one only has the profiler's name.
static RBX::Stats::Item* addProfiler(RBX::Stats::Item* parent, const boost::scoped_ptr<RBX::Profiling::CodeProfiler>& profiler)
{
	return parent->createChildItem(profiler->name.c_str());
}

// STUB: STUDIO 0x0043e660
boost::shared_ptr<RenderStatsItem> RenderStatsItem::create(const RBX::RenderStats& renderStats)
{
	boost::shared_ptr<RenderStatsItem> result(RBX::Creatable<RBX::Instance>::create<RenderStatsItem, const RBX::RenderStats&>(renderStats));

	RBX::Stats::Item* total = addProfiler(result.get(), renderStats.cpuRenderTotal);
	addProfiler(total, renderStats.culling);
	addProfiler(total, renderStats.flip);
	addProfiler(total, renderStats.renderObjects);
	addProfiler(total, renderStats.updateLighting);
	addProfiler(total, renderStats.adorn2D);
	addProfiler(total, renderStats.adorn3D);
	addProfiler(total, renderStats.visualEngineSceneUpdater);
	addProfiler(total, renderStats.finishRendering);
	addProfiler(total, renderStats.renderTargetUpdate);
	addProfiler(total, renderStats.updateDynamicParts);
	addProfiler(total, renderStats.frameRateManager);
	RBX::Stats::Item* sceneGraph = addProfiler(total, renderStats.updateSceneGraph);
	addProfiler(sceneGraph, renderStats.updateAllInvalidParts);
	addProfiler(sceneGraph, renderStats.updateDynamicsAndAggregateStatics);

	result->m_videoMemory = result->createChildItem("Memory")->createChildItem("Video");
	RBX::Stats::Item* stateChanges = result->createChildItem("State Changes");
	result->m_majorStateChanges = stateChanges->createChildItem("Major");
	result->m_minorStateChanges = stateChanges->createChildItem("Minor");
	return result;
}

void RenderStatsItem::update()
{
	RBX::Stats::Item::update();

    m_videoMemory->formatMem(size_t(RBX::SystemUtil::getVideoMemory()));
}

void RenderStatsItem::addBucketToItem(RBX::Stats::Item* item, const RBX::Profiling::BucketProfile& bucketProfile)
{
	STUB(0x7d000020);
}
