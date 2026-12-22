#pragma once

#include "Primitives.h"
#include "Standard.h"

#include "Log.h"
#include "Vector.h"

using Kronos::Primitives::uint32;

/** @enum EEnableMode
	@brief Enable types for glEnable() for opengl*/
enum class EEnableMode : uint32
{
	K_ENABLE_MODE_BLEND = GL_BLEND,
	K_ENABLE_MODE_CLIP_DISTANCE = GL_CLIP_DISTANCE0,
	K_ENABLE_MODE_COLOR_LOGIC_OP = GL_COLOR_LOGIC_OP,
	K_ENABLE_MODE_CULL_FACE = GL_CULL_FACE,
	K_ENABLE_MODE_DEBUG_OUTPUT = GL_DEBUG_OUTPUT,
	K_ENABLE_MODE_DEBUG_OUTPUT_SYNCHRONOUS = GL_DEBUG_OUTPUT_SYNCHRONOUS,
	K_ENABLE_MODE_DEPTH_CLAMP = GL_DEPTH_CLAMP,
	K_ENABLE_MODE_DEPTH_TEST = GL_DEPTH_TEST,
	K_ENABLE_MODE_DITHER = GL_DITHER,
	K_ENABLE_MODE_FRAMEBUFFER_SRGB = GL_FRAMEBUFFER_SRGB,
	K_ENABLE_MODE_LINE_SMOOTH = GL_LINE_SMOOTH,
	K_ENABLE_MODE_MULTISAMPLE = GL_MULTISAMPLE,
	K_ENABLE_MODE_POLYGON_OFFSET_FILL = GL_POLYGON_OFFSET_FILL,
	K_ENABLE_MODE_POLYGON_OFFSET_LINE = GL_POLYGON_OFFSET_LINE,
	K_ENABLE_MODE_POLYGON_OFFSET_POINT = GL_POLYGON_OFFSET_POINT,
	K_ENABLE_MODE_POLYGON_SMOOTH = GL_POLYGON_SMOOTH,
	K_ENABLE_MODE_PRIMITIVE_RESTART = GL_PRIMITIVE_RESTART,
	K_ENABLE_MODE_PRIMITIVE_RESTART_FIXED_INDEX = GL_PRIMITIVE_RESTART_FIXED_INDEX,
	K_ENABLE_MODE_RASTERIZER_DISCARD = GL_RASTERIZER_DISCARD,
	K_ENABLE_MODE_SAMPLE_ALPHA_TO_COVERAGE = GL_SAMPLE_ALPHA_TO_COVERAGE,
	K_ENABLE_MODE_SAMPLE_ALPHA_TO_ONE = GL_SAMPLE_ALPHA_TO_ONE,
	K_ENABLE_MODE_SAMPLE_COVERAGE = GL_SAMPLE_COVERAGE,
	K_ENABLE_MODE_SAMPLE_SHADING = GL_SAMPLE_SHADING,
	K_ENABLE_MODE_SAMPLE_MASK = GL_SAMPLE_MASK,
	K_ENABLE_MODE_SCISSOR_TEST = GL_SCISSOR_TEST,
	K_ENABLE_MODE_STENCIL_TEST = GL_STENCIL_TEST,
	K_ENABLE_MODE_TEXTURE_CUBEMAP_SEAMLESS = GL_TEXTURE_CUBE_MAP_SEAMLESS,
	K_ENABLE_MODE_PROGRAM_POINT_SIZE = GL_PROGRAM_POINT_SIZE
};

/** @enum EDrawBuffer
	@brief Draw for frame buffer for opengl*/
enum class EDrawBuffer : uint32
{
	K_DRAW_BUFFER_NONE = GL_NONE,
	K_DRAW_BUFFER_FRONT_LEFT = GL_FRONT_LEFT,
	K_DRAW_BUFFER_FRONT_RIGHT = GL_FRONT_RIGHT,
	K_DRAW_BUFFER_BACK_LEFT = GL_BACK_LEFT,
	K_DRAW_BUFFER_BACK_RIGHT = GL_BACK_RIGHT,
	K_DRAW_BUFFER_FRONT = GL_FRONT,
	K_DRAW_BUFFER_BACK = GL_BACK,
	K_DRAW_BUFFER_LEFT = GL_LEFT,
	K_DRAW_BUFFER_RIGHT = GL_RIGHT,
	K_DRAW_BUFFER_FRONT_AND_BACK = GL_FRONT_AND_BACK,
};

/** @enum EFunc
	@brief Logic func for opengl*/
