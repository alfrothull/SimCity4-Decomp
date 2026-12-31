// flags: o1
// nGZLog::cService_009342C9::Init (Mac name): once, makes sure the log has a back end (a new
// default one, 0x44 bytes, under the lock), then applies the "filterLevel" and "logLevel"
// settings (colon separated "group=level" lists, or a bare level) and registers the service.
#include <string>
#include <string.h>
#include "cRZString.h"
#include "cRZAutoRefCount.h"

void GetCurrentThreadId(uint32_t *out);   // 0x009206F6 (cRZThread::GetCurrentThreadId)

class cLogUnknown_009342C9
{
public:
	virtual bool QueryInterface(uint32_t iid, void **out);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};

struct cIGZLock_009342C9
{
	virtual void v0_009342C9();
	virtual uint32_t Lock();
	virtual uint32_t Unlock();
};
struct cLockHolder_009342C9
{
	const void *vtable;
	cIGZLock_009342C9 *cs;
	cLockHolder_009342C9(cIGZLock_009342C9 &c);   // 0x0048C9F0
	~cLockHolder_009342C9() { cs->Unlock(); }
};

// the default log back end (0x44 bytes)
class cLogBackEnd_009342C9 : public cLogUnknown_009342C9
{
public:
	cLogBackEnd_009342C9();   // 0x009352E7

	char pad_0x04[0x40];
};

struct sListNode_009342C9 { sListNode_009342C9 *next, *prev; };
// list<cRZAutoRefCount<cLogUnknown_009342C9> > of log back ends
struct cBackEndList_009342C9
{
	sListNode_009342C9 *node;
	bool empty() const { return node->next == node; }
	void push_back(const cRZAutoRefCount<cLogUnknown_009342C9> &v);   // 0x0090DBCD
};

class cIGZFramework
{
public:
	virtual void vfn_0x00_009342C9(); virtual void vfn_0x04_009342C9(); virtual void vfn_0x08_009342C9(); virtual void vfn_0x0c_009342C9();
	virtual void vfn_0x10_009342C9(); virtual void vfn_0x14_009342C9(); virtual void vfn_0x18_009342C9(); virtual void vfn_0x1c_009342C9();
	virtual void vfn_0x20_009342C9();
	virtual bool AddSystemService(void *service);   // +0x24
	virtual void vfn_0x28_009342C9(); virtual void vfn_0x2c_009342C9(); virtual void vfn_0x30_009342C9(); virtual void vfn_0x34_009342C9();
	virtual void vfn_0x38_009342C9(); virtual void vfn_0x3c_009342C9(); virtual void vfn_0x40_009342C9(); virtual void vfn_0x44_009342C9();
	virtual void vfn_0x48_009342C9(); virtual void vfn_0x4c_009342C9(); virtual void vfn_0x50_009342C9();
	virtual class cIGZConfig_009342C9 *GetConfig();          // +0x54
};
cIGZFramework *RZGetFramework();   // 0x008793EC

class cIGZConfig_009342C9
{
public:
	virtual void vfn_0x00_009342C9(); virtual void vfn_0x04_009342C9(); virtual void vfn_0x08_009342C9(); virtual void vfn_0x0c_009342C9();
	virtual void vfn_0x10_009342C9(); virtual void vfn_0x14_009342C9(); virtual void vfn_0x18_009342C9(); virtual void vfn_0x1c_009342C9();
	virtual bool GetValue(const cIGZString &key, cIGZString &value, bool flag);   // +0x20
};

// the log interface (vtable 0xAD20D0, at +0x1C of the service)
class cIGZLog_009342C9
{
public:
	virtual bool QueryInterface(uint32_t iid, void **out);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void AddOutputBackEnd_009342C9();
	virtual void RemoveBackend_009342C9();
	virtual void ClearBackends_009342C9();
	virtual void vfn_0x18_009342C9();
	virtual void AddOutputStream_009342C9();
	virtual void GetOutputBackEnd_009342C9();
	virtual void SetLevel_009342C9(const char *backEnd_009342C9, const char *group, int level);   // +0x24
	virtual int FilterLevelFromString_009342C9(const char *name);                         // +0x28
	virtual const char *StringFromFilterLevel_009342C9(int level);                       // +0x2c
	virtual int LogLevelFromString_009342C9(const char *name);                            // +0x30
};

class cRZSystemService_009342C9
{
public:
	virtual bool Init();
	// TODO(layout): +0x04 second interface and fields
	char pad_0x4[0x18];
};

namespace nGZLog {
class cService_009342C9 : public cRZSystemService_009342C9, public cIGZLog_009342C9
{
public:
	virtual bool Init();

	char pad_0x20[0x8];
	cBackEndList_009342C9 backEnds;     // +0x28
	char pad_0x2c[0x10];
	bool initialized;          // +0x3C
	char pad_0x3d[0x48 - 0x3d];
	cIGZLock_009342C9 lock;           // +0x48 (object with a vtable)
	char pad_0x4c[0x58 - 0x4c];
	uint32_t threadId;         // +0x58
};
}

#pragma code_seg(".text$009342C9")
bool nGZLog::cService_009342C9::Init()
{
	if (!initialized)
	{
		GetCurrentThreadId(&threadId);
		{
			cLockHolder_009342C9 holder_009342C9(lock);
			if (backEnds.empty())
			{
				cRZAutoRefCount<cLogUnknown_009342C9> backEnd_009342C9(new cLogBackEnd_009342C9);
				backEnds.push_back(backEnd_009342C9);
			}
		}
		cIGZConfig_009342C9 *config = RZGetFramework()->GetConfig();
		cRZString value;
		if (config->GetValue(cRZString("filterLevel"), value, true))
		{
			cRZString token;
			while (value.SplitTokenSeparated(':', token))
			{
				int pos = token.find("=", 0);
				if (pos != -1)
				{
					cRZString group(token, 0, pos);
					token.erase(0, pos + 1);
					SetLevel_009342C9(0, group.c_str(), FilterLevelFromString_009342C9(token.c_str()));
				}
				else
					SetLevel_009342C9(0, 0, FilterLevelFromString_009342C9(token.c_str()));
			}
		}
		if (config->GetValue(cRZString("logLevel"), value, true))
		{
			cRZString token;
			while (value.SplitTokenSeparated(':', token))
			{
				int pos = token.find("=", 0);
				if (pos != -1)
				{
					cRZString group(token, 0, pos);
					token.erase(0, pos + 1);
					SetLevel_009342C9(0, group.c_str(), LogLevelFromString_009342C9(token.c_str()));
				}
				else
					SetLevel_009342C9(0, 0, LogLevelFromString_009342C9(token.c_str()));
			}
		}
		RZGetFramework()->AddSystemService(this);
		initialized = true;
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
