/* PluginMouse.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2007 ROBLOX Corporation, All Rights Reserved */
#include "stdafx.h"

#include "V8DataModel/PluginMouse.h"
#include "V8DataModel/PluginManager.h"
#include "V8World/ContactManager.h"
#include "V8DataModel/PartInstance.h"
#include "V8DataModel/Workspace.h"
#include "V8World/World.h"

#include "decomp.h"


// Reflection descriptors, from the 2013 initializers
namespace RBX {
}

namespace RBX {

const char *const sPluginMouse = "PluginMouse";



PluginMouse::PluginMouse()
{
}

PluginMouse::~PluginMouse()
{
}

void PluginMouse::fireDragEnterEvent(shared_ptr<const RBX::Instances> instances, shared_ptr<InputObject> input)
{
	STUB(0x7d000129);
}

} // namespace

