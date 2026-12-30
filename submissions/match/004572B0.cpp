#include <list>
#include <string>
#include "cRZAutoRefCount.h"
#include "gzcom.h"
// codegen-only: bodiless trait as in 00643580: the game's string range constructor (0x00408420) copies char by char,
// not with memmove as this STLport configuration does.
namespace _STL { template <> struct _OKToMemCpy<char, char> { typedef __false_type _Type; static _Type _Ret() { return _Type(); } }; }
// cSC4App: mounts the *.dat files of the two data directories, the SKU directory, and for the plug-in and the user plug-in
// directory first every database file with another extension, then the directory itself; then names the class of each
// resource type (class from 00456BA0 and the cISC4App vtable 00A86AF0; the function name is inferred).

// (game-code lineage: the interface's base has no vtable store either)
class __declspec(novtable) cIGZUnknownNV { public: virtual bool QueryInterface(uint32_t riid, void **ppvObj) = 0; virtual uint32_t AddRef() = 0; virtual uint32_t Release() = 0; };
class __declspec(novtable) cIGZString : public cIGZUnknownNV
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
	// (with its default arguments, also the copy constructor)
	cRZString(const cRZString &src, uint32_t position = 0, uint32_t count = (uint32_t)-1) : std::string(src, position, count), refCount(0) {}
	cRZString(const char *src) : std::string(src), refCount(0) {}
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

#define SLOT(n) virtual void vfn_##n();
#define SLOT4(n) SLOT(n##0) SLOT(n##4) SLOT(n##8) SLOT(n##c)

class cIGZCOM
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool GetClassObject(uint32_t clsid, uint32_t iid, void **ppvObj);
};
cIGZCOM *RZGetCOM();   // 0x0090DDF1

class cIGZFrameWork
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	SLOT(0x0c) SLOT(0x10)
	virtual bool GetSystemService(uint32_t clsid, uint32_t iid, void **ppvObj);   // +0x14
};
cIGZFrameWork *RZGetFrameWork();   // 0x008793EC

template <class T, uint32_t kServiceID, uint32_t kInterfaceID> class cRZSysServPtr
{
public:
	cRZSysServPtr() : p(0)
	{
		cIGZFrameWork *frameWork = RZGetFrameWork();
		if (frameWork)
			frameWork->GetSystemService(kServiceID, kInterfaceID, (void **)&p);
	}
	~cRZSysServPtr();   // 0x004495C0, 0x00456A60
	T *Get() const { return p; }
	T *operator->() const { return Get(); }
	T *p;
};

class cIGZPersistResourceFactory;
class cIGZPersistDBSegment
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	SLOT(0x0c)
	virtual bool Init();                            // +0x10
	virtual bool Shutdown();                        // +0x14
	virtual bool Open(bool read, bool write);       // +0x18
	SLOT(0x1c) SLOT(0x20) SLOT(0x24) SLOT(0x28)
	virtual bool SetPath(const cIGZString &path);   // +0x2c
};
class cIGZPersistResourceManager
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	SLOT(0x0c) SLOT4(0x1) SLOT4(0x2) SLOT4(0x3) SLOT(0x40) SLOT(0x44) SLOT(0x48)
	// +0x4c, without a factory the manager asks the class for one (GZPersistResourceManager2.cpp)
	virtual bool RegisterObjectFactory(uint32_t classID, uint32_t resourceType, cIGZPersistResourceFactory *factory);
	SLOT4(0x5) SLOT(0x60) SLOT(0x64)
	virtual bool RegisterDBSegment(cIGZPersistDBSegment *segment);   // +0x68
	SLOT(0x6c) SLOT4(0x7) SLOT(0x80)
	virtual uint32_t GetSegmentCount();                            // +0x84
};
class cSC4App;
typedef void (*tSegmentCallback)(cIGZString *segmentId, cIGZString *spec, cSC4App *app);
class cIGZRegistry : public cIGZUnknownNV
{
public:
	SLOT(0x0c) SLOT(0x10) SLOT(0x14) SLOT(0x18)
	virtual void EnumCategory(const char *key, tSegmentCallback callback, cSC4App *context);   // +0x1c
};
typedef cRZSysServPtr<cIGZRegistry, 0x25076b9e, 0xa237613c> cRegistryPtr;
typedef cRZSysServPtr<cIGZPersistResourceManager, 0x56b906e, 0x656b8efc> cResourceManagerPtr;

class cRZDirectory
{
public:
	cRZDirectory(const cRZString &path, bool readDirEntriesImmediately, bool includeCurrentDotDir, bool includeParentDotDir);   // 0x0091BD31
	~cRZDirectory();                                                                                 // 0x0091B2F7
	bool ChangeDirectory(const cRZString &path, bool readDirEntriesImmediately);                     // 0x0091BCAD
	void SetNewDirectoryEntryFilter(const cRZString &filter, bool readDirEntriesImmediately);        // 0x0091BCD7
	bool ReadDirectoryFileEntriesIntoStringList(std::list<cRZString> &names);                                                 // 0x0091B9C7
	bool Enumerate(const cRZString &path, std::list<cRZString> &names, bool includeSubdirectories);  // 0x0091BD88
	static bool DoesDirectoryExist(const cRZString &path);                                           // 0x0091B6CA
	static bool MakeDirectoryTree(const cRZString &path);                                            // 0x0091B738
	char pad_0x00[0x34];
};
bool RZGetFileExtension(const cIGZString &path, cIGZString &extension);       // 0x00918417
uint32_t FindFileStartingOffset(const cIGZString &path, bool create);         // 0x009728D5

