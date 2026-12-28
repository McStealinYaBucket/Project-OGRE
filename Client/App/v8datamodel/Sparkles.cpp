/* Sparkles.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2005 ROBLOX Corporation, All Rights Reserved */
#include "stdafx.h"

#include "V8DataModel/Sparkles.h"
#include "V8DataModel/Workspace.h"
#include "V8DataModel/PartInstance.h"
#include "Gui/Adorn.h"

#include "decomp.h"


// Reflection descriptors, from the 2013 initializers
namespace RBX {
static Reflection::BoundProp<bool> prop_Enabled("Enabled", "Data", &Sparkles::enabled);
static Reflection::PropDescriptor<Sparkles, G3D::Color3> prop_Color("SparkleColor", "Data", &Sparkles::getColor, &Sparkles::setColor);
static Reflection::PropDescriptor<Sparkles, G3D::Color3> prop_LegacyColor("Color", "Data", &Sparkles::getLegacyColor, &Sparkles::setLegacyColor, Reflection::PropertyDescriptor::LEGACY_SCRIPTING);
}

namespace RBX {

const char* const sSparkles = "Sparkles";


// STUB: PLAYER 0x00795e10
// STUB: STUDIO 0x0089efd0
Sparkles::Sparkles() 
	: DescribedCreatable<Sparkles, Instance, sSparkles>("Sparkles")
	,enabled(true)
	,color(Color3(144, 25, 255)/255.0f)
{

}

// FUNCTION: PLAYER 0x00795890
// FUNCTION: STUDIO 0x0089ea00
void Sparkles::setColor(G3D::Color3 value)
{
	if (color != value) {
		color = value;
		raisePropertyChanged(RBX::prop_Color);
	}
}

// FUNCTION: PLAYER 0x007958f0
// FUNCTION: STUDIO 0x0089ea60
void Sparkles::setLegacyColor(G3D::Color3 color)
{
	setColor(Color3(color.r * 144 / 255, color.g * 25 / 255, color.b));
}

// FUNCTION: PLAYER 0x00795960
// FUNCTION: STUDIO 0x0089ead0
G3D::Color3 Sparkles::getLegacyColor() const
{
	return Color3(color.r *255 / 144, color.g * 255 / 25, color.b);
}

} // namespace

// Ours only (not in the 2016 file)
namespace RBX {
//- G3D::Color3 Sparkles::getColor() const
//- {
//- STUB(0x7d000120);
//- }
}
