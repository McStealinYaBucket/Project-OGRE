/* Sky.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
#include "stdafx.h"
#include "V8DataModel/ContentIdProperty.h"

#include "./v8datamodel/Sky.h"

#include "g3d/gimage.h"
#include "util/standardout.h"
//- #include "Util/RobloxGoogleAnalytics.h"
#include "v8datamodel/contentprovider.h"
#include "V8DataModel/Sky.h"
#include "decomp.h"


// Reflection descriptors, from the 2013 initializers
namespace RBX {
static Reflection::BoundProp<RBX::TextureId> prop_SkyUp("SkyboxUp", "Appearance", &Sky::skyUp);
static Reflection::BoundProp<RBX::TextureId> prop_SkyLf("SkyboxLf", "Appearance", &Sky::skyLf);
static Reflection::BoundProp<RBX::TextureId> prop_SkyRt("SkyboxRt", "Appearance", &Sky::skyRt);
static Reflection::BoundProp<RBX::TextureId> prop_SkyBk("SkyboxBk", "Appearance", &Sky::skyBk);
static Reflection::BoundProp<RBX::TextureId> prop_SkyFt("SkyboxFt", "Appearance", &Sky::skyFt);
static Reflection::BoundProp<RBX::TextureId> prop_SkyDn("SkyboxDn", "Appearance", &Sky::skyDn);
static Reflection::PropDescriptor<Sky, int> prop_StarCount("StarCount", "Appearance", &Sky::getNumStars, &Sky::setNumStars);
static Reflection::BoundProp<bool> prop_CelestialBodiesShown("CelestialBodiesShown", "Appearance", &Sky::drawCelestialBodies);
}

const char* const RBX::sSky = "Sky";

using namespace RBX;





static void sendSkyBoxStats(const TextureId& texId)
{
	STUB(0x7d00013e);
}

// STUB: PLAYER 0x00739120
// STUB: STUDIO 0x00883830
Sky::Sky()
:drawCelestialBodies(true)
,numStars(3000)
{
	setName("Sky");

    skyUp = ContentId::fromAssets("textures/sky/sky512_up.tex");	
    skyLf = ContentId::fromAssets("textures/sky/sky512_lf.tex");	
    skyRt = ContentId::fromAssets("textures/sky/sky512_rt.tex");	
    skyBk = ContentId::fromAssets("textures/sky/sky512_bk.tex");	
    skyFt = ContentId::fromAssets("textures/sky/sky512_ft.tex");	
    skyDn = ContentId::fromAssets("textures/sky/sky512_dn.tex");


}

// STUB: PLAYER 0x00738ad0
// STUB: STUDIO 0x00883290
void Sky::setNumStars(int value)
{
	if (value != numStars)
	{
		numStars = value;
		raisePropertyChanged(RBX::prop_StarCount);
	}
}

void Sky::setSkyboxBk(const TextureId& texId)
{
    if (texId != skyBk)
    {
        skyBk = texId;
    }
}

void Sky::setSkyboxDn(const TextureId& texId)
{
    if (texId != skyDn)
    {
        skyDn = texId;
    }
}

void Sky::setSkyboxLf(const TextureId& texId)
{
    if (texId != skyLf)
    {
        skyLf = texId;
    }
}

void Sky::setSkyboxRt(const TextureId& texId)
{
    if (texId != skyRt)
    {
        skyRt = texId;
    }
}
void Sky::setSkyboxUp(const TextureId& texId)
{
    if (texId != skyUp)
    {
        skyUp = texId;
    }
}

void Sky::setSkyboxFt(const TextureId&  texId)
{
	STUB(0x7d00013c);
}

void Sky::setSunTexture(const TextureId& texId)
{
	STUB(0x7d00013b);
}

void Sky::setMoonTexture(const TextureId& texId)
{
	STUB(0x7d00013a);
}

void Sky::setSunAngularSize(float angularSize)
{
	STUB(0x7d000139);
}

void Sky::setMoonAngularSize(float angularSize)
{
	STUB(0x7d000138);
}

// Ours only (not in the 2016 file)
namespace RBX {
// STUB: PLAYER 0x00480660
// FUNCTION: STUDIO 0x00514110
//- int Sky::getNumStars() const
//- {
//- STUB(0x7d000118);
//- }
}
