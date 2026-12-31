// flags: o1
// Methods of a browser-side manager class (vtable 0x00ACCF68; names inferred,
// layout: +8 refcount, +0xC flag, +0x14 lock, +0x1C vector<sEntry94_008F94F9>, +0x28 path).
#include <string>
#include <vector>
#include "gzcom.h"
#include "cRZString.h"
#include "cRZCriticalSection.h"

extern "C" long __cdecl time(long *t);

struct sPair2_008F94F9
{
	std::string a;
	std::string b;
};
struct sInts16_008F94F9
{
	int v[16];
};
struct sEntry94_008F94F9
{
	sEntry94_008F94F9();
	~sEntry94_008F94F9();
	sEntry94_008F94F9(const sEntry94_008F94F9 &o);
	sEntry94_008F94F9 &operator=(const sEntry94_008F94F9 &o);   // 0x008F88C7

	std::string s0;
	std::vector<sPair2_008F94F9> v;
	std::string s1;
	std::string s2;
	std::string s3;
	std::string s4;
	int i48;
	uint32_t i4c;
	sInts16_008F94F9 arr;
	int i90;
};

// cRZCookieManager::ParseCookieText: splits the cookie text in e->s0 on ';' into name=value pairs, reads the known keywords into the entry and fills the default domain and path from the request URL
struct cURLd18_008F94F9 { char data[0xc0]; cURLd18_008F94F9(); ~cURLd18_008F94F9(); void Assign(const cURLd18_008F94F9 *u, int flag); int GetPort(); cRZString *GetHost(); cRZString *GetPath(); };   // 0x8216E0 / 0x8128A0 / 0x821FC0 / 0x8216D0 / 0x823860 / 0x8238D0
unsigned SplitD18_008F94F9(const std::string *src, std::string *out, int max, int trim, char delim, int flag);   // 0x819290 (cdecl)
int __cdecl CmpNoCaseD18_008F94F9(const char *a, const char *b);    // 0xA04487 (CRT _stricmp)
long ParseDateD18_008F94F9(const cRZString *s);                      // 0x818BD0 (cdecl)
void RZStringToStdD18_008F94F9(cRZString *in, std::string *out);     // 0x90F31B (cdecl)
void RZCharToRZStringD18_008F94F9(const std::string &in, cRZString &out);   // 0x90FBE5 (cdecl)
extern "C" int __cdecl atoi(const char *s);
extern const char gKwPath[], gKwDomain[], gKwName[], gKwValue[], gKwSecure[], gKwMaxAge[], gKwDiscard[], gKwExpires[], gKwMaxAge2[], gKwPorts[], gKwSep1[], gKwSep2_008F94F9[];   // 0xACCF5C .. 0xACCF0C
struct cBd18_008F94F9 {
	char pad[0x14];
	cRZCriticalSection cs;
	bool Parse(sEntry94_008F94F9 *e, cURLd18_008F94F9 *url);   // 0x8F94F9
};

#pragma code_seg(".text$008F94F9")
bool cBd18_008F94F9::Parse(sEntry94_008F94F9 *e, cURLd18_008F94F9 *url)
{
	cRZCriticalSectionHolder hold(cs);
	std::string parts[40];
	sPair2_008F94F9 kv;
	cURLd18_008F94F9 base;
	long now = time(0);
	if (url)
		base.Assign(url, 1);
	std::vector<sPair2_008F94F9> &pairs = e->v;
	pairs.erase(pairs.begin(), pairs.end());
	e->s1.erase(0, (size_t)-1);
	e->s2.erase(0, (size_t)-1);
	e->s3.erase(0, (size_t)-1);
	e->s4.erase(0, (size_t)-1);
	e->i48 = 0;
	e->i4c = 2;
	e->arr.v[0] = 0;
	e->i90 = 0;
	unsigned n = SplitD18_008F94F9(&e->s0, parts, 40, 1, ';', 1);
	unsigned i;
	for (i = 0; i < n; i++) {
		size_t eq = parts[i].find("=", 0);
		if (eq < parts[i].size()) {
			kv.a.assign(parts[i].data(), eq);
			kv.b.assign(parts[i].data() + eq + 1, parts[i].size() - eq - 1);
		} else {
			kv.a = parts[i];
			kv.b.erase(0, (size_t)-1);
		}
		pairs.push_back(kv);
	}
	unsigned cnt = pairs.size();
	for (i = 0; i < cnt; i++) {
		std::string &val = pairs[i].b;
		const char *key = pairs[i].a.c_str();
		if (!CmpNoCaseD18_008F94F9(key, gKwPath)) {
			e->s1 = val;
		} else if (!CmpNoCaseD18_008F94F9(key, gKwDomain)) {
			e->s2 = val;
		} else if (!CmpNoCaseD18_008F94F9(key, gKwName)) {
			e->s3 = val;
			if (e->s3.size() && e->s3[0] != '.')
				e->s3.insert((size_t)0, (size_t)1, '.');
		} else if (!CmpNoCaseD18_008F94F9(key, gKwValue)) {
			e->s4 = val;
		} else if (!CmpNoCaseD18_008F94F9(key, gKwSecure)) {
			e->i90 = 1;
		} else if (!CmpNoCaseD18_008F94F9(key, gKwMaxAge)) {
			e->i48 = atoi(val.c_str());
		} else if (!CmpNoCaseD18_008F94F9(key, gKwDiscard)) {
			e->i4c = 1;
		} else if (!CmpNoCaseD18_008F94F9(key, gKwExpires)) {
			cRZString date;
			RZCharToRZStringD18_008F94F9(val, date);
			e->i4c = ParseDateD18_008F94F9(&date);
			if (e->i4c == 0)
				e->i4c = now + 86400;
		} else if (!CmpNoCaseD18_008F94F9(key, gKwMaxAge2)) {
			e->i4c = atoi(val.c_str()) + now;
		} else if (!CmpNoCaseD18_008F94F9(key, gKwPorts)) {
			std::string toks[16];
			unsigned m = SplitD18_008F94F9(&val, toks, 16, 0, ',', 1);
			if (m) {
				unsigned j;
				for (j = 0; j < m - 1; j++)
					e->arr.v[j] = atoi(toks[j].c_str());
				e->arr.v[j] = 0;
			} else {
				int port = 80;
				if (url && base.GetPort())
					port = base.GetPort();
				e->arr.v[1] = 0;
				e->arr.v[0] = port;
			}
		}
	}
	if (e->s3.size() == 0) {
		if (url) {
			cRZString *host = base.GetHost();
			RZStringToStdD18_008F94F9(host, &e->s3);
			if (e->s3.size() && e->s3[0] != '.')
				while (e->s3.size() && e->s3[0] != '.')
					e->s3.erase(0, 1);
		}
		if (e->s3.size()) {
			e->s0 += gKwSep1;
			e->s0 += e->s3;
		}
	}
	if (e->s4.size() == 0) {
		if (url)
		{
			cRZString *path = base.GetPath();
			RZStringToStdD18_008F94F9(path, &e->s4);
		}
		else
			e->s4.assign(1, '/');
		if (e->s4.size()) {
			e->s0 += gKwSep2_008F94F9;
			e->s0 += e->s4;
		}
	}
	return true;
}
#pragma code_seg()

// submitted: noratheexplora; model Claude Opus 5.6
