/* App/v8datamodel/HopperBin.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/HopperBin.h"

namespace RBX {
	const char* const sHopperBin = "HopperBin";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

#include "V8DataModel/Workspace.h"
#include "V8Tree/Service.h"
#include "decomp.h"
// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
#include "V8Tree/Instance.h"
namespace RBX {
static Reflection::EnumPropDescriptor<HopperBin, RBX::HopperBin::BinType> desc_BinType("BinType", "Data", &HopperBin::getBinType, &HopperBin::setBinType);
static Reflection::BoundFuncDesc<HopperBin, void()> func_toggleSelect(&HopperBin::onLocalClicked, "ToggleSelect", Security::RobloxScript);
static Reflection::BoundFuncDesc<HopperBin, void()> func_disable(&HopperBin::disable, "Disable", Security::RobloxScript);

RBX::HopperBin::BinType HopperBin::getBinType() const
{
	STUB(0x7f00004e);
	return RBX::HopperBin::BinType();
}

// STUB: PLAYER 0x006cb040
// STUB: STUDIO 0x007b3040
void HopperBin::setBinType(RBX::HopperBin::BinType value)
{
	STUB(0x7b3040);
}

void HopperBin::onLocalClicked()
{
	STUB(0x7f00004f);
}

// STUB: PLAYER 0x006caff0
// STUB: STUDIO 0x007b36b0
void HopperBin::disable()
{
	STUB(0x7b36b0);
}
}

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX {
// STUB: PLAYER 0x006c8f70
// STUB: STUDIO 0x007b12a0
void HopperBin::setLegacyTextureName(const std::string& value)
{
	std::string asset = "Textures/" + value + ".png";
	TextureId textureId = ContentId::fromAssets(asset.c_str());
	setTextureId(textureId);
}




}
