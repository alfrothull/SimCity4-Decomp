// flags: o1
// cGZApp (the application object: a system service that is also cIGZApp),
// cGZCOMDirector and the framework's static entry point.
#include "cRZCOMDllDirector.h"
#include "cIGZApp.h"
#include "cIGZFramework.h"
#include "cIGZSystemService.h"

class cRZCmdLine;

// (cRZCOMDllDirector::GZCOM, "return com;", is one folded copy with a placed
// library getter)
#pragma comment(linker, "/alternatename:?GZCOM@cRZCOMDllDirector@@UAEPAVcIGZCOM@@XZ=?GetIGZUnknown@cRZMessage2Standard@@UAEPAVcIGZUnknown@@XZ")

cIGZFramework *RZGetFramework();  // 0x008793EC

class cGZFramework
{
public:
	static int Main(const cRZCmdLine &cmdLine, bool unknown);
	static bool sInit(const cRZCmdLine &cmdLine, bool unknown);  // 0x0087AF13
	static bool sRun();                                         // 0x0087957A
	static void sShutdown();                                    // 0x0087AB07
	static int mnReturnCode;
};

class cRZSystemService : public cIGZSystemService
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
private:
	uint8_t data[0x1C - 4];
};

class cGZApp : public cRZSystemService, public cIGZApp
{
public:
	virtual cIGZFramework *Framework();
};

class cGZCOMDirector : public cRZCOMDllDirector
{
public:
	cGZCOMDirector();
	virtual uint32_t GetDirectorID() const;
	virtual bool PreFrameWorkInit();
};

#pragma code_seg(".text$0087B0B9")
int cGZFramework::Main(const cRZCmdLine &cmdLine, bool unknown)
{
	if (sInit(cmdLine, unknown))
		sRun();
	sShutdown();
	return mnReturnCode;
}

#pragma code_seg(".text$0087B10B")
cIGZFramework *cGZApp::Framework()
{
	return RZGetFramework();
}

#pragma code_seg(".text$0087B1C3")
cGZCOMDirector::cGZCOMDirector()
{
	if (!GZCOM())
		com = RZGetFramework()->GetCOMObject();
}

#pragma code_seg(".text$0087B1FC")
bool cGZCOMDirector::PreFrameWorkInit()
{
	framework = RZGetFramework();
	return framework != 0;
}

// the framework's own director
#pragma code_seg(".text$0087B212")
cRZCOMDllDirector *RZGetCOMDllDirector()
{
	static cGZCOMDirector sCOMDirector;
	return &sCOMDirector;
}

#pragma code_seg()
