// cSC4CitySituationManager_0052B200::CreateTarget (0052B200): makes a new target for the current situation, by its script or as a new
// automaton of one of the target groups.
#include <vector>
#include "cRZAutoRefCount.h"
#include "cGZPersistResourceKey.h"
#include "cS3DVector3.h"
#include "cIGZFramework.h"
#include "cISC4AutomataManager.h"
#include "cISC4Automaton.h"

extern float gZeroF_0052B200;                                 // 0x00B227E0
cIGZFramework *RZGetFramework();
class cISC4GameDataRegistry_0052B200;
// the Lua state of the simulation, slot names from the class table 0x00AC4148
class cISCLua_0052B200 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_0052B200(); virtual void vfn_0x10_0052B200(); virtual void vfn_0x14_0052B200();
	virtual long GetTop();                           // +0x18
	virtual void SetTop(long top);                   // +0x1c
	virtual void vfn_0x20_0052B200(); virtual void vfn_0x24_0052B200(); virtual void vfn_0x28_0052B200(); virtual void vfn_0x2c_0052B200(); virtual void vfn_0x30_0052B200(); virtual void vfn_0x34_0052B200();
	virtual void vfn_0x38_0052B200(); virtual void vfn_0x3c_0052B200(); virtual void vfn_0x40_0052B200(); virtual void vfn_0x44_0052B200(); virtual void vfn_0x48_0052B200(); virtual void vfn_0x4c_0052B200();
	virtual void vfn_0x50_0052B200(); virtual void vfn_0x54_0052B200(); virtual void vfn_0x58_0052B200(); virtual void vfn_0x5c_0052B200(); virtual void vfn_0x60_0052B200(); virtual void vfn_0x64_0052B200();
	virtual void vfn_0x68_0052B200(); virtual void vfn_0x6c_0052B200(); virtual void vfn_0x70_0052B200(); virtual void vfn_0x74_0052B200(); virtual void vfn_0x78_0052B200();
	virtual void PushNumber(double value);           // +0x7c
	virtual void vfn_0x80_0052B200(); virtual void vfn_0x84_0052B200(); virtual void vfn_0x88_0052B200(); virtual void vfn_0x8c_0052B200(); virtual void vfn_0x90_0052B200(); virtual void vfn_0x94_0052B200();
	virtual void vfn_0x98_0052B200(); virtual void vfn_0x9c_0052B200(); virtual void vfn_0xa0_0052B200(); virtual void vfn_0xa4_0052B200(); virtual void vfn_0xa8_0052B200();
	virtual void GetRef(long reference);             // +0xac
	virtual void NewTable();                         // +0xb0
	virtual void vfn_0xb4_0052B200();
	virtual void SetTable(long index);               // +0xb8
	virtual void vfn_0xbc_0052B200(); virtual void vfn_0xc0_0052B200(); virtual void vfn_0xc4_0052B200(); virtual void vfn_0xc8_0052B200();
	virtual void CallProtected(long argumentCount, long resultCount);   // +0xcc
	virtual void vfn_0xd0_0052B200(); virtual void vfn_0xd4_0052B200(); virtual void vfn_0xd8_0052B200(); virtual void vfn_0xdc_0052B200(); virtual void vfn_0xe0_0052B200(); virtual void vfn_0xe4_0052B200();
	virtual void vfn_0xe8_0052B200(); virtual void vfn_0xec_0052B200(); virtual void vfn_0xf0_0052B200(); virtual void vfn_0xf4_0052B200(); virtual void vfn_0xf8_0052B200(); virtual void vfn_0xfc_0052B200();
	virtual void vfn_0x100_0052B200(); virtual void vfn_0x104_0052B200(); virtual void vfn_0x108_0052B200(); virtual void vfn_0x10c_0052B200(); virtual void vfn_0x110_0052B200(); virtual void vfn_0x114_0052B200();
	virtual void vfn_0x118_0052B200();
	virtual bool IsFunction(long index);             // +0x11c
	virtual void vfn_0x120_0052B200(); virtual void vfn_0x124_0052B200(); virtual void vfn_0x128_0052B200(); virtual void vfn_0x12c_0052B200();
	virtual cIGZUnknown *ToDataRegistryNode(cISC4GameDataRegistry_0052B200 *registry, long index);   // +0x130
};
class cGameDataRegistryPtr_0052B200
{
public:
	cGameDataRegistryPtr_0052B200() : registry(0)
	{
		cIGZFramework *framework = RZGetFramework();
		if (framework)
			framework->GetSystemService(0xebe0e860, 0xe898ed03, (void **)&registry);
	}
	~cGameDataRegistryPtr_0052B200();                         // 0x00424E70
	operator cISC4GameDataRegistry_0052B200 *() const { return registry; }

private:
	cISC4GameDataRegistry_0052B200 *registry;
};
class cIGZMessageTarget2;
class cISC4Occupant : public cIGZUnknown {};
class cISC4CitySituationAdvice_0052B200 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_0052B200(); virtual void vfn_0x10_0052B200(); virtual void vfn_0x14_0052B200(); virtual void vfn_0x18_0052B200(); virtual void vfn_0x1c_0052B200();
	virtual float GetMinTargetDistance();            // +0x20
	virtual float GetMaxTargetDistance();            // +0x24
	virtual void vfn_0x28_0052B200(); virtual void vfn_0x2c_0052B200(); virtual void vfn_0x30_0052B200();
	virtual const std::vector<uint32_t> &GetTargetGroups();     // +0x34
	virtual void vfn_0x38_0052B200(); virtual void vfn_0x3c_0052B200();
	virtual const std::vector<uint32_t> &GetTargetSequence();   // +0x40
	virtual bool HasTargetSequence();                // +0x44
	virtual void vfn_0x48_0052B200(); virtual void vfn_0x4c_0052B200(); virtual void vfn_0x50_0052B200(); virtual void vfn_0x54_0052B200(); virtual void vfn_0x58_0052B200(); virtual void vfn_0x5c_0052B200();
	virtual void vfn_0x60_0052B200(); virtual void vfn_0x64_0052B200(); virtual void vfn_0x68_0052B200(); virtual void vfn_0x6c_0052B200(); virtual void vfn_0x70_0052B200(); virtual void vfn_0x74_0052B200();
	virtual int GetScriptTableRef();                 // +0x78
};
class cPositionSource_0052B200 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_0052B200(); virtual void vfn_0x10_0052B200(); virtual void vfn_0x14_0052B200(); virtual void vfn_0x18_0052B200();
	virtual bool GetPosition(cS3DVector3 *position); // +0x1c
};

