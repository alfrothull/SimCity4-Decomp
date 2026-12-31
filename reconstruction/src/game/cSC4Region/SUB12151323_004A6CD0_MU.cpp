//@@block 004A6CD0
#include <string.h>
#include <string>
#include "cISC4App.h"
#include "cISC4Nation.h"

class __declspec(novtable) cIGZString
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual void FromChar(const char *otherStr) = 0;
	virtual void FromChar(const char *otherStr, uint32_t length) = 0;
	virtual const char *ToChar() const = 0;
	virtual const char *Data() const = 0;
	virtual uint32_t Strlen() const = 0;
};

class cRZString : public cIGZString, public std::string
{
public:
	cRZString() : std::string(std::allocator<char>()), refCount(0) {}
	cRZString(const char *src) : std::string(src), refCount(0) {}
	cRZString(const char *src, uint32_t length) : std::string(src, src + length), refCount(0) {}
	cRZString &operator=(const cRZString &src) { std::string::operator=(src); return *this; }
	cRZString *SetP(const cRZString *src);
	virtual ~cRZString() {}
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void FromChar(const char *otherStr);
	virtual void FromChar(const char *otherStr, uint32_t length);
	virtual const char *ToChar() const;
	virtual const char *Data() const;
	virtual uint32_t Strlen() const;
protected:
	uint32_t refCount;
};

// a localized string: a cRZString with its resource key (type, group, instance)
class cSLString_004A6CD0 : public cRZString
{
public:
	cSLString_004A6CD0(uint32_t group, uint32_t instance, bool load);   // 0x00603580
private:
	struct Key { uint32_t type, group, instance; } key;
};

class cRZIniFile_004A6CD0
{
public:
	cRZIniFile_004A6CD0(const cRZString &path);
	~cRZIniFile_004A6CD0();
	bool GetString(const cRZString &section, const cRZString &key, cRZString &value);
	bool GetInt(const cRZString &section, const cRZString &key, int *value);
private:
	char data[0x3c];
};

std::string MakeDirectoryName_004A6CD0(const std::string *name, char separator);
uint32_t HexToUint32_004A6CD0(const char *s);

extern cISC4App *g_App_004A6CD0;
extern const char *g_RegionIni_004A6CD0;
extern const char *g_RegionalSettings_004A6CD0;
extern const char *g_KeyName_004A6CD0;
extern const char *g_KeyA_004A6CD0;
extern const char *g_KeyB_004A6CD0;
extern const char *g_KeyC_004A6CD0;

class cSC4Region_004A6CD0 {
public:
	void LoadConfig();
private:
	char pad0[0xc];
	cRZString mName;
	cRZString mDirName;
	int m34, m38, m3c;
};

#pragma code_seg(".text$004A6CD0")
void cSC4Region_004A6CD0::LoadConfig()
{
	cIGZString *dir = g_App_004A6CD0->GetNation()->GetRegionDirectory();
	cRZString path(dir->Data(), dir->Strlen());
	path += MakeDirectoryName_004A6CD0(&mDirName, '\\');
	path += g_RegionIni_004A6CD0;
	cRZIniFile_004A6CD0 ini_004A6CD0(path);
	cRZString value;
	bool ok = ini_004A6CD0.GetString(cRZString(g_RegionalSettings_004A6CD0), cRZString(g_KeyName_004A6CD0), value);
	if (ok && !value.empty()) {
		uint32_t id;
		if (value[0] == '#' && (id = HexToUint32_004A6CD0(value.c_str() + 1)) != 0)
			mName.assign(cSLString_004A6CD0(0x6a231eaa, id, true));
		else
			mName.SetP(&value);
	}
	int v;
	ok = ini_004A6CD0.GetInt(cRZString(g_RegionalSettings_004A6CD0), cRZString(g_KeyA_004A6CD0), &v);
	if (ok && v >= 0 && v < 2)
		m34 = v;
	ok = ini_004A6CD0.GetInt(cRZString(g_RegionalSettings_004A6CD0), cRZString(g_KeyB_004A6CD0), &v);
	if (ok && v >= 0 && v < 0xff)
		m38 = v;
	ok = ini_004A6CD0.GetInt(cRZString(g_RegionalSettings_004A6CD0), cRZString(g_KeyC_004A6CD0), &v);
	if (ok && v >= 0 && v < 0xff)
		m3c = v;
}
#pragma code_seg()
// submitted: wave21-a; model claude-opus-5-5
// fixes-bug: best draft default-constructs an extra string at function scope and calls the localized-string ctor 0x603580 on it as a method (orig constructs a fresh temporary), calls the ini_004A6CD0 dtor before storing m3c, and builds the ini_004A6CD0 via a method call; this rewrite uses real cRZString/std::string and has identical code shape (shape 0.003), only stack slots differ
// improves: 004A6CD0
// submitted: noratheexplora
