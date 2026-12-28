/* App/v8datamodel/BevelMesh.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/BevelMesh.h"

namespace RBX {
	const char* const sBevelMesh = "BevelMesh";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

#include "decomp.h"
// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::PropDescriptor<BevelMesh, float> desc_bevel("Bevel", "Data", &BevelMesh::getBevel, &BevelMesh::setBevel, Reflection::PropertyDescriptor::STREAMING);
static Reflection::PropDescriptor<BevelMesh, float> desc_roundness("Bevel Roundness", "Data", &BevelMesh::getRoundness, &BevelMesh::setRoundness, Reflection::PropertyDescriptor::STREAMING);
static Reflection::PropDescriptor<BevelMesh, float> desc_bulge("Bulge", "Data", &BevelMesh::getBulge, &BevelMesh::setBulge, Reflection::PropertyDescriptor::STREAMING);

float BevelMesh::getBevel() const
{
	STUB(0x7f00005d);
	return float();
}

// STUB: PLAYER 0x0078eb50
// STUB: STUDIO 0x0089dba0
void BevelMesh::setBevel(float value)
{
	STUB(0x89dba0);
}

float BevelMesh::getRoundness() const
{
	STUB(0x7f00005e);
	return float();
}

// STUB: PLAYER 0x0078eb80
// STUB: STUDIO 0x0089dbd0
void BevelMesh::setRoundness(float value)
{
	STUB(0x89dbd0);
}

float BevelMesh::getBulge() const
{
	STUB(0x7f00005f);
	return float();
}

// STUB: PLAYER 0x0078ebb0
// STUB: STUDIO 0x0089dbf0
void BevelMesh::setBulge(float value)
{
	STUB(0x89dbf0);
}
}
