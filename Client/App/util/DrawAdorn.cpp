// Handle, box and adornment drawing shared by the tools and the adornments.
#include "stdafx.h"
#include "AppDraw/DrawAdorn.h"
#include "Gui/Adorn.h"
#include "GfxBase/Part.h"
#include "Util/Math.h"
#include "V8DataModel/Camera.h"
#include "Util/Extents.h"
#include "Util/NormalId.h"
#include "RbxG3D/RbxRay.h"

#include "G3D/AABox.h"
#include "G3D/Color3uint8.h"
#include "G3D/Sphere.h"

#include <cmath>

namespace RBX {

// The named colours, built by the static initializers around STUDIO 0x00b3b880
const G3D::Color3 DrawAdorn::beige(G3D::Color3uint8(245, 245, 220));
const G3D::Color3 DrawAdorn::darkblue(G3D::Color3uint8(0, 0, 139));
const G3D::Color3 DrawAdorn::powderblue(G3D::Color3uint8(176, 224, 230));
const G3D::Color3 DrawAdorn::skyblue(G3D::Color3uint8(135, 206, 235));
const G3D::Color3 DrawAdorn::violet(G3D::Color3uint8(238, 130, 238));
const G3D::Color3 DrawAdorn::slategray(G3D::Color3uint8(112, 128, 144));
const G3D::Color3 DrawAdorn::aqua(G3D::Color3uint8(0, 255, 255));
const G3D::Color3 DrawAdorn::tan(G3D::Color3uint8(210, 180, 140));
const G3D::Color3 DrawAdorn::wheat(G3D::Color3uint8(245, 222, 179));
const G3D::Color3 DrawAdorn::cornflowerblue(G3D::Color3uint8(100, 149, 237));
const G3D::Color3 DrawAdorn::limegreen(G3D::Color3uint8(50, 205, 50));
const G3D::Color3 DrawAdorn::magenta(G3D::Color3uint8(255, 0, 255));
const G3D::Color3 DrawAdorn::pink(G3D::Color3uint8(255, 192, 203));
const G3D::Color3 DrawAdorn::silver(G3D::Color3uint8(192, 192, 192));
const G3D::Color3 DrawAdorn::axisColors[3] = { G3D::Color3::red(), G3D::Color3::green(), G3D::Color3::blue() };

// FUNCTION: PLAYER 0x009c1010
// FUNCTION: STUDIO 0x00a787f0
void DrawAdorn::cylinder(Adorn* adorn, const CoordinateFrame& worldC, int axis, float length, float radius,
	const Color4& color, bool cap)
{
	const CoordinateFrame aligned(worldC.rotation * Math::getAxisRotationMatrix(axis), worldC.translation);
	adorn->setObjectToWorldMatrix(aligned);
	adorn->cylinderAlongX(radius, length, color, cap);
}

// STUB: PLAYER 0x009c1090
// STUB: STUDIO 0x00a78870
void DrawAdorn::surfaceGridAtCoord(Adorn* adorn, CoordinateFrame& cF, const Vector4& bounds, const Vector3& gridXDir,
	const Vector3& gridYDir, const G3D::Color4& color, int boxesPerStud)
{
	const int hiX = G3D::iRound(bounds.x + 1.0f);
	const int hiY = G3D::iRound(bounds.y + 1.0f);
	const int loX = G3D::iRound(bounds.z - 1.0f);
	const int loY = G3D::iRound(bounds.w - 1.0f);

	const Vector3 normal = gridXDir.cross(gridYDir);
	const G3D::Matrix3 rotation = Math::fromDirectionCosines(gridXDir, gridYDir, normal, Vector3::unitX(),
		Vector3::unitY(), Vector3::unitZ());

	CoordinateFrame grid(cF.rotation, cF.translation);
	grid.rotation *= rotation;
	CoordinateFrame line(grid.rotation, grid.translation);

	// The lines along the grid's y axis, one a stud
	Vector3 p = Vector3::zero();
	p.y = (hiY + loY) * 0.5f;
	const float lengthY = static_cast<float>(hiY - loY);
	for (int i = loX; i <= hiX; ++i)
	{
		if (boxesPerStud == 0 && i > loX)
			i = hiX;

		p.x = static_cast<float>(i);
		line.translation = grid.pointToWorldSpace(p);
		cylinder(adorn, line, 1, lengthY, 0.03f, color, true);

		if (i < hiX)
		{
			for (int j = 1; j < boxesPerStud; ++j)
			{
				const Vector3 q(i + j * (1.0f / boxesPerStud), p.y, p.z);
				line.translation = grid.pointToWorldSpace(q);
				adorn->setObjectToWorldMatrix(CoordinateFrame(line.rotation * Math::getAxisRotationMatrix(1), line.translation));
				adorn->cylinderAlongX(0.01f, lengthY, color, true);
			}
		}
	}

	// And the lines along its x axis
	p = Vector3::zero();
	p.x = (loX + hiX) * 0.5f;
	const float lengthX = static_cast<float>(hiX - loX);
	for (int i = loY; i <= hiY; ++i)
	{
		if (boxesPerStud == 0 && i > loY)
			i = hiY;

		p.y = static_cast<float>(i);
		line.translation = grid.pointToWorldSpace(p);
		cylinder(adorn, line, 0, lengthX, 0.03f, color, true);

		if (i < hiY)
		{
			for (int j = 1; j < boxesPerStud; ++j)
			{
				const Vector3 q(p.x, i + j * (1.0f / boxesPerStud), p.z);
				line.translation = grid.pointToWorldSpace(q);
				adorn->setObjectToWorldMatrix(CoordinateFrame(line.rotation * Math::getAxisRotationMatrix(0), line.translation));
				adorn->cylinderAlongX(0.01f, lengthX, color, true);
			}
		}
	}
}

// STUB: PLAYER 0x009c1840
// STUB: STUDIO 0x00a79020
__declspec(noinline) float DrawAdorn::scaleRelativeToCamera(const Vector3& cameraPos, const Vector3& handlePos, float minAngle,
	float expectedRadius)
{
	float scale = 1.0f;
	const float distance = (cameraPos - handlePos).magnitude();
	if (distance > 1.0 / minAngle)
		scale = distance * minAngle;
	return scale * expectedRadius;
}

// STUB: PLAYER 0x009c1f10
// STUB: STUDIO 0x00a796f0
void DrawAdorn::surfaceBorder(Adorn* adorn, const Vector3& halfRealSize, float highlight, int surfaceId,
	const Color4& color)
{
	const int u = surfaceId % 3;
	const int v = (u + 1) % 3;
	const int w = (u + 2) % 3;
	const float offset = (surfaceId < 3 ? 1 : -1) * halfRealSize[u];

	Vector3 low(0.0f, 0.0f, 0.0f);
	Vector3 high(0.0f, 0.0f, 0.0f);
	low[u] = offset - highlight;
	high[u] = offset + highlight;

	for (int i = 0; i < 2; ++i)
	{
		const int side = i ? w : v;
		const int along = i ? v : w;
		for (int sign = -1; sign <= 1; sign += 2)
		{
			low[side] = sign * halfRealSize[side] - highlight;
			high[side] = sign * halfRealSize[side] + highlight;
			low[along] = -halfRealSize[along] - highlight;
			high[along] = halfRealSize[along] + highlight;
			adorn->box(G3D::AABox(low, high), color);
		}
	}
}

// STUB: PLAYER 0x009c20c0
// STUB: STUDIO 0x00a798a0
void DrawAdorn::lineSegmentRelativeToCoord(Adorn* adorn, const CoordinateFrame& cF, const Vector3& pt0,
	const Vector3& pt1, const G3D::Color3& color, float lineThickness)
{
	CoordinateFrame segment;
	const Vector3 delta = pt1 - pt0;
	segment.translation = pt0 + delta * 0.5f;
	const float length = delta.magnitude();
	segment.rotation = Math::getWellFormedRotForZVector(delta * (1.0f / length));
	cylinder(adorn, cF * segment, 2, length, lineThickness, G3D::Color4(color, 1.0f), true);
}

// STUB: PLAYER 0x009c2260
// STUB: STUDIO 0x00a79a40
void DrawAdorn::polygonRelativeToCoord(Adorn* adorn, const CoordinateFrame& cF, std::vector<Vector3>& vertices,
	const G3D::Color4& color, float lineThickness)
{
	CoordinateFrame segment;
	for (size_t i = 0; i < vertices.size(); ++i)
	{
		const size_t next = i < vertices.size() - 1 ? i + 1 : 0;
		const Vector3 delta = vertices[next] - vertices[i];
		segment.translation = vertices[i] + delta * 0.5f;
		const float length = delta.magnitude();
		segment.rotation = Math::getWellFormedRotForZVector(delta * (1.0f / length));
		cylinder(adorn, cF * segment, 2, length, lineThickness, color, true);
	}
}

// FUNCTION: PLAYER 0x009c2430
// FUNCTION: STUDIO 0x00a79c10
void DrawAdorn::partSurface(const Part& part, int surfaceId, Adorn* adorn, const G3D::Color4& color, float thickness)
{
	adorn->setObjectToWorldMatrix(part.coordinateFrame);
	surfaceBorder(adorn, part.gridSize * 0.5f, thickness, surfaceId, color);
}

// STUB: PLAYER 0x009c24b0
// STUB: STUDIO 0x00a79c90
Vector3 DrawAdorn::handlePosInObject(const Vector3& cameraPos, const Extents& localExtents, HandleType handleType,
	NormalId normalId)
{
	const Vector3 half = (localExtents.max() - localExtents.min()) * 0.5f;
	switch (handleType)
	{
	case HANDLE_ROTATE:
		{
			const float radius = half.magnitude() + 2.0f;
			return (localExtents.min() + localExtents.max()) * 0.5f
				+ normalIdToVector3(normalIdToU(normalId)) * radius;
		}
	case HANDLE_RESIZE:
		return (localExtents.min() + localExtents.max()) * 0.5f
			+ (half + Vector3(2.0f, 2.0f, 2.0f)) * normalIdToVector3(normalId);
	case HANDLE_MOVE:
	case HANDLE_VELOCITY:
		return (localExtents.min() + localExtents.max()) * 0.5f
			+ (half + Vector3(0.5f, 0.5f, 0.5f)) * normalIdToVector3(normalId);
	default:
		RBXASSERT(false);
		return Vector3::zero();
	}
}

// STUB: PLAYER 0x009c27b0
// STUB: STUDIO 0x00a79f90
float DrawAdorn::scaleHandleRelativeToCamera(const Vector3& cameraPos, HandleType handleType, const Vector3& handlePos)
{
	float minAngle;
	float radius;
	switch (handleType)
	{
	case HANDLE_MOVE:
		minAngle = 0.061086524f;	// 3.5 degrees
		radius = 3.0f;
		break;
	case HANDLE_RESIZE:
	case HANDLE_ROTATE:
	case HANDLE_VELOCITY:
		minAngle = 0.034906585f;	// 2 degrees
		radius = 0.5f;
		break;
	}
	return scaleRelativeToCamera(cameraPos, handlePos, minAngle, radius);
}

// The circle the torus sweeps, both as its path and as its cross section
class I3DLinearFunc
{
public:
	virtual Vector3 eval(float t) = 0;
	virtual Vector3 evalTangent(float t) = 0;
	virtual Vector3 evalNormal(float t) = 0;
	virtual Vector3 evalBinormal(float t) = 0;
};

class CircleRadialNormal : public I3DLinearFunc
{
public:
	CircleRadialNormal(float radius, NormalId normalId)
		: radius(radius), normalId(normalId)
	{
		axisX = uvwToObject(Vector3::unitX(), normalId);
		axisY = uvwToObject(Vector3::unitY(), normalId);
		axisZ = uvwToObject(Vector3::unitZ(), normalId);
	}

