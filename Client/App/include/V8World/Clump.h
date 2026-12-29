/* V8World/Clump.h -- October 2013 (primitive-group node).
   Evidence: Clump C1 0x55D1BA (batch269: IndexedMesh C2 + own vtable
   0xEEE088 -- single inheritance, no added members) /
   getPrimitiveClump 0x55D23E (batch258/269: single-hop
   getComputedUpper from prim+8, NO -8 adjust -- the upper IS the Clump
   object, valid since Clump : IndexedMesh sits at +0).
   The group-build sites (who links prim meshes under a Clump) queue
   with the Clump-construction flow; the lookup + link primitives are
   live here.
   Original file: Client/App/include/V8World/Clump.h (path inferred). */

#pragma once

#include "Util/IndexedMesh.h"
#include "decomp.h"
#include "G3D/Array.h"
#include "Util/G3DCore.h"
#include "Util/NormalId.h"

namespace RBX {

	class Primitive;
	class Joint;

	class Clump
		: public boost::noncopyable
		, public IndexedMesh
	{
	public:
		// mac: 0x55D1BA (batch269: base C2 + vtable -- compiler does both).
		Clump()
			: IndexedMesh()
		{}
		~Clump();

		// SYNTHETIC: PLAYER 0x008e4f60
		// SYNTHETIC: STUDIO 0x009d0110
		// RBX::Clump::`scalar deleting destructor'

		static bool isClumpRootPrimitive(const Primitive* p);
		void loadConstMotors(G3D::Array<const Joint*>& load) const;
		void loadMotors(G3D::Array<Joint*>& load);

		// mac: 0x55D23E (batch258/269: static in spirit -- no this-use;
		// member per the mangling).
		static Clump* getPrimitiveClump(Primitive* prim);
		static const Clump* getConstPrimitiveClump(const Primitive* prim);
	public:	// --- 2016 members 2013 code calls (wave 25; no data, no new virtual slots) ---
		Clump* getRootClump()								{return getRoot<Clump>();}
		const Clump* getRootClump() const				{return getRoot<Clump>();}
		Primitive* getClumpPrimitive()						{
	STUB(0x7d000092);
	return 0;
}
		const Primitive* getConstClumpPrimitive() const		{
	STUB(0x7d000091);
	return 0;
}
	// --- end of 2016 members ---
	};

} // namespace RBX
