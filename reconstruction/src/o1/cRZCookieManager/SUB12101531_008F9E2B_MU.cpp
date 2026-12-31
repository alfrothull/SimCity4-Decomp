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

extern "C" const char *G_B1613C_008F9E2B;
extern "C" const char *G_B16140_008F9E2B;

extern "C" void __cdecl RZStringSprintf_008F9E2B(cRZString *string, const char *format, ...);   // 0x0090F574
extern "C" const char *G_B16138_008F9E2B;
void RZStringToStd_008F9E2B(cRZString *in, std::string *out);   // 0x0090F31B (cdecl)
bool RZFileExists_008F9E2B(const cIGZString &path);   // 0x00919E96 (cdecl)
class cRZIniFile_008F9E2B
{
public:
	cRZIniFile_008F9E2B(const cRZString &path);      // 0x0091CEE3
	virtual ~cRZIniFile_008F9E2B();                  // 0x0091CDE3
	virtual void v1_008F9E2B(); virtual void v2_008F9E2B(); virtual void v3(); virtual void v4(); virtual void v5_008F9E2B();
	virtual bool ReadEntry(const cRZString &section, const cRZString &key, cRZString &value);   // 0x0091CBB3
	virtual void v7_008F9E2B();
	virtual uint32_t ReadBinaryEntry(const cRZString &section, const cRZString &key, void **data);
	virtual uint32_t ReadBinaryEntry(const cRZString &section, const cRZString &key, void *data, uint32_t size);   // 0x0091C84F
	virtual bool WriteEntry_008F9E2B(const cRZString &section, const cRZString &key, const cRZString &value);   // 0x0091D168
	virtual void v11_008F9E2B();
	virtual bool WriteBinaryEntry_008F9E2B(const cRZString &section, const cRZString &key, const void *data, uint32_t size);   // 0x0091C722
private:
	uint8_t data[0x3c - 4];
};
struct sJarRec_008F9E2B
{
	std::string name;
	std::vector<std::string> v;
	char pad_0x18[0x4c - 0x18];
	unsigned expiry;
	char pad_0x50[0x94 - 0x50];
};

class cJar_008F9E2B
{
public:
	virtual void j0_008F9E2B(); virtual void j1_008F9E2B(); virtual void j2_008F9E2B(); virtual void j3_008F9E2B(); virtual void j4_008F9E2B(); virtual void j5_008F9E2B(); virtual void j6_008F9E2B();
	virtual void j7_008F9E2B(); virtual void j8_008F9E2B(); virtual void AddCookie_008F9E2B(std::string *s, int a); virtual void j10_008F9E2B(); virtual void j11_008F9E2B(); virtual void j12_008F9E2B(); virtual void j13_008F9E2B();
	virtual void j14_008F9E2B(); virtual void j15_008F9E2B(); virtual void j16_008F9E2B();
	virtual void Expire_008F9E2B();     // slot 17 (+0x44)
	char pad4[0xc - 4];
	bool binary;               // +0xc
	char pad_0xd[0x14 - 0xd];
	cRZCriticalSection cs;     // +0x14
	std::vector<sJarRec_008F9E2B> items;   // +0x1c
	cRZString path;            // +0x28
	bool Pack_008F9E2B(const void *rec, std::string *out);   // 0x008F7752
	bool Load();               // 0x008F9E2B
	bool Save();               // 0x008F7784
};

#pragma code_seg(".text$008F9E2B")
bool cJar_008F9E2B::Load()
{
    cRZCriticalSectionHolder lock(cs);
    items.clear();
    if (RZFileExists_008F9E2B(path))
    {
        cRZIniFile_008F9E2B ini_008F9E2B(path);
        cRZString section(G_B16138_008F9E2B);
        cRZString key;
        const unsigned size = 0x4000;
        char *buf = new char[size];
        std::string packed;
        cRZString val;
        bool binary = ini_008F9E2B.ReadEntry(cRZString("Admin"), cRZString("Binary"), val);
        unsigned i = 0;
        do
        {
            RZStringSprintf_008F9E2B(&key, "CookieData%05u", i);
            if (binary)
            {
                unsigned n = ini_008F9E2B.ReadBinaryEntry(section, key, buf, size);
                if (n == 0)
                {
                    break;
                }
                packed.assign((const char *)buf, (const char *)buf + n);
                Pack_008F9E2B(&packed, &packed);
                AddCookie_008F9E2B(&packed, 0);
            }
            else
            {
                if (!ini_008F9E2B.ReadEntry(section, key, val))
                {
                    break;
                }
                RZStringToStd_008F9E2B(&val, &packed);
                AddCookie_008F9E2B(&packed, 0);
            }
            i++;
        }
        while (i < 10000);
        delete[] buf;
    }
    return true;
}
#pragma code_seg()
// submitted: e3-b; model claude-fable-5-2
// fixes-bug: draft re-read the Admin/Binary ini_008F9E2B flag every iteration; the original reads it once before the loop
