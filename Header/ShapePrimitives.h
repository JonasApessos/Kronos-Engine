#pragma once

#include <assert.h>

#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"

#include "Primitives.h"
#include "MacroUtils.h"
#include "Utils.h"

#include "Timer.h"
#include "Math.h"
#include "Log.h"
#include "Model.h"

using glm::vec3, glm::mat4;
using Kronos::Primitives::uint32;

/** @struct SShapePrimBase
*   @brief abstract structure to inherit from
*   @todo Complete docs for doxygen
*/
struct SShapePrimBase
{
    //Doxygen
    /*! @var uint32 iResW
	*	@brief Width Resolution that shapes will use to generate Vertices/Indices.
	*
	*	@var uint32 iResH
	*	@brief Height Resolution that shapes will use to generate Vertices/Indices.
    *
    *   @var float fRadius
	*	@brief Radius of object (can be used for scaling ex. Cube).
    *
    *   @var float fHeight
	*	@brief Height of Shape (Can be used to non-uniform scale for height).
    *
    *   @var vector<SVector> rVert
	*	@brief Height of Shape (Can be used to non-uniform scale for height).
    *
    *   @var vector<uint32> rIndices
	*	@brief Height of Shape (Can be used to non-uniform scale for height).
    *
    *   @var Model rModel
	*	@brief Model object that will encapsulate the mesh data.
    *
    *   @fn SetResW
    *   @brief Set width resolution of shape, if used by shape.
    *
    *   @fn SetResH
    *   @brief Set height resolution of shape, if used by shape.
    *
    *   @fn SetRes
    *   @brief Set resolution of shape, if used by shape.
    *
    *   @fn SetRadius
    *   @brief Set radius of shape, if used by shape.
    *
    *   @fn SetHeight
    *   @brief Set Height of shape, if used by shape.
    *
    *   @fn GetResW
    *   @brief get width resolution of shape, if used by shape.
    *
    *   @fn GetResH
    *   @brief get height resolution of shape, if used by shape.
    *
    *   @fn GetRadius
    *   @brief get radius of shape, if used by shape.
    *
    *   @fn GetHeight
    *   @brief get Height of shape, if used by shape.
    *
    *   @fn GetModel
    *   @brief get model with the generated mesh.
    *
    *   @fn Translate
    *   @brief Translate shape.
    *
    *   @fn Rotate
    *   @brief Rotate shape.
    *
    *   @fn Scale
    *   @brief Translate shape.
    *
    *   @fn GenVertexData
    *   @brief overridable function to generate specific shape.
    *
    *   @fn GenIndicesData
    *   @brief overridable function to generate specific Indices of shape.
    * */

    //Resolution that shapes will use to generate Vertices/Indices
    uint32 iResW = 8, iResH = 8;

    //Radius of shape (can be used for scaling ex. Cube)
    float fRadius = 1.0f;

    //Height of Shape (Can be used to non-uniform scale for height)
    float fHeight = 1.0f;

    //Vertices for the primitive
    vector<SVector> rVert;

    //Indices for drawing order of primitives
    vector<uint32> rIndices;

    //Model object that will encapsulate the mesh data
    Model rModel;

    Log rLog;

    //Set width resolution of shape, if used by shape
    inline void SetResW(uint32 IN_iResW) noexcept;
    //Set height resolution of shape, if used by shape
    inline void SetResH(uint32 IN_iResH) noexcept;
    //Set resolution of shape, if used by shape
    inline void SetRes(uint32 IN_iResW, uint32 IN_iResH) noexcept;

    //Set the Radius of the shape
    inline void SetRadius(float IN_fRadius) noexcept;
    //Set Height if shape
    inline void SetHeight(float IN_fHeight) noexcept;

    //Get width resolution of shape
    inline uint32 GetResW() const noexcept;
    //Get height resolution of shape
    inline uint32 GetResH() const noexcept;

