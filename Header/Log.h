#pragma once

#include <iostream>

#define __STDC_WANT_LIB_EXT1__ 1

#include "MacroUtils.h"
#include "Primitives.h"
#include "FileHandler.h"

using Kronos::Primitives::int32, Kronos::Primitives::uint32;
using std::cout, std::cerr;

/** @enum ELogSeverity
* 	@brief enum for log severity*/
enum class ELogSeverity : uint32
{
	K_LOG_SEVERITY_INFO = 0,
	K_LOG_SEVERITY_WARNING = 1,
	K_LOG_SEVERITY_ERROR = 2,
	K_LOG_SEVERITY_CRITICAL = 3
};

/** @class Log
*   @brief class for loggins system*/
class Log
{
public:

	string sLogName = "LogDefault";

	Log();
	Log(string const& IN_sLogName);
	Log(string const& IN_sLogName, string const& IN_sFilePath, string const& IN_sFileName);
	Log(string const& IN_sLogName, string const& IN_sFilePath, string const& IN_sFileName, int32 IN_iBitFlagMode);
	Log(Log&& IN_rLog) noexcept;
	Log(Log const& IN_rLog);

	~Log();

	Log& operator=(Log const& IN_rLog) noexcept;
	Log& operator=(Log&& IN_rLog) noexcept;

	//Write to log file at specified file in construction
	//by default INFO severity level is used
	bool Write(string const& IN_sData);
	//version with custom severity
	bool Write(string const& IN_sData, ELogSeverity IN_eLogSeverity);

	//Write to log file at specified file in construction
	//by default INFO severity level is used
	//dislay to console the log after writing
	bool WriteAndDisplay(string const& IN_sData);
	//version with custom severity
	bool WriteAndDisplay(string const& IN_sData, ELogSeverity);

	//Read and return buffer string with log message
	string Read();

	//Display log message directly to console
	void DisplayAll();

	//Translate enum severity level to string
	void TranslateSeverity(ELogSeverity IN_eLogSeverity, string& IN_sTranslatedString);

	//Set
	inline void SetLogName(string const& IN_sLogName);

	//Get
	inline string GetLogName() const;

protected:
	char cTimeBuffer[32] = "";

	#ifdef _WIN32
	char cErrorMsg[256] = "";
	#elif defined(__linux__)
	char* cErrorMsg;
	#endif


	time_t rTime = 0;
	tm rTimeStruct = tm();

private:
	static uint32 iID;

	FileHandler rLogFile;

	void Init();
};



inline void Log::SetLogName(string const& IN_sLogName) { sLogName = IN_sLogName; }


inline string Log::GetLogName() const { return sLogName; }
