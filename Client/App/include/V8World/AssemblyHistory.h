/* V8World/AssemblyHistory.h -- October 2013 (motion-history shell).
   Only wakeUp() is ported (batch261: stores 15 at +24). C2/D2/sample/
   average (Average<PhysicsCoord> member, getAssemblyPhysicsCoord,
   maxDeviationSquared, preventNeighborSleep, sampleAndNotMoving --
   all batch261-banked) queue with the Body-branch sampling work: the
   history pointer (Assembly +60) is always NULL in-tree (C2 NULL, D2
   asserts NULL), so no construction site exists yet.
   +24 models the wake counter dword the binary zeroes-to-15; the rest
   of the footprint is unmapped padding (same precedent as the contact
   solver pads).
   Original file: Client/App/include/V8World/AssemblyHistory.h (path
   inferred). */

#pragma once

#include "decomp.h"
#include "Util/Average.h"

namespace RBX {

	class Assembly;

	// One history sample: position and scaled rotation (ctor STUDIO 0x00a22e20 writes seven floats).
	struct PhysicsCoord
	{
		float m_unk0x0[7];
	};

	// SIZE 0x20 (Assembly::reset PLAYER 0x007b15b0 news 0x20; the ctor 0x0095e450 stores 0 at +0x18 and
	// 15 at +0x1c, the wake counter AssemblyHistory::wakeUp 0x0095d500 resets).
	class AssemblyHistory
	{
	public:
		AssemblyHistory(Assembly* assembly);
		~AssemblyHistory();

		void wakeUp();
		bool preventNeighborSleep();	// STUDIO 0x00a236e0
		bool sampleAndNotMoving(Assembly* assembly);	// STUDIO 0x00a23700

	private:
		Average<PhysicsCoord> average;		// 0x00
		int m_unk0x18;						// 0x18 (ctor 0)
		int wakeCounter;					// 0x1c (ctor and wakeUp 15)
	};

} // namespace RBX
