#include "Mesh.h"
#include "Texture.h"

uint64 MeshBase::iNumMeshes = 0;

MeshBase::MeshBase(vector<SVector>& IN_rVert, vector<uint32>& IN_rIndices) :
rVert(IN_rVert),
rIndices(IN_rIndices) {}

MeshBase::MeshBase(vector<SVector>& IN_rVert, vector<uint32>& IN_rIndices, vector<Texture>& IN_rTex) :
rVert(IN_rVert),
rIndices(IN_rIndices),
rTex(IN_rTex) {}

MeshBase::MeshBase(MeshBase const& IN_rMeshBase) :
iVAO(IN_rMeshBase.iVAO),
iVBO(IN_rMeshBase.iVBO),
iEBO(IN_rMeshBase.iEBO),
rVert(IN_rMeshBase.rVert),
rIndices(IN_rMeshBase.rIndices),
rTex(IN_rMeshBase.rTex),
eDrawMode(IN_rMeshBase.eDrawMode) {}

MeshBase::MeshBase(MeshBase&& IN_rMeshBase)
{
	if(this != &IN_rMeshBase)
	{
		iVAO = IN_rMeshBase.iVAO;
		iVBO = IN_rMeshBase.iVBO;
		iEBO = IN_rMeshBase.iEBO;
		rVert = IN_rMeshBase.rVert;
		rIndices = IN_rMeshBase.rIndices;
		rTex = IN_rMeshBase.rTex;
		eDrawMode = IN_rMeshBase.eDrawMode;
	}
}

MeshBase::~MeshBase() {}

Mesh::Mesh(
	vector<SVector>& IN_rVert,
	vector<uint32>& IN_rIndices) :
	MeshBase(IN_rVert, IN_rIndices)
	{ SetupMesh(); }

Mesh::Mesh(
	vector<SVector>& IN_rVert,
	vector<uint32>& IN_rIndices,
	vector<Texture>& IN_rTex) :
	MeshBase(IN_rVert, IN_rIndices, IN_rTex)
	{ SetupMesh(); }

Mesh::Mesh(const Mesh& IN_rMesh) :
MeshBase(IN_rMesh) { SetupMesh(); }

Mesh::Mesh(Mesh&& IN_rMesh) :
MeshBase(IN_rMesh) {}

Mesh Mesh::operator=(Mesh const& IN_rMesh)
{
	iVAO = IN_rMesh.iVAO;
	iVBO = IN_rMesh.iVBO;
	iEBO = IN_rMesh.iEBO;
	rVert = IN_rMesh.rVert;
	rIndices = IN_rMesh.rIndices;
	rTex = IN_rMesh.rTex;
	eDrawMode = IN_rMesh.eDrawMode;

	return IN_rMesh;
}

Mesh Mesh::operator=(Mesh&& IN_rMesh)
{
	if(this != &IN_rMesh)
	{
		iVAO = IN_rMesh.iVAO;
		iVBO = IN_rMesh.iVBO;
		iEBO = IN_rMesh.iEBO;
		rVert = IN_rMesh.rVert;
		rIndices = IN_rMesh.rIndices;
		rTex = IN_rMesh.rTex;
		eDrawMode = IN_rMesh.eDrawMode;
	}

	return *this;
}

Mesh::~Mesh() { Destroy(); }

void Mesh::Destroy()
{
    if (!rTex.empty())
    {
        vector<Texture>::iterator rIt = rTex.begin();

        for (rIt = rTex.begin(); rIt < rTex.end(); rIt++)
        {
            rIt->Destroy();
        }
    }
}

void Mesh::SetupMesh()
{
	glGenVertexArrays(1, &iVAO);
	glGenBuffers(1, &iVBO);
	glGenBuffers(1, &iEBO);

	glBindVertexArray(iVAO);
	glBindBuffer(
		static_cast<GLenum>(EBufferTarget::K_BUFFER_TARGET_ARRAY),
		iVBO);

	glBufferData(
		static_cast<GLenum>(EBufferTarget::K_BUFFER_TARGET_ARRAY),
		rVert.size() * sizeof(SVector),
		&rVert[0],
		static_cast<GLenum>(EBufferTexUsage::K_BUFFER_TEX_USAGE_STATIC_DRAW));

	glBindBuffer(
		static_cast<GLenum>(EBufferTarget::K_BUFFER_TARGET_ELEMENT_ARRAY),
		iEBO);

	glBufferData(
		static_cast<GLenum>(EBufferTarget::K_BUFFER_TARGET_ELEMENT_ARRAY),
		rIndices.size() * sizeof(GL_UNSIGNED_INT),
		&rIndices[0],
		static_cast<GLenum>(EBufferTexUsage::K_BUFFER_TEX_USAGE_STATIC_DRAW));

	//Vertex rPos
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(
		0,
		3,
		GL_FLOAT,
		GL_FALSE,
		sizeof(SVector),
		(void*) offsetof(SVector, rPos));

	//Vertex rNorm
	glEnableVertexAttribArray(1);
	glVertexAttribPointer(
		1,
		3,
		GL_FLOAT,
		GL_FALSE,
		sizeof(SVector),
		(void*) offsetof(SVector, rNorm));

	//Vertex Texture Coords
	glEnableVertexAttribArray(2);
	glVertexAttribPointer(
		2,
		2,
		GL_FLOAT,
		GL_FALSE,
		sizeof(SVector),
		(void*) offsetof(SVector, rTexCoords));

	glBindVertexArray(0);
}

void Mesh::Draw(Shader& IN_rShader)
{
	if (!rTex.empty())
	{
		uint32 iDiffNr = 1;
		uint32 iSpecNr = 1;
		uint32 iDrawIndex = 0;

		string Number = "";

		while(iDrawIndex < rTex.size())
		{
			glActiveTexture(static_cast<GLenum>(ETexSlot::K_TEX_SLOT0) + iDrawIndex);

			if (rTex[iDrawIndex].GetTexType() == ETexType::K_TEX_TYPE_ALBEDO)
				Number = to_string(iDiffNr++);
			else if (rTex[iDrawIndex].GetTexType() == ETexType::K_TEX_TYPE_SPECULAR)
				Number = to_string(iSpecNr++);

			IN_rShader.SetInt(
				("Material." + to_string(static_cast<int32>(rTex[iDrawIndex].GetTexType())) + "." + Number).c_str(),
					static_cast<int32>(iDrawIndex));

			glBindTexture(
				static_cast<GLenum>(rTex[iDrawIndex].GetTexDataType()),
				rTex[iDrawIndex].GetId());

			Number = "";

			++iDrawIndex;
		}
		glActiveTexture(static_cast<GLenum>(ETexSlot::K_TEX_SLOT0));
	}



	glBindVertexArray(iVAO);

	glDrawElements(
		static_cast<GLenum>(eDrawMode),
		static_cast<GLsizei>(rIndices.size()),
		GL_UNSIGNED_INT,
		(void*)NULL);

	glBindVertexArray(0);
}
