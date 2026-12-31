/* Workspace.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
#include "decomp.h"
#include "V8DataModel/Workspace.h"
#include "V8DataModel/Camera.h"
#include "V8DataModel/MegaCluster.h"
#include "V8DataModel/CoreGuiService.h"
#include "V8DataModel/ImageLabel.h"
#include "V8DataModel/RunService.h"
#include "util/FeatherweightDict.h"
#include "V8DataModel/GameBasicSettings.h"
#include "Network/NetworkOwner.h"
#include "V8DataModel/PhysicsSettings.h"
#include "Network/Players.h"
#include "FastLog.h"
LOGGROUP(AdornRenderStats)
LOGGROUP(MouseCommand)
LOGGROUP(UserInputProfile)
#include "FastLog.h"
LOGGROUP(GuiTargetLifetime)
LOGGROUP(MegaClusterInit)
#include "V8DataModel/BaseScript.h"
#include "V8DataModel/LocalScript.h"
#include "V8DataModel/StatsService.h"
#include "rbx/TaskScheduler.Job.h"
#include "V8DataModel/PlayerGui.h"
#include "V8DataModel/UserInputService.h"
#include "Util/NavKeys.h"
#include "Tool/NullTool.h"
#include "V8DataModel/Accoutrement.h"
#include "V8DataModel/ToolsSurface.h"
#include "GfxBase/IAdornableCollector.h"
#include "Util/UserInputBase.h"
#include "V8DataModel/UserController.h"
#include "V8DataModel/GeometryService.h"
#include "V8DataModel/Mouse.h"
#include "Network/Player.h"
#include "V8DataModel/PluginManager.h"
#include "V8DataModel/PluginMouse.h"
#include "V8World/World.h"
#include "Util/FastFlags.h"
#include "V8DataModel/DataModel.h"
#include "V8Kernel/Kernel.h"
#include <boost/lexical_cast.hpp>
#include "Util/ContentId.h"
#include "Util/Region3.h"
#include "V8Tree/Instance.h"
#include "decomp.h"


// Reflection descriptors, from the 2013 initializers
namespace RBX {
static const Reflection::PropDescriptor<Workspace, double> prop_DistributedGameTime("DistributedGameTime", category_Data, &Workspace::getDistributedGameTime, &Workspace::setDistributedGameTime, Reflection::PropertyDescriptor::STANDARD_NO_REPLICATE);
static Reflection::RefPropDescriptor<Workspace, Camera> prop_CurrentCamera(
	"CurrentCamera", category_Data, &Workspace::getCamera, &Workspace::setCurrentCamera);
static Reflection::BoundFuncDesc<Workspace, boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const>(RBX::ContentId)> func_InsertContent(&Workspace::insertContent, "InsertContent", "url", Security::LocalUser);
static Reflection::BoundFuncDesc<Workspace, void(boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const>)> workspace_makeJoints(&Workspace::makeJoints, "MakeJoints", "objects", Security::LocalUser);
static Reflection::BoundFuncDesc<Workspace, void(boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const>)> workspace_breakJoints(&Workspace::breakJoints, "BreakJoints", "objects", Security::LocalUser);
static Reflection::BoundFuncDesc<Workspace, boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const>(RBX::Region3, boost::shared_ptr<RBX::Instance>, int)> workspace_FindParts(&Workspace::findPartsInRegion3, "FindPartsInRegion3", "region", "ignoreDescendentsInstance", boost::shared_ptr<RBX::Instance>(), "maxParts", 20, Security::None);
static Reflection::BoundFuncDesc<Workspace, boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const>(RBX::Region3, boost::shared_ptr<RBX::Instance>, int)> workspace_dep_FindParts(&Workspace::findPartsInRegion3_2013, "findPartsInRegion3", "region", "ignoreDescendentsInstance", boost::shared_ptr<RBX::Instance>(), "maxParts", 20, Security::None, Reflection::Descriptor::Attributes::deprecated(workspace_FindParts));
static Reflection::BoundFuncDesc<Workspace, bool(RBX::Region3, boost::shared_ptr<RBX::Instance>)> workspace_RegionEmpty(&Workspace::isRegion3Empty, "IsRegion3Empty", "region", "ignoreDescendentsInstance", boost::shared_ptr<RBX::Instance>(), Security::None);
static Reflection::BoundFuncDesc<Workspace, boost::shared_ptr<const RBX::Reflection::Tuple>(RBX::RbxRay, boost::shared_ptr<RBX::Instance>, bool)> func_FindPartOnRay(&Workspace::findPartOnRay, "FindPartOnRay", "ray", "ignoreDescendentsInstance", boost::shared_ptr<RBX::Instance>(), "terrainCellsAreCubes", false, Security::None);
static Reflection::BoundFuncDesc<Workspace, boost::shared_ptr<const RBX::Reflection::Tuple>(RBX::RbxRay, boost::shared_ptr<RBX::Instance>, bool)> func_findPartOnRay(&Workspace::findPartOnRay_2013, "findPartOnRay", "ray", "ignoreDescendentsInstance", boost::shared_ptr<RBX::Instance>(), "terrainCellsAreCubes", false, Security::None, Reflection::Descriptor::Attributes::deprecated(func_FindPartOnRay));
static Reflection::BoundFuncDesc<Workspace, boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const>(RBX::Region3, boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const>, int)> workspace_FindParts2(&Workspace::findPartsInRegion3WithIgnoreList, "FindPartsInRegion3WithIgnoreList", "region", "ignoreDescendentsTable", "maxParts", 20, Security::None);
static Reflection::BoundFuncDesc<Workspace, bool(RBX::Region3, boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const>)> workspace_RegionEmpty2(&Workspace::isRegion3EmptyWithIgnoreList, "IsRegion3EmptyWithIgnoreList", "region", "ignoreDescendentsTable", Security::None);
static Reflection::BoundFuncDesc<Workspace, boost::shared_ptr<const RBX::Reflection::Tuple>(RBX::RbxRay, boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const>, bool)> func_FindPartOnRayWithIgnoreList(&Workspace::findPartOnRayWithIgnoreList, "FindPartOnRayWithIgnoreList", "ray", "ignoreDescendentsTable", "terrainCellsAreCubes", false, Security::None);
static Reflection::RefPropDescriptor<Workspace, RBX::Instance> workspace_Terrain("Terrain", "Behavior", &Workspace::getTerrain, NULL, Reflection::PropertyDescriptor::UI);
static Reflection::BoundFuncDesc<Workspace, void(bool)> workspace_SetThrottleEnabled(&Workspace::doNothing, "SetPhysicsThrottleEnabled", "value", Security::LocalUser);
static Reflection::BoundFuncDesc<Workspace, void()> workspace_zoomToExtents(&Workspace::zoomToExtents, "ZoomToExtents", Security::LocalUser);
static Reflection::BoundFuncDesc<Workspace, double()> func_GetRealPhysicsFPS(&Workspace::getRealPhysicsFPS, "GetRealPhysicsFPS", Security::None);
static Reflection::BoundFuncDesc<Workspace, int()> func_GetPhysicsThrottling(&Workspace::getPhysicsThrottling, "GetPhysicsThrottling", Security::None);
static Reflection::BoundFuncDesc<Workspace, int()> func_GetNumAwakeParts(&Workspace::getNumAwakeParts, "GetNumAwakeParts", Security::None);
}












namespace RBX {
namespace Reflection {
}
//- #endif
bool Workspace::showWorldCoordinateFrame = false;
bool Workspace::showHashGrid = false;
bool Workspace::showEPhysicsOwners = false;
bool Workspace::showEPhysicsRegions = false;
bool Workspace::showStreamedRegions = false;
bool Workspace::showPartMovementPath = false;
bool Workspace::showActiveAnimationAsset = false;
float Workspace::gridSizeModifier = 4.0f;
const char* const sWorkspace = "Workspace";
// static			
bool Workspace::serverIsPresent(const Instance* context)				// shortcut for RBX::Network::Players::serverIsPresent
{
	return Network::Players::serverIsPresent(context);
}
// static
bool Workspace::clientIsPresent(const Instance* context)				// shortcut for RBX::Network::Players::clientIsPresent
{
	return Network::Players::clientIsPresent(context);
}
const Workspace* Workspace::findConstWorkspace(const Instance* context)
{
	return ServiceProvider::find<Workspace>(context);
}
Workspace* Workspace::findWorkspace(Instance* context)
{
	return ServiceProvider::find<Workspace>(context);
}
// FUNCTION: PLAYER 0x00715680
// FUNCTION: STUDIO 0x00832390
Instance* Workspace::findTopInstance(Instance* context)		// finds the top level Instance in the workspace (right below the workspace)
{
	RBXASSERT(getWorldIfInWorkspace(context));
	Workspace* workspace = Workspace::getWorkspaceIfInWorkspace(context);
	RBXASSERT(workspace);
	RBXASSERT(workspace != context);

	while (context->getParent() != workspace)
	{
		context = context->getParent();
	}

	return context;
}

Workspace* Workspace::getWorkspaceIfInWorkspace(Instance* context)
{
	if (Workspace* workspace = findWorkspace(context)) {
		if ((context == workspace) || context->isDescendantOf(workspace))
		{
			return workspace;
		}
	}
	return NULL;
}

// returns getWorld if context is within the RootInstance
World* Workspace::getWorldIfInWorkspace(Instance* context)
{
	if (Workspace* workspace = getWorkspaceIfInWorkspace(context))
	{
		return workspace->getWorld();
	}
	else
	{
		return NULL;
	}
}
ContactManager* Workspace::getContactManagerIfInWorkspace(Instance* context)
{
	if (World* world = getWorldIfInWorkspace(context)) {
		return world->getContactManager();
	}
	return NULL;
}
// FUNCTION: PLAYER 0x00712390
// FUNCTION: STUDIO 0x0082f1e0
bool Workspace::contextInWorkspace(const Instance* context)
{
	const Workspace* workspace = findConstWorkspace(context);
	RBXASSERT(!workspace || (workspace != context));
	return (workspace && context->isDescendantOf(workspace));
}


// STUB: PLAYER 0x00718e10
// STUB: STUDIO 0x008357b0
// single ignore instance overloads for region/ray queries

// table of ignore instances overloads for region/ray queries


// Removed - set through debugSettings
	
// Repressed zoomToExtents to see if anyone is calling it...

//static Reflection::BoundFuncDesc<Workspace, void()> workspace_setNullMouseCommand(&Workspace::setNullMouseCommand, "SetNullMouseCommand", Security::LocalUser);

// Metrics



// STUB: STUDIO 0x008357b0
Workspace::Workspace(IDataState* dataState)
	: Service(true)
	, VerbContainer(NULL)
	, adornableCollector(new IAdornableCollector())
	, lastComputedWorldExtents(Vector3::zero(), Vector3::zero())
	, lastComputedWorldExtentsTime(-std::numeric_limits<double>::max())
	, dataState(dataState)
	, arrowCameraControls(false)
	, flySteps(0)
	, firstPersonCam(false)
	, inRightMousePan(false)
	, leftMouseDown(false)
	, show3DGrid(false)
	, showAxisWidget(false)
	, utilityCamera(Creatable<Instance>::create<Camera>())
	, distributedGameTime(0.0)
	, statsSyncHttpGetTime(0.0)
	, statsXMLLoadTime(0.0)
	, statsJoinAllTime(0.0)
	, networkStreamingEnabled(false)
	, renderingDistance(10000.0f)
	, profileDataModelStep(new Profiling::CodeProfiler("DataModel Step"))
	, profileWorkspaceStep(new Profiling::CodeProfiler("Workspace Step"))
	, profileWorkspaceAssemble(new Profiling::CodeProfiler("Workspace Assemble"))
	, unk268(NULL)
{
	RBXASSERT(dataState!=NULL);
	setName("Workspace");
	FASTLOG2(FLog::GuiTargetLifetime, "Workspace created: %p, GuiTarget pointer: %p", this, static_cast<GuiTarget*>(this));
}

// STUB: PLAYER 0x00711860
// STUB: STUDIO 0x0082e710
Workspace::~Workspace()
{
	FASTLOG2(FLog::GuiTargetLifetime, "Workspace destroyed: %p, GuiTarget pointer: %p", this, static_cast<GuiTarget*>(this));
}

// we template this to avoid heavy code duplication, but still keep the functions fast (IgnoreType is currently either Instance or Instances)
template<class IgnoreType>
shared_ptr<const Reflection::Tuple> Workspace::getRayHit(RbxRay ray, shared_ptr<IgnoreType> ignoreInstance, bool terrainCellsAreCubes, bool ignoreWaterCells)
{
	shared_ptr<Reflection::Tuple> result(new Reflection::Tuple());
	if (GeometryService* geometryService = ServiceProvider::create<GeometryService>(this))
	{
		shared_ptr<PartInstance> found;
        Vector3 surfaceNormal;
        PartMaterial surfaceMaterial = AIR_MATERIAL;
		Vector3 point = geometryService->getHitLocationPartFilterDescendents(ignoreInstance.get(), ray, found, surfaceNormal, surfaceMaterial, terrainCellsAreCubes, ignoreWaterCells);
		result->values.push_back(shared_static_cast<Instance>(found));
		result->values.push_back(point);
	}
	return result;
}

bool Workspace::isRegion3Empty(Region3 region, shared_ptr<Instance> ignoreDescendent)
{
	shared_ptr<Instances> newInstances(new Instances());
	if (ignoreDescendent) newInstances->push_back(ignoreDescendent);
	return isRegion3Empty(region, newInstances);
}
bool Workspace::isRegion3Empty(Region3 region, shared_ptr<const Instances> ignoreDescendents)
{
	// check to see if we're blocked by a part
	shared_ptr<const Instances> blockingParts = findPartsInRegion3(region, ignoreDescendents, 1);
	if (!blockingParts.get()->empty()) return false;

	// check to see if we're blocked by terrain
	return (!getWorld()->getContactManager()->terrainCellsInRegion3(region));
}

void Workspace::joinToOutsiders(shared_ptr<const Instances> items, AdvArrowToolBase::JointCreationMode joinType)
{
	if (joinType == AdvArrowToolBase::NO_JOIN)
		return;

	PartArray partArray;
	DragUtilities::instancesToParts(*items, partArray);
	DragUtilities::joinToOutsiders(partArray);

	if (joinType == AdvArrowToolBase::WELD_ALL)
	{
		ManualJointHelper jointHelper;

		jointHelper.setSelectedPrimitives(*items);
		jointHelper.setWorkspace(this);
		jointHelper.findPermissibleJointSurfacePairs();
		jointHelper.createJoints();
	}
}

void Workspace::unjoinFromOutsiders(shared_ptr<const Instances> items)
{
	PartArray partArray;
	DragUtilities::instancesToParts(*items, partArray);
	DragUtilities::unJoinFromOutsiders(partArray);
}

shared_ptr<const Instances> Workspace::findPartsInRegion3(Region3 region, shared_ptr<Instance> ignoreDescendent, int maxCount)
{
	shared_ptr<Instances> newInstances(new Instances());
	if (ignoreDescendent) newInstances->push_back(ignoreDescendent);
	return findPartsInRegion3(region, newInstances, maxCount);
}

shared_ptr<const Instances> Workspace::findPartsInRegion3(Region3 region, shared_ptr<const Instances> ignoreDescendents, int maxCount)
{
	static const float volumeLimit = 100000.0f;
	Extents extents(region.minPos(),region.maxPos());
	if(extents.volume() > volumeLimit){
		StandardOut::singleton()->printf(MESSAGE_WARNING, "Volume between min and max exceeds limit of %f", volumeLimit);
	}

	maxCount = std::min(maxCount, 100);

	if(GeometryService* geometryService = ServiceProvider::create<GeometryService>(this)){
		G3D::Array<PartInstance*> found;
		geometryService->getPartsTouchingExtentsWithIgnore(extents, ignoreDescendents.get(), maxCount, found);

		shared_ptr<Instances> result(new Instances());
		for (int i = 0; i < found.size(); ++i) {
			result->push_back(shared_from(found[i]));
		}
		return result;
	}
	return shared_ptr<const Instances>();
}

// FUNCTION: PLAYER 0x0070d610
// FUNCTION: STUDIO 0x0082abc0
Extents Workspace::computeExtentsWorldFast()
{
	// recompute extents if last computed is over 2 seconds old, otherwise just return last computed value
	if (lastComputedWorldExtentsTime == 0 ||
		distributedGameTime - lastComputedWorldExtentsTime > 2.0f)
	{
		lastComputedWorldExtents = RootInstance::computeExtentsWorld();
		lastComputedWorldExtentsTime = distributedGameTime;
	}

	return lastComputedWorldExtents;
}

void Workspace::setDistributedGameTime(double value)
{
	STUB(0x7d000184);
}

void Workspace::setDistributedGameTimeNoTransmit(double value)
{
	distributedGameTime = value;
}

















bool Workspace::forceDrawConnectors() const
{
	RBXASSERT(currentCommand.get() != NULL);
	if (currentCommand.get()) {
		return currentCommand->drawConnectors();
	}
	else {
		return false;
	}
}

namespace {
	void sendNetworkFilteringStats()
	{
	STUB(0x7d000183);
}
} // namespace



// Slop - create camera here if we don't have one already
//
// STUB: PLAYER 0x00715bb0
// STUB: STUDIO 0x008328c0
void Workspace::onHeartbeat(const Heartbeat& heartbeat)
{
	onMovingHeartbeat();
	replenishCamera();
	if (terrain && terrain->getParent() != this)
		terrain->setAndLockParent(this);

	if (MouseCommand* command = getCurrentMouseCommand())
	{
		if (idleMouseEvent.eventType == UIEvent::MOUSE_IDLE)
			command->onMouseIdle(idleMouseEvent);
	}

	// Without a character, the keys fly the camera
	if (Network::Players::findConstLocalCharacter(this))
		return;
	ControllerService* controllerService = ServiceProvider::find<ControllerService>(this);
	const UserInputBase* hardwareDevice = controllerService ? controllerService->getHardwareDevice() : NULL;
	if (!hardwareDevice)
		return;

	NavKeys navKeys;
	hardwareDevice->getNavKeys(navKeys, false);
	if (navKeys.navKeyDown())
		getCamera()->doFly(navKeys, flySteps++);
	else
	{
		if (flySteps > 0)
			getCamera()->pushCameraHistoryStack();
		flySteps = 0;
	}
}

// FUNCTION: PLAYER 0x0070d700
// FUNCTION: STUDIO 0x0082acb0
bool Workspace::askAddChild(const Instance* instance) const
{
	return dynamic_cast<const IAdornable*>(instance)!=NULL;
}

// FUNCTION: PLAYER 0x0070dd70
// FUNCTION: STUDIO 0x0082b240
void Workspace::onDescendantRemoving(const shared_ptr<Instance>& instance)
{
	if (IAdornable* iR = dynamic_cast<IAdornable*>(instance.get())) {
		adornableCollector->onRenderableDescendantRemoving(iR);
	}

	Super::onDescendantRemoving(instance);
}

// Note on legacyOffset
//
//	Workspace
//		TopPVInstance
//			Child
//				Child
//  
// If a child is added to TopPVInstance after the TopPVInstance is added to workspace,
// an assertion will trigger.  
// Current code always attaches to topPVInstance last for old files
//

// STUB: PLAYER 0x00711c50
// STUB: STUDIO 0x0082eb00
void Workspace::onDescendantAdded(Instance* instance)
{
	Super::onDescendantAdded(instance);

	if (IAdornable* iR = dynamic_cast<IAdornable*>(instance)) {
		adornableCollector->onRenderableDescendantAdded(iR);
	}
}

bool Workspace::startDecalDrag(Decal *decal, RBX::InsertMode insertMode)
{
	ServiceClient< Selection > sel(this);
	if (decal) {
		sel->setSelection(decal);
	}
	shared_ptr<MouseCommand> result = Creatable<MouseCommand>::create<DecalTool>(this, decal, insertMode);
	this->setMouseCommand(result);
	return result != NULL;
}

bool Workspace::startPartDropDrag(const Instances& instances, bool suppressPartsAlign)
{
	STUB(0x7d000181);
	return bool();
}

////////////////////////////////////////////////////////////////////////////////////
//
// Camera

Camera* Workspace::getCamera() 
{
	return const_cast<Camera*>(getConstCamera());
}

const Camera* Workspace::getConstCamera() const
{
	return (currentCamera) 
				? currentCamera.get()
				: utilityCamera.get();
}

// ToDo: Hack - using render3dAdorn as a delayed trigger here
// do this on render3dAdorn - if no camera as a descendant, then create one
void Workspace::replenishCamera()
{
	if (currentCamera && this->isAncestorOf(currentCamera.get()))
	{
		return;	// ok - no replenishment necessary
	}
	else
	{
		shared_ptr<Camera> childCamera = shared_from<Camera>(findFirstChildOfType<Camera>());
		if (!childCamera)
		{
			childCamera = shared_polymorphic_downcast<Camera>(utilityCamera->clone(EngineCreator));
			childCamera->setParent(this);
		}

		setCurrentCamera(childCamera.get());
	}
}

//reflection only - breaks the const barrier
Camera* Workspace::getCurrentCameraDangerous() const
{
	return currentCamera.get();
}

















































void destroyIfNotCurrent(shared_ptr<Instance> destroy, const Camera* current)
{
	RBXASSERT(current);
	if (Instance::fastDynamicCast<Camera>(destroy.get())) {
		if (destroy.get() != current) {
			destroy->setParent(NULL);
		}
	}
}

// Note - for now only doing children - 
// TODO:  go through everything?
void Workspace::setCurrentCamera(Camera *value) 
{
	STUB(0x7d000180);
}

// STUB: PLAYER 0x00710cc0
// STUB: STUDIO 0x0082df90
void Workspace::setTerrain(Instance* terrain)
{
	FASTLOG1(FLog::MegaClusterInit, "Setting terrain on workspace, %p", terrain);
	this->terrain = shared_from(terrain);
	this->raisePropertyChanged(workspace_Terrain);
	if( terrain )
	{
		this->terrain->lockParent();
		this->terrain->setLockedParent(this);
	}
}

// FUNCTION: STUDIO 0x0082b2b0
Instance* Workspace::getTerrain() const
{
	return terrain.get();
}

// STUB: PLAYER 0x0070fe90
// STUB: STUDIO 0x0082d150
void Workspace::createTerrain()
{
	if(!terrain)
	{
		FASTLOG(FLog::MegaClusterInit, "Terrain doesn't exist - creating terrain instance explicitly");
		shared_ptr<Instance> t = Creatable<Instance>::create<MegaClusterInstance>();
		PartInstance* part = static_cast<PartInstance*>(t.get());

		Vector3 rbxSize = part->getPartSizeXml();
		CoordinateFrame clusterFrame(Vector3(-2,rbxSize.y/2, -2));
		part->setCoordinateFrame(clusterFrame);







		t->setAndLockParent(this);
		RBXASSERT(terrain);
	}
}

// STUB: PLAYER 0x0070f090
// STUB: STUDIO 0x0082c460
void Workspace::clearTerrain()
{
	if(terrain)
	{
		FASTLOG(FLog::MegaClusterInit, "Clearing terrain (from client replicator?)");

		terrain->unlockParent();
		terrain->setParent(NULL);
		terrain.reset();
	}
}

void Workspace::onWrapMouse(const Vector2& wrapMouseDelta)
{
	getCamera()->onMousePan(wrapMouseDelta);
}

// STUB: PLAYER 0x0070d760
// STUB: STUDIO 0x0082ad10
// This is a scripting call - tries to make things pretty as well
void Workspace::zoomToExtents()
{
	getCamera()->zoomExtents();
}

bool Workspace::setImageServerView(bool bIsPlace)
{
	if(bIsPlace)
		return false; // place rendering. don't fiddle with the camera.

	// use the ThumnailCamera if it is the child of the first child of the workspace.
	Instance *model = NULL;
	
	if(numChildren() > 0)
	{
		model = getChild(0);
	}

	if(model)
	{
		Camera *camera = Instance::fastDynamicCast<Camera>(model->findFirstChildByName("ThumbnailCamera"));

		if(camera)
		{
			setCurrentCamera(camera);
			return false; // found camera. done.
		}
	}

	// default behavior:

	replenishCamera();

	HopperBin* superHack = NULL;

	for (size_t i = 0; i < this->numChildren(); ++i) 
	{
		HopperBin* hopperBin = this->queryTypedChild<HopperBin>(i);
		IHasLocation* iLocation = this->queryTypedChild<IHasLocation>(i);
		IAdornable* iRenderable = this->queryTypedChild<IAdornable>(i);
		if (iLocation && iRenderable)
		{
			CoordinateFrame modelCoord = iLocation->getLocation();

			getCamera()->setImageServerViewNoLerp(modelCoord);
		}

		// The hack part #1 - find a hopperBin in the workspace
		if (hopperBin)
		{
			superHack = hopperBin;
		}
	}
	
	// The hack part #2 - if hopperBin found - put it in the StarterPackService so it will be drawn
	if (superHack)
	{
		StarterPackService* starterPackService = ServiceProvider::create<StarterPackService>(this);
	
		superHack->setParent(starterPackService);
	}

	// The hack part #3 - toggle this bit - when drawing, hopperBins will draw full screen in this situation
	imageServerViewHack = (imageServerViewHack > 0) ? 0 : 1;			// super hack - for now, on setting image server view, renders all hopper bins full screen
	return true;
}


/////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////

void Workspace::selectAllTopLevelRenderable()
{
	ServiceClient< Selection > sel(this);

	sel->clearSelection();

	for (size_t i = 0; i < numChildren(); i++) {			// 1. Top Level Only
		Instance* child = this->getChild(i);			
		if (dynamic_cast<IAdornable*>(child)) {			// 2. Only IAdornable
			if (!PartInstance::getLocked(child))			// 3. Not Locked
			{
				sel->addToSelection(child);
			}
		}
	}
}

// FUNCTION: PLAYER 0x0070ebd0
// FUNCTION: STUDIO 0x0082bfa0
void Workspace::joinAllHack()			// Joins all primitives - called after a file read
{
	world->joinAll();
}


template<bool make>
static void wrapper(shared_ptr<Instance> instance)
{
	if (PartInstance* p = Instance::fastDynamicCast<PartInstance>(instance.get()))
		if (make)
			p->join();
		else
			p->destroyJoints();
	else
		instance->visitChildren(&wrapper<make>);
}


// FUNCTION: PLAYER 0x00712bc0
// FUNCTION: STUDIO 0x0082fa10
void Workspace::makeJoints(shared_ptr<const Instances> instances)
{
	std::for_each(instances->begin(), instances->end(), &wrapper<true>);
}

// FUNCTION: PLAYER 0x00712c50
// FUNCTION: STUDIO 0x0082faa0
void Workspace::breakJoints(shared_ptr<const Instances> instances)
{
	std::for_each(instances->begin(), instances->end(), &wrapper<false>);
}


// STUB: PLAYER 0x00719210
// STUB: STUDIO 0x00835bb0
/////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////


void Workspace::start()
{
	assemble();









































	RBXASSERT(!getCurrentMouseCommand()->captured());

	// makes sure building tools are not greyed out
	shared_ptr<RBX::CoreGuiService> coreGuiService = shared_from(ServiceProvider::find<RBX::CoreGuiService>(this));
	if(coreGuiService)
		if(RBX::ImageLabel* frame = Instance::fastDynamicCast<RBX::ImageLabel>(coreGuiService->findFirstChildByName2("Frame",true).get()))
			frame->setZIndex(1);
}

// STUB: PLAYER 0x00719390
// STUB: STUDIO 0x00835d30
void Workspace::stop()
{
	// makes sure building tools are grayed out (not simulating, therefore building tools don't work currently)
	shared_ptr<RBX::CoreGuiService> coreGuiService = shared_from(ServiceProvider::find<RBX::CoreGuiService>(this));
	if(coreGuiService)
		if(RBX::ImageLabel* frame = Instance::fastDynamicCast<RBX::ImageLabel>(coreGuiService->findFirstChildByName2("Frame",true).get()))
			frame->setZIndex(10);
	RBXASSERT(!getCurrentMouseCommand()->captured());

	updateDistributedGameTime();
}


// FUNCTION: PLAYER 0x00719510
// FUNCTION: STUDIO 0x00835eb0
void Workspace::reset() 
{
	stop();
	world->reset();
}

void Workspace::detachParent(Instance* test)
{
	shared_ptr<Instance> oldParent = shared_from<Instance>(test->getParent());

	#ifdef _DEBUG
		std::vector<weak_ptr<PartInstance> > parts;
		PartInstance::findParts(test, parts);
		RBXASSERT(parts.empty());
	#endif

	test->setParent(NULL);
	clearEmptiedModels(oldParent);
}

// Will delete test if:
// 1.  It is not the workspace
// 2.  It's a model
// 3.  It's not a character (contains no humanoid)
// 4.  Contains no parts directly as children
// 5.  Contains no models directly as children

void Workspace::clearEmptiedModels(shared_ptr<Instance>& test)
{
	if (test.get() == this)	// 1.
		return;

	if (ModelInstance* model = Instance::fastDynamicCast<ModelInstance>(test.get())) // 2.
	{
		if (!Humanoid::modelIsCharacter(model)) // 3.
		{
			if (	!model->findFirstChildOfType<PartInstance>()		// 4., 5.
				&&	!model->findFirstChildOfType<ModelInstance>()	)
			{
				

				detachParent(model);
			}
		}
	}
	if (Accoutrement* accoutrement = Instance::fastDynamicCast<Accoutrement>(test.get()))
	{
		if (!accoutrement->findFirstChildOfType<PartInstance>())		// 4.
		{
			detachParent(accoutrement);
		}
	}
	if (BackpackItem* backpackItem = Instance::fastDynamicCast<BackpackItem>(test.get()))
	{
		if (!backpackItem->findFirstChildOfType<PartInstance>())		// 4.
		{
			detachParent(backpackItem);
		}
	}
}

// STUB: PLAYER 0x00712dc0
// STUB: STUDIO 0x0082fc10
void Workspace::handleFallenParts()
{
	RBXASSERT(fallenParts.size() == 0);
	RBXASSERT(fallenPrimitives.size() == 0);
	world->computeFallen(fallenPrimitives);
	PartInstance::primitivesToParts(fallenPrimitives, fallenParts);
	if (Network::Players::frontendProcessing(this) && !Network::Players::backendProcessing(this))	// game mode 3 in 2013
	{
		// only the server removes parts, so hand them back to it
		for (size_t i = 0; i < fallenParts.size(); ++i)
		{
			shared_ptr<PartInstance> part = fallenParts[i];
			part->resetNetworkOwnerTime(3.0);
			part->setNetworkOwner(Network::NetworkOwner::Server());
		}
	}
	else
	{
		for (size_t i = 0; i < fallenParts.size(); ++i)
		{
			shared_ptr<PartInstance> part = fallenParts[i];
			shared_ptr<Instance> oldParent = shared_from(part->getParent());
			part->setParent(NULL);
			clearEmptiedModels(oldParent);
		}
	}
	fallenParts.resize(0);
	fallenPrimitives.fastClear();
}

// STUB: PLAYER 0x0070ebe0
// STUB: STUDIO 0x0082bfb0
void Workspace::assemble()
{
	world->assemble();
	RBXASSERT(world->isAssembled());
}


void Workspace::updateDistributedGameTime()
{
	RunService* runService = ServiceProvider::create<RunService>(this);
	if (serverIsPresent(this)) {
		setDistributedGameTime(runService->gameTime());
	}
	else {
		setDistributedGameTimeNoTransmit(runService->gameTime());	// update but don't send
	}
}

int Workspace::updatePhysicsStepsRequiredForCyclicExecutive(float timeInterval)
{
	return world->updateStepsRequiredForCyclicExecutive( timeInterval );
}

// STUB: PLAYER 0x00713150
// STUB: STUDIO 0x0082ffa0
float Workspace::physicsStep(bool longStep, float timeInterval, int numThreads)
{
	RBXASSERT(world->isAssembled());
	if (longStep)
	{
		updateDistributedGameTime();
		world->getContactManager()->applyDeferredTerrainChanges();
	}
	float stepped = world->step(longStep, distributedGameTime, timeInterval, numThreads);

	// Handlers can remove parts, so hold on to every pair before any of them runs.
	std::vector<TouchPair> touches;
	const G3D::Array<World::TouchInfo>& infos = world->getTouchInfoFromLastStep();
	touches.resize(infos.size());
	for (int i = 0; i < infos.size(); ++i)
	{
		touches[i].p1 = shared_from(PartInstance::fromPrimitive(infos[i].reportingPrim));
		touches[i].p2 = shared_from(PartInstance::fromPrimitive(infos[i].otherPrim));
		touches[i].type = infos[i].flag ? TouchPair::Untouch : TouchPair::Touch;
	}
	world->clearTouchInfoFromLastStep();
	RBXASSERT(world->isAssembled());
	handleFallenParts();
	for (size_t i = 0; i < touches.size(); ++i)
	{
		const TouchPair& touch = touches[i];
		if (touch.type == TouchPair::Touch)
		{
			touch.p1->reportTouch(touch.p2);
			if (touch.p1->onDemandRead())
				touch.p1->onDemandWrite()->localSimulationTouchedSignal(touch.p2);
		}
		else
		{
			touch.p1->reportUntouch(touch.p2);
			if (touch.p1->onDemandRead())
				touch.p1->onDemandWrite()->deprecatedStoppedTouchingSignal(touch.p2);
		}
	}
	return stepped;
}

// Undo any stickiness here
void Workspace::setDefaultMouseCommand()
{
	stickyCommand.reset();
	setMouseCommand(shared_ptr<MouseCommand>());
}

shared_ptr<NewNullTool> newNullTool(Workspace* workspace)
{
	return Creatable<MouseCommand>::create<NewNullTool>(workspace);
}

// STUB: PLAYER 0x00710080
// STUB: STUDIO 0x0082d340
// Undo any stickiness here
void Workspace::setNullMouseCommand()
{
	stickyCommand.reset();
	currentCommand = shared_ptr<MouseCommand>(newNullTool(this));
    updatePlayerMouseCommand();
}

void Workspace::setMouseCommand(shared_ptr<MouseCommand> newMouseCommand, bool allowPluginOverride)
{
	FASTLOG2(FLog::MouseCommand, "Set mouse command: %p, old command: %p", newMouseCommand.get(), currentCommand.get());

	RBX::DataModel *dataModel = (DataModel*)ServiceProvider::findServiceProvider(this);
	RBX::Plugin *activePlugin = PluginManager::singleton()->getActivePlugin(dataModel);

	if ((!newMouseCommand || allowPluginOverride) && activePlugin && activePlugin->isTool())
	{
		FASTLOG1(FLog::MouseCommand, "Rejecting because of plugin override, plugin: %p", activePlugin);
		return;
	}
	if (newMouseCommand.get() == NULL)								// The MouseCommand has been used. Get a new Tool
	{
		if (stickyCommand.get()) {
			newMouseCommand = stickyCommand.get()->isSticky();	// pull a copy of the stickyCommand - returns a copy if isSticky
			FASTLOG2(FLog::MouseCommand, "Have sticky command %p, generating new mouse command: %p", stickyCommand.get(), newMouseCommand.get() );
		}
	}
	if (newMouseCommand.get()  == NULL) 
	{
		if (Network::Players::findLocalPlayer(this) == NULL)
		{
			newMouseCommand = Creatable<MouseCommand>::create<AdvArrowTool>(this);
			FASTLOG1(FLog::MouseCommand, "Generating new arrow tool: %p", newMouseCommand.get() );
		}
		else
		{
			newMouseCommand = newNullTool(this);
			FASTLOG1(FLog::MouseCommand, "Setting as null tool: %p", newMouseCommand.get() );
		}
	}
	RBXASSERT(newMouseCommand.get());

	if (newMouseCommand != currentCommand) 
	{
		RBXASSERT((currentCommand.get() == NULL) || !currentCommand.get()->captured());
		FASTLOG2(FLog::MouseCommand, "Current command update, new: %p, old: %p", newMouseCommand.get(), currentCommand.get());
		currentCommand = newMouseCommand;
		shared_ptr<MouseCommand> sticky = newMouseCommand->isSticky();
		if (sticky.get() != NULL)
		{
			FASTLOG2(FLog::MouseCommand, "Sticky command replaced too: %p, old: %p", sticky.get(), stickyCommand.get());
			stickyCommand = sticky;
		}

		if (activePlugin && activePlugin->isTool())
		{
			PluginManager::singleton()->activate(NULL, dataModel);
		}

		updatePlayerMouseCommand();
	}

	FASTLOG(FLog::MouseCommand, "Set mouse command: Done");
}

void Workspace::updatePlayerMouseCommand()
{
	STUB(0x7d00017b);
}

void Workspace::render2d(Adorn* adorn)
{
	getCurrentMouseCommand()->render2d(adorn);
	adornableCollector->render2dItems(adorn);
}

ContentId Workspace::getCursor()
{
	if (UserInputService* userInputService = ServiceProvider::find<UserInputService>(this))
	{
		ContentId gameCursor = userInputService->getCurrentMouseIcon();
		if( gameCursor.isNull() )
		{
			return getCurrentMouseCommand()->getCursorId();
		}
		return gameCursor;
	}
	else
	{
		return getCurrentMouseCommand()->getCursorId();
	}
}

// STUB: PLAYER 0x00713ae0
// STUB: STUDIO 0x00830930
double Workspace::getRealPhysicsFPS(void)
{
	RunService* runService = ServiceProvider::create<RunService>(this);
	return getWorld()->getEThrottle().getEnvironmentSpeed() * runService->getPhysicsStepsPerSecond();
}

// FUNCTION: PLAYER 0x0070df50
// FUNCTION: STUDIO 0x0082b420
int Workspace::getPhysicsThrottling(void)
{
	return (int)(100 * getWorld()->getEnvironmentSpeed());
}

// STUB: PLAYER 0x0070df70
// STUB: STUDIO 0x0082b440
int Workspace::getNumAwakeParts(void)
{
    Kernel* kernel = getWorld()->getKernel();
	int awakePartCount = 
          kernel->numFreeFallBodies()
		+ kernel->numContactBodies()
		+ kernel->numJointBodies()
		+ kernel->numRealTimeConnectors()
		+ kernel->numLeafBodies();

	return awakePartCount;
}


// STUB: PLAYER 0x00713b20
// STUB: STUDIO 0x00830970
void Workspace::render3dAdorn(Adorn* adorn)
{
	viewPort = adorn->getViewport();

	if (Selection* selection = ServiceProvider::create<Selection>(this))
	{
		FASTLOG1(FLog::AdornRenderStats, "Rendering 3D adorn for selection, %u items", selection->size());
		for (std::vector<shared_ptr<Instance> >::const_iterator it = selection->begin(); it != selection->end(); ++it)
			if (IAdornable* adornable = dynamic_cast<IAdornable*>(it->get()))
				adornable->render3dSelect(adorn, SELECT_NORMAL);
	}

	adornableCollector->render3dAdornItems(adorn);

	if (showWorldCoordinateFrame)
	{
		adorn->setObjectToWorldMatrix(CoordinateFrame());
		adorn->axes(Color3::red(), Color3::green(), Color3::blue(), 1000.0f);
	}
}

bool Workspace::hasModalGuiObjects()
{
	STUB(0x7d000177);
	return bool();
}

// STUB: PLAYER 0x00715f10
// STUB: STUDIO 0x00832dc0
void Workspace::requestFirstPersonCamera(bool firstPersonOn, bool cameraTransitioning, int controlMode)	
{
	ControllerService* service = ServiceProvider::find<ControllerService>(this);
	if (!service) 
		return;

	UserInputBase* userInput = service->getHardwareDevice();
	if (!userInput) 
		return;

	UserInputService* userInputService = ServiceProvider::find<UserInputService>(this);
	if (!userInputService)
		return;

	if (getConstCamera()->getCameraType() == Camera::LOCKED_CAMERA)  // let go of mouse pan if we're in LOCKED_CAMERA mode
	{
		inRightMousePan = false;
		userInputService->setMouseWrapMode(UserInputService::WRAP_AUTO);
	}
	else if( ( (firstPersonOn && !cameraTransitioning) || RBX::GameBasicSettings::singleton().mouseLockedInMouseLockMode() ) && !hasModalGuiObjects() )
	{
		userInput->centerCursor();
		userInputService->setMouseWrapMode(UserInputService::WRAP_CENTER);
	}
	else if(RBX::GameBasicSettings::singleton().inHybridMode() && !inRightMousePan)
		userInputService->setMouseWrapMode(UserInputService::WRAP_HYBRID);
	else 
	{
		if (!RBX::GameBasicSettings::singleton().inMousepanMode() && !inRightMousePan)
			userInputService->setMouseWrapMode(UserInputService::WRAP_AUTO);
	}
}



void Workspace::setRightMousePan()
{	
	if (this->getConstCamera()->getCameraType() != Camera::LOCKED_CAMERA)
	{
		inRightMousePan = true;

		if(UserInputService* userInputService = ServiceProvider::find<UserInputService>(this)) 
		{
			userInputService->setMouseWrapMode(UserInputService::WRAP_CENTER);
		}
	}
}

void Workspace::cancelRightMousePan()
{
	inRightMousePan = false;
	if(UserInputService* userInputService = ServiceProvider::find<UserInputService>(this))
	{
		if(!firstPersonCam) // don't change this if we are current in first person (Still need to wrap the same)
				userInputService->setMouseWrapMode(UserInputService::WRAP_AUTO);
	}
}

GuiResponse Workspace::handleSurfaceGui(const UIEvent& uiEvent)
{
	STUB(0x7d000175);
	return GuiResponse();
}

// STUB: PLAYER 0x00713f10
// STUB: STUDIO 0x00830d60
GuiResponse Workspace::process(const UIEvent& uiEvent)
{
	RBXASSERT(currentCommand.get() != NULL);
	shared_ptr<MouseCommand> command = currentCommand;
	if (!command)
		return GuiResponse::notSunk();

	if (uiEvent.isMouseEvent())
	{
		// Repeated on the heartbeat as an idle event
		idleMouseEvent = uiEvent;
		idleMouseEvent.eventType = UIEvent::MOUSE_IDLE;
	}

	switch (uiEvent.eventType)
	{
	case UIEvent::NO_EVENT:
		cancelRightMousePan();
		break;
	case UIEvent::KEY_DOWN:
		command->onPeekKeyDown(uiEvent);
		if (!command->captured())
			return GuiResponse::notSunk();
		setMouseCommand(command->onKeyDown(uiEvent));
		break;
	case UIEvent::KEY_UP:
		command->onPeekKeyUp(uiEvent);
		if (!command->captured())
			return GuiResponse::notSunk();
		setMouseCommand(command->onKeyUp(uiEvent));
		break;
	case UIEvent::MOUSE_RIGHT_BUTTON_DOWN:
		setRightMousePan();
		if (!command->captured())
			setMouseCommand(command->onRightMouseDown(uiEvent));
		break;
	case UIEvent::MOUSE_RIGHT_BUTTON_UP:
		cancelRightMousePan();
		if (Camera* camera = getCamera())
			camera->pushCameraHistoryStack();
		setMouseCommand(command->onRightMouseUp(uiEvent));
		break;
	case UIEvent::MOUSE_LEFT_BUTTON_DOWN:
		leftMouseDown = true;
		if (!command->captured())
			setMouseCommand(command->onMouseDown(uiEvent));
		break;
	case UIEvent::MOUSE_LEFT_BUTTON_UP:
		leftMouseDown = false;
		setMouseCommand(command->onMouseUp(uiEvent));
		break;
	case UIEvent::MOUSE_WHEEL_FORWARD:
		command->onMouseWheelForward(uiEvent);
		break;
	case UIEvent::MOUSE_WHEEL_BACKWARD:
		command->onMouseWheelBackward(uiEvent);
		break;
	case UIEvent::MOUSE_MOVE:
		if (command->captured())
			command->onMouseMove(uiEvent);
		else
			command->onMouseHover(uiEvent);
		break;
	case UIEvent::MOUSE_DELTA:
		if (command->captured())
			command->onMouseDelta(uiEvent);
		break;
	default:
		return GuiResponse::notSunk();
	}

	return command->captured() ? GuiResponse::sunkWithTarget(this) : GuiResponse::sunk();
}









































































// A bit dangerous, but we know the runService is here during the onServiceProvider call

class WorkspaceStatsItem /*- : public Stats::Item */
{
public:
	WorkspaceStatsItem()
{
	STUB(0x7d000223);
}
	static shared_ptr<WorkspaceStatsItem> create(const Workspace* workspace, const World* world, const RunService* runService)
	{
	STUB(0x7d000222);
	return shared_ptr<WorkspaceStatsItem>();
}
};


