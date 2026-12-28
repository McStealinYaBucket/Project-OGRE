/* App/v8datamodel/Explosion.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/Explosion.h"

namespace RBX {
	const char* const sExplosion = "Explosion";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

// EnumDesc<T> ctors, 2013 bytes (registration order, values and legacy names); they sit
// at the end of the file so no 2013 assert line above them moves.
#include "reflection/enumconverter.h"

namespace RBX {
namespace Reflection {

// FUNCTION: PLAYER 0x0091aa00
// FUNCTION: STUDIO 0x007f4170
template<>
EnumDesc<Explosion::ExplosionType>::EnumDesc()
	: EnumDescriptor("ExplosionType", typeid(Explosion::ExplosionType))
{
	addPair(Explosion::NO_EFFECT, "NoCraters");
	addPair(Explosion::NO_DEBRIS, "Craters");
	addPair(Explosion::WITH_DEBRIS, "CratersAndDebris");
}

template<>
const Type& Type::getSingleton<Explosion::ExplosionType>()
{
	return EnumDesc<Explosion::ExplosionType>::singleton();
}

template<> EnumRegistrar<Explosion::ExplosionType> EnumRegistrar<Explosion::ExplosionType>::registrar(0);
template<> TypeRegistrar<Explosion::ExplosionType> TypeRegistrar<Explosion::ExplosionType>::registrar(0);

} // namespace Reflection
} // namespace RBX

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
#include "V8Tree/Instance.h"
namespace RBX {
static Reflection::PropDescriptor<Explosion, float> propBlastRadius("BlastRadius", "Data", &Explosion::getBlastRadius, &Explosion::setBlastRadius);
static Reflection::BoundProp<float> propBlastPressure("BlastPressure", "Data", &Explosion::blastPressure);
static Reflection::BoundProp<G3D::Vector3> propPosition("Position", "Data", &Explosion::position);
static Reflection::EnumPropDescriptor<Explosion, RBX::Explosion::ExplosionType> prop_ExplosionType("ExplosionType", "Data", &Explosion::getExplosionType, &Explosion::setExplosionType);
static Reflection::EventDesc<Explosion, void (boost::shared_ptr<RBX::Instance>, float)> event_Hit(&Explosion::hitSignal, "Hit", "part", "distance", Security::None);

float Explosion::getBlastRadius() const
{
	return blastRadius;
}

// FUNCTION: PLAYER 0x00919270
// FUNCTION: STUDIO 0x007f2930
void Explosion::setBlastRadius(float _blastRadius)
{
	float _set = G3D::clamp(_blastRadius, 0.0f, 100.0f);
	if (blastRadius != _set) {
		blastRadius = _set;
		raisePropertyChanged(propBlastRadius);
	}
}

RBX::Explosion::ExplosionType Explosion::getExplosionType() const
{
	return explosionType;
}

// FUNCTION: PLAYER 0x00919240
// FUNCTION: STUDIO 0x007f2900
void Explosion::setExplosionType(RBX::Explosion::ExplosionType value)
{
	if(explosionType != value)
	{
		explosionType = value;
		raisePropertyChanged(prop_ExplosionType);
	}
}
}

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX {
}
