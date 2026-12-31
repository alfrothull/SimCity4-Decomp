// flags: o1
// Methods of a browser-side manager class (vtable 0x00ACCF68; names inferred,
// layout: +8 refcount, +0xC flag, +0x14 lock, +0x1C vector<sEntry94_008FA054>, +0x28 path).
#include <string>
#include <vector>
#include "gzcom.h"
#include "cRZString.h"
#include "cRZCriticalSection.h"

extern "C" long __cdecl time(long *t);

struct sPair2_008FA054
{
	std::string a;
	std::string b;
};
struct sInts16_008FA054
{
	int v[16];
};
struct sEntry94_008FA054
{
	sEntry94_008FA054();
	~sEntry94_008FA054();
	sEntry94_008FA054(const sEntry94_008FA054 &o);
	sEntry94_008FA054 &operator=(const sEntry94_008FA054 &o);   // 0x008F88C7

	std::string s0;
	std::vector<sPair2_008FA054> v;
	std::string s1;
	std::string s2;
	std::string s3;
	std::string s4;
	int i48;
	uint32_t i4c;
	sInts16_008FA054 arr;
	int i90;
};

struct cBrowserString_008FA054
{
	uint8_t data[0x14];
	cBrowserString_008FA054(const char *s);   // 0x00408480 (cRZString's)
	~cBrowserString_008FA054();               // 0x00414250
};

// TODO(layout): cRZURL is only known by the members used here.
struct cURL_008FA054
{
	char data[0xC0];
	cURL_008FA054(const cRZString *url);      // 0x00821C60
	~cURL_008FA054();                         // 0x008128A0
	uint32_t GetPort();              // 0x008216D0
	const cRZString *GetHost();      // 0x00823860 (string at +0x58)
	const cRZString *GetPath();      // 0x008238D0 (string at +0x6C)
};
void RZCopyToStd_008FA054(const cRZString *src, std::string *dst);   // 0x0090F31B

class cB_008FA054
{
public:
	cB_008FA054();
	virtual ~cB_008FA054();                                     // 0
	virtual bool s1();
	virtual bool Shutdown();                           // 2
	virtual uint32_t AddRef();                         // 3
	virtual uint32_t Release();                        // 4
	virtual void SetFlagC_008FA054(bool b);                     // 5
	virtual bool GetPath(cRZString *out);              // 6
	virtual bool SetPath(const cRZString *p);          // 7
	virtual bool AddCookie(const sEntry94_008FA054 *cookie, const cRZString *url);   // 8
	virtual void s9_008FA054();
	virtual bool ClearEntries_008FA054();                       // 10
	virtual bool s11_008FA054(cURL_008FA054 *u, int b);
	virtual bool s12_008FA054(int a, int b);
	virtual int GetEntries_008FA054(sEntry94_008FA054 *out, uint32_t *count);   // 13
	virtual void ParseCookieText_008FA054(sEntry94_008FA054 *cookie, const cRZString *url);   // 14
	virtual bool s15_008FA054(cURL_008FA054 *u, sEntry94_008FA054 *out, sEntry94_008FA054 *p);
	virtual bool s16_008FA054(int a, sEntry94_008FA054 *out, sEntry94_008FA054 *p);
	virtual bool RemoveFile_008FA054();                         // 17
	virtual void s18_008FA054();
	virtual void s19_008FA054();

	int FindCookie_008FA054(const sEntry94_008FA054 *cookie);                          // 0x008F6D93
	bool PortAllowed_008FA054(uint32_t port, const sEntry94_008FA054 *cookie);         // 0x008F6813
	uint32_t RemoveOldest_008FA054(uint32_t count, const std::string *domain);   // 0x008F9A92

	bool inited;
	char pad_0xad5[3];
	uint32_t refCount;        // +8
	bool flagC;
	char pad_0xd[0x10 - 0x0d];
	int x10;
	cRZCriticalSection cs;    // +0x14
	std::vector<sEntry94_008FA054> entries;   // +0x1C
	cBrowserString_008FA054 path;      // +0x28
};

#pragma code_seg(".text$008FA054")
bool cB_008FA054::AddCookie(const sEntry94_008FA054 *cookie, const cRZString *url)
{
	cRZCriticalSectionHolder lock(cs);
	if (cookie->v.empty())
	{
		if (cookie->s0.size() != 0)
		{
			sEntry94_008FA054 parsed;
			parsed.s0 = cookie->s0;
			ParseCookieText_008FA054(&parsed, url);
			return AddCookie(&parsed, url);
		}
		return false;
	}
	if (url)
	{
		cURL_008FA054 target(url);
		const cRZString *urlPath = target.GetPath();
		std::string path;
		RZCopyToStd_008FA054(urlPath, &path);
		if (cookie->s4.size() == 0)
			return false;
		if (path.find(cookie->s4) != 0)
			return false;
		const cRZString *urlHost = target.GetHost();
		std::string host;
		RZCopyToStd_008FA054(urlHost, &host);
		// a cookie domain needs at least 3 characters, an inner dot and no trailing dot
		if (cookie->s3.size() < 3)
			return false;
		if ((cookie->s3.size() != 0 && cookie->s3[cookie->s3.size() - 1] == '.') || cookie->s3.find('.', 0) >= cookie->s3.size())
			return false;
		if (cookie->s3[0] == '.' && cookie->s3.find('.', 1) >= cookie->s3.size())
			return false;
		if (cookie->s3.size() == 0)
			return false;
		uint32_t pos = host.find(cookie->s3);
		if (pos >= host.size() || pos != host.size() - cookie->s3.size())
			return false;
		if (host.find('.', 0) < pos)
			return false;
		uint32_t port = target.GetPort();
		if (port == 0)
			port = 80;
		if (!PortAllowed_008FA054(port, cookie))
			return false;
	}
	uint32_t index = FindCookie_008FA054(cookie);
	if (index < entries.size())
		entries.erase(entries.begin() + index);
	uint32_t now = time(0);   // (called before the cookie's date is loaded)
	if (cookie->i4c > now || cookie->i4c == 2)
	{
		if (entries.size() >= (uint32_t)x10)
			RemoveOldest_008FA054(4, 0);
		entries.push_back(*cookie);
		return true;
	}
	return false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
