/* StrafingNoPhysics.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2005 ROBLOX Corporation, All Rights Reserved */
#include "stdafx.h"

#include "Humanoid/StrafingNoPhysics.h"
#include "Humanoid/Humanoid.h"

namespace RBX {
namespace HUMAN {

const char* const sStrafingNoPhysics = "StrafingNoPhysics";


StrafingNoPhysics::StrafingNoPhysics(Humanoid* humanoid, StateType priorState)
	:Named<MovingNoPhysicsBase, sStrafingNoPhysics>(humanoid, priorState)
{
}


} // namespace HUMAN
} // namespace RBX