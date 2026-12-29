/* V8World/BasicSpatialHashPrimitive.h -- October 2013.
   The per-primitive spatial-hash state, a base of Primitive at +0x34 (RTTI BCA 0x00c250b4).
   2013 path from the Primitive dtor 0x00755540: "spatialNodeLevel == -1 file: ...\include\
   V8World/BasicSpatialHashPrimitive.h line: 45"; the inlined base dtor then stores -2.
   Layout: an ExtentsInt32 (Primitive ctor calls ExtentsInt32() 0x004e5df0 on +0x34), then the
   level at +0x4c (-1 = not in any hash).  SpatialHash methods read the level through
   getSpatialNodeLevel(). */

#pragma once

#include "Util/ExtentsInt32.h"
#include "decomp.h"
#include "rbx/Debug.h"
#include "Util/G3DCore.h"
#include "Util/NormalId.h"

namespace RBX {

	class BasicSpatialHashPrimitive
	{
	public:
		ExtentsInt32 spatialExtents;
		int spatialNodeLevel;

		BasicSpatialHashPrimitive()
			: spatialNodeLevel(-1)
		{}
















		~BasicSpatialHashPrimitive()
		{
			RBXASSERT(spatialNodeLevel == -1);
			spatialNodeLevel = -2;
		}



		// STUB: PLAYER 0x00501790
		// STUB: STUDIO 0x00591a70
		int getSpatialNodeLevel() const
		{
			RBXASSERT(spatialNodeLevel >= -1);
			return spatialNodeLevel;
		}
	public:	// --- 2016 members 2013 code calls (wave 25; no data, no new virtual slots) ---
		bool IsInSpatialHash() { return spatialNodeLevel > -1;}
		void setSpatialNodeLevel(int value)						{spatialNodeLevel = value;}
		const ExtentsInt32&	getOldSpatialExtents() const			{
	STUB(0x7d000004);
	static ExtentsInt32 value; return value;
}
		void setOldSpatialExtents(const ExtentsInt32& value)		{
	STUB(0x7d000003);
}
		const Vector3int32& getOldSpatialMin()	{
	STUB(0x7d000002);
	static Vector3int32 value; return value;
}
		const Vector3int32& getOldSpatialMax()	{
	STUB(0x7d000001);
	static Vector3int32 value; return value;
}
	// --- end of 2016 members ---
	};

} // namespace RBX
