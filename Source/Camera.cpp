#include "Camera.h"


Camera::Camera(
	vec3 IN_rCameraLoc,
	vec3 IN_rCameraFront,
	vec3 IN_rCameraUp,
	float IN_fFOV,
	float IN_fAspectRatio,
	float IN_fTravelSpeed,
	float IN_fNearClip,
	float IN_fFarClip) :
	fFOV(IN_fFOV),
	fAspectRation(IN_fAspectRatio),
	fTravelSpeed(IN_fTravelSpeed),
	fNearClip(IN_fNearClip),
	fFarClip(IN_fFarClip),
	rLocation(IN_rCameraLoc),
	rCameraFront(IN_rCameraFront),
	rCameraUp(IN_rCameraUp)

{

}

void Camera::Update()
{
	UpdateCoordRotation();
	UpdateProjectionMatrix();
	UpdateViewMatrix();
}
