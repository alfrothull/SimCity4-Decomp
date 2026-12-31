// Set-up of the software rasterizer's driver object: clears its state, creates the back buffer helper, lists the video modes,
// registers the window class and writes a description of the display adapter to the driver description string.
// (names of the class, its members and the helper inferred from the use and from the integrated 0x008F4110)
// codegen-only: NOVTABLE on the two string interfaces, as in the matched 0x006416B0 (tested: with the plain classes two vtable stores differ)
// (version is appended by its range: line += version leaves another size calculation in the push_back that follows)
#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <string>
#include <vector>
#include "gzcom.h"
#include "cRZString.h"
#include "cRZAutoRefCount.h"

extern "C"
{
	__declspec(dllimport) void *__stdcall GetModuleHandleA_008E2470(const char *name);
	__declspec(dllimport) int __stdcall GetClassInfoA_008E2470(void *instance, const char *className, void *windowClass);
	__declspec(dllimport) void *__stdcall LoadCursorA_008E2470(void *instance, const char *name);
	__declspec(dllimport) unsigned short __stdcall RegisterClassA_008E2470(const void *windowClass);
	__declspec(dllimport) int __stdcall EnumDisplaySettingsA_008E2470(const char *device, uint32_t mode, void *devMode);
}
struct sWindowClass_008E2470   // WNDCLASSA
{
	uint32_t style;
	long (__stdcall *windowProc)(void *window, uint32_t message, uint32_t wParam, long lParam);
	int classExtra, windowExtra;
	void *instance, *icon, *cursor, *background;
	const char *menuName, *className;
};
struct sDevMode_008E2470       // DEVMODEA
{
	char deviceName[0x20];
	uint16_t specVersion, driverVersion;
	char pad_0x24[0x9c - 0x24];
};
struct sGuid_008E2470
{
	uint32_t data1;
	uint16_t data2, data3;
	uint8_t data4[8];
};
struct sDeviceIdentifier_008E2470   // DDDEVICEIDENTIFIER2
{
	char driver[512];
	char description[512];
	union
	{
		struct { uint32_t driverVersionLow, driverVersionHigh; };
		__int64 driverVersion;
	};
	uint32_t vendorID, deviceID, subSysID, revision;
	sGuid_008E2470 deviceGuid;
	uint32_t whqlLevel;
	uint32_t pad_0x42c[3];   // (the frame of 0x008E2660 holds 8 bytes more than DDDEVICEIDENTIFIER2 needs, directly behind it)
};
struct IUnknownBase_008E2470
{
	virtual long __stdcall QueryInterface(const sGuid_008E2470 &iid, void **object) = 0;
	virtual uint32_t __stdcall AddRef() = 0;
	virtual uint32_t __stdcall Release() = 0;
};
struct IDirectDraw7_008E2470 : public IUnknownBase_008E2470
{
	virtual void __stdcall vfn_0x0c_008E2470() = 0;
	virtual void __stdcall vfn_0x10_008E2470() = 0;
	virtual void __stdcall vfn_0x14_008E2470() = 0;
	virtual void __stdcall vfn_0x18_008E2470() = 0;
	virtual void __stdcall vfn_0x1c_008E2470() = 0;
	virtual void __stdcall vfn_0x20_008E2470() = 0;
	virtual void __stdcall vfn_0x24_008E2470() = 0;
	virtual void __stdcall vfn_0x28_008E2470() = 0;
	virtual void __stdcall vfn_0x2c_008E2470() = 0;
	virtual void __stdcall vfn_0x30_008E2470() = 0;
	virtual void __stdcall vfn_0x34_008E2470() = 0;
	virtual void __stdcall vfn_0x38_008E2470() = 0;
	virtual void __stdcall vfn_0x3c_008E2470() = 0;
	virtual void __stdcall vfn_0x40_008E2470() = 0;
	virtual void __stdcall vfn_0x44_008E2470() = 0;
	virtual void __stdcall vfn_0x48_008E2470() = 0;
	virtual void __stdcall vfn_0x4c_008E2470() = 0;
	virtual void __stdcall vfn_0x50_008E2470() = 0;
	virtual void __stdcall vfn_0x54_008E2470() = 0;
	virtual void __stdcall vfn_0x58_008E2470() = 0;
	virtual void __stdcall vfn_0x5c_008E2470() = 0;
	virtual void __stdcall vfn_0x60_008E2470() = 0;
	virtual void __stdcall vfn_0x64_008E2470() = 0;
	virtual void __stdcall vfn_0x68_008E2470() = 0;
	virtual long __stdcall GetDeviceIdentifier(sDeviceIdentifier_008E2470 *identifier, uint32_t flags) = 0;   // 0x6c
};
extern const sGuid_008E2470 kIIDDirectDraw7_008E2470;             // 0x00AED0C0

