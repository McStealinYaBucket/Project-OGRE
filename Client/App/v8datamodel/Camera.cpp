/* Camera.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
#include "stdafx.h"

#include "V8DataModel/Camera.h"
#include "V8DataModel/Workspace.h"
#include "V8DataModel/GameBasicSettings.h"
#include "V8DataModel/PartInstance.h"
#include "v8datamodel/GuiService.h"
#include "v8datamodel/UserInputService.h"
#include "V8DataModel/DataModel.h"
#include "FastLog.h"
LOGGROUP(UserInputProfile)
#include "Tool/ToolsArrow.h" // only needed for STUDIO_CAMERA_CONTROL_SHORTCUTS
#include "Humanoid/Humanoid.h"
#include "V8World/ContactManager.h"
#include "V8World/World.h"
#include "V8World/Tolerance.h"
#include "V8Kernel/Constants.h"
#include "Util/Math.h"
#include "Util/CameraSubject.h"
#include "V8DataModel/ICharacterSubject.h"
#include "Util/NavKeys.h"
#include "Network/Players.h"
#include "FastLog.h"
#include "v8datamodel/UserController.h"
#include "Util/UserInputBase.h"
#include "v8datamodel/GameBasicSettings.h"
#include "FastLog.h"

#include <algorithm>
#include "RbxG3D/Frustum.h"
#include <math.h>
#include "reflection/enumconverter.h"
#include "Util/FastFlags.h"
#include "V8DataModel/Humanoid.h"
#include "decomp.h"
#include "V8Tree/Instance.h"
#include "decomp.h"

// Descriptors read from the 2013 initializers
namespace RBX {
static Reflection::EventDesc<Camera, void()> event_InterpolationFinished(&Camera::interpolationFinishedSignal, "InterpolationFinished", Security::None);
static Reflection::EventDesc<Camera, void(bool)> event_FirstPersonTransition(&Camera::firstPersonTransitionSignal, "FirstPersonTransition", "entering", Security::RobloxPlace);
}


// Reflection descriptors, from the 2013 initializers
namespace RBX {
static Reflection::EnumPropDescriptor<Camera, RBX::Camera::CameraType> desc_cameraType("CameraType", "Camera", &Camera::getCameraType, &Camera::setCameraType);
static Reflection::PropDescriptor<Camera, G3D::CoordinateFrame> desc_CoordFrame("CoordinateFrame", "Data", &Camera::getCameraCoordinateFrame, &Camera::setCameraCoordinateFrame);
static Reflection::PropDescriptor<Camera, G3D::CoordinateFrame> desc_Focus("Focus", "Data", &Camera::getCameraFocus, &Camera::setCameraFocus);
static Reflection::PropDescriptor<Camera, G3D::CoordinateFrame> desc_focus("focus", "Data", &Camera::getCameraFocus, &Camera::setCameraFocus, Reflection::PropertyDescriptor::Attributes::deprecated(desc_Focus, Reflection::PropertyDescriptor::UI));
static Reflection::PropDescriptor<Camera, float> desc_FieldOfView("FieldOfView", "Data", &Camera::getFieldOfViewDegrees, &Camera::setFieldOfViewDegrees);
static Reflection::RefPropDescriptor<Camera, RBX::Instance> cameraSubjectProp("CameraSubject", "Camera", &Camera::getCameraSubjectInstanceDangerous, &Camera::setCameraSubject);
static Reflection::BoundFuncDesc<Camera, void(float)> func_setroll(&Camera::setRoll, "SetRoll", "rollAngle", Security::None);
static Reflection::BoundFuncDesc<Camera, float()> func_getroll(&Camera::getRollSlow, "GetRoll", Security::None);
static Reflection::BoundFuncDesc<Camera, float()> func_getTiltSpeed(&Camera::getTiltSpeed, "GetTiltSpeed", Security::None);
static Reflection::BoundFuncDesc<Camera, float()> func_getPanSpeed(&Camera::getPanSpeed, "GetPanSpeed", Security::None);
static Reflection::BoundFuncDesc<Camera, void(RBX::Camera::CameraPanMode)> func_setCameraPanMode(&Camera::setCameraPanMode_reflected, "SetCameraPanMode", "mode", (RBX::Camera::CameraPanMode)0, Security::None);
static Reflection::BoundFuncDesc<Camera, bool(float)> func_zoom(&Camera::zoom, "Zoom", "distance", Security::RobloxScript);
static Reflection::BoundFuncDesc<Camera, void(int)> func_panUnits(&Camera::panUnits, "PanUnits", "units", Security::None);
static Reflection::BoundFuncDesc<Camera, bool(int)> func_tiltUnits(&Camera::tiltUnits, "TiltUnits", "units", Security::None);
static Reflection::BoundFuncDesc<Camera, void(G3D::CoordinateFrame, G3D::CoordinateFrame, float)> func_interpolateCamera(&Camera::beginCameraInterpolation, "Interpolate", "endPos", "endFocus", "duration", Security::None);
}

FASTFLAG(FlyCamOnRenderStep)
FASTFLAG(UserBetterInertialScrolling)


namespace RBX {

const char* const  sCamera = "Camera";

const char *const category_Camera = "Camera";














namespace Reflection {
// FUNCTION: PLAYER 0x006b7be0
// FUNCTION: STUDIO 0x006fb220
template<>
EnumDesc<Camera::CameraType>::EnumDesc()
	: EnumDescriptor("CameraType", typeid(Camera::CameraType))
{
	addPair(Camera::FIXED_CAMERA, "Fixed");
	addPair(Camera::WATCH_CAMERA, "Watch");
	addPair(Camera::ATTACH_CAMERA, "Attach");
	addPair(Camera::TRACK_CAMERA, "Track");
	addPair(Camera::FOLLOW_CAMERA, "Follow");
	addPair(Camera::CUSTOM_CAMERA, "Custom");
	addPair(Camera::LOCKED_CAMERA, "Scriptable");
}

// FUNCTION: PLAYER 0x006b7d40
// FUNCTION: STUDIO 0x006fb380
template<>
EnumDesc<Camera::CameraMode>::EnumDesc()
	: EnumDescriptor("CameraMode", typeid(Camera::CameraMode))
{
	addPair(Camera::CAMERAMODE_CLASSIC, "Classic");
	addPair(Camera::CAMERAMODE_LOCKFIRSTPERSON, "LockFirstPerson");
}

// FUNCTION: PLAYER 0x006b7e50
// FUNCTION: STUDIO 0x006fb490
template<>
EnumDesc<Camera::CameraPanMode>::EnumDesc()
	: EnumDescriptor("CameraPanMode", typeid(Camera::CameraPanMode))
{
	addPair(Camera::CAMERAPANMODE_CLASSIC, "Classic");
	addPair(Camera::CAMERAPANMODE_EDGEBUMP, "EdgeBump");
}

template<>
RBX::Camera::CameraPanMode& Variant::convert<RBX::Camera::CameraPanMode>(void)
{
	return genericConvert<RBX::Camera::CameraPanMode>();
}
}//namespace Reflection

template<>
bool RBX::StringConverter<RBX::Camera::CameraPanMode>::convertToValue(const std::string& text, RBX::Camera::CameraPanMode& value)
{
	if(text.find("Classic") != std::string::npos){
		value = RBX::Camera::CAMERAPANMODE_CLASSIC;
		return true;
	}
	if(text.find("EdgeBump") != std::string::npos){
		value = RBX::Camera::CAMERAPANMODE_EDGEBUMP;
		return true;
	}
	return false;
}

////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////

static const float defaultFieldOfView = G3D::toRadians(70.0f);

float Camera::CameraKeyMoveFactor = 1.5f;
float Camera::CameraMouseWheelMoveFactor = 15.0f;
float Camera::CameraShiftKeyMoveFactor = .2f;

// STUB: STUDIO 0x006ff1a0
Camera::Camera()
	: camInterpolation(CAM_INTERPOLATION_NONE)
	, cameraFocus(CoordinateFrame(Vector3(0, 0, -5)))
	, interpolationDuration(0.0f)
	, interpolationTime(-1.0f)
	, cameraType(FIXED_CAMERA)
	, unk1a8(5000.0f)
	, fieldOfView(defaultFieldOfView)
	, roll(0.0f)
	, panSpeed(0.0f)
	, tiltSpeed(0.0f)
	, cameraPanMode(CAMERAPANMODE_CLASSIC)
	, imagePlaneDepth(1.0f / (2.0f * tanf(defaultFieldOfView * 0.5f)))
	, currentCameraHistoryPosition(-1)
	, lastHistoryPushTime(0.0)
{
	setName("Camera");
	CoordinateFrame c(Vector3(0, 20, 20));
	c.lookAt(Vector3::zero());
	cameraCoord = c;
}

// FUNCTION: PLAYER 0x006bbd50
// FUNCTION: STUDIO 0x006ff820
bool Camera::askSetParent(const Instance* instance) const
{
	return Instance::fastDynamicCast<Workspace>(instance)!=NULL;
}

// static
float Camera::getNewZoomDistance(float currentDistance, float in)
{
	static const float ZOOM_FACTOR = 0.25f;						// unitless
	float answer;

	if (in > 0.0f) {
		answer = std::max((currentDistance / (1.0f + ZOOM_FACTOR*in)), Camera::distanceMin());
	}
	else if (in < 0.0f) {
		answer = std::min((currentDistance * (1.0f - ZOOM_FACTOR*in)), Camera::distanceMax());
	}
	else {
		answer = currentDistance;
	}
	return answer;
}



bool Camera::isCharacterCamera() const
{
	return	(	
				(cameraSubject.get() != NULL)
				&&	((cameraType == Camera::FOLLOW_CAMERA) || (cameraType == Camera::ATTACH_CAMERA) || 
				     (cameraType == Camera::TRACK_CAMERA) || (cameraType == Camera::CUSTOM_CAMERA))
			);
}

bool Camera::isFirstPersonCamera() const
{
	if(ICharacterSubject* charSubject = dynamic_cast<ICharacterSubject*>(cameraSubject.get()))
		return charSubject->isFirstPerson();
	return false;
}

bool Camera::isPartVisibleFast(const PartInstance& part, const ContactManager& contactManager, const HitTestFilter* filter) const
{
	Vector3 hitPoint;
	std::vector<const Primitive*> ignorePrims;

	CoordinateFrame cframe = cameraCoord;

	Vector3 direction = (part.getCoordinateFrame().translation - cframe.translation) * 2;
	RbxRay ray = RbxRay::fromOriginAndDirection(cframe.translation, direction);
	if (Primitive* hitPrim = contactManager.getHit(ray, &ignorePrims, filter, hitPoint) )
		return hitPrim == part.getConstPartPrimitive();

	return false;
}

bool Camera::isPartInFrustum(const PartInstance& part) const
{
	RBX::Frustum fr( frustum() );
	if(!part.containedByFrustum(fr))
		return false;

	return true;
}

bool Camera::isLockedToFirstPerson() const
{
	if(ICharacterSubject* charSubject = dynamic_cast<ICharacterSubject*>(cameraSubject.get()))
			return charSubject->getCameraMode() == CAMERAMODE_LOCKFIRSTPERSON;
	return false;
}

// STUB: PLAYER 0x006b8170
// STUB: STUDIO 0x006fb7b0
void Camera::onHeartbeat(const Heartbeat& event)
{
	if (interpolationTime >= interpolationDuration)
        signalInterpolationDone();
		
	CameraSubject* subject = getCameraSubject();
	if (subject != NULL && cameraType != Camera::LOCKED_CAMERA && cameraType != Camera::CUSTOM_CAMERA)
		subject->onCameraHeartbeat(cameraCoord.translation, cameraFocus.translation);
	else if(RBX::GameBasicSettings::singleton().inStudioMode()) // only do camera interpolation if we are currently using studio
    {
		if( (cameraCoordGoal != cameraCoord) && (cameraFocus != cameraFocusGoal) && camInterpolation == CAM_INTERPOLATION_CONSTANT_SPEED )
        {
			fixedSpeedInterpolateCamera(event.wallStep);
        }
        

    }
}

void Camera::signalInterpolationDone()
{
    camInterpolation = CAM_INTERPOLATION_NONE;
    interpolationTime = -1.f;
    interpolationFinishedSignal();
}

ICameraOwner* Camera::getCameraOwner()
{
	Instance* parent = this;
	while ((parent = parent->getParent())) {
		if (ICameraOwner* owner = dynamic_cast<ICameraOwner*>(parent)) {
			return owner;
		}
	}
	return NULL;
}
// this method will push the current camera data onto a stack, so we can have a camera history! (this will only work in studio with [] keys)
void Camera::pushCameraHistoryStack() 
{
	if(RBX::Time::nowFastSec() - lastHistoryPushTime < 0.5f) // don't update history too fast
		return;

	std::pair<CoordinateFrame,CoordinateFrame> newPair(cameraCoord,cameraFocus);
	if(currentCameraHistoryPosition >= 0 && (unsigned)currentCameraHistoryPosition < cameraHistoryStack.size() &&
		cameraHistoryStack.at(currentCameraHistoryPosition) == newPair) // don't want to push the same thing in history twice
		return;

	lastHistoryPushTime = RBX::Time::nowFastSec();

	if(currentCameraHistoryPosition >= 0 )
	{
		currentCameraHistoryPosition++;
		cameraHistoryStack.insert(cameraHistoryStack.begin() + currentCameraHistoryPosition,newPair);
	}
	else
	{
		currentCameraHistoryPosition = 0;
		cameraHistoryStack.push_back(newPair);
	}


	if(cameraHistoryStack.size() > 50) // can't maintain all history forever, need to remove oldest
	{
		cameraHistoryStack.erase(cameraHistoryStack.begin() + cameraHistoryStack.size() - 1);
		currentCameraHistoryPosition--;
	}
}

std::pair<CoordinateFrame,CoordinateFrame> Camera::popCameraHistoryStack(bool backward)
{
	if(cameraHistoryStack.size() > 0)
	{
		std::pair<CoordinateFrame,CoordinateFrame> cameraFrameReturn;
		if(currentCameraHistoryPosition < 0)
		{
			cameraFrameReturn = cameraHistoryStack.back();
			currentCameraHistoryPosition = cameraHistoryStack.size() - 1;
		}
		else
		{
			if(backward && currentCameraHistoryPosition > 0)
				currentCameraHistoryPosition--;
			else if(!backward && (unsigned)currentCameraHistoryPosition < (cameraHistoryStack.size() - 1) )
				currentCameraHistoryPosition++;

			cameraFrameReturn = cameraHistoryStack.at(currentCameraHistoryPosition);
		}
		return cameraFrameReturn;
	}
	return std::pair<CoordinateFrame,CoordinateFrame>(CoordinateFrame(),CoordinateFrame());
}

void Camera::stepCameraHistoryForward()
{
	if(isCharacterCamera())
		return;

	std::pair<CoordinateFrame,CoordinateFrame> newerCameraData = popCameraHistoryStack(false);
	if(newerCameraData != std::pair<CoordinateFrame,CoordinateFrame>(CoordinateFrame(),CoordinateFrame()))
	{
		setCameraCoordinateFrame(newerCameraData.first);
		setCameraFocus(newerCameraData.second);
	}
}
	
void Camera::stepCameraHistoryBackward()
{
	if(isCharacterCamera())
		return;

	std::pair<CoordinateFrame,CoordinateFrame> olderCameraData = popCameraHistoryStack(true);
	if(olderCameraData != std::pair<CoordinateFrame,CoordinateFrame>(CoordinateFrame(),CoordinateFrame()))
	{
		setCameraCoordinateFrame(olderCameraData.first);
		setCameraFocus(olderCameraData.second);
	}
}


void Camera::updateFocus()
{
	if (cameraSubject.get())
	{
		setCameraFocusWithoutPropertyChange( getCameraSubject()->getRenderLocation() );
	}
}

// when camera goals are different than the actual camera, this function will attempt to
// move the camera smoothly thru the space


















// TODO: Expose this somehow to lua
// moves the camera from one position to another at a constant rate, not over a constant time period
// STUB: PLAYER 0x006b5920
// STUB: STUDIO 0x006f9070
void Camera::fixedSpeedInterpolateCamera(double elapsedTime)
{
	RBXASSERT(camInterpolation == CAM_INTERPOLATION_CONSTANT_SPEED);

	double percentOfDist = elapsedTime * interpolationSpeed();
	if((cameraCoordGoal.translation - cameraCoord.translation).magnitude() > 0.1)
	{
		if(percentOfDist < 1.0f)
		{
			Vector3 cameraCoordDiff = cameraCoordGoal.translation - cameraCoord.translation;
			cameraCoord.translation += (cameraCoordDiff * percentOfDist);
		}
		else
			setCameraCoordinateFrame(cameraCoordGoal);
	}
	else if(cameraCoord != cameraCoordGoal)
		setCameraCoordinateFrame(cameraCoordGoal);
	if((cameraFocusGoal.translation - cameraFocus.translation).magnitude() > 0.1)
	{
		if(percentOfDist < 1.0f)
		{
			Vector3 cameraFocusDiff = cameraFocusGoal.translation - cameraFocus.translation;
			cameraFocus.translation += (cameraFocusDiff * percentOfDist);
		}
		else
			setCameraFocusOnly(cameraFocusGoal);
	}
	else if(cameraFocus != cameraFocusGoal)
		setCameraFocusOnly(cameraFocusGoal);
}
// STUB: PLAYER 0x006b3de0
// STUB: STUDIO 0x006f7590
// begin moving the camera from the current coordinates to endPos and focused on endFocus while taking duration seconds to move there
void Camera::beginCameraInterpolation(CoordinateFrame endPos, CoordinateFrame endFocus, float duration)
{
    {
        RBXASSERT(duration > 0.f);
        RBXASSERT(cameraType == Camera::LOCKED_CAMERA);	// camera must be scriptable
        
        if (duration <= 0.f)
        {
            throw std::runtime_error("Interpolation time must be positive.");
        }
        if (cameraType != Camera::LOCKED_CAMERA)
        {
            throw std::runtime_error("Attempted to use interpolation with a camera mode other than scriptable.");
        }
        
        camInterpolation = CAM_INTERPOLATION_CONSTANT_TIME;
        interpolationDuration = duration;
        interpolationTime = 0.f;
        
        cameraCoordGoal = endPos;
        cameraFocusGoal = endFocus;
        cameraCoordPrev = cameraCoord;
        cameraFocusPrev = cameraFocus;
    }

}

void Camera::step(double elapsedTime)
{
	STUB(0x7d0001ae);
}

void Camera::stepSubject()
{
	STUB(0x7d0001ad);
}

void Camera::zoomOut(CoordinateFrame& cameraPos, CoordinateFrame& cameraFocus, float currentFocusToCameraDistance)
{
	currentFocusToCameraDistance *= 2.0f;

	currentFocusToCameraDistance = std::max(Camera::distanceMin(), currentFocusToCameraDistance);
	currentFocusToCameraDistance = std::min(Camera::distanceMax(), currentFocusToCameraDistance);

	setDistanceFromTarget(currentFocusToCameraDistance, cameraPos, cameraFocus);
}


void Camera::lerpToExtents(const Extents& extents)
{
	STUB(0x7d0001ac);
}

void Camera::tryZoomExtents(const Extents& extents)
{
	Vector3 extentsSize = extents.size();
	float largestSize = extentsSize.x;
	if ( extentsSize.y > largestSize )
		largestSize = extentsSize.y;
	if( extentsSize.z > largestSize )
		largestSize = extentsSize.z;
    
    // we are looking at an infinitely small point in space
    // camera will display white if we don't give it some
    // volume (otherwise focus == camera position)
    if(largestSize <= 0)
        largestSize = 1;
    
    // do this before getting lookdir, otherwise if
    // focus.translation == coord.translation we get a nan vector
    setCameraFocus(CoordinateFrame(cameraFocus.rotation,extents.center()));

	Vector3 lookDir = (cameraCoord.translation - cameraFocus.translation).unit();
    setCameraCoordinateFrame(CoordinateFrame(cameraCoord.rotation,extents.center() + (lookDir * largestSize)));
}
// STUB: PLAYER 0x006b8a40
void Camera::zoomExtents(const ModelInstance* model, ZoomType zoomType)
{
	Extents extents = model->computeExtentsWorld();
	extents = extents.clampInsideOf(Tolerance::maxExtents());

	zoomExtents(extents, zoomType);
}
void Camera::zoomExtents(const Extents& extents, ZoomType zoomType)
{
	stopInterpolation();

	Vector3 delta = Vector3::zero();

	if (cameraType == Camera::FIXED_CAMERA)
	{
		Vector3 newFocus = extents.center();
		delta = newFocus - cameraFocus.translation;

		setCameraFocus(CoordinateFrame(cameraFocus.rotation,cameraFocus.translation + delta) );
		setCameraCoordinateFrame(CoordinateFrame(cameraCoord.rotation,cameraCoord.translation + delta) );
	}

	float min = distanceMin();
	float max = distanceMax();

	float cameraToFocus = cameraToFocusDistance();

	if (zoomType == ZOOM_OUT_ONLY)
	{
		min = std::max(min, cameraToFocus);	
		max = std::max(max, cameraToFocus);
	}




















































































































































	const float current = std::min(max, std::max(min, cameraToFocus));
	RBXASSERT(G3D::isFinite(current));

	if (G3D::isFinite(min) && G3D::isFinite(current) && G3D::isFinite(max))
	{
		tryZoomExtents(extents);
		hasFocalObject = true;
	}

	pushCameraHistoryStack();
}
bool Camera::zoomExtents()
{
	if (ICameraOwner* owner = getCameraOwner()) 
	{
		zoomExtents(owner->getCameraOwnerModel(), ZOOM_IN_OR_OUT);
		return true;
	}
	else
		return false;
}


// FUNCTION: PLAYER 0x006b4030
// FUNCTION: STUDIO 0x006f77e0
bool Camera::canZoom(bool inwards) const
{
	if (cameraType == Camera::LOCKED_CAMERA)
		return false;
	
	if (!hasFocalObject) // If we're not focusing on a specific object, we should be able to zoom anywhere
		return true;

	return inwards
		? (cameraToFocusDistance() > Camera::distanceMin())
		: (cameraToFocusDistance() < Camera::distanceMax());
}

// only updates the goal
// 
bool Camera::setDistanceFromTarget(float newDistance)
{
	return setDistanceFromTarget(newDistance, cameraCoord, cameraFocus);
}

bool Camera::setDistanceFromTarget(float newDistance, CoordinateFrame& newCameraPos, const CoordinateFrame& newCameraFocus)
{
	const Vector3 coordToFocus = newCameraFocus.translation - newCameraPos.translation;
	const float currentDistance = coordToFocus.magnitude();
	const float min = Camera::distanceMin();
	const float max = Camera::distanceMax();
	if ((newDistance < min) && (currentDistance == min)) {
		return false;
	}
	if ((newDistance > max) && (currentDistance == max)) {
		return false;
	}
	newDistance = std::max(min, newDistance);
	newDistance = std::min(max, newDistance);
	newCameraPos = CoordinateFrame(newCameraPos.rotation, newCameraFocus.translation - (newDistance * (coordToFocus / currentDistance)) );
	return true;
}
void Camera::onMousePan(const Vector2& wrapMouseDelta)
{
	if (cameraType != Camera::LOCKED_CAMERA)
	{
		tiltRadians(Math::degreesToRadians(-0.3f * wrapMouseDelta.y));
		panRadians(Math::degreesToRadians(-0.4f * wrapMouseDelta.x));
	}
}
void Camera::onMouseTrack(const Vector2& wrapMouseDelta)
{
	if (cameraType != Camera::LOCKED_CAMERA)
	{
        // Track camera by 5% of total pixels moved by the mouse.
        const float kCameraTrackModifer = 0.05f;
        // Translate by the Camera y-direction.
        Vector3 vec = cameraCoord.rotation.column(1);
        vec.unitize();
        cameraCoord.translation += vec * wrapMouseDelta.y * kCameraTrackModifer;
        cameraFocus.translation += vec * wrapMouseDelta.y * kCameraTrackModifer;
        // Translate by the Camera x-direction.
        vec = cameraCoord.rotation.column(0);
        vec.unitize();
        cameraCoord.translation -= vec * wrapMouseDelta.x * kCameraTrackModifer;
        cameraFocus.translation -= vec * wrapMouseDelta.x * kCameraTrackModifer;
	}
}
// STUB: PLAYER 0x006b4f00
// FUNCTION: STUDIO 0x006f8670
//////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////
void Camera::setCameraType(Camera::CameraType value)
{
	if (cameraType != value)
	{
		stopInterpolation();
		cameraType = value;
		raisePropertyChanged(desc_cameraType);
	}
	if (cameraType != Camera::LOCKED_CAMERA)
		roll = 0; // no rolling for most camera types for now
}
// FUNCTION: PLAYER 0x006b9970
// FUNCTION: STUDIO 0x006fcef0
void Camera::setCameraSubject(Instance* newSubject)
{
	if ( (newSubject != cameraSubject.get()) &&	dynamic_cast<CameraSubject*>(newSubject) )
	{
		if(ICharacterSubject* charSubject = dynamic_cast<ICharacterSubject*>(cameraSubject.get()))
			charSubject->tellCameraSubjectDidChange(cameraSubject,shared_from(newSubject));
		cameraSubject = shared_from(newSubject);
		// this is to help when people set the camera back to the character, instead of the humanoid (control schemes can't interface with camera otherwise)
		shared_ptr<RBX::Instance> potentialHuman = shared_from(cameraSubject->findFirstChildByName("Humanoid"));
		if(potentialHuman &&  Instance::fastDynamicCast<RBX::Humanoid>(potentialHuman.get()))
			cameraSubject = potentialHuman;
		raisePropertyChanged(cameraSubjectProp);
	}
}
Instance* Camera::getCameraSubjectInstanceDangerous() const	// for reflection
{
	return cameraSubject.get();
}
const CameraSubject* Camera::getConstCameraSubject() const
{ 
	const Instance* i = cameraSubject.get();
	if (i) {
		const CameraSubject* answer = dynamic_cast<const CameraSubject*>(i);
		RBXASSERT(answer);
		return answer;
	}
	else {
		return NULL;
	}
}

CameraSubject* Camera::getCameraSubject()
{
	return const_cast<CameraSubject*>(getConstCameraSubject());
}

// Would rather provide an overloaded function but the compiler can't disambiguate for our Reflection PropDescriptor
void Camera::setCameraFocusAndMaintainFocus(const CoordinateFrame& value, bool maintainFocusOnPoint)
{
	setCameraFocus(value);
	// If there is an object that we're focusing on and we want it to stay our focal point, assign here (thus allowing us to rotate around)
	hasFocalObject = maintainFocusOnPoint;
}

void Camera::setCameraFocusOnly(const CoordinateFrame& value)
{
	if (value != cameraFocus)
	{
		cameraFocus = value;
		raisePropertyChanged(desc_Focus);
	}
}

void Camera::setCameraFocusOnlyWithoutPropertyChange(const CoordinateFrame& value)
{
	if (value != cameraFocus)
	{
		cameraFocus = value;
	}
}

void Camera::setCameraFocus(const CoordinateFrame& value)
{
	if (value != cameraFocus)
	{
		interpolationDuration = 0.f;
		camInterpolation = CAM_INTERPOLATION_NONE;

		cameraFocus = value;
		cameraFocusGoal = value;
		raisePropertyChanged(desc_Focus);
	}
}

void Camera::setCameraFocusWithoutPropertyChange(const CoordinateFrame& value)
{
	if (value != cameraFocus)
	{
		interpolationDuration = 0.f;
		camInterpolation = CAM_INTERPOLATION_NONE;

		cameraFocus = value;
		cameraFocusGoal = value;
	}
}


// STUB: PLAYER 0x006b5e10
// STUB: STUDIO 0x006f9560
void Camera::setFieldOfViewDegrees(float value)
{
	float clampedValue = G3D::clamp(value,1.0f,120.0f); // anything above or below this range is not compatible with the camera
	if(clampedValue != value)
		StandardOut::singleton()->printf(MESSAGE_WARNING, "FieldOfView set out of range, should be between %f and %f, setting to %f",1.0f,120.0f,clampedValue);

	clampedValue = G3D::toRadians(clampedValue);
	if(clampedValue != fieldOfView)
	{
		fieldOfView = clampedValue;
		imagePlaneDepth = 1.0f / (2.0f * tanf(fieldOfView / 2.0f));
		raisePropertyChanged(desc_FieldOfView);
	}
}

// FUNCTION: PLAYER 0x006b4300
// FUNCTION: STUDIO 0x006f7ab0
float Camera::getRollSlow()
{
	return roll;
}

void Camera::setCameraLerpGoals(const CoordinateFrame& cameraCoordValue, const CoordinateFrame& cameraFocusValue)
{
	cameraCoordGoal = cameraCoordValue;
	cameraFocusGoal = cameraFocusValue;
}

void Camera::stopInterpolation()
{
	camInterpolation = CAM_INTERPOLATION_NONE;
	setCameraLerpGoals(cameraCoord,cameraFocus);
	interpolationTime = -1.f;
}

// FUNCTION: PLAYER 0x006b4fe0
// FUNCTION: STUDIO 0x006f8760
void Camera::setRoll(float value)
{
	if (cameraType == Camera::LOCKED_CAMERA) 
		roll = value; 
	else
	{
		// print a warning and disallow for now
		StandardOut::singleton()->printf(MESSAGE_WARNING, "SetRoll can only be used on Camera objects with a CameraType of Scriptable");
		roll = 0;
	}
}

// FUNCTION: PLAYER 0x006b5090
// FUNCTION: STUDIO 0x006f8810
void Camera::setCameraCoordinateFrame(const CoordinateFrame& value)
{
	if ((cameraCoord != value) && legalCameraCoord(value))
	{
		cameraCoord = value;
		cameraCoordGoal = value;
		raisePropertyChanged(desc_CoordFrame);
	}
	else if(cameraCoordGoal != value)
		cameraCoordGoal = value;
}

////////////////////////////////////////////////////////////////////////

// STUB: PLAYER 0x006bbab0
// STUB: STUDIO 0x006ff580
bool Camera::zoom(float in)		// in zoom percentage
{
	if(isEditMode())
		return nonCharacterZoom(in);

	if (cameraType == Camera::CUSTOM_CAMERA)
	{
		return false;
	}

	return isCharacterCamera() 
				? characterZoom(in)
				: nonCharacterZoom(in);
}

// STUB: STUDIO 0x006fd820
bool Camera::nonCharacterZoom(float in)
{
	if (hasClientPlayer())
		return false;

	// The wheel moves along the view direction; the focus moves with it unless it follows an object
	const Vector3 step = cameraCoord.lookVector() * CameraMouseWheelMoveFactor;
	const Vector3 delta = in > 0.0f ? step : -step;

	setCameraCoordinateFrame(CoordinateFrame(cameraCoord.rotation, cameraCoord.translation + delta));
	if (!hasFocalObject)
		setCameraFocus(CoordinateFrame(cameraFocus.rotation, cameraFocus.translation + delta));
	return true;
}

bool Camera::isEditMode() const
{
	return !hasClientPlayer();
}

bool Camera::hasClientPlayer() const
{
	RBX::Network::Players* players = ServiceProvider::create<Network::Players>(this);
	return players && players->getLocalPlayer() && !Network::Players::isCloudEdit(this);
}

bool Camera::characterZoom(float in)		// in zoom percentage
{
	// This method is poorly named! This zoom method is used for camera zooming
	// on a known target, but is not used for zooming in on players, the
	// ICharacterSubject is instead used for zooming in on players.

	Vector3 focusToGoal = cameraCoord.translation - cameraFocus.translation;
	float currentDistance = focusToGoal.magnitude();
	float newDistance = std::min(	getNewZoomDistance(currentDistance, in)
								,	distanceMaxCharacter()	);

	
	if (newDistance == currentDistance) 
	{
		return false;
	}
	else 
	{
		// This is duplicated in ICharacterSubject. The code is not currently
		// shared because ICharacterSubject does occlusion adjustments, but the
		// camera should not account for occlusion when characterZoom is called.
		focusToGoal.y = 0.0f;
		focusToGoal.unitize();
		// don't allow the camera to get within pi/20 of directly overhead, 
		// the camera's orientation will be lost. tan(pi/20) ~= 1/6.
		// manToCamera was unitized so the magnitude of the x and z components is
		// 1, so make sure that the y value is less than or equal to 6. 
		focusToGoal.y = std::min(6.0f, 0.025f * newDistance);
		setCameraCoordinateFrame(CoordinateFrame(cameraFocus.rotation, cameraFocus.translation + (focusToGoal.unit() * newDistance)) );
		return true;
	}
}

void Camera::lookAt(const Vector3& point, bool lerpCamera)
{
	if(lerpCamera) // for lerping camera in studio
	{
		CoordinateFrame cameraCoordCopy = cameraCoord;
		cameraCoordCopy.lookAt(point);
		setCameraLerpGoals(cameraCoordCopy, CoordinateFrame(cameraFocus.rotation, point));
	}
	else
	{
		setCameraFocus(CoordinateFrame(cameraFocus.rotation, point));
		cameraCoord.lookAt(point);
		setCameraCoordinateFrame(cameraCoord);
	}
}

// FUNCTION: PLAYER 0x006b4390
// FUNCTION: STUDIO 0x006f7b40
bool Camera::canTilt(int up) const
{
	if (cameraType == Camera::LOCKED_CAMERA)
		return false;

	const Vector3 look = cameraCoord.lookVector();

	if (look.y != look.y)    // guard against #INV
		return false;

	float angle = Math::elevationAngle(look);
	return 	(up < 0)	
				? (angle >= -Math::piHalf()) 
				: (angle <= Math::piHalf());
}

void Camera::getHeadingElevationDistance(float& heading, float& elevation, float& distance)
{
	Math::getHeadingElevation(cameraCoord, heading, elevation);
	distance = cameraToFocusDistance();
}


void Camera::setHeadingElevationDistance(float heading, float elevation, float distance)
{
	Math::setHeadingElevation(cameraCoord, heading, elevation);
	if (distance == 0.0f) // Hack to allow us to tilt / pan when we're at our focal point
		distance = 1.0f;
	setCameraCoordinateFrame(CoordinateFrame(cameraCoord.rotation, cameraFocus.translation - distance * cameraCoord.lookVector()) );
}

void Camera::tiltSpeedRadians(float tilt)
{
	tiltSpeed = tilt;
}

void Camera::panSpeedRadians(float angle)
{
	panSpeed = angle;
}

// STUB: PLAYER 0x006b7960
// STUB: STUDIO 0x006fafa0
bool Camera::tiltRadians(float tilt)
{
	if (tilt!=0.0f)
	{
		float heading, elevation, distance;

		getHeadingElevationDistance(heading, elevation, distance);

		static const float almost90Degrees = Math::pif() * (9.0f / 20.0f);
		float lookUpMax = almost90Degrees;
		if(ICharacterSubject* charSubject = dynamic_cast<ICharacterSubject*>(cameraSubject.get())) {
			if (charSubject->getCustomCameraMode() == GameBasicSettings::CAMERA_MODE_FOLLOW) {
				lookUpMax = 60 * Math::pif() / 180.0f;
			}
		}

		float newElevation = G3D::clamp(elevation + tilt, -almost90Degrees,	lookUpMax );

		if (newElevation != elevation)
		{
			if(RBX::GameBasicSettings::singleton().inHybridMode() && !isFirstPersonCamera() && isCharacterCamera()) // don't allow hybrid mode to tilt so much
				newElevation = G3D::clamp(newElevation,-0.44f,0.22f);
			setHeadingElevationDistance(heading, newElevation, distance);
			return true;
		}
	}
	return false;
}












































// STUB: PLAYER 0x006b54c0
// STUB: STUDIO 0x006f8c40
void Camera::panRadians(float angle)
{
	RBXASSERT(angle > -100.0f);
	RBXASSERT(angle < 100.0f);	// catch weird numbers here

	if (angle != 0.0f)
	{
		float heading, elevation, distance;			// from the camera, looking away

		getHeadingElevationDistance(heading, elevation, distance);
		
		heading = static_cast<float>(Math::radWrap(heading + angle));

		FASTLOG3F(FLog::UserInputProfile, "Panning camera, heading: %f, elevation: %f, distance: %f", heading, elevation, distance);

		setHeadingElevationDistance(heading, elevation, distance);
	}
}

void Camera::setCameraPanMode(Camera::CameraPanMode mode)
{
	cameraPanMode = mode;
}

// FUNCTION: PLAYER 0x006b7a80
// FUNCTION: STUDIO 0x006fb0c0
bool Camera::tiltUnits(int up)
{
	const Vector3 look = cameraCoord.lookVector();
	float angle = Math::elevationAngle(look);
	float angleD = Math::radiansToDegrees(angle);
	int angleId = Math::iRound(angleD * 0.1f);		// to 10 degree slots
	float newAngle = Math::degreesToRadians(10.0f * (angleId + up));
	return tiltRadians(newAngle - angle);
}


// FUNCTION: PLAYER 0x006b5610
// FUNCTION: STUDIO 0x006f8d90
void Camera::panUnits(int units)
{
	const Vector3 look = cameraCoord.lookVector();
	float angle = atan2(-look.z, -look.x);
	float newAngle = Math::iRound(angle * 4.0f / Math::pif() + units) * Math::pif() / 4.0f;
	panRadians(angle - newAngle);
}

void Camera::setImageServerViewNoLerp(const CoordinateFrame& modelCoord)
{
	Vector3 look = modelCoord.lookVector();

	// 1.  Clip the look vector to the plane
	if (std::abs(look.y) > 0.95f) {
		look = -Vector3::unitZ();
	}
	else {
		look.y = 0.0f;
		look = look.direction();
	}

	CoordinateFrame lookCoord;
	lookCoord.lookAt(look);	// goal -z == look vector

	// 2. Now rotate the look vector to give us a near-"isometric" view
	lookCoord.rotation *= Matrix3::fromEulerAnglesZXY(45.0f*G3D::pif()/180.0f, 35.0f*G3D::pi()/180.0f, 0.0f);	// changed from 40.0, 30.0 on 3/22/07

	look = lookCoord.lookVector();		// ok, now clipped and rotated
	lookCoord.translation = modelCoord.translation + (10.0f * look);		// looking AT - reverse direction
	lookCoord.lookAt(modelCoord.translation);

	setCameraType(Camera::FIXED_CAMERA);
	setCameraFocus(modelCoord.translation);
	setCameraCoordinateFrame(lookCoord);
	zoomExtents();
}


void Camera::doFly(const NavKeys& nav, int steps)
{
	if (getCameraType() != Camera::FIXED_CAMERA)
		return;

	if (nav.navKeyDown())
	{
		bool shiftFly = nav.shiftKeyDown();
		float accelerationMultiplier = 1.0f;
		{
			if (!shiftFly && steps > 60)
				accelerationMultiplier =  std::min(30.0f, ((float)(steps))/60.0f);
		}

		// If we don't have an avatar, or mouselock mode is off, shift key modifies our camera
		bool isInMouseLockMode = hasClientPlayer() && GameBasicSettings::singleton().inMouseLockMode();
		if ( nav.shiftKeyDown() && !isInMouseLockMode )
			accelerationMultiplier *= CameraShiftKeyMoveFactor;

		CoordinateFrame current = this->getCameraCoordinateFrame();
		//Vector3 focus = this->getCameraFocus().translation;
		Vector3 look = current.lookVector();
		Vector3 right = current.rightVector();
		Vector3 up = current.upVector();
		Vector3 delta;

		accelerationMultiplier *= CameraKeyMoveFactor;

		if (nav.forward())
			delta += look * accelerationMultiplier;
		if (nav.backward())
			delta -= look * accelerationMultiplier;
		if (nav.right())
			delta += right * accelerationMultiplier;
		if (nav.left())
			delta -= right * accelerationMultiplier;
		if (nav.up())
			delta -= up * accelerationMultiplier;
		if (nav.down())
			delta += up * accelerationMultiplier;

	  	current.translation += delta;
		
		setCameraCoordinateFrame(current);

		if (isEditMode())
		{
			hasFocalObject = false;
			setCameraFocus(current.translation + look*2.0f);
		}
		else
		{
			// TODO: Hmmm... we're changing the camera type based on a key press
			setCameraType(Camera::FIXED_CAMERA);
			setCameraFocus(current.translation + 20.0f*look);
		}
	}
}

float Camera::nearPlaneZ() const 
{
	return -0.5f;
}

float Camera::getImagePlaneDepth() const 
{
	STUB(0x7d0001a7);
	return float();
}

float Camera::getViewportWidth() const 
{
	STUB(0x7d0001a6);
	return float();
}


float Camera::getViewportHeight() const
{
	STUB(0x7d0001a5);
	return float();
}


void Camera::setViewport(Vector2int16 newViewport)
{
	STUB(0x7d0001a4);
}

Vector4 Camera::projectPointToScreen(const Vector3& point) const
{
	STUB(0x7d0001a3);
	return Vector4();
}

shared_ptr<Reflection::Tuple> makeProjectionArgs(const Vector3& vectorIn2D, const Vector2& viewport)
{
	shared_ptr<Reflection::Tuple> args = rbx::make_shared<Reflection::Tuple>();
	args->values.push_back(vectorIn2D);

	const Vector2 clampedPosition = G3D::clamp(Vector2(vectorIn2D.x, vectorIn2D.y),Vector2(0,0), viewport); 
	bool isOnScreen = vectorIn2D.z > 0 && (clampedPosition == Vector2(vectorIn2D.x, vectorIn2D.y));
	args->values.push_back(isOnScreen);

	return args;
}
shared_ptr<const Reflection::Tuple> Camera::projectLua(Vector3 point)
{
	STUB(0x7d0001a2);
	return shared_ptr<const Reflection::Tuple>();
}

shared_ptr<const Reflection::Tuple> Camera::projectViewportLua(Vector3 point)
{
	STUB(0x7d0001a1);
	return shared_ptr<const Reflection::Tuple>();
}

Vector3 Camera::project(const Vector3& point) const
{
	const Vector4 projection = projectPointToScreen(point);
	if (projection.w <= 0.0f) 
	{
		// provide at least basic quadrant information.
		// (helps with clipping)
		return Vector3(((projection.x < 0.0f) ? -std::numeric_limits<float>::infinity() : std::numeric_limits<float>::infinity()),
			((projection.y > 0.0f) ? -std::numeric_limits<float>::infinity() : std::numeric_limits<float>::infinity()),
			std::numeric_limits<float>::infinity());
	}

	return Vector3(projection.x, projection.y, projection.z);
}

RbxRay Camera::worldRayLua(float x, float y, float depth)
{
	if (GuiService* guiService = RBX::ServiceProvider::find<GuiService>(this))
	{
		Vector4 guiInset = guiService->getGlobalGuiInset();
		return worldRayViewportLua(x + guiInset.x, y + guiInset.y, depth);
	}

	return worldRayViewportLua(x, y, depth);
}

RbxRay Camera::worldRayViewportLua(float x, float y, float depth)
{
	return worldRay(x, y, depth);
}

RBX::RbxRay Camera::worldRay(float x, float y, float depth) const
{
	STUB(0x7d0001a0);
	return RBX::RbxRay();
}

// FUNCTION: STUDIO 0x006f7fd0
const CoordinateFrame& Camera::coordinateFrame() const {
	return getCameraCoordinateFrame();
}

float Camera::dot(const Vector3& point) const {
	Vector3 toPoint = point - cameraCoord.translation;
	return cameraCoord.lookVector().dot(toPoint);
}

RBX::Frustum Camera::frustum() const {
    RBX::Frustum f;
	frustum(farPlaneZ(), f);
    return f;
}

void Camera::frustum(const float farPlaneZ, RBX::Frustum& fr) const 
{
	STUB(0x7d00006b);
}

bool Camera::legalCameraCoord(const CoordinateFrame& c)
{
    if(Math::hasNanOrInf(c))
        return false;
    
	for (int i = 0; i < 3; ++i) {
		for (int j = 0; j < 3; ++j) {
			float r = c.rotation[i][j];
			if (!((r > -1.2f) && (r < 1.2f))) {
				return false;
			}
		}
		float t = c.translation[i];
		if (!((t > -1e6f) && (t < 1e6f))) {
			return false;
		}
	}
	return true;
}


Matrix4 Camera::getProjectionPerspective() const 
{
	STUB(0x7d00019e);
	return Matrix4();
}

CoordinateFrame Camera::getRenderingCoordinateFrame() const
{
	STUB(0x7d00019d);
	return CoordinateFrame();
}

void Camera::setHeadLocked(bool value)
{
	STUB(0x7d00019c);
}

} // namespace RBX

// Ours only (not in the 2016 file)
namespace RBX {
//- RBX::Camera::CameraType Camera::getCameraType() const
//- {
//- STUB(0x7f000093);
//- return RBX::Camera::CameraType();
//- }

// FUNCTION: PLAYER 0x006b4820
// FUNCTION: STUDIO 0x004d5810
//- G3D::CoordinateFrame Camera::getCameraCoordinateFrame() const
//- {
//- STUB(0x4d5810);
//- return G3D::CoordinateFrame();
//- }

//- G3D::CoordinateFrame Camera::getCameraFocus() const
//- {
//- STUB(0x7f000094);
//- return G3D::CoordinateFrame();
//- }

// FUNCTION: PLAYER 0x006b3b20
// FUNCTION: STUDIO 0x006f7200
//- float Camera::getFieldOfViewDegrees() const
//- {
//- STUB(0x6f7200);
//- return float();
//- }

// FUNCTION: PLAYER 0x006b3b10
// FUNCTION: STUDIO 0x006f71f0
//- float Camera::getTiltSpeed()
//- {
//- STUB(0x6f71f0);
//- return float();
//- }

// FUNCTION: PLAYER 0x006b3b00
// FUNCTION: STUDIO 0x006f71e0
//- float Camera::getPanSpeed()
//- {
//- STUB(0x6f71e0);
//- return float();
//- }

void Camera::setCameraPanMode_reflected(RBX::Camera::CameraPanMode arg1)
{
	STUB(0x7f000097);
}

bool Camera::zoom_2013(float arg1)
{
	STUB(0x6ff580);
	return bool();
}
}

#include "reflection/EnumConverter.h"
namespace RBX { namespace Reflection {

template<> EnumRegistrar<Camera::CameraType> EnumRegistrar<Camera::CameraType>::registrar(0);
template<> TypeRegistrar<Camera::CameraType> TypeRegistrar<Camera::CameraType>::registrar(0);
template<> EnumRegistrar<Camera::CameraMode> EnumRegistrar<Camera::CameraMode>::registrar(0);
template<> TypeRegistrar<Camera::CameraMode> TypeRegistrar<Camera::CameraMode>::registrar(0);
template<> EnumRegistrar<Camera::CameraPanMode> EnumRegistrar<Camera::CameraPanMode>::registrar(0);
template<> TypeRegistrar<Camera::CameraPanMode> TypeRegistrar<Camera::CameraPanMode>::registrar(0);
} }

// Ours, from the 2013 bytes: the viewport is an argument
namespace RBX {
float Camera::getImagePlaneDepth(const G3D::Rect2D& rect) const
{
	return imagePlaneDepth * rect.height();
}

G3D::Vector3 Camera::project(const G3D::Vector3& worldPoint,
	const G3D::Rect2D& rect) const
{
	const G3D::Vector3 local = getCameraCoordinateFrame().pointToObjectSpace(worldPoint);
	if (local.z >= 0.0f)
		return G3D::Vector3::inf();

	// rhw, and the image plane scaled to the viewport
	const float rhw = getImagePlaneDepth(rect) / -local.z;
	return G3D::Vector3(rect.width() * 0.5f + local.x * rhw, rect.height() * 0.5f - local.y * rhw, rhw);
}
// STUB: STUDIO 0x006f7e20
RbxRay Camera::worldRay(float x, float y, const Rect2D& viewport) const
{
	const Vector3 origin = cameraCoord.translation;
	const int screenWidth = (int)floor(viewport.width());
	const float cx = x - screenWidth * 0.5f;
	const float height = viewport.height();
	const int screenHeight = (int)floor(height);
	const float cy = y - screenHeight * 0.5f;

	const Vector3 direction = cameraCoord.vectorToWorldSpace(Vector3(cx, -cy, -(imagePlaneDepth * height)));
	return RbxRay::fromOriginAndDirection(origin, direction.direction());
}
}
