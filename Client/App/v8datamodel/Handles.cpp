/* Handles.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2009 ROBLOX Corporation, All Rights Reserved */
#include "stdafx.h"

#include "V8DataModel/Handles.h"
#include "V8World/Primitive.h"
#include "V8DataModel/Workspace.h"
#include "V8DataModel/PartInstance.h"
#include "V8DataModel/MouseCommand.h"
#include "Network/Players.h"
#include "AppDraw/DrawAdorn.h"
#include "Util/HitTest.h"
#include "decomp.h"
#include "Util/Faces.h"
#include "decomp.h"


// Reflection descriptors, from the 2013 initializers
namespace RBX {
static Reflection::EnumPropDescriptor<Handles, RBX::Handles::VisualStyle> prop_Style("Style", "Appearance", &Handles::getVisualStyle, &Handles::setVisualStyle);
static Reflection::PropDescriptor<Handles, RBX::Faces> prop_Faces("Faces", "Data", &Handles::getFaces, &Handles::setFaces);
static Reflection::RemoteEventDesc<Handles, void (RBX::NormalId)> event_MouseEnter(&Handles::mouseEnterSignal, "MouseEnter", "face", Security::None, Reflection::RemoteEventCommon::SCRIPTING, Reflection::RemoteEventCommon::CLIENT_SERVER);
static Reflection::RemoteEventDesc<Handles, void (RBX::NormalId)> event_MouseLeave(&Handles::mouseLeaveSignal, "MouseLeave", "face", Security::None, Reflection::RemoteEventCommon::SCRIPTING, Reflection::RemoteEventCommon::CLIENT_SERVER);
static Reflection::RemoteEventDesc<Handles, void (RBX::NormalId, float)> event_MouseDrag(&Handles::mouseDragSignal, "MouseDrag", "face", "distance", Security::None, Reflection::RemoteEventCommon::SCRIPTING, Reflection::RemoteEventCommon::CLIENT_SERVER);
static Reflection::RemoteEventDesc<Handles, void (RBX::NormalId)> event_MouseButton1Down(&Handles::mouseButton1DownSignal, "MouseButton1Down", "face", Security::None, Reflection::RemoteEventCommon::SCRIPTING, Reflection::RemoteEventCommon::CLIENT_SERVER);
static Reflection::RemoteEventDesc<Handles, void (RBX::NormalId)> event_MouseButton1Up(&Handles::mouseButton1UpSignal, "MouseButton1Up", "face", Security::None, Reflection::RemoteEventCommon::SCRIPTING, Reflection::RemoteEventCommon::CLIENT_SERVER);
//- static Reflection::BoundProp<int> prop_MouseEnterConnectionCount("MouseEnterConnectionCount", "EventReplicator", &Handles::mouseEnterConnectionCount, Reflection::PropertyDescriptor::REPLICATE_ONLY);
//- static Reflection::BoundProp<int> prop_MouseLeaveConnectionCount("MouseLeaveConnectionCount", "EventReplicator", &Handles::mouseLeaveConnectionCount, Reflection::PropertyDescriptor::REPLICATE_ONLY);
//- static Reflection::BoundProp<int> prop_MouseDragConnectionCount("MouseDragConnectionCount", "EventReplicator", &Handles::mouseDragConnectionCount, Reflection::PropertyDescriptor::REPLICATE_ONLY);
//- static Reflection::BoundProp<int> prop_MouseButton1DownConnectionCount("MouseButton1DownConnectionCount", "EventReplicator", &Handles::mouseButton1DownConnectionCount, Reflection::PropertyDescriptor::REPLICATE_ONLY);
//- static Reflection::BoundProp<int> prop_MouseButton1UpConnectionCount("MouseButton1UpConnectionCount", "EventReplicator", &Handles::mouseButton1UpConnectionCount, Reflection::PropertyDescriptor::REPLICATE_ONLY);
}

