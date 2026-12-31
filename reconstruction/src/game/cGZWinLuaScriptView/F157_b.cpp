#include <string.h>
#include <string>
#include "cRZString.h"
#include "cIGZWinGrid.h"

template <int N> struct Idx {};
template <int N> struct Fill : Fill<N - 1> { virtual void f(Idx<N>) = 0; };
template <> struct Fill<0> {};
#include <new>
struct cIName { virtual void v0(); };
struct cTEStrP
{
	char *b, *e, *c;
	void resize(uint32_t n, char ch);   // 0x00442E90
};
struct cRZFileLocal
{
	char body[0x80];
	cRZFileLocal(const cIName *path);   // 0x00918C00
	~cRZFileLocal();                    // 0x00918C70
	bool Open(uint32_t access, uint32_t create, uint32_t share);   // 0x00919B00
	int32_t Length();                   // 0x009186F5
	bool Read(void *data, uint32_t n);   // 0x00918382
	bool Close();                        // 0x009188A5
};
struct cStrBuf { void *vt; cTEStrP s; };

#pragma code_seg(".text$008B19D0")
static __declspec(noinline) bool ReadFile8B19D0(const cIName *path, cStrBuf *out, uint32_t maxlen)
{
	bool ok = false;
	cRZFileLocal f(path);
	if (f.Open(1, 2, 1))
	{
		uint32_t len = f.Length();
		const uint32_t &m = len < maxlen ? len : maxlen;
		uint32_t n = m;
		out->s.resize(n, 0);
		ok = f.Read(out->s.b, n);
		f.Close();
	}
	if (!ok)
	{
		if (out->s.b != out->s.e)
		{
			*out->s.b = 0;
			out->s.e = out->s.b;
		}
	}
	return ok;
}
struct cHost8B1A80 : Fill<6> { virtual int Handle(const cRZString *o, cIGZString *src, int extra) = 0; int RunScriptFile(cIGZString *src, int extra); };
#pragma code_seg(".text$008B1A80")
int cHost8B1A80::RunScriptFile(cIGZString *src, int extra)
{
	int r = 0;
	cRZString out;
	bool ok;
	{
		uint32_t n = src->Strlen();
		const char *d = src->Data();
		cRZString path(d, n);
		ok = ReadFile8B19D0((const cIName *)&path, (cStrBuf *)&out, 1000000);
	}
	if (ok)
		r = Handle(&out, src, extra);
	return r;
}
#pragma code_seg()

// --- cGZWinLuaScriptView::CreateScriptView (0x008B45C0): reads a script file and opens a view for it: a grid, a folder and an entry in the list
#include <list>
#include "cRZAutoRefCount.h"
struct ScriptViewInfo_008B45C0                               // sScriptSource in the file of 0x008B4720
{
	ScriptViewInfo_008B45C0();                               // 0x008B0600
	ScriptViewInfo_008B45C0(const ScriptViewInfo_008B45C0 &other);     // 0x008B1840
	~ScriptViewInfo_008B45C0();                              // 0x008B0CD0
	cRZString name;                                // +0x00
	cRZString title;                               // +0x14
	cRZString script;                              // +0x28
	cRZAutoRefCount<cIGZWinGrid> grid;       // +0x3c
	int field_0x40;
};
class cIGZWinFolders_008B45C0 : public cIGZUnknown      // iid 0xa13351b8
{
public:
	virtual void AsIGZWin() = 0;
	virtual bool AddFolder(const cIGZString &name, uint32_t id) = 0;   // +0x10
	virtual void SetSelectedFolder(const cIGZString &name) = 0;
	virtual void SetSelectedFolder(uint32_t id) = 0;
	virtual void DeleteAllFolders() = 0;
	virtual void GetSelectedFolderName(cIGZString &name) = 0;
	virtual void GetSelectedFolderID(uint32_t &id) = 0;
	virtual void SetFont(void *font) = 0;
	virtual void SetOutlineBmp(void *bitmap) = 0;
	virtual void RecalcTabs() = 0;
	virtual void GetCount(uint32_t &count) = 0;                        // +0x34
};
void SanitizeScriptName_008B45C0(cRZString *name);           // 0x008B28B0

class cGZWinLuaScriptView_008B45C0
{
public:
	ScriptViewInfo_008B45C0 *CreateScriptView(cRZString *path);
	void CreateAndSetupGrid(void **grid, cRZString *script);   // 0x008B2E70
private:
	char pad_0x000[0x130];
	cIGZWinFolders_008B45C0 *mFolders;                 // +0x130
	char pad_0x134[0x150 - 0x134];
	std::list<ScriptViewInfo_008B45C0> mScriptViews;             // +0x150
};

#pragma code_seg(".text$008B45C0")
ScriptViewInfo_008B45C0 *cGZWinLuaScriptView_008B45C0::CreateScriptView(cRZString *path)
{
	ScriptViewInfo_008B45C0 source;
	source.name = *path;
	bool loaded = false;
	if (source.name != "=[C]")
		loaded = ReadFile8B19D0((const cIName *)&source.name, (cStrBuf *)&source.script, 1000000);
	if (loaded)
	{
		source.title = source.name;
		SanitizeScriptName_008B45C0(&source.title);
		CreateAndSetupGrid(source.grid.AsPPVoid(), &source.script);
		uint32_t folderCount = 0;
		mFolders->GetCount(folderCount);
		mFolders->AddFolder(source.title, folderCount);
		mScriptViews.push_back(source);
		return &mScriptViews.back();
	}
	return 0;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
