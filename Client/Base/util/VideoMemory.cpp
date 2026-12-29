/* Base/util/VideoMemory.cpp -- October 2013: SystemUtil::getVideoMemory and the DirectDraw query it jumps to,
   from STUDIO 0x00a68be0 and 0x00a77ac0 (PLAYER 0x009b59b0 and 0x009c0c30). The log text names the channel. */

#include <windows.h>
#include <objbase.h>
#include <initguid.h>
#include <ddraw.h>

#include "FastLog.h"

LOGVARIABLE(DXVideoMemory, 0)

namespace {
	bool initialized = false;
	DWORD totalVideoMemory = 0;

	// STUB: PLAYER 0x009c0c30
	// STUB: STUDIO 0x00a77ac0
	unsigned int queryVideoMemory()
	{
		if (initialized)
		{
			FASTLOG1(FLog::DXVideoMemory, "DXVRAM: Already initialized, returning %d", totalVideoMemory);
			return totalVideoMemory;
		}

		HRESULT hr = CoInitialize(NULL);
		if (FAILED(hr))
			FASTLOG1(FLog::DXVideoMemory, "DXVRAM: CoInitialize returned %x", hr);

		IDirectDraw7* directDraw = NULL;
		DWORD freeVideoMemory = 0;
		hr = CoCreateInstance(CLSID_DirectDraw, NULL, CLSCTX_INPROC_SERVER, IID_IDirectDraw7, (void**)&directDraw);
		if (FAILED(hr))
		{
			FASTLOG1(FLog::DXVideoMemory, "DXVRAM: CoCreateInstance returned %x", hr);
		}
		else
		{
			hr = directDraw->Initialize(NULL);
			if (FAILED(hr))
			{
				FASTLOG1(FLog::DXVideoMemory, "DXVRAM: DirectDraw::Initialize returned %x", hr);
			}
			else
			{
				DDSCAPS2 caps;
				caps.dwCaps = DDSCAPS_VIDEOMEMORY | DDSCAPS_LOCALVIDMEM;
				hr = directDraw->GetAvailableVidMem(&caps, &totalVideoMemory, &freeVideoMemory);
				if (FAILED(hr))
				{
					FASTLOG1(FLog::DXVideoMemory, "DXVRAM: GetAvailableVidMem returned %x", hr);
					totalVideoMemory = 0;
					freeVideoMemory = 0;
				}
				else
				{
					FASTLOG2(FLog::DXVideoMemory, "DXVRAM: GetAvailableVidMem succeeded, total %d, free %d", totalVideoMemory, freeVideoMemory);
				}
				directDraw->Release();
			}
		}

		CoUninitialize();
		initialized = true;
		return totalVideoMemory;
	}
}

namespace RBX {
namespace SystemUtil {

	// FUNCTION: PLAYER 0x009b59b0
	// FUNCTION: STUDIO 0x00a68be0
	size_t getVideoMemory()
	{
		return queryVideoMemory();
	}

}
}