struct sVideoMode_008E2470     // 52 bytes
{
	sVideoMode_008E2470() { memset(this, 0, sizeof(*this)); }
	uint32_t index, width, height, depth;
	uint32_t field_0x10[4];
	uint8_t field_0x20, field_0x21;
	int field_0x24;
	uint8_t field_0x28, field_0x29, field_0x2a, field_0x2b, field_0x2c, field_0x2d, field_0x2e, field_0x2f, field_0x30;
};
// the game's vector takes the fill value by const reference, the build's STLport by value (as in the matched 0x005DBAE0)
class cVideoModeList_008E2470 : public std::vector<sVideoMode_008E2470>
{
public:
	void resize(uint32_t count, const sVideoMode_008E2470 &value = sVideoMode_008E2470())
	{
		if (count < size())
			erase(begin() + count, end());
		else
			insert(end(), count - size(), value);
	}
};
class cBackBuffer_008E2470
{
public:
	virtual bool QueryInterface(uint32_t riid, void **object) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual bool Init() = 0;                                        // 0x0c
	virtual void Shutdown() = 0;                                    // 0x10
	virtual void Reset() = 0;                                       // 0x14
	virtual bool EnumModes() = 0;                                   // 0x18
	virtual uint32_t GetModeCount() = 0;                            // 0x1c
	virtual void GetModeInfo(uint32_t index, sVideoMode_008E2470 &mode) = 0; // 0x20
	virtual IUnknownBase_008E2470 *GetDirectDraw() = 0;                      // 0x24
};
class cDirectDrawBackBuffer_008E2470 : public cBackBuffer_008E2470
{
public:
	cDirectDrawBackBuffer_008E2470();   // 0x008F4110
	virtual bool QueryInterface(uint32_t riid, void **object);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init();
	virtual void Shutdown();
	virtual void Reset();
	virtual bool EnumModes();
	virtual uint32_t GetModeCount();
	virtual void GetModeInfo(uint32_t index, sVideoMode_008E2470 &mode);
	virtual IUnknownBase_008E2470 *GetDirectDraw();
	char pad_0x04[0x78 - 4];
};
class cDibBackBuffer_008E2470 : public cBackBuffer_008E2470
{
public:
	cDibBackBuffer_008E2470();          // 0x008F4000
	virtual bool QueryInterface(uint32_t riid, void **object);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init();
	virtual void Shutdown();
	virtual void Reset();
	virtual bool EnumModes();
	virtual uint32_t GetModeCount();
	virtual void GetModeInfo(uint32_t index, sVideoMode_008E2470 &mode);
	virtual IUnknownBase_008E2470 *GetDirectDraw();
	char pad_0x04[0x118 - 4];
};

void *operator new(size_t size);                // 0x005E55E0
bool HasMMX_008E2470();                                  // 0x008E11D0
bool IsWin95_008E2470();                                 // 0x008E1160
long __stdcall WndProc_008E2470(void *window, uint32_t message, uint32_t wParam, long lParam);   // 0x008E1EA0
extern bool gSkipDirectDraw_008E2470;                    // 0x00B623E8
extern cRZString gDriverInfo;                   // 0x00B5C440
extern const char *gDriverName_008E2470;                 // 0x00B16070
extern const char *gWindowClassName;            // 0x00B16108

