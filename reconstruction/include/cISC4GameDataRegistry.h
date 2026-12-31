#ifndef SC4_CISC4GAMEDATAREGISTRY_H
#define SC4_CISC4GAMEDATAREGISTRY_H
// cISC4GameDataRegistry (IID 0xE898ED03): 29 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// cl puts all overloads of a name where the first one stands, the last one declared first: each group is written in reverse.
#include "gzcom.h"

class cIGZCommandParameterSet;
class cIGZMessageTarget2;
class cIGZString;
class cIGZUnknown;
class cIGZVariant;
class cISC4GameDataRegistryNotificationTarget;

class cISC4GameDataRegistry : public cIGZUnknown
{
public:
	class cEntry;
	typedef bool(*AddChildEntryCallback1)(void *pContext, cIGZVariant &variant, bool set, cISC4GameDataRegistry *registry);
	typedef bool(*AddChildEntryCallback2)(void *pContext, cIGZCommandParameterSet *input, cIGZCommandParameterSet *output, cISC4GameDataRegistry *registry);
	typedef bool(*VisitEntryCallback)(cEntry *, void *);

	virtual cEntry *AddChildEntry(cIGZUnknown *key, const char *name, cEntry *parentNode, int32_t flags, void *pContext = 0) = 0;   // slot 5
	virtual cEntry *AddChildEntry(void *key, const char *name, AddChildEntryCallback1 pCallback, cEntry *parentNode, int32_t flags, void *pContext) = 0;   // slot 4
	virtual cEntry *AddChildEntry(void *key, const char *name, AddChildEntryCallback2 pCallback, cEntry *parentNode, int32_t flags, void *pContext) = 0;   // slot 3
	virtual bool RemoveChildEntry(cIGZUnknown *key) = 0;   // slot 7
	virtual bool RemoveChildEntry(void *key) = 0;   // slot 6
	virtual cEntry *GetEntryID(cIGZUnknown *key) const = 0;   // slot 9
	virtual cEntry *GetEntryID(void *key) const = 0;   // slot 8
	virtual cEntry *GetNode(cEntry *entry) const = 0;   // slot 10
	virtual void *GetValue(cEntry *entry) const = 0;
	virtual bool IsValidEntry(cEntry *entry) const = 0;
	virtual bool IsNodeEntry(cEntry *entry) const = 0;
	virtual cIGZString *GetEntryName(cEntry *entry) const = 0;
	virtual bool DoValueExchange(cEntry *entry, cIGZVariant &variant, bool set) = 0;
	virtual bool DoValueCall(cEntry *entry, cIGZCommandParameterSet *input, cIGZCommandParameterSet *output) = 0;
	virtual bool SetEntryContext(cEntry *entry, void *pContext) = 0;
	virtual void *GetEntryContext(cEntry *entry) const = 0;
	virtual bool CheckEntryFlags(cEntry *entry, int32_t flags) const = 0;
	virtual cEntry *GetParentNodeEntry(cEntry *entry) const = 0;   // slot 20
	virtual cEntry *GetRootNodeEntry() const = 0;
	virtual bool VisitBreadthFirst(cEntry *entry, VisitEntryCallback pCallback, void *pContext) = 0;
	virtual bool VisitImmediateChildren(cEntry *entry, VisitEntryCallback pCallback, void *pContext) = 0;
	virtual bool AddNotificationTarget(cISC4GameDataRegistryNotificationTarget *pTarget) = 0;   // slot 25
	virtual bool AddNotificationTarget(cIGZMessageTarget2 *pTarget) = 0;   // slot 24
	virtual bool RemoveNotificationTarget(cISC4GameDataRegistryNotificationTarget *pTarget) = 0;   // slot 27
	virtual bool RemoveNotificationTarget(cIGZMessageTarget2 *pTarget) = 0;   // slot 26
	virtual void DebugDumpRecursive(cEntry *entry) = 0;
};

#endif
