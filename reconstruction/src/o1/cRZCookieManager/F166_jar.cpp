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

struct cURL { char data[0xc0]; cURL(int a); ~cURL(); cRZString *Get(); };   // Get: 0x008216C0   // 0x00821C60, 0x008128A0
extern "C" const char *G_B1613C;
extern "C" const char *G_B16140;

extern "C" const char *G_B16138;
struct sAttr { std::string name, value; };
struct sJarRec
{
	std::string name;
	std::vector<sAttr> v;
	char pad_0x18[0x4c - 0x18];
	unsigned expiry;
	char pad_0x50[0x94 - 0x50];
};
extern "C" int __cdecl _stricmp(const char *a, const char *b);

class cJar
{
public:
	virtual void j0(); virtual void j1(); virtual void j2(); virtual void j3(); virtual void j4(); virtual void j5(); virtual void j6();
	virtual void j7(); virtual void j8(); virtual void AddCookie(std::string *s, int a); virtual void j10(); virtual bool BuildHeader(cURL *url, std::string &out); virtual void j12(); virtual void j13();
	virtual void j14(); virtual void j15(); virtual void j16();
	virtual void Expire();     // slot 17 (+0x44)
	char pad4[0xc - 4];
	bool binary;               // +0xc
	char pad_0xd[0x14 - 0xd];
	cRZCriticalSection cs;     // +0x14
	std::vector<sJarRec> items;   // +0x1c
	cRZString path;            // +0x28
	bool FindEntry(cURL *url, sJarRec **e, unsigned pass);   // 0x008F6E9A
	bool Pack(const void *rec, std::string *out);   // 0x008F7752
	bool Load();               // 0x008F9E2B
	bool Save();               // 0x008F7784
};

#pragma code_seg(".text$008F7507")
bool cJar::BuildHeader(cURL *url, std::string &out)
{
	cRZCriticalSectionHolder lock(cs);
	bool versionDone = false;
	out.erase(0, std::string::npos);
	for (unsigned pass = 0; pass < 1000; pass++)
	{
		sJarRec *e;
		if (!FindEntry(url, &e, pass))
			break;
		unsigned n = e->v.size();
		for (unsigned i = 0; i < n; i++)
		{
			sAttr &a = e->v[i];
			const char *name = a.name.c_str();
			if (!_stricmp(name, "comment") || !_stricmp(name, "commenturl") || !_stricmp(name, "discard") || !_stricmp(name, "expires") || !_stricmp(name, "max-age") || !_stricmp(name, "secure"))
				continue;
			if (!_stricmp(name, "version") && versionDone)
				continue;
			if (pass > 0 || i > 0)
				out.append("; ");
			if (!_stricmp(name, "domain"))
				out.push_back('$');
			else if (!_stricmp(name, "path"))
				out.push_back('$');
			else if (!_stricmp(name, "port"))
				out.push_back('$');
			else if (!_stricmp(name, "version"))
			{
				if (out.size() != 0)
				{
					std::string tmp;
					tmp.push_back('$');
					tmp += a.name;
					tmp.push_back('=');
					tmp += a.value;
					tmp.append("; ");
					out.insert(0, tmp);
					out.resize(out.size() - 2, 0);
					continue;
				}
				out.push_back('$');
				versionDone = true;
			}
			out += a.name;
			out.push_back('=');
			out += a.value;
		}
	}
	return out.size() != 0;
}
#pragma code_seg()
