// Lua C function that calls a method exported by a game object. Upvalue 1 is the registry
// that knows the object, 2 the method key, 3 the owning Lua host with its argument and
// result lists. The Lua arguments become variants, the method is called and every result
// is pushed back, except the status parameter. Returns the number of results.
// (Interface names are inferred.)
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
	void SetValBool(bool value);               // 0x00916657
	void SetValFloat64(double value);          // 0x009166AA
	void SetValString(const cIGZString &src);  // 0x009166CF
	void SetValUnknown(cIGZUnknown *src);      // 0x0091663F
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
class cIGZVariant   // TODO(layout)
{
public:
	virtual void vfn_0x0(); virtual void vfn_0x4(); virtual void vfn_0x8();
	virtual int GetType();   // +0xc
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20();
	virtual bool GetValBool();   // +0x24
	virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34();
	virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44();
	virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54();
	virtual void vfn_0x58(); virtual void vfn_0x5c(); virtual void vfn_0x60(); virtual void vfn_0x64();
	virtual void vfn_0x68(); virtual void vfn_0x6c(); virtual void vfn_0x70(); virtual void vfn_0x74();
	virtual void vfn_0x78(); virtual void vfn_0x7c(); virtual void vfn_0x80(); virtual void vfn_0x84();
	virtual void vfn_0x88(); virtual void vfn_0x8c(); virtual void vfn_0x90(); virtual void vfn_0x94();
	virtual void vfn_0x98();
	virtual double GetValFloat64();   // +0x9c
	virtual void vfn_0xa0(); virtual void vfn_0xa4(); virtual void vfn_0xa8(); virtual void vfn_0xac();
	virtual void vfn_0xb0(); virtual void vfn_0xb4(); virtual void vfn_0xb8(); virtual void vfn_0xbc();
	virtual void vfn_0xc0(); virtual void vfn_0xc4(); virtual void vfn_0xc8(); virtual void vfn_0xcc();
	virtual void vfn_0xd0(); virtual void vfn_0xd4(); virtual void vfn_0xd8();
	virtual void GetValString(cIGZString &out);   // +0xdc
	virtual void vfn_0xe0(); virtual void vfn_0xe4(); virtual void vfn_0xe8();
	virtual cIGZUnknown *GetValUnknown();   // +0xec
};
class cIGZCommandParameterSet   // TODO(layout)
{
public:
	virtual void vfn_0x0(); virtual void vfn_0x4(); virtual void vfn_0x8(); virtual void vfn_0xc();
	virtual void SetParameterCount(uint32_t count);   // +0x10
	virtual void vfn_0x14();
	virtual cIGZVariant *GetParameter(uint32_t id);   // +0x18
	virtual void SetParameter(uint32_t id, cRZVariant *value);   // +0x1c
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
	virtual void vfn_0x30();
	virtual uint32_t GetFirstParameterID();   // +0x34
	virtual uint32_t GetNextParameterID(uint32_t id);   // +0x38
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
	virtual void vfn_0x38(); virtual void vfn_0x3c();
	virtual void Call(void *method, cIGZCommandParameterSet *arguments, cIGZCommandParameterSet *results);   // +0x40
};
const uint32_t kStatusParameterID = 0x2B999D2B;   // the key of cGZCommandParameterSet::SetStatusParameterValue

struct cSCLua   // TODO(layout)
{
	char pad_0x0[8];
	cIGZLua5Thread lua;           // +0x08
	char pad_0xc[0x4c - 0xc];
	cIGZCommandParameterSet *arguments;    // +0x4c
	cIGZCommandParameterSet *results;      // +0x50
};

#pragma code_seg(".text$00881260")
int __cdecl LuaCallScriptMethod(lua_State *L)
{
	cIGZLua5Thread *thread = reinterpret_cast<cIGZLua5Thread **>(L)[-1];
	cISC4GameDataRegistry *registry = static_cast<cISC4GameDataRegistry *>(thread->ToUserData(thread->UpValueIndex(1)));
	void *method = thread->ToUserData(thread->UpValueIndex(2));
	cSCLua *host = static_cast<cSCLua *>(thread->ToUserData(thread->UpValueIndex(3)));
	if (registry->IsValid(method))
	{
		host->arguments->SetParameterCount(0);
		host->results->SetParameterCount(0);
		int argumentCount = thread->GetTop();
		for (int i = 1; i <= argumentCount; i++)
		{
			cRZVariant value;
			switch (thread->Type(i))
			{
			case kLuaTypeString:
				value.SetValString(cRZString(thread->ToString(i)));
				break;
			case kLuaTypeBoolean:
				value.SetValBool(thread->ToBoolean(i));
				break;
			case kLuaTypeNumber:
				value.SetValFloat64(thread->ToNumber(i));
				break;
			case kLuaTypeTable:
			{
				cIGZUnknown *object = 0;
				thread->PushString(kLuaEntryKey);
				thread->RawGet(i);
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
			host->arguments->SetParameter(i - 1, &value);
		}

		registry->Call(method, host->arguments, host->results);
		cRZString text;
		int count = 0;
		for (uint32_t id = host->results->GetFirstParameterID(); id != 0xFFFFFFFF; id = host->results->GetNextParameterID(id))
		{
			if (id == kStatusParameterID)
				continue;
			cIGZVariant *result = host->results->GetParameter(id);
			if (result)
			{
				switch (result->GetType())
				{
				case 1:
					thread->PushBoolean(result->GetValBool());
					count++;
					break;
				case 2: case 3: case 4: case 5: case 6: case 7: case 8:
				case 9: case 10: case 11: case 12: case 13: case 14:
					thread->PushNumber(result->GetValFloat64());
					count++;
					break;
				case 16:
				{
					void *objectKey = registry->GetKeyForObject(result->GetValUnknown());
					if (objectKey)
					{
						cIGZLua5Thread *hostLua = &host->lua;
						hostLua->PushLightUserData(objectKey);
						hostLua->RawGet(kLuaRegistryIndex);
						hostLua->XMove(L, 1);
					}
					else
						thread->PushNil();
					count++;
					break;
				}
				default:
					result->GetValString(text);
					thread->PushString(text.ToChar());
					count++;
					break;
				}
			}
			else
			{
				thread->PushNil();
				count++;
			}
		}

		return count;
	}
	return 0;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
