#pragma once

#include <vector>

#include "glm/glm.hpp"

#include "math.h"

using glm::vec2, glm::vec3;

/** @struct SVector
*   @brief Vector structure*/
struct SVector
{
	vec3 rPos;
	vec3 rNorm;
	vec2 rTexCoords;

	SVector() noexcept;
	SVector(vec3 const& IN_rPos, vec3 const& IN_rNorm, vec2 const& IN_rTexCoord) noexcept;
	SVector(SVector const& IN_rVert) noexcept;
	SVector(SVector&& IN_rVert) noexcept;

	inline SVector operator +(SVector const& IN_rVert) noexcept;
	inline void operator +(vec3 const& IN_rVect) noexcept;
	inline SVector operator -(SVector const& IN_rVert) noexcept;
	inline void operator -(vec3 const& IN_rVect) noexcept;
	inline SVector operator *(SVector const& IN_rVert) noexcept;
	inline void operator *(vec3 const& IN_rVect) noexcept;
	inline SVector operator /(SVector const& IN_rVert);
	inline void operator /(vec3 const& IN_rVect);
	SVector operator =(SVector const& IN_rVert) noexcept;
	SVector operator =(SVector&& IN_rVert) noexcept;

	inline void SetPosition(vec3 const& IN_rPos) noexcept;
	inline void SetPosition(float const IN_rPosX, float const IN_rPosY, float const IN_rPosZ) noexcept;

	inline void SetNormal(vec3 const& IN_rNorm) noexcept;
	inline void SetNormal(float const IN_rNormX, float const IN_rNormY, float const IN_rNormZ) noexcept;

	inline void SetTexCoord(vec2 const& IN_rTexCoord) noexcept;
	inline void SetTexCoord(float const IN_rTexCoordX, float const IN_rTexCoordY) noexcept;

	constexpr inline vec3 GetPosition() const noexcept;
	constexpr inline vec3 GetNormal() const noexcept;
	constexpr inline vec2 SetTexCoord() const noexcept;

	constexpr inline float GetDotProduct(vec3 const& IN_rVert) const noexcept;
	constexpr inline vec3 GetCrossProduct(vec3 const& IN_rVert) const noexcept;
	constexpr inline vec3 GetDirection(vec3 const& IN_rVert) const noexcept;
	constexpr inline float GetLength(vec3 const& IN_rVec) const noexcept;
	constexpr inline float GetDistance(vec3 const& IN_rVec) const noexcept;
};



inline SVector SVector::operator+(SVector const& IN_rVert) noexcept { rPos += IN_rVert.rPos; return IN_rVert; }
inline void SVector::operator+(vec3 const& IN_rVect) noexcept { rPos += IN_rVect; }

inline SVector SVector::operator-(SVector const& IN_rVert) noexcept { rPos -= IN_rVert.rPos; return IN_rVert; }
inline void SVector::operator-(vec3 const& IN_rVect) noexcept { rPos -= IN_rVect; }

inline SVector SVector::operator*(SVector const& IN_rVert) noexcept { rPos *= IN_rVert.rPos; return IN_rVert; }
inline void SVector::operator*(vec3 const& IN_rVect) noexcept { rPos *= IN_rVect;}

inline SVector SVector::operator/(SVector const& IN_rVert) { rPos /= IN_rVert.rPos; return IN_rVert; }
inline void SVector::operator/(vec3 const& IN_rVect) { rPos /= IN_rVect; }

inline void SVector::SetPosition(vec3 const& IN_rPos) noexcept { rPos = IN_rPos; }
inline void SVector::SetPosition(float const IN_rPosX, float const IN_rPosY, float const IN_rPosZ) noexcept { rPos.x = IN_rPosX; rPos.y = IN_rPosY; rPos.z = IN_rPosZ; }

inline void SVector::SetNormal(vec3 const& IN_rNorm) noexcept { rNorm = IN_rNorm; }
inline void SVector::SetNormal(float const IN_rNormX, float const IN_rNormY, float const IN_rNormZ) noexcept { rNorm.x = IN_rNormX; rNorm.y = IN_rNormY; rNorm.z = IN_rNormZ; }

inline void SVector::SetTexCoord(vec2 const& IN_rTexCoord) noexcept { rTexCoords = IN_rTexCoord; }
inline void SVector::SetTexCoord(float const IN_rTexCoordX, float const IN_rTexCoordY) noexcept { rTexCoords.x = IN_rTexCoordX; rTexCoords.y = IN_rTexCoordY; }

constexpr inline vec3 SVector::GetPosition() const noexcept { return rPos; }
constexpr inline vec3 SVector::GetNormal() const noexcept { return rNorm; }
constexpr inline vec2 SVector::SetTexCoord() const noexcept { return rTexCoords; }

constexpr inline float SVector::GetDotProduct(vec3 const& IN_rVert) const  noexcept
{
	return rPos.x * IN_rVert.x +
		   rPos.y * IN_rVert.y +
		   rPos.z * IN_rVert.z;
}

constexpr inline vec3 SVector::GetCrossProduct(vec3 const& IN_rVec) const noexcept
{
	return vec3(rPos.y * IN_rVec.z - rPos.z * IN_rVec.y,
				rPos.x * IN_rVec.z - rPos.z * IN_rVec.x,
				rPos.x * IN_rVec.y - rPos.y * IN_rVec.x);
}

constexpr inline vec3 SVector::GetDirection(vec3 const& IN_rVert) const noexcept
{
	return vec3(abs(abs(rPos.x) - abs(IN_rVert.x)),
		   abs(abs(rPos.y) - abs(IN_rVert.y)),
		   abs(abs(rPos.z) - abs(IN_rVert.z)));
}

constexpr inline float SVector::GetLength(vec3 const& IN_rVec) const noexcept
{
	return abs(abs(rPos.x) - abs(IN_rVec.x)) +
		   abs(abs(rPos.y) - abs(IN_rVec.y)) +
		   abs(abs(rPos.z) - abs(IN_rVec.z));
}

constexpr inline float SVector::GetDistance(vec3 const& IN_rVec) const noexcept { return powf(GetLength(IN_rVec),2) + 1; }
