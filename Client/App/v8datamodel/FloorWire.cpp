/* FloorWire.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
#include "stdafx.h"
#include "V8DataModel/ContentIdProperty.h"

#include "V8DataModel/FloorWire.h"
#include "Gui/Adorn.h"
//- #include "GfxBase/TextureProxyBase.h"
#include "reflection/reflection.h"
#include "Util/ContentId.h"
#include "V8DataModel/Camera.h"
#include "V8DataModel/DataModel.h"
#include "V8DataModel/Filters.h"
#include "V8DataModel/GuiBase3d.h"
#include "V8DataModel/PartInstance.h"
#include "V8DataModel/TextureTrail.h"
#include "V8DataModel/Workspace.h"
#include "V8Tree/Service.h"
#include "V8World/ContactManager.h"
#include "V8World/World.h"
#include "decomp.h"
#include "decomp.h"


// Reflection descriptors, from the 2013 initializers
namespace RBX {
static Reflection::RefPropDescriptor<FloorWire, RBX::PartInstance> prop_From("From", "Data", &FloorWire::getFrom, &FloorWire::setFrom);
static Reflection::RefPropDescriptor<FloorWire, RBX::PartInstance> prop_To("To", "Data", &FloorWire::getTo, &FloorWire::setTo);
static Reflection::PropDescriptor<FloorWire, RBX::TextureId> prop_Texture("Texture", "Appearance", &FloorWire::getTexture, &FloorWire::setTexture);
static Reflection::PropDescriptor<FloorWire, G3D::Vector2> prop_TextureSize("TextureSize", "Appearance", &FloorWire::getTextureSize, &FloorWire::setTextureSize);
static Reflection::PropDescriptor<FloorWire, float> prop_Velocity("Velocity", "Data", &FloorWire::getVelocity, &FloorWire::setVelocity);
static Reflection::PropDescriptor<FloorWire, float> prop_StudsBetweenTextures("StudsBetweenTextures", "Data", &FloorWire::getStudsBetweenTextures, &FloorWire::setStudsBetweenTextures);
static Reflection::PropDescriptor<FloorWire, float> prop_CycleOffset("CycleOffset", "Data", &FloorWire::getCycleOffset, &FloorWire::setCycleOffset);
static Reflection::PropDescriptor<FloorWire, float> prop_WireRadius("WireRadius", "Data", &FloorWire::getWireRadius, &FloorWire::setWireRadius);
}

namespace RBX {

const char* const sFloorWire = "FloorWire";
const float FloorWire::kMinDistanceFromBlocks = 0.2f;
const int FloorWire::kMaxSegments = 7;









// FUNCTION: PLAYER 0x0093ba20
// FUNCTION: STUDIO 0x00964ff0
FloorWire::FloorWire()
	: DescribedCreatable<FloorWire, GuiBase3d, sFloorWire>(sFloorWire),
		textureSize(1, 1),
		velocity(2.0f),
		studsBetweenTextures(4.0f),
		cycleOffset(0.0f),
		wireRadius(.0625)
{
}

// FUNCTION: PLAYER 0x0093b2e0
// FUNCTION: STUDIO 0x009648c0
void FloorWire::setFrom(PartInstance* value) {
	setPartInstance(from, value, prop_From);
}

PartInstance* FloorWire::getFrom() const {
	return from.lock().get();
}

// FUNCTION: PLAYER 0x0093b300
// FUNCTION: STUDIO 0x009648e0
void FloorWire::setTo(PartInstance* value) {
	setPartInstance(to, value, prop_To);
}

PartInstance* FloorWire::getTo() const {
	return to.lock().get();
}

void FloorWire::setTexture(TextureId texture) {
	this->texture = texture;
}

TextureId FloorWire::getTexture() const {
	return texture;
}

void FloorWire::setTextureSize(Vector2 textureSize) {
	this->textureSize.x = textureSize.x;
	this->textureSize.y = textureSize.y;
}

Vector2 FloorWire::getTextureSize() const {
	return textureSize;
}

void FloorWire::setVelocity(float velocity) {
	this->velocity = velocity;
}

float FloorWire::getVelocity() const {
	return velocity;
}

void FloorWire::setStudsBetweenTextures(float spacing) {
	if (spacing > 0)
	{
		this->studsBetweenTextures = spacing;
	}
	raisePropertyChanged(RBX::prop_StudsBetweenTextures);
}

float FloorWire::getStudsBetweenTextures() const {
	return studsBetweenTextures;
}

void FloorWire::setCycleOffset(float cycleOffset) {
	this->cycleOffset = cycleOffset;
}

float FloorWire::getCycleOffset() const {
	return cycleOffset;
}

// FUNCTION: PLAYER 0x0093a410
// FUNCTION: STUDIO 0x00963960
void FloorWire::setWireRadius(float wireRadius)
{
	this->wireRadius = wireRadius;
}

// FUNCTION: PLAYER 0x0093a430
// FUNCTION: STUDIO 0x009c2b00
float FloorWire::getWireRadius() const
{
	return wireRadius;
}

void FloorWire::render3dAdorn(Adorn *adorn) {
	shared_ptr<PartInstance> from(this->from.lock());
	shared_ptr<PartInstance> to(this->to.lock());
	if (!from.get() || !to.get()) {
		return;
	}

	Workspace* workspace = ServiceProvider::find<Workspace>(this);
	if (!workspace) {
		return;
	}

	const Camera* camera = workspace->getConstCamera();
	if (!camera) {
		return;
	}

	if (!DataModel::get(from.get()) || !DataModel::get(to.get())) {
		return;
	}

	std::vector<Vector3> trailSegments;
	buildTrailSegments(workspace, from, to, &trailSegments);
	drawSegments(workspace, camera, trailSegments, adorn);
}

void FloorWire::setPartInstance(weak_ptr<PartInstance>& data,
		PartInstance* newValue, const PartProp& prop) {
	if(data.lock().get() != newValue){
		data = shared_from(newValue);
		raisePropertyChanged(prop);
	}
}

void FloorWire::computeSurfacePosition(const shared_ptr<PartInstance>& part,
		const RbxRay& ray, Vector3* out) {
	int surfaceId;
	Surface surface = part->getSurface(ray, surfaceId);

	if (surface.getPartInstance() == NULL) {
		return;
	}

	const Vector3 halfPartSize(part->getPartSizeUi() / 2);
	Vector3 offset(0, 0, 0);
	switch (surface.getNormalId()) {
		case NORM_X:
			offset.x = halfPartSize.x + kMinDistanceFromBlocks;
			break;
		case NORM_Y:
			offset.y = halfPartSize.y + kMinDistanceFromBlocks;
			break;
		case NORM_Z:
			offset.z = halfPartSize.z + kMinDistanceFromBlocks;
			break;
		case NORM_X_NEG:
			offset.x = -halfPartSize.x - kMinDistanceFromBlocks;
			break;
		case NORM_Y_NEG:
			offset.y = -halfPartSize.y - kMinDistanceFromBlocks;
			break;
		case NORM_Z_NEG:
			offset.z = -halfPartSize.z - kMinDistanceFromBlocks;
			break;
        default:
            break;
	}

	(*out) = part->getCoordinateFrame().pointToWorldSpace(offset);
}

bool FloorWire::incrementalBuildSegments(const Workspace* workspace,
		const ContactManager* contactManager, const Vector3& dest,
		bool moveInX, std::vector<Vector3>* out) {
	const Vector3& source(out->back());
	const Vector3 deltaGoal = dest - source;

	// if the xz distance is small, declare the path complete
	if ((source.xz() - dest.xz()).length() < 2 * kMinDistanceFromBlocks) {
		return true;
	}

	// if the path is too long, give up
	if (out->size() > kMaxSegments) {
		return false;
	}

	// if we need to move in the x/z direction, and there is no more space
	// to move in that dimension, and we aren't close enough to be completed
	// (see above check) then give up.
	if ((moveInX && fabs(deltaGoal.x) < kMinDistanceFromBlocks) ||
			(!moveInX && fabs(deltaGoal.z) < kMinDistanceFromBlocks)) {
		return false;
	}

	// cast a ray in the dx or dz direction
	RbxRay hitRay(source, Vector3(moveInX ? deltaGoal.x : 0, 0, !moveInX ? deltaGoal.z : 0));

	Vector3 hitPoint;
	FilterHumanoidParts filterHumanoidParts;
	Primitive* hitPrimitive = contactManager->getHit(hitRay,
			NULL, &filterHumanoidParts,
			hitPoint);

	float achievableDelta = moveInX ? deltaGoal.x : deltaGoal.z;
	if (hitPrimitive) {
		if (moveInX) {
			achievableDelta = hitPoint.x - source.x;
		} else {
			achievableDelta = hitPoint.z - source.z;
		}
		if (achievableDelta > 0) {
			achievableDelta -= kMinDistanceFromBlocks;
		} else {
			achievableDelta += kMinDistanceFromBlocks;
		}
	}

	// if we need to move in the x/z direction, but there is a very close
	// object in that direction, then give up.
	if (fabs(achievableDelta) < 2 * kMinDistanceFromBlocks) {
		return false;
	}

	if (moveInX) {
		out->push_back(Vector3(achievableDelta, 0, 0) + source);
	} else {
		out->push_back(Vector3(0, 0, achievableDelta) + source);
	}

	return incrementalBuildSegments(workspace, contactManager, dest, !moveInX, out);
}

void FloorWire::buildTrailSegments(const Workspace* workspace,
		const shared_ptr<PartInstance>& from,
		const shared_ptr<PartInstance>& to,
		std::vector<Vector3>* out) {
	STUB(0x7d000095);
}

void FloorWire::drawSegments(const Workspace* workspace, const Camera* camera,
		const std::vector<Vector3>& segments, Adorn* adorn) {
	STUB(0x7d000094);
}

}