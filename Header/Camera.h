#pragma once

#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"

using glm::vec3, glm::mat4;
using glm::perspective, glm::normalize, glm::radians, glm::lookAt;

/** @class Camera
* 	@brief Camera class for 3d space
*
*/
class Camera
{
/*! @fn Camera
	*	@param IN_rCameraLoc
	*	@param IN_rCameraFront
	*	@param IN_rCameraUp
	*	@param IN_fFOV
	*	@param IN_fAspectRatio
	*	@param IN_fTravelSpeed
	*	@param IN_fNearClip
	*	@param IN_fFarClip
	*
	* 	@brief constructor method
	* */

public:
	bool bClampRotation = false; //!< Clamp camera rotation

	Camera(
		vec3 IN_rCameraLoc,
		vec3 IN_rCameraFront,
		vec3 IN_rCameraUp,
		float IN_fFOV,
		float IN_fAspectRatio,
		float IN_fTravelSpeed,
		float IN_fNearClip,
		float IN_fFarClip);

	inline void TravelForwards(float IN_fTravelSpeed); //!< @param IN_fTravelSpeed @brief Forward traveling vector
	inline void TravelSideways(float IN_fTravelSpeed); //!< @param IN_fTravelSpeed @brief Sideways traveling vector
	inline void TravelUpwards(float IN_fTravelSpeed); //!< @param IN_fTravelSpeed @brief Upwards traveling vector

	inline void AddLocation(vec3 IN_rVectorLoc); //!< @param IN_rVectorLoc @brief Add vector location
	inline void AddLocX(float IN_fLocX); //!< @param IN_fLocX @brief Add x location vector
	inline void AddLocY(float IN_fLocY); //!< @param IN_fLocY @brief Add y location vector
	inline void AddLocZ(float IN_fLocZ); //!< @param IN_fLocZ @brief Add z location vector

	inline void AddRotation(vec3 IN_rVectorRot); //!< @param IN_rVectorRot @brief Add vector rotation
	inline void AddYaw(float IN_fYaw); //!< @param IN_fYaw @brief Add x rotation vector
	inline void AddPitch(float IN_fPitch); //!< @param IN_fPitch @brief Add y rotation vector
	inline void AddRoll(float IN_fRoll); //!< @param IN_fRoll @brief Add z rotation vector

	inline void SetLocation(vec3 IN_rVectorLoc); //!< @param IN_rVectorLoc @brief Set vector location
	inline void SetLocX(float IN_fLocX); //!< @param IN_fLocX @brief Set x location vector
	inline void SetLocY(float IN_fLocY); //!< @param IN_fLocY @brief Set y location vector
	inline void SetLocZ(float IN_fLocZ); //!< @param IN_fLocZ @brief Set z location vector

	inline void SetRotation(vec3 IN_rVectorRot); //!< @param IN_rVectorRot @brief Set vector rotation
	inline void SetYaw(float IN_fYaw); //!< @param IN_fYaw @brief Set x rotation vector
	inline void SetPitch(float IN_fPitch); //!< @param IN_fPitch @brief Set y rotation vector
	inline void SetRoll(float IN_fRoll); //!< @param IN_fRoll @brief Set z rotation vector

	inline void SetMaxRotation(vec3 IN_rMaxRotation); //!< @param IN_rMaxRotation @brief Set maximum rotation vector
	inline void SetMinRotation(vec3 IN_rMinRotation); //!< @param IN_rMinRotation @brief Set Minimum rotation vector

	inline void SetFOV(float IN_fFOV); //!< @param IN_fFOV @brief Set camera FOV

	constexpr inline vec3 GetLocation() const; //!< @return vec3 @brief Get vector location
	constexpr inline vec3 GetRotation() const; //!< @return vec3 @brief Get vector rotation

	constexpr inline float GetFOV() const; //!< @return float @brief Get FOV
	constexpr inline vec3 GetFront() const; //!< @return vec3 @brief Get Front vector
	constexpr inline vec3 GetUp() const; //!< @return vec3 @brief Get Up vector
	constexpr inline mat4 GetView() const; //!< @return mat4 @brief Get view matrix
	constexpr inline mat4 GetProjection() const; //!< @return mat4 @brief Get projection matrix

	void Update(); //!< @brief Update camera data matrices

protected:
	/*! @var float fFOV
	*	@brief Field of view
	*
	*	@var float fAspectRation
	*	@brief screen Aspect Ratio
	*
	*	@var float fTravelSpeed
	*	@brief Camera travel speed*/
	float fFOV = 45.0f, fAspectRation = 16.0f/9.0f, fTravelSpeed = 0.001f;

	/*! @var float fNearClip
	*	@brief Near Clip plane
	*
	*	@var float fFarClip
	*	@brief Far Clip plane*/
	float fNearClip = 0.1f, fFarClip = 100.0f;

	/*! @var vec3 rLocation
	*	@brief Camera location in 3D space
	*
	*	@var vec3 rRotation
	*	@brief Camera rotation in 3D space*/
	vec3 rLocation = vec3(0.0f), rRotation = vec3(0.0f);

	/*! @var vec3 rMaxRotation
	*	@brief Maximum camera rotation
	*
	*	@var float rMinRotation
	*	@brief Minimum camera rotation*/
	vec3 rMaxRotation = vec3(0.0f), rMinRotation = vec3(0.0f);

private:
	vec3 rCameraFront = vec3(0.0f, 0.0f, 1.0f);
	vec3 rCameraUp = vec3(0.0f, 1.0f, 0.0f);
	mat4 rCameraView = mat4(1.0f);
	mat4 rCameraProjection = mat4(1.0f);

