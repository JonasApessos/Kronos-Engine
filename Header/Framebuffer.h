#pragma once
#include <iostream>

#include "Standard.h"
#include "Primitives.h"
#include "Log.h"

#include "Texture.h"

using Kronos::Primitives::int32, Kronos::Primitives::uint32;
using std::cout, std::cerr, std::to_string;

/** @enum EFramebufferStatus
* 	@brief enum for opengl framebuffer status*/
enum class EFramebufferStatus : uint32
{
	K_FRAMEBUFFER_STATUS_COMPLETE = GL_FRAMEBUFFER_COMPLETE,
	K_FRAMEBUFFER_STATUS_UNDEFINED = GL_FRAMEBUFFER_UNDEFINED,
	K_FRAMEBUFFER_STATUS_INCOMPLETE_ATTACHMENT = GL_FRAMEBUFFER_INCOMPLETE_ATTACHMENT,
	K_FRAMEBUFFER_STATUS_INCOMPLETE_MISSING_ATTACHMENT = GL_FRAMEBUFFER_INCOMPLETE_MISSING_ATTACHMENT,
	K_FRAMEBUFFER_STATUS_INCOMPLETE_DRAW_BUFFER = GL_FRAMEBUFFER_INCOMPLETE_DRAW_BUFFER,
	K_FRAMEBUFFER_STATUS_INCOMPLETE_READ_BUFFER = GL_FRAMEBUFFER_INCOMPLETE_READ_BUFFER,
	K_FRAMEBUFFER_STATUS_UNSUPPORTED = GL_FRAMEBUFFER_UNSUPPORTED,
	K_FRAMEBUFFER_STATUS_INCOMPLETE_MULTISAMPLE = GL_FRAMEBUFFER_INCOMPLETE_MULTISAMPLE,
	K_FRAMEBUFFER_STATUS_INCOMPLETE_LAYER_TARGETS = GL_FRAMEBUFFER_INCOMPLETE_LAYER_TARGETS
};

/** @enum EFramebufferOp
* 	@brief enum for opengl framebuffer operation*/
enum class EFramebufferOp : uint32
{
	K_FRAMEBUFFER_OP_DRAW = GL_DRAW_FRAMEBUFFER,
	K_FRAMEBUFFER_OP_READ = GL_READ_FRAMEBUFFER,
	K_FRAMEBUFFER_OP_FRAMEBUFFER = GL_FRAMEBUFFER
};

/** @enum EFramebufferAttach
* 	@brief enum for opengl framebuffer attachment type*/
enum class EFramebufferAttach : uint32
{
	K_FRAMEBUFFER_ATTACH_COLOR = GL_COLOR_ATTACHMENT0,
	K_FRAMEBUFFER_ATTACH_DEPTH = GL_DEPTH_ATTACHMENT,
	K_FRAMEBUFFER_ATTACH_STENCIL = GL_STENCIL_ATTACHMENT,
	K_FRAMEBUFFER_ATTACH_DEPTH_STENCIL = GL_DEPTH_STENCIL_ATTACHMENT,
};

/** @enum EFrambufferCubemap
* 	@brief enum for opengl framebuffer Cubemap coord*/
enum class EFrambufferCubemap : uint32
{
	K_FRAMEBUFFER_CUBEMAP_TEX_POS_X = GL_TEXTURE_CUBE_MAP_POSITIVE_X,
	K_FRAMEBUFFER_CUBEMAP_TEX_NEG_X = GL_TEXTURE_CUBE_MAP_NEGATIVE_X,
	K_FRAMEBUFFER_CUBEMAP_TEX_POS_Y = GL_TEXTURE_CUBE_MAP_POSITIVE_Y,
	K_FRAMEBUFFER_CUBEMAP_TEX_NEG_Y = GL_TEXTURE_CUBE_MAP_NEGATIVE_Y,
	K_FRAMEBUFFER_CUBEMAP_TEX_POS_Z = GL_TEXTURE_CUBE_MAP_POSITIVE_Z,
	K_FRAMEBUFFER_CUBEMAP_TEX_NEG_Z = GL_TEXTURE_CUBE_MAP_NEGATIVE_Z
};

