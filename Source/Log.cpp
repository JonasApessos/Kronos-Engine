#include "Log.h"

uint32 Log::iID = 0;

Log::Log() :
rLogFile("Log/","Log.txt", ios_base::in | ios_base::out | ios_base::app) { Init(); }

Log::Log(string const& IN_rLogName) :
sLogName(IN_rLogName),
rLogFile("Log/","Log.txt", ios_base::in | ios_base::out | ios_base::app) { Init(); }

Log::Log(
	string const& IN_rLogName,
	string const& IN_rFilePath,
	string const& IN_rFileName) :
	sLogName(IN_rLogName),
	rLogFile(IN_rFilePath, IN_rFileName, ios_base::in | ios_base::out | ios_base::app) { Init(); }

Log::Log(
	string const& IN_rLogName,
	string const& IN_rFilePath,
	string const& IN_rFileName,
	int32 IN_iBitFlagMode) :
	sLogName(IN_rLogName),
	rLogFile(IN_rFilePath, IN_rFileName, static_cast<ios_base::openmode>(IN_iBitFlagMode)) { Init(); }

Log::Log(Log&& IN_rLog) noexcept :
	sLogName(IN_rLog.sLogName),
	rLogFile(IN_rLog.rLogFile) {}

Log::Log(Log const& IN_rLog) :
	sLogName(IN_rLog.sLogName),
	rLogFile(IN_rLog.rLogFile) {}

Log::~Log() { --iID; }

Log& Log::operator=(Log&& IN_rLog) noexcept
{
	if (this != &IN_rLog)
	{
		rLogFile = IN_rLog.rLogFile;
		sLogName = IN_rLog.sLogName;
	}

	return *this;
}

Log& Log::operator=(Log const& IN_rLog) noexcept
{
	rLogFile = IN_rLog.rLogFile;

	sLogName = IN_rLog.sLogName;

	return *this;
}

bool Log::Write(string const& IN_rData)
{
	//if pass custom checks and input data is not empty
	if (!IN_rData.empty())
	{
		ERRORCODE iErrorCode = 0;
		tm* pTimeStruct;
		string sSeverity = "";
		string sMsg = "";

		TranslateSeverity(ELogSeverity::K_LOG_SEVERITY_INFO, sSeverity);

		//get time since eppoch using C function
		pTimeStruct = localtime(&rTime);

		//check if localtime_s returned an error code
		#ifdef _WIN32
		if (iErrorCode)
		{
			strerror_s(cErrorMsg, sizeof(cErrorMsg), iErrorCode);
			cerr << "[" << sLogName << "][LogException]: " << cErrorMsg << "\r\n";
		}
		#elif defined __linux__
		//check if localtime_s returned an error code
		if (iErrorCode)
		{
			cErrorMsg = strerror(iErrorCode);
			cerr << "[" << sLogName << "][LogException]: " << cErrorMsg << "\r\n";
		}
		#endif

		//format the eppoch time to a string format with structure date and time
		strftime(cTimeBuffer, sizeof(cTimeBuffer), "%d/%m/%y - %T", pTimeStruct);

		sMsg.append("[" + sLogName + "]" + "[" + sSeverity + "]" + "[" + cTimeBuffer + "]: " + IN_rData + "\r\n");

		if(!rLogFile.Write(sMsg))
		{
			cerr << "[" << sLogName << "][LogException]: Failed to write Log\r\n";

			return false;
		}

		return true;
	}
	else
		cerr << "[" << sLogName << "][LogException]: Empty data\r\n";

	return false;

}

bool Log::Write(string const& IN_rData, ELogSeverity IN_eLogSeverity)
{
	//if pass custom checks and input data is not empty
	if (!IN_rData.empty())
	{
		ERRORCODE iErrorCode = 0;
		tm* pTimeStruct;
		string sSeverity = "";
		string sMsg = "";

		TranslateSeverity(IN_eLogSeverity, sSeverity);

		//rLogFile->open(sFilePath + sFileName, static_cast<ios_base::openmode>(iBitFlagMode));

		//get time since eppoch using C function
		pTimeStruct = localtime(&rTime);

		//check if localtime_s returned an error code
		#ifdef _WIN32
		if (iErrorCode)
		{
			strerror_s(cErrorMsg, sizeof(cErrorMsg), iErrorCode);
			cerr << "[" << sLogName << "][LogException]: " << cErrorMsg << "\r\n";
		}
		#elif defined(__linux__)
		//check if localtime_s returned an error code
		if (iErrorCode)
		{
			cErrorMsg = strerror(iErrorCode);
			cerr << "[" << sLogName << "][LogException]: " << cErrorMsg << "\r\n";
		}
		#endif

		//format the eppoch time to a string format with structure date and time
		strftime(cTimeBuffer, sizeof(cTimeBuffer), "%d/%m/%y - %T", pTimeStruct);

		sMsg.append("[" + sLogName + "]" + "[" + sSeverity + "]" + "[" + cTimeBuffer + "]: " + IN_rData + "\r\n");

		if(!rLogFile.Write(sMsg))
		{
			cerr << "[" << sLogName << "][LogException]: Failed to write Log\r\n";

			return false;
		}

		return true;
	}
	else
		cerr << "[" << sLogName << "][LogException]: Empty data\r\n";

	return false;
}