enum class EFunc : uint32
{
	K_FUNC_NEVER = GL_NEVER,
	K_FUNC_LESS = GL_LESS,
	K_FUNC_EQUAL = GL_EQUAL,
	K_FUNC_LEQUAL = GL_LEQUAL,
	K_FUNC_GREATER = GL_GREATER,
	K_FUNC_NOTEQUAL = GL_NOTEQUAL,
	K_FUNC_GEQUAL = GL_GEQUAL,
	K_FUNC_ALWAYS = GL_ALWAYS
};

/** @enum ECullFace
	@brief face culling type for opengl*/
enum class ECullFace : uint32
{
	K_CULL_BACK = GL_BACK,
	K_CULL_FACE = GL_CULL_FACE,
	K_CULL_FRONT_AND_BACK = GL_FRONT_AND_BACK
};

/** @enum EStencilOp
	@brief stencil operation for opengl*/
enum class EStencilOp : uint32
{
	K_STENCIL_KEEP = GL_KEEP,
	K_STENCIL_ZERO = GL_ZERO,
	K_STENCIL_REPLACE = GL_REPLACE,
	K_STENCIL_INCR = GL_INCR,
	K_STENCIL_INCR_WRAP = GL_INCR_WRAP,
	K_STENCIL_DECR = GL_DECR,
	K_STENCIL_DECR_WRAP = GL_DECR_WRAP,
	K_STENCIL_INVERT = GL_INVERT
};

/** @enum EPolygonMode
	@brief polygon mode type for opengl*/
enum class EPolygonMode : uint32
{
	K_POLY_MODE_POINT = GL_POINT,
	K_POLY_MODE_LINE = GL_LINE,
	K_POLY_MODE_FILL = GL_FILL
};

/** @enum EClearBuffer
	@brief clear buffer type for opengl*/
enum EClearBuffer : uint32
{
	K_CLEAR_BUFFER_COLOR_BIT = GL_COLOR_BUFFER_BIT,
	K_CLEAR_BUFFER_DEPTH_BIT = GL_DEPTH_BUFFER_BIT,
	K_CLEAR_BUFFER_STENCIL_BIT = GL_STENCIL_BUFFER_BIT
};

/** @enum EViewMode
	@brief view mode type*/
enum class EViewMode : uint32
{
	K_VIEW_MODE_SOLID = 0,
	K_VIEW_MODE_UNLIT = 1,
	K_VIEW_MODE_WIREFRAME = 2,
	K_VIEW_MODE_COLOR = 3,
	K_VIEW_MODE_SHADOW = 4,
	K_VIEW_MODE_PREVIEW = 5
};

//TODO:Extend documentation
/** @class Renderer
*   @brief Handles rendering context
*	@todo Extend documentation
*/
class Renderer
{
public:
	Renderer();

	~Renderer();

	void Init();

	void EnableMode(EEnableMode IN_eEnable, bool IN_bEnable);

	inline void Clear();

	inline void EnableDepthMask(bool IN_bEnable);

	inline bool IsModeEnabled(EEnableMode IN_eEnable);

	inline void SetCullFace(ECullFace IN_eCullFace);

	inline void SetStencilMask(uint32 IN_iStencilMask);

	inline void SetStencilFunc(EFunc IN_eFunc, int32 IN_iRef);
	inline void SetStencilFunc(EFunc IN_eFunc, int32 IN_iRef, uint32 IN_iMask);

	inline void SetStencilOp(EStencilOp IN_eStencilOp);
	inline void SetStencilOp(EStencilOp IN_eStencilOpFail, EStencilOp IN_eStencilOpZFail, EStencilOp IN_eStencilOpPass);

	inline void SetPolygonMode(ECullFace IN_eCullFace, EPolygonMode IN_ePolygoneMode);

	inline void SetDepthFunc(EFunc const IN_rFlag);

	inline void SetClearBuffer(uint32 IN_iClearFlag);

	inline void SetClearColor(float IN_fRGB, float IN_fAlpha);
	inline void SetClearColor(float IN_fR, float IN_fG, float IN_fB, float IN_fAlpha);
	inline void SetClearColor(vec3 const& IN_rColor, float IN_fAlpha);

	inline EViewMode GetViewMode() const;

	inline ECullFace GetCullFace() const;
	inline EDrawBuffer GetDrawBuffer() const;


protected:
	//TODO: in the future there will be a factory class making those!
	Log rLog = Log("LogRenderer");

	string TransModeToStr(EEnableMode IN_eEnable);

private:

	uint32 iClearBufferBit = EClearBuffer::K_CLEAR_BUFFER_COLOR_BIT;

	uint32 iStencilMask = 0xFF;

