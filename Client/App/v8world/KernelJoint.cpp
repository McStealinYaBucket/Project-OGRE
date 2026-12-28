/* KernelJoint.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
 /* Copyright 2003-2005 ROBLOX Corporation, All Rights Reserved */
#include "stdafx.h"

#include "V8World/KernelJoint.h"
#include "V8World/Primitive.h"
#include "V8Kernel/Kernel.h"
#include "V8Kernel/Constants.h"
#include "V8Kernel/Connector.h"
#include "V8Kernel/Body.h"

namespace RBX {


// FUNCTION: PLAYER 0x008b9d10
// FUNCTION: STUDIO 0x009c3a60
void KernelJoint::putInKernel(Kernel* _kernel)
{
	Super::putInKernel(_kernel);

	_kernel->insertConnector(this);
}


// FUNCTION: PLAYER 0x008b9d50
// FUNCTION: STUDIO 0x009c3aa0
void KernelJoint::removeFromKernel()
{
	getKernel()->removeConnector(this);

	Super::removeFromKernel();
}




} // namespace


// Randomized Locations for hackflags
namespace RBX 
{ 
    namespace Security
    {
        unsigned int hackFlag8 = 0;
    };
};