/** @enum EFramebufferTex
* 	@brief enum for opengl framebuffer texture type*/
enum class EFramebufferTex : uint32
{
	K_FRAMEBUFFER_TEX_1D = GL_TEXTURE_1D,
	K_FRAMEBUFFER_TEX_2D = GL_TEXTURE_2D,
	K_FRAMEBUFFER_TEX_3D = GL_TEXTURE_3D,
	K_FRAMEBUFFER_TEX_RECT = GL_TEXTURE_RECTANGLE,
	K_FRAMEBUFFER_TEX_2D_MULTISAMPLE = GL_TEXTURE_2D_MULTISAMPLE
};

/** @class Framebuffer
* 	@brief class that handles opengl framebuffers*/
class Framebuffer
{
public:
	uint32 iFrameBufferID = 0;

	EFramebufferOp eFramebufferOp = EFramebufferOp::K_FRAMEBUFFER_OP_FRAMEBUFFER;
	EFramebufferAttach eFramebufferAttach = EFramebufferAttach::K_FRAMEBUFFER_ATTACH_COLOR;
	EFramebufferTex eFramebufferTex = EFramebufferTex::K_FRAMEBUFFER_TEX_2D;

	int32 iLevel = 0;

	Framebuffer(EFramebufferOp IN_eFrameBufferOp, EFramebufferAttach IN_eFramebufferAttach, EFramebufferTex IN_eFramebufferTex, Texture* IN_pTexture, int32 IN_iLevel);
	Framebuffer(Framebuffer const& IN_rFramebuffer);
	Framebuffer(Framebuffer&& IN_rFramebuffer) noexcept;

	Framebuffer& operator=(Framebuffer&& IN_rFramebuffer) noexcept;

	~Framebuffer();

	void Destroy();

	void RecreateBuffer();

	void CheckFramebufferState();

	//Set
	inline void SetLevel(int32 IN_iLevel) noexcept;

	inline void SetTexture(Texture* IN_pTexture) noexcept;

	inline void SetFramebufferOp(EFramebufferOp IN_eFramebufferOp) noexcept;
	inline void SetFramebufferAttach(EFramebufferAttach IN_eFramebufferAttach) noexcept;
	inline void SetFramebufferTex(EFramebufferTex IN_eFramebufferTex) noexcept;

	//Get
	constexpr inline int32 GetLevel() const noexcept;

	constexpr inline Texture& GetTexture() const noexcept;

	constexpr inline EFramebufferOp GetFramebufferOp() const noexcept;
	constexpr inline EFramebufferAttach GetFramebufferAttach() const noexcept;
	constexpr inline EFramebufferTex GetFramebufferTex() const noexcept;


protected:
	Log rLog = Log("LogFrameBuffer");

	Texture* pTexture;

	void CreateBuffer();

private:

};


inline void Framebuffer::SetLevel(int32 IN_iLevel) noexcept { iLevel = IN_iLevel; }
inline void Framebuffer::SetTexture(Texture* IN_pTexture) noexcept { pTexture = IN_pTexture; }
inline void Framebuffer::SetFramebufferOp(EFramebufferOp IN_eFramebufferOp) noexcept { eFramebufferOp = IN_eFramebufferOp; }
inline void Framebuffer::SetFramebufferAttach(EFramebufferAttach IN_eFramebufferAttach) noexcept { eFramebufferAttach = IN_eFramebufferAttach; }
inline void Framebuffer::SetFramebufferTex(EFramebufferTex IN_eFramebufferTex) noexcept { eFramebufferTex = IN_eFramebufferTex; }

constexpr int32 Framebuffer::GetLevel() const noexcept { return iLevel; }
constexpr inline Texture& Framebuffer::GetTexture() const noexcept { return *pTexture; }
constexpr inline EFramebufferOp Framebuffer::GetFramebufferOp() const noexcept { return eFramebufferOp; }
constexpr inline EFramebufferAttach Framebuffer::GetFramebufferAttach() const noexcept { return eFramebufferAttach; }
constexpr inline EFramebufferTex Framebuffer::GetFramebufferTex() const noexcept { return eFramebufferTex; }
