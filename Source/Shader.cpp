#include "Shader.h"

Shader::Shader(
    char const* IN_pVertPath,
    char const* IN_pFragPath) :
    sVertPath(IN_pVertPath),
    sFragPath(IN_pFragPath)
{
    sShaderFile = IN_pVertPath;
    string sVertCode, sFragCode;

    try
    {
        rShaderFile.SetFullPath(IN_pVertPath);

        sVertCode = rShaderFile.Read();

        rShaderFile.SetFullPath(IN_pFragPath);

        sFragCode = rShaderFile.Read();
    }
    catch (ifstream::failure e)
    {
        string sError = e.what();
        rLog.WriteAndDisplay(
            "ERROR::SHADER::FILE_NOT_SUCCESFULLY_READ - " + sError,
            ELogSeverity::K_LOG_SEVERITY_ERROR);
    }

    char const* pVertShaderCode = sVertCode.c_str();
    char const* pFragShaderCode = sFragCode.c_str();

    uint32 iVertShaderRef, iFragShaderRef;


    CompileShader(
        iVertShaderRef,
        pVertShaderCode,
        EShaderCompilationType::K_SHADER_COMP_TYPE_VERTEX);

    CompileShader(
        iFragShaderRef,
        pFragShaderCode,
        EShaderCompilationType::K_SHADER_COMP_TYPE_FRAGMENT);

    CreateShaderProg(iVertShaderRef, iFragShaderRef);
}

Shader::~Shader()
{
    if (glIsShader(iShaderProgID))
    {

    }
}

void Shader::CompileShader(
    uint32& IN_iShaderID,
    char const* IN_pShaderCode,
    EShaderCompilationType IN_eShaderType)
{
    int32 iSuccess;
    char cInfoLog[512];

    switch (IN_eShaderType)
    {
        case EShaderCompilationType::K_SHADER_COMP_TYPE_VERTEX:
            IN_iShaderID = glCreateShader(GL_VERTEX_SHADER);
            break;

        case EShaderCompilationType::K_SHADER_COMP_TYPE_FRAGMENT:
            IN_iShaderID = glCreateShader(GL_FRAGMENT_SHADER);
            break;

        //TODO: Geometry shader creation
        case EShaderCompilationType::K_SHADER_COMP_TYPE_GEOMETRY:
            rLog.WriteAndDisplay("Geometry shader creation not supported yet");
            break;

        //TODO: Mesh shader creation
        case EShaderCompilationType::K_SHADER_COMP_TYPE_MESH:
            rLog.WriteAndDisplay("Mesh shader creation not supported yet");
            break;

        //TODO: Raytracing shader creation
        case EShaderCompilationType::K_SHADER_COMP_TYPE_RAYTRACING:
            rLog.WriteAndDisplay("RayTracing shader creation not supported yet");
            break;

        //TODO: Tesselation shader creation
        case EShaderCompilationType::K_SHADER_COMP_TYPE_TESSELLATION:
            rLog.WriteAndDisplay("Tessellation shader creation not supported yet");
            break;

        //TODO: Compute shader creation
        case EShaderCompilationType::K_SHADER_COMP_TYPE_COMPUTE:
            rLog.WriteAndDisplay("Compute shader creation not supported yet");
            break;
    }

    glShaderSource(
        IN_iShaderID,
        1,
        &IN_pShaderCode,
        nullptr);

    glCompileShader(IN_iShaderID);

    glGetShaderiv(
        IN_iShaderID,
        GL_COMPILE_STATUS,
        &iSuccess);

    if (!iSuccess)
    {
        glGetShaderInfoLog(IN_iShaderID, 512, nullptr, cInfoLog);

        string sInfoLog = cInfoLog;

        rLog.WriteAndDisplay("FILE::" + sShaderFile);
        rLog.WriteAndDisplay(
            "ERROR::SHADER::VERTEX::COMPILATION_FAILED: " + sInfoLog,
            ELogSeverity::K_LOG_SEVERITY_ERROR);
    }
}

void Shader::CreateShaderProg(uint32& IN_iVertShaderID, uint32& IN_iFragShaderID)
{
    GLint iSuccess;
    char cInfoLog[512];

    iShaderProgID = glCreateProgram();
    glAttachShader(iShaderProgID, IN_iVertShaderID);
    glAttachShader(iShaderProgID, IN_iFragShaderID);
    glLinkProgram(iShaderProgID);

    glGetProgramiv(
        iShaderProgID,
        GL_LINK_STATUS,
        &iSuccess);

    if (!iSuccess)
    {
        glGetProgramInfoLog(iShaderProgID, 512, nullptr, cInfoLog);

        string sInfoLog = cInfoLog;

        rLog.WriteAndDisplay(
            "ERROR:SHADER::PROGRAM::LINKING_FAILED: " + sInfoLog,
            ELogSeverity::K_LOG_SEVERITY_ERROR);
    }

    glDeleteShader(IN_iVertShaderID);
    glDeleteShader(IN_iFragShaderID);
}