	inline void UpdateCoordRotation();
	inline void UpdateViewMatrix();
	inline void UpdateProjectionMatrix();
};

inline void Camera::TravelForwards(float IN_fScalar) { AddLocation(((IN_fScalar * fTravelSpeed) * rCameraFront)); }

inline void Camera::TravelSideways(float IN_fScalar) { AddLocation(((IN_fScalar * fTravelSpeed) * normalize(cross(rCameraFront, rCameraUp)))); }

inline void Camera::TravelUpwards(float IN_fScalar) { AddLocation(((IN_fScalar * fTravelSpeed) * rCameraUp)); }

inline void Camera::AddLocation(vec3 IN_rVectorLoc)
{
	AddLocX(IN_rVectorLoc.x);
	AddLocY(IN_rVectorLoc.y);
	AddLocZ(IN_rVectorLoc.z);
}

inline void Camera::AddLocX(float IN_fLocX) { rLocation.x += IN_fLocX; }

inline void Camera::AddLocY(float IN_fLocY) { rLocation.y += IN_fLocY; }

inline void Camera::AddLocZ(float IN_fLocZ) { rLocation.z += IN_fLocZ; }

inline void Camera::AddRotation(vec3 IN_rVectorRot)
{
	AddYaw(IN_rVectorRot.x);
	AddPitch(IN_rVectorRot.y);
	AddRoll(IN_rVectorRot.z);
}

inline void Camera::AddYaw(float IN_fYaw)
{
	rRotation.x += IN_fYaw;

	if (bClampRotation)
	{
		if (rRotation.x < rMinRotation.x)
			rRotation.x = rMinRotation.x;
		else if (rRotation.x > rMaxRotation.x)
			rRotation.x = rMaxRotation.x;
	}
}

inline void Camera::AddPitch(float IN_fPitch)
{
	rRotation.y += IN_fPitch;

	if (bClampRotation)
	{
		if (rRotation.y < rMinRotation.y)
			rRotation.y = rMinRotation.y;
		else if (rRotation.y > rMaxRotation.y)
			rRotation.y = rMaxRotation.y;
	}
}

inline void Camera::AddRoll(float IN_fRoll)
{
	rRotation.z += IN_fRoll;

	if (bClampRotation)
	{
		if (rRotation.z < rMinRotation.z)
			rRotation.z = rMinRotation.z;
		else if (rRotation.z > rMaxRotation.z)
			rRotation.z = rMaxRotation.z;
	}
}

inline void Camera::SetLocation(vec3 IN_rVectorLoc)
{
	SetLocX(IN_rVectorLoc.x);
	SetLocY(IN_rVectorLoc.y);
	SetLocZ(IN_rVectorLoc.z);
}

inline void Camera::SetLocX(float IN_rLocX) { rLocation.x = IN_rLocX; }

inline void Camera::SetLocY(float IN_rLocY) { rLocation.y = IN_rLocY; }

inline void Camera::SetLocZ(float IN_rLocZ) { rLocation.z = IN_rLocZ; }

inline void Camera::SetRotation(vec3 IN_rVectorRot)
{
	SetYaw(IN_rVectorRot.x);
	SetPitch(IN_rVectorRot.y);
	SetRoll(IN_rVectorRot.z);
}

inline void Camera::SetYaw(float IN_fYaw)
{
	rRotation.x = IN_fYaw;

	if (rRotation.x < rMinRotation.x)
		rRotation.x = rMinRotation.x;
	else if (rRotation.x > rMaxRotation.x)
		rRotation.x = rMaxRotation.x;
}

inline void Camera::SetPitch(float IN_fPitch)
{
	rRotation.y = IN_fPitch;

	if (rRotation.y < rMinRotation.y)
		rRotation.y = rMinRotation.y;
	else if (rRotation.y > rMaxRotation.y)
		rRotation.y = rMaxRotation.y;
}

inline void Camera::SetRoll(float IN_fRoll)
{
	rRotation.z = IN_fRoll;

	if (rRotation.z < rMinRotation.z)
		rRotation.z = rMinRotation.z;
	else if (rRotation.z > rMaxRotation.z)
		rRotation.z = rMaxRotation.z;
}

inline void Camera::SetMaxRotation(vec3 IN_rMaxRotation) { rMaxRotation = IN_rMaxRotation; }

inline void Camera::SetMinRotation(vec3 IN_rMinRotation) { rMinRotation = IN_rMinRotation; }

inline void Camera::SetFOV(float IN_fFOV) { fFOV = IN_fFOV; }

inline void Camera::UpdateCoordRotation()
{
	rCameraFront = normalize(
		vec3(
			cos(radians(rRotation.x)) * cos(radians(rRotation.y)),
			sin(radians(rRotation.y)),
			sin(radians(rRotation.x)) * cos(radians(rRotation.y))
		)
	);
}

inline void Camera::UpdateViewMatrix() { rCameraView = lookAt(rLocation, rLocation + rCameraFront, rCameraUp); }

inline void Camera::UpdateProjectionMatrix() { rCameraProjection = perspective(fFOV, fAspectRation, fNearClip, fFarClip); }

constexpr inline vec3 Camera::GetLocation() const { return rLocation; }

constexpr inline vec3 Camera::GetRotation() const { return rRotation; }

constexpr inline float Camera::GetFOV() const { return fFOV; }

constexpr inline vec3 Camera::GetFront() const { return rCameraFront; }

constexpr inline vec3 Camera::GetUp() const { return rCameraUp; }

constexpr inline mat4 Camera::GetProjection() const { return rCameraProjection; }

constexpr inline mat4 Camera::GetView() const { return rCameraView; }
