#include "Import.h"
#include "Texture.h"
#include <assimp/material.h>

Log Import::rLog("LogImport");

Import* Import::pImport = nullptr;

Import::Import() {}

void Import::LoadModel(char const* IN_sPath, Model& IN_rModel)
{
    Importer rImporter;

    vector<Mesh> rMeshes;

    string const sDirectory = string(IN_sPath).substr(0, string(IN_sPath).find_last_of("/"));

    aiScene const* pScene = rImporter.ReadFile(IN_sPath, aiProcess_Triangulate | aiProcess_FlipUVs);

    if (!pScene || pScene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !pScene->mRootNode)
    {
        string ErrorMsg = "ERROR::ASSIMP::";

        rLog.WriteAndDisplay(ErrorMsg.append(rImporter.GetErrorString()), ELogSeverity::K_LOG_SEVERITY_ERROR);
    }

    ProcessNode(sDirectory, pScene->mRootNode, pScene, rMeshes);

    IN_rModel.SetMeshList(rMeshes);
}

Import* Import::GetInstance()
{
    if(pImport == nullptr)
        pImport = new Import();

    return pImport;
}

//Process scene nodes
void Import::ProcessNode(string const& IN_sDir, aiNode* IN_rNode, aiScene const* IN_rScene, vector<Mesh>& IN_rMeshes)
{
    uint64 iMeshIndex = 0;

    while(iMeshIndex < IN_rNode->mNumMeshes)
    {
        aiMesh* rMesh = IN_rScene->mMeshes[IN_rNode->mMeshes[iMeshIndex]];
        IN_rMeshes.push_back(ProcessMesh(IN_sDir, rMesh, IN_rScene));

        ++iMeshIndex;
    }

    iMeshIndex = 0;

    while(iMeshIndex < IN_rNode->mNumChildren)
    {
        ProcessNode(IN_sDir, IN_rNode->mChildren[iMeshIndex], IN_rScene, IN_rMeshes);

        ++iMeshIndex;
    }
}

//Load mesh object
Mesh Import::ProcessMesh(string const& IN_sDir, aiMesh* IN_rMesh, aiScene const* IN_rScene)
{
    vector<SVector> rVert;
    vector<uint32> rIndices;
    vector<Texture> rTempTex;

    uint32 iVertIndex = 0;

    SVector rVertex;
    aiFace rFace;

    //Get Vertices, rNorm and UV from mesh
    while(iVertIndex < IN_rMesh->mNumVertices)
    {
        rVertex.rPos.x = IN_rMesh->mVertices[iVertIndex].x;
        rVertex.rPos.y = IN_rMesh->mVertices[iVertIndex].y;
        rVertex.rPos.z = IN_rMesh->mVertices[iVertIndex].z;

        rVertex.rNorm.x = IN_rMesh->mNormals[iVertIndex].x;
        rVertex.rNorm.y = IN_rMesh->mNormals[iVertIndex].y;
        rVertex.rNorm.z = IN_rMesh->mNormals[iVertIndex].z;

        if (IN_rMesh->mTextureCoords[0] != nullptr)
        {
            rVertex.rTexCoords.x = IN_rMesh->mTextureCoords[0][iVertIndex].x;
            rVertex.rTexCoords.y = IN_rMesh->mTextureCoords[0][iVertIndex].y;
        }
        else
            rVertex.rTexCoords = vec2(0.0f, 0.0f);

        rVert.push_back(rVertex);

        ++iVertIndex;
    }

    uint32 iMeshIndex = 0;
    uint32 iIndicesIndex = 0;

    //Get Faces from mesh
    while(iMeshIndex < IN_rMesh->mNumFaces)
    {
        rFace = IN_rMesh->mFaces[iMeshIndex];

        while(iIndicesIndex < rFace.mNumIndices)
        {
            rIndices.push_back(rFace.mIndices[iIndicesIndex]);

            ++iIndicesIndex;
        }

        iIndicesIndex = 0;

        ++iMeshIndex;
    }

    //Detect materials and load necessary linked textures to materials
    if (IN_rMesh->mMaterialIndex > 0)
    {
        aiMaterial* rMat = IN_rScene->mMaterials[IN_rMesh->mMaterialIndex];

        vector<Texture> rDiffuseMaps = LoadMaterialTextures(IN_sDir, rMat, static_cast<aiTextureType>(ETexType::K_TEX_TYPE_DIFFUSE));
        rTempTex.insert(rTempTex.end(), rDiffuseMaps.begin(), rDiffuseMaps.end());

        vector<Texture> rSpecularMaps = LoadMaterialTextures(IN_sDir, rMat, static_cast<aiTextureType>(ETexType::K_TEX_TYPE_SPECULAR));
        rTempTex.insert(rTempTex.end(), rSpecularMaps.begin(), rSpecularMaps.end());
    }

    return Mesh(rVert, rIndices, rTempTex);
}

//Load texture for material linking
vector<Texture> Import::LoadMaterialTextures(string const& IN_sDir, aiMaterial* IN_rMat, aiTextureType IN_rType)
{
    vector<Texture> rTempTex;

    uint32 const iTexCount = IN_rMat->GetTextureCount(IN_rType);

    aiString sStr;

    string TempPath = "";

    uint32 iTexIndex = 0;
    uint32 iSubIndex = 0;

    while(iTexIndex < iTexCount)
    {
        IN_rMat->GetTexture(IN_rType, iTexIndex, &sStr);

        TempPath = "";

        TempPath.append(IN_sDir);
        TempPath.append("/");
        TempPath.append(sStr.C_Str());

        while(iSubIndex < rTempTex.size())
        {
            if (rTempTex[iSubIndex].sPath == TempPath)
                cout << rTempTex[iSubIndex].sPath << "\r\n";

            ++iSubIndex;
        }

        iSubIndex = 0;

        rTempTex.push_back(Texture(TempPath.c_str(), IN_rType, ETexDataType::K_TEX_DATA_TYPE_1D, ETexSlot::K_TEX_SLOT0));

        ++iTexIndex;
    }

    return rTempTex;
}
