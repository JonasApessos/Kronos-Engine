#pragma once

#include <string>
#include <vector>

#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"

#include "Math.h"
#include "Object.h"
#include "Vector.h"
#include "Texture.h"
#include "Shader.h"

using std::string, std::vector, std::to_string, std::hash, std::end, std::begin, std::max_element;

using glm::vec4, glm::rotate;

using Kronos::Primitives::uint32, Kronos::Primitives::uint64;

enum class EBufferTarget : uint32
{
	K_BUFFER_TARGET_ARRAY = GL_ARRAY_BUFFER,
	K_BUFFER_TARGET_ATOMIC_COUNTER = GL_ATOMIC_COUNTER_BUFFER,
	K_BUFFER_TARGET_COPY_READ = GL_COPY_READ_BUFFER,
	K_BUFFER_TARGET_COPY_WRITE = GL_COPY_WRITE_BUFFER,
	K_BUFFER_TARGET_DISPATCH_INDIRECT = GL_DISPATCH_INDIRECT_BUFFER,
	K_BUFFER_TARGET_DRAW_INDIRECT = GL_DRAW_INDIRECT_BUFFER,
	K_BUFFER_TARGET_ELEMENT_ARRAY = GL_ELEMENT_ARRAY_BUFFER,
	K_BUFFER_TARGET_PIXEL_PACK = GL_PIXEL_PACK_BUFFER,
	K_BUFFER_TARGET_PIXEL_UNPACK = GL_PIXEL_UNPACK_BUFFER,
	K_BUFFER_TARGET_QUERY = GL_QUERY_BUFFER,
	K_BUFFER_TARGET_SHADER_STORAGE = GL_SHADER_STORAGE_BUFFER,
	K_BUFFER_TARGET_TEXTURE = GL_TEXTURE_BUFFER,
	K_BUFFER_TARGET_TRANSFORM_FEEDBACK = GL_TRANSFORM_FEEDBACK_BUFFER,
	K_BUFFER_TARGET_UNIFORM = GL_UNIFORM_BUFFER
};

enum class EBufferTexUsage : uint32
{
	K_BUFFER_TEX_USAGE_STREAM_DRAW = GL_STREAM_DRAW,
	K_BUFFER_TEX_USAGE_STREAM_READ = GL_STREAM_READ,
	K_BUFFER_TEX_USAGE_STREAM_COPY = GL_STREAM_COPY,
	K_BUFFER_TEX_USAGE_STATIC_DRAW = GL_STATIC_DRAW,
	K_BUFFER_TEX_USAGE_STATIC_READ = GL_STATIC_READ,
	K_BUFFER_TEX_USAGE_STATIC_COPY = GL_STATIC_COPY,
	K_BUFFER_TEX_USAGE_DYNAMIC_DRAW = GL_DYNAMIC_DRAW,
	K_BUFFER_TEX_USAGE_DYNAMIC_READ = GL_DYNAMIC_READ,
	K_BUFFER_TEX_USAGE_DYNAMIC_COPY = GL_DYNAMIC_COPY
};

enum class EDrawMode : uint32
{
	K_DRAW_MODE_POINTS = GL_POINTS,
	K_DRAW_MODE_LINE_STRIP = GL_LINE_STRIP,
	K_DRAW_MODE_LINE_LOOP = GL_LINE_LOOP,
	K_DRAW_MODE_LINES = GL_LINES,
	K_DRAW_MODE_LINE_STRIP_ADJACENCY = GL_LINE_STRIP_ADJACENCY,
	K_DRAW_MODE_LINES_ADJACENCY = GL_LINES_ADJACENCY,
	K_DRAW_MODE_TRIANGLE_STRIP = GL_TRIANGLE_STRIP,
	K_DRAW_MODE_TRIANGLE_FAN = GL_TRIANGLE_FAN,
	K_DRAW_MODE_TRIANGLES = GL_TRIANGLES,
	K_DRAW_MODE_TRIANGLE_STRIP_ADJACENCY = GL_TRIANGLE_STRIP_ADJACENCY,
	K_DRAW_MODE_TRIANGLES_ADJACENCY = GL_TRIANGLES_ADJACENCY,
	K_DRAW_MODE_PATHES = GL_PATCHES
};


/** @class MeshBase
*   @brief Abstract class for geometry mesh.
*
*   Abstract class to manage geometry mesh.
*/
class MeshBase : public Object3D
{
public:
	/**
	 * @param IN_rVert
	 * @param IN_rIndices
	 * @brief Constructor
	 */
	MeshBase(vector<SVector>& IN_rVert, vector<uint32>& IN_rIndices);
	/**
	 * @param IN_rVert
	 * @param IN_rIndices
	 * @param IN_rTex
	 * @brief Constructor
	 * @deprecated This Will be removed in the future
	*/
	MeshBase(vector<SVector>& IN_rVert, vector<uint32>& IN_rIndices, vector<Texture>& IN_rTex);
	/**
	 * @param IN_rBaseMesh
	 * @brief Copy constructor
	*/
	MeshBase(MeshBase const& IN_rBaseMesh);
	/**
	 * @param IN_rBaseMesh
	 * @brief Move Constructor
	*/
	MeshBase(MeshBase&& IN_rBaseMesh);

