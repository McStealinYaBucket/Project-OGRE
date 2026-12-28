/* HandlesBase.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2009 ROBLOX Corporation, All Rights Reserved */
#include "stdafx.h"

#include "V8DataModel/HandlesBase.h"
#include "V8World/Primitive.h"
#include "V8DataModel/Workspace.h"
#include "V8DataModel/PartInstance.h"
#include "V8DataModel/MouseCommand.h"
#include "Network/Players.h"
#include "AppDraw/DrawAdorn.h"
#include "Util/HitTest.h"

#include "decomp.h"


// Reflection descriptors, from the 2013 initializers
namespace RBX {
}

namespace RBX {

const char* const  sHandlesBase = "HandlesBase";

HandlesBase::HandlesBase(const char* name)
	: DescribedNonCreatable<HandlesBase, PartAdornment, sHandlesBase>(name)
	, mouseOver(NORM_UNDEFINED)
	, serverGuiObject(false)
{
}

//- bool HandlesBase::findTargetHandle(const UIEvent& uiEvent, Vector3& hitPointWorld, NormalId& hitNormalId)
//- {
//- STUB(0x7d0000b0);
//- }

//- bool HandlesBase::getDistanceFromHandle(const UIEvent& uiEvent, NormalId localNormalId, const Vector3& hitPointWorld, float& distance)
//- {
//- STUB(0x7d0000af);
//- }

//- bool HandlesBase::getFacePosFromHandle(const UIEvent& uiEvent, NormalId faceId, const Vector3& hitPointWorld, Vector2& relativePos, Vector2& absolutePos)
//- {
//- STUB(0x7d0000ae);
//- }

//- bool HandlesBase::getAngleRadiusFromHandle(const UIEvent& uiEvent, NormalId faceId, const Vector3& hitPointWorld, float& angle, float& radius, float& absangle, float& absradius)
//- {
//- STUB(0x7d0000ad);
//- }
// FUNCTION: PLAYER 0x00954b50
// FUNCTION: STUDIO 0x00990bb0
bool HandlesBase::canProcessMeAndDescendants() const 
{
	return (adornee.lock()) && (getHandlesNormalIdMask() != NORM_NONE_MASK) && getVisible();
}

void HandlesBase::render2d(Adorn* adorn)
{
	STUB(0x7d0000a1);
}

void HandlesBase::render3dAdorn(Adorn* adorn)
{
	STUB(0x7d0000a0);
}

// FUNCTION: PLAYER 0x00954350
// FUNCTION: STUDIO 0x009903b0
void HandlesBase::setServerGuiObject() 
{	
	serverGuiObject = true;
}

// FUNCTION: PLAYER 0x00954360
// FUNCTION: STUDIO 0x009903c0
void HandlesBase::onAncestorChanged(const AncestorChanged& event)
{
	Super::onAncestorChanged(event);

	if(!serverGuiObject && Network::Players::serverIsPresent(this,false)){
		setServerGuiObject();
	}
}

}