namespace RBX {

const char* const sHandles = "Handles";



IMPLEMENT_EVENT_REPLICATOR(Handles,event_MouseEnter,		"MouseEnter",		MouseEnter);
IMPLEMENT_EVENT_REPLICATOR(Handles,event_MouseLeave,		"MouseLeave",		MouseLeave);
IMPLEMENT_EVENT_REPLICATOR(Handles,event_MouseDrag,			"MouseDrag",		MouseDrag);
IMPLEMENT_EVENT_REPLICATOR(Handles,event_MouseButton1Down,	"MouseButton1Down",	MouseButton1Down);
IMPLEMENT_EVENT_REPLICATOR(Handles,event_MouseButton1Up,	"MouseButton1Up",	MouseButton1Up);


// FUNCTION: PLAYER 0x0092b890
// FUNCTION: STUDIO 0x00953a70
Handles::Handles()
	: DescribedCreatable<Handles, HandlesBase, sHandles>("Handles")
	, faces(NORM_ALL_MASK)
	, visualStyle(RESIZE_HANDLES)
	, CONSTRUCT_EVENT_REPLICATOR(Handles,Handles::mouseEnterSignal,		  event_MouseEnter,			MouseEnter)
	, CONSTRUCT_EVENT_REPLICATOR(Handles,Handles::mouseLeaveSignal,		  event_MouseLeave,			MouseLeave)
	, CONSTRUCT_EVENT_REPLICATOR(Handles,Handles::mouseDragSignal,		  event_MouseDrag,			MouseDrag)
	, CONSTRUCT_EVENT_REPLICATOR(Handles,Handles::mouseButton1DownSignal, event_MouseButton1Down,	MouseButton1Down)
	, CONSTRUCT_EVENT_REPLICATOR(Handles,Handles::mouseButton1UpSignal,   event_MouseButton1Up,		MouseButton1Up)
{
	CONNECT_EVENT_REPLICATOR(MouseEnter);
	CONNECT_EVENT_REPLICATOR(MouseLeave);
	CONNECT_EVENT_REPLICATOR(MouseDrag);
	CONNECT_EVENT_REPLICATOR(MouseButton1Down);
	CONNECT_EVENT_REPLICATOR(MouseButton1Up);
}


// FUNCTION: PLAYER 0x00927ac0
// FUNCTION: STUDIO 0x0094fdc0
void Handles::setFaces(Faces value)
{
	if(faces != value){
		faces = value;
		raisePropertyChanged(prop_Faces);
	}
}
// FUNCTION: PLAYER 0x00929cf0
// FUNCTION: STUDIO 0x00951fa0
void Handles::setServerGuiObject()
{
	Super::setServerGuiObject();

	//Since we are running the server, we need to be watching for local listeners
	eventReplicatorMouseEnter.setListenerMode(!mouseEnterSignal.empty());
	eventReplicatorMouseLeave.setListenerMode(!mouseLeaveSignal.empty());
	eventReplicatorMouseDrag.setListenerMode(!mouseDragSignal.empty());
	eventReplicatorMouseButton1Down	.setListenerMode(!mouseButton1DownSignal.empty());
	eventReplicatorMouseButton1Up.setListenerMode(!mouseButton1UpSignal.empty());
}


void Handles::onPropertyChanged(const Reflection::PropertyDescriptor& descriptor)
{
	Super::onPropertyChanged(descriptor);

	eventReplicatorMouseEnter.onPropertyChanged(descriptor);
	eventReplicatorMouseLeave.onPropertyChanged(descriptor);
	eventReplicatorMouseDrag.onPropertyChanged(descriptor);
	eventReplicatorMouseButton1Down.onPropertyChanged(descriptor);
	eventReplicatorMouseButton1Up.onPropertyChanged(descriptor);
}

//- GuiResponse Handles::process(const UIEvent& uiEvent)
//- {
//- STUB(0x7d0000aa);
//- }

// FUNCTION: PLAYER 0x00927ae0
// FUNCTION: STUDIO 0x0094fde0
RBX::HandleType Handles::getHandleType() const 
{
	switch(visualStyle){
		case RESIZE_HANDLES:	return HANDLE_RESIZE;
		case MOVEMENT_HANDLES:	return HANDLE_MOVE;
		case ARC_HANDLES:		return HANDLE_ROTATE;
		case VELOCITY_HANDLES:	return HANDLE_VELOCITY;
		default:
			return HANDLE_RESIZE;
	}
}

// FUNCTION: PLAYER 0x00927b20
// FUNCTION: STUDIO 0x0094fe20
void Handles::setVisualStyle(RBX::Handles::VisualStyle value)
{
	if(visualStyle != value){
		visualStyle = value;
		raisePropertyChanged(prop_Style);
	}
}

}

// Ours only (not in the 2016 file)
namespace RBX {
// STUB: PLAYER 0x00927aa0
// FUNCTION: STUDIO 0x0094fda0
//- RBX::Handles::VisualStyle Handles::getVisualStyle() const
//- {
//- STUB(0x7d0000a9);
//- }

// STUB: PLAYER 0x00927ab0
// STUB: STUDIO 0x0094fdb0
//- RBX::Faces Handles::getFaces() const
//- {
//- STUB(0x94fdb0);
//- return RBX::Faces();
//- }
}
