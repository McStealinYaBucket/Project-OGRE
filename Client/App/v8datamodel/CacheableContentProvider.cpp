/* App/v8datamodel/CacheableContentProvider.cpp -- October 2013 STUB. */

#include "stdafx.h"
#include "decomp.h"

#include "V8DataModel/CacheableContentProvider.h"

namespace RBX {
	const char* const sCacheableContentProvider = "CacheableContentProvider";
	CacheableContentProvider::CacheableContentProvider() {}
}

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX {




// STUB: PLAYER 0x0074cf20
// STUB: STUDIO 0x0088d860
__declspec(noinline) void CacheableContentProvider::markContentFailed(const std::string& id)
{
	STUB(0x0088d860);
}

// FUNCTION: PLAYER 0x0074d6d0
// FUNCTION: STUDIO 0x0088de20
void CacheableContentProvider::ErrorTask(const std::string& id)
{
	markContentFailed(id);
}



}
