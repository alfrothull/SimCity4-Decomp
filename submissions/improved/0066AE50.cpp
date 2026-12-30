// codegen-only: the cRZString bodies marked below are visible so that cl knows these strings do not escape
// (the original drops their destructor vtable stores).
#include <string>
#include "gzcom.h"

class cIGZString : public cIGZUnknown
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
	cRZString() : refCount(0) {}   // 0x00578390, codegen-only: visible body
	// (with its default arguments, also the copy constructor)
	cRZString(const cRZString &src, uint32_t position = 0, uint32_t count = (uint32_t)-1);
	cRZString(const char *src) : std::string(src), refCount(0) {}
	cRZString(const std::string &src) : std::string(src), refCount(0) {}   // 0x00408B90, codegen-only: visible body
	cRZString &operator=(const cRZString &src) { std::string::operator=(src); return *this; }
	virtual ~cRZString() {}

	cRZString *Assign(const cRZString &src) { std::string::operator=(src); return this; }   // 0x00424380 (out-of-line operator=)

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

struct sResourceKey { uint32_t type, group, instance; };

class cISCResource { public: virtual void vfn_0x00(); virtual uint32_t AddRef(); virtual uint32_t Release(); };
class cIGZPersistDBSegmentMultiPackedFiles   // the 0x856c8cf7 interface of a segment
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj); virtual uint32_t AddRef(); virtual uint32_t Release();
	virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40();
	virtual bool GetRecordPath(const sResourceKey &key, cRZString &path);   // +0x44, our name
};
class cIGZPersistDBSegment
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj); virtual uint32_t AddRef(); virtual uint32_t Release();
	virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24();
	virtual void GetPath(cRZString &path);                                  // +0x28
};
class cIGZPersistResourceManager
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08();
	virtual bool GetResource(const sResourceKey &key, uint32_t riid, cISCResource **resource, uint32_t, cIGZUnknown *);   // +0x0c
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
	virtual bool Save(const sResourceKey &key, cIGZPersistDBSegment *segment);   // +0x30
	virtual void vfn_0x34();
	virtual bool TestForKey(const sResourceKey &key);                           // +0x38
	virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c(); virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c(); virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78();
	// cl puts overloads into the vtable in reverse order
	virtual bool FindDBSegment(const sResourceKey &key, cIGZPersistDBSegment **segment);   // +0x80
	virtual bool FindDBSegment(uint32_t segmentId, cIGZPersistDBSegment **segment);        // +0x7c
};
extern cIGZPersistResourceManager *gResourceManager;                                 // 0xB43CA8
class cIParentWindow
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c(); virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c(); virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78(); virtual void vfn_0x7c(); virtual void vfn_0x80(); virtual void vfn_0x84(); virtual void vfn_0x88(); virtual void vfn_0x8c(); virtual void vfn_0x90(); virtual void vfn_0x94(); virtual void vfn_0x98(); virtual void vfn_0x9c(); virtual void vfn_0xa0(); virtual void vfn_0xa4(); virtual void vfn_0xa8(); virtual void vfn_0xac();
	virtual void ShowMessage(const cRZString &text, const cRZString &title, int, int, int);   // +0xb0
};
class cISCExemplarCache  // the 0x2533df21 service
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08();
	virtual void vfn_0x0c(cISCResource *resource, int);                     // +0x0c
	virtual void vfn_0x10();
	virtual void vfn_0x14(cISCResource *resource);                          // +0x14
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
	virtual void SetExtra(void *object);                                     // +0x90
};
class cIGZMessageServer2 { public: virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual bool MessagePost(cIGZMessage2Standard *message, bool); };   // +0x10
class cIComLibrary { public: virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual bool CreateInstance(uint32_t clsid, uint32_t riid, void **ppvObj); };
class cIFramework { public: virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual bool GetSystemService(uint32_t clsid, uint32_t riid, void **ppvObj); };   // +0x14
cIComLibrary *__cdecl GZCOM();
cIFramework *__cdecl RZGetFramework();       // 0x008793EC

template <class T, uint32_t clsid, uint32_t riid> class cServicePtr
{
public:
	cServicePtr() : service(0)
	{
		cIFramework *framework = RZGetFramework();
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
static __declspec(noinline) void SendResourceMessage(uint32_t type, uint32_t group, uint32_t instance, cISCResource *resource)
{
	cIGZMessage2Standard *message;
	if (GZCOM()->CreateInstance(0x46df45e7, 0x65297976, (void **)&message))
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
	cIParentWindow *parentWindow;    // +0x04
	char pad_0x08[0xe0];
	uint32_t resourceClass;          // +0xe8
	char pad_0xec[4];
	sResourceKey key;                // +0xf0
	char pad_0xfc[1];
	bool modified;                   // +0xfd
	uint32_t GetGroup() const { return key.group; }   // codegen-only: read through a member function; known only from the bytes
	void saveResource();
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
			cIGZPersistDBSegmentMultiPackedFiles *files = 0;
			if (segment->QueryInterface(0x856c8cf7, (void **)&files))
			{
				cRZString recordPath;
				if (files->GetRecordPath(key, recordPath))
				{
					files->Release();   // only here: the binary does not release it if GetRecordPath fails
					cRZString path;
					segment->GetPath(path);
					cRZString fullPath;
					fullPath.Assign(path + recordPath);   // not used; the binary builds it as well
				}
			}
			{
				cRZString text;
				text.Sprintf("Save failed. You may need to open the file (%08x) for edit in Perforce", key.instance);
				parentWindow->ShowMessage(text, cRZString("Unable to Save"), 0, 1, 0);
			}
		}
		if (saved)
			modified = false;
		segment->Release();
	}
	cExemplarCachePtr cache;
	if (resourceClass == 0x5342861)
	{
		cISCResource *resource;
		if (manager->GetResource(key, 0x452160fb, &resource, 0, 0))
		{
			cache->vfn_0x14(resource);
			SendResourceMessage(0x853d11f1, key.group, key.instance, resource);
			resource->Release();
		}
	}
	else
	{
		cISCResource *resource;
		if (manager->GetResource(key, 0xa52160f5, &resource, 0, 0))
		{
			cache->vfn_0x0c(resource, 1);
			SendResourceMessage(0xc53d10aa, key.group, key.instance, resource);
			resource->Release();
		}
	}
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
// improves: 0066AE50