struct sTextureStage_008E2470
{
	int field_0x00;
	char pad_0x04[8];
	int field_0x0c;
	char pad_0x10[0xc];
	bool field_0x1c;
	char pad_0x1d[3];
};
class cSoftwareDriver_008E2470
{
public:
	void Init();

private:
	char pad_0x00[0x94];
	uint32_t capabilities;                      // 0x94
	char pad_0x98[0x214 - 0x98];
	int field_0x214, field_0x218, field_0x21c, field_0x220;
	char pad_0x224[0x22c - 0x224];
	bool field_0x22c, field_0x22d, field_0x22e, field_0x22f;
	int field_0x230, field_0x234;
	sTextureStage_008E2470 textureStages[8];             // 0x238
	char pad_0x338[0x37c - 0x338];
	cRZAutoRefCount<cBackBuffer_008E2470> backBuffer;    // 0x37c
	char pad_0x380[0x398 - 0x380];
	int lastError;                              // 0x398
	cVideoModeList_008E2470 videoModes;                  // 0x39c
	int currentMode;                            // 0x3a8
};
extern "C"
{
	__declspec(dllimport) uint32_t __stdcall GetSystemDirectoryA_008E2470(char *directory, uint32_t size);
	__declspec(dllimport) void *__stdcall FindFirstFileA_008E2470(const char *fileName, void *findData);
	int __stdcall GetFileVersionInfoSizeA_008E2470(const char *fileName, uint32_t *handle);
	int __stdcall GetFileVersionInfoA_008E2470(const char *fileName, uint32_t handle, uint32_t size, void *data);
	int __stdcall VerQueryValueA_008E2470(void *data, const char *block, void **value, uint32_t *length);
}
void *operator new[](size_t size);              // 0x005E55E0
void operator delete[](void *memory);           // 0x005E5620

#pragma code_seg(".text$008E2470")
// looks for the driver file below the system directory and reads its version resource
static __declspec(noinline) bool LookupDriverVersion_008E2470(sDeviceIdentifier_008E2470 *identifier)
{
	const char *directories[3] = { "\\", "\\Drivers\\", "32\\Drivers\\" };
	const char *extensions[4] = { "", ".dll", ".vxd", ".sys" };
	char systemDirectory[0x104];
	char findData[0x140];
	GetSystemDirectoryA_008E2470(systemDirectory, 0x104);
	uint32_t length;
	uint32_t *info;
	std::string path;
	for (int i = 0; i < 3; ++i)
	{
		for (int j = 0; j < 4; ++j)
		{
			path = systemDirectory;
			path += directories[i];
			path += identifier->driver;
			path += extensions[j];
			if (FindFirstFileA_008E2470(path.c_str(), findData) != (void *)-1)
			{
				info = 0;
				bool found = false;
				int size = GetFileVersionInfoSizeA_008E2470(path.c_str(), 0);
				if (size > 0)
				{
					char *data = new char[size];
					if (GetFileVersionInfoA_008E2470(identifier->driver, 0, size, data))
					{
						if (VerQueryValueA_008E2470(data, "\\", (void **)&info, &length) && info)
						{
							identifier->driverVersionHigh = info[2];
							identifier->driverVersionLow = info[3];
							found = true;
						}
					}
					delete[] data;
				}
				return found;
			}
		}
	}
	return false;
}