	// FUNCTION: PLAYER 0x009c2900
	// FUNCTION: STUDIO 0x00a7a0e0
	virtual Vector3 eval(float t)
	{
		const double angle = (t + t) * 3.1415926535898;
		return axisX * static_cast<float>(radius * cos(angle)) + axisY * static_cast<float>(radius * sin(angle));
	}

	// FUNCTION: PLAYER 0x009c2990
	// FUNCTION: STUDIO 0x00a7a170
	virtual Vector3 evalTangent(float t)
	{
		const double angle = (t + t) * 3.1415926535898;
		return axisY * static_cast<float>(cos(angle)) - axisX * static_cast<float>(sin(angle));
	}

	// FUNCTION: PLAYER 0x009c2a10
	// FUNCTION: STUDIO 0x00a7a1f0
	virtual Vector3 evalNormal(float t)
	{
		const double angle = (t + t) * 3.1415926535898;
		return axisX * static_cast<float>(cos(angle)) + axisY * static_cast<float>(sin(angle));
	}

	// FUNCTION: PLAYER 0x009c2a90
	// FUNCTION: STUDIO 0x00a7a270
	virtual Vector3 evalBinormal(float t)
	{
		return -axisZ;
	}

private:
	Vector3 axisX;		// 0x04
	Vector3 axisY;		// 0x10
	Vector3 axisZ;		// 0x1c
	float radius;		// 0x28
	NormalId normalId;	// 0x2c
};

// FUNCTION: PLAYER 0x009c2ad0
// FUNCTION: STUDIO 0x00a7a2b0
void DrawAdorn::torus(Adorn* adorn, const CoordinateFrame& worldC, NormalId axis, float radius, float thicknessradius,
	const Color4& color)
{
	CircleRadialNormal trajectory(radius, axis);
	CircleRadialNormal profile(thicknessradius, NORM_Z);
	adorn->setObjectToWorldMatrix(worldC);
	adorn->extrusion(&trajectory, 32, &profile, 8, color, true, true);
}

// 2013 has no useAxisColor argument: the rotate rings always take the axis colours, the other handles `color`.
// STUB: PLAYER 0x009c3a80
// STUB: STUDIO 0x00a7b260
void DrawAdorn::handles3d(const G3D::Vector3& size, const G3D::CoordinateFrame& position, Adorn* adorn,
	HandleType handleType, const G3D::Vector3& cameraPos, const G3D::Color4& color, bool useAxisColor, int normalIdMask,
	NormalId normalIdTohighlight, const G3D::Color4& highlightColor)
{
	const Vector3 half = size * 0.5f;
	const Extents localExtents(-half, half);
	int drawnRings = 0;

	for (int i = 0; i < 6; ++i)
	{
		if (!(normalIdMask & (1 << i)))
			continue;

		const NormalId normalId = intToNormalId(i);
		const Vector3 handlePos = position.pointToWorldSpace(
			handlePosInObject(cameraPos, localExtents, handleType, normalId));
		const float scale = scaleHandleRelativeToCamera(cameraPos, handleType, handlePos);
		adorn->setObjectToWorldMatrix(CoordinateFrame(position.rotation, handlePos));

		switch (handleType)
		{
		case HANDLE_RESIZE:
		case HANDLE_VELOCITY:
			if (normalIdTohighlight == normalId)
				adorn->sphere(G3D::Sphere(Vector3::zero(), scale + 0.08), highlightColor);
			else
				adorn->sphere(G3D::Sphere(Vector3::zero(), scale), color);
			break;

		case HANDLE_MOVE:
			{
				const RbxRay ray = RbxRay::fromOriginAndDirection(Vector3::zero(), normalIdToVector3(normalId) * scale);
				adorn->ray(ray, normalIdTohighlight == normalId ? highlightColor : color);
			}
			break;

		case HANDLE_ROTATE:
			{
				const int mask = normalIdToMask(normalId);
				const int axis = i % 3;
				if (!(drawnRings & mask))
				{
					const float radius = (position.translation - handlePos).magnitude();
					const float thickness = scaleRelativeToCamera(cameraPos, position.translation, 0.04363323f, 0.025f);
					torus(adorn, position, normalId, radius, thickness, G3D::Color4(axisColors[axis], 1.0f));
					drawnRings |= mask;
				}

				adorn->setObjectToWorldMatrix(CoordinateFrame(G3D::Matrix3::identity(), handlePos));
				if (normalIdTohighlight == normalId)
				{
					const G3D::Color4 dimmed(axisColors[axis].r - 0.02, axisColors[axis].g - 0.02,
						axisColors[axis].b - 0.02, 1.0f);
					adorn->sphere(G3D::Sphere(Vector3::zero(), scale + 0.08), dimmed);
				}
				else
				{
					adorn->sphere(G3D::Sphere(Vector3::zero(), scale), G3D::Color4(axisColors[axis], 1.0f));
				}
			}
			break;

		default:
			RBXASSERT(false);
			break;
		}
	}
}

// STUB: PLAYER 0x009c18b0
// STUB: STUDIO 0x00a79090
void DrawAdorn::star(Adorn* adorn, const Vector3& center, float size, const Color4& colorX, const Color4& colorY,
	const Color4& colorZ)
{
	const float half = size * 0.5f;
	adorn->line3d(center + Vector3::unitX() * half, center - Vector3::unitX() * half, colorX);
	adorn->line3d(center + Vector3::unitY() * half, center - Vector3::unitY() * half, colorY);
	adorn->line3d(center + Vector3::unitZ() * half, center - Vector3::unitZ() * half, colorZ);
}

// STUB: PLAYER 0x009c1b10
// STUB: STUDIO 0x00a792f0
void DrawAdorn::outlineBox(Adorn* adorn, const AABox& box, const Color4& color)
{
	const Vector3 low = box.low();
	const Vector3 high = box.high();

	for (int axis = 0; axis < 3; ++axis)
	{
		const int u = (axis + 1) % 3;
		const int v = (axis + 2) % 3;
		for (int corner = 0; corner < 4; ++corner)
		{
			Vector3 start;
			start[axis] = low[axis];
			start[u] = corner & 1 ? high[u] : low[u];
			start[v] = corner & 2 ? high[v] : low[v];
			Vector3 end = start;
			end[axis] = high[axis];
			adorn->line3d(start, end, color);
		}
	}
}

// The 2013 bytes have no useAxisColor argument here either
// STUB: PLAYER 0x009c35e0
// STUB: STUDIO 0x00a7adc0
void DrawAdorn::handles2d(const G3D::Vector3& size, const G3D::CoordinateFrame& position, const RBX::Camera& camera,
	Adorn* adorn, HandleType handleType, const G3D::Color4& color, bool useAxisColor, int normalIdMask)
{
	const Vector3 half = size * 0.5f;
	const Extents localExtents(-half, half);

	for (int i = 0; i < 6; ++i)
	{
		if (!(normalIdMask & (1 << i)))
			continue;

		const NormalId normalId = static_cast<NormalId>(i);
		Vector3 handlePos = position.pointToWorldSpace(
			handlePosInObject(camera.coordinateFrame().translation, localExtents, handleType, normalId));

		// The move arrows are grabbed past their base
		if (handleType == HANDLE_MOVE)
		{
			const float length = scaleRelativeToCamera(camera.coordinateFrame().translation, handlePos, 0.061086524f, 2.5f);
			handlePos += position.rotation * (normalIdToVector3(normalId) * length);
		}

		const Vector3 screen = camera.project(handlePos, adorn->getViewport());
		if (screen.z == G3D::finf())
			return;

		const G3D::Vector2 center = screen.xy();
		const G3D::Color4 handleColor = handleType == HANDLE_ROTATE ? G3D::Color4(axisColors[i % 3], 1.0f) : color;
		adorn->rect2d(G3D::Rect2D::xyxy(center - G3D::Vector2(3.0f, 3.0f), center + G3D::Vector2(3.0f, 3.0f)),
			handleColor);
	}
}

// The X, Y and Z arms in the corner of the view
// STUB: PLAYER 0x009c2b40
// STUB: STUDIO 0x00a7a320
void DrawAdorn::axisWidget(Adorn* adorn, const RBX::Camera& camera)
{
	const G3D::Rect2D viewport = adorn->getViewport();
	const G3D::Vector2 offset((viewport.x1() - viewport.x0()) * 0.5f - 50.0f,
		(viewport.y1() - viewport.y0()) * -0.5f + 50.0f);

	const CoordinateFrame& view = camera.coordinateFrame();
	const Vector3 center = view.translation - view.rotation.column(2) * 2.0f;
	const G3D::Vector2 origin = camera.project(center, viewport).xy() - offset;

	const G3D::Vector2 tipX = camera.project(center + Vector3::unitX() * 0.1f, viewport).xy() - offset;
	adorn->line2d(origin, tipX, G3D::Color4(axisColors[0], 1.0f));
	adorn->drawFont2D("X", tipX, 12.0f, G3D::Color4(axisColors[0], 1.0f), G3D::Color4::clear(), Text::FONT_ARIAL,
		Text::XALIGN_LEFT, Text::YALIGN_TOP);

	const G3D::Vector2 tipY = camera.project(center + Vector3::unitY() * 0.1f, viewport).xy() - offset;
	adorn->line2d(origin, tipY, G3D::Color4(axisColors[1], 1.0f));
	adorn->drawFont2D("Y", G3D::Vector2(tipY.x + 3.0f, tipY.y), 12.0f, G3D::Color4(axisColors[1], 1.0f), G3D::Color4::clear(), Text::FONT_ARIAL,
		Text::XALIGN_LEFT, Text::YALIGN_TOP);

	const G3D::Vector2 tipZ = camera.project(center + Vector3::unitZ() * 0.1f, viewport).xy() - offset;
	adorn->line2d(origin, tipZ, G3D::Color4(axisColors[2], 1.0f));
	adorn->drawFont2D("Z", tipZ, 12.0f, G3D::Color4(axisColors[2], 1.0f), G3D::Color4::clear(), Text::FONT_ARIAL,
		Text::XALIGN_LEFT, Text::YALIGN_TOP);
}

// The spokes of the rotate tool's grid: diameters a step apart about the face's axis
// STUB: PLAYER 0x009c3270
// STUB: STUDIO 0x00a7aa50
void DrawAdorn::circularGridAtCoord(Adorn* adorn, const CoordinateFrame& coordFrame, const G3D::Vector3& size,
	const G3D::Vector3& cameraPos, NormalId normalId, const Color4& color, int boxesPerStud)
{
	const Vector3 half = size * 0.5f;
	const Extents extents(-half, half);
	const float reach = ((extents.max() - extents.min()) * 0.5f).magnitude() + 2.0f;

	const Vector3 point = coordFrame.pointToWorldSpace(
		(extents.min() + extents.max()) * 0.5f + normalIdToVector3(normalIdToU(normalId)) * reach);
	const float radius = (coordFrame.translation - point).magnitude();

	const Vector3 axis = normalIdToVector3(normalId);
	const int cylinderAxis = normalId == NORM_X || normalId == NORM_X_NEG ? 1 : 0;
	const G3D::Matrix3 step = G3D::Matrix3::fromAxisAngle(axis, 3.1415927f / boxesPerStud);
	const float thickness = scaleRelativeToCamera(cameraPos, coordFrame.translation, 0.04363323f, 0.045f);

	CoordinateFrame spoke(coordFrame.rotation, coordFrame.translation);
	for (int i = 0; i < boxesPerStud; ++i)
	{
		spoke.rotation *= step;
		cylinder(adorn, spoke, cylinderAxis, radius * 2.0f, thickness, color, true);
	}
}

} // namespace RBX
