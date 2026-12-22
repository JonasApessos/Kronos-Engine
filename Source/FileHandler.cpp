#include "FileHandler.h"

FileHandler::FileHandler() {}

FileHandler::FileHandler(char const* IN_cPath, char const* IN_cFileName, ios_base::openmode IN_iFlagType) :
iBitFlagMode(IN_iFlagType),
sFileName(IN_cFileName),
sFilePath(IN_cPath) { Init(); }

FileHandler::FileHandler(string const& IN_sPath, string const& IN_sFileName, ios_base::openmode IN_iFlagType) :
iBitFlagMode(IN_iFlagType),
sFileName(IN_sFileName),
sFilePath(IN_sPath) { Init(); }

FileHandler::FileHandler(FileHandler const& IN_rFileHandler)
{
	sFilePath = IN_rFileHandler.sFileName;
	sFilePath = IN_rFileHandler.sFilePath;
	iBitFlagMode = IN_rFileHandler.iBitFlagMode;
}

FileHandler::FileHandler(FileHandler && IN_rFileHandler)
{
	if(this != &IN_rFileHandler)
	{
		sFilePath = IN_rFileHandler.sFileName;
		sFilePath = IN_rFileHandler.sFilePath;
		iBitFlagMode = IN_rFileHandler.iBitFlagMode;
	}
}

FileHandler FileHandler::operator=(FileHandler const& IN_rFileHandler)
{
	sFilePath = IN_rFileHandler.sFileName;
	sFilePath = IN_rFileHandler.sFilePath;
	iBitFlagMode = IN_rFileHandler.iBitFlagMode;

	return IN_rFileHandler;
}

FileHandler FileHandler::operator=(FileHandler && IN_rFileHandler)
{
	if(this != &IN_rFileHandler)
	{
		sFilePath = IN_rFileHandler.sFileName;
		sFilePath = IN_rFileHandler.sFilePath;
		iBitFlagMode = IN_rFileHandler.iBitFlagMode;
	}

	return IN_rFileHandler;
}

void FileHandler::Init()
{
	rFile.precision(2);

	if(!CreateDirectory())
		cerr << "Failed to create directory";

	if(!CreateFile())
		cerr << "Failed to create file";
}

bool FileHandler::CreateFile()
{
	//if the file does not exists, create it
	if (!exists(sFilePath + sFileName))
	{
		rFile.open(sFilePath + sFileName, ios_base::out);

		//custom check file to see if previous steps are ok
		if (!Check())
		{
			cerr << "[FileHandlerException]: Failed to open file\r\n";

			return false;
		}

		rFile.close();

		if (!CheckState())
			cerr << "[FileHandlerException]: Failed to close file\r\n";

		rFile.clear();
	}

	return true;
}

bool FileHandler::CreateDirectory()
{
	if (!exists(sFilePath) && !create_directory(sFilePath, rErrCode))
	{
		ShowErrorCode("Failed to create directory");
		return false;
	}

	return true;
}

void FileHandler::SetFullPath(string const& IN_sPath)
{
	if(!IN_sPath.empty())
	{
		SetFileName(IN_sPath.substr(IN_sPath.find_last_of('/') + 1));
		SetFilePath(IN_sPath.substr(0, (IN_sPath.find_last_of('/') + 1)));
	}
}

bool FileHandler::Check()
{
	space_info DriveSpaceInfo = space(sFilePath, rErrCode);

	if (rErrCode.value() != 0)
		ShowErrorCode("Failed to request drive memory info");

	//check drive if it has enough space (min 4mb)
	if (DriveSpaceInfo.available > iMinFileSizeBytes)
	{
		if (exists(sFilePath + sFileName, rErrCode) && CheckState())
			return true;
		else
			ShowErrorCode("File not found - Error Category");
	}
	else
		cerr << "[FileHandlerException]: Not enough space on current drive \r\n";

	return false;
}

bool FileHandler::CheckState()
{
	switch (rFile.rdstate())
	{
	case ios_base::goodbit:
	case ios_base::eofbit:
		return true;
	case ios_base::failbit:
		cerr << "[FileHandlerException]: failbit detected\r\n";
		break;
	case ios_base::badbit:
		cerr << "[FileHandlerException]: badbit detected\r\n";
		break;
	default:
		cout << "[FileHandlerException]: No state detected\r\n";
	}

	return false;
}

string FileHandler::Read()
{
	stringstream rStreamData;

	rFile.open(sFilePath + sFileName, ios_base::in);

	if (Check())
		rStreamData << rFile.rdbuf();
	else
		cerr << "[FileHandlerException]: Failed to open file\r\n";

	rFile.close();

	if(!CheckState())
		cerr << "[FileHnadlerException]: failed to close file\r\n";

	return rStreamData.str();
}

string FileHandler::ReadCustom()
{
	stringstream rStreamData;

	rFile.open(sFilePath + sFileName, static_cast<ios_base::openmode>(iBitFlagMode));

	if (Check())
		rStreamData << rFile.rdbuf();
	else
		cerr << "[FileHandlerException]: Failed to open file\r\n";

	rFile.close();

	if(!CheckState())
		cerr << "[FileHnadlerException]: failed to close file\r\n";

	return rStreamData.str();
}

bool FileHandler::Write(string const& IN_sData)
{
	rFile.open(sFilePath + sFileName, ios_base::out | ios_base::app);

	if(Check())
		rFile << IN_sData;
	else
	{
		cerr << "[FileHnadlerException]: Failed to open file\r\n";

		return false;
	}

	rFile.close();

	if(!CheckState())
		cerr << "[FileHnadlerException]: failed to close file\r\n";

	return true;
}

bool FileHandler::WriteCustom(string const& IN_sData)
{
	rFile.open(sFilePath + sFileName, static_cast<ios_base::openmode>(iBitFlagMode));

	if(Check())
		rFile << IN_sData;
	else
	{
		cerr << "[FileHnadlerException]: Failed to open file\r\n";

		return false;
	}

	rFile.close();

	if(!CheckState())
		cerr << "[FileHnadlerException]: failed to close file\r\n";

	return true;
}

void FileHandler::ShowErrorCode(string const& IN_sCustomErrorMessage)
{
	cerr << "[FileHandlerException]:" << " Error Category - " <<
	rErrCode.category().name() << ", Code: " <<
	rErrCode.value() << ", Error: " <<
	rErrCode.message() << " - " << IN_sCustomErrorMessage << "\r\n";

	rErrCode.clear();
}
