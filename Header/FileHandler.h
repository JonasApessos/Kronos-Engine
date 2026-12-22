#pragma once

#include <iostream>
#include <fstream>
#include <filesystem>
#include <cstring>

#include "Primitives.h"

using std::cout, std::cerr;

using std::ios_base,
    std::ostream,
    std::fstream,
    std::string,
    std::getline,
    std::error_code,
    std::strerror;

using std::filesystem::create_directory,
    std::filesystem::exists,
    std::filesystem::space,
    std::filesystem::space_info,
    std::stringstream;

using Kronos::Primitives::int32, Kronos::Primitives::uint32;

/** @class FileHandler
* 	@brief a file handler class to simplify the file management*/
class FileHandler
{
public:
    int32 iBitFlagMode = ios_base::in | ios_base::out | ios_base::app;

    FileHandler();
    FileHandler(
        char const* IN_cPath,
        char const* IN_cFileName,
        ios_base::openmode IN_iFlagType);

    FileHandler(
        string const& IN_sPath,
        string const& IN_sFileName,
        ios_base::openmode IN_iFlagType);

    FileHandler(FileHandler const& IN_rFileHandler);
    FileHandler(FileHandler && IN_rFileHandler);

    FileHandler operator=(FileHandler const& IN_rFileHandler);
    FileHandler operator=(FileHandler && IN_rFileHandler);

    void Init();

    bool CreateFile();
    bool CreateDirectory();

    //Set
    inline void SetBitFlagMode(int32 IN_iBitFlagMode);
	inline void SetFileName(string const& IN_sFileName);
	inline void SetFilePath(string const& IN_sFileName);
    inline void SetPrecision(uint32 IN_iPrecision);

    void SetFullPath(string const& IN_sPath);

    //Get
	inline int32 GetBitFlagMode() const;
	inline string GetFileName() const;
	inline string GetFilePath() const;

    //Read and return buffer string with log message
    string Read();
    string ReadCustom();

    bool Write(string const& IN_sData);
    bool WriteCustom(string const& IN_sData);

protected:
    string sFileName;
	string sFilePath;

    uint32 iMinFileSizeBytes = 4194304;

    void ShowErrorCode(string const& IN_sCustomErrorMessage);

    bool Check();
    bool CheckState();

private:
    fstream rFile;

	error_code rErrCode;
};

inline void FileHandler::SetBitFlagMode(int32 IN_iBitFlagMode) { iBitFlagMode = IN_iBitFlagMode; }
inline void FileHandler::SetFileName(string const& IN_sFileName) { sFileName = IN_sFileName; }
inline void FileHandler::SetFilePath(string const& IN_sFilePath) { sFilePath = IN_sFilePath; }
inline void FileHandler::SetPrecision(uint32 IN_iPrecision) { rFile.precision(IN_iPrecision); }

inline int32 FileHandler::GetBitFlagMode() const { return iBitFlagMode; }
inline string FileHandler::GetFileName() const { return sFileName; }
inline string FileHandler::GetFilePath() const { return sFilePath; }
