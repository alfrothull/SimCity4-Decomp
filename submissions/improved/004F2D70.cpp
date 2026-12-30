#include <string>
#include <vector>
// The game's STLport copies char* ranges with a __copy byte loop, not memmove.
namespace _STL { template <> struct _OKToMemCpy<char, char> { typedef __false_type _Type; static _Type _Ret() { return _Type(); } }; }
#define GZ_UNKNOWN_NOVTABLE   // the root interface has no vtable stores in game code
#include "gzcom.h"

class __declspec(novtable) cIGZString : public cIGZUnknown
{
public:
	virtual void FromChar(const char *otherStr) = 0;
	virtual void FromChar(const char *otherStr, uint32_t length) = 0;
	virtual const char *ToChar() const = 0;
	virtual const char *Data() const = 0;
	virtual uint32_t Strlen() const = 0;
	virtual bool IsEqual(const cIGZString *other, bool caseSensitive) const = 0;
	virtual bool IsEqual(const cIGZString &other, bool caseSensitive) const = 0;
	virtual bool IsEqual(const char *other, uint32_t otherLen, bool caseSensitive) const = 0;
	virtual int CompareTo(const cIGZString &other, bool caseSensitive) const = 0;
	virtual int CompareTo(const char *other, uint32_t otherLen, bool caseSensitive) const = 0;
	virtual cIGZString &operator=(const cIGZString &other) = 0;
	virtual void Copy(const cIGZString &src) = 0;
	virtual void Resize(uint32_t newLength) = 0;
	virtual cIGZString &Append(const char *src, uint32_t srcLen) = 0;
	virtual cIGZString &Append(const cIGZString &src) = 0;
	virtual cIGZString &Insert(uint32_t position, const char *src, uint32_t srcLen) = 0;
	virtual cIGZString &Insert(uint32_t position, const cIGZString &src) = 0;
	virtual cIGZString &Replace(uint32_t position, const char *src, uint32_t srcLen) = 0;
	virtual cIGZString &Replace(uint32_t position, const cIGZString &src) = 0;
	virtual cIGZString &Erase(uint32_t position, uint32_t length) = 0;
	virtual uint32_t Find(const char *needle, uint32_t position, bool caseSensitive) const = 0;
	virtual uint32_t Find(const cIGZString &needle, uint32_t position, bool caseSensitive) const = 0;
	virtual uint32_t RFind(const char *needle, uint32_t position, bool caseSensitive) const = 0;
	virtual uint32_t RFind(const cIGZString &needle, uint32_t position, bool caseSensitive) const = 0;
	virtual void Sprintf(const char *format, ...) = 0;
};


class cRZString : public cIGZString, public std::string
{
public:
	cRZString() : refCount(0) {}
	cRZString(const std::string &src) : std::string(src), refCount(0) {}
	cRZString &operator=(const cRZString &src) { std::string::operator=(src); return *this; }
	virtual ~cRZString() {}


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

// localized string: a cRZString plus a three-word key (ctor 0x00603580)
class cSLString : public cRZString
{
public:
	cSLString(uint32_t group, uint32_t instance, bool load);   // 0x00603580
	int32_t keyA, keyB, keyC;
};

struct cISC4App
{
	virtual void vfn_0x0(); virtual void vfn_0x4(); virtual void vfn_0x8(); virtual void vfn_0xc();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
	virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
	virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
	virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
	virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
	virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78(); virtual void vfn_0x7c();
	virtual void vfn_0x80(); virtual void vfn_0x84(); virtual void vfn_0x88(); virtual void vfn_0x8c();
	virtual void vfn_0x90(); virtual void vfn_0x94(); virtual void vfn_0x98(); virtual void vfn_0x9c();
	virtual void vfn_0xa0(); virtual void vfn_0xa4(); virtual void vfn_0xa8(); virtual void vfn_0xac();
	virtual void vfn_0xb0(); virtual void vfn_0xb4(); virtual void vfn_0xb8(); virtual void vfn_0xbc();
	virtual void vfn_0xc0(); virtual void vfn_0xc4(); virtual void vfn_0xc8(); virtual void vfn_0xcc();
	virtual void vfn_0xd0();
	virtual bool GetDataDirectory(cIGZString &out, int which);   // +0xd4
};
extern cISC4App *gApp;   // 0x00B43C94

// Region and mayor by the folders of the two playlists; the integrated 0x004F35F0 has these two arrays named the other way round.
struct cAudioPreferences
{
	char pad_0x0[0x2c];
	uint8_t mayorSongs[0x1e];    // +0x2c, one flag for each song
	uint8_t regionSongs[0x1e];   // +0x4a
};
extern cAudioPreferences *gAudioPreferences;   // 0x00B43CD8

struct cSongEntry
{
	uint32_t property;
	uint32_t titleID;   // +0x4
	uint32_t field_0x8, field_0xc;
};
extern std::vector<cSongEntry> gRegionSongs;   // 0x00B21A90, in playlist 0
extern std::vector<cSongEntry> gMayorSongs;    // 0x00B21AC0, in playlist 1
extern cRZString gRadioStationsFolder;         // 0x00B21A48, "Radio\Stations\"
extern cRZString gRegionMusicFolder;           // 0x00B21A5C, "Region\Music\"
extern cRZString gMayorMusicFolder;            // 0x00B21A70, "Mayor\Music\"

class cSC4AudioPreferencesWinProc
{
public:
	bool IsSongEnabled(const cIGZString *song);
};

// Whether the song file is switched on in the audio preferences: compares its path with those of the region songs,
// then with those of the mayor songs. A song in neither list counts as switched on.
// codegen-only: the first loop is a guarded do-while, the second a while; known only from the bytes.
#pragma code_seg(".text$004F2D70")
bool cSC4AudioPreferencesWinProc::IsSongEnabled(const cIGZString *song)
{
	bool enabled = true;
	bool found = false;
	cRZString path;
	cRZString dir;
	gApp->GetDataDirectory(dir, -1);
	{
		uint8_t *flags = gAudioPreferences->regionSongs;
		cSongEntry *end = gRegionSongs.end();
		cRZString base(dir + gRadioStationsFolder + gRegionMusicFolder);
		int i = 0;
		cSongEntry *first = gRegionSongs.begin();
		if (first != end)
		{
			cSongEntry *it = first;
			do
			{
				path = base + cSLString(0x8a635d24, it->titleID, true);
				if (song->IsEqual(&path, false))
				{
					enabled = flags[i] != 0;
					found = true;
				}
				++it;
				++i;
			} while (it != end);
		}
	}
	if (!found)
	{
		uint8_t *flags = gAudioPreferences->mayorSongs;
		int i = 0;
		cRZString base(dir + gRadioStationsFolder + gMayorMusicFolder);
		cSongEntry *it = gMayorSongs.begin();
		cSongEntry *end = gMayorSongs.end();
		while (it != end)
		{
			path = base + cSLString(0x8a635d24, it->titleID, true);
			if (song->IsEqual(&path, false))
				enabled = flags[i] != 0;
			++it;
			++i;
		}
	}
	return enabled;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
// improves: 004F2D70
