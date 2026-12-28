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

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::PropDescriptor<BevelMesh, float> prop_Bevel("Bevel", "Data", &BevelMesh::getBevel, &BevelMesh::setBevel, Reflection::PropertyDescriptor::STREAMING);
static Reflection::PropDescriptor<BevelMesh, float> prop_BevelRoundness("Bevel Roundness", "Data", &BevelMesh::getBevelRoundness, &BevelMesh::setBevelRoundness, Reflection::PropertyDescriptor::STREAMING);
static Reflection::PropDescriptor<BevelMesh, float> prop_Bulge("Bulge", "Data", &BevelMesh::getBulge, &BevelMesh::setBulge, Reflection::PropertyDescriptor::STREAMING);

float BevelMesh::getBevel() const
{
	return float();
}

// STUB: STUDIO 0x0089dba0
void BevelMesh::setBevel(float value)
{
}

float BevelMesh::getBevelRoundness() const
{
	return float();
}

// STUB: STUDIO 0x0089dbd0
void BevelMesh::setBevelRoundness(float value)
{
}

float BevelMesh::getBulge() const
{
	return float();
}

// STUB: STUDIO 0x0089dbf0
void BevelMesh::setBulge(float value)
{
}
}
