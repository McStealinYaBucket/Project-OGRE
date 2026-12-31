/* App/util/UintSet.cpp -- October 2013. A set of unsigned ints as a ring of 32-bit words, one bit a value, that hands back its
   smallest value first. The class is declared in Network/ClusterUpdateBuffer.h, its only user here. */

#include "stdafx.h"
#include "../../Network/ClusterUpdateBuffer.h"
#include "rbx/Debug.h"
#include <intrin.h>
#include "decomp.h"

#pragma intrinsic(_BitScanForward)

namespace RBX {

// FUNCTION: PLAYER 0x00821c90
// FUNCTION: STUDIO 0x00915cd0
unsigned int UintSet::size() const
{
	return internalSize;
}

// STUB: STUDIO 0x00915ce0
bool UintSet::chk(unsigned int value) const
{
	const unsigned int word = value >> 5;
	const unsigned int flag = 1 << (value & 31);
	if (empty || word < firstWord || word > lastWord)
		return false;
	return (data[(start - firstWord + word) & mask] & flag) != 0;
}

// STUB: PLAYER 0x00821cf0
// STUB: STUDIO 0x00915d30
void UintSet::pop(unsigned int* out)
{
	RBXASSERT(internalSize);
	RBXASSERT(count);
	const unsigned int word = firstWord;
	unsigned int& lastData = data[start & mask];
	RBXASSERT(lastData);

	const unsigned int flag = lastData & ~(lastData - 1);
	RBXASSERT(flag != 0);
	RBXASSERT((flag & (flag - 1)) == 0);
	lastData &= ~flag;

	--internalSize;
	empty = internalSize == 0;
	if (empty)
	{
		firstWord = 0xffffffff;
		lastWord = 0xffffffff;
	}
	while (count != 0 && data[start & mask] == 0)
	{
		RBXASSERT(count > 0);
		start = (start + 1) & mask;
		--count;
		++firstWord;
	}

	unsigned long bit;
	_BitScanForward(&bit, flag);
	*out = (word << 5) + bit;
}

// STUB: STUDIO 0x00915f70
void UintSet::grow()
{
	if (count != data.size())
		return;
	std::vector<unsigned int> bigger(std::max<unsigned int>(count * 2, 32), 0);
	if (!data.empty())
	{
		const unsigned int firstSegment = data.size() - start;
		const unsigned int secondSegment = count - firstSegment;
		RBXASSERT(firstSegment + secondSegment == data.size());
		memcpy(&bigger[0], &data[0] + start, firstSegment * sizeof(unsigned int));
		memcpy(&bigger[0] + firstSegment, &data[0], secondSegment * sizeof(unsigned int));
	}
	start = 0;
	data.swap(bigger);
	RBXASSERT((data.size() & (data.size() - 1)) == 0);
	mask = data.size() - 1;
}

// 2013 leaves no meaningful return value; the callers here ignore it.
// STUB: PLAYER 0x00822150
// STUB: STUDIO 0x00916120
bool UintSet::insert(unsigned int value)
{
	const unsigned int word = value >> 5;
	const unsigned int flag = 1 << (value & 31);
	if (empty)
	{
		firstWord = word;
		lastWord = word;
		pushBack(flag);
		++internalSize;
		empty = false;
		return true;
	}
	if (word < firstWord)
	{
		for (unsigned int missing = firstWord - word; missing != 0; --missing)
			pushFront(0);
		firstWord = word;
	}
	else if (word > lastWord)
	{
		for (unsigned int missing = word - lastWord; missing != 0; --missing)
			pushBack(0);
		lastWord = word;
	}
	unsigned int& bits = data[(start - firstWord + word) & mask];
	const bool added = (bits & flag) == 0;
	internalSize += added;
	bits |= flag;
	return added;
}

} // namespace RBX
