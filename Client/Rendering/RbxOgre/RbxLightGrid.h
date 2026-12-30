// RBX::LightGrid, the voxel light grid. Partly declared: what the scene updater calls and what is written in
// RbxLightGrid.cpp.
#pragma once

#include "Util/G3DCore.h"
#include "G3D/Color3uint8.h"
#include "Util/Vector3int32.h"

#include <vector>

namespace RBX
{
	class Extents;

	// 32 x 16 x 32 cells of the grid.
	struct LightGridChunk
	{
		char m_unk0x00[0x10];
		unsigned int dirty;			// 0x10: what has to be computed again
		unsigned int neverDirty;	// 0x14

		void invalidate(unsigned int status) { dirty |= status & ~neverDirty; }
	};

	class LightGrid
	{
	public:
		void invalidatePoint(const G3D::Vector3& point, unsigned int status);		// STUDIO 0x0055ecf0
		void invalidateExtents(const Extents& extents, unsigned int status);		// STUDIO 0x0055ea70
		void invalidateAll(unsigned int status);									// STUDIO 0x00559a40
		void setLightShadows(bool value);											// STUDIO 0x00559bf0
		void setSkyAmbient(const G3D::Color3uint8& value);							// STUDIO 0x00559d10
		void stepCursor(Vector3int32& cursor);										// STUDIO 0x00559d80

	private:
		LightGridChunk* getChunkUnsafe(const Vector3int32& index);					// STUDIO 0x005599b0

		LightGridChunk* getChunk(const Vector3int32& index)
		{
			if ((unsigned int)index.x < (unsigned int)mChunkCount.x && (unsigned int)index.y < (unsigned int)mChunkCount.y &&
				(unsigned int)index.z < (unsigned int)mChunkCount.z)
				return getChunkUnsafe(index);
			return NULL;
		}

		char m_unk0x00[0x04];
		std::vector<LightGridChunk*> mChunks;		// 0x04
		Vector3int32 mChunkCount;					// 0x14
		Vector3int32 mCorner;						// 0x20: the first chunk the grid covers
		char m_unk0x2c[0x42 - 0x2c];
		bool mLightShadows;							// 0x42
		char m_unk0x43[0x50 - 0x43];
		G3D::Color3uint8 mSkyAmbient;				// 0x50
		char m_unk0x53[0x60 - 0x53];
		Vector3int32 mCursorStep;					// 0x60
	};
}
