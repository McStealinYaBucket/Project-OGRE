/* JointsService.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
#include "V8DataModel/JointsService.h"
#include "V8DataModel/PVInstance.h"
#include "V8DataModel/Workspace.h"
#include "decomp.h"
#include "V8Tree/Instance.h"
#include "decomp.h"
#include "V8World/Assembly.h"
#include "GfxBase/IAdornableCollector.h"
#include "V8World/Mechanism.h"


// Reflection descriptors, from the 2013 initializers
namespace RBX {
static Reflection::BoundFuncDesc<JointsService, void(boost::shared_ptr<RBX::Instance>)> func_setJoinAfterMoveInstance(&JointsService::setJoinAfterMoveInstance, "SetJoinAfterMoveInstance", "joinInstance", Security::None);
static Reflection::BoundFuncDesc<JointsService, void(boost::shared_ptr<RBX::Instance>)> func_setJoinAfterMoveTarget(&JointsService::setJoinAfterMoveTarget, "SetJoinAfterMoveTarget", "joinTarget", Security::None);
static Reflection::BoundFuncDesc<JointsService, void()> func_showPermissibleJoints(&JointsService::showPermissibleJoints, "ShowPermissibleJoints", Security::None);
static Reflection::BoundFuncDesc<JointsService, void()> func_createJoinAfterMoveJoints(&JointsService::createJoinAfterMoveJoints, "CreateJoinAfterMoveJoints", Security::None);
static Reflection::BoundFuncDesc<JointsService, void()> func_clearJoinAfterMoveJoints(&JointsService::clearJoinAfterMoveJoints, "ClearJoinAfterMoveJoints", Security::None);
}

















namespace RBX
{
    const char *const sJointsService = "JointsService";


/*
	JOINT LIFETIME

	//// CREATION /////
	1.	Joint created in world by joining two parts	// either on client or server)

		a.	Is there already a joint in World between these parts?
				.....
				... Destruction cycle on old joint see #3, #4 below
				.....
		a.	World-> notify AddJoint
		b.	JointService:	onEvent (AddJoint)
				JointInstance::JointInstance(Joint*)
				jointInstance->setParent(JointService)
				JointInstance::

	2.	Joint added by Replication	// On other side - either client or server

		a.	JointInstance created with (joint==NULL, tempPersistJoint != NULL)
		b.  Wait for P0, P1 to be valid, then createJoint();
			// P0, P1, coord - all NULL/Bad
			//
			//	wait until P0, P1, C0, C1, Type received
			// then->insert into world
			// onAncestorChanged with stuff missing



	//// DESTRUCTION
	3.	Joint is destroyed by world by unjoining two parts // either client or server
		a.	World-> notify destroyJoint
		b.	JointService::onDestroyEvent
				If JointInstance-> disassociateJoint (Joint* == NULL)
				Parent->NULL;
		XXX	Joint is laying around with joint == NULL, tempPersistJoint == NULL
	4.	Joint deleted by Replication
		a.	JointInstance - Parent is set to NULL
		b.	removeJoint() called
		c.	disassociateJoint();
		d.	world->destroyJoint
		XXX Joint is sitting around with joint and tempPersistJoint == NULL
	/////// SPURIOUS Events
	1.	Joint Deletion from REPLICATION without finding joint?
	2.	Joint Creation from REPLICATION with joint already in existence?
			-> setParent() with !tempPersistJoint and !Joint
	3.	Set Part or Coord properties for Joint already in World -> IGNORE
	4.	Set Coord properties not set when Set Part properties are already set -> WHOLE INSTANCE ATOMIC
	5.	Part destroyed in world->Joint should be destroyed prior to the part being destroyed
*/
// STUB: PLAYER 0x008004d0
// STUB: STUDIO 0x008ef6a0
JointsService::JointsService()
	:Service(true)
	,world(NULL)
{
	setName("JointsService");
	Instance::propArchivable.setValue(this, false);
}
// STUB: PLAYER 0x00800020
// STUB: STUDIO 0x008ef1f0
void JointsService::onServiceProvider(ServiceProvider* oldProvider, ServiceProvider* newProvider)
{
	autoJoinConnection.disconnect();
	autoDestroyConnection.disconnect();
	world = NULL;

	Super::onServiceProvider(oldProvider, newProvider);

	if (Workspace* workspace = ServiceProvider::find<Workspace>(newProvider))
	{
		world = workspace->getWorld();
		adornableCollector = workspace->getAdornableCollector();
		autoJoinConnection = world->autoJoinSignal.connect(boost::bind(&JointsService::onAutoJoin, this, _1));
		autoDestroyConnection = world->autoDestroySignal.connect(boost::bind(&JointsService::onAutoDestroy, this, _1));
	}
}
// STUB: PLAYER 0x007ff2c0
// STUB: STUDIO 0x008ee490
void JointsService::onDescendantRemoving(const shared_ptr<Instance>& instance)
{
	if (IAdornable* iR = dynamic_cast<IAdornable*>(instance.get())) {
		adornableCollector->onRenderableDescendantRemoving(iR);
	}
	Super::onDescendantRemoving(instance);
}
// STUB: PLAYER 0x007ff300
// STUB: STUDIO 0x008ee4d0
void JointsService::onDescendantAdded(Instance* instance)
{
	Super::onDescendantAdded(instance);
	if (IAdornable* iR = dynamic_cast<IAdornable*>(instance)) {
		adornableCollector->onRenderableDescendantAdded(iR);
	}
}
// If created by replication, then association will already exist
// joint was created in world -> create here
void JointsService::onPostInsertJoint(Joint* joint, Primitive* unGroundedPrim, std::vector<Primitive*>& combiRoots)
{
	STUB(0x7d0000cb);
}
void JointsService::onPostRemoveJoint(Joint* joint, std::vector<Primitive*>& prim0Roots, std::vector<Primitive*>& prim1Roots)
{
	STUB(0x7d0000ca);
}
void JointsService::onAutoJoin(Joint* joint)
{
	// Disabling ConcurrencyValidator:
	// onAutoDestroy might be called as a result of setParent(NULL), so concurrencyValidator will think there's threading issue 
	//WriteValidator validator(concurrencyValidator);
	RBXASSERT(joint);
	RBXASSERT(!joint->getJointOwner());

	boost::shared_ptr<JointInstance> ji;
	switch (joint->getJointType()) 
	{
		case Joint::SNAP_JOINT:		ji = Creatable<Instance>::create<Snap>(joint);		break;

		case Joint::WELD_JOINT:		ji = Creatable<Instance>::create<Weld>(joint);		break;

		case Joint::GLUE_JOINT:		ji = Creatable<Instance>::create<Glue>(joint);		break;

		case Joint::ROTATE_JOINT:	ji = Creatable<Instance>::create<Rotate>(joint);	break;

		case Joint::ROTATE_P_JOINT:	ji = Creatable<Instance>::create<RotateP>(joint);	break;

		case Joint::ROTATE_V_JOINT:	ji = Creatable<Instance>::create<RotateV>(joint);	break;

		default:	RBXASSERT(0);
	}
	ji->setParent(this);
}



