#include <bitset>
#include <vector>
// The root interface has no vtable stores in this object (see gzcom.h).
#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <string>
#include "gzcom.h"

#include "cRZAutoRefCount.h"
#include "cRZString.h"
#include "cIGZFramework.h"
#include "cIGZGraphicSystem.h"
#define SLOT_(n) virtual void vfn_##n();
#define SLOT_007CF780(n) SLOT_(n)
#define SLOT4_007CF780(n) SLOT_007CF780(n##0) SLOT_007CF780(n##4) SLOT_007CF780(n##8) SLOT_007CF780(n##c)

// version information of the executable (0x28 bytes) and the system information helpers called on it
class cFileVersionInfo_007CF780
{
public:
	cFileVersionInfo_007CF780();                                                          // 0x008915C1
	virtual ~cFileVersionInfo_007CF780();                                                 // 0x008915EC
	bool GetUserName(cRZString *out, const cRZString *fallback);                 // 0x008919B1
	bool GetFileDescription(cRZString *out);                                     // 0x0089174C
	bool GetFileVersion(cRZString *out);                                         // 0x008917F7
	bool GetWindowsVersion(cRZString *out);                                      // 0x0089151D
	bool GetSystemName(cRZString *out);                                          // 0x0089194D
	bool GetComputerName(cRZString *out, const cRZString *fallback);             // 0x00891A45
	uint32_t GetProcessorFeatures();                                             // 0x00891577
	uint32_t GetProcessorSpeed();                                                // 0x00891552
	bool GetPhysicalMemoryMB(uint32_t *total, uint32_t *available);              // 0x0089157C

private:
	cRZString path;
	uint32_t field_0x18;
	char *buffer;
	uint16_t *translation;
};

struct cGZDisplayMetrics                        // filled by slot +0x28 of the graphic system
{
	uint32_t width, height, depth;
	uint32_t pad_0x0c[4];
};

struct cDriverInfo_007CF780                         // filled by slot +0x100 of the graphics driver
{
	uint32_t pad_0x00[8];
	bool bFlag_0x20;
	uint32_t textureMemory;            // +0x24
	uint32_t pad_0x28;
	bool bFlag_0x2c;
	uint8_t pad_0x2d[3];
	bool bFlag_0x30;
};

class cIGZGDriver
{
public:
	SLOT4_007CF780(0x0) SLOT4_007CF780(0x1) SLOT4_007CF780(0x2) SLOT4_007CF780(0x3) SLOT4_007CF780(0x4) SLOT4_007CF780(0x5) SLOT4_007CF780(0x6) SLOT4_007CF780(0x7)
	SLOT4_007CF780(0x8) SLOT4_007CF780(0x9) SLOT4_007CF780(0xa) SLOT4_007CF780(0xb) SLOT4_007CF780(0xc) SLOT4_007CF780(0xd) SLOT4_007CF780(0xe) SLOT4_007CF780(0xf)
	virtual void GetVideoModeInfo(cDriverInfo_007CF780 *info);                               // +0x100
	SLOT_007CF780(0x104) SLOT_007CF780(0x108) SLOT_007CF780(0x10c) SLOT4_007CF780(0x11) SLOT4_007CF780(0x12) SLOT_007CF780(0x130)
	virtual const char *GetDriverInfo();                                        // +0x134
};

class cIGZDriverOwner_007CF780 : public cIGZUnknown // interface 0xc47b747c
{
public:
	virtual cIGZGDriver *GetDriver();                                            // +0x0c
};

cIGZGraphicSystem *RZGetGraphicSystem();                                             // 0x00913C1A

cIGZFramework *RZGetFramework();                                                     // 0x008793EC

template <class T, uint32_t iid, uint32_t srvid> class cRZSysServPtr
{
public:
	cRZSysServPtr() : service(0)
	{
		cIGZFramework *framework = RZGetFramework();
		if (framework)
			framework->GetSystemService(srvid, iid, (void **)&service);
	}
	~cRZSysServPtr();                                                            // 0x007CE1A0
	operator T *() const { return service; }
	T *operator->() const { return service; }

private:
	T *service;
};

class cIGZSoundSystem_007CF780 : public cIGZUnknown // interface 0x49d28666
{
public:
	SLOT_007CF780(0x0c) SLOT4_007CF780(0x1) SLOT4_007CF780(0x2) SLOT4_007CF780(0x3) SLOT4_007CF780(0x4) SLOT4_007CF780(0x5) SLOT_007CF780(0x60)
	virtual void GetDriverNames(cRZString *name, cRZString *version);            // +0x64
};
typedef cRZSysServPtr<cIGZSoundSystem_007CF780, 0x49d28666, 0xe9d27715> cSoundSystemPtr_007CF780;