	ECullFace eCullFace = ECullFace::K_CULL_BACK;
	EDrawBuffer eDrawBuffer = EDrawBuffer::K_DRAW_BUFFER_FRONT;
	EFunc eDepthFunc = EFunc::K_FUNC_LESS;
	EFunc eStencilFunc = EFunc::K_FUNC_GEQUAL;
	EStencilOp eStencilOp = EStencilOp::K_STENCIL_KEEP;
	EPolygonMode ePolygonMode = EPolygonMode::K_POLY_MODE_FILL;
	EViewMode eViewMode = EViewMode::K_VIEW_MODE_SOLID;

};

inline void Renderer::EnableDepthMask(bool IN_bEnable) { glDepthMask(static_cast<GLboolean>(IN_bEnable)); }

inline void Renderer::Clear() { glClear(iClearBufferBit); }

inline bool Renderer::IsModeEnabled(EEnableMode IN_eEnable) { return static_cast<bool>(glIsEnabled(static_cast<GLenum>(IN_eEnable))); }

inline void Renderer::SetCullFace(ECullFace IN_eCullFace) { eCullFace = IN_eCullFace;  glCullFace(static_cast<GLenum>(eCullFace)); }

inline void Renderer::SetStencilMask(uint32 IN_iStencilMask) { iStencilMask = IN_iStencilMask;  glStencilMask(static_cast<GLuint>(iStencilMask)); }

inline void Renderer::SetStencilFunc(EFunc IN_eFunc, int32 IN_iRef)
{
	glStencilFunc(static_cast<GLenum>(IN_eFunc), static_cast<GLint>(IN_iRef), static_cast<GLuint>(iStencilMask));
}

inline void Renderer::SetStencilFunc(EFunc IN_eFunc, int32 IN_iRef, uint32 IN_iMask)
{
	glStencilFunc(static_cast<GLenum>(IN_eFunc), static_cast<GLint>(IN_iRef), static_cast<GLuint>(IN_iMask));
}

inline void Renderer::SetStencilOp(EStencilOp IN_eStencilOp)
{
	eStencilOp = IN_eStencilOp;
	glStencilOp(static_cast<GLenum>(eStencilOp), static_cast<GLenum>(eStencilOp), static_cast<GLenum>(eStencilOp));
}

inline void Renderer::SetStencilOp(EStencilOp IN_eStencilOpFail, EStencilOp IN_eStencilOpZFail, EStencilOp IN_eStencilOpPass)
{
	eStencilOp = IN_eStencilOpPass;

	glStencilOp(static_cast<GLenum>(IN_eStencilOpFail), static_cast<GLenum>(IN_eStencilOpZFail), static_cast<GLenum>(eStencilOp));
}

inline void Renderer::SetPolygonMode(ECullFace IN_eCullFace, EPolygonMode IN_ePolygoneMode)
{
	ePolygonMode = IN_ePolygoneMode;
	glPolygonMode(static_cast<GLenum>(IN_eCullFace), static_cast<GLenum>(IN_ePolygoneMode));
}


inline void Renderer::SetClearColor(float IN_fRGB, float IN_fAlpha)
{
	glClearColor(static_cast<GLclampf>(IN_fRGB), static_cast<GLclampf>(IN_fRGB), static_cast<GLclampf>(IN_fRGB), static_cast<GLclampf>(IN_fAlpha));
}

inline void Renderer::SetClearColor(float IN_fR, float IN_fG, float IN_fB, float IN_fAlpha)
{
	glClearColor(static_cast<GLclampf>(IN_fR), static_cast<GLclampf>(IN_fG), static_cast<GLclampf>(IN_fB), static_cast<GLclampf>(IN_fAlpha));
}

inline void Renderer::SetClearColor(vec3 const& IN_rColor, float IN_fAlpha)
{
	glClearColor(static_cast<GLclampf>(IN_rColor.r), static_cast<GLclampf>(IN_rColor.g), static_cast<GLclampf>(IN_rColor.b), static_cast<GLclampf>(IN_fAlpha));
}

inline void Renderer::SetDepthFunc(EFunc const IN_eFunc) { glDepthFunc(static_cast<GLenum>(IN_eFunc)); }

inline void Renderer::SetClearBuffer(uint32 IN_iClearFlag) { iClearBufferBit = IN_iClearFlag; }

inline EViewMode Renderer::GetViewMode() const { return eViewMode;  }

inline ECullFace Renderer::GetCullFace() const { return eCullFace; }

inline EDrawBuffer Renderer::GetDrawBuffer() const { return eDrawBuffer; }
