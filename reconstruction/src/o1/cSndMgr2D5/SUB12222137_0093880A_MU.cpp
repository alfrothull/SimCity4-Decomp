// flags: o1
// Sound manager: the track list (0x0093880A). Class and method names are inferred.
#include <windows.h>
#include <list>
#include <vector>
#include "gzcom.h"
#include "cGZPersistResourceKey.h"
#include "cRZFile.h"
#include "cRZAutoRefCount.h"

// Smart pointer that releases a GZCOM interface when it goes out of scope (cRZAutoRefCount.h plus the copy
// constructor, which stays out of line at 0x00966956).
// codegen-only: the copy constructor's body is visible (written from the code at 0x00966956, not byte-verified); only
// declared it gives 0.244.

class cISndTrack_0093880A : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_0093880A() = 0;
	virtual void vfn_0x10_0093880A() = 0;
	virtual void vfn_0x14_0093880A() = 0;
	virtual void GetName(cIGZString &name) = 0;   // +0x18
};

// (the manager's main interface; 0x1C bytes)
class cISndTrackLoader_0093880A : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_0093880A() = 0;
	virtual void vfn_0x10_0093880A() = 0;
	virtual void vfn_0x14_0093880A() = 0;
	virtual void vfn_0x18_0093880A() = 0;
	virtual void vfn_0x1c_0093880A() = 0;
	virtual void vfn_0x20_0093880A() = 0;
	virtual void vfn_0x24_0093880A() = 0;
	virtual void vfn_0x28_0093880A() = 0;
	virtual void vfn_0x2c_0093880A() = 0;
	virtual void vfn_0x30_0093880A() = 0;
	virtual bool FindTrackKey_0093880A(const cRZString &name, cGZPersistResourceKey &key) = 0;   // +0x34
	virtual bool LoadTrack_0093880A(const cGZPersistResourceKey &key) = 0;                       // +0x38
	virtual bool LoadTrackFile_0093880A(cIGZFile &file) = 0;                                     // +0x3C
	uint8_t pad_0x04[0x18];
};

class cISndTrackList_0093880A
{
public:
	virtual bool FindOrLoadTrack(const cIGZString &name) = 0;
};

class cSndTrackManager_0093880A : public cISndTrackLoader_0093880A, public cISndTrackList_0093880A
{
public:
	virtual bool FindOrLoadTrack(const cIGZString &name);

	uint8_t pad_0x20[0x5C];
	std::list<cRZAutoRefCount<cISndTrack_0093880A> > tracks;   // +0x7C
};

// (true if the track was loaded now, false if it is already in the list or cannot be loaded)
#pragma code_seg(".text$0093880A")
bool cSndTrackManager_0093880A::FindOrLoadTrack(const cIGZString &name)
{
	cRZString wantedName_0093880A(name);
	cRZString trackName;
	std::list<cRZAutoRefCount<cISndTrack_0093880A> >::iterator end = tracks.end();
	for (std::list<cRZAutoRefCount<cISndTrack_0093880A> >::iterator it = tracks.begin(); it != end; ++it)
	{
		cRZAutoRefCount<cISndTrack_0093880A> track(*it);
		track->GetName(trackName);
		if (trackName == wantedName_0093880A)
			return false;
	}
	cGZPersistResourceKey key;
	if (FindTrackKey_0093880A(wantedName_0093880A, key) && LoadTrack_0093880A(key))
		return true;
	cRZFile file(wantedName_0093880A);
	if (!file.Open(1, 2, 1))
		return false;
	bool loaded = LoadTrackFile_0093880A(file);
	file.Close();
	return loaded;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
