// cSCLua::OnGameDataRegistryNotification: keeps the Lua side in step with the game data
// registry. An added entry (3) goes into its parent's Lua table under its name: an object as
// a new table, any other entry as a C closure that calls the method or reads and writes the
// property; for the root the new table is the global `sc4game`. A removed entry (2) is set
// to nil in its parent's table, and the tables of it and of every object below it are dropped
// from the Lua registry. A reset (1), or removing the root, clears the global, drops every
// object's table and forces a garbage collection. An object's table is kept in the Lua registry under the entry itself.
// (Names of the interface methods are inferred.)
struct lua_State;
typedef int (__cdecl *lua_CFunction)(lua_State *);

enum { kLuaTypeTable = 5, kLuaGlobalsIndex = -10001, kLuaRegistryIndex = -10000 };

class cIGZLua5Thread   // TODO(layout): only the slots used here are named
{
public:
	virtual void vfn_0x0(); virtual void vfn_0x4(); virtual void vfn_0x8(); virtual void vfn_0xc();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
	virtual void vfn_0x30(); virtual void vfn_0x34();
	virtual int GetTop();   // +0x38
	virtual void SetTop(int index);   // +0x3c
	virtual void PushValue(int index);   // +0x40
	virtual void vfn_0x44(); virtual void vfn_0x48();
	virtual void Pop(int count);   // +0x4c
	virtual void vfn_0x50();
	virtual void XMove(lua_State *to, int count);   // +0x54
	virtual void vfn_0x58();
	virtual int Type(int index);   // +0x5c
	virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
	virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78(); virtual void vfn_0x7c();
	virtual void vfn_0x80(); virtual void vfn_0x84(); virtual void vfn_0x88(); virtual void vfn_0x8c();
	virtual void vfn_0x90(); virtual void vfn_0x94(); virtual void vfn_0x98(); virtual void vfn_0x9c();
	virtual void vfn_0xa0();
	virtual double ToNumber(int index);   // +0xa4
	virtual bool ToBoolean(int index);   // +0xa8
	virtual const char *ToString(int index);   // +0xac
	virtual void vfn_0xb0(); virtual void vfn_0xb4();
	virtual void *ToUserData(int index);   // +0xb8
	virtual void vfn_0xbc();
	virtual void PushNil();   // +0xc0
	virtual void PushNumber(double value);   // +0xc4
	virtual void vfn_0xc8();
	virtual void PushString(const char *text);   // +0xcc
	virtual void PushCClosure(lua_CFunction function, int upvalueCount);   // +0xd0
	virtual void PushBoolean(bool value);   // +0xd4
	virtual void PushLightUserData(void *data);   // +0xd8
	virtual void vfn_0xdc();
	virtual void NewTable();   // +0xe0
	virtual void GetTable(int index);   // +0xe4
	virtual void RawGet(int index);   // +0xe8
	virtual void vfn_0xec(); virtual void vfn_0xf0(); virtual void vfn_0xf4(); virtual void vfn_0xf8();
	virtual void vfn_0xfc(); virtual void vfn_0x100();
	virtual void RawSet(int index);   // +0x104
	virtual void vfn_0x108(); virtual void vfn_0x10c(); virtual void vfn_0x110(); virtual void vfn_0x114();
	virtual void vfn_0x118(); virtual void vfn_0x11c(); virtual void vfn_0x120(); virtual void vfn_0x124();
	virtual void vfn_0x128(); virtual void vfn_0x12c(); virtual void vfn_0x130(); virtual void vfn_0x134();
	virtual void vfn_0x138(); virtual void vfn_0x13c(); virtual void vfn_0x140(); virtual void vfn_0x144();
	virtual int UpValueIndex(int n);   // +0x148
};
class cIGZString   // only ToChar is used here
{
public:
	virtual void vfn_0x0(); virtual void vfn_0x4(); virtual void vfn_0x8(); virtual void vfn_0xc();
	virtual void vfn_0x10();
	virtual const char *ToChar() const;   // +0x14
};
class cISC4GameDataRegistry;
class cISCLua;
struct sRegistryCallbackContext
{
	cISCLua *lua;
	cISC4GameDataRegistry *registry;
};
typedef bool (*RegistryCallback)(int id, sRegistryCallbackContext *context);
enum { kEntryIsMethod = 1 };   // entry flag

