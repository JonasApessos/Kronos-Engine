#include "Texture.h"


bool Texture::bInvertYOnLoad = true;

Texture::Texture(
    int32 IN_iWidth,
    int32 IN_iHeight,
    ETexType IN_eTexType,
    ETexDataType IN_eTextureDataType,
    ETexSlot IN_eTextureSlot,
    ETexFormat IN_eTextureFormat) :
    iWidth(IN_iWidth),
    iHeight(IN_iHeight),
    eTexType(IN_eTexType),
    eTexDataType(IN_eTextureDataType),
    eTexSlot(IN_eTextureSlot),
    eTexFormat(IN_eTextureFormat),
    eTexInternalFormat(IN_eTextureFormat)
{
    Init();
}

Texture::Texture(
    char const* IN_pImagePath,
    ETexType IN_eTexType,
    ETexDataType IN_eTextureDataType,
    ETexSlot IN_eTextureSlot,
    ETexFormat IN_eTextureFormat) :
    sPath(IN_pImagePath),
    eTexType(IN_eTexType),
    eTexDataType(IN_eTextureDataType),
    eTexSlot(IN_eTextureSlot),
    eTexFormat(IN_eTextureFormat),
    eTexInternalFormat(IN_eTextureFormat)
{
    stbi_set_flip_vertically_on_load(bInvertYOnLoad);

    pPixelData = stbi_load(sPath.c_str(), &iWidth, &iHeight, &iChannels, 0);

    if (pPixelData)
        Init();
    else
        pLog->WriteAndDisplay("Failed to load image");

    stbi_image_free(pPixelData);
}

Texture::Texture(
    char const* IN_pImagePath,
    ETexType IN_eTexType,
    ETexDataType IN_eTextureDataType,
    ETexSlot IN_eTextureSlot,
    ETexFormat IN_eTextureFormat,
    ETexFormat IN_eInternalFormat) :
    sPath(IN_pImagePath),
    eTexType(IN_eTexType),
    eTexDataType(IN_eTextureDataType),
    eTexSlot(IN_eTextureSlot),
    eTexFormat(IN_eTextureFormat),
    eTexInternalFormat(IN_eInternalFormat)
{
    stbi_set_flip_vertically_on_load(bInvertYOnLoad);

    pPixelData = stbi_load(sPath.c_str(), &iWidth, &iHeight, &iChannels, 0);

    if (pPixelData)
        Init();
    else
        pLog->WriteAndDisplay("Failed to load image");

    stbi_image_free(pPixelData);
}

Texture::Texture(
    char const* IN_pImagePath,
    ETexType IN_eTexType,
    ETexDataType IN_eTextureDataType,
    ETexSlot IN_eTextureSlot) :
    sPath(IN_pImagePath),
    eTexType(IN_eTexType),
    eTexDataType(IN_eTextureDataType),
    eTexSlot(IN_eTextureSlot)
{
    stbi_set_flip_vertically_on_load(bInvertYOnLoad);

    pPixelData = stbi_load(sPath.c_str(), &iWidth, &iHeight, &iChannels, 0);

    if (pPixelData)
    {
        switch (iChannels)
        {
        case 1:
            eTexFormat = ETexFormat::K_TEX_FORMAT_RED;
            break;

        case 3:
            eTexFormat = ETexFormat::K_TEX_FORMAT_RGB;
            break;

        case 4:
            eTexFormat = ETexFormat::K_TEX_FORMAT_RGBA;
            break;
        }

        Init();
    }
    else
    {
        if(pLog != nullptr)
            pLog->WriteAndDisplay("Failed to load image");
    }

    stbi_image_free(pPixelData);
}

Texture::Texture(
    char const* IN_pImagePath,
    aiTextureType IN_eTexType,
    ETexDataType IN_eTextureDataType,
    ETexSlot IN_eTextureSlot) :
    sPath(IN_pImagePath),
    eTexType(static_cast<ETexType>(IN_eTexType)),
    eTexDataType(IN_eTextureDataType),
    eTexSlot(IN_eTextureSlot)
{
    stbi_set_flip_vertically_on_load(bInvertYOnLoad);

    pPixelData = stbi_load(sPath.c_str(), &iWidth, &iHeight, &iChannels, 0);

    if (pPixelData)
    {
        switch (iChannels)
        {
        case 1:
            eTexFormat = ETexFormat::K_TEX_FORMAT_RED;
            break;

        case 3:
            eTexFormat = ETexFormat::K_TEX_FORMAT_RGB;
            break;

        case 4:
            eTexFormat = ETexFormat::K_TEX_FORMAT_RGBA;
            break;
        }

        Init();
    }
    else
    {
        if(pLog != nullptr)
            pLog->WriteAndDisplay("Failed to load image");
    }

    stbi_image_free(pPixelData);
}

