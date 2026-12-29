/* ArcHandles.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2009 ROBLOX Corporation, All Rights Reserved */
#include "stdafx.h"

#include "V8DataModel/ArcHandles.h"
#include "V8World/Primitive.h"
#include "V8DataModel/Workspace.h"
#include "V8DataModel/PartInstance.h"
#include "V8DataModel/MouseCommand.h"
#include "Network/Players.h"
#include "AppDraw/DrawAdorn.h"
#include "Util/HitTest.h"
#include "Util/Faces.h"
#include "decomp.h"
#include "Util/Axes.h"
#include "decomp.h"


// Reflection descriptors, from the 2013 initializers
namespace RBX {
static Reflection::PropDescriptor<ArcHandles, RBX::Axes> prop_Axes("Axes", "Data", &ArcHandles::getAxes, &ArcHandles::setAxes);
static Reflection::RemoteEventDesc<ArcHandles, void (G3D::Vector3::Axis)> event_MouseEnter(&ArcHandles::mouseEnterSignal, "MouseEnter", "axis", Security::None, Reflection::RemoteEventCommon::SCRIPTING, Reflection::RemoteEventCommon::CLIENT_SERVER);
static Reflection::RemoteEventDesc<ArcHandles, void (G3D::Vector3::Axis)> event_MouseLeave(&ArcHandles::mouseLeaveSignal, "MouseLeave", "axis", Security::None, Reflection::RemoteEventCommon::SCRIPTING, Reflection::RemoteEventCommon::CLIENT_SERVER);
static Reflection::RemoteEventDesc<ArcHandles, void (G3D::Vector3::Axis, float, float)> event_MouseDrag(&ArcHandles::mouseDragSignal, "MouseDrag", "axis", "relativeAngle", "deltaRadius", Security::None, Reflection::RemoteEventCommon::SCRIPTING, Reflection::RemoteEventCommon::CLIENT_SERVER);
static Reflection::RemoteEventDesc<ArcHandles, void (G3D::Vector3::Axis)> event_MouseButton1Down(&ArcHandles::mouseButton1DownSignal, "MouseButton1Down", "axis", Security::None, Reflection::RemoteEventCommon::SCRIPTING, Reflection::RemoteEventCommon::CLIENT_SERVER);
static Reflection::RemoteEventDesc<ArcHandles, void (G3D::Vector3::Axis)> event_MouseButton1Up(&ArcHandles::mouseButton1UpSignal, "MouseButton1Up", "axis", Security::None, Reflection::RemoteEventCommon::SCRIPTING, Reflection::RemoteEventCommon::CLIENT_SERVER);
//- static Reflection::BoundProp<int> prop_MouseEnterConnectionCount("MouseEnterConnectionCount", "EventReplicator", &ArcHandles::mouseEnterConnectionCount, Reflection::PropertyDescriptor::REPLICATE_ONLY);
//- static Reflection::BoundProp<int> prop_MouseLeaveConnectionCount("MouseLeaveConnectionCount", "EventReplicator", &ArcHandles::mouseLeaveConnectionCount, Reflection::PropertyDescriptor::REPLICATE_ONLY);
//- static Reflection::BoundProp<int> prop_MouseDragConnectionCount("MouseDragConnectionCount", "EventReplicator", &ArcHandles::mouseDragConnectionCount, Reflection::PropertyDescriptor::REPLICATE_ONLY);
//- static Reflection::BoundProp<int> prop_MouseButton1DownConnectionCount("MouseButton1DownConnectionCount", "EventReplicator", &ArcHandles::mouseButton1DownConnectionCount, Reflection::PropertyDescriptor::REPLICATE_ONLY);
//- static Reflection::BoundProp<int> prop_MouseButton1UpConnectionCount("MouseButton1UpConnectionCount", "EventReplicator", &ArcHandles::mouseButton1UpConnectionCount, Reflection::PropertyDescriptor::REPLICATE_ONLY);
}

