/* Seat.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2005 ROBLOX Corporation, All Rights Reserved */
#include "stdafx.h"

#include "V8DataModel/Seat.h"

#include "decomp.h"
#include "Util/GameMode.h"


// Reflection descriptors, from the 2013 initializers
namespace RBX {
static Reflection::PropDescriptor<Seat, bool> propDisabled("Disabled", "Control", &Seat::getDisabled, &Seat::setDisabled);
}


namespace RBX {


const char* const sSeat = "Seat";

// STUB: PLAYER 0x008c95e0
// STUB: STUDIO 0x007a6350
Seat::Seat()
{
	setName(sSeat);
	setDisabled(false);

}

Seat::~Seat(){
}

void Seat::createSeatWeld(Humanoid *h)
{
	STUB(0x7d00012e);
}

void Seat::findAndDestroySeatWeld()
{
	STUB(0x7d00012d);
}

void Seat::onSeatedChanged(bool seated, Humanoid* humanoid)
{
	if (!seated && humanoid && (humanoid == Humanoid::getLocalHumanoidFromContext(this)))
	{
		humanoid->setSit(false);
	}
}

void Seat::setOccupant(Humanoid* value)
{
	STUB(0x7d00012c);
}

} // namespace

// Ours only (not in the 2016 file)
namespace RBX {
// FUNCTION: PLAYER 0x008c7fc0
// FUNCTION: STUDIO 0x007a5290
//- bool Seat::getDisabled() const
//- {
//- STUB(0x7d000112);
//- }

// FUNCTION: PLAYER 0x008c9070
// FUNCTION: STUDIO 0x007a5df0
//- void Seat::setDisabled(bool value)
//- {
//- STUB(0x7d000111);
//- }
}