Texture::Texture(Texture const& IN_rTex) :
    iTexId(IN_rTex.iTexId),
    iWidth(IN_rTex.iWidth),
    iHeight(IN_rTex.iHeight),
    iChannels(IN_rTex.iChannels),
    eTexType(IN_rTex.eTexType),
    eTexDataType(IN_rTex.eTexDataType),
    eTexSlot(IN_rTex.eTexSlot),
    eTexWrapS(IN_rTex.eTexWrapS),
    eTexWrapT(IN_rTex.eTexWrapT),
    eTexMinFilter(IN_rTex.eTexMinFilter),
    eTexMagFilter(IN_rTex.eTexMagFilter)
{
    pLog = IN_rTex.pLog;
}

Texture::Texture(Texture&& IN_rTex) :
    iTexId(IN_rTex.iTexId),
    iWidth(IN_rTex.iWidth),
    iHeight(IN_rTex.iHeight),
    iChannels(IN_rTex.iChannels),
    eTexType(IN_rTex.eTexType),
    eTexDataType(IN_rTex.eTexDataType),
    eTexSlot(IN_rTex.eTexSlot),
    eTexWrapS(IN_rTex.eTexWrapS),
    eTexWrapT(IN_rTex.eTexWrapT),
    eTexMinFilter(IN_rTex.eTexMinFilter),
    eTexMagFilter(IN_rTex.eTexMagFilter)
{
    pLog = IN_rTex.pLog;

    IN_rTex.pLog = nullptr;
}

Texture Texture::operator=(Texture&& IN_rTex)
{
    if(this != &IN_rTex)
    {
        iTexId = IN_rTex.iTexId;
        iWidth = IN_rTex.iWidth;
        iHeight = IN_rTex.iHeight;
        iChannels = IN_rTex.iChannels;
        eTexType = IN_rTex.eTexType;
        eTexDataType = IN_rTex.eTexDataType;
        eTexSlot = IN_rTex.eTexSlot;
        eTexWrapS = IN_rTex.eTexWrapS;
        eTexWrapT = IN_rTex.eTexWrapT;
        eTexMinFilter = IN_rTex.eTexMinFilter;
        eTexMagFilter = IN_rTex.eTexMagFilter;
        pLog = IN_rTex.pLog;

        IN_rTex.pLog = nullptr;
    }

    return IN_rTex;
}

Texture Texture::operator=(Texture const& IN_rTex)
{
    iTexId = IN_rTex.iTexId;
    iWidth = IN_rTex.iWidth;
    iHeight = IN_rTex.iHeight;
    iChannels = IN_rTex.iChannels;
    eTexType = IN_rTex.eTexType;
    eTexDataType = IN_rTex.eTexDataType;
    eTexSlot = IN_rTex.eTexSlot;
    eTexWrapS = IN_rTex.eTexWrapS;
    eTexWrapT = IN_rTex.eTexWrapT;
    eTexMinFilter = IN_rTex.eTexMinFilter;
    eTexMagFilter = IN_rTex.eTexMagFilter;
    pLog = IN_rTex.pLog;

    return IN_rTex;
}

Texture::~Texture()
{
    glDeleteTextures(1, &iTexId);

    if(pLog != nullptr)
        delete pLog;
}

void Texture::Init()
{
    Active();

    glGenTextures(1, &iTexId);
    glBindTexture(static_cast<GLenum>(eTexDataType), iTexId);

    switch (eTexDataType)
    {
    case ETexDataType::K_TEX_DATA_TYPE_1D:
        glTexImage1D(
            static_cast<GLenum>(eTexDataType),
            0,
            static_cast<GLint>(eTexInternalFormat),
            iWidth,
            0,
            static_cast<GLint>(eTexFormat),
            GL_UNSIGNED_BYTE,
            pPixelData);
        break;

    case ETexDataType::K_TEX_DATA_TYPE_2D:
        glTexImage2D(
            static_cast<GLenum>(eTexDataType),
            0,
            static_cast<GLint>(eTexInternalFormat),
            iWidth,
            iHeight,
            0,
            static_cast<GLint>(eTexFormat),
            GL_UNSIGNED_BYTE,
            pPixelData);
        break;

    case ETexDataType::K_TEX_DATA_TYPE_3D:
        glTexImage3D(
            static_cast<GLenum>(eTexDataType),
            0,
            static_cast<GLint>(eTexInternalFormat),
            iWidth,
            iHeight,
            0,
            0,
            static_cast<GLint>(eTexFormat),
            GL_UNSIGNED_BYTE,
            pPixelData);
        break;

    default:
        glTexImage2D(
            static_cast<GLenum>(eTexDataType),
            0,
            static_cast<GLint>(eTexInternalFormat),
            iWidth,
            iHeight,
            0,
            static_cast<GLint>(eTexFormat),
            GL_UNSIGNED_BYTE,
            pPixelData);
    }

    if (bGenerateMipMap)
    {
        glGenerateMipmap(static_cast<GLenum>(eTexDataType));

        SetTexWrap(ETexWrap::K_TEX_WRAP_REPEAT);
        SetTexMinMagFilter(ETexMinFilter::K_TEX_MIN_FILTER_LINEAR, ETexMagFilter::K_TEX_MAG_FILTER_LINEAR);
    }
}