#pragma code_seg(".text$008E2660")
void cSoftwareDriver_008E2470::Init()
{
	lastError = 0;
	field_0x214 = 0;
	field_0x218 = 0;
	field_0x220 = 0;
	field_0x22c = false;
	field_0x22f = false;
	field_0x230 = 0;
	field_0x234 = 7;
	for (int stage = 0; stage < 8; ++stage)
	{
		textureStages[stage].field_0x1c = false;
		textureStages[stage].field_0x00 = 0;
		textureStages[stage].field_0x0c = 0;
	}
	currentMode = -1;
	if (HasMMX_008E2470())
		capabilities |= 0x2000;
	if (!gSkipDirectDraw_008E2470)
		backBuffer = new cDirectDrawBackBuffer_008E2470();
	if (!backBuffer || !backBuffer->Init())
	{
		backBuffer = new cDibBackBuffer_008E2470();
		backBuffer->Init();
	}
	backBuffer->EnumModes();
	uint32_t modeCount = backBuffer->GetModeCount();
	videoModes.resize(modeCount);
	for (uint32_t i = 0; i < videoModes.size(); ++i)
	{
		sVideoMode_008E2470 &mode = videoModes[i];
		backBuffer->GetModeInfo(i, mode);
		mode.field_0x24 = 1;
		mode.field_0x29 = 1;
		mode.field_0x2c = 1;
		mode.field_0x2d = 1;
		mode.field_0x2e = 1;
		mode.field_0x2a = 0;
		mode.field_0x2b = 0;
		mode.field_0x2f = 0;
		mode.field_0x30 = 0;
		mode.field_0x21 = 0;
		mode.field_0x28 = 0;
	}

	sWindowClass_008E2470 windowClass;
	void *instance = GetModuleHandleA_008E2470(0);
	if (!GetClassInfoA_008E2470(instance, gWindowClassName, &windowClass))
	{
		windowClass.style = 0x23;
		windowClass.windowProc = WndProc_008E2470;
		windowClass.classExtra = 0;
		windowClass.windowExtra = 0;
		windowClass.instance = instance;
		windowClass.icon = 0;
		windowClass.cursor = LoadCursorA_008E2470(0, (const char *)0x7f00);
		windowClass.background = 0;
		windowClass.menuName = 0;
		windowClass.className = gWindowClassName;
		if (!RegisterClassA_008E2470(&windowClass))
		{
			lastError = 6;
			videoModes.clear();
		}
	}

	gDriverInfo = gDriverName_008E2470;
	IDirectDraw7_008E2470 *directDraw = 0;
	IUnknownBase_008E2470 *directDrawBase = backBuffer->GetDirectDraw();
	if (directDrawBase && directDrawBase->QueryInterface(kIIDDirectDraw7_008E2470, (void **)&directDraw) < 0)
		directDraw = 0;
	if (!directDraw)
	{
		cRZString line;
		cRZString version;
		if (IsWin95_008E2470())
		{
			gDriverInfo += "GDI.EXE Windows 95 GDI\n\n";
			gDriverInfo += "GDI.EXE Windows 95 GDI\n\n";
		}
		else
		{
			sDevMode_008E2470 devMode;
			EnumDisplaySettingsA_008E2470(0, (uint32_t)-1, &devMode);
			line = "DISPLAY ";
			line += devMode.deviceName;
			line += '\n';
			version.Sprintf("Product: %u, Version: %u, SubVersion: 0, Build: 0\n", devMode.driverVersion, devMode.driverVersion);
			line.append(version.begin(), version.end());
			line += '\n';
			gDriverInfo += line;
			gDriverInfo += line;
		}
	}
	else
	{
		sDeviceIdentifier_008E2470 identifier;
		if (directDraw->GetDeviceIdentifier(&identifier, 0) == 0)
		{
			cRZString line;
			line = identifier.driver;
			line += '\n';
			gDriverInfo += line;
			if (identifier.driverVersionHigh == 0 && identifier.driverVersionLow == 0)
				LookupDriverVersion_008E2470(&identifier);
			line.Sprintf("%u.%u.%u.%u, GUID: %X-%X-%X-%02X%02X-%02X%02X%02X%02X%02X%02X\n",
			             identifier.driverVersionHigh >> 16, (uint16_t)identifier.driverVersionHigh,
			             identifier.driverVersionLow >> 16, (uint16_t)identifier.driverVersionLow,
			             identifier.deviceGuid.data1, identifier.deviceGuid.data2, identifier.deviceGuid.data3,
			             identifier.deviceGuid.data4[0], identifier.deviceGuid.data4[1], identifier.deviceGuid.data4[2],
			             identifier.deviceGuid.data4[3], identifier.deviceGuid.data4[4], identifier.deviceGuid.data4[5],
			             identifier.deviceGuid.data4[6], identifier.deviceGuid.data4[7]);
			gDriverInfo += line;
			line = identifier.description;
			line += '\n';
			gDriverInfo += line;
			line.Sprintf("Vendor: %04x, Device: %04x, Board: %04x, Chipset: %04x\n", identifier.vendorID, identifier.deviceID,
			             identifier.subSysID, identifier.revision);
			gDriverInfo += line;
		}
		directDraw->Release();
	}
	backBuffer->Shutdown();
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