    //Get radius of shape
    inline float GetRadius() const noexcept;
    //Get Height of shape
    inline float GetHeight() const noexcept;

    //Get generated mesh
    virtual inline Mesh GetMesh();

    //Get model with the generated mesh
    virtual inline Model GetModel() const;

    //Translate shape.
    virtual inline void Translate(vec3 const& IN_rTranslate);
    //Rotate shape.
    virtual inline void Rotate(float IN_fDegrees, vec3 const& IN_rRot);
    //Scale
    virtual inline void Scale(vec3 const& IN_rScale);

    //Overridable function to generate specific shape.
    virtual void GenVertexData() = 0;
    //Overridable function to generate specific Indices of shape.
    virtual void GenIndicesData() = 0;
};

inline void SShapePrimBase::SetResW(uint32 IN_iResW) noexcept { iResW = IN_iResW; }
inline void SShapePrimBase::SetResH(uint32 IN_iResH) noexcept { iResH = IN_iResH; }
inline void SShapePrimBase::SetRes(uint32 IN_iResW, uint32 IN_iResH) noexcept { iResW = IN_iResW; iResH = IN_iResH; }

inline void SShapePrimBase::SetRadius(float IN_fRadius) noexcept { fRadius = IN_fRadius; }
inline void SShapePrimBase::SetHeight(float IN_fHeight) noexcept { fHeight = IN_fHeight; }

inline uint32 SShapePrimBase::GetResW() const noexcept { return iResW; }
inline uint32 SShapePrimBase::GetResH() const noexcept { return iResH; }

inline float SShapePrimBase::GetRadius() const noexcept { return fRadius; }
inline float SShapePrimBase::GetHeight() const noexcept { return fHeight; }

inline void SShapePrimBase::Translate(vec3 const& IN_rTranslate) { rModel.Translate(IN_rTranslate); }
inline void SShapePrimBase::Rotate(float IN_fDegrees, vec3 const& IN_rRot) { rModel.Rotate(IN_fDegrees, IN_rRot); }
inline void SShapePrimBase::Scale(vec3 const& IN_rScale) { rModel.Scale(IN_rScale); }

inline Model SShapePrimBase::GetModel() const { return rModel; }
inline Mesh SShapePrimBase::GetMesh()
{
    if (!rModel.GetMeshList().empty())
    {
        return rModel.GetMeshList()[0];
    }

    return Mesh(rVert, rIndices);
}

/** @struct SShapePrimLine
*   @brief Primitive shape that generates a Line mesh
*   @todo Add correct normal and texture coord
*/
struct SShapePrimLine : SShapePrimBase
{
    SShapePrimLine() { GenLine(); }

    SShapePrimLine(float IN_fRadius)
    {
        SetRadius(IN_fRadius);

        GenLine();
    }

    void GenLine()
    {
        rLog.SetLogName("LogLinePrimGenerator");

        rLog.WriteAndDisplay("Generating Line...");

        GenVertexData();
        GenIndicesData();

        Mesh rMesh = Mesh(rVert, rIndices);

        rMesh.SetDrawMode(EDrawMode::K_DRAW_MODE_LINE_STRIP);

        rModel.AddMesh(rMesh);

        rLog.WriteAndDisplay("Generating Done...");
    }

    void GenVertexData() override
    {
        rVert = {
            SVector(vec3(0.0f, 0.0f, 0.0f), vec3(0.0f, 1.0f, 0.0f), vec2(0.0f, 0.0f)),
            SVector(vec3(1.0f, 0.0f, 0.0f * fRadius), vec3(0.0f, 1.0f, 0.0f), vec2(0.0f, 1.0f))
        };
    }

    void GenIndicesData() override
    {
        rIndices = {
            0,1
        };
    }
};

/** @struct SShapePrimCircle
*   @brief Primitive shape that generates a Line mesh
*   @todo Add correct normal and texture coord
*/
struct SShapePrimCircle : SShapePrimBase
{
    SShapePrimCircle() { GenCircle(); }

