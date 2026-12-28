/* SurfaceSelection.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2009 ROBLOX Corporation, All Rights Reserved */
#include "stdafx.h"

#include "V8DataModel/SurfaceSelection.h"
#include "V8DataModel/PartInstance.h"
#include "AppDraw/DrawAdorn.h"
#include "AppDraw/Draw.h"

#include "decomp.h"


// Reflection descriptors, from the 2013 initializers
namespace RBX {
static Reflection::EnumPropDescriptor<SurfaceSelection, RBX::NormalId> prop_Surface("TargetSurface", "Data", &SurfaceSelection::getSurface, &SurfaceSelection::setSurface);
}

namespace RBX {

const char* const sSurfaceSelection = "SurfaceSelection";


// FUNCTION: PLAYER 0x00937cd0
// FUNCTION: STUDIO 0x00960110
SurfaceSelection::SurfaceSelection()
	:DescribedCreatable<SurfaceSelection, PartAdornment, sSurfaceSelection>("SurfaceSelection")
	,surfaceId(NORM_X)
{}

// FUNCTION: PLAYER 0x009378b0
// FUNCTION: STUDIO 0x0095fc40
void SurfaceSelection::setSurface(RBX::NormalId value)
{
	if(surfaceId != value){
		surfaceId = value;
		raisePropertyChanged(prop_Surface);
	}
}

void SurfaceSelection::render3dAdorn(Adorn* adorn)
{
	STUB(0x7d000142);
}

}

// Randomized Locations for hackflags
namespace RBX 
{ 
    namespace Security
    {

    };
};

// Ours only (not in the 2016 file)
namespace RBX {
//- RBX::NormalId SurfaceSelection::getSurface() const
//- {
//- STUB(0x7d000126);
//- }
}
