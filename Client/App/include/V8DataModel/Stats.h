// V8DataModel/Stats.h: 2016 spelling.
#pragma once
#include "V8DataModel/StatsItem.h"
#include "decomp.h"
#include "V8DataModel/StatsService.h"
#include "V8DataModel/TypedStatsItem.h"

// 2016 text of classes the 2013 RTTI also has (wave 25)
namespace RBX { namespace Stats {
class TypedMemItem : public TypedStatsItem<size_t>
		{
		public:
			TypedMemItem(const size_t* value)
				:TypedStatsItem<size_t>(value)
			{
			}
			//- virtual void update()
//- {
//- formatMem(func());
//- }
		};
}}
namespace RBX { namespace Stats {
class TypedPercentItem : public TypedStatsItem<float>
		{
		public:
			TypedPercentItem(const float* value)
				:TypedStatsItem<float>(value)
			{
			}
			virtual void update()
			{
	STUB(0x7d000001);
}
		};
}}