bool Log::WriteAndDisplay(string const& IN_rData)
{
	//if pass custom checks and input data is not empty
	if (!IN_rData.empty())
	{
		ERRORCODE iErrorCode = 0;
		tm* pTimeStruct;
		string sSeverity = "";
		string sMsg = "";

		TranslateSeverity(ELogSeverity::K_LOG_SEVERITY_INFO, sSeverity);

		//get time since eppoch using C function
		pTimeStruct = localtime(&rTime);

		//check if localtime_s returned an error code
		#ifdef _WIN32
		if (iErrorCode)
		{
			strerror_s(cErrorMsg, sizeof(cErrorMsg), iErrorCode);
			cerr << "[" << sLogName << "][LogException]: " << cErrorMsg << "\r\n";
		}
		#elif defined(__linux__)
		//check if localtime_s returned an error codes
		if (iErrorCode)
		{
			cErrorMsg = strerror(iErrorCode);
			cerr << "[" << sLogName << "][LogException]: " << cErrorMsg << "\r\n";
		}
		#endif

		//format the eppoch time to a string format with structure date and time
		strftime(cTimeBuffer, sizeof(cTimeBuffer), "%d/%m/%y - %T", pTimeStruct);

		sMsg.append("[" + sLogName + "]" + "[" + sSeverity + "]" + "[" + cTimeBuffer + "]: " + IN_rData + "\r\n");

		if(!rLogFile.Write(sMsg))
		{
			cerr << "[" << sLogName << "][LogException]: Failed to write Log\r\n";

			return false;
		}

		cerr << sMsg;

		return true;
	}
	else
		cerr << "[" << sLogName << "][LogException]: Empty data\r\n";

	return false;
}

bool Log::WriteAndDisplay(string const& IN_rData, ELogSeverity IN_eLogSeverity)
{
	//if pass custom checks and input data is not empty
	if (!IN_rData.empty())
	{
		ERRORCODE iErrorCode = 0;
		tm* pTimeStruct;
		string sSeverity = "";
		string sMsg = "";

		TranslateSeverity(IN_eLogSeverity, sSeverity);

		//get time since eppoch using C function
		pTimeStruct = localtime(&rTime);

		//check if localtime_s returned an error code
		#ifdef _WIN32
		if (iErrorCode)
		{
			strerror_s(cErrorMsg, sizeof(cErrorMsg), iErrorCode);
			cerr << "[" << sLogName << "][LogException]: " << cErrorMsg << "\r\n";
		}
		#elif defined(__linux__)
		//check if localtime_s returned an error code
		if (iErrorCode)
		{
			cErrorMsg = strerror(iErrorCode);
			cerr << "[" << sLogName << "][LogException]: " << cErrorMsg << "\r\n";
		}
		#endif

		//format the eppoch time to a string format with structure date and time
		strftime(cTimeBuffer, sizeof(cTimeBuffer), "%d/%m/%y - %T", pTimeStruct);

		sMsg.append("[" + sLogName + "]" + "[" + sSeverity + "]" + "[" + cTimeBuffer + "]: " + IN_rData + "\r\n");

		if(!rLogFile.Write(sMsg))
		{
			cerr << "[" << sLogName << "][LogException]: Failed to write Log\r\n";

			return false;
		}

		cout << sMsg;

		return true;
	}
	else
		cerr << "[" << sLogName << "][LogException]: Empty data\r\n";

	return false;
}

void Log::DisplayAll()
{
	cout << rLogFile.Read();
}

void Log::TranslateSeverity(ELogSeverity IN_eLogSeverity, string& IN_rTranslatedSeverity)
{
	switch (IN_eLogSeverity)
	{
		case ELogSeverity::K_LOG_SEVERITY_INFO:
			{
				IN_rTranslatedSeverity = "INFO";
				break;
			}

		case ELogSeverity::K_LOG_SEVERITY_WARNING:
			{
				IN_rTranslatedSeverity = "WARNING";
				break;
			}

		case ELogSeverity::K_LOG_SEVERITY_ERROR:
			{
				IN_rTranslatedSeverity = "ERROR";
				break;
			}

		case ELogSeverity::K_LOG_SEVERITY_CRITICAL:
			{
				IN_rTranslatedSeverity = "CRITICAL";
				break;
			}

		default:
			IN_rTranslatedSeverity = "INFO";
	}
}

void Log::Init()
{
	++iID;

	rTime = time(0);
}
