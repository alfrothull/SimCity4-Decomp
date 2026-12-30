// cSCExemplarResourceView::saveResource (vtable slot +0x264): saves the shown exemplar or cohort to its database segment, or
// says that it could not; then updates the exemplar cache and posts a message about the resource. Some names are inferred.
#include "gzcom.h"
#include "cIGZWinMgr.h"
#include "cRZString.h"

struct cGZPersistResourceKey { uint32_t type, group, instance; };

class cIGZPersistDBSegmentDirectoryFiles   // 0x856c8cf7: a segment that serves the files of a directory
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj); virtual uint32_t AddRef(); virtual uint32_t Release();
	virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40();
	virtual bool GetFileNameFromKey(const cGZPersistResourceKey &key, cRZString &name);   // +0x44
};
class cIGZPersistDBSegment
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj); virtual uint32_t AddRef(); virtual uint32_t Release();
	virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24();
	virtual void GetPath(cRZString &path);   // +0x28
};
class cIGZPersistResourceManager
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08();
	virtual bool GetResource(const cGZPersistResourceKey &key, uint32_t riid, void **object, uint32_t, cIGZUnknown *);   // +0x0c
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
	virtual bool Save(const cGZPersistResourceKey &key, cIGZPersistDBSegment *segment);   // +0x30
	virtual void vfn_0x34();
	virtual bool TestForKey(const cGZPersistResourceKey &key);   // +0x38
	virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c(); virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c(); virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78();
	// cl puts overloads into the vtable in reverse order
	virtual bool FindDBSegment(const cGZPersistResourceKey &key, cIGZPersistDBSegment **segment);   // +0x80
	virtual bool FindDBSegment(uint32_t segmentId, cIGZPersistDBSegment **segment);   // +0x7c
};
extern cIGZPersistResourceManager *gResourceManager;   // 0xB43CA8
class cISCExemplarCache  // the 0x2533df21 service
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08();
	virtual void vfn_0x0c(cIGZUnknown *resource, int);                     // +0x0c
	virtual void vfn_0x10();
	virtual void vfn_0x14(cIGZUnknown *resource);                          // +0x14
};

class cIGZMessage2Standard
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj); virtual uint32_t AddRef(); virtual uint32_t Release();
	virtual void vfn_0x0c(); virtual void vfn_0x10();
	virtual void SetType(uint32_t type);                                    // +0x14
	virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
	virtual void SetData1(uint32_t data);                                   // +0x2c
	virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
	virtual void SetData2(uint32_t data);                                   // +0x40
	virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c(); virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c(); virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78(); virtual void vfn_0x7c(); virtual void vfn_0x80(); virtual void vfn_0x84(); virtual void vfn_0x88(); virtual void vfn_0x8c();
	virtual void SetExtra(void *object);                                 // +0x90, cIGZSerializable * in the program
};
class cIGZMessageServer2 { public: virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual bool MessagePost(cIGZMessage2Standard *message, bool pushFront); };   // +0x10
class cIGZCOM { public: virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual bool GetClassObject(uint32_t clsid, uint32_t riid, void **ppvObj); };
class cIGZFramework { public: virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual bool GetSystemService(uint32_t clsid, uint32_t riid, void **ppvObj); };   // +0x14
cIGZCOM *__cdecl GZCOM();                       // 0x0090DDF1
cIGZFramework *__cdecl RZGetFramework();       // 0x008793EC

template <class T, uint32_t clsid, uint32_t riid> class cServicePtr
{
public:
	cServicePtr() : service(0)
	{
		cIGZFramework *framework = RZGetFramework();
		if (framework)
			framework->GetSystemService(clsid, riid, (void **)&service);
	}
	~cServicePtr();
	T *operator->() const { return service; }
private:
	T *service;
};
typedef cServicePtr<cIGZMessageServer2, 0x4fa845b, 0x652294c7> cMessageServerPtr;
typedef cServicePtr<cISCExemplarCache, 0x2533df21, 0xa52ea0c8> cExemplarCachePtr;   // dtor 0x006627C0

#pragma code_seg(".text$00669470")
static __declspec(noinline) void SendResourceMessage(uint32_t type, uint32_t group, uint32_t instance, cIGZUnknown *resource)
{
	cIGZMessage2Standard *message;
	if (GZCOM()->GetClassObject(0x46df45e7, 0x65297976, (void **)&message))
	{
		cMessageServerPtr server;
		message->SetType(type);
		message->SetData1(group);
		message->SetData2(instance);
		if (resource)
			message->SetExtra(resource);
		server->MessagePost(message, false);
		message->Release();
	}
}
#pragma code_seg()

class cSCExemplarResourceView
{
public:
	void *vtable;                    // TODO(layout): only the members used here are named
	cIGZWinMgr *winMgr;              // +0x04
	char pad_0x08[0xe0];
	uint32_t resourceType;           // +0xe8
	char pad_0xec[4];
	cGZPersistResourceKey key;       // +0xf0
	char pad_0xfc[1];
	bool modified;                   // +0xfd
	uint32_t GetGroup() const { return key.group; }   // codegen-only: read through a member function; known only from the bytes
	void saveResource();             // virtual in the program
};
#pragma code_seg(".text$0066AE50")
void cSCExemplarResourceView::saveResource()
{
	cIGZPersistResourceManager *manager = gResourceManager;
	if (!manager->TestForKey(key))
		return;
	cIGZPersistDBSegment *segment;
	if (manager->FindDBSegment(key, &segment) || manager->FindDBSegment(GetGroup(), &segment))
	{
		bool saved = manager->Save(key, segment);
		if (!saved)
		{
			cIGZPersistDBSegmentDirectoryFiles *files = 0;
			if (segment->QueryInterface(0x856c8cf7, (void **)&files))
			{
				cRZString fileName;
				if (files->GetFileNameFromKey(key, fileName))
				{
					files->Release();   // only here: the binary does not release it if GetFileNameFromKey fails
					cRZString path;
					segment->GetPath(path);
					cRZString fullPath;
					fullPath = path + fileName;   // not used; the binary builds it as well
				}
			}
		}
		// codegen-only: a second test of the result, not one if/else; known only from the bytes
		if (saved)
		{
			modified = false;
		}
		else
		{
			cRZString text;
			text.Sprintf("Save failed. You may need to open the file (%08x) for edit in Perforce", key.instance);
			winMgr->GZMsgBox(text, cRZString("Unable to Save"), 0, true, 0);
		}
		segment->Release();
	}
	cExemplarCachePtr cache;
	if (resourceType == 0x5342861)
	{
		cIGZUnknown *resource;
		if (manager->GetResource(key, 0x452160fb, (void **)&resource, 0, 0))
		{
			cache->vfn_0x14(resource);
			SendResourceMessage(0x853d11f1, key.group, key.instance, resource);
			resource->Release();
		}
	}
	else
	{
		cIGZUnknown *resource;
		if (manager->GetResource(key, 0xa52160f5, (void **)&resource, 0, 0))
		{
			cache->vfn_0x0c(resource, 1);
			SendResourceMessage(0xc53d10aa, key.group, key.instance, resource);
			resource->Release();
		}
	}
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