    SShapePrimCircle(uint32 IN_iResW, float IN_fRadius)
    {
        SetResW(IN_iResW);
        SetRadius(IN_fRadius);

        GenCircle();
    }

    void GenCircle()
    {
        rLog.SetLogName("LogCirclePrimGenerator");

        rLog.WriteAndDisplay("Generating Cyrcle...");

        GenVertexData();
        GenIndicesData();

        Mesh rMesh = Mesh(rVert, rIndices);

        rMesh.SetDrawMode(EDrawMode::K_DRAW_MODE_LINE_LOOP);

        rModel.AddMesh(rMesh);

        rLog.WriteAndDisplay("Generating Done...");
    }

    void GenVertexData() override
    {
        uint32 iWidthIndex = 0;

        float fSinRadius = 0.f, fCosRadius = 0.f;

        const float fRadDiv = TWO_PI_F/static_cast<float>(iResW);

        rVert.reserve(iResW);

        while(iWidthIndex < iResW)
        {
            fSinRadius = sinf(fRadDiv * static_cast<float>(iWidthIndex + 1)) * fRadius;
            fCosRadius = cosf(fRadDiv * static_cast<float>(iWidthIndex + 1)) * fRadius;

            //Bottom
            rVert.emplace_back(
                SVector(
                    vec3(fSinRadius, 0.0f, fCosRadius),
                    vec3(0.0f),
                    vec2(0.0f)));

            ++iWidthIndex;
        }
    }

    void GenIndicesData() override
    {
        uint32 iWidthIndex = 0;

        rIndices.reserve(iResW);

        while(iWidthIndex < iResW)
        {
            rIndices.emplace_back(iWidthIndex);

            ++iWidthIndex;
        }
    }
};

/** @struct SShapePrimPlane
*   @brief Primitive shape that generates a plane mesh
*   @todo Add correct normal and texture coord
*/
struct SShapePrimPlane : SShapePrimBase
{
    SShapePrimPlane() { GenPlane(); }

    SShapePrimPlane(float IN_fRadius)
    {
        SetRadius(IN_fRadius);

        GenPlane();
    }

    void GenPlane()
    {
        rLog.SetLogName("LogPlanePrimGenerator");

        rLog.WriteAndDisplay("Generating Plane...");

        GenVertexData();
        GenIndicesData();

        Mesh rMesh = Mesh(rVert, rIndices);

        rMesh.SetDrawMode(EDrawMode::K_DRAW_MODE_TRIANGLE_STRIP);

        rModel.AddMesh(rMesh);

        rLog.WriteAndDisplay("Generating Done...");
    }

    void GenVertexData() override
    {
        rVert = {
            SVector(vec3(0.0f, 0.0f, 0.0f), vec3(0.0f, 1.0f, 0.0f), vec2(0.0f, 0.0f)),
            SVector(vec3(0.0f, 0.0f, 1.0f * fRadius), vec3(0.0f, 1.0f, 0.0f), vec2(0.0f, 1.0f)),
            SVector(vec3(1.0f * fRadius, 0.0f, 0.0f), vec3(0.0f, 1.0f, 0.0f), vec2(1.0f, 0.0f)),
            SVector(vec3(1.0f * fRadius, 0.0f, 1.0f * fRadius), vec3(0.0f, 1.0f, 0.0f), vec2(1.0f, 1.0f))
        };
    }

    void GenIndicesData() override
    {
        rIndices = {
            0,1,2,3
        };
    }
};

//TODO: Add correct normal and texture coord
/** @struct SShapePrimCube
*   @brief Primitive shape that generates a cube mesh
*   @todo Add correct normal and texture coord
*/
struct SShapePrimCube : SShapePrimBase
{
    SShapePrimCube() { GenBox(); }

    SShapePrimCube(float IN_fRadius, float IN_fHeight)
    {
        SetRadius(IN_fRadius);
        SetHeight(IN_fHeight);

        GenBox();
    }