class cISC4App
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	SLOT(0x0c) SLOT4(0x1) SLOT4(0x2) SLOT4(0x3) SLOT4(0x4) SLOT(0x50)
	virtual bool GetDebugFunctionalityEnabled();                    // +0x54
	SLOT(0x58) SLOT(0x5c) SLOT4(0x6) SLOT4(0x7) SLOT4(0x8) SLOT4(0x9) SLOT4(0xa) SLOT4(0xb) SLOT4(0xc) SLOT(0xd0)
	virtual void GetDataDirectory(cIGZString &path, int index);   // +0xd4
	SLOT(0xd8)
	virtual void GetPluginDirectory(cIGZString &path);         // +0xdc
	SLOT(0xe0)
	virtual void GetSkuSpecificDirectory(cIGZString &path);    // +0xe4
	SLOT(0xe8)
	virtual void GetUserPluginDirectory(cIGZString &path);          // +0xec
};
class cMessageTargetBase1 { public: SLOT(0x00) };
class cMessageTargetBase2 { public: SLOT(0x04) };
class cMessageTargetBase3 { public: SLOT(0x08) };
class cAppComponent_0x2c
{
public:
	SLOT4(0x0) SLOT4(0x1) SLOT4(0x2) SLOT(0x30) SLOT(0x34)
	virtual void vfn_component_0x38();
};
class cAppBase_0x10 { public: SLOT(0x0c) char pad_0x04[0x18]; };

class cSC4App : public cMessageTargetBase1, public cMessageTargetBase2, public cMessageTargetBase3, public cISC4App, public cAppBase_0x10, public cAppComponent_0x2c
{
public:
	bool LoadPlugins();
};
extern const char *DAT_00b07f00;
void LoadPluginSegment(cIGZString *segmentId, cIGZString *spec, cSC4App *app);   // 0x00456BA0

inline bool RegisterSegment(const cRZAutoRefCount<cIGZPersistDBSegment> &segment)
{
	cResourceManagerPtr resourceManager;
	return resourceManager->RegisterDBSegment(segment);
}
inline bool SetSegmentPath(const cRZAutoRefCount<cIGZPersistDBSegment> &segment, const cIGZString &path)
{
	return segment->SetPath(path);
}
inline bool OpenSegment(const cRZAutoRefCount<cIGZPersistDBSegment> &segment, bool read, bool write)
{
	return segment->Open(read, write);
}
inline void MountSegment(cRZAutoRefCount<cIGZPersistDBSegment> &segment, const cIGZString &path)
{
	if (segment->Init())
	{
		if (!SetSegmentPath(segment, path) || !OpenSegment(segment, true, false) || !RegisterSegment(segment))
			segment->Shutdown();
	}
}
inline void CreateSegment(cRZAutoRefCount<cIGZPersistDBSegment> &segment, uint32_t clsid)
{
	cIGZCOM *com = RZGetCOM();
	com->GetClassObject(clsid, 0x656b8f0c, segment.AsPPVoid());
}
inline bool IsDatabaseFile(const cIGZString &path)
{
	return FindFileStartingOffset(path, true) != (uint32_t)-1;
}
// codegen-only: with plain inline the helper stays a call; the binary expands it in both loops (two release paths, one loop back edge)
__forceinline void LoadDatabaseFile(const cIGZString &path)
{
	cRZAutoRefCount<cIGZPersistDBSegment> segment;
	CreateSegment(segment, 0x86d4a89);
	if (!IsDatabaseFile(path))
		return;
	MountSegment(segment, path);
}
// The class that makes the resources of one type.
// codegen-only: inferred from the bytes. The binary shows no such object, only 15 virtual calls with constants. Without any one
// of this struct, its getters, RegisterEntry, SetSegmentPath, OpenSegment, IsDatabaseFile and cRZSysServPtr::Get
// the string code of the loops comes out different.
struct cResourceClassEntry
{
	cResourceClassEntry(const uint32_t &classID, const uint32_t &resourceType, cIGZPersistResourceFactory *factory = 0)
		: classID(classID), resourceType(resourceType), factory(factory) {}
	uint32_t GetClassID() const { return classID; }
	uint32_t GetResourceType() const { return resourceType; }
	cIGZPersistResourceFactory *GetFactory() const { return factory; }

