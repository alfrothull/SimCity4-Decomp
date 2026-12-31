#pragma intrinsic(memcmp)
#include <string.h>
#include <string>
#include <map>
#include <list>
#include "cRZString.h"
#include "cIGZFramework.h"
#include "cISC4App.h"
#include "cIGZLua5Thread.h"

#include "cRZAutoRefCount.h"
struct cIGZScriptState_004B7720 : cIGZUnknown
{
	
	virtual cIGZLua5Thread *GetThread();      // +0x0c
};
struct cISCScriptInterpreter_004B7720 : cIGZUnknown
{
	virtual void vfn_0x0c_004B7720(); virtual void vfn_0x10_004B7720();
	virtual cIGZScriptState_004B7720 *GetState();        // +0x14
};
struct cIGZClassFactory_004B7720
{
	virtual bool CreateInstance(uint32_t clsid, void **out);  // +0x00
};
struct cIGZScriptService_004B7720
{
	virtual void vfn_0x00_004B7720(); virtual void vfn_0x04_004B7720(); virtual void vfn_0x08_004B7720(); virtual void vfn_0x0c_004B7720(); virtual void vfn_0x10_004B7720();
	virtual cIGZClassFactory_004B7720 *GetFactory();     // +0x14
};
cIGZFramework *RZGetFramework();                    // 0x8793EC
struct ScriptServiceHold_004B7720 { cIGZScriptService_004B7720 *p; ~ScriptServiceHold_004B7720(); };   // 0x4495C0
inline cIGZScriptService_004B7720 *GetScriptService_004B7720()
{
	ScriptServiceHold_004B7720 hold;
	hold.p = 0;
	cIGZFramework *framework = RZGetFramework();
	if (framework)
		framework->GetSystemService(0x4bd10133, 0x4bd10129, (void **)&hold.p);
	return hold.p;
}
int LoadResourceScript_004B7720(cISCScriptInterpreter_004B7720 *interpreter, uint32_t groupId, const char *name);   // 0x5FBF50
// Restores the stack size and releases the script thread.
struct ScriptStackHold_004B7720
{
	int size;
	cRZAutoRefCount<cIGZLua5Thread> thread;
	ScriptStackHold_004B7720(cIGZLua5Thread *t) : thread(t) { size = t ? t->GetTop() : 0; }
	~ScriptStackHold_004B7720() { if (thread) thread->SetTop(size); }     // out-of-line copy at 0x418710
};
struct sTutorialEntry_004B7720
{
	int id;
	int order;
	int firstTask;
	int taskCount;
	bool isValid;
	cRZString regionDir;
};
typedef std::list<sTutorialEntry_004B7720> TutorialList_004B7720;
typedef std::map<cRZString, TutorialList_004B7720> TutorialMap_004B7720;
typedef std::map<long, cRZString> RegionDirMap_004B7720;
struct SC4Preferences
{
	char pad_0x0[0xf34];
	int tutorialIds[256];                       // +0xf34
};
extern cISC4App *gSC4App_004B7720;                           // 0xB43C94
struct cSC4TutorialRegistry_004B7720
{
	TutorialMap_004B7720 tutorials;                      // +0x00
	RegionDirMap_004B7720 regionDirs;                    // +0x0c
	cRZAutoRefCount<cISCScriptInterpreter_004B7720> interpreter;  // +0x18
	sTutorialEntry_004B7720 *FindTutorial_004B7720(int id);       // 0x4B5D10
	bool Init();
};
#pragma code_seg(".text$004B7720")
bool cSC4TutorialRegistry_004B7720::Init()
{
	if (!interpreter)
	{
		cIGZScriptService_004B7720 *service = GetScriptService_004B7720();
		if (!service || !service->GetFactory() || !service->GetFactory()->CreateInstance(0xea10c4a2, interpreter.AsPPVoid()))
			return false;
	}
	cIGZLua5Thread *script = interpreter->GetState()->GetThread();
	ScriptStackHold_004B7720 stack(script);
	script->PushString("tutorial_registry");
	script->GetTable(-10001);
	if (!script->IsTable(-1))
	{
		script->Pop(1);
		if (LoadResourceScript_004B7720(interpreter, 0x4a5e8ef6, "tutorial_registry.lua"))
			return false;
		script->PushString("tutorial_registry");
		script->GetTable(-10001);
		if (!script->IsTable(-1))
			return false;
	}
	regionDirs.clear();
	{
		cRZString maxisland_004B7720("maxisland");
		long key = 0;
		regionDirs[key] = maxisland_004B7720;
	}
	script->PushString("default_regions");
	script->GetTable(-2);
	script->PushNil();
	while (script->Next(-2))
	{
		long region = (long)script->ToNumber(-2);
		if (script->IsTable(-1))
		{
			script->PushString("region_dir");
			script->GetTable(-2);
			if (script->IsString(-1))
			{
				cRZString directory(script->ToString(-1));
				directory.MakeLower();
				regionDirs[region] = directory;
			}
			script->Pop(1);
		}
		script->Pop(1);
	}
	script->Pop(1);
	tutorials.clear();
	script->PushString("tutorials");
	script->GetTable(-2);
	script->PushNil();
	while (script->Next(-2))
	{
		sTutorialEntry_004B7720 entry;
		entry.id = (int)script->ToNumber(-2);
		entry.isValid = true;
		if (script->IsTable(-1))
		{
			script->PushString("order");
			script->GetTable(-2);
			entry.order = (int)script->ToNumber(-1);
			script->Pop(1);
			script->PushString("task_first");
			script->GetTable(-2);
			entry.firstTask = (int)script->ToNumber(-1);
			script->Pop(1);
			script->PushString("task_count");
			script->GetTable(-2);
			entry.taskCount = (int)script->ToNumber(-1);
			script->Pop(1);
			script->PushString("region_dir");
			script->GetTable(-2);
			if (script->IsString(-1))
			{
				cRZString directory(script->ToString(-1));
				directory.MakeLower();
				entry.regionDir = directory;
			}
			script->Pop(1);
			TutorialList_004B7720 &list = tutorials[entry.regionDir];
			if (list.empty() || list.front().order >= entry.order)
				list.push_front(entry);
			else if (list.back().order < entry.order)
				list.push_back(entry);
			else
			{
				TutorialList_004B7720::iterator it = list.begin();
				while (it != list.end())
				{
					if (it->order >= entry.order)
					{
						list.insert(it, entry);
						break;
					}
					++it;
				}
			}
		}
		script->Pop(1);
	}
	int *tutorialIds = gSC4App_004B7720->GetPreferences()->tutorialIds;
	bool isDirty = false;
	for (int i = 0; i < 256; i++)
	{
		if (tutorialIds[i])
		{
			sTutorialEntry_004B7720 *entry = FindTutorial_004B7720(tutorialIds[i]);
			if (entry)
				entry->isValid = false;
			else
				tutorialIds[i] = 0;
			isDirty = tutorialIds[i] != 0;
		}
	}
	if (isDirty)
		gSC4App_004B7720->SavePreferences();
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