    void GenBox()
    {
        rLog.SetLogName("LogCubePrimGenerator");

        rLog.WriteAndDisplay("Generating Cube...");

        GenVertexData();
        GenIndicesData();

        Mesh rMesh = Mesh(rVert, rIndices);

        rMesh.SetDrawMode(EDrawMode::K_DRAW_MODE_TRIANGLE_STRIP);

        rModel.AddMesh(rMesh);

        rLog.WriteAndDisplay("Generating Done...");
    }

    void GenVertexData() override
    {
        rVert = {
            SVector(vec3(0.0f, 0.0f, 0.0f), vec3(-1.0f, -1.0f, 1.0f), vec2(0.0f, 0.0f)),
            SVector(vec3(0.0f, fHeight, 0.0f), vec3(-1.0f, 1.0f, 1.0f), vec2(1.0f, 0.0f)),
            SVector(vec3(fRadius, 0.0f, 0.0f), vec3(1.0f, -1.0f, 1.0f), vec2(0.0f, 1.0f)),
            SVector(vec3(fRadius, fHeight, 0.0f), vec3(1.0f, 1.0f, 1.0f), vec2(1.0f, 1.0f)),
            SVector(vec3(fRadius, 0.0f, fRadius), vec3(1.0f, -1.0f, -1.0f), vec2(0.0f, 0.0f)),
            SVector(vec3(fRadius, fHeight, fRadius), vec3(1.0f, 1.0f, -1.0f), vec2(1.0f, 0.0f)),
            SVector(vec3(0.0f, 0.0f, fRadius), vec3(-1.0f, -1.0f, -1.0f), vec2(0.0f, 1.0f)),
            SVector(vec3(0.0f, fHeight, fRadius), vec3(-1.0f, 1.0f, -1.0f), vec2(1.0f, 1.0f))
        };
    }

    void GenIndicesData() override
    {
        rIndices = {
            1,7,3,5,
            5,4,3,2,
            3,2,1,0,
            1,0,7,6,
            7,6,5,4,
            2,4,0,6
        };
    }

    static void GenIndicesData2(vector<uint32>* OUT_pIndicesData)
    {
        *OUT_pIndicesData = {
            1,7,3,5,
            5,4,3,2,
            3,2,1,0,
            1,0,7,6,
            7,6,5,4,
            2,4,0,6
        };
    }
};

//TODO: Add correct normal and texture coord
/** @struct SShapePrimSphere
*   @brief Primitive shape that generates a sphere mesh
*   @todo Add correct normal and texture coord
*/
struct SShapePrimSphere : SShapePrimBase
{
    SShapePrimSphere() { SetRes(32, 16); GenSphere(); }

    SShapePrimSphere(uint32 IN_iResW, uint32 IN_iResH, float IN_fRadius, float IN_fHeight)
    {
        SetRes(IN_iResW, IN_iResH);

        SetRadius(IN_fRadius);
        SetHeight(IN_fHeight);

        GenSphere();
    }

    void GenSphere()
    {
        rLog.SetLogName("LogSpherePrimGenerator");

        if(iResW < 3)
            iResW = 3;

        if(iResH < 3)
            iResH = 3;

        rLog.WriteAndDisplay("Generating Sphere...");

        GenVertexData();
        GenIndicesData();

        rModel.AddMesh(Mesh(rVert, rIndices));

        rLog.WriteAndDisplay("Generating Done...");
    }

