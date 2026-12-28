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

#include "decomp.h"
// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::PropDescriptor<Glue, G3D::Vector3> prop_F0("F0", "Data", &Glue::getF0, &Glue::setF0);
static Reflection::PropDescriptor<Glue, G3D::Vector3> prop_F1("F1", "Data", &Glue::getF1, &Glue::setF1);
static Reflection::PropDescriptor<Glue, G3D::Vector3> prop_F2("F2", "Data", &Glue::getF2, &Glue::setF2);
static Reflection::PropDescriptor<Glue, G3D::Vector3> prop_F3("F3", "Data", &Glue::getF3, &Glue::setF3);

// STUB: PLAYER 0x007fad60
// STUB: STUDIO 0x007a0b70
G3D::Vector3 Glue::getF0() const
{
	STUB(0x7a0b70);
	return G3D::Vector3();
}

// STUB: PLAYER 0x007fad80
// STUB: STUDIO 0x007a0b90
void Glue::setF0(G3D::Vector3 value)
{
	STUB(0x7a0b90);
}

// STUB: PLAYER 0x007fadc0
// STUB: STUDIO 0x007a0bd0
G3D::Vector3 Glue::getF1() const
{
	STUB(0x7a0bd0);
	return G3D::Vector3();
}

// STUB: PLAYER 0x007fade0
// STUB: STUDIO 0x007a0bf0
void Glue::setF1(G3D::Vector3 value)
{
	STUB(0x7a0bf0);
}

// STUB: PLAYER 0x007fae20
// STUB: STUDIO 0x007a0c30
G3D::Vector3 Glue::getF2() const
{
	STUB(0x7a0c30);
	return G3D::Vector3();
}

// STUB: PLAYER 0x007fae40
// STUB: STUDIO 0x007a0c50
void Glue::setF2(G3D::Vector3 value)
{
	STUB(0x7a0c50);
}

// STUB: PLAYER 0x007fae80
// STUB: STUDIO 0x007a0c90
G3D::Vector3 Glue::getF3() const
{
	STUB(0x7a0c90);
	return G3D::Vector3();
}

// STUB: PLAYER 0x007faea0
// STUB: STUDIO 0x007a0cb0
void Glue::setF3(G3D::Vector3 value)
{
	STUB(0x7a0cb0);
}
}
