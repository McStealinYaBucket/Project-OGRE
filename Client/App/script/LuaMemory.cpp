/* App/script/LuaMemory.cpp -- October 2013 (Lua pool allocator).
   See script/LuaMemory.h for evidence. */

#include "stdafx.h"

#include "script/LuaMemory.h"
#include "security/SecurityContext.h"
#include "FastLog.h"

#include <algorithm>
#include <cstdlib>
#include <cstring>

LOGGROUP(LuaMemoryPool);

namespace RBX {

	size_t LuaAllocator::heapLimit = 0;

	// FUNCTION: PLAYER 0x0086b240
	// FUNCTION: STUDIO 0x009ad260
	LuaAllocator::~LuaAllocator()
	{
		if (!memPools.empty())
		{
			for (size_t i = 0; i < memPools.size(); ++i)
			{
				delete memPools[i];
				memPools[i] = NULL;
			}
			memPools.clear();
		}
	}

	// mac: 0x17C950 (210B, batch317).
	// FUNCTION: PLAYER 0x0086b300
	// FUNCTION: STUDIO 0x009ad320
	LuaAllocator::LuaAllocator(bool usePool)
		: heapSize(0)
		, heapCount(0)
		, maxHeapSize(0)
		, maxHeapCount(0)
	{
		if (usePool)
		{
			for (int size = 28; size <= 88; size += 4)
				memPools.push_back(new boost::pool<>(size));
		}
	}

	// Pools hold blocks of 28, 32, ... 88 bytes (STUDIO 0x009ad020); -1 for every other size.
	int poolIndex(size_t size)
	{
		if ((int)size % 4 == 0)
		{
			int index = ((size - 24) >> 2) - 1;
			if (index < 16)
				return index;
		}
		return -1;
	}

	bool LuaAllocator::hasSpace(long diff)
	{
		if (heapLimit > 0 && diff > 0 && (size_t)(diff + heapSize) > heapLimit
			&& (RBX::Security::Context::current().identity == RBX::Security::GameScript_
				|| RBX::Security::Context::current().identity == RBX::Security::RobloxGameScript_))
			return false;
		return true;
	}

	// Static entry (0x17CAD6, 13B: forwards to the member).
	void* LuaAllocator::alloc(void* ud, void* ptr, size_t osize, size_t nsize)
	{
		LuaAllocator* allocator = reinterpret_cast<LuaAllocator*>(ud);
		return allocator->alloc(ptr, osize, nsize);
	}











	// mac: 0x17CB2C (990B, batch318).
	// STUB: PLAYER 0x0086b400
	// STUB: STUDIO 0x009ad420
	void* LuaAllocator::alloc(void* ptr, size_t osize, size_t nsize)
	{
		long diff = nsize - osize;
		if (!hasSpace(diff))
		{
			FASTLOG(FLog::LuaMemoryPool, "lua alloc has no space");
			return NULL;
		}
		void* result;
		if (!memPools.empty())
		{
			if (nsize == 0)
			{
				int index = poolIndex(osize);
				if (index > -1)
				{
					RBXASSERT(osize == memPools[index]->get_requested_size());
					memPools[index]->free(ptr); result = NULL;
				}
				else
				{	free(ptr);
					result = NULL;	}
			}
			else
			{
				int index1 = poolIndex(nsize);
				if (index1 > -1)
				{

					RBXASSERT(nsize == memPools[index1]->get_requested_size());
					result = memPools[index1]->malloc();
					memcpy(result, ptr, std::min(nsize, osize));
					int index2 = poolIndex(osize);
					if (index2 > -1)
					{




						RBXASSERT(osize == memPools[index2]->get_requested_size());
						memPools[index2]->free(ptr);
					}
				}
				else
				{
					int index2 = poolIndex(osize);
					if (index2 > -1)
					{

						RBXASSERT(osize == memPools[index2]->get_requested_size());
						result = malloc(nsize);
						memcpy(result, ptr, std::min(osize, nsize));
						memPools[index2]->free(ptr);
					}
					else
						result = realloc(ptr, nsize);
				}
			}
		}
		else
		{
			if (nsize == 0)
			{
				free(ptr);
				result = NULL;
			}
			else
				result = realloc(ptr, nsize);
		}
		heapSize += diff;
		if (osize == 0)
			heapCount++;
		if (nsize == 0)
			heapCount--;
		maxHeapSize = std::max(maxHeapSize, heapSize);
		maxHeapCount = std::max(maxHeapCount, heapCount);
		return result;
	}

	// mac: 0x17CAAE (40B, batch590).
	void LuaAllocator::getHeapStats(size_t& a, size_t& b, size_t& c, size_t& d) const
	{
		a = heapSize;
		b = heapCount;
		c = maxHeapSize;
		d = maxHeapCount;
	}

	// mac: 0x17CA98 (22B, batch590).
	void LuaAllocator::clearHeapMax()
	{
		maxHeapSize = 0;
		maxHeapCount = 0;
	}

} // namespace RBX