// STUB: PLAYER 0x0071a3c0
// STUB: STUDIO 0x00836bb0
void Workspace::onServiceProvider(ServiceProvider* oldProvider, ServiceProvider* newProvider)
{
	if (oldProvider)
	{
		heartbeatConnection.disconnect();
		setDefaultMouseCommandConnection.disconnect();
		if (statsItem)
		{
			statsItem->setParent(NULL);
			statsItem.reset();
		}
	}

	Super::onServiceProvider(oldProvider, newProvider);

	if (newProvider)
	{
		RunService* runService = ServiceProvider::create<RunService>(newProvider);
		RBXASSERT(runService);
		heartbeatConnection = runService->heartbeatSignal.connect(boost::bind(&Workspace::onHeartbeat, this, _1));
		setDefaultMouseCommandConnection = PluginManager::singleton()->allPluginsDeactivatedSignal.connect(boost::bind(&Workspace::setDefaultMouseCommand, this));
	}
}



/*	When scripts run in the workspace

	BaseScript:		Backend Processing		(runs backend)
	LocalScript:	In local character		(runs local)
*/

// STUB: PLAYER 0x007160a0
// STUB: STUDIO 0x00832f50
bool Workspace::scriptShouldRun(BaseScript* script)
{
	RBXASSERT(isAncestorOf(script));
	if (LocalScript* localScript = Instance::fastDynamicCast<LocalScript>(script))
	{
		const Instance* character = Network::Players::findConstLocalCharacter(this);
		return character && (character == localScript->getParent() || localScript->isDescendantOf(character));
	}
	return Network::Players::backendProcessing(this);
}

