// cSCLua::GDRExchangeExtention (Mac name): Lua C function that reads or writes one exported property of a game object. Upvalue 1 is
// the registry that knows the object, 2 the property key, 3 the owning Lua host. With an
// argument on the stack the value is converted to a variant and stored; without one the
// property is read and pushed. Always reports one result. (Interface names are inferred.)
#define GZ_UNKNOWN_NOVTABLE
#include <string>
#include "gzcom.h"

class __declspec(novtable) cIGZString : public cIGZUnknown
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
	cRZString(const char *src) : std::string(src), refCount(0) {}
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

class cRZVariant   // TODO(layout): the cIGZVariant interface is not declared; only the calls used here
{
public:
	cRZVariant();                              // 0x009166D4
	~cRZVariant();                             // 0x00915EB5
	uint32_t GetType() const { return type; }
	void SetValBool(bool value);               // 0x00916657
	void SetValFloat64(double value);          // 0x009166AA
	void SetValString(const cIGZString &src);  // 0x009166CF
	void SetValUnknown(cIGZUnknown *src);      // 0x0091663F
	bool GetValBool() const;                   // 0x0091559F
	double GetValFloat64() const;              // 0x00915694
	cIGZUnknown *GetValUnknown();              // 0x009157A3
	bool GetValString(cIGZString &out) const;  // 0x00917ADB
private:
	void *vtable;
	uint32_t value[2];
	uint16_t count;
	uint16_t type;
	uint32_t refCount;
};

struct lua_State;
typedef int (__cdecl *lua_CFunction)(lua_State *);
extern const char *kLuaEntryKey;   // 0x00B12270

enum { kLuaTypeNil = 0, kLuaTypeBoolean = 1, kLuaTypeNumber = 3, kLuaTypeString = 4, kLuaTypeTable = 5 };
enum { kLuaRegistryIndex = -10000 };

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
class cISC4GameDataRegistry   // TODO(layout)
{
public:
	virtual void vfn_0x0(); virtual void vfn_0x4(); virtual void vfn_0x8(); virtual void vfn_0xc();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20();
	virtual void *GetKeyForObject(cIGZUnknown *object);   // +0x24
	virtual cIGZUnknown *GetObject(void *key);   // +0x28
	virtual void vfn_0x2c();
	virtual bool IsValid(void *key);   // +0x30
	virtual bool IsObject(void *key);   // +0x34
	virtual void vfn_0x38();
	virtual void Exchange(void *key, cRZVariant *value, bool store);   // +0x3c
};
struct cSCLua   // TODO(layout)
{
	char pad_0x0[8];
	cIGZLua5Thread lua;   // +0x08
};

#pragma code_seg(".text$00880F50")
int __cdecl LuaExchangeProperty(lua_State *L)
{
	cIGZLua5Thread *thread = reinterpret_cast<cIGZLua5Thread **>(L)[-1];
	cISC4GameDataRegistry *registry = static_cast<cISC4GameDataRegistry *>(thread->ToUserData(thread->UpValueIndex(1)));
	void *key = thread->ToUserData(thread->UpValueIndex(2));
	cSCLua *host = static_cast<cSCLua *>(thread->ToUserData(thread->UpValueIndex(3)));
	if (registry->IsValid(key))
	{
		bool store = thread->GetTop() > 0;
		cRZVariant value;
		if (store)
		{
			switch (thread->Type(1))
			{
			case kLuaTypeString:
				value.SetValString(cRZString(thread->ToString(1)));
				break;
			case kLuaTypeBoolean:
				value.SetValBool(thread->ToBoolean(1));
				break;
			case kLuaTypeNumber:
				value.SetValFloat64(thread->ToNumber(1));
				break;
			case kLuaTypeTable:
			{
				cIGZUnknown *object = 0;
				thread->PushString(kLuaEntryKey);
				thread->RawGet(1);
				void *objectKey = thread->ToUserData(-1);
				if (objectKey && registry->IsValid(objectKey) && registry->IsObject(objectKey))
					object = registry->GetObject(objectKey);
				value.SetValUnknown(object);
				thread->Pop(1);
				break;
			}
			case kLuaTypeNil:
				value.SetValUnknown(0);
				break;
			default:
				value.SetValFloat64(0.0);
				break;
			}
		}
		registry->Exchange(key, &value, store);
		if (!store)
		{
			uint32_t type = value.GetType();
			cRZString text;
			switch (type)
			{
			case 1:
				thread->PushBoolean(value.GetValBool());
				break;
			case 2: case 3: case 4: case 5: case 6: case 7: case 8:
			case 9: case 10: case 11: case 12: case 13: case 14:
				thread->PushNumber(value.GetValFloat64());
				break;
			case 16:
			{
				void *objectKey = registry->GetKeyForObject(value.GetValUnknown());
				if (objectKey)
				{
					cIGZLua5Thread *hostLua = &host->lua;
					hostLua->PushLightUserData(objectKey);
					hostLua->RawGet(kLuaRegistryIndex);
					hostLua->XMove(L, 1);
				}
				else
					thread->PushNil();
				break;
			}
			default:
				value.GetValString(text);
				thread->PushString(text.ToChar());
				break;
			}
		}
	}
	return 1;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
