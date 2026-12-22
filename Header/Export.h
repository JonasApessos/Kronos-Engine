#pragma once

#include <iomanip>

#include "FileHandler.h"

#include "Model.h"


using std::setprecision, std::fixed, std::endl;
using Kronos::Primitives::uint32;

/** @enum EExportType
* 	@brief Object type of export*/
enum class EExportType : uint32
{
    K_EXPORT_TYPE_OBJ = 0,
    K_EXPORT_TYPE_FBX = 1,
    K_EXPORT_TYPE_DXF = 2,
    K_EXPORT_TYPE_DAE = 3
};

/** @class Export
* 	@brief Export singleton class for object export*/
class Export
{
public:

    Export(Export const&) = delete;
    Export(Export&&) = delete;

    Export& operator=(Export const&) = delete;
    Export& operator=(Export&&) = delete;

    /** @param IN_cPath
    *   @param IN_rModel
    *   @param IN_eExportType
    *   @brief Export geometry mesh to file*/
    static void ExportModel(char const* IN_cPath, Model& IN_rModel, EExportType const IN_eExportType);

    /** @param InsPath
    *   @param IN_rModel
    *   @param IN_eExportType
    *   @brief Export geometry mesh to file*/
    static inline void ExportModel(string const& InsPath, Model& IN_rModel, EExportType const IN_eExportType);

    static Export* GetInstance(); /*!< @return Export* @brief Get Singleton as a instance*/

protected:

    static void ExportAsObj(Model& IN_rModel); /*!< @param IN_rModel @brief Export object by type .obj @todo complete the obj export*/
    static void ExportAsFBX(Model& IN_rModel); /*!< @param IN_rModel @brief Export object by type .FBX @todo Create export logic for fbx*/
    static void ExportAsDXF(Model& IN_rModel); /*!< @param IN_rModel @brief Export object by type .DXF @todo Create export logic for DXF*/
    static void ExportAsDAE(Model& IN_rModel); /*!< @param IN_rModel @brief Export object by type .DAE @todo Create export logic for DAE*/

private:
    Export();

    static Export* pExport;

    static FileHandler rFile;
};


inline void Export::ExportModel(string const& InsPath, Model& IN_rModel, EExportType const IN_eExportType) { ExportModel(InsPath.c_str(), IN_rModel, IN_eExportType); }
