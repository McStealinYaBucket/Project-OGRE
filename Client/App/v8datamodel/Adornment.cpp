/* Adornment.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2009 ROBLOX Corporation, All Rights Reserved */
#include "stdafx.h"

#include "V8DataModel/Adornment.h"
#include "V8DataModel/PartInstance.h"
#include "V8DataModel/PVInstance.h"
#include "V8DataModel/PVAdornment.h"
#include "decomp.h"
#include "V8DataModel/PartAdornment.h"
#include "decomp.h"
#include "decomp.h"


// Reflection descriptors, from the 2013 initializers
namespace RBX {
static Reflection::RefPropDescriptor<PVAdornment, RBX::PVInstance> prop_pvAdornee("Adornee", "Data", &PVAdornment::getAdorneeDangerous, &PVAdornment::setAdornee);
static Reflection::RefPropDescriptor<PartAdornment, RBX::PartInstance> prop_partAdornee("Adornee", "Data", &PartAdornment::getAdorneeDangerous, &PartAdornment::setAdornee);
}

namespace RBX {

const char* const sPartAdornment = "PartAdornment";


PartAdornment::PartAdornment(const char* name)
	:DescribedNonCreatable<PartAdornment, GuiBase3d, sPartAdornment>(name)
{}
// FUNCTION: PLAYER 0x00953560
// FUNCTION: STUDIO 0x00987270
void PartAdornment::setAdornee(PartInstance* value)
{
	if(adornee.lock().get() != value){
		adornee = shared_from(value);
		raisePropertyChanged(prop_partAdornee);
	}
}



const char* const  sPVAdornment = "PVAdornment";


PVAdornment::PVAdornment(const char* name)
	:DescribedNonCreatable<PVAdornment, GuiBase3d, sPVAdornment>(name)
{}
// STUB: PLAYER 0x00953660
// FUNCTION: STUDIO 0x00987370
void PVAdornment::setAdornee(PVInstance* value)
{
	if(adornee.lock().get() != value){
		adornee = shared_from(value);
		raisePropertyChanged(prop_partAdornee);
	}
}

}

// Ours only (not in the 2016 file)
namespace RBX {
//- RBX::PVInstance* PVAdornment::getAdorneeDangerous() const
//- {
//- STUB(0x7f000040);
//- return NULL;
//- }

//- RBX::PartInstance* PartAdornment::getAdorneeDangerous() const
//- {
//- STUB(0x7f0000cb);
//- return NULL;
//- }
}