// The game's STL takes resize's fill value by reference (0x006BDF10, body as in the matched 0x00484850); this build's STLport takes it by value.
// The body of 0x00529AF0 needs it: with a plain std::vector its bytes differ.
class cGroupVector_0052B200 : public std::vector<uint32_t>
{
public:
	using std::vector<uint32_t>::operator=;
	void resize(size_type count, const uint32_t &value = 0)
	{
		if (count < size())
			erase(begin() + count, end());
		else
			insert(end(), count - size(), value);
	}
};

class cSC4CitySituationManager_0052B200
{
public:
	cISC4Occupant *CreateTarget(bool makeCurrent);
	// 0x00524F00 (integrated, same bytes here). Inside the class, so that this file does not define it a second time.
	cISC4Occupant *CallTargetScriptFunction_0052B200(int script, const std::vector<uint32_t> &groups)
	{
		cRZAutoRefCount<cISC4Occupant> result;
		if (advice)
		{
			long top = lua->GetTop();
			lua->GetRef(script);
			if (lua->IsFunction(-1))
			{
				lua->GetRef(advice->GetScriptTableRef());
				lua->NewTable();
				long table = lua->GetTop();
				for (std::vector<uint32_t>::const_iterator group = groups.begin(); group != groups.end(); ++group)
				{
					lua->PushNumber(*group);
					lua->SetTable(table);
				}
				lua->CallProtected(2, 1);
				cGameDataRegistryPtr_0052B200 registry;
				cIGZUnknown *node = lua->ToDataRegistryNode(registry, -1);
				if (node)
					node->QueryInterface(0x26bb767e, result.AsPPVoid());
			}
			lua->SetTop(top);
		}
		return result;
	}
	// 0x00529AF0 (integrated, same bytes here), likewise.
	void GetCurrentTargetGroups_0052B200(cGroupVector_0052B200 &groups)
	{
		if (advice)
		{
			if (advice->HasTargetSequence())
			{
				const std::vector<uint32_t> &sequence = advice->GetTargetSequence();
				if (groupIndex >= sequence.size())
					groupIndex = 0;
				groups.resize(1);
				groups[0] = sequence[groupIndex];
			}
			else
				groups = advice->GetTargetGroups();
		}
	}
	void SetTarget_0052B200(cISC4Occupant *target);                                          // 0x00528580

