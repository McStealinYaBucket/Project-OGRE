

// --- 2016 members 2013 code calls: functions ours lacked (wave 25; from the March 2016 source, STUB until the bytes agree) ---
#include "V8DataModel/ICharacterSubject.h"
#include "boost/foreach.hpp"
#include "V8DataModel/Camera.h"
#include "V8DataModel/Workspace.h"
#include "V8DataModel/Filters.h"
#include "V8DataModel/GameBasicSettings.h"
#include "V8DataModel/PlayerGui.h"

#include "V8DataModel/ScreenGui.h"
#include "v8datamodel/UserInputService.h"
#include "V8World/ContactManager.h"
#include "V8World/World.h"
#include "Util/UserInputBase.h"
#include "Humanoid/Humanoid.h"
#include "decomp.h"
namespace RBX {
ICharacterSubject::ICharacterSubject()
: requestedDistance(10.0f)
, mouseLockOffset(maxMouseLockOffset)
, cameraTransitioning(false)
, cameraMode(RBX::Camera::CAMERAMODE_CLASSIC)
, minDistance(0.0f)
, maxDistance(RBX::Camera::distanceMaxCharacter())
{
}

int ICharacterSubject::getControlMode() const
{
	return RBX::GameBasicSettings::singleton().getControlMode();
}

int ICharacterSubject::getCustomCameraMode() const
{
	return RBX::GameBasicSettings::singleton().getCameraModeWithDefault();
}

bool ICharacterSubject::isFirstPerson() const	
{
	return requestedDistance < firstPersonCutoff(); 
}

bool ICharacterSubject::isDistanceFirstPerson(float distance) const
{
	return distance < firstPersonCutoff(); 
}

void ICharacterSubject::stepRotationalVelocity(Vector3& cameraLocation, Vector3& focusLocation)
{
	if (RBX::GameBasicSettings::singleton().getRotationType() == RBX::GameBasicSettings::ROTATION_TYPE_CAMERA_RELATIVE)
	{
		setFirstPersonRotationalVelocity(focusLocation - cameraLocation, true);
	}
}

// STUB: PLAYER 0x007cc720
// STUB: STUDIO 0x008e91d0
void ICharacterSubject::onCameraHeartbeat(const Vector3& cameraLocation, const Vector3& focusPoint)
{
    
	RBX::GameBasicSettings& settings(RBX::GameBasicSettings::singleton());

	tellCameraNear((focusPoint - cameraLocation).magnitude());

	if( settings.mouseLockedInMouseLockMode())
		tellCursorOver(mouseLockOffset/maxMouseLockOffset);

	// Ugly
	Instance* i = dynamic_cast<Instance*>(this);
	if (Workspace* workspace = ServiceProvider::find<Workspace>(i))
	{
		workspace->requestFirstPersonCamera(settings.mouseLockedInMouseLockMode() || isFirstPerson(),
			isTransitioning(), getControlMode());
	}

	if ((isFirstPerson() && !cameraTransitioning)
		|| settings.mouseLockedInMouseLockMode()
		|| settings.camLockedInCamLockMode())
	{
		// Rotate guy on camera pan
		setFirstPersonRotationalVelocity(focusPoint - cameraLocation, true);
	}
	else if (!isFirstPerson() || cameraTransitioning) 
	{
		// don't rotate guy
		setFirstPersonRotationalVelocity(Vector3::zero(), false);
	}
}

void ICharacterSubject::setCameraMode(RBX::Camera::CameraMode value)
{
	if(value != cameraMode)
		if(value == RBX::Camera::CAMERAMODE_CLASSIC)
			requestedDistance = 11.0f;

	cameraMode = value;
}

void ICharacterSubject::setMinDistance(float value)
{
	if (value != minDistance)
	{
		if (value > maxDistance)
			value = maxDistance;

		if (value < Camera::distanceMin())
			value = Camera::distanceMin();

		minDistance = value;
	}
}

void ICharacterSubject::setMaxDistance(float value)
{
	if (value != maxDistance)
	{
		if (value < minDistance)
			value = minDistance;

		if (value > Camera::distanceMaxCharacter())
			value = Camera::distanceMaxCharacter();

		maxDistance = value;
	}
}
}
// --- end of 2016 members ---
