#include "stdafx.h"
#include "AppDraw/Draw.h"
#include "SelectState.h"
#include "GfxBase/Part.h"
#include "Gui/Adorn.h"
#include "AppDraw/DrawAdorn.h"
#include "V8DataModel/Camera.h"
#include "Util/Math.h"
#include "Util/Extents.h"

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

// Two quads across each end of a cylinder part
// STUB: PLAYER 0x009c5160
// STUB: STUDIO 0x00a77ea0
static void cylinderEnds(float halfZ, float sizeX, Adorn* adorn)
{
	const float x = sizeX * 0.51f;
	const float length = halfZ * 0.7f;

	for (int end = 0; end < 2; ++end)
	{
		const float sign = end == 0 ? 1.0f : -1.0f;
		const float px = end == 0 ? x : -x;
		for (int bar = 0; bar < 2; ++bar)
		{
			const float y = (bar == 0 ? length : 0.1f) * sign;
			const float z = bar == 0 ? 0.1f : length;
			const G3D::Vector3 a(px, -y, z);
			const G3D::Vector3 b(px, -y, -z);
			const G3D::Vector3 c(px, y, -z);
			const G3D::Vector3 d(px, y, z);
			adorn->quad(d, c, b, a, G3D::Color4(0.5f, 0.5f, 0.5f, 1.0f), G3D::Vector2::zero(), G3D::Vector2::zero(), 2,
				false);
		}
	}
}

// The motor or hinge pin drawn on a face
// STUB: PLAYER 0x009c5310
// STUB: STUDIO 0x00a780d0
void Draw::constraint(const Part& part, Adorn* adorn, int face, const G3D::Color3& controllerColor)
{
	const G3D::Vector3 half = part.gridSize * 0.5f;
	const SurfaceType surface = part.surfaceType[face];
	const G3D::Matrix3& rotation = Math::getAxisRotationMatrix(face);

	G3D::Vector3 offset(0.0f, 0.0f, 0.0f);
	const int axis = face % 3;
	offset[axis] = half[axis] * (face > 2 ? -1.0f : 1.0f);

	adorn->setObjectToWorldMatrix(part.coordinateFrame * G3D::CoordinateFrame(rotation, offset));
	adorn->cylinderAlongX(0.2f, 1.0f, G3D::Color4(G3D::Color3::yellow(), 1.0f), true);

	if (surface == ROTATE_V || surface == ROTATE_P)
		adorn->cylinderAlongX(0.4f, 0.25f, G3D::Color4(controllerColor, 1.0f), true);
}

// STUB: PLAYER 0x009c54d0
// STUB: STUDIO 0x00a78290
void Draw::selectionBox(const Part& part, Adorn* adorn, const G3D::Color4& selectColor, float lineThickness)
{
	// Far enough away that the bars would be thin: draw the outline alone
	if (const Camera* camera = adorn->getCamera())
	{
		const float distance2 = (camera->coordinateFrame().translation - part.coordinateFrame.translation).squaredMagnitude();
		const float extent = part.gridSize[part.gridSize.primaryAxis()];
		if (distance2 > extent * extent
			&& distance2 - extent * extent > (lineThickness * 1500.0f) * (lineThickness * 1500.0f))
		{
			const G3D::Vector3 half = part.gridSize * 0.5f;
			adorn->setObjectToWorldMatrix(part.coordinateFrame);
			DrawAdorn::outlineBox(adorn, Extents(-half, half), selectColor);
			return;
		}
	}

	adorn->setObjectToWorldMatrix(part.coordinateFrame);
	const G3D::Vector3 half = part.gridSize * 0.5f;

	for (int axis = 0; axis < 3; ++axis)
	{
		const int u = (axis + 1) % 3;
		const int v = (axis + 2) % 3;
		for (int signU = -1; signU < 2; signU += 2)
		{
			for (int signV = -1; signV < 2; signV += 2)
			{
				G3D::Vector3 low(0.0f, 0.0f, 0.0f);
				G3D::Vector3 high(0.0f, 0.0f, 0.0f);
				// the x bars run past the corners; the others stop short of them
				low[axis] = -half[axis] - (axis == 0 ? lineThickness : -lineThickness);
				high[axis] = half[axis] + (axis == 0 ? lineThickness : -lineThickness);
				low[u] = signU * half[u] - lineThickness;
				high[u] = signU * half[u] + lineThickness;
				low[v] = signV * half[v] - lineThickness;
				high[v] = signV * half[v] + lineThickness;

				if (high.x >= low.x && high.y >= low.y && high.z >= low.z)
					adorn->box(G3D::AABox(low, high), selectColor);
			}
		}
	}
}

// FUNCTION: PLAYER 0x009c58c0
// FUNCTION: STUDIO 0x00a78680
void Draw::selectionBox(const Part& part, Adorn* adorn, SelectState selectState, float lineThickness)
{
	if (selectState == SELECT_HOVER)
	{
		if (m_showHoverOver)
		{
			adorn->setObjectToWorldMatrix(part.coordinateFrame);
			selectionBox(part, adorn, m_hoverOverColor, lineThickness * 2.0f);
		}
	}
	else
	{
		selectionBox(part, adorn,
			selectState == SELECT_NORMAL ? m_selectColor : G3D::Color4(G3D::Color3::orange(), 1.0f), lineThickness);
	}
}

// STUB: PLAYER 0x009c5980
// STUB: STUDIO 0x00a78740
void Draw::adornSurfaces(const Part& part, Adorn* adorn, const G3D::Color3& controllerColor)
{
	for (int face = 0; face < 6; ++face)
	{
		if (part.surfaceType[face] >= ROTATE && part.surfaceType[face] <= ROTATE_P)
			constraint(part, adorn, face, controllerColor);
	}
}

// STUB: PLAYER 0x009c59c0
// STUB: STUDIO 0x00a78780
void Draw::partAdorn(const Part& part, Adorn* adorn, const G3D::Color3& controllerColor)
{
	adornSurfaces(part, adorn, controllerColor);

	if (part.type == CYLINDER_PART)
	{
		adorn->setObjectToWorldMatrix(part.coordinateFrame);
		cylinderEnds(part.gridSize.z * 0.5f, part.gridSize.x, adorn);
	}
}

} // namespace RBX
