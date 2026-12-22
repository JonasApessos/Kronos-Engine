#include "Vector.h"


SVector::SVector() noexcept :
rPos(vec3(0.0f)),
rNorm(vec3(0.0f)),
rTexCoords(vec2(0.0f)) {}

SVector::SVector(vec3 const& IN_rPos, vec3 const& IN_rNorm, vec2 const& IN_rTexCoord) noexcept :
rPos(IN_rPos),
rNorm(IN_rNorm),
rTexCoords(IN_rTexCoord) {}

SVector::SVector(SVector const& IN_rVert) noexcept :
rPos(IN_rVert.rPos),
rNorm(IN_rVert.rNorm),
rTexCoords(IN_rVert.rTexCoords) {}

SVector::SVector(SVector&& IN_rVert) noexcept :
rPos(IN_rVert.rPos),
rNorm(IN_rVert.rNorm),
rTexCoords(IN_rVert.rTexCoords) {}

SVector SVector::operator=(SVector const& IN_rVert) noexcept
{
	rPos = IN_rVert.rPos;
	rNorm = IN_rVert.rNorm;
	rTexCoords = IN_rVert.rTexCoords;

	return IN_rVert;
}

SVector SVector::operator=(SVector&& IN_rVert) noexcept
{
	rPos = IN_rVert.rPos;
	rNorm = IN_rVert.rNorm;
	rTexCoords = IN_rVert.rTexCoords;

	return IN_rVert;
}