class cIGZCommandLine_007CF780 : public cIGZUnknown
{
public:
	SLOT_007CF780(0x0c) SLOT_007CF780(0x10) SLOT_007CF780(0x14)
	virtual bool IsSet(int option);                                              // +0x18
};

cRZString NextToken_007CF780(cRZString &src, const char *delimiters);                         // 0x0067A960
bool SupportsMultitexture_007CF780(cIGZGDriver *driver);                                      // 0x008D2320
bool IsLowMemorySystem_007CF780();                                                            // 0x007C2790

class cSC4ConfigRuleManager_007CF780
{
public:
	void GatherInformation();

	char pad_0x00[0x24];
	std::bitset<7> flags;                      // +0x24
	std::vector<cRZString> strings;            // +0x28
	std::vector<float> values;                 // +0x34
	cRZAutoRefCount<cIGZCommandLine_007CF780> options;  // +0x40
};

inline cIGZDriverOwner_007CF780 *QueryDriverOwner_007CF780(cIGZGraphicSystem *graphicSystem)
{
	cRZAutoRefCount<cIGZDriverOwner_007CF780> owner;
	graphicSystem->QueryInterface(0xc47b747c, (void **)&owner.p);
	cIGZDriverOwner_007CF780 *result = owner;
	if (result)
		result->AddRef();
	return result;
}

// owns the reference that QueryDriverOwner_007CF780() returns; released after the description string is destroyed (no null test
// in the original, so not a cRZAutoRefCount)
struct cDriverOwnerPtr_007CF780
{
	cDriverOwnerPtr_007CF780(cIGZDriverOwner_007CF780 *object) : object(object) {}
	cIGZDriverOwner_007CF780 *operator->() const { return object; }
	~cDriverOwnerPtr_007CF780() { object->Release(); }
	cIGZDriverOwner_007CF780 *object;
};

#pragma code_seg(".text$007CF780")
void cSC4ConfigRuleManager_007CF780::GatherInformation()
{
	flags.reset();
	strings[15] = "";
	strings[15] += "Release";

	cFileVersionInfo_007CF780 version;
	cIGZGraphicSystem *graphicSystem = RZGetGraphicSystem();
	version.GetUserName(&strings[0], 0);
	version.GetFileDescription(&strings[1]);
	version.GetFileVersion(&strings[2]);
	version.GetWindowsVersion(&strings[3]);
	version.GetSystemName(&strings[5]);
	version.GetComputerName(&strings[4], 0);

	uint32_t features = version.GetProcessorFeatures();
	flags.set(3, (features & 0x800000) != 0);
	flags.set(4, (features & 1) != 0);
	values[0] = (float)version.GetProcessorSpeed();

	cGZDisplayMetrics mode;
	graphicSystem->GetScreenMetrics(mode);
	values[3] = (float)mode.width;
	values[4] = (float)mode.height;
	values[5] = (float)mode.depth;

	uint32_t availableMemory, totalMemory;
	version.GetPhysicalMemoryMB(&totalMemory, &availableMemory);
	values[1] = (float)totalMemory;
	values[2] = (float)availableMemory;
	values[6] = (float)(graphicSystem->VideoMemoryTotal(2) >> 20);
	values[7] = (float)(graphicSystem->VideoMemoryTotal(0) >> 20);

	cDriverOwnerPtr_007CF780 driverOwner_007CF780(QueryDriverOwner_007CF780(graphicSystem));
	cIGZGDriver *driver = driverOwner_007CF780->GetDriver();
	cDriverInfo_007CF780 info;
	driver->GetVideoModeInfo(&info);
	values[8] = (float)info.textureMemory;
	flags.set(6, SupportsMultitexture_007CF780(driver));
	flags.set(0, info.bFlag_0x30 && !options->IsSet(0));
	flags.set(1, info.bFlag_0x2c);
	flags.set(2, info.bFlag_0x20);
	flags.set(5, IsLowMemorySystem_007CF780());

	cRZString description(driver->GetDriverInfo());
	NextToken_007CF780(description, "\n");
	strings[6] = NextToken_007CF780(description, "\n");
	strings[7] = NextToken_007CF780(description, "\n");
	strings[8] = NextToken_007CF780(description, "\n");
	strings[9] = NextToken_007CF780(description, "\n");
	strings[10] = NextToken_007CF780(description, "\n");
	strings[11] = NextToken_007CF780(description, "\n");

	cSoundSystemPtr_007CF780 soundSystem;
	if (soundSystem)
	{
		soundSystem->GetDriverNames(&strings[13], &strings[14]);
	}
	else
	{
		strings[13] = "Unknown";
		strings[14] = "Unknown";
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