	char pad_0x000[0x24];
	cRZAutoRefCount<cISCLua_0052B200> lua;                    // +0x24
	char pad_0x028[0x9f4 - 0x28];
	cRZAutoRefCount<cISC4CitySituationAdvice_0052B200> advice;           // +0x9f4
	std::vector<cISC4AutomataManager *> automataManagers;       // +0x9f8
	char pad_0xa04[0xa4c - 0xa04];
	cRZAutoRefCount<cPositionSource_0052B200> positionSource;            // +0xa4c
	char pad_0xa50[0xa60 - 0xa50];
	uint32_t groupIndex;                             // +0xa60
	bool hasTarget;                                  // +0xa64
	char pad_0xa65[0xaec - 0xa65];
	int targetScript;                                // +0xaec
};

// codegen-only: the bodies of 0x00524F00 and 0x00529AF0 are visible. They are the only functions that get the address of the
// local vector; with one of them only declared, 12 instructions differ.
//@@block 0052B200
#pragma code_seg(".text$0052B200")
cISC4Occupant *cSC4CitySituationManager_0052B200::CreateTarget(bool makeCurrent)
{
	cRZAutoRefCount<cISC4Occupant> target;
	if (!advice || !positionSource)
		return 0;
	cGroupVector_0052B200 groups;
	GetCurrentTargetGroups_0052B200(groups);
	if (targetScript != -2)
		target = CallTargetScriptFunction_0052B200(targetScript, groups);
	if (!target)
	{
		cRZAutoRefCount<cISC4Automaton> automaton;
		for (std::vector<cISC4AutomataManager *>::iterator it = automataManagers.begin(); it != automataManagers.end() && !automaton; ++it)
		{
			cRZAutoRefCount<cISC4AutomataManager> manager_0052B200(*it);
			cS3DVector3 center(gZeroF_0052B200);
			positionSource->GetPosition(&center);
			cS3DVector3 point(gZeroF_0052B200);
			for (std::vector<uint32_t>::iterator groupIt = groups.begin(); groupIt != groups.end() && !automaton; ++groupIt)
			{
				uint32_t group = *groupIt;
				if (manager_0052B200->GetRandomCreationPoint(group, center, advice->GetMinTargetDistance(), advice->GetMaxTargetDistance(), point, 0x2010002, 0))
					automaton = manager_0052B200->CreateAutomaton(group, point, 0x2010002, cGZPersistResourceKey(), 0, 0xff, 0);
			}
		}
		if (automaton)
			target = automaton->AsOccupant();
	}
	if (makeCurrent && target)
		SetTarget_0052B200(target);
	if (target)
		hasTarget = true;
	return target;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