	uint32_t classID;
	uint32_t resourceType;
	cIGZPersistResourceFactory *factory;
};
inline void RegisterEntry(cResourceManagerPtr &resourceManager, const cResourceClassEntry &entry)
{
	resourceManager->RegisterObjectFactory(entry.GetClassID(), entry.GetResourceType(), entry.GetFactory());
}
#pragma code_seg(".text$004572B0")
bool cSC4App::LoadPlugins()
{
	if (GetDebugFunctionalityEnabled())
	{
		vfn_component_0x38();
		cRegistryPtr registry;
		registry->EnumCategory(DAT_00b07f00, LoadPluginSegment, this);
	}
	cRZString directory;
	cRZString datExtension(".dat");
	cRZString datFilter("*.dat");
	cRZString allFilter("*");
	cRZString extension;
	cRZDirectory reader(cRZString(), false, false, false);
	std::list<cRZString> names;
	names.clear();

	GetDataDirectory(directory, -1);
	reader.SetNewDirectoryEntryFilter(datFilter, false);
	reader.ChangeDirectory(directory, false);
	reader.ReadDirectoryFileEntriesIntoStringList(names);
	for (std::list<cRZString>::iterator it = names.begin(); it != names.end(); ++it)
	{
		cRZString path(directory + *it);
		cRZAutoRefCount<cIGZPersistDBSegment> segment;
		CreateSegment(segment, 0x86d4a89);
		MountSegment(segment, path);
	}
	names.clear();

	GetDataDirectory(directory, 0);
	reader.SetNewDirectoryEntryFilter(datFilter, false);
	reader.ChangeDirectory(directory, false);
	reader.ReadDirectoryFileEntriesIntoStringList(names);
	for (std::list<cRZString>::iterator it = names.begin(); it != names.end(); ++it)
	{
		cRZString path(directory + *it);
		cRZAutoRefCount<cIGZPersistDBSegment> segment;
		CreateSegment(segment, 0x86d4a89);
		MountSegment(segment, path);
	}
	names.clear();

	GetSkuSpecificDirectory(directory);
	{
		cRZAutoRefCount<cIGZPersistDBSegment> segment;
		CreateSegment(segment, 0x90f8619);
		MountSegment(segment, directory);
	}
	names.clear();

	GetPluginDirectory(directory);
	if (!cRZDirectory::DoesDirectoryExist(directory))
		cRZDirectory::MakeDirectoryTree(directory);
	reader.SetNewDirectoryEntryFilter(allFilter, false);
	reader.Enumerate(directory, names, true);
	for (std::list<cRZString>::iterator it = names.begin(); it != names.end(); ++it)
	{
		RZGetFileExtension(*it, extension);
		if (!extension.IsEqual(&datExtension, false))
		{
			LoadDatabaseFile(*it);
		}
	}
	GetPluginDirectory(directory);
	{
		cRZAutoRefCount<cIGZPersistDBSegment> segment;
		CreateSegment(segment, 0x90f8619);
		MountSegment(segment, directory);
	}
	names.clear();

	GetUserPluginDirectory(directory);
	if (!cRZDirectory::DoesDirectoryExist(directory))
		cRZDirectory::MakeDirectoryTree(directory);
	reader.SetNewDirectoryEntryFilter(allFilter, false);
	reader.Enumerate(directory, names, true);
	for (std::list<cRZString>::iterator it = names.begin(); it != names.end(); ++it)
	{
		RZGetFileExtension(*it, extension);
		if (!extension.IsEqual(&datExtension, false))
		{
			LoadDatabaseFile(*it);
		}
	}
	GetUserPluginDirectory(directory);
	{
		cRZAutoRefCount<cIGZPersistDBSegment> segment;
		CreateSegment(segment, 0x90f8619);
		MountSegment(segment, directory);
	}

	cResourceManagerPtr resourceManager;
	RegisterEntry(resourceManager, cResourceClassEntry(0xa63df8c, 0xca63e2a3));
	RegisterEntry(resourceManager, cResourceClassEntry(0x436eb4, 0x2026960b));
	RegisterEntry(resourceManager, cResourceClassEntry(0xc8696797, 0x686aa4b0));
	RegisterEntry(resourceManager, cResourceClassEntry(0xa2ffb5d3, 0x856ddbac));
	RegisterEntry(resourceManager, cResourceClassEntry(0x3ab50e2a, 0x7ab50e44));
	RegisterEntry(resourceManager, cResourceClassEntry(0x3ab50e2a, 0x7ab50e45));
	RegisterEntry(resourceManager, cResourceClassEntry(0x69b6f01c, 0x29a5d1ec));
	RegisterEntry(resourceManager, cResourceClassEntry(0x69b6f01c, 0x9adcd75));
	RegisterEntry(resourceManager, cResourceClassEntry(0xfad0f0b6, 0x5ad0e817));
	RegisterEntry(resourceManager, cResourceClassEntry(0x453429b3, 0x6534284a));
	RegisterEntry(resourceManager, cResourceClassEntry(0x53429c8, 0x5342861));
	RegisterEntry(resourceManager, cResourceClassEntry(0xa83479ea, 0xa83479d3));
	RegisterEntry(resourceManager, cResourceClassEntry(0x496678fe, 0x296678f7));
	RegisterEntry(resourceManager, cResourceClassEntry(0xea5118b5, 0xea5118b0));
	RegisterEntry(resourceManager, cResourceClassEntry(0x42e411c2, 0xa2e3d533));
	return resourceManager->GetSegmentCount() >= 3;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
