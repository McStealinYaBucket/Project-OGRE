/* Util/FixedSizeCircularBuffer.h -- October 2013 reconstruction. The terrain codec's history of the
   last Size cells: items, then head and size (encodeFromPosition STUDIO 0x006272b0). */
#pragma once

namespace RBX {

template<class T, unsigned int Size>
class FixedSizeCircularBuffer
{
	T items[Size];
	unsigned int head;
	unsigned int count;

public:
	FixedSizeCircularBuffer() : head(0), count(0) {}

	void push_front(const T& value)
	{
		head = (head - 1) % Size;
		items[head] = value;
		if (count < Size)
			++count;
	}

	const T& operator[](unsigned int index) const { return items[(head + index) % Size]; }

	// index is left at the item's position, or at size() when it is not held
	__forceinline bool find(const T& value, unsigned int& index) const
	{
		for (index = 0; index < count; ++index)
			if (items[(head + index) % Size] == value)
				return true;
		return false;
	}
};

} // namespace RBX
