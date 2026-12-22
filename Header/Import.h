#pragma once


#include <vector>
#include <string>

#include "assimp/Importer.hpp"
#include "assimp/scene.h"
#include "assimp/postprocess.h"

#include "Vector.h"
#include "Mesh.h"
#include "Texture.h"
#include "Model.h"

using std::string, std::vector;

using Assimp::Importer;

using Kronos::Primitives::uint32;


/** @class Import
*   @brief Singleton importer class.
*
*   The singleton class imports object from files.
*/
//Load Object
class Import
{
public:
    Import(Import const&) = delete;
    Import(Import&&) = delete;

    Import& operator=(Import const&) = delete;
    Import& operator=(Import&&) = delete;


    //Load Object
    static void LoadModel(char const* IN_sPath, Model& IN_rModel);
    static inline void LoadModel(string& IN_sPath, Model& IN_rModel);

    static Import* GetInstance();

protected:

    static Log rLog;

private:

    static Import* pImport;

    Import();
    ~Import();

    //Process scene nodes
	static void ProcessNode(string const& IN_sDirectory, aiNode* IN_rNode, aiScene const* IN_rScene, vector<Mesh>& IN_rMeshes);
    //Load mesh object
	static Mesh ProcessMesh(string const& IN_sDirectory, aiMesh* IN_rMesh, aiScene const* IN_rScene);
    //Load texture for material linking
	static vector<Texture> LoadMaterialTextures(string const& IN_sDirectory, aiMaterial* IN_rMat, aiTextureType IN_rType);

};

inline void Import::LoadModel(string& IN_sPath, Model& IN_rModel) { LoadModel(IN_sPath.c_str(), IN_rModel); }
