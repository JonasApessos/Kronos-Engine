#pragma once

#include <iostream>

#include <stb/stb_image.h>
#include "assimp/scene.h"

#include "Primitives.h"
#include "Standard.h"

#include "Log.h"

using std::cout, std::string, std::cerr, std::to_string;
using Kronos::Primitives::uint32, Kronos::Primitives::int32, Kronos::Primitives::uint32;


/** @enum ETexParam
	@brief opengl enum texture parameter*/
enum class ETexParam:uint32
{
    K_TEX_PARAM_DEPTH_STENCIL_TEX_MODE = GL_DEPTH_STENCIL_TEXTURE_MODE,
    K_TEX_PARAM_BASE_LEVEL = GL_TEXTURE_BASE_LEVEL,
    K_TEX_PARAM_COMPARE_FUNC = GL_TEXTURE_COMPARE_FUNC,
    K_TEX_PARAM_COMPARE_MODE = GL_TEXTURE_COMPARE_MODE,
    K_TEX_PARAM_LOD_BIAS = GL_TEXTURE_LOD_BIAS,
    K_TEX_PARAM_MIN_FILTER = GL_TEXTURE_MIN_FILTER,
    K_TEX_PARAM_MAG_FILTER = GL_TEXTURE_MAG_FILTER,
    K_TEX_PARAM_MIN_LOD = GL_TEXTURE_MIN_LOD,
    K_TEX_PARAM_MAX_LOD = GL_TEXTURE_MAX_LOD,
    K_TEX_PARAM_MAX_LEVEL = GL_TEXTURE_MAX_LEVEL,
    K_TEX_PARAM_SWIZZLE_R = GL_TEXTURE_SWIZZLE_R,
    K_TEX_PARAM_SWIZZLE_G = GL_TEXTURE_SWIZZLE_G,
    K_TEX_PARAM_SWIZZLE_B = GL_TEXTURE_SWIZZLE_B,
    K_TEX_PARAM_SWIZZLE_A = GL_TEXTURE_SWIZZLE_A,
    K_TEX_PARAM_WRAP_S = GL_TEXTURE_WRAP_S,
    K_TEX_PARAM_WRAP_T = GL_TEXTURE_WRAP_T,
    K_TEX_PARAM_WRAP_R = GL_TEXTURE_WRAP_R,
    K_TEX_PARAM_BORDER_COLOR = GL_TEXTURE_BORDER_COLOR,
    K_TEX_PARAM_SWIZZLE_RGBA = GL_TEXTURE_SWIZZLE_RGBA
};

/** @enum ETexWrap
	@brief opengl enum texture wrap type*/
enum class ETexWrap:uint32
{
    K_TEX_WRAP_REPEAT = GL_REPEAT,
    K_TEX_WRAP_MIRROR = GL_MIRRORED_REPEAT,
    K_TEX_WRAP_CLIP = GL_CLAMP_TO_EDGE,
    K_TEX_WRAP_BORDER = GL_CLAMP_TO_BORDER
};

/** @enum ETexMagFilter
	@brief opengl texture filter*/
enum class ETexMagFilter:uint32
{
    K_TEX_MAG_FILTER_LINEAR = GL_LINEAR,
    K_TEX_MAG_FILTER_NEAREST = GL_NEAREST
};

/** @enum ETexMinFilter
	@brief opengl mipmap filter*/
enum class ETexMinFilter:uint32
{
    K_TEX_MIN_FILTER_LINEAR = GL_LINEAR,
    K_TEX_MIN_FILTER_NEAREST = GL_NEAREST,
    K_TEX_MIN_FILTER_NEAREST_MIPMAP_LINEAR = GL_NEAREST_MIPMAP_LINEAR,
    K_TEX_MIN_FILTER_NEAREST_MIPMAP_NEAREST = GL_NEAREST_MIPMAP_NEAREST,
    K_TEX_MIN_FILTER_LINEAR_MIPMAP_NEAREST = GL_LINEAR_MIPMAP_NEAREST,
    K_TEX_MIN_FILTER_LINEAR_MIPMAP_LINEAR = GL_LINEAR_MIPMAP_LINEAR
};

/** @enum ETexSlot
	@brief opengl Texture slot*/