    void GenVertexData() override
    {
        uint32 iWidthIndex = 0, iLoopH = 1;

        //reserve before operation to avoid memory reservetion with every new element
        rVert.reserve(GetResW() * (GetResH()-1) + 2);

        const float fFullRad = TWO_PI_F/static_cast<float>(iResW);
        const float fHalfRad = PI_F/static_cast<float>(iResH);
        const float fQuarterRad = HALF_PI_F/static_cast<float>(iResH);

        float fSinRadius = 0.0f, fCosRadius = 0.0f, fCurbe = 0.0f;

        rVert.emplace_back(SVector(vec3(0.0f, 0.0f, 0.0f), vec3(0.0f), vec2(0.0f)));

        while(iWidthIndex < iResW)
        {
            fSinRadius = sinf(fFullRad * static_cast<float>(iWidthIndex));
            fCosRadius = cosf(fFullRad * static_cast<float>(iWidthIndex));

            while(iLoopH + 1 < iResH + 1)
            {
                fCurbe = sinf(fHalfRad * static_cast<float>(iLoopH));

                rVert.emplace_back(
                    SVector(
                    vec3(fCosRadius * fCurbe * fRadius,
                    SquarePow(sinf(fQuarterRad * static_cast<float>(iLoopH))) * fRadius * fHeight * 2.f,
                    fSinRadius * fCurbe * fRadius),
                    vec3(0.0f),
                    vec2(0.0f)));

                ++iLoopH;
            }

            ++iWidthIndex;

            iLoopH = 1;
        }

        rVert.emplace_back(SVector(vec3(0.0f, fRadius*fHeight*2.f, 0.0f), vec3(0.0f), vec2(0.0f)));

        assert("Number of generated vertices does not correspond what was reserved" && !((GetResW() * (GetResH()-1) + 2) != rVert.size()));

    }

    void GenIndicesData() override
    {
        uint32 iWidthIndex = 0;
        uint32 iLoopH = 0;

        uint32 iCurIndice = 1;

        const uint32 iVertNum = static_cast<uint32>(rVert.size());

        //reserve before operation to avoid memory reservetion with every new element
        rIndices.reserve((GetResW() * (GetResH()-1))*6);

        //Loop throught the width of the sphere
        while(iWidthIndex < iResW - 1)
        {

            //Bottom fan Indices
            rIndices.emplace_back(0);
            rIndices.emplace_back(1 + (iWidthIndex * (iResH-1)));
            rIndices.emplace_back(1 + ((iWidthIndex + 1) * (iResH-1)));

            //Loop throught the height of the sphere at the specific point of the width
            while(iLoopH < iResH - 2)
            {
                //Height indices travel
                rIndices.emplace_back(iCurIndice);
                rIndices.emplace_back(iCurIndice+1);
                rIndices.emplace_back(iCurIndice+iResH);

                rIndices.emplace_back(iCurIndice+iResH);
                rIndices.emplace_back(iCurIndice+iResH-1);
                rIndices.emplace_back(iCurIndice);

                ++iLoopH;
                ++iCurIndice;
            }

            //Top fan Indices
            rIndices.emplace_back(iVertNum-1);
            rIndices.emplace_back(iVertNum - 2 - (iResH-1) * iWidthIndex);
            rIndices.emplace_back(iVertNum - 2 - (iResH-1) * (iWidthIndex+1));

            iLoopH = 0;

            ++iWidthIndex;

            iCurIndice = 1 + iWidthIndex * (iResH-1);
        }

        //Looping around heigth indices
        iWidthIndex = 0;
        iCurIndice = 1 + (iResH-1) * (iResW-1);

        while(iWidthIndex < iResH-2)
        {
            rIndices.emplace_back(iCurIndice);
            rIndices.emplace_back(iCurIndice + 1);
            rIndices.emplace_back(1 + 1 * (iWidthIndex+1));
            rIndices.emplace_back(1 + 1 * (iWidthIndex+1));
            rIndices.emplace_back((iWidthIndex+1));
            rIndices.emplace_back(iCurIndice);

            ++iWidthIndex;
            ++iCurIndice;
        }

        //Looping around bottom fan indices
        rIndices.emplace_back(0);
        rIndices.emplace_back(1 + (iResW-1)*(iResH-1));
        rIndices.emplace_back(1);

        //Looping around Top fan indices
        rIndices.emplace_back(iVertNum-1);
        rIndices.emplace_back(iResH-1);
        rIndices.emplace_back(iVertNum-2);

        assert("Number of generated indices does not correspond what was reserved" && !(((GetResW() * (GetResH()-1))*6) != rIndices.size()));
    }
};

