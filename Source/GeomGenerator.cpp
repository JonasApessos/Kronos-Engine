#include "GeomGenerator.h"

GeomGenerator::GeomGenerator() { Init(); }

GeomGenerator::GeomGenerator(uint32 IN_iVertNum, uint32 IN_iHorizontalSub, uint32 IN_iVerticalSub) :
iVertNum(IN_iVertNum) { Init(); }

GeomGenerator::GeomGenerator(GeomGenerator const& IN_rGeomGen)
{
    iVertNum = IN_rGeomGen.iVertNum;

    Init();
}

GeomGenerator::GeomGenerator(GeomGenerator&& IN_rGeomGen)
{
    if(this != &IN_rGeomGen)
        iVertNum = IN_rGeomGen.iVertNum;
}

GeomGenerator GeomGenerator::operator=(GeomGenerator const& IN_rGeomGen)
{
    iVertNum = IN_rGeomGen.iVertNum;

    return IN_rGeomGen;
}

GeomGenerator GeomGenerator::operator=(GeomGenerator&& IN_rGeomGen)
{
    if(this != &IN_rGeomGen)
        iVertNum = IN_rGeomGen.iVertNum;

    return *this;
}

void GeomGenerator::SetVertexPosition(vec3 const& IN_rVect)
{
    uint32 iVertIndex = 0;

    while(iVertIndex < rVectList.size())
    {
        rVectList[iVertIndex].SetPosition(IN_rVect);

        ++iVertIndex;
    }
}

void GeomGenerator::SetVertexPosition(vector<vec3> const& IN_rVectList)
{
    uint32 iVertIndex = 0;

    uint32 iSize = static_cast<uint32>((rVectList.size() - IN_rVectList.size()) ? rVectList.size() : IN_rVectList.size());

    while(iVertIndex < iSize)
    {
        rVectList[iVertIndex].SetPosition(IN_rVectList[iVertIndex]);

        ++iVertIndex;
    }
}

void GeomGenerator::VertexLoop()
{

}

void GeomGenerator::Init()
{
    uint32 iVertIndex = 0;

    while(iVertIndex < iVertNum)
    {
        rVectList.push_back(SVector());

        ++iVertIndex;
    }
}
