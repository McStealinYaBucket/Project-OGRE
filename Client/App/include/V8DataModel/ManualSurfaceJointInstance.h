/* V8DataModel/ManualSurfaceJointInstance.h -- October 2013 STUB (minimal shell).
   Evidence: FactoryProduct<ManualSurfaceJointInstance, JointInstance> 0x367002; C++-only (no metadata);
     sManualSurfaceJointInstance = "ManualSurfaceJointInstance".
   TODO: full decompile.
   Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8datamodel/ManualSurfaceJointInstance.h */

#pragma once

#include "V8DataModel/JointInstance.h"

namespace RBX {

	extern const char* const sManualSurfaceJointInstance;

	class ManualSurfaceJointInstance
		: public DescribedCreatable<ManualSurfaceJointInstance, JointInstance, sManualSurfaceJointInstance>
	{
	public:
		ManualSurfaceJointInstance();
	private:
		char unk_88[0x4];	// 2013 size 0x8c (create<ManualSurfaceJointInstance>, PLAYER 0x593f70); fields not decompiled

	public:
		int getSurface0() const;
		void setSurface0(int value);
		int getSurface1() const;
		void setSurface1(int value);
	};

} // namespace RBX
