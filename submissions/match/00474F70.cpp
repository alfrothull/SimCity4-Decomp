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

class cISC4GameDataRegistryNotificationTarget : public cIGZUnknown {};

// AddNotificationTarget is slot 25 of cISC4GameDataRegistry; the other names are inferred from their use here, class and entry
// as in RemoveEntry (00474780).
class cSC4GameDataRegistry
{
public:
	struct cEntry;
	typedef bool (*EntryCallback)(cEntry *entry, void *context);

	bool AddNotificationTarget(cISC4GameDataRegistryNotificationTarget *target);

private:
	typedef std::list<cRZAutoRefCount<cISC4GameDataRegistryNotificationTarget> > TargetList;
	struct cNotifyContext
	{
		cSC4GameDataRegistry *registry;
		cISC4GameDataRegistryNotificationTarget *target;
	};

	static bool NotifyTarget(cEntry *entry, void *context);                             // 0x00473BD0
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
	char pad_0x24[0x3c - 0x24];
	TargetList mTargets;   // +0x3c
};

// Adds a target that is not in the list yet and tells it about every entry that exists already.
#pragma code_seg(".text$00474F70")
bool cSC4GameDataRegistry::AddNotificationTarget(cISC4GameDataRegistryNotificationTarget *target)
{
	TargetList::iterator known = std::find(mTargets.begin(), mTargets.end(), cRZAutoRefCount<cISC4GameDataRegistryNotificationTarget>(target));
	if (known == mTargets.end())
	{
		mTargets.push_back(cRZAutoRefCount<cISC4GameDataRegistryNotificationTarget>(target));
		cNotifyContext context;
		context.registry = this;
		context.target = target;
		WalkEntries(NotifyTarget, &context);
		return true;
	}
	return false;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
