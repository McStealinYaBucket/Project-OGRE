/* Base/util/StringConv.cpp -- October 2013: the UTF-8 / UTF-16 helpers Win/VersionInfo.cpp uses, from the
   bytes at PLAYER 0x009b8060 and 0x009b8100 (STUDIO 0x00a72540, 0x00a725e0): one call sizes the result, a
   second fills it. */

#include <windows.h>
#include <string>

namespace RBX {

	// STUB: PLAYER 0x009b8060
	// STUB: STUDIO 0x00a72540
	std::string utf8_encode(const std::wstring& path)
	{
		int size = WideCharToMultiByte(CP_UTF8, 0, path.c_str(), path.size(), NULL, 0, NULL, NULL);
		std::string result(size, 0);
		WideCharToMultiByte(CP_UTF8, 0, path.c_str(), path.size(), const_cast<char*>(result.c_str()), size, NULL, NULL);
		return result;
	}

	// STUB: PLAYER 0x009b8100
	// STUB: STUDIO 0x00a725e0
	std::wstring utf8_decode(const std::string& path)
	{
		int size = MultiByteToWideChar(CP_UTF8, 0, path.c_str(), path.size(), NULL, 0);
		std::wstring result(size, 0);
		MultiByteToWideChar(CP_UTF8, 0, path.c_str(), path.size(), const_cast<wchar_t*>(result.c_str()), size);
		return result;
	}

}
