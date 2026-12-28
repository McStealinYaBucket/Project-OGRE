/* V8DataModel/Humanoid.h -- October 2013 STUB (minimal shell).
   Evidence: FactoryProduct<Humanoid, Instance> 0x5E3F6A;
     sHumanoid = "Humanoid" (0.125 metadata class list).
   TODO: full decompile.
   Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8datamodel/Humanoid.h */

#pragma once

#include "V8Tree/Instance.h"
#include "V8DataModel/PartInstance.h"
#include "V8DataModel/Status.h"
#include "reflection/Type.h"

namespace RBX {

	extern const char* const sHumanoid;

	class Humanoid
		: public DescribedCreatable<Humanoid, Instance, sHumanoid>
	{
	public:
		enum NameOcclusion
		{
			NAME_OCCLUSION_NONE = 0,
			NAME_OCCLUSION_ENEMY = 1,
			NAME_OCCLUSION_ALL = 2,
		};

		enum Status
		{
			POISON_STATUS = 0,
			CONFUSION_STATUS = 1,
		};

		Humanoid() {}

		// iOS name; Players::killPlayer 0x0056efe0 calls it with 0.0f.
		void setHealth(float value);
	public:
		// Named from the reflection descriptors that bind them (offsets from the 2013 getters).
		char unk_60[0x110];
		rbx::signal<void (RBX::Humanoid::Status)> statusAddedSignal;	// +0x170
		rbx::signal<void (RBX::Humanoid::Status)> statusRemovedSignal;	// +0x174
		rbx::signal<void (std::string)> customStatusAddedSignal;	// +0x178
		rbx::signal<void (std::string)> customStatusRemovedSignal;	// +0x17c
		rbx::remote_signal<void (boost::shared_ptr<RBX::Instance>)> serverEquipToolSignal;	// +0x180
		char unk_188[0x4];
		rbx::signal<void (float)> swimmingSignal;	// +0x18c
		rbx::signal<void (float)> runningSignal;	// +0x190
		rbx::signal<void (float)> climbingSignal;	// +0x194
		rbx::signal<void (bool)> jumpingSignal;	// +0x198
		rbx::signal<void (bool)> freeFallingSignal;	// +0x19c
		rbx::signal<void (bool)> strafingSignal;	// +0x1a0
		rbx::signal<void (bool)> gettingUpSignal;	// +0x1a4
		rbx::signal<void (bool)> fallingDownSignal;	// +0x1a8
		rbx::signal<void (bool)> ragdollSignal;	// +0x1ac
		rbx::signal<void (bool)> seatedSignal;	// +0x1b0
		rbx::signal<void (bool)> platformStandingSignal;	// +0x1b4
		rbx::signal<void (float)> healthChangedSignal;	// +0x1b8
		char unk_1bc[0x13c];
	public:
		const PartInstance* getConstHeadFromCharacter(const ModelInstance* character);
	};

} // namespace RBX
