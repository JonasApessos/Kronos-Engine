#pragma once

#include <vector>

#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"

#include "Object.h"
#include "Mesh.h"

using std::vector;
using glm::vec3, glm::mat4;

/** @class Model
*   @brief class than manages meshes nodes*/
class Model : public Object3D
{
public:
	Model();
	Model(vector<Mesh> const& IN_rMeshes);
	Model(Model const& IN_rModel);
	Model(Model&& IN_rModel);


	Model operator=(Model const& IN_rModel);
	Model& operator=(Model&& IN_rModel);

	~Model();

	inline void SetMeshList(vector<Mesh> const& IN_rMeshes);

	bool GetMesh(uint64 IN_iHash, Mesh& IN_rMesh);
	inline vector<Mesh> GetMeshList();
	inline mat4 GetTransformMatrix() const;

	void Destroy();

	inline void AddMesh(Mesh const& IN_rMesh);

	void RemoveMesh(uint64 IN_iHash);

	inline void Transform(vec3 const& IN_rTranslate, float IN_fDegrees, vec3 const& IN_rRotate, vec3 const& IN_rScale);

	inline void Translate(vec3 const& IN_rTranslate);
	inline void Rotate(float IN_fDegrees, vec3 const& IN_rRotate);
	inline void Scale(vec3 const& IN_rScale);

	void Draw(Shader& IN_rShader);

	void Merge(Model const& IN_rModel);

protected:
	Log rLog = Log("LogModel");

private:
	vector<Mesh> rMeshes;
	mat4 rTransform = mat4(1.0f);
};

inline void Model::SetMeshList(vector<Mesh> const& IN_rMeshes) { rMeshes = IN_rMeshes; }

//Get Mesh list from the Model
inline vector<Mesh> Model::GetMeshList() { return rMeshes; }

inline mat4 Model::GetTransformMatrix() const { return rTransform; }

inline void Model::Transform(vec3 const& IN_rTranslate, float IN_fDegrees, vec3 const& IN_rRotate, vec3 const& IN_rScale)
{
	Scale(IN_rScale);
	Rotate(IN_fDegrees, IN_rRotate);
	Translate(IN_rTranslate);
}

inline void Model::Translate(vec3 const& IN_rTranslate) { rTransform = glm::translate(rTransform, IN_rTranslate); }
inline void Model::Rotate(float IN_fDegrees, vec3 const& IN_rRotate) { rTransform = glm::rotate(rTransform, glm::radians(IN_fDegrees), IN_rRotate); }
inline void Model::Scale(vec3 const& IN_rScale) { rTransform = glm::scale(rTransform, IN_rScale); }

//Add Mesh in the Model
inline void Model::AddMesh(Mesh const& IN_rMesh) { rMeshes.push_back(IN_rMesh); }
