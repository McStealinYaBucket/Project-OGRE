// RBX::LightGrid (Client\Rendering\RbxOgre\RbxLightGrid.cpp by its assert strings). Only invalidation, the settings and
// the update cursor so far. The 2013 assert lines (1428, 1660, 1661) are not laid out yet.
#include "RbxLightGrid.h"

#include "Util/Extents.h"
#include "FastLog.h"
#include "rbx/Debug.h"

LOGGROUP(RenderLightGrid)

namespace RBX
{
	// Grid coordinates are cells of 4 studs, rounded down.
	static inline int toCell(float studs)
	{
		float cell = studs * 0.25f;
		if (cell < 0.f)
			cell -= 0.999f;
		return (int)cell;
	}

	static inline Vector3int32 toChunk(const G3D::Vector3& point)
	{
		return Vector3int32(toCell(point.x) >> 5, toCell(point.y) >> 4, toCell(point.z) >> 5);
	}

	// FUNCTION: STUDIO 0x00559a40
	void LightGrid::invalidateAll(unsigned int status)
	{
		for (unsigned int i = 0; i < mChunks.size(); ++i)
			mChunks[i]->invalidate(status);
	}

	// FUNCTION: STUDIO 0x00559bf0
	void LightGrid::setLightShadows(bool value)
	{
		if (value != mLightShadows)
		{
			FASTLOG1(FLog::RenderLightGrid, "LightGrid: Changing light shadows to %d", value);
			mLightShadows = value;
			invalidateAll(0x18);
		}
	}

	// STUB: STUDIO 0x00559d10
	void LightGrid::setSkyAmbient(const G3D::Color3uint8& value)
	{
		if (mSkyAmbient != value)
		{
			FASTLOG3(FLog::RenderLightGrid, "LightGrid: Changing sky ambient to %d %d %d", value.r, value.g, value.b);
			mSkyAmbient = value;
			invalidateAll(0x20);
		}
	}

	// STUB: STUDIO 0x00559d80
	void LightGrid::stepCursor(Vector3int32& cursor)
	{
		cursor.x += mCursorStep.x;
		if (cursor.x < 0 || cursor.x >= mChunkCount.x)
		{
			cursor.x = mCursorStep.x < 0 ? mChunkCount.x - 1 : 0;
			cursor.z += mCursorStep.z;
			if (cursor.z < 0 || cursor.z >= mChunkCount.z)
			{
				cursor.z = mCursorStep.z < 0 ? mChunkCount.z - 1 : 0;
				cursor.y += mCursorStep.y;
				if (cursor.y < 0 || cursor.y >= mChunkCount.y)
					cursor.y = mCursorStep.y < 0 ? mChunkCount.y - 1 : 0;
			}
		}

		RBXASSERT(cursor.max(mChunkCount) == mChunkCount);
		RBXASSERT(cursor.min(Vector3int32(0, 0, 0)) == Vector3int32(0, 0, 0));
	}

	// STUB: STUDIO 0x0055ea70
	void LightGrid::invalidateExtents(const Extents& extents, unsigned int status)
	{
		const Vector3int32 first = toChunk(extents.min()).max(mCorner);
		const Vector3int32 last = toChunk(extents.max()).min(mCorner + mChunkCount - Vector3int32(1, 1, 1));

		for (int y = first.y; y <= last.y; ++y)
			for (int z = first.z; z <= last.z; ++z)
				for (int x = first.x; x <= last.x; ++x)
				{
					FASTLOG4(FLog::RenderLightGrid, "LightGrid: Marking chunk %dx%dx%d as dirty (%d)", x, y, z, status);
					LightGridChunk* chunk = getChunk(Vector3int32(x, y, z) - mCorner);
					RBXASSERT(chunk);
					chunk->invalidate(status);
				}
	}

	// STUB: STUDIO 0x0055ecf0
	void LightGrid::invalidatePoint(const G3D::Vector3& point, unsigned int status)
	{
		const Vector3int32 index = toChunk(point) - mCorner;

		if (LightGridChunk* chunk = getChunk(index))
			chunk->invalidate(status);
	}

	// STUB: STUDIO 0x005599b0
	LightGridChunk* LightGrid::getChunkUnsafe(const Vector3int32& index)
	{
		const unsigned int offset = (mChunkCount.z * index.y + index.z) * mChunkCount.x + index.x;
		RBXASSERT(offset < mChunks.size());
		return mChunks[offset];
	}
}
