/* App/v8datamodel/Texture.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/Texture.h"

namespace RBX {
	const char* const sTexture = "Texture";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

namespace RBX {
// STUB: PLAYER 0x007389b0
// STUB: STUDIO 0x007fbcf0
Texture::Texture() {}
}

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::PropDescriptor<Texture, float> prop_StudsPerTileU("StudsPerTileU", "Appearance", &Texture::getStudsPerTileU, &Texture::setStudsPerTileU);
static Reflection::PropDescriptor<Texture, float> prop_StudsPerTileV("StudsPerTileV", "Appearance", &Texture::getStudsPerTileV, &Texture::setStudsPerTileV);

// FUNCTION: PLAYER 0x00737c80
// FUNCTION: STUDIO 0x007fae30
float Texture::getStudsPerTileU() const
{
	return studsPerTileU;
}

// STUB: PLAYER 0x00737d50
// STUB: STUDIO 0x007faf00
void Texture::setStudsPerTileU(float value)
{
	if (studsPerTileU != value)
	{
		studsPerTileU = value;
		raisePropertyChanged(prop_StudsPerTileU);
	}
}

// FUNCTION: PLAYER 0x00737c90
// FUNCTION: STUDIO 0x007fae40
float Texture::getStudsPerTileV() const
{
	return studsPerTileV;
}

// STUB: PLAYER 0x00737d90
// STUB: STUDIO 0x007faf40
void Texture::setStudsPerTileV(float value)
{
	if (studsPerTileV != value)
	{
		studsPerTileV = value;
		raisePropertyChanged(prop_StudsPerTileV);
	}
}
}
