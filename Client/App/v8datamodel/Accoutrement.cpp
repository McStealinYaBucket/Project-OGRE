/* Accoutrement.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2013 ROBLOX Corporation, All Rights Reserved */
#include "stdafx.h"


#include "V8DataModel/Accoutrement.h"
#include "V8DataModel/JointInstance.h"
#include "V8DataModel/Workspace.h"
#include "V8DataModel/DataModel.h"
#include "FastLog.h"
LOGGROUP(TouchedSignal)
//- #include "V8DataModel/Attachment.h"
#include "Humanoid/Humanoid.h"
#include "Network/Players.h"
#include "Network/Player.h"
#include "Tool/DragUtilities.h"
#include "V8DataModel/Script.h"
#include "V8DataModel/Hat.h"
#include "decomp.h"

// Descriptors read from the 2013 initializers
namespace RBX {
static Reflection::PropDescriptor<Accoutrement, CoordinateFrame> prop_AttachmentPoint("AttachmentPoint", "Appearance", &Accoutrement::getAttachmentPoint, &Accoutrement::setAttachmentPoint, Reflection::PropertyDescriptor::STANDARD);
static Reflection::PropDescriptor<Accoutrement, Vector3> prop_AttachmentPos("AttachmentPos", "Appearance", &Accoutrement::getAttachmentPos, &Accoutrement::setAttachmentPos, Reflection::PropertyDescriptor::UI);
static Reflection::PropDescriptor<Accoutrement, Vector3> prop_AttachmentForward("AttachmentForward", "Appearance", &Accoutrement::getAttachmentForward, &Accoutrement::setAttachmentForward, Reflection::PropertyDescriptor::UI);
static Reflection::PropDescriptor<Accoutrement, Vector3> prop_AttachmentUp("AttachmentUp", "Appearance", &Accoutrement::getAttachmentUp, &Accoutrement::setAttachmentUp, Reflection::PropertyDescriptor::UI);
static Reflection::PropDescriptor<Accoutrement, Vector3> prop_AttachmentRight("AttachmentRight", "Appearance", &Accoutrement::getAttachmentRight, &Accoutrement::setAttachmentRight, Reflection::PropertyDescriptor::UI);
static Reflection::PropDescriptor<Accoutrement, int> prop_BackendAccoutrementState("BackendAccoutrementState", "Appearance", &Accoutrement::getBackendAccoutrementState, &Accoutrement::setBackendAccoutrementState, Reflection::PropertyDescriptor::REPLICATE_ONLY);
}
// Reflection descriptors, from the 2013 initializers
namespace RBX {
}
namespace RBX {
using namespace RBX::Network;
const char* const sAccoutrement = "Accoutrement";
const char* const  sHat = "Hat";
const char* const  sAccessory = "Accessory";
// STUB: PLAYER 0x00752480
// STUB: STUDIO 0x00891860
////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
//
// FRONTEND AND BACKEND
Accoutrement::Accoutrement() 
: DescribedCreatable<Accoutrement, Instance, sAccoutrement>()
, backendAccoutrementState(NOTHING)
, handleTouched(FLog::TouchedSignal)
{
	setName(sAccoutrement);
}
// STUB: PLAYER 0x007514b0
// STUB: STUDIO 0x008908d0
Accoutrement::~Accoutrement()
{
	RBXASSERT(!weld);
	RBXASSERT(!handleTouched.connected());
	RBXASSERT(!characterChildAdded.connected());
	RBXASSERT(!characterChildRemoved.connected());
}

void Accoutrement::onCameraNear(float distance) 
{
	for (size_t i = 0; i < numChildren(); i++) {
		if (CameraSubject* cameraSubject = queryTypedChild<CameraSubject>(i)) {
			cameraSubject->onCameraNear(distance);
		}
	}
}

void Accoutrement::render3dSelect(Adorn* adorn, SelectState selectState)
{
	for (size_t i = 0; i < this->numChildren(); ++i)
	{
		if (IAdornable* iRenderable = dynamic_cast<IAdornable*>(this->getChild(i))) 
		{
			iRenderable->render3dSelect(adorn, selectState);
		}
	}
}

void Accoutrement::dropAll(ModelInstance* character)
{
	Accoutrement::dropAllOthers(character, NULL);
}

void Accoutrement::dropAllOthers(ModelInstance *character, Accoutrement *exception)
{
	if (Workspace* workspace = Workspace::findWorkspace(character))
	{
		while (Accoutrement* acc = character->findFirstChildOfType<Accoutrement>())
		{
			if (acc != exception) acc->setParent(workspace);			// ok - should drop!  check it out
		}
	}
}

PartInstance* Accoutrement::getHandle()
{
	return const_cast<PartInstance*>(getHandleConst());
}

const PartInstance* Accoutrement::getHandleConst() const
{
	return Instance::fastDynamicCast<PartInstance>(findConstFirstChildByName("Handle"));
}



Attachment* Accoutrement::findFirstMatchingAttachment(Instance* model, const std::string& originalAttachmentName)
{
	STUB(0x7d000056);
	return 0;
}


CoordinateFrame Accoutrement::getLocation() 
{
	const PartInstance* handle = getHandleConst();

	return handle ? handle->getCoordinateFrame() : CoordinateFrame();
}


//////////////////////////////////////////////////////////////////////////////
//
// REPLICATION - Front and Back end


/*
						watch_touch	
	IN_CHARACTER			x
	IN_WORKSPACE			x	-> needs touch or parent already set to proceed
	HAS_HANDLE				x	
	NOTHING
*/
void Accoutrement::setBackendAccoutrementStateNoReplicate(int value)
{
	backendAccoutrementState = static_cast<AccoutrementState>(value);
}
void Accoutrement::setBackendAccoutrementState(int value)
{
	STUB(0x7d000055);
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
//
// BACKEND
// STUB: PLAYER 0x00752610
// STUB: STUDIO 0x008919f0
void Accoutrement::connectTouchEvent()
{
	PartInstance* handle = getHandle();
	if (handle)
	{
		handleTouched = handle->onDemandWrite()-> touchedSignal.connect(boost::bind(&Accoutrement::onEvent_HandleTouched, this, _1));
		FASTLOG3(FLog::TouchedSignal, "Connecting Accoutrement to touched signal, instance: %p, part: %p, part signal: %p", 
			this, handle, &(handle->onDemandRead()->touchedSignal));
	}
	else
	{
	//	RBXASSERT(0);					// only call if >= the HAS_HANDLE state
		handleTouched.disconnect();		// just to be safe
	}
}
void Accoutrement::connectAttachmentAdjustedEvent()
{
	STUB(0x7d000054);
}
// STUB: PLAYER 0x00752be0
// STUB: STUDIO 0x00891fc0
void Accoutrement::rebuildBackendState()
{
	AccoutrementState desiredState = computeDesiredState();
	const ServiceProvider* serviceProvider = ServiceProvider::findServiceProvider(this);
	RBXASSERT(serviceProvider);
	
	setDesiredState(desiredState, serviceProvider);
}
/*
	Backend:
						watch_touch	
	IN_CHARACTER			x
	IN_WORKSPACE			x	-> needs touch or parent already set to proceed
	HAS_HANDLE				x	
	NOTHING
*/
// STUB: PLAYER 0x00752740
// STUB: STUDIO 0x00891b20
Accoutrement::AccoutrementState Accoutrement::computeDesiredState()
{
	RBXASSERT(Network::Players::backendProcessing(this));

	PartInstance* handle = getHandle();
	if (!handle) {
		return NOTHING;
	}

	if (!Workspace::contextInWorkspace(this)) {
		return HAS_HANDLE;
	}

	return computeDesiredState(getParent());
}

Accoutrement::AccoutrementState Accoutrement::computeDesiredState(Instance *testParent)
{

	Humanoid* humanoid = Humanoid::modelIsCharacter(testParent);

	// Parent is not a character model, we are in the workspace
	if (!humanoid) {
		return IN_WORKSPACE;
	}
	// make sure we are not already wearing a hat
	/*if (testParent->findFirstChildOfType<Accoutrement>() != NULL)
	{
		return IN_WORKSPACE;
	}*/
	
	if (humanoid->getTorsoSlow() ) {
		return EQUIPPED;
	}

	return NOTHING;
}
// STUB: PLAYER 0x00753240
// STUB: STUDIO 0x008925f0
void Accoutrement::setDesiredState(AccoutrementState desiredState, const ServiceProvider* serviceProvider)
{
	RBXASSERT(Network::Players::backendProcessing(serviceProvider));

	if (desiredState > backendAccoutrementState)
	{
		switch (backendAccoutrementState)
		{
		case IN_CHARACTER:			upTo_Equipped();	break;
		case IN_WORKSPACE:			upTo_InCharacter(); break;
		case HAS_HANDLE:			upTo_InWorkspace();	break;
		case NOTHING:				upTo_HasHandle();	break;
		default:				RBXASSERT(0); 
		}
		setBackendAccoutrementState(static_cast<AccoutrementState>(backendAccoutrementState + 1));
	}
	else if (desiredState < backendAccoutrementState)
	{
		switch (backendAccoutrementState)
		{
		case EQUIPPED:				downFrom_Equipped();	break;
		case IN_CHARACTER:			downFrom_InCharacter(); break;
		case IN_WORKSPACE:			downFrom_InWorkspace();	break;
		case HAS_HANDLE:			downFrom_HasHandle();	break;
		default:				RBXASSERT(0);
		}
		setBackendAccoutrementState(static_cast<AccoutrementState>(backendAccoutrementState - 1));
	}
	if (desiredState != backendAccoutrementState)
	{
		setDesiredState(desiredState, serviceProvider);
	}
}
void Accoutrement::upTo_HasHandle()
{
	connectTouchEvent();
}
// FUNCTION: PLAYER 0x00750720
// FUNCTION: STUDIO 0x0088fb40
void Accoutrement::downFrom_HasHandle()
{
	handleTouched.disconnect();
}
// STUB: PLAYER 0x00752100
// STUB: STUDIO 0x008914e0
void Accoutrement::upTo_InWorkspace()
{
	RBXASSERT(ServiceProvider::findServiceProvider(this));
	RBXASSERT(Network::Players::backendProcessing(this));
}
void Accoutrement::downFrom_InWorkspace()
{
}
// STUB: PLAYER 0x00752fa0
// STUB: STUDIO 0x00892380
void Accoutrement::upTo_InCharacter()
{
	RBXASSERT(Humanoid::modelIsCharacter(getParent()));

	characterChildAdded = getParent()->onDemandWrite()->childAddedSignal.connect(boost::bind(&Accoutrement::onEvent_AddedBackend, this, _1));
	characterChildRemoved = getParent()->onDemandWrite()->childRemovedSignal.connect(boost::bind(&Accoutrement::onEvent_RemovedBackend, this, _1));
}

void Accoutrement::downFrom_InCharacter()
{
	characterChildAdded.disconnect();
	characterChildRemoved.disconnect();
}

void Accoutrement::UnequipThis(shared_ptr<Instance> instance)
{
	// if this is an accoutrement that is equipped, unequip
	Accoutrement *a = Instance::fastDynamicCast<Accoutrement>(instance.get());
	if (!a) return;
	if (a->backendAccoutrementState == EQUIPPED)
	{
		a->setDesiredState(IN_WORKSPACE, ServiceProvider::findServiceProvider(a));
	}
}

// TODO: This code is the nearly the same as Tool::upTo_Equipped.  That's evil!
// FUNCTION: PLAYER 0x007527e0
// FUNCTION: STUDIO 0x00891bc0
void Accoutrement::upTo_Equipped()
{
	// Unequip other hats
	/*
	Instance *i = dynamic_cast<Instance *>(getParent());
	RBXASSERT(i);
	if (i->getChildren())
		std::for_each(
			i->getChildren()->begin(),
			i->getChildren()->end(),
			boost::bind(&Accoutrement::UnequipThis, _1)
			);
	*/

	// Disconnect listening for touches
	handleTouched.disconnect();

	// Unjoin tool from other parts if any remaining joints
	PartArray parts;
	PartInstance::findParts(this, parts);
	DragUtilities::unJoinFromOutsiders(parts);

	Humanoid* humanoid = Humanoid::modelIsCharacter(getParent());
	if (!humanoid)
		return;

	{
		PartInstance* head = humanoid->getHeadSlow();
		if (!head)
			return;

		PartInstance* handle = getHandle();
		if (handle) 
		{
			handle->setCanCollide(false);
			buildWeld(head, handle, humanoid->getTopOfHead(), attachmentPoint, "HeadWeld");
		}
	}
}


// STUB: STUDIO 0x00891d30
void Accoutrement::downFrom_Equipped()
{
	ModelInstance* character = NULL;
	if (weld)
	{
		if (PartInstance* arm = weld->getPart0())
			character = Instance::fastDynamicCast<ModelInstance>(arm->getParent());
		weld->setParent(NULL);
		weld.reset();
	}

	PartInstance* handle = getHandle();
	if (handle)
	{
		handle->setCanCollide(true);
		if (character && Humanoid::modelIsCharacter(character))
		{
			const CoordinateFrame location = character->getLocation();
			Vector3 position = location.translation;
			position.y += 4.0f;
			position += location.lookVector() * 8.0f;
			handle->setTranslationUi(position);
			handle->setRotationalVelocity(Vector3(1.0f, 1.0f, 1.0f));
		}
	}

	// 2013 also calls a slot of the member at +0x84 with 999.0f here (not decompiled).
	connectTouchEvent();
}


//////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////
//
// Backend stuff - events



























// Used for both the tool and the torso
//
// Character: RightArm, Tool
// Torso: Shoulder?
//
// STUB: PLAYER 0x00752c90
// STUB: STUDIO 0x00892070
void Accoutrement::onEvent_AddedBackend(shared_ptr<Instance> child)
{
	if (child.get() != this)	// tool parent changed is handled in ancestor stuff, because this might not be hooked up
	{
		RBXASSERT(ServiceProvider::findServiceProvider(this));
		RBXASSERT(Network::Players::backendProcessing(this));
		rebuildBackendState();
	}
}
// STUB: PLAYER 0x00752db0
// STUB: STUDIO 0x00892190
void Accoutrement::onEvent_RemovedBackend(shared_ptr<Instance> child) {
	if (child.get() != this)	// tool parent changed is handled in ancestor stuff, because this might not be hooked up
	{
		RBXASSERT(ServiceProvider::findServiceProvider(this));
		RBXASSERT(Network::Players::backendProcessing(this));

		if (child.get() == weld.get())
		{
			RBXASSERT(backendAccoutrementState >= EQUIPPED);
			setDesiredState(NOTHING, ServiceProvider::findServiceProvider(this));	// force down, nuke the weld
		}
		rebuildBackendState();
	}
}


// FUNCTION: PLAYER 0x00752f30
// FUNCTION: STUDIO 0x00892310
void Accoutrement::onChildAdded(Instance* child)
{
	if (ServiceProvider::findServiceProvider(this) && Network::Players::backendProcessing(this))
	{
		rebuildBackendState();
	}
}
void Accoutrement::onChildRemoved(Instance* child)
{
	if (ServiceProvider::findServiceProvider(this) && Network::Players::backendProcessing(this))
	{
		rebuildBackendState();
	}
}
// This is a backend event
// STUB: PLAYER 0x00752360
// STUB: STUDIO 0x00891740
void Accoutrement::onEvent_HandleTouched(shared_ptr<Instance> other)
{
	RBXASSERT(Network::Players::backendProcessing(this));
	if ((backendAccoutrementState == IN_WORKSPACE) && other)
	{
		Instance* touchingCharacter = other->getParent();
		if (computeDesiredState(touchingCharacter) == EQUIPPED)
		{
			if (touchingCharacter->findFirstChildOfType<Accoutrement>() == NULL)
			{
				setParent(touchingCharacter);
			}
			//RBXASSERT(backendAccoutrementState == EQUIPPED);
		}
	}
}
void Accoutrement::onEvent_AttachmentAdjusted(const RBX::Reflection::PropertyDescriptor* propertyDescriptor)
{
	STUB(0x7d000052);
}
// FUNCTION: PLAYER 0x00753420
// FUNCTION: STUDIO 0x008927d0
void Accoutrement::onAncestorChanged(const AncestorChanged& event)
{
	const ServiceProvider* oldProvider = ServiceProvider::findServiceProvider(event.oldParent);
	const ServiceProvider* newProvider = ServiceProvider::findServiceProvider(event.newParent);
	if (oldProvider)
	{
		if (Network::Players::backendProcessing(oldProvider))
		{
			setDesiredState(NOTHING, oldProvider);
		}
		else
		{
			setBackendAccoutrementStateNoReplicate(NOTHING);
		}
	}
	Super::onAncestorChanged(event);
	if (newProvider)
	{
		if (Network::Players::backendProcessing(newProvider))
		{
			rebuildBackendState();
		}
	}
}
void Accoutrement::updateWeld()
{
	STUB(0x7d000051);
}
// STUB: PLAYER 0x00750910
// STUB: STUDIO 0x0088fd50
void Accoutrement::setAttachmentPoint(const CoordinateFrame& value)
{
	if (value != attachmentPoint)
	{
		attachmentPoint = value;
		{
			if (weld != NULL)
			{
				RBXASSERT(Network::Players::backendProcessing(this));
				weld->setC1(attachmentPoint);
			}
		}
	}
}

// Auxillary UI props
const Vector3 Accoutrement::getAttachmentPos() const
{
	return attachmentPoint.translation;
}

const Vector3 Accoutrement::getAttachmentForward() const
{
	return attachmentPoint.lookVector();
}

const Vector3 Accoutrement::getAttachmentUp() const
{
	return attachmentPoint.upVector();
}

const Vector3 Accoutrement::getAttachmentRight() const
{
	return attachmentPoint.rightVector();
}

void Accoutrement::setAttachmentPos(const Vector3& v)
{
	setAttachmentPoint(CoordinateFrame(attachmentPoint.rotation, v));
}

void Accoutrement::setAttachmentForward(const Vector3& v)
{
	CoordinateFrame c(attachmentPoint);

	//Vector3 oldX = c.rightVector();
	Vector3 oldY = c.upVector();

	Vector3 z = -Math::safeDirection(v);

	Vector3 x = oldY.cross(z);
	x.unitize();

	Vector3 y = z.cross(x);
	y.unitize();

	c.rotation.setColumn(0, x);
	c.rotation.setColumn(1, y);
    c.rotation.setColumn(2, z);

	setAttachmentPoint(c);
}

void Accoutrement::setAttachmentUp(const Vector3& v)
{
	CoordinateFrame c(attachmentPoint);

	Vector3 oldX = c.rightVector();
	//Vector3 oldZ = -c.lookVector();

	Vector3 y = Math::safeDirection(v);

	Vector3 z = oldX.cross(y);
	z.unitize();

	Vector3 x = y.cross(z);
	x.unitize();

	c.rotation.setColumn(0, x);
	c.rotation.setColumn(1, y);
    c.rotation.setColumn(2, z);

	setAttachmentPoint(c);
}

void Accoutrement::setAttachmentRight(const Vector3& v)
{
	CoordinateFrame c(attachmentPoint);

	Vector3 oldY = c.upVector();
	//Vector3 oldZ = -c.lookVector();

	Vector3 x = Math::safeDirection(v);

	Vector3 z = x.cross(oldY);
	z.unitize();

	Vector3 y = z.cross(x);
	y.unitize();

	c.rotation.setColumn(0, x);
	c.rotation.setColumn(1, y);
    c.rotation.setColumn(2, z);

	setAttachmentPoint(c);
}

// STUB: PLAYER 0x00753520
// STUB: STUDIO 0x008928d0
Hat::Hat() 
: DescribedCreatable<Hat, Accoutrement, sHat>()
{
	setName(sHat);
}

Accessory::Accessory() 
: DescribedCreatable<Accessory, Accoutrement, sAccessory>()
{
	setName(sAccessory);
}

} // namespace