	virtual ~MeshBase() = 0; //!< @brief Destructor

	constexpr inline void SetDrawMode(EDrawMode IN_eDrawMode);

	constexpr inline uint32 GetVAO() const;	//!< Get the Vertex Array Object
	constexpr inline uint32 GetVBO() const; //!< Get the Vertex Buffer Object
	constexpr inline uint32 GetEBO() const; //!< Get the Element Buffer Object

	inline vector<SVector> GetVertices() const; //!< Get Vertices array
	inline vector<uint32> GetIndices() const; //!< Get Indices array
	inline vector<Texture> GetTextures() const; //!< Get Textures array @deprecated This will be removed in the future

	inline EDrawMode GetDrawMode() const;

	inline void TranslateOffset(vec3 const& IN_rVect);
	inline void RotateOffset(float IN_fRad, vec3 const& IN_rVect);
	inline void ScaleOffset(vec3 const& IN_rVect);

	virtual void Draw(Shader& IN_rShader) = 0; //!< Abstract method, Draw the mesh list

	inline void Merge(MeshBase const& IN_rMesh);

protected:
	uint32 iVAO, iVBO, iEBO;

	vector<SVector> rVert; //!< Vertices Array
	vector<uint32> rIndices; //!< Indices Array
	vector<Texture> rTex; //!< Textures Array @deprecated This Will be removed in the future

	EDrawMode eDrawMode = EDrawMode::K_DRAW_MODE_TRIANGLES;

	virtual void SetupMesh() = 0; //!< Abstract method, Setup the geometric mesh, runs on construction of object

private:
	static uint64 iNumMeshes;
};

constexpr inline void MeshBase::SetDrawMode(EDrawMode IN_eDrawMode) { eDrawMode = IN_eDrawMode; }

constexpr inline uint32 MeshBase::GetVAO() const { return iVAO; }
constexpr inline uint32 MeshBase::GetVBO() const { return iVBO; }
constexpr inline uint32 MeshBase::GetEBO() const { return iEBO; }

inline vector<SVector> MeshBase::GetVertices() const { return rVert; }
inline vector<uint32> MeshBase::GetIndices() const { return rIndices; }
inline vector<Texture> MeshBase::GetTextures() const { return rTex; }

inline EDrawMode MeshBase::GetDrawMode() const { return eDrawMode; }

inline void MeshBase::TranslateOffset(vec3 const& IN_rVect)
{
	uint32 i = 0;

	while(i < rVert.size())
	{
		rVert[i].rPos += IN_rVect;

		++i;
	}
}

inline void MeshBase::RotateOffset(float IN_fRad, vec3 const& IN_rVect)
{
	uint32 i = 0;

	const mat4 MatTest = glm::rotate(mat4(1.0f), IN_fRad, IN_rVect);

	while(i < rVert.size())
	{
		rVert[i].rPos = MatTest * vec4(rVert[i].rPos, 0.f);

		++i;
	}
}

inline void MeshBase::ScaleOffset(vec3 const& IN_rVect)
{
	uint32 i = 0;

	while(i < rVert.size())
	{
		rVert[i].rPos *= IN_rVect;

		++i;
	}
}

inline void MeshBase::Merge(MeshBase const& IN_rMesh)
{
	uint32 iLoop = 0;
	//Max index element
	uint32 iMaxElem = 0;

	//Merge vertices
	rVert.insert(end(rVert), begin(IN_rMesh.rVert), end(IN_rMesh.rVert));

	rIndices.reserve(IN_rMesh.rIndices.size());

	iMaxElem = *max_element(begin(rIndices), end(rIndices))+1;

	//Merge indices with offset
	while(iLoop < IN_rMesh.rIndices.size())
	{
		rIndices.emplace_back((IN_rMesh.rIndices[iLoop] + iMaxElem));

		++iLoop;
	}
}

/** @class Mesh
*   @brief class to manages geometry
*	@todo move the texture array to a material class for better managment
*
*   class to manages geometry
*/
class Mesh : public MeshBase
{
public:
	/**
	 * @param IN_rVert
	 * @param IN_rIndices
	 * @brief Constructor
	 */
	Mesh(vector<SVector>& IN_rVert, vector<uint32>& IN_rIndices);
	/**
	 * @param IN_rVert
	 * @param IN_rIndices
	 * @param IN_rTex
	 * @brief Constructor
	 * @deprecated this constructor will be removed.
	 */
	Mesh(vector<SVector>& IN_rVert, vector<uint32>& IN_rIndices, vector<Texture>& IN_rTex);
	/**
	 * @param IN_rMesh
	 * @brief Copy constructor
	 */
	Mesh(Mesh const& IN_rMesh);
	/**
	 * @param IN_rMesh
	 * @brief Move constructor
	 */
	Mesh(Mesh&& IN_rMesh);

	Mesh operator=(Mesh const& IN_rMesh);
	Mesh operator=(Mesh&& IN_rMesh);

	void Draw(Shader& IN_rShader) override;

	~Mesh();

	void Destroy();
protected:
	Log rLog = Log("LogMesh");

	virtual void SetupMesh() override;
private:

};