//TODO: Add correct normal and texture coord
/** @struct SShapePrimCone
*   @brief Primitive shape that generates a cone mesh
*   @todo Add correct normal and texture coord
*/
struct SShapePrimCone : SShapePrimBase
{
    SShapePrimCone() { GenCone(); }

    SShapePrimCone(uint32 IN_iResW, float IN_fRadius, float IN_fHeight)
    {
        SetResW(IN_iResW);

        SetRadius(IN_fRadius);
        SetHeight(IN_fHeight);

        GenCone();
    }

    void GenCone()
    {
        if(iResW < 3)
            iResW = 3;

        rLog.WriteAndDisplay("Generating Cone...");

        GenVertexData();
        GenIndicesData();

        rModel.AddMesh(Mesh(rVert, rIndices));

        rLog.WriteAndDisplay("Generating Done...");
    }

    void GenVertexData() override
    {
        uint32 iWidthIndex = 0;

        const float fRadDiv = TWO_PI_F/static_cast<float>(iResW);

        float fSinRadius = 0.0f, fCosRadius = 0.0f;

        //reserve before operation to avoid memory reservetion with every new element
        rVert.reserve(iResW + 2);

        rVert.emplace_back(SVector(vec3(0.0f, 0.0f, 0.0f), vec3(0.0f), vec2(0.0f)));

        while(iWidthIndex < iResW)
        {
            fSinRadius = sinf(fRadDiv * static_cast<float>(iWidthIndex + 1)) * fRadius;
            fCosRadius = cosf(fRadDiv * static_cast<float>(iWidthIndex + 1)) * fRadius;

            //Bottom
            rVert.emplace_back(
                SVector(
                    vec3(fSinRadius, 0.0f, fCosRadius),
                    vec3(0.0f),
                    vec2(0.0f)));

            ++iWidthIndex;
        }

        rVert.emplace_back(
            SVector(vec3(0.0f, fHeight, 0.0f), vec3(0.0f), vec2(0.0f)));

        assert("Number of generated vertices does not correspond what was reserved" && !((iResW + 2) != rVert.size()));

    }

    void GenIndicesData() override
    {
        uint32 iWidthIndex = 0;

        //reserve before operation to avoid memory reservetion with every new element
        rIndices.reserve(iResW * 6);

        while(iWidthIndex < iResW - 1)
        {
            //Bottom
            rIndices.emplace_back(0);
            rIndices.emplace_back(iResW - iWidthIndex);
            rIndices.emplace_back(iResW - (iWidthIndex+1));

            //Top
            rIndices.emplace_back(iResW + 1);
            rIndices.emplace_back(iWidthIndex+1);
            rIndices.emplace_back(iWidthIndex+2);

            ++iWidthIndex;
        }

        //Bottom
        rIndices.emplace_back(0);
        rIndices.emplace_back(1);
        rIndices.emplace_back(iResW);

        //Top
        rIndices.emplace_back(iResW + 1);
        rIndices.emplace_back(iResW);
        rIndices.emplace_back(1);

        assert("Number of generated indices does not correspond what was reserved" && !((iResW * 6) != rIndices.size()));
    }
};


//TODO: Add correct normal and texture coord
/** @struct SShapePrimCylinder
*   @brief Primitive shape that generates a cylinder mesh
*   @todo Add correct normal and texture coord
*/
struct SShapePrimCylinder : SShapePrimBase
{
    SShapePrimCylinder() { GenCylinder(); }

    SShapePrimCylinder(uint32 IN_iResW, float IN_fRadius, float IN_fHeight)
    {
        SetResW(IN_iResW);

        SetRadius(IN_fRadius);
        SetHeight(IN_fHeight);

        GenCylinder();
    }

