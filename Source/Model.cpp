#include "Model.h"

Model::Model() :
rLog() {}

Model::Model(vector<Mesh> const& IN_rMeshes) :
rMeshes(IN_rMeshes) {}

Model::Model(Model const& IN_rModel) :
rLog(IN_rModel.rLog),
rMeshes(IN_rModel.rMeshes),
rTransform(IN_rModel.rTransform) {}

Model::Model(Model&& IN_rModel)
{
    if(this != &IN_rModel)
    {
        rLog = IN_rModel.rLog;
        rMeshes = IN_rModel.rMeshes;
        rTransform = IN_rModel.rTransform;

        IN_rModel.rMeshes.clear();
    }
}

Model::~Model() { Destroy(); }

void Model::Destroy() {}

Model Model::operator=(Model const& IN_rModel)
{
    rLog = IN_rModel.rLog;
    rMeshes = IN_rModel.rMeshes;
    rTransform = IN_rModel.rTransform;

    return IN_rModel;
}

Model& Model::operator=(Model&& IN_rModel)
{
    if(this != &IN_rModel)
    {
        rLog = IN_rModel.rLog;
        rMeshes = IN_rModel.rMeshes;
        rTransform = IN_rModel.rTransform;
    }

    return IN_rModel;
}

void Model::Draw(Shader& IN_rShader)
{
    vector<Mesh>::iterator rIt = rMeshes.begin();

    while(rIt != rMeshes.end())
    {
        rIt->Draw(IN_rShader);

        ++rIt;
    }
}

void Model::RemoveMesh(uint64 IN_iHash)
{
	vector<Mesh>::iterator rIt = rMeshes.begin();

	while(rIt != rMeshes.end())
	{
		if(static_cast<Mesh>(*rIt).GetHash() == IN_iHash)
		{
			rMeshes.erase(rIt);

			break;
		}

		++rIt;
	}
}

//Get Mesh from the Model by id
bool Model::GetMesh(uint64 IN_iHash, Mesh& IN_rMesh)
{
	vector<Mesh>::iterator rIt = rMeshes.begin();

	while(rIt != rMeshes.end())
	{
		if(static_cast<Mesh>(*rIt).GetHash() == IN_iHash)
        {
			IN_rMesh = *rIt;

            return true;
        }

		++rIt;
	}

    return false;
}
