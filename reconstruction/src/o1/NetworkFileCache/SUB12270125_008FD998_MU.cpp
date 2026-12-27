// flags: o1
// NetworkFileCache::AddNewCachedDataFromBuffer (class tables): keeps a block of memory under a key
// in the browser's cache, as a copy when asked to; ttl -1 takes the default life time (names inferred).
#include <string.h>
#include <string>
#include <list>
#include <vector>
#include "gzcom.h"
#include "cIGZString.h"
class cRZString : public cIGZString, public std::string
{
public:
	cRZString() : refCount(0) {}
	// (with its default arguments, also the copy constructor)
	cRZString(const cRZString &src, uint32_t position = 0, uint32_t count = (uint32_t)-1) : std::string(src, position, count), refCount(0) {}
	cRZString(const char *src) : std::string(src), refCount(0) {}
	cRZString(const char *src, uint32_t length);
	cRZString(const cIGZString &src);
	cRZString(char c, uint32_t count) : std::string(count, c), refCount(0) {}
	cRZString(const std::string &src);
	cRZString &operator=(const cRZString &src) { std::string::operator=(src); return *this; }
	virtual ~cRZString() {}

	void MakeLower();
	void MakeUpper_008FD998();

	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual void FromChar(const char *otherStr);
	virtual void FromChar(const char *otherStr, uint32_t length);
	virtual const char *ToChar() const;
	virtual const char *Data() const;
	virtual uint32_t Strlen() const;
	virtual bool IsEqual(const cIGZString *other, bool caseSensitive) const;
	virtual bool IsEqual(const cIGZString &other, bool caseSensitive) const;
	virtual bool IsEqual(const char *other, uint32_t otherLen, bool caseSensitive) const;
	virtual int CompareTo(const cIGZString &other, bool caseSensitive) const;
	virtual int CompareTo(const char *other, uint32_t otherLen, bool caseSensitive) const;
	virtual cIGZString &operator=(const cIGZString &other);
	virtual void Copy(const cIGZString &src);
	virtual void Resize(uint32_t newLength);
	virtual cIGZString &Append(const char *src, uint32_t srcLen);
	virtual cIGZString &Append(const cIGZString &src);
	virtual cIGZString &Insert(uint32_t position, const char *src, uint32_t srcLen);
	virtual cIGZString &Insert(uint32_t position, const cIGZString &src);
	virtual cIGZString &Replace(uint32_t position, const char *src, uint32_t srcLen);
	virtual cIGZString &Replace(uint32_t position, const cIGZString &src);
	virtual cIGZString &Erase(uint32_t position, uint32_t length);
	virtual uint32_t Find(const char *needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t Find(const cIGZString &needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t RFind(const char *needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t RFind(const cIGZString &needle, uint32_t position, bool caseSensitive) const;
	virtual void Sprintf(const char *format, ...);

protected:
	uint32_t refCount;
};
extern "C" long __cdecl time(long *t);

struct sCacheBuf_008FD998
{
	sCacheBuf_008FD998(char *d, unsigned n) { refs = 0; data = d; size = n; }
	char *data;
	unsigned size;
	unsigned short refs;
	unsigned Release();   // 0x008FC3C3
};

struct sCacheHash_008FD998
{
	unsigned operator()(const cRZString &s) const;   // 0x008FC450
};

struct sCacheEq_008FD998
{
	bool operator()(const cRZString &a, const cRZString &b) const;   // 0x0063C020
};

// value of the cache's hash table (0x30 bytes; names inferred)
struct sCacheEntry_008FD998
{
	sCacheEntry_008FD998() {}
	sCacheEntry_008FD998 &operator=(const sCacheEntry_008FD998 &o);  // 0x008FCD0A

	cRZString name;
	sCacheBuf_008FD998 *buf;
	int a18, a1c, a20, a24, a28, a2c;
};
#include <hash_map>
typedef std::hash_map<cRZString, sCacheEntry_008FD998, sCacheHash_008FD998, sCacheEq_008FD998> tCacheMap_008FD998;

// the browser's disk cache ("Maxis Network Cache\"; vtable 0x00ACD418, names inferred)
class cNetCache_008FD998
{
public:
	virtual ~cNetCache_008FD998();                               // slot 0
	virtual bool Init();                                // slot 1
	virtual bool Shutdown();                            // slot 2   0x008FD3D9
	virtual void V3_008FD998();
	virtual unsigned Release();                         // slot 4   0x008FC3EF
	virtual bool GetCacheDir_008FD998(cRZString &out);           // slot 5   0x008FCC18
	virtual bool SetCacheDir_008FD998(const cRZString &dir);     // slot 6   0x008FCC2A
	virtual bool GetCacheName_008FD998(cRZString &out);          // slot 7   0x008FCC87
	virtual bool SetCacheName_008FD998(const cRZString &name);   // slot 8   0x008FCC99
	virtual void V9_008FD998();
	virtual void V10_008FD998();
	virtual void V11_008FD998();
	virtual bool IsFresh_008FD998(const cRZString &key);         // slot 12  0x008FD0DC
	virtual bool HasData_008FD998(const cRZString &key);         // slot 13  0x008FD145
	virtual bool HasName_008FD998(const cRZString &key);         // slot 14  0x008FD1B4
	virtual void V15_008FD998();
	virtual void V16_008FD998();
	virtual bool GetEntryPtr_008FD998(const cRZString &key, sCacheEntry_008FD998 **out);   // slot 17  0x008FC5B3
	virtual bool Lookup(const cRZString &key, sCacheEntry_008FD998 *out);         // slot 18  0x008FD227
	virtual void V19_008FD998();
	virtual void GetA18_008FD998();
	virtual void GetA24_008FD998();
	virtual void GetTimeNow_008FD998();                                           // slot 22
	virtual bool AddNewCachedDataFromBuffer(const cRZString &key, const void *data, unsigned long size, bool copyData, bool flag, long ttl);   // slot 23  0x008FD998
	virtual bool AddNewCachedData_008FD998(const cRZString &key, const cRZString &path, bool copyIntoCache, bool flag, long ttl);   // slot 24
	virtual bool Drop_008FD998(const cRZString &key);                             // slot 25  0x008FD69C
	virtual bool MakeName_008FD998(const cRZString &key, cRZString &outName);    // slot 26  0x008FCD49

	bool RemoveFile_008FD998(const sCacheEntry_008FD998 &e);   // 0x008FC669
	void PurgeExpired_008FD998();                     // 0x008FD258
	int FileSize_008FD998(const cRZString *name);     // 0x008FC887

	char pad04;           // +4 (initialized flag)
	unsigned refs;        // +8
	cRZString dir;        // +0xC
	cRZString name;       // +0x20
	tCacheMap_008FD998 map;        // +0x34
	int defA, defB, defTtl;   // +0x48, +0x4c, +0x50
	unsigned c54, c58;
};

#pragma code_seg(".text$008FD998")
bool cNetCache_008FD998::AddNewCachedDataFromBuffer(const cRZString &key, const void *data, unsigned long size, bool copyData, bool flag, long ttl)
{
	bool ok = false;
	if (key.size() == 0)
		return false;
	c54++;
	if (++c58 > 0x28)
		PurgeExpired_008FD998();
	tCacheMap_008FD998::iterator it = map.find(key);
	if (it != map.end())
	{
		sCacheEntry_008FD998 &old = it->second;
		if (old.buf)
			old.buf->Release();
		RemoveFile_008FD998(old);
		map.erase(it);
	}
	if (data && size)
	{
		sCacheEntry_008FD998 entry;
		sCacheBuf_008FD998 *buf = new sCacheBuf_008FD998((char *)data, size);
		buf->refs++;
		entry.buf = buf;
		entry.a18 = size;
		entry.a1c = flag;
		long life = ttl == -1 ? defTtl : ttl;
		entry.a20 = life;
		long now = time(0);
		entry.a24 = now;
		entry.a28 = now;
		entry.a2c = life < 0 ? 0x7fffffff : now + life;
		if (copyData)
		{
			char *copy = new char[size];
			memcpy(copy, data, size);
			buf->data = copy;
		}
		map.insert(tCacheMap_008FD998::value_type(key, entry));
		ok = true;
	}
	return ok;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