enum ETexSlot:uint32
{
    K_TEX_SLOT0 = GL_TEXTURE0,
    K_TEX_SLOT1 = GL_TEXTURE1,
    K_TEX_SLOT2 = GL_TEXTURE2,
    K_TEX_SLOT3 = GL_TEXTURE3,
    K_TEX_SLOT4 = GL_TEXTURE4,
    K_TEX_SLOT5 = GL_TEXTURE5,
    K_TEX_SLOT6 = GL_TEXTURE6,
    K_TEX_SLOT7 = GL_TEXTURE7,
    K_TEX_SLOT8 = GL_TEXTURE8,
    K_TEX_SLOT9 = GL_TEXTURE9,
    K_TEX_SLOT10 = GL_TEXTURE10,
    K_TEX_SLOT11 = GL_TEXTURE11,
    K_TEX_SLOT12 = GL_TEXTURE12,
    K_TEX_SLOT13 = GL_TEXTURE13,
    K_TEX_SLOT14 = GL_TEXTURE14,
    K_TEX_SLOT15 = GL_TEXTURE15,
    K_TEX_SLOT16 = GL_TEXTURE16,
    K_TEX_SLOT17 = GL_TEXTURE17,
    K_TEX_SLOT18 = GL_TEXTURE18,
    K_TEX_SLOT19 = GL_TEXTURE19,
    K_TEX_SLOT20 = GL_TEXTURE20,
    K_TEX_SLOT21 = GL_TEXTURE21,
    K_TEX_SLOT22 = GL_TEXTURE22,
    K_TEX_SLOT23 = GL_TEXTURE23,
    K_TEX_SLOT24 = GL_TEXTURE24,
    K_TEX_SLOT25 = GL_TEXTURE25,
    K_TEX_SLOT26 = GL_TEXTURE26,
    K_TEX_SLOT27 = GL_TEXTURE27,
    K_TEX_SLOT28 = GL_TEXTURE28,
    K_TEX_SLOT29 = GL_TEXTURE29,
    K_TEX_SLOT30 = GL_TEXTURE30,
    K_TEX_SLOT31 = GL_TEXTURE31
};

/** @enum ETexDataType
	@brief opengl texture data type*/
enum class ETexDataType:uint32
{
    K_TEX_DATA_TYPE_1D = GL_TEXTURE_1D,
    K_TEX_DATA_TYPE_1D_ARRAY = GL_TEXTURE_1D_ARRAY,
    K_TEX_DATA_TYPE_2D = GL_TEXTURE_2D,
    K_TEX_DATA_TYPE_2D_ARRAY = GL_TEXTURE_2D_ARRAY,
    K_TEX_DATA_TYPE_2D_MULTISAMPLE = GL_TEXTURE_2D_MULTISAMPLE,
    K_TEX_DATA_TYPE_2D_MULTISAMPLEARRAY = GL_TEXTURE_2D_MULTISAMPLE_ARRAY,
    K_TEX_DATA_TYPE_3D = GL_TEXTURE_3D,
    K_TEX_DATA_TYPE_CUBEMAP = GL_TEXTURE_CUBE_MAP,
    K_TEX_DATA_TYPE_CUBEMAP_ARRAY = GL_TEXTURE_CUBE_MAP_ARRAY,
};

/** @enum ETexType
	@brief Assimp imported texture type*/
