/* Base/g3d/Log.cpp -- G3D 8.00's Log and the assertion-hook setters, October 2013 (compiled into the
   g3d library with G3D's flags). Written from the bytes: PLAYER 0x009d5b70-0x009d600d and 0x009d63b0,
   STUDIO 0x006aa840-0x006aacdd and 0x006ab080. Layout: FILE* 0x04, filename 0x08, stripFromStackBottom
   0x24 (operator new 0x28).
   It sits in Base because Client/Rendering belongs to the other contributor and its fork has no Log.cpp;
   move it to Rendering/g3d/G3Dcpp when they take it. */

#include <stdio.h>
#include <time.h>
#include <string>

namespace G3D {

class Log
{
	FILE* logFile;				// 0x04
	std::string filename;		// 0x08
	int stripFromStackBottom;	// 0x24

	static Log* commonLog;		// STUDIO 0x00f65398

	void printHeader();

public:
	Log(const std::string& filename = "log.txt", int stripFromStackBottom = 0);
	virtual ~Log();

	static Log* common();
	static std::string getCommonLogFilename();

	void section(const std::string& s);
	void println(const std::string& s);
	void print(const std::string& s);
};

Log* Log::commonLog = NULL;

// 2013 opens the file through G3D::FileSystem::fopen (STUDIO 0x006b31c0), which creates the folder first.
// STUB: PLAYER 0x009d5b70
// STUB: STUDIO 0x006aa840
Log::Log(const std::string& filename, int stripFromStackBottom)
	: stripFromStackBottom(stripFromStackBottom)
{
	this->filename = filename;

	logFile = ::fopen(filename.c_str(), "w");

	if (logFile)
	{
		setvbuf(logFile, NULL, _IOFBF, 2048);

		fprintf(logFile, "Application Log\n");
		time_t t;
		time(&t);
		fprintf(logFile, "Start: %s\n", ctime(&t));
		fflush(logFile);
	}

	if (commonLog == NULL)
		commonLog = this;
}

// STUB: PLAYER 0x009d5c60
// STUB: STUDIO 0x006aa930
Log* Log::common()
{
	if (commonLog == NULL)
		commonLog = new Log();
	return commonLog;
}

// FUNCTION: PLAYER 0x009d5d10
// FUNCTION: STUDIO 0x006aa9e0
std::string Log::getCommonLogFilename()
{
	return common()->filename;
}

// FUNCTION: PLAYER 0x009d5d40
// FUNCTION: STUDIO 0x006aaa10
void Log::section(const std::string& s)
{
	if (!logFile)
		return;

	fprintf(logFile, "_____________________________________________________\n");
	fprintf(logFile, "\n    ###    %s    ###\n\n", s.c_str());
}

// FUNCTION: PLAYER 0x009d5da0
// FUNCTION: STUDIO 0x006aaa70
void Log::println(const std::string& s)
{
	if (!logFile)
		return;

	printHeader();
	fprintf(logFile, "%s\n", s.c_str());
	fflush(logFile);
}

// FUNCTION: PLAYER 0x009d5df0
// FUNCTION: STUDIO 0x006aaac0
void Log::printHeader()
{
	time_t t;
	if (time(&t) == (time_t)-1)
		println("[Error getting time]");
}

// STUB: PLAYER 0x009d5ea0
// STUB: STUDIO 0x006aab70
Log::~Log()
{
	section("Shutdown");
	println("Closing log file");

	if (commonLog == this)
		commonLog = NULL;

	if (logFile)
		fclose(logFile);
}

// FUNCTION: PLAYER 0x009d5fa0
// FUNCTION: STUDIO 0x006aac70
void Log::print(const std::string& s)
{
	if (!logFile)
		return;

	printHeader();
	fprintf(logFile, "%s", s.c_str());
	fflush(logFile);
}

typedef bool (*AssertionHook)(const char* _expression, const std::string& message, const char* filename, int lineNumber, bool useGuiPrompt);

namespace _internal {
	// 2013 initialises both to its own dialog handlers (STUDIO 0x006ab1e0, 0x006ab450); nothing here calls them yet.
	AssertionHook _debugHook = NULL;	// STUDIO 0x00eaadd8
	AssertionHook _failureHook = NULL;	// STUDIO 0x00eaaddc
}

// STUB: PLAYER 0x009d63b0
// STUB: STUDIO 0x006ab080
void setAssertionHook(AssertionHook hook)
{
	_internal::_debugHook = hook;
}

// STUB: PLAYER 0x009d63c0
// STUB: STUDIO 0x006ab090
void setFailureHook(AssertionHook hook)
{
	_internal::_failureHook = hook;
}

} // namespace G3D
