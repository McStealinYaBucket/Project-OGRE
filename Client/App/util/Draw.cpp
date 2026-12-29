#include "stdafx.h"
#include "AppDraw/Draw.h"
#include "SelectState.h"
#include "GfxBase/Part.h"
#include "Gui/Adorn.h"

#include "G3D/AABox.h"

namespace RBX {

G3D::Color4 Draw::m_selectColor(0.05f, 0.6f, 1.0f, 1.0f);
G3D::Color4 Draw::m_hoverOverColor(0.7f, 0.9f, 1.0f, 1.0f);
bool Draw::m_showHoverOver = true;

void Draw::setSelectColor(const G3D::Color4& color)
{
	m_selectColor = color;
}

void Draw::setHoverOverColor(const G3D::Color4& color)
{
	m_hoverOverColor = color;
}

// The twelve edges of the part's box
void Draw::selectionBox(const Part& part, Adorn* adorn, const G3D::Color4& selectColor, float lineThickness)
{
	const G3D::Vector3 half = part.gridSize * 0.5f;
	const float t = lineThickness;

	adorn->setObjectToWorldMatrix(part.coordinateFrame);
	for (int axis = 0; axis < 3; ++axis)
	{
		const int u = (axis + 1) % 3, v = (axis + 2) % 3;
		for (int corner = 0; corner < 4; ++corner)
		{
			G3D::Vector3 center = G3D::Vector3::zero();
			center[u] = corner & 1 ? half[u] : -half[u];
			center[v] = corner & 2 ? half[v] : -half[v];

			G3D::Vector3 extent(t, t, t);
			extent[axis] = half[axis] + t;
			adorn->box(G3D::AABox(center - extent, center + extent), selectColor);
		}
	}
}

void Draw::selectionBox(const Part& part, Adorn* adorn, SelectState selectState, float lineThickness)
{
	selectionBox(part, adorn, selectState == SELECT_HOVER ? m_hoverOverColor : m_selectColor, lineThickness);
}

} // namespace RBX