enum class ETexType:uint32
{
    K_TEX_TYPE_DIFFUSE = aiTextureType::aiTextureType_DIFFUSE,
    K_TEX_TYPE_ALBEDO = aiTextureType::aiTextureType_BASE_COLOR,
    K_TEX_TYPE_SPECULAR = aiTextureType::aiTextureType_SPECULAR,
    K_TEX_TYPE_ROUGNESS = aiTextureType::aiTextureType_SHININESS,
    K_TEX_TYPE_METALNESS = aiTextureType::aiTextureType_METALNESS,
    K_TEX_TYPE_EMISSIVE = aiTextureType::aiTextureType_EMISSIVE,
    K_TEX_TYPE_REFLECTION = aiTextureType::aiTextureType_REFLECTION,
    K_TEX_TYPE_HEIGHT = aiTextureType::aiTextureType_HEIGHT,
    K_TEX_TYPE_NORMAL = aiTextureType::aiTextureType_NORMALS,
    K_TEX_TYPE_DISPLACEMENT = aiTextureType::aiTextureType_DISPLACEMENT,
    K_TEX_TYPE_AMBIENT = aiTextureType::aiTextureType_AMBIENT,
    K_TEX_TYPE_AO = aiTextureType::aiTextureType_AMBIENT_OCCLUSION,
    K_TEX_TYPE_TRANSMISION = aiTextureType::aiTextureType_TRANSMISSION,
    K_TEX_TYPE_UNKNOWN = aiTextureType::aiTextureType_UNKNOWN,
    K_TEX_TYPE_NONE = aiTextureType::aiTextureType_NONE,
    K_TEX_TYPE_CLEARCOAT = aiTextureType::aiTextureType_CLEARCOAT,
    K_TEX_TYPE_DIFFUSEROUGHNESS = aiTextureType::aiTextureType_DIFFUSE_ROUGHNESS,
    K_TEX_TYPE_EMISSION_COLOR = aiTextureType::aiTextureType_EMISSION_COLOR,
    K_TEX_TYPE_LIGHTMAP = aiTextureType::aiTextureType_LIGHTMAP,
    K_TEX_TYPE_NORMALCAMERA = aiTextureType::aiTextureType_NORMAL_CAMERA,
    K_TEX_TYPE_OPACITY = aiTextureType::aiTextureType_OPACITY,
    K_TEX_TYPE_SHEEN = aiTextureType::aiTextureType_SHEEN,
    K_TEX_TYPE_RGB_MASK = 22,
    K_TEX_TYPE_RGBA_MASK = 23
};

/** @enum ETexFormat
	@brief opengl texture channel format*/
enum class ETexFormat:uint32
{
    K_TEX_FORMAT_RED = GL_RED,
    K_TEX_FORMAT_GREEN = GL_GREEN,
    K_TEX_FORMAT_BLUE = GL_BLUE,
    K_TEX_FORMAT_ALPHA = GL_ALPHA,
    K_TEX_FORMAT_RGB = GL_RGB,
    K_TEX_FORMAT_RGBA = GL_RGBA
};


struct STexProperty
{
    ETexType eTexType = ETexType::K_TEX_TYPE_ALBEDO;
    ETexDataType eTexDataType = ETexDataType::K_TEX_DATA_TYPE_2D;
    ETexSlot eTexSlot = ETexSlot::K_TEX_SLOT0;
    ETexWrap eTexWrapS = ETexWrap::K_TEX_WRAP_REPEAT;
    ETexWrap eTexWrapT = ETexWrap::K_TEX_WRAP_REPEAT;
    ETexMinFilter eTexMinFilter = ETexMinFilter::K_TEX_MIN_FILTER_NEAREST_MIPMAP_NEAREST;
    ETexMagFilter eTexMagFilter = ETexMagFilter::K_TEX_MAG_FILTER_NEAREST;
    ETexFormat eTexFormat = ETexFormat::K_TEX_FORMAT_RGB;
    ETexFormat eTexInternalFormat = ETexFormat::K_TEX_FORMAT_RGB;

    STexProperty() {};


    STexProperty(STexProperty const& IN_rTexProperty):
         eTexType(IN_rTexProperty.eTexType),
         eTexDataType(IN_rTexProperty.eTexDataType),
         eTexSlot(IN_rTexProperty.eTexSlot),
         eTexWrapS(IN_rTexProperty.eTexWrapS),
         eTexWrapT(IN_rTexProperty.eTexWrapT),
         eTexMinFilter(IN_rTexProperty.eTexMinFilter),
         eTexMagFilter(IN_rTexProperty.eTexMagFilter),
         eTexFormat(IN_rTexProperty.eTexFormat),
         eTexInternalFormat(IN_rTexProperty.eTexFormat) {}

    STexProperty(STexProperty const&& IN_rTexProperty):
         eTexType(IN_rTexProperty.eTexType),
         eTexDataType(IN_rTexProperty.eTexDataType),
         eTexSlot(IN_rTexProperty.eTexSlot),
         eTexWrapS(IN_rTexProperty.eTexWrapS),
         eTexWrapT(IN_rTexProperty.eTexWrapT),
         eTexMinFilter(IN_rTexProperty.eTexMinFilter),
         eTexMagFilter(IN_rTexProperty.eTexMagFilter),
         eTexFormat(IN_rTexProperty.eTexFormat),
         eTexInternalFormat(IN_rTexProperty.eTexFormat) {}


