#pragma once

#include "GfxBase/IAdornable.h"
#include "Util/IndexArray.h"
#include "rbx/boost.hpp"
#include <vector>

namespace RBX {

class Adorn;
class Camera;

// Sorts the IAdornables below one root by how they draw. It has no vtable: Workspace's constructor (STUDIO 0x008357b0)
// allocates 0x30 bytes and only builds the three arrays (0x00795a00).
// SIZE 0x30
class IAdornableCollector
{
private:
	IndexArray<IAdornable, &IAdornable::indexFunc2d> renderable2ds;					// 0x00
	IndexArray<IAdornable, &IAdornable::indexFunc3d> renderable3ds;					// 0x10
	IndexArray<IAdornable, &IAdornable::indexFunc3dSorted> renderable3dSorteds;		// 0x20

public:
	IAdornableCollector() {}
	~IAdornableCollector();

	void recomputeShouldRender(IAdornable* iR);
	void onRenderableDescendantAdded(IAdornable* iR);
	void onRenderableDescendantRemoving(IAdornable* iR);

	void render2dItems(Adorn* adorn);
	void render3dAdornItems(Adorn* adorn);
	void append3dSortedAdornItems(std::vector<IAdornable*>& sortedAdorn, const Camera* camera) const;
};

} // namespace RBX