std::size_t hash_value(const TouchPair& p)
{
	std::size_t result = boost::hash<const RBX::PartInstance*>()(p.p1.get());
	boost::hash_combine(result, p.p2.get());
	boost::hash_combine(result, p.type);
	return result;
}	

bool Workspace::experimentalSolverIsEnabled()
{ 
	return getWorld()->getKernel()->getUsingPGSSolver(); 
}

float Workspace::getFallenPartDestroyHeight() const
{
	return getWorld()->getFallenPartDestroyHeight();
}

void Workspace::setFallenPartDestroyHeight(float value)
{
	STUB(0x7d000263);
}

//////////////////////
//
// Physics analyzer
//
shared_ptr<const Instances> Workspace::getPhysicsAnalyzerIssue( int group )
{
	STUB(0x7d000262);
	return shared_ptr<const Instances>();
}

void Workspace::setPhysicsAnalyzerBreakOnIssue( bool enable )
{
	STUB(0x7d000261);
}

bool Workspace::getPhysicsAnalyzerBreakOnIssue( )
{
	STUB(0x7d000260);
	return bool();
}

} // namespace

// Ours only (not in the 2016 file)
namespace RBX {
// STUB: PLAYER 0x00712a30
// STUB: STUDIO 0x0082f880
boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const> Workspace::insertContent(RBX::ContentId arg1)
{
	STUB(0x82f880);
	return boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const>();
}

//- boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const> Workspace::findPartsInRegion3(RBX::Region3 arg1, boost::shared_ptr<RBX::Instance> arg2, int arg3)
//- {
//- STUB(0x7f00006d);
//- return boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const>();
//- }

boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const> Workspace::findPartsInRegion3_2013(RBX::Region3 arg1, boost::shared_ptr<RBX::Instance> arg2, int arg3)
{
	return findPartsInRegion3(arg1, arg2, arg3);
}

// STUB: PLAYER 0x00716660
// STUB: STUDIO 0x00833410
//- bool Workspace::isRegion3Empty(RBX::Region3 arg1, boost::shared_ptr<RBX::Instance> arg2)
//- {
//- STUB(0x833410);
//- return bool();
//- }

boost::shared_ptr<const RBX::Reflection::Tuple> Workspace::findPartOnRay(RBX::RbxRay arg1, boost::shared_ptr<RBX::Instance> arg2, bool arg3)
{
	return getRayHit(arg1, arg2, arg3);
}

boost::shared_ptr<const RBX::Reflection::Tuple> Workspace::findPartOnRay_2013(RBX::RbxRay arg1, boost::shared_ptr<RBX::Instance> arg2, bool arg3)
{
	return getRayHit(arg1, arg2, arg3);
}

// STUB: PLAYER 0x00712410
// STUB: STUDIO 0x0082f260
boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const> Workspace::findPartsInRegion3WithIgnoreList(RBX::Region3 arg1, boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const> arg2, int arg3)
{
	return findPartsInRegion3(arg1, arg2, arg3);
}

// STUB: PLAYER 0x007157c0
// STUB: STUDIO 0x008324d0
bool Workspace::isRegion3EmptyWithIgnoreList(RBX::Region3 arg1, boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const> arg2)
{
	return isRegion3Empty(arg1, arg2);
}

// STUB: PLAYER 0x00714c90
// STUB: STUDIO 0x00831a30
boost::shared_ptr<const RBX::Reflection::Tuple> Workspace::findPartOnRayWithIgnoreList(RBX::RbxRay arg1, boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const> arg2, bool arg3)
{
	return getRayHit(arg1, arg2, arg3);
}

//- void Workspace::doNothing(bool arg1)
//- {
//- STUB(0x7f000071);
//- }
}