// joint was destroyed in World-> destroy it here as well
void JointsService::onAutoDestroy(Joint* joint)
{
	// Disabling ConcurrencyValidator:
	// onAutoDestroy might be called as a result of setParent(NULL) below, so concurrencyValidator will think there's threading issue 
	//WriteValidator validator(concurrencyValidator);
	RBXASSERT(joint);

	IJointOwner* jointOwner = joint->getJointOwner();
	RBXASSERT(jointOwner);

	if (jointOwner)
	{
		static_cast<JointInstance*>(jointOwner)->setParent(NULL);
	}
}

// STUB: PLAYER 0x007ff540
// STUB: STUDIO 0x008ee710
void JointsService::setJoinAfterMoveInstance(shared_ptr<Instance> value)
{
    joinAfterMoveInstance = shared_dynamic_cast<PVInstance>(value);
}

// STUB: PLAYER 0x007ff610
// STUB: STUDIO 0x008ee7e0
void JointsService::setJoinAfterMoveTarget(shared_ptr<Instance> value)
{
    joinAfterMoveTarget = shared_dynamic_cast<PVInstance>(value);
}

// STUB: PLAYER 0x008002b0
// STUB: STUDIO 0x008ef480
void JointsService::showPermissibleJoints(void)
{
    Workspace* w = ServiceProvider::find<Workspace>(this);
    if (w)
    {
        manualJointHelper.setWorkspace(w);
        manualJointHelper.setDisplayPotentialJoints(true);

        if (joinAfterMoveInstance && joinAfterMoveTarget)
        {
            manualJointHelper.setPVInstanceToJoin(*(joinAfterMoveInstance.get()));
            manualJointHelper.setPVInstanceTarget(*(joinAfterMoveTarget.get()));
	        manualJointHelper.findPermissibleJointSurfacePairs();
        }
    }
}

// STUB: PLAYER 0x00800310
// STUB: STUDIO 0x008ef4e0
void JointsService::createJoinAfterMoveJoints(void)
{
    Workspace* w = ServiceProvider::find<Workspace>(this);
    if (w)
    {
        manualJointHelper.setWorkspace(w);
        manualJointHelper.setDisplayPotentialJoints(true);
        if(joinAfterMoveInstance)
        {
            manualJointHelper.setPVInstanceToJoin(*(joinAfterMoveInstance.get()));
            if(joinAfterMoveTarget)
                manualJointHelper.setPVInstanceTarget(*(joinAfterMoveTarget.get()));
            manualJointHelper.findPermissibleJointSurfacePairs();
            manualJointHelper.createJoints();
        }
        joinAfterMoveInstance.reset();
        manualJointHelper.clearAndDeleteJointSurfacePairs();
        manualJointHelper.clearSelectedPrimitives();
    }

}

// STUB: PLAYER 0x007ff700
// STUB: STUDIO 0x008ee8d0
void JointsService::clearJoinAfterMoveJoints(void)
{
    manualJointHelper.clearAndDeleteJointSurfacePairs();
    manualJointHelper.clearSelectedPrimitives();
}

}
