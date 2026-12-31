// flags: o1
// The browser disk cache's index reader callback (see src/o1/NetCache.cpp; names inferred).
#include <string.h>
#include <string>
#include <list>
#include <vector>
#include "gzcom.h"
#include "cRZFile.h"

extern "C" long __cdecl time(long *t);

struct sCacheBuf_008FDB0D
{
	char *data;
	unsigned size;
	unsigned short refs;
	unsigned Release();   // 0x008FC3C3
};

struct sCacheHash_008FDB0D
{
	unsigned operator()(const cRZString &s) const;   // 0x008FC450
};

struct sCacheEq_008FDB0D
{
	bool operator()(const cRZString &a, const cRZString &b) const;   // 0x0063C020
};

// value of the cache's hash table (0x30 bytes; names inferred)
struct sCacheEntry_008FDB0D
{
	sCacheEntry_008FDB0D() {}
	// (body of the integrated 0x008FC92D)
	sCacheEntry_008FDB0D(const sCacheEntry_008FDB0D &o) : name(o.name), buf(o.buf), a18(o.a18), a1c(o.a1c), a20(o.a20), a24(o.a24), a28(o.a28), a2c(o.a2c) {}
	sCacheEntry_008FDB0D &operator=(const sCacheEntry_008FDB0D &o);  // 0x008FCD0A

	cRZString name;
	sCacheBuf_008FDB0D *buf;
	int a18, a1c, a20, a24, a28, a2c;
};

#include <hash_map>
typedef std::hash_map<cRZString, sCacheEntry_008FDB0D, sCacheHash_008FDB0D, sCacheEq_008FDB0D> tCacheMap_008FDB0D;

// the browser's disk cache ("Maxis Network Cache\"; vtable 0x00ACD418, names inferred)
class cNetCache_008FDB0D
{
public:
	virtual ~cNetCache_008FDB0D();                               // slot 0
	virtual bool Init();                                // slot 1
	virtual bool Shutdown();                            // slot 2   0x008FD3D9
	virtual void V3_008FDB0D();
	virtual unsigned Release();                         // slot 4   0x008FC3EF
	virtual bool GetCacheDir_008FDB0D(cRZString &out);           // slot 5   0x008FCC18
	virtual bool SetCacheDir_008FDB0D(const cRZString &dir);     // slot 6   0x008FCC2A
	virtual bool GetCacheName_008FDB0D(cRZString &out);          // slot 7   0x008FCC87
	virtual bool SetCacheName_008FDB0D(const cRZString &name);   // slot 8   0x008FCC99
	virtual void V9_008FDB0D();
	virtual void V10_008FDB0D();
	virtual void V11_008FDB0D();
	virtual bool IsFresh_008FDB0D(const cRZString &key);         // slot 12  0x008FD0DC
	virtual bool HasData_008FDB0D(const cRZString &key);         // slot 13  0x008FD145
	virtual bool HasName_008FDB0D(const cRZString &key);         // slot 14  0x008FD1B4
	virtual void V15_008FDB0D();
	virtual void V16_008FDB0D();
	virtual bool GetEntryPtr_008FDB0D(const cRZString &key, sCacheEntry_008FDB0D **out);   // slot 17  0x008FC5B3
	virtual bool Lookup(const cRZString &key, sCacheEntry_008FDB0D *out);         // slot 18  0x008FD227

	// (body of the integrated 0x008FC669)
	bool RemoveFile(const sCacheEntry_008FDB0D &e)
	{
		if (e.name.size() != 0)
		{
			cRZString full(dir + e.name);
			cRZFile::Remove(full);
			return true;
		}
		return false;
	}
	void FlushIndex_008FDB0D();    // 0x008FC9B1
	void ClearAll_008FDB0D();      // 0x008FD2CC

	char pad04;           // +4 (initialized flag)
	unsigned refs;        // +8
	cRZString dir;        // +0xC
	cRZString name;       // +0x20
	tCacheMap_008FDB0D map;        // +0x34

};

extern "C" int __cdecl atoi(const char *s);

// Callback of the cache's index reader. The value is one line "key,name,size,?,?,date,date,expiry" (the
// eight comma separated fields are cut off from the right). An entry that is still valid and whose file
// exists is added to the cache's map; the file of an entry that is too large or has expired is removed.
#pragma code_seg(".text$008FDB0D")
void CacheEnumCB_008FDB0D(cRZString *key, cRZString *value, void *context)
{
	if (value->size() == 0)
		return;
	cRZString line(*value);
	cRZString fields[8];
	int field = 7;
	for (int i = line.size() - 1; i >= 0 && field > 0; --i)
	{
		if (line[i] == ',')
		{
			fields[field].assign(&line[i + 1], line.size() - i - 1);
			line.erase(i, line.size() - i);
			--field;
		}
	}
	if (field == 0)
	{
		cNetCache_008FDB0D *cache = static_cast<cNetCache_008FDB0D *>(context);
		sCacheEntry_008FDB0D entry;
		fields[0] = line;
		entry.name = fields[1];
		entry.buf = 0;
		entry.a18 = atoi(fields[2].c_str());
		entry.a1c = atoi(fields[3].c_str());
		entry.a20 = atoi(fields[4].c_str());
		entry.a24 = atoi(fields[5].c_str());
		entry.a28 = atoi(fields[6].c_str());
		entry.a2c = atoi(fields[7].c_str());
		if ((unsigned)entry.a18 <= 4000000)
		{
			unsigned now = time(0);
			if ((unsigned)entry.a24 > now)
				entry.a24 = now;
			if ((unsigned)entry.a28 > now)
				entry.a28 = now;
			if ((unsigned)entry.a2c > now)
			{
				cRZString path(cache->dir + entry.name);
				if (cRZFile::FileExists(path))
					cache->map.insert(tCacheMap_008FDB0D::value_type(fields[0], entry));
			}
			else
				cache->RemoveFile(entry);
		}
		else
			cache->RemoveFile(entry);
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
