/* Decal.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
#include "stdafx.h"
#include "V8DataModel/ContentIdProperty.h"

#include "V8Datamodel/Decal.h"

#include "decomp.h"


// Reflection descriptors, from the 2013 initializers
namespace RBX {
static Reflection::PropDescriptor<Decal, RBX::TextureId> prop_Texture("Texture", "Appearance", &Decal::getTexture, &Decal::setTexture);
static Reflection::PropDescriptor<Decal, float> prop_Specular("Specular", "Appearance", &Decal::getSpecular, &Decal::setSpecular);
static Reflection::PropDescriptor<Decal, float> prop_Shiny("Shiny", "Appearance", &Decal::getShiny, &Decal::setShiny);
static Reflection::PropDescriptor<Decal, float> prop_Transparency("Transparency", "Appearance", &Decal::getTransparency, &Decal::setTransparency);
}

using namespace RBX;

const char* const RBX::sDecal = "Decal";


// FUNCTION: PLAYER 0x00738820
Decal::Decal(void)
	: specular(0.0)
	, shiny(20.0)
	, transparency(0.0f)
{
	setName("Decal");
}

// FUNCTION: PLAYER 0x00737e30
// FUNCTION: STUDIO 0x007fafa0
void Decal::setTexture(RBX::TextureId value)
{

	if (this->texture != value)
	{
		this->texture = value;
		this->raisePropertyChanged(RBX::prop_Texture);
	}
}

// FUNCTION: PLAYER 0x00737ca0
// FUNCTION: STUDIO 0x007fae50
void Decal::setSpecular(float value)
{

	if (this->specular!=value && value>=0.0)
	{
		this->specular = value;
		this->raisePropertyChanged(RBX::prop_Specular);
	}
}


// FUNCTION: PLAYER 0x00737ce0
// FUNCTION: STUDIO 0x007fae90
void Decal::setShiny(float value)
{

	if (this->shiny!=value && value>0.0)
	{
		this->shiny = value;
		this->raisePropertyChanged(RBX::prop_Shiny);
	}
}

float Decal::getTransparencyUi() const
{
	STUB(0x7d000089);
	return float();
}

// FUNCTION: PLAYER 0x00737d20
// FUNCTION: STUDIO 0x007faed0
void Decal::setTransparency(float value)
{
	if (value != transparency)
	{
		this->transparency = value;
		this->raisePropertyChanged(RBX::prop_Transparency);
	}
}


void Decal::setLocalTransparencyModifier(float value)
{
	STUB(0x7d000088);
}

namespace RBX {
















namespace Reflection {
































































}} //namespace

const char* const RBX::sDecalTexture = "Texture";


DecalTexture::DecalTexture(void)
	:studsPerTile(2.0f,2.0f)
{
	setName("Texture");
}


void DecalTexture::setStudsPerTileU(float value) 
{ 
	if (this->studsPerTile.x!=value && value>0.0)
	{
		this->studsPerTile.x = value; 
	}
}


void DecalTexture::setStudsPerTileV(float value) 
{ 
	if (this->studsPerTile.y!=value && value>0.0)
	{
		this->studsPerTile.y = value; 
	}
}

// Ours only (not in the 2016 file)
namespace RBX {
// FUNCTION: STUDIO 0x00463380
//- RBX::TextureId Decal::getTexture() const
//- {
//- STUB(0x7d000086);
//- }

// FUNCTION: PLAYER 0x00737c60
// FUNCTION: STUDIO 0x007fae10
//- float Decal::getSpecular() const
//- {
//- STUB(0x7d000085);
//- }

// FUNCTION: PLAYER 0x00737c70
// STUB: STUDIO 0x007fae20
//- float Decal::getShiny() const
//- {
//- STUB(0x7d000084);
//- }

// FUNCTION: PLAYER 0x005051c0
// FUNCTION: STUDIO 0x00595410
//- float Decal::getTransparency() const
//- {
//- STUB(0x7d000083);
//- }
}
