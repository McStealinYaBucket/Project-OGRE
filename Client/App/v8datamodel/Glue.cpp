/* App/v8datamodel/Glue.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/Glue.h"

namespace RBX {
	const char* const sGlue = "Glue";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

namespace RBX {
// STUB: PLAYER 0x007fe2f0
Glue::Glue() {}
}

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::PropDescriptor<Glue, G3D::Vector3> prop_F0("F0", "Data", &Glue::getF0, &Glue::setF0);
static Reflection::PropDescriptor<Glue, G3D::Vector3> prop_F1("F1", "Data", &Glue::getF1, &Glue::setF1);
static Reflection::PropDescriptor<Glue, G3D::Vector3> prop_F2("F2", "Data", &Glue::getF2, &Glue::setF2);
static Reflection::PropDescriptor<Glue, G3D::Vector3> prop_F3("F3", "Data", &Glue::getF3, &Glue::setF3);

// STUB: STUDIO 0x007a0b70
G3D::Vector3 Glue::getF0() const
{
	return G3D::Vector3();
}

// STUB: STUDIO 0x007a0b90
void Glue::setF0(G3D::Vector3 value)
{
}

// STUB: STUDIO 0x007a0bd0
G3D::Vector3 Glue::getF1() const
{
	return G3D::Vector3();
}

// STUB: STUDIO 0x007a0bf0
void Glue::setF1(G3D::Vector3 value)
{
}

// STUB: STUDIO 0x007a0c30
G3D::Vector3 Glue::getF2() const
{
	return G3D::Vector3();
}

// STUB: STUDIO 0x007a0c50
void Glue::setF2(G3D::Vector3 value)
{
}

// STUB: STUDIO 0x007a0c90
G3D::Vector3 Glue::getF3() const
{
	return G3D::Vector3();
}

// STUB: STUDIO 0x007a0cb0
void Glue::setF3(G3D::Vector3 value)
{
}
}
