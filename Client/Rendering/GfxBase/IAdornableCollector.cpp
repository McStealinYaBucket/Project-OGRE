#include "GfxBase/IAdornableCollector.h"
#include "V8DataModel/Camera.h"
#include "FastLog.h"
#include "rbx/Debug.h"

LOGGROUP(AdornableLifetime)
LOGGROUP(AdornRenderStats)

namespace RBX {

// FUNCTION: PLAYER 0x009ca750
// FUNCTION: STUDIO 0x006c6c80
void IAdornable::shouldRenderSetDirty()
{
	if (bucket)
		bucket->recomputeShouldRender(this);
}

// FUNCTION: PLAYER 0x009ca780
// FUNCTION: STUDIO 0x006c6cb0
void IAdornable::calculateDepth(const Camera* camera)
{
	unk14 = camera->dot(render3dSortedPosition());
}

// The asserts keep their 2013 line numbers.
// FUNCTION: PLAYER 0x009ca7b0
// FUNCTION: STUDIO 0x006c6ce0
IAdornableCollector::~IAdornableCollector()
{
	FASTLOG1(FLog::AdornableLifetime, "Adornable Collector %p deleted", this);
	FASTLOG3(FLog::AdornableLifetime, "Renderables 2D: %u 3D: %u 3DSorted: %u", renderable2ds.size(), renderable3ds.size(), renderable3dSorteds.size());
















	RBXASSERT(renderable2ds.size() == 0);
	RBXASSERT(renderable3ds.size() == 0);
	RBXASSERT(renderable3dSorteds.size() == 0);
}
// FUNCTION: PLAYER 0x009ca9b0
// FUNCTION: STUDIO 0x006c6ee0
void IAdornableCollector::recomputeShouldRender(IAdornable* iR) {
	RBXASSERT(iR->bucket == this);
	if (iR->shouldRender2d()) {
		if (!renderable2ds.fastContains(iR)) {
			FASTLOG2(FLog::AdornableLifetime, "Collector %p: Adding 2D adorn %p", this, iR);
			renderable2ds.fastAppend(iR);
		}
	} else if (renderable2ds.fastContains(iR)) {
			FASTLOG2(FLog::AdornableLifetime, "Collector %p: Removing 2D adorn %p", this, iR);
			renderable2ds.fastRemove(iR);
	}
	if (iR->shouldRender3dAdorn()) {
		if (!renderable3ds.fastContains(iR)) {
			FASTLOG2(FLog::AdornableLifetime, "Collector %p: Adding 3D adorn %p", this, iR);
			renderable3ds.fastAppend(iR);
		}
	} else if (renderable3ds.fastContains(iR)) {
			FASTLOG2(FLog::AdornableLifetime, "Collector %p: Removing 3D adorn %p", this, iR);
			renderable3ds.fastRemove(iR);
	}
	if (iR->shouldRender3dSortedAdorn()) {
		if (!renderable3dSorteds.fastContains(iR)) {
			FASTLOG2(FLog::AdornableLifetime, "Collector %p: Adding 3DSort adorn %p", this, iR);
			renderable3dSorteds.fastAppend(iR);
		}
	} else if (renderable3dSorteds.fastContains(iR)) {
			FASTLOG2(FLog::AdornableLifetime, "Collector %p: Removing 3DSort adorn %p", this, iR);
			renderable3dSorteds.fastRemove(iR);
	}
}

// FUNCTION: PLAYER 0x009cac50
// FUNCTION: STUDIO 0x006c7180
void IAdornableCollector::onRenderableDescendantAdded(IAdornable* iR)
{












	RBXASSERT(iR->index2d == -1);
	RBXASSERT(iR->index3d == -1);
	RBXASSERT(iR->index3dSorted == -1);
	RBXASSERT(iR->bucket == NULL);
	iR->bucket = this;
	recomputeShouldRender(iR);
}
// FUNCTION: PLAYER 0x009cadb0
// FUNCTION: STUDIO 0x006c72e0
void IAdornableCollector::onRenderableDescendantRemoving(IAdornable* iR)
{


	RBXASSERT(iR->bucket == this);
	if (renderable2ds.fastContains(iR)) {
		FASTLOG2(FLog::AdornableLifetime, "Collector %p: Removing 2D adorn %p", this, iR);
		renderable2ds.fastRemove(iR);
	}
	if (renderable3ds.fastContains(iR)) {
		FASTLOG2(FLog::AdornableLifetime, "Collector %p: Removing 3D adorn %p", this, iR);
		renderable3ds.fastRemove(iR);
	}
	if (renderable3dSorteds.fastContains(iR)) {
		FASTLOG2(FLog::AdornableLifetime, "Collector %p: Removing 3DSort adorn %p", this, iR);
		renderable3dSorteds.fastRemove(iR);
	}
	iR->bucket = NULL;





	RBXASSERT(iR->index2d == -1);
	RBXASSERT(iR->index3d == -1);
	RBXASSERT(iR->index3dSorted == -1);
}

// FUNCTION: PLAYER 0x009cb010
// FUNCTION: STUDIO 0x006c7540
void IAdornableCollector::render2dItems(Adorn* adorn)
{
	FASTLOG1(FLog::AdornRenderStats, "Rendering 2D Adorn Items, %u items", renderable2ds.size());
	for (int i = 0; i < renderable2ds.size(); ++i)
		renderable2ds[i]->render2d(adorn);
}

// FUNCTION: PLAYER 0x009cb0a0
// FUNCTION: STUDIO 0x006c75d0
void IAdornableCollector::render3dAdornItems(Adorn* adorn)
{
	FASTLOG1(FLog::AdornRenderStats, "Rendering 3D Adorn Items, %u items", renderable3ds.size());
	for (int i = 0; i < renderable3ds.size(); ++i)
		renderable3ds[i]->render3dAdorn(adorn);
}

// FUNCTION: PLAYER 0x009cb130
// FUNCTION: STUDIO 0x006c7660
void IAdornableCollector::append3dSortedAdornItems(std::vector<IAdornable*>& sortedAdorn, const Camera* camera) const
{
	FASTLOG1(FLog::AdornRenderStats, "Rendering 3DSort Adorn Items, %u items", renderable3dSorteds.size());
	for (int i = 0; i < renderable3dSorteds.size(); ++i)
	{
		renderable3dSorteds[i]->calculateDepth(camera);
		sortedAdorn.push_back(renderable3dSorteds[i]);
	}
}

} // namespace RBX
