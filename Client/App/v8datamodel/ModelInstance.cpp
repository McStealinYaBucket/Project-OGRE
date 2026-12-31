#include "stdafx.h"
#include "V8DataModel/ModelInstance.h"
#include "V8DataModel/Camera.h"
#include "V8DataModel/IModelModifier.h"
#include "V8DataModel/PartInstance.h"
#include "V8DataModel/GameBasicSettings.h"
#include "Humanoid/Humanoid.h"
#include "V8World/Primitive.h"
#include "Tool/DragUtilities.h"
#include "AppDraw/Draw.h"
#include "AppDraw/DrawAdorn.h"
#include "Util/Math.h"
#include "decomp.h"
#include "Util/FastFlags.h"
#include "decomp.h"
namespace RBX {
static Reflection::PropDescriptor<ModelInstance, G3D::CoordinateFrame> desc_ModelInPrimary("ModelInPrimary", "Data", &ModelInstance::getModelInPrimary, &ModelInstance::setModelInPrimary, Reflection::PropertyDescriptor::STREAMING);
static Reflection::RefPropDescriptor<ModelInstance, RBX::PartInstance> desc_primaryPartSetByUserProp("PrimaryPart", "Data", &ModelInstance::getPrimaryPart, &ModelInstance::setPrimaryPartSetByUser);
static Reflection::BoundFuncDesc<ModelInstance, void()> desc_BreakJoints(&ModelInstance::breakJoints, "BreakJoints", Security::None);
static Reflection::BoundFuncDesc<ModelInstance, void()> dep_breakJoints(&ModelInstance::breakJoints_2013, "breakJoints", Security::None, Reflection::Descriptor::Attributes::deprecated(desc_BreakJoints));
static Reflection::BoundFuncDesc<ModelInstance, void()> desc_makeJoints(&ModelInstance::makeJoints, "MakeJoints", Security::None);
static Reflection::BoundFuncDesc<ModelInstance, void()> desc_makeJointsOld(&ModelInstance::makeJoints_2013, "makeJoints", Security::None);
static Reflection::BoundFuncDesc<ModelInstance, G3D::Vector3()> model_getModelSize(&ModelInstance::calculateModelSize, "GetModelSize", Security::None);
static Reflection::BoundFuncDesc<ModelInstance, G3D::CoordinateFrame()> model_getModelCFrame(&ModelInstance::calculateModelCFrame, "GetModelCFrame", Security::None);
static Reflection::BoundFuncDesc<ModelInstance, void(G3D::Vector3)> model_moveFunctionOld(&ModelInstance::moveToPointAndJoin, "move", "location", Security::None);
static Reflection::BoundFuncDesc<ModelInstance, void(G3D::Vector3)> model_moveFunction(&ModelInstance::moveTo, "MoveTo", "location", Security::None);
static Reflection::BoundFuncDesc<ModelInstance, void(G3D::Vector3)> dep_moveFunction(&ModelInstance::moveTo_2013, "moveTo", "location", Security::None, Reflection::Descriptor::Attributes::deprecated(model_moveFunction));
static Reflection::BoundFuncDesc<ModelInstance, void(G3D::Vector3)> model_translateByFunc(&ModelInstance::translateBy, "TranslateBy", "offset", Security::None);
static Reflection::BoundFuncDesc<ModelInstance, void()> model_setIdentityOrientation(&ModelInstance::setIdentityOrientation, "SetIdentityOrientation", Security::None);
static Reflection::BoundFuncDesc<ModelInstance, void()> model_resetOrientationToIdentity(&ModelInstance::resetOrientationToIdentity, "ResetOrientationToIdentity", Security::None);
}
FASTFLAG(StudioDE6194FixEnabled)
namespace RBX {
bool ModelInstance::showModelCoordinateFrames = false;
G3D::Color4 ModelInstance::sPrimaryPartSelectColor = G3D::Color3::gray();
G3D::Color4 ModelInstance::sPrimaryPartHoverOverColor = G3D::Color3::gray();
float ModelInstance::sPrimaryPartLineThickness = 0.04;
const char* const sModel = "Model";
// STUB: PLAYER 0x006d4640
// STUB: STUDIO 0x008198d0
ModelInstance::ModelInstance()
	: DescribedCreatable<ModelInstance, PVInstance, sModel>("Model", (FWPVInstance*)NULL)
	, lockedName(false)
	, computedPrimaryPart(NULL)
	, needsSizeRecalc(true)
	, needsCFrameRecalc(true)
{
}
ModelInstance::~ModelInstance()
{
}
// FUNCTION: PLAYER 0x006d2d50
// FUNCTION: STUDIO 0x00818220
void ModelInstance::hackPhysicalCharacter()
{
	const ICreator* c = &static_getCreator();
	const Name* name = Name::declare("PhysicalCharacter");
	Creatable<Instance>::getCreators()[name] = c;
}
// FUNCTION: PLAYER 0x006d2c60
// FUNCTION: STUDIO 0x008181c0
void ModelInstance::setName(const std::string& value)
{
	if(lockedName){
		RBX::Security::Context::current().requirePermission(RBX::Security::WritePlayer, "set a Character's name");
	}
	Super::setName(value);
}
static void Translate(shared_ptr<Instance> instance, const Vector3* offset)
{
	if(PartInstance* part = Instance::fastDynamicCast<PartInstance>(instance.get())){
		CoordinateFrame cframe = part->getCoordinateFrame();
		cframe.translation += (*offset);
		part->setCoordinateFrame(cframe);
	}
}
// FUNCTION: PLAYER 0x006d3430
// FUNCTION: STUDIO 0x008186b0
void ModelInstance::translateBy(Vector3 offset)
{
	visitDescendants(boost::bind(&Translate, _1, &offset));
}
CoordinateFrame ModelInstance::getPrimaryCFrame()
{
	if (PartInstance* primaryPart = getPrimaryPartSetByUser())
	{
		return primaryPart->getCoordinateFrame();
	}
	throw std::runtime_error("Model:GetPrimaryCFrame() failed because no PrimaryPart has been set, or the PrimaryPart no longer exists. Please set Model.PrimaryPart before using this.");
}
static void setCFramePart(shared_ptr<Instance> instance, const CoordinateFrame& rotationCoord, const Vector3& deltaPos, const Vector3& centerPoint, const PartInstance* primaryPart) {
	if (PartInstance* part = Instance::fastDynamicCast<PartInstance>(instance.get())) {
		if (part == primaryPart) {
			return;
		}
		CoordinateFrame partCFrame = part->getCoordinateFrame();
		partCFrame.translation += deltaPos;
		partCFrame.translation -= centerPoint;	// move center to origin
		partCFrame = rotationCoord * partCFrame;			// rotate
		partCFrame.translation += centerPoint;	// move back
		if(!partCFrame.rotation.isOrthonormal()) {
			partCFrame.rotation.orthonormalize();
		}
		part->setCoordinateFrame(partCFrame);
	}
}
void ModelInstance::setPrimaryCFrame(CoordinateFrame newCFrame) {
	if (PartInstance* primaryPart = getPrimaryPartSetByUser()) {
		const CoordinateFrame oldCFrame = primaryPart->getCoordinateFrame();
		if(!newCFrame.rotation.isOrthonormal()) {
			newCFrame.rotation.orthonormalize();
		}
		if (oldCFrame == newCFrame) // no reason to do this if it is the same
		{
			return;
		}
		CoordinateFrame deltaCFrame;
		deltaCFrame.translation = newCFrame.translation - oldCFrame.translation;
		deltaCFrame.rotation = newCFrame.rotation * oldCFrame.rotation.transpose();
		const CoordinateFrame rotationCoord(deltaCFrame.rotation,Vector3::zero());
		visitDescendants(boost::bind(&setCFramePart, _1, boost::ref(rotationCoord), boost::ref(deltaCFrame.translation), boost::ref(newCFrame.translation), primaryPart));
		setCFramePart(shared_from(primaryPart),rotationCoord,deltaCFrame.translation, newCFrame.translation, NULL);
	}
	else {
		throw std::runtime_error("Model:SetPrimaryCFrame() failed because no PrimaryPart has been set, or the PrimaryPart no longer exists. Please set Model.PrimaryPart before using this.");
	}
}
static void rotateModelPart(shared_ptr<Instance> instance, const CoordinateFrame* rotCF, const Vector3* offsetFromOrigin) {
	if (PartInstance* part = Instance::fastDynamicCast<PartInstance>(instance.get())){
		CoordinateFrame cframe = part->getCoordinateFrame();
		cframe.translation -= (*offsetFromOrigin);	// move centroid to origin
		cframe = (*rotCF) * cframe;					// rotate
		cframe.translation += (*offsetFromOrigin);	// move back
		part->setCoordinateFrame(cframe);
	}
}
// STUB: PLAYER 0x006d47e0
// STUB: STUDIO 0x00819a70
void ModelInstance::setPrimaryPartSetByUser(PartInstance* set) {
	if (set == getPrimaryPartSetByUser())
		return;
	primaryPartSetByUser = shared_from(set);
	setExtentsDirty();
	raiseChanged(desc_primaryPartSetByUserProp);
}
PartInstance* ModelInstance::getPrimaryPartSetByUser() const {
	return primaryPartSetByUser.lock().get();
}
// FUNCTION: PLAYER 0x006d35f0
// FUNCTION: STUDIO 0x00818870
void ModelInstance::setExtentsDirty() { {
		needsCFrameRecalc = true;
		needsSizeRecalc = true;
	}
	Instance* parent = getParent();
	while(parent) {
		if(ModelInstance* model = fastDynamicCast<ModelInstance>(parent)) {
			model->setExtentsDirty();
			break;
		}
		parent = parent->getParent();
	}
}
// STUB: PLAYER 0x006d3640
// STUB: STUDIO 0x008188c0
void ModelInstance::onChildAdded(Instance* child) {
	if (dynamic_cast<IModelModifier*>(child)) {
		RBXASSERT_IF_VALIDATING(std::find(modelModifiers.begin(), modelModifiers.end(), child) == modelModifiers.end());
		modelModifiers.push_back(child);
	}
	setExtentsDirty();
}
// STUB: PLAYER 0x006d36d0
// STUB: STUDIO 0x00818950
void ModelInstance::onChildRemoving(Instance* child) {
	if (dynamic_cast<IModelModifier*>(child)) {
		std::vector<Instance*>::iterator it = std::find(modelModifiers.begin(), modelModifiers.end(), child);
		RBXASSERT(it != modelModifiers.end());
		modelModifiers.erase(it);
	}
	setExtentsDirty();
}
// FUNCTION: PLAYER 0x006d3790
// FUNCTION: STUDIO 0x00818a10
void ModelInstance::onChildChanged(Instance* instance, const PropertyChanged& event) {
	setExtentsDirty();
	Super::onChildChanged(instance, event);
}
void ModelInstance::dirtyAll() {
	computedPrimaryPart = NULL;
}
bool ModelInstance::askSetParent(const Instance* instance) const {
	return Instance::fastDynamicCast<ModelInstance>(instance)!=NULL;
}
// FUNCTION: PLAYER 0x006d1bb0
// FUNCTION: STUDIO 0x00817360
void ModelInstance::onDescendantAdded(Instance* instance) {
	Super::onDescendantAdded(instance);
	dirtyAll();
	this->shouldRenderSetDirty();		// does adding an instance ever change whether we should render?
}
// STUB: PLAYER 0x006d2490
// STUB: STUDIO 0x00817af0
void ModelInstance::onDescendantRemoving(const shared_ptr<Instance>& instance) {
	if (primaryPartSetByUser.lock().get() == instance.get()) {
		setPrimaryPartSetByUser(NULL);
		modelInPrimary = CoordinateFrame();
	}
	dirtyAll(); // Note: when this is called (descendants added or removed), modelInPrimary might be invalidated if we are using a computedPrimaryPart
	this->shouldRenderSetDirty();
	Super::onDescendantRemoving(instance);
}
// STUB: PLAYER 0x006d48b0
// STUB: STUDIO 0x00819b40
PartInstance* ModelInstance::getPrimaryPart() {
	if (primaryPartSetByUser.lock().get()) {
		if (!primaryPartSetByUser.lock()->isDescendantOf(this)) {
			RBXASSERT(0);					// just want to see this happening
			primaryPartSetByUser.reset();
		}
	}

	if (primaryPartSetByUser.lock().get()) {
		computedPrimaryPart = NULL;
		return primaryPartSetByUser.lock().get();
	}
	else if (computedPrimaryPart) {
		RBXASSERT(computedPrimaryPart->isDescendantOf(this));
		return computedPrimaryPart;
	}
	else {
		computePrimaryPart();
		return computedPrimaryPart;
	}
}

void VisitModelDescendants(shared_ptr<RBX::Instance> instance, PartInstance** biggestPart, float* biggestSize)
{
	if (PartInstance* descendantPart = Instance::fastDynamicCast<PartInstance>(instance.get())) {
		float descendantBiggest = descendantPart->getPartPrimitive()->getExtentsWorld().areaXZ();
		if (descendantBiggest > *biggestSize) {
			*biggestPart = descendantPart;
			*biggestSize = descendantBiggest;
		}
	}
}
// STUB: PLAYER 0x006d3880
// STUB: STUDIO 0x00818b00
void ModelInstance::computePrimaryPart()
{
	RBXASSERT(computedPrimaryPart == NULL);
	computedPrimaryPart = NULL;
	float biggest = -1.0;

	this->visitDescendants(boost::bind(&VisitModelDescendants, _1, &computedPrimaryPart, &biggest));
}


static void makeJ(shared_ptr<Instance> instance) {
	if (PartInstance* part = Instance::fastDynamicCast<PartInstance>(instance.get())) {
		part->join();
	}
	else if (ModelInstance* model = Instance::fastDynamicCast<ModelInstance>(instance.get())) {
		model->visitChildren(&makeJ);
	}
}

void ModelInstance::makeJoints() 
{
	visitChildren(&makeJ);
}

static void breakJ(shared_ptr<Instance> instance) {
	if (PartInstance* part = Instance::fastDynamicCast<PartInstance>(instance.get())) {
		part->destroyJoints();
	}
	else if (ModelInstance* model = Instance::fastDynamicCast<ModelInstance>(instance.get())) {
		model->visitChildren(&breakJ);
	}
}

void ModelInstance::breakJoints() {
	visitChildren(&breakJ);
}

void ModelInstance::setFrontAndTop(const Vector3& front)
{
	if (!getPrimaryPart()) {		// force recompute
		return;
	}

	if (!primaryPartSetByUser.lock().get()) {
		primaryPartSetByUser = shared_from(computedPrimaryPart);
	}

	if (primaryPartSetByUser.lock().get()) {
		RBXASSERT(primaryPartSetByUser.lock()->isDescendantOf(this));
		CoordinateFrame base;
		base.lookAt(front);
		modelInPrimary = CoordinateFrame(
							primaryPartSetByUser.lock()->getCoordinateFrame().rotation.transpose() * base.rotation,
							Vector3::zero()
							);
		dirtyAll();
	}
}


// FUNCTION: PLAYER 0x006d2580
// FUNCTION: STUDIO 0x00817be0
CoordinateFrame ModelInstance::getLocation()
{
	getPrimaryPart();		// updates

	if (primaryPartSetByUser.lock().get()) {
		CoordinateFrame c = primaryPartSetByUser.lock()->getCoordinateFrame();
		return CoordinateFrame(c.rotation * modelInPrimary.rotation, c.translation);
	}
	else if (computedPrimaryPart) {
		return computedPrimaryPart->getCoordinateFrame();
		//CoordinateFrame c = computedPrimaryPart->getCoordinateFrame();
		//return CoordinateFrame(c.rotation * modelInPrimary.rotation, c.translation);
	}
	else {
		return CoordinateFrame();
	}
}

bool ModelInstance::isSelectable3d()
{
    return !FFlag::StudioDE6194FixEnabled || getPrimaryPart() != NULL;
}

// FUNCTION: PLAYER 0x006d2120
// FUNCTION: STUDIO 0x008177e0
// TODO: return closest part within the model?...
bool ModelInstance::hitTestImpl(const class RBX::RbxRay& worldRay, Vector3& worldHitPoint)
{
	for (size_t i = 0; i < numChildren(); ++i)
	{
		PVInstance* pv = queryTypedChild<PVInstance>(i);
		if (pv && pv->hitTestImpl(worldRay, worldHitPoint))
			return true;
	}
	return false;
}

static bool isTopLevelPVInstance(const Instance* instance)
{
	const Instance* parent = instance->getParent();
	return dynamic_cast<const PVInstance*>(parent) == NULL || instance->getTypedRoot<PVInstance>() == parent;
}

static void renderCoordinateFrame(PVInstance* instance, Adorn* adorn)
{
	adorn->setObjectToWorldMatrix(instance->getLocation());
	adorn->axes(Color3::red(), Color3::green(), Color3::blue(), 10.0f);
}

// STUB: PLAYER 0x006d21c0
// STUB: STUDIO 0x00817880
bool ModelInstance::shouldRender3dAdorn() const
{
	return showModelCoordinateFrames && isTopLevelPVInstance(this);
}

// STUB: PLAYER 0x006d2210
// STUB: STUDIO 0x008178d0
void ModelInstance::render3dAdorn(Adorn* adorn) 
{
	if (ModelInstance::showModelCoordinateFrames && isTopLevelPVInstance(this))
		renderCoordinateFrame(this, adorn);
}



static void testFrustumParts(shared_ptr<Instance> descendant, const RBX::Frustum& frustum, bool& isContained)
{
	if (isContained) {																// Only test if we have a chance!
		if (PartInstance* part = Instance::fastDynamicCast<PartInstance>(descendant.get())) {
			isContained = frustum.containsAABB(part->getPartPrimitive()->getExtentsLocal(), part->getCoordinateFrame());
		}
	}
}


bool ModelInstance::containedByFrustum(const RBX::Frustum& frustum) const
{
	bool isContained = true;
	this->visitDescendants(boost::bind(&testFrustumParts, _1, boost::ref(frustum), boost::ref(isContained)));
	return isContained;
}


static void countModelParts(shared_ptr<Instance> descendant, int& answer)
{
	if (Instance::fastDynamicCast<PartInstance>(descendant.get())) {
		answer++;
	}
}
		
int ModelInstance::computeNumParts() const
{
	int answer = 0;
	this->visitDescendants(boost::bind(&countModelParts, _1, boost::ref(answer)));
	return answer;
}

static void getInstances(shared_ptr<Instance> descendant, std::vector<PartInstance*>& partInstances)
{
	if(PartInstance* part = Instance::fastDynamicCast<PartInstance>(descendant.get()))
		partInstances.push_back(part);

	if(descendant->getChildren())
	{
		Instances::const_iterator end = descendant->getChildren()->end();
		for (Instances::const_iterator iter = descendant->getChildren()->begin(); iter != end; ++iter)
		{
			if(PartInstance* part = Instance::fastDynamicCast<PartInstance>(iter->get()))
				partInstances.push_back(part);
		}
	}
}

std::vector<PartInstance*> ModelInstance::getDescendantPartInstances() const
{
	std::vector<PartInstance*> allParts;
	this->visitDescendants(boost::bind(&getInstances, _1, boost::ref(allParts)));
	return allParts;
}

static void unionPartExtentsWorld(shared_ptr<Instance> descendant, Extents& answer)
{
	if (PartInstance* part = Instance::fastDynamicCast<PartInstance>(descendant.get())) {
		answer.unionWith(part->computeExtentsWorld());
	}
}

// FUNCTION: PLAYER 0x006d3bc0
// FUNCTION: STUDIO 0x00818e40
// TODO - performance - anyone calling this each frame?
Extents ModelInstance::computeExtentsWorld() const
{
	Extents answer = Extents::negativeMaxExtents();
	this->visitDescendants(boost::bind(&unionPartExtentsWorld, _1, boost::ref(answer)));
	if (answer == Extents::negativeMaxExtents()) {
		answer = Extents::zero();						// if we don't find anything, set the extents to 0,0,0 point
	}
	return answer;
}


static void unionPartExtentsLocal(shared_ptr<Instance> descendant, Extents& answer, const CoordinateFrame& modelLocation)
{
	if (PartInstance* part = Instance::fastDynamicCast<PartInstance>(descendant.get())) {
		Primitive* primitive = part->getPartPrimitive();
		Extents partExtentsInModel = primitive->getExtentsLocal().express(primitive->getCoordinateFrame(), modelLocation);
		answer.unionWith(partExtentsInModel);
	}
}

Extents ModelInstance::computeExtentsLocal(const CoordinateFrame& modelLocation)
{
	Extents answer = Extents::zero();
	this->visitDescendants(boost::bind(&unionPartExtentsLocal, _1, boost::ref(answer), boost::ref(modelLocation)));
	return answer;
}

// FUNCTION: PLAYER 0x006d3e70
// FUNCTION: STUDIO 0x008190f0
CoordinateFrame ModelInstance::calculateModelCFrame()
{
	

	if(needsCFrameRecalc)
	{
		CoordinateFrame location = getLocation();
		Extents localExtents = computeExtentsLocal(location);
		location.translation = location.pointToWorldSpace(localExtents.center());
		modelCFrame = location;
		needsCFrameRecalc = false;
	}
	return modelCFrame;
}
// FUNCTION: PLAYER 0x006d3fd0
// FUNCTION: STUDIO 0x00819250
Vector3 ModelInstance::calculateModelSize()
{
	

	if(needsSizeRecalc)
	{
		CoordinateFrame location = getLocation();
		Extents localExtents = computeExtentsLocal(location);
		modelSize =  localExtents.size();
		needsSizeRecalc = false;
	}
	return modelSize;
}

// FUNCTION: PLAYER 0x006d4070
// FUNCTION: STUDIO 0x008192f0
void ModelInstance::resetOrientationToIdentity()
{
	Vector3 offsetFromOrigin = calculateModelCFrame().translation;
	CoordinateFrame rotCF;
	rotCF.rotation = calculateModelCFrame().inverse().rotation;
	visitDescendants(boost::bind(&rotateModelPart, _1, &rotCF, &offsetFromOrigin));
	setExtentsDirty();
}

// FUNCTION: PLAYER 0x006d4110
// FUNCTION: STUDIO 0x00819390
void ModelInstance::setIdentityOrientation()
{
	getPrimaryPart();		// updates here too [basically same as getLocation() code, but don't want to apply modelInPrimary filter here]

	CoordinateFrame c;
	if (primaryPartSetByUser.lock().get()) {
		c = primaryPartSetByUser.lock()->getCoordinateFrame();
	}
	else if (computedPrimaryPart) {
		c = computedPrimaryPart->getCoordinateFrame();
	}
	else {
		c = CoordinateFrame();
	}

	modelInPrimary.rotation = c.inverse().rotation;
	setExtentsDirty();
}

Part ModelInstance::computePart()
{
	if(numChildren() < 1)
		return Part(BLOCK_PART, Vector3(0,0,0), G3D::Color3::white(), getLocation());
	
	

	CoordinateFrame location = getLocation();
	Extents localExtents = computeExtentsLocal(location);

	location.translation = location.pointToWorldSpace(localExtents.center());

	return Part(BLOCK_PART, localExtents.size(), G3D::Color3::white(), location);
}
// STUB: PLAYER 0x006d44c0
// STUB: STUDIO 0x00819740
void ModelInstance::render3dSelect(Adorn* adorn, SelectState selectState)
{
    if (FFlag::StudioDE6194FixEnabled && !isSelectable3d())
        return;

	Part part = computePart();

	if (selectState == RBX::SELECT_NORMAL && getPrimaryPartSetByUser())
        RBX::Draw::selectionBox(getPrimaryPartSetByUser()->getPart(), adorn, primaryPartSelectColor(), primaryPartLineThickness());

	Draw::selectionBox(
		part, 
		adorn, 
		selectState,
		0.05f);
}

// FUNCTION: PLAYER 0x006d2260
// FUNCTION: STUDIO 0x00817920
void ModelInstance::onCameraNear(float distance) 
{
	for (size_t i = 0; i < numChildren(); i++) {
		if (CameraSubject* cameraSubject = queryTypedChild<CameraSubject>(i)) {
			cameraSubject->onCameraNear(distance);
		}
	}
}

// STUB: PLAYER 0x006d1be0
// STUB: STUDIO 0x008173b0
void ModelInstance::getCameraIgnorePrimitives(std::vector<const Primitive*>& primitives)
{
	DragUtilities::getPrimitivesConst(this, primitives);

	if (Humanoid* h = Humanoid::modelIsCharacter(this))
	{
		h->getCameraIgnorePrimitives(primitives);
	}
}



} // namespace

// Ours only (not in the 2016 file)
namespace RBX {
// FUNCTION: PLAYER 0x006d1ba0
// FUNCTION: STUDIO 0x00817350
//- G3D::CoordinateFrame ModelInstance::getModelInPrimary() const
//- {
//- STUB(0x817350);
//- return G3D::CoordinateFrame();
//- }

// FUNCTION: PLAYER 0x006d1b70
// FUNCTION: STUDIO 0x00817320
//- void ModelInstance::setModelInPrimary(G3D::CoordinateFrame value)
//- {
//- STUB(0x817320);
//- }

void ModelInstance::breakJoints_2013()
{
	STUB(0x7f000042);
}

void ModelInstance::makeJoints_2013()
{
	STUB(0x7f000044);
}

void ModelInstance::moveToPointAndJoin(G3D::Vector3 arg1)
{
	STUB(0x7f000045);
}

void ModelInstance::moveTo(G3D::Vector3 arg1)
{
	STUB(0x7f000046);
}

void ModelInstance::moveTo_2013(G3D::Vector3 arg1)
{
	STUB(0x7f000047);
}
}