    STexProperty operator=(STexProperty const& IN_rTexProperty)
    {
         eTexType = IN_rTexProperty.eTexType;
         eTexDataType = IN_rTexProperty.eTexDataType;
         eTexSlot = IN_rTexProperty.eTexSlot;
         eTexWrapS = IN_rTexProperty.eTexWrapS;
         eTexWrapT = IN_rTexProperty.eTexWrapT;
         eTexMinFilter = IN_rTexProperty.eTexMinFilter;
         eTexMagFilter = IN_rTexProperty.eTexMagFilter;
         eTexFormat = IN_rTexProperty.eTexFormat;
         eTexInternalFormat = IN_rTexProperty.eTexFormat;

         return IN_rTexProperty;
    }

    STexProperty operator=(STexProperty const&& IN_rTexProperty)
    {
         eTexType = IN_rTexProperty.eTexType;
         eTexDataType = IN_rTexProperty.eTexDataType;
         eTexSlot = IN_rTexProperty.eTexSlot;
         eTexWrapS = IN_rTexProperty.eTexWrapS;
         eTexWrapT = IN_rTexProperty.eTexWrapT;
         eTexMinFilter = IN_rTexProperty.eTexMinFilter;
         eTexMagFilter = IN_rTexProperty.eTexMagFilter;
         eTexFormat = IN_rTexProperty.eTexFormat;
         eTexInternalFormat = IN_rTexProperty.eTexFormat;

         return IN_rTexProperty;
    }
};


/** @class Texture
*   @brief handles textures*/
class Texture
{
public:
    bool bGenerateMipMap = true;
    static bool bInvertYOnLoad;

    uint32 iTexId = 0;

    int32 iWidth = 1024, iHeight = static_cast<int32>(static_cast<float>(iWidth) * (9.f/16.f)), iChannels = 0;

    string sPath;

    Texture(char const* IN_cImagePath,
         ETexType IN_eTexType,
         ETexDataType IN_eTexDataType,
         ETexSlot IN_eTexSlot,
         ETexFormat IN_eTexFormat);

    Texture(char const* IN_cImagePath,
        ETexType IN_eTexType,
        ETexDataType IN_eTexDataType,
        ETexSlot IN_eTexSlot,
        ETexFormat IN_eTexFormat,
        ETexFormat IN_eInternalFormat);

    Texture(char const* IN_cImagePath,
        ETexType IN_eTexType,
        ETexDataType IN_eTexDataType,
        ETexSlot IN_eTexSlot);

    Texture(char const* IN_cImagePath,
        aiTextureType IN_eTexType,
        ETexDataType IN_eTexDataType,
        ETexSlot IN_eTexSlot);

    Texture(int32 IN_iWidth,
        int32 IN_iHeight,
        ETexType IN_eTexType,
        ETexDataType IN_eTexDataType,
        ETexSlot IN_eTexSlot,
        ETexFormat IN_eTexFormat);

    Texture(Texture const&);
    Texture(Texture&& IN_rTex);


    Texture operator=(Texture&& IN_rTex);
    Texture operator=(Texture const& IN_rTex);

    ~Texture();

    void Destroy();


    //Set
    inline void SetId(uint32 IN_iTexId);

    inline void SetTexWrap(
        ETexWrap IN_eTexWrapS,
        ETexWrap IN_eTexWrapT);

    inline void SetTexWrap(ETexWrap IN_eTexWrap);
    inline void SetTexWrapS(ETexWrap IN_eTexWrap);
    inline void SetTexWrapT(ETexWrap IN_eTexWrap);

    inline void SetTexType(ETexType IN_eTexType);
    inline void SetTexType(aiTextureType IN_eTexType);

    inline void SetTexMinMagFilter(
        ETexMinFilter IN_eTexMinFilter,
        ETexMagFilter IN_eTexMagFilter);

    inline void SetTexMinFilter(ETexMinFilter IN_eTexFilter);
    inline void SetTexMagFilter(ETexMagFilter IN_eTexFilter);

    inline void SetTexProperty(STexProperty const& IN_rTexProperty);

    //Get
    constexpr inline uint32 GetId() const;

    inline ETexWrap GetTexWrapS() const;
    inline ETexWrap GetTexWrapT() const;

    inline ETexMinFilter GetTexMinFilter() const;
    inline ETexMagFilter GetTexMaxFilter() const;

    inline ETexSlot GetTexSlot() const;
    inline ETexType GetTexType() const;
    inline ETexDataType GetTexDataType() const;

