#pragma once

#include "rbx/declarations.h"
#include <string>
#include <istream>

namespace RBX {

	class RBXInterface MD5Hasher
	{
	public:
		static MD5Hasher* create();
		virtual ~MD5Hasher() {}
		virtual void addData(std::istream& data) = 0;
		virtual void addData(const std::string& data) = 0;
		virtual void addData(const char* data, size_t nBytes) = 0;
		virtual std::string toString() = 0;	// by value (STUDIO 0x0077b2b0)
		virtual const char* c_str() = 0;

		// No toBuffer in 2013: MD5HasherImpl's vftable (PLAYER 0x00b30e84) has 6 slots,
		// dtor, addData x3, toString, c_str (iOS 10-29 agrees).

		// Before 03-12-07 the hashing function didn't pad bytes with '0'
		static std::string convertToLegacyHash(std::string hash);
	};
	
	std::string CollectMd5Hash(const std::string& fileName);
    std::string ComputeMd5Hash(const std::string& data);

}//namespace