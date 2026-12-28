/* App/v8datamodel/Humanoid.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/Humanoid.h"
#include "decomp.h"

namespace RBX {
	const char* const sHumanoid = "Humanoid";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {


// Body not written yet. STUB body so Players::killPlayer pairs its call.
// STUB: PLAYER 0x006db0e0
// STUB: STUDIO 0x0081dd80
void Humanoid::setHealth(float value)
{
	STUB(0x006db0e0);
}
}

// EnumDesc<T> ctors, 2013 bytes (registration order, values and legacy names); they sit
// at the end of the file so no 2013 assert line above them moves.
#include "reflection/enumconverter.h"

namespace RBX {
namespace Reflection {

// FUNCTION: PLAYER 0x006db250
// FUNCTION: STUDIO 0x0081def0
template<>
EnumDesc<Humanoid::NameOcclusion>::EnumDesc()
	: EnumDescriptor("NameOcclusion", typeid(Humanoid::NameOcclusion))
{
	addPair(Humanoid::NAME_OCCLUSION_ALL, "OccludeAll");
	addPair(Humanoid::NAME_OCCLUSION_ENEMY, "EnemyOcclusion");
	addPair(Humanoid::NAME_OCCLUSION_NONE, "NoOcclusion");
}

template<>
const Type& Type::getSingleton<Humanoid::NameOcclusion>()
{
	return EnumDesc<Humanoid::NameOcclusion>::singleton();
}

template<> EnumRegistrar<Humanoid::NameOcclusion> EnumRegistrar<Humanoid::NameOcclusion>::registrar(0);
template<> TypeRegistrar<Humanoid::NameOcclusion> TypeRegistrar<Humanoid::NameOcclusion>::registrar(0);

// FUNCTION: PLAYER 0x006db370
// FUNCTION: STUDIO 0x0081e010
template<>
EnumDesc<Humanoid::Status>::EnumDesc()
	: EnumDescriptor("Status", typeid(Humanoid::Status))
{
	addPair(Humanoid::POISON_STATUS, "Poison");
	addPair(Humanoid::CONFUSION_STATUS, "Confusion");
}

template<>
const Type& Type::getSingleton<Humanoid::Status>()
{
	return EnumDesc<Humanoid::Status>::singleton();
}

template<> EnumRegistrar<Humanoid::Status> EnumRegistrar<Humanoid::Status>::registrar(0);
template<> TypeRegistrar<Humanoid::Status> TypeRegistrar<Humanoid::Status>::registrar(0);

} // namespace Reflection
} // namespace RBX

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
#include "V8DataModel/PartInstance.h"
#include "V8DataModel/Status.h"
#include "V8Tree/Instance.h"
namespace RBX {
static Reflection::EventDesc<Humanoid, void (float)> event_Running(&Humanoid::runningSignal, "Running", "speed", Security::None);
static Reflection::EventDesc<Humanoid, void (float)> event_Climbing(&Humanoid::climbingSignal, "Climbing", "speed", Security::None);
static Reflection::EventDesc<Humanoid, void (bool)> event_Jumping(&Humanoid::jumpingSignal, "Jumping", "active", Security::None);
static Reflection::EventDesc<Humanoid, void (bool)> event_FreeFalling(&Humanoid::freeFallingSignal, "FreeFalling", "active", Security::None);
static Reflection::EventDesc<Humanoid, void (bool)> event_GettingUp(&Humanoid::gettingUpSignal, "GettingUp", "active", Security::None);
static Reflection::EventDesc<Humanoid, void (bool)> event_Strafing(&Humanoid::strafingSignal, "Strafing", "active", Security::None);
static Reflection::EventDesc<Humanoid, void (bool)> event_FallingDown(&Humanoid::fallingDownSignal, "FallingDown", "active", Security::None);
static Reflection::EventDesc<Humanoid, void (bool)> event_Ragdoll(&Humanoid::ragdollSignal, "Ragdoll", "active", Security::None);
static Reflection::EventDesc<Humanoid, void (bool)> event_Seated(&Humanoid::seatedSignal, "Seated", "active", Security::None);
static Reflection::EventDesc<Humanoid, void (bool)> event_PlatformStanding(&Humanoid::platformStandingSignal, "PlatformStanding", "active", Security::None);
static Reflection::EventDesc<Humanoid, void (float)> event_Swimming(&Humanoid::swimmingSignal, "Swimming", "speed", Security::None);
static Reflection::EventDesc<Humanoid, void (float)> event_HealthChanged(&Humanoid::healthChangedSignal, "HealthChanged", "health", Security::None);
static Reflection::EventDesc<Humanoid, void (RBX::Humanoid::Status)> event_StatusAdded(&Humanoid::statusAddedSignal, "StatusAdded", "status", Security::None);
static Reflection::EventDesc<Humanoid, void (RBX::Humanoid::Status)> event_StatusRemoved(&Humanoid::statusRemovedSignal, "StatusRemoved", "status", Security::None);
static Reflection::EventDesc<Humanoid, void (std::string)> event_CustomStatusAdded(&Humanoid::customStatusAddedSignal, "CustomStatusAdded", "status", Security::None);
static Reflection::EventDesc<Humanoid, void (std::string)> event_CustomStatusRemoved(&Humanoid::customStatusRemovedSignal, "CustomStatusRemoved", "status", Security::None);
static Reflection::RemoteEventDesc<Humanoid, void (boost::shared_ptr<RBX::Instance>)> desc_serverEquipTool(&Humanoid::serverEquipToolSignal, "ServerEquipTool", "tool", Security::Roblox, Reflection::RemoteEventCommon::REPLICATE_ONLY, Reflection::RemoteEventCommon::CLIENT_SERVER);

}

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX {





// STUB: PLAYER 0x006de2a0
// STUB: STUDIO 0x00820aa0
const PartInstance* Humanoid::getConstHeadFromCharacter(const ModelInstance* character)
{
	return (character)
				? Instance::fastDynamicCast<PartInstance>(character->findConstFirstChildByName("Head"))
				: NULL;
}
























}
