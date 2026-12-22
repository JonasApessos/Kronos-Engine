#pragma once

#include <vector>
#include <string>

#include "glm/glm.hpp"

#include "Primitives.h"

#include "Vector.h"

using std::vector, std::string;
using glm::vec3;
using Kronos::Primitives::uint32;

//TODO add a equation translator to the generator with a custom number of vertex and generate geometry with it
/** @class GeomGenerator
*   @brief Geometry Generator handles the generation of geometry
*   @details Generate geometry using vertices,
*    the data generated can be parsed in a mesh class or combine it with other specialized classes in order to generate interesting shapes
*   @todo add a equation translator to the generator with a custom number of vertex and generate geometry with it
*/
class GeomGenerator
{
public:
    uint32 iVertNum = 8;

    GeomGenerator();
    GeomGenerator(uint32 IN_iVertexNum, uint32 IN_iHorizontalSub, uint32 IN_iVerticalSub);
    GeomGenerator(GeomGenerator const& IN_rGeomGen);
    GeomGenerator(GeomGenerator&& IN_rGeomGen);

    GeomGenerator operator=(GeomGenerator const& IN_rGeomGen);
    GeomGenerator operator=(GeomGenerator&& IN_rGeomGen);

    ~GeomGenerator();

    constexpr inline void SetVertexNum(uint32 IN_iVertexNum);

    void SetVertexPosition(vec3 const& IN_rVector);
    void SetVertexPosition(vector<vec3> const& IN_rVectorList);

    void TranslateEquation(string const& IN_rEquation);

protected:
    vec3 rLastPosition = vec3(0.0f);

    vector<SVector> rVectList;

    void VertexLoop();
private:
    void Init();
};

constexpr inline void GeomGenerator::SetVertexNum(uint32 IN_iVertexNum) { iVertNum = IN_iVertexNum; }
