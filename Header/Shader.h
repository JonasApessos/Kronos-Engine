#pragma once

#ifndef SHADER_H
#define SHADER_H

#include <string>
#include <fstream>
#include <sstream>
#include <iostream>

#include "glm/glm.hpp"

#include "Primitives.h"
#include "Standard.h"

#include "Log.h"
#include "FileHandler.h"

using std::cout, std::string, std::ifstream, std::stringstream, std::to_string;
using Kronos::Primitives::int32, Kronos::Primitives::uint32;
using glm::vec3, glm::mat2, glm::mat3, glm::mat4;

/** @enum EShaderInfo
	@brief shader Info*/
enum class EShaderInfo : uint32
{
    K_SHADER_INFO_TYPE = GL_SHADER_TYPE,
    K_SHADER_INFO_DELETE_STATUS = GL_DELETE_STATUS,
    K_SHADER_INFO_COMPILE_STATUS = GL_COMPILE_STATUS,
    K_SHADER_INFO_INFO_LOG_LENGTH = GL_INFO_LOG_LENGTH,
    K_SHADER_INFO_SOURCE_LENGTH = GL_SHADER_SOURCE_LENGTH
};

/** @enum EShaderCompilationType
	@brief shader compilation type*/
enum class EShaderCompilationType : uint32
{
    K_SHADER_COMP_TYPE_VERTEX = 0,
    K_SHADER_COMP_TYPE_FRAGMENT = 1,
    K_SHADER_COMP_TYPE_GEOMETRY = 2,
    K_SHADER_COMP_TYPE_TESSELLATION = 3,
    K_SHADER_COMP_TYPE_MESH = 4,
    K_SHADER_COMP_TYPE_RAYTRACING = 5,
    K_SHADER_COMP_TYPE_COMPUTE = 6
};

/** @class Shader
*   @brief creates, compiles and handles shader object for graphics pipeline*/
class Shader
{

public:
    uint32 iShaderProgID = 0;

    string sShaderFile;

    string sVertPath, sFragPath;

    Shader();
    Shader(char const* IN_cVertPath, char const* IN_cFragPath);

    ~Shader();

    inline char const* GetVertPath();
    inline char const* GetFragPath();

    inline void SetVertPath();
    inline void SetFragPath();

    inline void SetBool(string const& IN_sName, bool IN_bValue) const;

    inline void SetInt(string const& IN_sName, int32 IN_iValue) const;

    inline void SetFloat(string const& IN_sName, float IN_fVaule) const;

    inline void SetVec2(string const& IN_sName, float IN_fUniform) const;
    inline void SetVec2(string const& IN_sName, float IN_fX, float IN_fY) const;

    inline void SetVec3(string const& IN_sName, vec3 const& IN_rValue) const;
    inline void SetVec3(string const& IN_sName, float IN_fX, float IN_fY, float IN_fZ) const;
    inline void SetVec3(string const& IN_sName, float IN_fUniform) const;

    inline void SetMat2(string const& IN_sName, mat2 const& IN_rValue) const;

    inline void SetMat3(string const& IN_sName, mat3 const& IN_rValue) const;

    inline void SetMat4(string const& IN_sName, mat4 const& IN_fVaule) const;

    inline void Use();

    void CompileShader(
        uint32& IN_iShaderID,
        char const* IN_cShaderCode,
        EShaderCompilationType IN_eShaderType);

    void CreateShaderProg(
        uint32& IN_iVertShaderID,
        uint32& IN_iFragShaderID);

protected:
    Log rLog = Log("LogShader");

private:
    FileHandler rShaderFile;

};

inline void Shader::SetBool(
    string const& IN_sName,
    bool IN_bValue) const
{
    glUniform1i(
        glGetUniformLocation(iShaderProgID, IN_sName.c_str()),
        IN_bValue);
}

inline void Shader::SetInt(
    string const& IN_sName,
    int32 IN_iValue) const
{
    glUniform1i(
        glGetUniformLocation(iShaderProgID, IN_sName.c_str()),
        IN_iValue);
}

inline void Shader::SetFloat(
    string const& IN_sName,
    float IN_rValue) const
{
    glUniform1f(
        glGetUniformLocation(iShaderProgID, IN_sName.c_str()),
        IN_rValue);
}

inline void Shader::SetVec2(
    string const& IN_sName,
    float IN_fUniform) const
{
    glUniform2f(
        glGetUniformLocation(iShaderProgID, IN_sName.c_str()),
        IN_fUniform,
        IN_fUniform);
}

inline void Shader::SetVec2(
    string const& IN_sName,
    float IN_fX, float IN_fY) const
{
    glUniform2f(
        glGetUniformLocation(iShaderProgID, IN_sName.c_str()),
        IN_fX,
        IN_fY);
}

inline void Shader::SetVec3(
    string const& IN_sName,
    vec3 const& IN_rValue) const
{
    glUniform3fv(
        glGetUniformLocation(iShaderProgID, IN_sName.c_str()),
        1,
        &IN_rValue[0]);
}

inline void Shader::SetVec3(
    string const& IN_sName,
    float IN_fUniform) const
{
    glUniform3f(
        glGetUniformLocation(iShaderProgID, IN_sName.c_str()),
        IN_fUniform,
        IN_fUniform,
        IN_fUniform);
}

inline void Shader::SetVec3(
    string const& IN_sName,
    float IN_fX,
    float IN_fY,
    float IN_fZ) const
{
    glUniform3f(
        glGetUniformLocation(iShaderProgID, IN_sName.c_str()),
        IN_fX,
        IN_fY,
        IN_fZ);
}

inline void Shader::SetMat2(
    string const& IN_sName,
    mat2 const& IN_rValue) const
{
    glUniformMatrix2fv(
        glGetUniformLocation(iShaderProgID, IN_sName.c_str()),
        1,
        GL_FALSE,
        &IN_rValue[0][0]);
}

inline void Shader::SetMat3(
    string const& IN_sName,
    mat3 const& IN_rValue) const
{
    glUniformMatrix3fv(
        glGetUniformLocation(iShaderProgID, IN_sName.c_str()),
        1,
        GL_FALSE,
        &IN_rValue[0][0]);
}

inline void Shader::SetMat4(
    string const& IN_sName,
    mat4 const& IN_rValue) const
{
    glUniformMatrix4fv(
        glGetUniformLocation(iShaderProgID, IN_sName.c_str()),
        1,
        GL_FALSE,
        &IN_rValue[0][0]);
}

inline void Shader::Use() { glUseProgram(iShaderProgID); }

#endif
