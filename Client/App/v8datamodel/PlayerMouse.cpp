/* PlayerMouse.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2007 ROBLOX Corporation, All Rights Reserved */
#include "stdafx.h"

#include "V8DataModel/PlayerMouse.h"
#include "V8DataModel/ScriptMouseCommand.h"

#include "decomp.h"


// Reflection descriptors, from the 2013 initializers
namespace RBX {
}

namespace RBX {
	
const char *const sPlayerMouse = "PlayerMouse";

// So far, only differences between Mouse and PlayerMouse lie in Mouse.Icon behavior
PlayerMouse::PlayerMouse() : DescribedNonCreatable<PlayerMouse, Mouse, sPlayerMouse>()
{
}

PlayerMouse::~PlayerMouse()
{
}

// STUB: PLAYER 0x007b3140
// STUB: STUDIO 0x008cf1d0
TextureId PlayerMouse::getIcon() const
{
	return Super::getIcon();
}

// STUB: PLAYER 0x007b3300
// STUB: STUDIO 0x008cf380
void PlayerMouse::setIcon(const TextureId& value)
{
	Super::setIcon(value);
}
} // namespace