    void GenCylinder()
    {
        rLog.SetLogName("LogCylinderPrimGenerator");

        if(iResW < 3)
            iResW = 3;

        rLog.WriteAndDisplay("Generating Cylinder...");

        GenVertexData();
        GenIndicesData();

        rModel.AddMesh(Mesh(rVert, rIndices));

        rLog.WriteAndDisplay("Generating Done...");
    }

    void GenVertexData() override
    {
        uint32 iWidthIndex = 0;

        const float fRadDiv = TWO_PI_F/static_cast<float>(iResW);

        float fSinRadius = 0.0f, fCosRadius = 0.0f;

        //reserve before operation to avoid memory reservetion with every new element
        rVert.reserve(iResW * 2 + 2);

        rVert.push_back(SVector(vec3(0.0f, 0.0f, 0.0f), vec3(0.0f), vec2(0.0f)));

        while(iWidthIndex < iResW)
        {
            fSinRadius = sinf(fRadDiv * static_cast<float>(iWidthIndex + 1)) * fRadius;
            fCosRadius = cosf(fRadDiv * static_cast<float>(iWidthIndex + 1)) * fRadius;

            //Bottom
            rVert.emplace_back(
                SVector(
                    vec3(fSinRadius, 0.0f, fCosRadius),
                    vec3(0.0f),
                    vec2(0.0f)));

            //Top
            rVert.emplace_back(
                SVector(
                    vec3(fSinRadius, fHeight, fCosRadius),
                    vec3(0.0f),
                    vec2(0.0f)));

            ++iWidthIndex;
        }

        rVert.emplace_back(
            SVector(vec3(0.0f, fHeight, 0.0f), vec3(0.0f), vec2(0.0f)));

        assert("Number of generated vertices does not correspond what was reserved" && !((iResW * 2 + 2) != rVert.size()));
    }

    void GenIndicesData() override
    {
        uint32 iWidthIndex = 0;

        const uint32 iMaxRound = iResW * 2;

        //reserve before operation to avoid memory reservetion with every new element
        rIndices.reserve(iResW*12);

        while(iWidthIndex < iResW - 1)
        {
            //Bottom
            rIndices.emplace_back(0);
            rIndices.emplace_back(iMaxRound + 1 - (2 * (iWidthIndex+1)));
            rIndices.emplace_back(iMaxRound + 1 - (2 * (iWidthIndex+2)));

            //Top
            rIndices.emplace_back(iMaxRound + 1);
            rIndices.emplace_back(2 * (iWidthIndex + 1));
            rIndices.emplace_back(2 * (iWidthIndex + 2));

            //Round
            rIndices.emplace_back(iMaxRound - 1 - (2 * iWidthIndex));
            rIndices.emplace_back(iMaxRound - (2 * iWidthIndex));
            rIndices.emplace_back(iMaxRound - 2 - (2 * iWidthIndex));

            rIndices.emplace_back(iMaxRound - 2 - (2 * iWidthIndex));
            rIndices.emplace_back(iMaxRound - 3 - (2 * iWidthIndex));
            rIndices.emplace_back(iMaxRound - 1 - (2 * iWidthIndex));

            ++iWidthIndex;
        }

        //Bottom
        rIndices.emplace_back(0);
        rIndices.emplace_back(1);
        rIndices.emplace_back(iMaxRound - 1);

        //Top
        rIndices.emplace_back(iMaxRound + 1);
        rIndices.emplace_back(iMaxRound);
        rIndices.emplace_back(2);

        //Round
        rIndices.emplace_back(1);
        rIndices.emplace_back(2);
        rIndices.emplace_back(iMaxRound);

        rIndices.emplace_back(iMaxRound);
        rIndices.emplace_back(iMaxRound - 1);
        rIndices.emplace_back(1);

        assert("Number of generated indices does not correspond what was reserved" && !((iResW*12) != rIndices.size()));
    }
};
