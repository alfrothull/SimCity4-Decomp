#include <string>
#include "gzcom.h"
#include "cRZString.h"
#include "cIGZCOM.h"
#include "cIGZLanguageManager.h"
#include "cIGZPersistDBSegment.h"
#include "cIGZPersistResourceManager.h"

uint32_t RZHexToULong_00456BA0(const char *s);   // 0x0090FCEF

cIGZCOM *RZGetCOM_00456BA0();   // 0x0090DDF1

cIGZLanguageManager *RZGetLanguageManager_00456BA0();   // 0x00913D7A

class cIGZPersistDBSegmentMultiPackedFiles_00456BA0
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void vfn_0x0c_00456BA0(); virtual void vfn_0x10_00456BA0(); virtual void vfn_0x14_00456BA0(); virtual void vfn_0x18_00456BA0();
	virtual void vfn_0x1c_00456BA0(); virtual void vfn_0x20_00456BA0(); virtual void vfn_0x24_00456BA0(); virtual void vfn_0x28_00456BA0();
	virtual void vfn_0x2c_00456BA0(); virtual void vfn_0x30_00456BA0(); virtual void vfn_0x34_00456BA0(); virtual void vfn_0x38_00456BA0();
	virtual void ConsiderSubdirectories(bool a, bool b);   // +0x3c
};

class cIGZFrameWork_00456BA0
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void vfn_0x0c_00456BA0(); virtual void vfn_0x10_00456BA0();
	virtual bool GetSystemService(uint32_t clsid, uint32_t iid, void **ppvObj);   // +0x14
};
cIGZFrameWork_00456BA0 *RZGetFrameWork_00456BA0();   // 0x008793EC

class cRZAutoRefCountRM_00456BA0
{
public:
	cRZAutoRefCountRM_00456BA0() : p(0) {}
	~cRZAutoRefCountRM_00456BA0();   // 0x004495C0
	cIGZPersistResourceManager *operator->() const { return p; }
	cIGZPersistResourceManager *p;
};

class cRZDirectory_00456BA0
{
public:
	cRZDirectory_00456BA0(const cRZString &path, bool readDirEntriesImmediately, bool includeCurrentDotDir, bool includeParentDotDir);   // 0x0091BD31
	~cRZDirectory_00456BA0();   // 0x0091B2F7
	void Refresh();    // 0x009D7E63
	static bool DoesDirectoryExist(const cRZString &path);   // 0x0091B6CA
	char pad_0x0[0x34];
};
bool RZDoesFileExist_00456BA0(const cRZString &path);   // 0x00919E96

class cSC4App_00456BA0
{
public:
	char pad_0x0[0xa0];
	cRZString dataDirectory;     // +0xa0
	cRZString cdDataDirectory;   // +0xb4
};

#pragma code_seg(".text$00456BA0")
void LoadPluginSegment_00456BA0(cIGZString *segmentId, cIGZString *spec, cSC4App_00456BA0 *app)
{
	bool loaded = false;
	uint32_t id = RZHexToULong_00456BA0(segmentId->ToChar());
	cRZString path(spec->Data(), spec->Strlen());
	cRZString clsidText_00456BA0(path.SplitToken(";"));
	cRZString primary_00456BA0(path);
	cRZString secondary_00456BA0(path);
	uint32_t clsid = RZHexToULong_00456BA0(clsidText_00456BA0.c_str());
	cIGZPersistDBSegment *segment;
	cIGZCOM *com = RZGetCOM_00456BA0();
	bool isDirectory = false;
	bool isFile = false;
	if (com->GetClassObject(clsid, 0x656b8f0c, (void **)&segment))
	{
		if (segment->Init())
		{
			segment->SetSegmentID(id);
			cIGZPersistDBSegmentMultiPackedFiles_00456BA0 *multi;
			if (segment->QueryInterface(0x856c8cf7, (void **)&multi))
			{
				isDirectory = true;
				multi->ConsiderSubdirectories(true, true);
				multi->Release();
			}
			cIGZPersistDBSegment *single;
			if (segment->QueryInterface(0xe90f85f3, (void **)&single))
			{
				isFile = true;
				single->Release();
			}
			cIGZPersistDBSegment *other;
			if (segment->QueryInterface(0x286d4a6a, (void **)&other))
			{
				other->Release();
			}
			if (path.find("%DataDirectory%") < path.size())
			{
				cRZString head_00456BA0(path.SplitToken("%DataDirectory%"), 0);
				cRZString tail(path, 0);
				primary_00456BA0 = head_00456BA0;
				primary_00456BA0.append(app->dataDirectory);
				primary_00456BA0.append(tail);
				secondary_00456BA0 = head_00456BA0;
				secondary_00456BA0.append(app->cdDataDirectory);
				secondary_00456BA0.append(tail);
			}
			if (path.find("%Language%") < path.size())
			{
				cRZString language("English");
				RZGetLanguageManager_00456BA0()->GetLanguageDirectoryName(language, 0);
				cRZString head1_00456BA0(primary_00456BA0.SplitToken("%Language%"), 0);
				primary_00456BA0 = head1_00456BA0 + language + primary_00456BA0;
				cRZString head2_00456BA0(secondary_00456BA0.SplitToken("%Language%"), 0);
				secondary_00456BA0 = head2_00456BA0 + language + secondary_00456BA0;
			}
			bool exists;
			if (isDirectory)
				exists = cRZDirectory_00456BA0::DoesDirectoryExist(primary_00456BA0);
			else
				exists = RZDoesFileExist_00456BA0(primary_00456BA0);
			if (exists)
				path = primary_00456BA0;
			else
				path = secondary_00456BA0;
			if (segment->SetPath(path))
			{
				cRZAutoRefCountRM_00456BA0 resourceManager;
				cIGZFrameWork_00456BA0 *framework = RZGetFrameWork_00456BA0();
				if (framework)
					framework->GetSystemService(0x56b906e, 0x656b8efc, (void **)&resourceManager.p);
				if (segment->Open(true, false))
				{
					resourceManager->RegisterDBSegment(*segment);
					loaded = true;
				}
				else if (isDirectory || isFile)
				{
					cRZDirectory_00456BA0 directory(path, false, false, false);
					directory.Refresh();
				}
			}
			if (!loaded)
			{
				if (segment->IsOpen())
					segment->Close();
				segment->Shutdown();
			}
		}
		segment->Release();
		segment = 0;
	}
}
#pragma code_seg()

// submitted: ploppable-llama; model claude-opus-5-5
