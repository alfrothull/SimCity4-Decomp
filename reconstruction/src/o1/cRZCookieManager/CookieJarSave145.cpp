// flags: o1
// Small methods of a browser-side service class (vtable 0x00ACCE48; inferred).
#include <new>
#include <list>
#include <vector>
#include <algorithm>
#include "gzcom.h"
#include <string>
#include "cRZString.h"
#include "cRZCriticalSection.h"

extern "C" const char *G_B1613C;
extern "C" const char *G_B16140;
extern "C" long __cdecl time(long *t);

extern "C" void __cdecl RZStringSprintf(cRZString *string, const char *format, ...);   // 0x0090F574
extern "C" const char *G_B16138;
void RZCharStringToRZString(const std::string &in, cRZString &out);   // 0x0090FBE5 (cdecl)
class cRZIniFile
{
public:
	cRZIniFile(const cRZString &path);      // 0x0091CEE3
	virtual ~cRZIniFile();                  // 0x0091CDE3
	virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
	virtual bool ReadEntry(const cRZString &section, const cRZString &key, cRZString &value);   // 0x0091CBB3
	virtual void v7();
	virtual uint32_t ReadBinaryEntry(const cRZString &section, const cRZString &key, void **data);
	virtual uint32_t ReadBinaryEntry(const cRZString &section, const cRZString &key, void *data, uint32_t size);   // 0x0091C84F
	virtual bool WriteEntry(const cRZString &section, const cRZString &key, const cRZString &value);   // 0x0091D168
	virtual void v11();
	virtual bool WriteBinaryEntry(const cRZString &section, const cRZString &key, const void *data, uint32_t size);   // 0x0091C722
private:
	uint8_t data[0x3c - 4];
};
struct sJarRec
{
	std::string name;
	std::vector<std::string> v;
	char pad_0x18[0x4c - 0x18];
	unsigned expiry;
	char pad_0x50[0x94 - 0x50];
};
extern "C" long __cdecl time(long *t);

class cJar
{
public:
	virtual void j0(); virtual void j1(); virtual void j2(); virtual void j3(); virtual void j4(); virtual void j5(); virtual void j6();
	virtual void j7(); virtual void j8(); virtual void AddCookie(std::string *s, int a); virtual void j10(); virtual void j11(); virtual void j12(); virtual void j13();
	virtual void j14(); virtual void j15(); virtual void j16();
	virtual void Expire();     // slot 17 (+0x44)
	char pad4[0xc - 4];
	bool binary;               // +0xc
	char pad_0xd[0x14 - 0xd];
	cRZCriticalSection cs;     // +0x14
	std::vector<sJarRec> items;   // +0x1c
	cRZString path;            // +0x28
	bool Pack(const void *rec, std::string *out);   // 0x008F7752
	bool Load();               // 0x008F9E2B
	bool Save();               // 0x008F7784
};

#pragma code_seg(".text$008F7784")
bool cJar::Save()
{
	cRZCriticalSectionHolder lock(cs);
	Expire();
	if (items.begin() != items.end())
	{
		cRZIniFile ini(path);
		cRZString section(G_B16138);
		cRZString key;
		std::string packed;
		cRZString val;
		unsigned now = time(0);
		if (binary)
			ini.WriteEntry(cRZString("Admin"), cRZString("Binary"), cRZString("1"));
		unsigned i = 0;
		unsigned n = items.size();
		for (unsigned k = 0; k < n; k++)
		{
			sJarRec &r = items[k];
			if (r.expiry > now)
			{
				RZStringSprintf(&key, "CookieData%05u", i);
				i++;
				if (binary)
				{
					Pack(&items[k], &packed);
					ini.WriteBinaryEntry(section, key, packed.data(), packed.size());
				}
				else
				{
					RZCharStringToRZString(r.name, val);
					ini.WriteEntry(section, key, val);
				}
			}
		}
	}
	return true;
}

#pragma code_seg()
