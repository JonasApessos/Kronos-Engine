#include "Export.h"

Export* Export::pExport = nullptr;

FileHandler Export::rFile = FileHandler();

Export::Export() {}

Export* Export::GetInstance()
{
    if(pExport == nullptr)
        pExport = new Export();

    return pExport;
}

void Export::ExportModel(char const* IN_cPath, Model& IN_rModel, EExportType const IN_eExportType)
{
    string sPath = IN_cPath;

    rFile.SetFileName(sPath.substr(sPath.find_last_of("/\\") + 1));
    rFile.SetFilePath(sPath.erase(sPath.find_last_of("/\\") + 1));
    rFile.SetBitFlagMode(ios_base::out | ios_base::app);

    switch(static_cast<uint32>(IN_eExportType))
    {
        case static_cast<uint32>(EExportType::K_EXPORT_TYPE_OBJ):
            ExportAsObj(IN_rModel);
            break;
        case static_cast<uint32>(EExportType::K_EXPORT_TYPE_FBX):
            //ExportAsFBX(IN_cPath, IN_rModel);
            break;
        case static_cast<uint32>(EExportType::K_EXPORT_TYPE_DXF):
            //ExportAsDXF(IN_cPath, IN_rModel);
            break;
        case static_cast<uint32>(EExportType::K_EXPORT_TYPE_DAE):
            //ExportAsDAE(IN_cPath, IN_rModel);
            break;
        default:
            ExportAsObj(IN_rModel);
    }
}


//TODO: Improve Exporter, add safety check for:
//file not open or access denied
//Data Structure IN_complete etc.
void Export::ExportAsObj(Model& IN_rModel)
{
    string sData = "";

    rFile.SetFileName(rFile.GetFileName().append(".obj"));

    uint32 iMeshIndex = 0;
    uint32 rVectIndex = 0;

    vector<Mesh> rMeshList = IN_rModel.GetMeshList();

    while(iMeshIndex < rMeshList.size())
    {
        vector<SVector> rVectList = rMeshList[iMeshIndex].GetVertices();
        vector<uint32> rIndicesList = rMeshList[iMeshIndex].GetIndices();

        sData.append("#Vector List\r\n");

        //Vertex List
        while(rVectIndex < rVectList.size())
        {
            sData.append("v " +
            to_string(rVectList[rVectIndex].rPos.x) + " " +
            to_string(rVectList[rVectIndex].rPos.y) + " " +
            to_string(rVectList[rVectIndex].rPos.z) + " " +
            to_string(1.0f) + "\r\n");

            ++rVectIndex;
        }


        rVectIndex = 0;

        sData.append("#Texture Coord List\r\n");

        //Texture coord List
        while(rVectIndex < rVectList.size())
        {
            sData.append("vt " +
            to_string(rVectList[rVectIndex].rTexCoords.x) + " " +
            to_string(rVectList[rVectIndex].rTexCoords.y) + "\r\n");

            ++rVectIndex;
        }

        rVectIndex = 0;

        sData.append("#rNormal List\r\n");

        //Vertex rNormal List
        while(rVectIndex < rVectList.size())
        {
            sData.append("vp " +
            to_string(rVectList[rVectIndex].rNorm.x) + " " +
            to_string(rVectList[rVectIndex].rNorm.y) + " " +
            to_string(rVectList[rVectIndex].rNorm.z) + "\r\n");

            ++rVectIndex;
        }

        rVectIndex = 0;

        sData.append("#Indices List\r\n");

        //Indices List
        while(rVectIndex < rIndicesList.size())
        {
            if(!(rVectIndex % 3))
                sData.append("\r\nf ");

            sData.append(" " + to_string(rIndicesList[rVectIndex] + 1));

            ++rVectIndex;
        }

        rFile.Write(sData);

        rVectIndex = 0;

        ++iMeshIndex;
    }

    iMeshIndex = 0;
}


//TODO:Exporter for FBX format
void Export::ExportAsFBX(Model& IN_rModel)
{

}

//TODO:Exporter for DXF format
void Export::ExportAsDXF(Model& IN_rModel)
{

}

//TODO:Exporter for DAE format
void Export::ExportAsDAE(Model& IN_rModel)
{

}