    inline STexProperty GetTexProperty() const;

    inline void Active() const;
    inline void Use() const;

protected:
    STexProperty rTexProperty = STexProperty();

    Log* pLog = new Log("LogTexture");

    void Init();

private:
    unsigned char* pPixelData = NULL;
};



inline void Texture::SetId(uint32 IN_iId) { iTexId = IN_iId; }

inline void Texture::SetTexWrap(
    ETexWrap IN_eTexWrapS,
    ETexWrap IN_eTexWrapT)
{
    SetTexWrapS(IN_eTexWrapS);
    SetTexWrapT(IN_eTexWrapT);
}

inline void Texture::SetTexWrap(ETexWrap IN_eTexWrap)
{
    SetTexWrapS(IN_eTexWrap);
    SetTexWrapT(IN_eTexWrap);
}

inline void Texture::SetTexWrapS(ETexWrap IN_eTexWrap)
{
    rTexProperty.eTexWrapS = IN_eTexWrap;

    glTexParameteri(static_cast<GLenum>(rTexProperty.eTexDataType),
    static_cast<GLenum>(ETexParam::K_TEX_PARAM_WRAP_S),
    static_cast<GLint>(rTexProperty.eTexWrapS));
}

inline void Texture::SetTexWrapT(ETexWrap IN_eTexWrap)
{
    rTexProperty.eTexWrapT = IN_eTexWrap;

    glTexParameteri(static_cast<GLenum>(rTexProperty.eTexDataType),
    static_cast<GLenum>(ETexParam::K_TEX_PARAM_WRAP_T),
    static_cast<GLint>(rTexProperty.eTexWrapT));
}

inline void Texture::SetTexMinMagFilter(
    ETexMinFilter IN_eTexMinFilter,
    ETexMagFilter IN_eTexMagFilter)
{
    SetTexMinFilter(IN_eTexMinFilter);
    SetTexMagFilter(IN_eTexMagFilter);
}

inline void Texture::SetTexMinFilter(ETexMinFilter IN_eTexFilter)
{
    rTexProperty.eTexMinFilter = IN_eTexFilter;

    glTexParameteri(static_cast<GLenum>(rTexProperty.eTexDataType),
    static_cast<GLenum>(ETexParam::K_TEX_PARAM_MIN_FILTER),
    static_cast<GLint>(rTexProperty.eTexMinFilter));
}

inline void Texture::SetTexMagFilter(ETexMagFilter IN_eTexFilter)
{
    rTexProperty.eTexMagFilter = IN_eTexFilter;

    glTexParameteri(static_cast<GLenum>(rTexProperty.eTexDataType),
    static_cast<GLenum>(ETexParam::K_TEX_PARAM_MAG_FILTER),
    static_cast<GLint>(rTexProperty.eTexMagFilter));
}

inline void Texture::SetTexType(ETexType IN_eTexType) { rTexProperty.eTexType = IN_eTexType; }
inline void Texture::SetTexType(aiTextureType IN_eTexType) { rTexProperty.eTexType = static_cast<ETexType>(IN_eTexType); }

inline void Texture::SetTexProperty(const STexProperty &IN_rTexProperty) { rTexProperty = IN_rTexProperty; }

constexpr inline uint32 Texture::GetId() const { return iTexId; }

inline ETexWrap Texture::GetTexWrapS() const { return rTexProperty.eTexWrapS; }
inline ETexWrap Texture::GetTexWrapT() const { return rTexProperty.eTexWrapT; }

inline ETexMinFilter Texture::GetTexMinFilter() const { return rTexProperty.eTexMinFilter; }
inline ETexMagFilter Texture::GetTexMaxFilter() const { return rTexProperty.eTexMagFilter; }

inline ETexSlot Texture::GetTexSlot() const { return rTexProperty.eTexSlot; }

inline ETexType Texture::GetTexType() const { return rTexProperty.eTexType; }
inline ETexDataType Texture::GetTexDataType() const { return rTexProperty.eTexDataType; }

inline STexProperty Texture::GetTexProperty() const { return rTexProperty; }

inline void Texture::Active() const { glActiveTexture(static_cast<GLenum>(rTexProperty.eTexSlot)); }

inline void Texture::Use() const
{
    glBindTexture(
        static_cast<GLenum>(ETexDataType::K_TEX_DATA_TYPE_2D),
        iTexId);
}