namespace RBX {

const char* const sArcHandles = "ArcHandles";



IMPLEMENT_EVENT_REPLICATOR(ArcHandles,event_MouseEnter,		"MouseEnter",		MouseEnter);
IMPLEMENT_EVENT_REPLICATOR(ArcHandles,event_MouseLeave,		"MouseLeave",		MouseLeave);
IMPLEMENT_EVENT_REPLICATOR(ArcHandles,event_MouseDrag,		"MouseDrag",		MouseDrag);
IMPLEMENT_EVENT_REPLICATOR(ArcHandles,event_MouseButton1Down,	"MouseButton1Down",	MouseButton1Down);
IMPLEMENT_EVENT_REPLICATOR(ArcHandles,event_MouseButton1Up,	"MouseButton1Up",	MouseButton1Up);


// STUB: PLAYER 0x0092f9c0
// STUB: STUDIO 0x00957e20
//- ArcHandles::ArcHandles()
//- {
//- STUB(0x7d0002f7);
//- }

// FUNCTION: PLAYER 0x0092bd00
// FUNCTION: STUDIO 0x00953ed0
void ArcHandles::setAxes(Axes value)
{
	if(axes != value){
		axes = value;
		raisePropertyChanged(prop_Axes);
	}
}
// STUB: PLAYER 0x0092bd20
// STUB: STUDIO 0x00953ef0
int ArcHandles::getHandlesNormalIdMask() const
{
	Faces faces;
	faces.setNormalId(RBX::NORM_X, axes.getAxisByNormalId(RBX::NORM_X));
	faces.setNormalId(RBX::NORM_Y, axes.getAxisByNormalId(RBX::NORM_Y));
	faces.setNormalId(RBX::NORM_Z, axes.getAxisByNormalId(RBX::NORM_Z));

	faces.setNormalId(RBX::NORM_X_NEG, axes.getAxisByNormalId(RBX::NORM_X));
	faces.setNormalId(RBX::NORM_Y_NEG, axes.getAxisByNormalId(RBX::NORM_Y));
	faces.setNormalId(RBX::NORM_Z_NEG, axes.getAxisByNormalId(RBX::NORM_Z));

	return faces.normalIdMask;
}

// FUNCTION: PLAYER 0x0092e030
// FUNCTION: STUDIO 0x00956270
void ArcHandles::setServerGuiObject()
{
	Super::setServerGuiObject();

	eventReplicatorMouseEnter.setListenerMode(!mouseEnterSignal.empty());
	eventReplicatorMouseLeave.setListenerMode(!mouseLeaveSignal.empty());
	eventReplicatorMouseDrag.setListenerMode(!mouseDragSignal.empty());
	eventReplicatorMouseButton1Down.setListenerMode(!mouseButton1DownSignal.empty());
	eventReplicatorMouseButton1Up.setListenerMode(!mouseButton1UpSignal.empty());
}


// FUNCTION: PLAYER 0x009281e0
// FUNCTION: STUDIO 0x00950490
void ArcHandles::onPropertyChanged(const Reflection::PropertyDescriptor& descriptor)
{
	Super::onPropertyChanged(descriptor);

	eventReplicatorMouseEnter.onPropertyChanged(descriptor);
	eventReplicatorMouseLeave.onPropertyChanged(descriptor);
	eventReplicatorMouseDrag.onPropertyChanged(descriptor);
	eventReplicatorMouseButton1Down.onPropertyChanged(descriptor);
	eventReplicatorMouseButton1Up.onPropertyChanged(descriptor);
}

//- GuiResponse ArcHandles::process(const UIEvent& uiEvent)
//- {
//- STUB(0x7d00006c);
//- }

RBX::HandleType ArcHandles::getHandleType() const 
{
	return HANDLE_ROTATE;
}

}

// Ours only (not in the 2016 file)
namespace RBX {
//- RBX::Axes ArcHandles::getAxes() const
//- {
//- STUB(0x7f00002b);
//- return RBX::Axes();
//- }
}
