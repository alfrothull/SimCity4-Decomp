#include <algorithm>
#include <list>
#include "gzcom.h"

template <class T> class cRZAutoRefCount
{
public:
	cRZAutoRefCount(T *object) : p(object) { if (p) p->AddRef(); }
	cRZAutoRefCount(const cRZAutoRefCount &other) : p(other.p) { if (p) p->AddRef(); }
	~cRZAutoRefCount() { if (p) p->Release(); }
	operator T *() const { return p; }

private:
	T *p;
};

class cIGZMessageTarget2 : public cIGZUnknown {};

// AddNotificationTarget is slot 24 of cISC4GameDataRegistry; the other names are inferred from their use here, class and entry
// as in RemoveEntry (00474780).
class cSC4GameDataRegistry
{
public:
	struct cEntry;
	typedef bool (*EntryCallback)(cEntry *entry, void *context);

	bool AddNotificationTarget(cIGZMessageTarget2 *target);

private:
	typedef std::list<cRZAutoRefCount<cIGZMessageTarget2> > TargetList;
	struct cNotifyContext
	{
		cSC4GameDataRegistry *registry;
		cIGZMessageTarget2 *target;
	};

	static bool NotifyMessageTarget(cEntry *entry, void *context);                        // 0x00473BF0
	bool WalkEntries(cEntry *first, EntryCallback callback, void *context);   // 0x00474DE0
	// codegen-only: the parameter first and its test; known only from the bytes. The one call below leaves it out, so the walk
	// starts at the root.
	bool WalkEntries(EntryCallback callback, void *context, cEntry *first = 0)
	{
		if (!first)
			first = mRoot;
		return WalkEntries(first, callback, context);
	}

	char pad_0x00[0x20];
	cEntry *mRoot;             // +0x20
	char pad_0x24[0x40 - 0x24];
	TargetList mMessageTargets;   // +0x40
};

// Like the overload at 00474F70, for message targets: the callback sends them one message per entry.
#pragma code_seg(".text$00475030")
bool cSC4GameDataRegistry::AddNotificationTarget(cIGZMessageTarget2 *target)
{
	TargetList::iterator known = std::find(mMessageTargets.begin(), mMessageTargets.end(), cRZAutoRefCount<cIGZMessageTarget2>(target));
	if (known == mMessageTargets.end())
	{
		mMessageTargets.push_back(cRZAutoRefCount<cIGZMessageTarget2>(target));
		cNotifyContext context;
		context.registry = this;
		context.target = target;
		WalkEntries(NotifyMessageTarget, &context);
		return true;
	}
	return false;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
