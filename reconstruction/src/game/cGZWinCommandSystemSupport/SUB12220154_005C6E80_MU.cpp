#include <string>
#include "gzcom.h"

#include <ctype.h>
#include <stdlib.h>
#include "cRZString.h"
#undef isdigit

class cIGZOStream_005C6E80
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj); virtual uint32_t AddRef(); virtual uint32_t Release();
	virtual void vfn_0x0c_005C6E80(); virtual void vfn_0x10_005C6E80(); virtual void vfn_0x14_005C6E80(); virtual void vfn_0x18_005C6E80(); virtual void vfn_0x1c_005C6E80(); virtual void vfn_0x20_005C6E80(); virtual void vfn_0x24_005C6E80(); virtual void vfn_0x28_005C6E80(); virtual void vfn_0x2c_005C6E80(); virtual void vfn_0x30_005C6E80(); virtual void vfn_0x34_005C6E80(); virtual void vfn_0x38_005C6E80(); virtual void vfn_0x3c_005C6E80(); virtual void vfn_0x40_005C6E80(); virtual void vfn_0x44_005C6E80();
	virtual bool GetError();                                     // +0x48
};
void *RZGameAlloc_005C6E80(size_t size);                                 // 0x005E55E0
class cLogFileStream_005C6E80 : public cIGZOStream_005C6E80                       // 0x18 bytes
{
public:
	cLogFileStream_005C6E80(const cIGZString &path, int access, int creation, bool truncate, bool shared);   // 0x0092CE7B
	static void *operator new(size_t size) { return RZGameAlloc_005C6E80(size); }
private:
	char pad_0x04[0x14];                                        // TODO(layout)
};
class cIGZLog_005C6E80
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj); virtual uint32_t AddRef(); virtual uint32_t Release();
	virtual void vfn_0x0c_005C6E80();
	virtual void SetLevel(const char *category, int level);     // +0x10
};
class cIGZFramework
{
public:
	virtual void vfn_0x00_005C6E80(); virtual void vfn_0x04_005C6E80(); virtual void vfn_0x08_005C6E80(); virtual void vfn_0x0c_005C6E80(); virtual void vfn_0x10_005C6E80();
	virtual bool GetSystemService(uint32_t clsid, uint32_t riid, void **ppvObj);   // +0x14
};
cIGZFramework *RZGetFramework();                                // 0x008793EC
class cIGZLogSystem_005C6E80
{
public:
	virtual void vfn_0x00_005C6E80(); virtual void vfn_0x04_005C6E80(); virtual void vfn_0x08_005C6E80(); virtual void vfn_0x0c_005C6E80(); virtual void vfn_0x10_005C6E80(); virtual void vfn_0x14_005C6E80(); virtual void vfn_0x18_005C6E80();
	virtual bool CreateLog(const char *name, cIGZOStream_005C6E80 *stream, int, cIGZLog_005C6E80 **log);   // +0x1c
};
class cLogSystemPtr_005C6E80                                             // system service pointer
{
public:
	cLogSystemPtr_005C6E80() : service(0)
	{
		cIGZFramework *framework = RZGetFramework();
		if (framework)
			framework->GetSystemService(0x9b69c4e, 0x9b69c46, (void **)&service);
	}
	~cLogSystemPtr_005C6E80();                                           // 0x005C3EE0
	operator cIGZLogSystem_005C6E80 *() const { return service; }
	cIGZLogSystem_005C6E80 *operator->() const { return service; }
private:
	cIGZLogSystem_005C6E80 *service;
};
bool RZDeleteFile_005C6E80(const cIGZString &path);                      // 0x0091A1A6
bool RZSplitString_005C6E80(const char *text, uint32_t length, char separator, cRZString *parts, uint32_t &count);   // 0x00910BD3
extern "C" int __cdecl isdigit(int c);                          // 0x009EF61D

#pragma code_seg(".text$005C6E80")
bool SC4CreateGZLog_005C6E80(const cRZString &path, const cRZString &categories, bool append, bool shared)
{
	bool result = false;
	cLogSystemPtr_005C6E80 logSystem;
	if (logSystem)
	{
		if (!shared)
			RZDeleteFile_005C6E80(path);
		cIGZOStream_005C6E80 *stream = new cLogFileStream_005C6E80(path, 1, 0, !append, shared);
		if (stream)
			stream->AddRef();
		if (!stream->GetError())
		{
			cIGZLog_005C6E80 *log = 0;
			if (logSystem->CreateLog(categories.c_str(), stream, 0, &log))
			{
				cRZString parts[16];
				uint32_t count = 16;
				cRZString all("all");
				log->SetLevel(0, 0);
				RZSplitString_005C6E80(categories.begin(), categories.size(), ',', parts, count);
				for (uint32_t i = 0; i < count; ++i)
				{
					cRZString &part = parts[i];
					part.Trim();
					if (part.size() != 0)
					{
						int level = 0x7fffffff;
						if (isdigit(part[0]))
						{
							level = atoi(part.c_str());
							while (part.size() != 0 && isdigit(part[0]))
								part.erase(0, 1);
							part.Trim();
						}
						if (part.size() > 2 && part[0] == '"' && part[part.size() - 1] == '"')
						{
							part.erase(0, 1);
							part.resize(part.size() - 1);
						}
						if (part.size() != 0)
						{
							if (part.IsEqual(all, false))
								log->SetLevel(0, level);
							else
								log->SetLevel(part.c_str(), level);
						}
					}
				}
				result = true;
			}
			if (log)
				log->Release();
		}
		stream->Release();
	}
	return result;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