class cISCLua   // the interface at +0x1C of cSCLua
{
public:
	virtual void vfn_0x0(); virtual void vfn_0x4(); virtual void vfn_0x8();
	virtual cIGZLua5Thread *GetThread();   // +0xc
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
	virtual void SetGCThreshold(int kilobytes);   // +0x30
};
class cISC4GameDataRegistry
{
public:
	virtual void vfn_0x0(); virtual void vfn_0x4(); virtual void vfn_0x8(); virtual void vfn_0xc();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
	virtual void vfn_0x30();
	virtual bool IsObject(int id);   // +0x34
	virtual const cIGZString *GetName(int id);   // +0x38
	virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
	virtual bool HasFlags(int id, int flags);   // +0x4c
	virtual void *GetParent(int id);   // +0x50
	virtual int GetRootID();   // +0x54
	virtual void ForEach(int id, RegistryCallback callback, sRegistryCallbackContext *context);   // +0x58, the entry itself and everything below it
};
class cISC4GameDataRegistryNotification
{
public:
	enum eNotificationType { kReset = 1, kEntryRemoved = 2, kEntryAdded = 3 };
	virtual void vfn_0x0(); virtual void vfn_0x4(); virtual void vfn_0x8();
	virtual void OnGameDataRegistryNotification(cISC4GameDataRegistry *registry, eNotificationType type, int id);
};

class cSCLuaBase0 { public: virtual void vfn_0x0(); int refCount; };
class cSCLuaThread : public cIGZLua5Thread { char pad_0x4[0x10]; };                 // +0x08
class cSCLuaMain : public cISCLua { char pad_0x4[0x20]; };              // +0x1c
class cISCLuaIface40 { public: virtual void vfn_0x0(); };                           // +0x40

class cSCLua : public cSCLuaBase0, public cSCLuaThread, public cSCLuaMain,
	public cISCLuaIface40, public cISC4GameDataRegistryNotification
{
public:
	virtual void OnGameDataRegistryNotification(cISC4GameDataRegistry *registry, eNotificationType type, int id);
};

extern const char *kLuaRootTableName;    // 0x00B1226C
extern const char *kLuaEntryKey;         // 0x00B12270
bool RemoveLuaEntry(int id, sRegistryCallbackContext *context);   // 0x00880710
int LuaCallScriptMethod(lua_State *L);       // 0x00881260
int LuaExchangeProperty(lua_State *L);       // 0x00880F50

#pragma code_seg(".text$00881650")
void cSCLua::OnGameDataRegistryNotification(cISC4GameDataRegistry *registry, eNotificationType type, int id)
{
	int top = GetTop();
	sRegistryCallbackContext rootContext;
	sRegistryCallbackContext entryContext;
	switch (type)
	{
	case kEntryAdded:
		if (id == registry->GetRootID())
		{
			NewTable();
			PushString(kLuaRootTableName);
			PushValue(-2);
			RawSet(kLuaGlobalsIndex);
			PushLightUserData(reinterpret_cast<void *>(id));
			PushValue(-2);
			RawSet(kLuaRegistryIndex);
		}
		else
		{
			void *parent = registry->GetParent(id);
			PushLightUserData(parent);
			RawGet(kLuaRegistryIndex);
			if (Type(-1) == kLuaTypeTable)
			{
				const char *name = registry->GetName(id)->ToChar();
				if (name && *name)
					PushString(name);
				else
					PushLightUserData(reinterpret_cast<void *>(id));
				if (registry->IsObject(id))
				{
					NewTable();
					PushString(kLuaEntryKey);
					PushLightUserData(reinterpret_cast<void *>(id));
					RawSet(-3);
					PushLightUserData(reinterpret_cast<void *>(id));
					PushValue(-2);
					RawSet(kLuaRegistryIndex);
				}
				else
				{
					lua_CFunction function = registry->HasFlags(id, kEntryIsMethod) ? LuaCallScriptMethod : LuaExchangeProperty;
					PushLightUserData(registry);
					PushLightUserData(reinterpret_cast<void *>(id));
					PushLightUserData(this);
					PushCClosure(function, 3);
				}
				RawSet(-3);
			}
		}
		break;
	case kEntryRemoved:
		if (id != registry->GetRootID())
		{
			void *parent = registry->GetParent(id);
			PushLightUserData(parent);
			RawGet(kLuaRegistryIndex);
			if (Type(-1) == kLuaTypeTable)
			{
				const char *name = registry->GetName(id)->ToChar();
				if (name && *name)
					PushString(name);
				else
					PushLightUserData(reinterpret_cast<void *>(id));
				PushNil();
				RawSet(-3);
				if (registry->IsObject(id))
				{
					cISCLua *thisLua = this;
					entryContext.lua = thisLua;
					entryContext.registry = registry;
					registry->ForEach(id, RemoveLuaEntry, &entryContext);
				}
			}
			break;
		}
		// the root itself: fall through and reset everything
	case kReset:
	{
		PushString(kLuaRootTableName);
		PushNil();
		RawSet(kLuaGlobalsIndex);
		cISCLua *thisLua = this;
		rootContext.lua = thisLua;
		rootContext.registry = registry;
		registry->ForEach(registry->GetRootID(), RemoveLuaEntry, &rootContext);
		SetGCThreshold(0);   // collects at once
		break;
	}
	}
	SetTop(top);
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
