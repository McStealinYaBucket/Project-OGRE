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

boost::shared_ptr<RenderStatsItem> RenderStatsItem::create(const RBX::RenderStats& renderStats)
{
	STUB(0x7d000021);
	return boost::shared_ptr<RenderStatsItem>();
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
