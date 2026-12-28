/* CompactEnum.h -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
#pragma once

namespace RBX {

template <typename Enum, typename Storage> class CompactEnum
{
public:
	CompactEnum()
	{
	}

	CompactEnum(Enum value): data(value)
	{
	}

	operator Enum() const
	{
		return static_cast<Enum>(data);
	}

private:
	Storage data;
};

}
