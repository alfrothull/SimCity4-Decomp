// Looks for the display driver's file in the Windows system directory, in its Drivers
// subdirectory and in the sibling directory SYSTEM32\Drivers (the third suffix, without a
// leading backslash, is glued to "...\SYSTEM"), trying four extensions. When one
// exists, reads the driver's version block (through the bare driver name, not the path that was found) and
// stores its version in the device identifier. Returns false when there is no file or no version block.
// (Same job as the software rasterizer's helper 0x008E2470; names follow that one.)
#include <windows.h>
#include <string>
#include <vector>

struct sDeviceIdentifier   // DDDEVICEIDENTIFIER2 (first part)
{
	char driver[512];
	char description[512];
	DWORD driverVersionLow;    // +0x400
	DWORD driverVersionHigh;   // +0x404
};

#pragma code_seg(".text$00888820")
bool LookupDriverVersion(sDeviceIdentifier *identifier)
{
	const char *directories[3] = { "\\", "\\Drivers\\", "32\\Drivers\\" };
	const char *extensions[4] = { "", ".dll", ".vxd", ".sys" };
	char systemDirectory[MAX_PATH];
	WIN32_FIND_DATAA findData;
	VS_FIXEDFILEINFO *info;
	UINT infoLength;
	GetSystemDirectoryA(systemDirectory, MAX_PATH);
	std::string path;
	bool exists = false;
	for (int i = 0; i < 3; ++i)
	{
		for (int j = 0; j < 4; ++j)
		{
			path = systemDirectory;
			path += directories[i];
			path += identifier->driver;
			path += extensions[j];
			if (FindFirstFileA(path.c_str(), &findData) != INVALID_HANDLE_VALUE)
			{
				exists = true;
				break;
			}
		}
		if (exists)
			break;
	}
	if (!exists)
		return false;

	DWORD size = GetFileVersionInfoSizeA(const_cast<char *>(path.c_str()), 0);
	std::vector<signed char> data(size);
	if (!GetFileVersionInfoA(identifier->driver, 0, size, &data[0]))
		return false;
	if (!VerQueryValueA(&data[0], "\\", reinterpret_cast<void **>(&info), &infoLength))
		return false;
	identifier->driverVersionHigh = info->dwFileVersionMS;
	identifier->driverVersionLow = info->dwFileVersionLS;
	return true;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
