#include <string.h>
#include <string>
#include <vector>
#include "cRZAutoRefCount.h"
typedef unsigned int uint32_t;
class cIGZUnknown { public: virtual bool QueryInterface(uint32_t riid, void **ppvObj) = 0; virtual uint32_t AddRef() = 0; virtual uint32_t Release() = 0; };

class cIGZString : public cIGZUnknown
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
	cRZString();   // 0x578390
	cRZString(const char *src);   // 0x408480
	cRZString(const cRZString &src, uint32_t position = 0, uint32_t count = (uint32_t)-1) : std::string(src, position, count), refCount(0) {}
	cRZString(const std::string &src) : std::string(src), refCount(0) {}
	cRZString &operator=(const cRZString &src) { std::string::operator=(src); return *this; }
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


struct cIGZVariant : cIGZUnknown
{
	virtual int GetType() const;               // +0x0c
	virtual void vfn_0x10_008B5B70(); virtual void vfn_0x14_008B5B70(); virtual void vfn_0x18_008B5B70(); virtual void vfn_0x1c_008B5B70(); virtual void vfn_0x20_008B5B70();
	virtual bool GetValBool() const;           // +0x24
	virtual void vfn_0x28_008B5B70(); virtual void vfn_0x2c_008B5B70(); virtual void vfn_0x30_008B5B70(); virtual void vfn_0x34_008B5B70(); virtual void vfn_0x38_008B5B70(); virtual void vfn_0x3c_008B5B70(); virtual void vfn_0x40_008B5B70(); virtual void vfn_0x44_008B5B70(); virtual void vfn_0x48_008B5B70(); virtual void vfn_0x4c_008B5B70(); virtual void vfn_0x50_008B5B70(); virtual void vfn_0x54_008B5B70(); virtual void vfn_0x58_008B5B70(); virtual void vfn_0x5c_008B5B70(); virtual void vfn_0x60_008B5B70(); virtual void vfn_0x64_008B5B70(); virtual void vfn_0x68_008B5B70(); virtual void vfn_0x6c_008B5B70(); virtual void vfn_0x70_008B5B70(); virtual void vfn_0x74_008B5B70(); virtual void vfn_0x78_008B5B70(); virtual void vfn_0x7c_008B5B70(); virtual void vfn_0x80_008B5B70(); virtual void vfn_0x84_008B5B70(); virtual void vfn_0x88_008B5B70(); virtual void vfn_0x8c_008B5B70(); virtual void vfn_0x90_008B5B70(); virtual void vfn_0x94_008B5B70(); virtual void vfn_0x98_008B5B70();
	virtual double GetAsFloat64() const;       // +0x9c
	virtual void vfn_0xa0_008B5B70(); virtual void vfn_0xa4_008B5B70(); virtual void vfn_0xa8_008B5B70(); virtual void vfn_0xac_008B5B70(); virtual void vfn_0xb0_008B5B70(); virtual void vfn_0xb4_008B5B70(); virtual void vfn_0xb8_008B5B70(); virtual void vfn_0xbc_008B5B70(); virtual void vfn_0xc0_008B5B70(); virtual void vfn_0xc4_008B5B70(); virtual void vfn_0xc8_008B5B70(); virtual void vfn_0xcc_008B5B70(); virtual void vfn_0xd0_008B5B70(); virtual void vfn_0xd4_008B5B70(); virtual void vfn_0xd8_008B5B70();
	virtual bool GetValString(cIGZString &dest) const;   // +0xdc
};
class cRZVariant
{
public:
	cRZVariant();                              // 0x9166D4
	virtual ~cRZVariant();                     // 0x915EB5
	virtual void SetValBool(bool value);       // 0x916657
	virtual void SetValFloat64(double value);  // 0x9166AA
	virtual void SetValString(const cIGZString &value);   // 0x9166CF
private:
	char pad_0x04[0x10];
};
struct lua_State_008B5B70;
struct cSCLua_008B5B70
{
	virtual void vfn_0x00_008B5B70(); virtual void vfn_0x04_008B5B70(); virtual void vfn_0x08_008B5B70(); virtual void vfn_0x0c_008B5B70(); virtual void vfn_0x10_008B5B70(); virtual void vfn_0x14_008B5B70(); virtual void vfn_0x18_008B5B70(); virtual void vfn_0x1c_008B5B70(); virtual void vfn_0x20_008B5B70(); virtual void vfn_0x24_008B5B70(); virtual void vfn_0x28_008B5B70(); virtual void vfn_0x2c_008B5B70(); virtual void vfn_0x30_008B5B70(); virtual void vfn_0x34_008B5B70();
	virtual int GetTop();            // +0x38
	virtual void vfn_0x3c_008B5B70(); virtual void vfn_0x40_008B5B70(); virtual void vfn_0x44_008B5B70(); virtual void vfn_0x48_008B5B70(); virtual void vfn_0x4c_008B5B70(); virtual void vfn_0x50_008B5B70(); virtual void vfn_0x54_008B5B70(); virtual void vfn_0x58_008B5B70();
	virtual int Type(int index);       // +0x5c
	virtual void vfn_0x60_008B5B70(); virtual void vfn_0x64_008B5B70(); virtual void vfn_0x68_008B5B70(); virtual void vfn_0x6c_008B5B70(); virtual void vfn_0x70_008B5B70(); virtual void vfn_0x74_008B5B70(); virtual void vfn_0x78_008B5B70(); virtual void vfn_0x7c_008B5B70(); virtual void vfn_0x80_008B5B70(); virtual void vfn_0x84_008B5B70(); virtual void vfn_0x88_008B5B70(); virtual void vfn_0x8c_008B5B70(); virtual void vfn_0x90_008B5B70(); virtual void vfn_0x94_008B5B70(); virtual void vfn_0x98_008B5B70(); virtual void vfn_0x9c_008B5B70(); virtual void vfn_0xa0_008B5B70();
	virtual double ToNumber(int index);       // +0xa4
	virtual bool ToBoolean(int index);           // +0xa8
	virtual const char *ToString(int index);  // +0xac
	virtual void vfn_0xb0_008B5B70(); virtual void vfn_0xb4_008B5B70();
	virtual void *ToUserData(int index);       // +0xb8
	virtual void vfn_0xbc_008B5B70();
	virtual void PushNil();                // +0xc0
	virtual void PushNumber(double value);     // +0xc4
	virtual void vfn_0xc8_008B5B70();
	virtual void PushString(const char *value);   // +0xcc
	virtual void vfn_0xd0_008B5B70();
	virtual void PushBoolean(bool value);         // +0xd4
	virtual void vfn_0xd8_008B5B70(); virtual void vfn_0xdc_008B5B70(); virtual void vfn_0xe0_008B5B70(); virtual void vfn_0xe4_008B5B70(); virtual void vfn_0xe8_008B5B70(); virtual void vfn_0xec_008B5B70(); virtual void vfn_0xf0_008B5B70(); virtual void vfn_0xf4_008B5B70(); virtual void vfn_0xf8_008B5B70(); virtual void vfn_0xfc_008B5B70(); virtual void vfn_0x100_008B5B70(); virtual void vfn_0x104_008B5B70(); virtual void vfn_0x108_008B5B70(); virtual void vfn_0x10c_008B5B70(); virtual void vfn_0x110_008B5B70(); virtual void vfn_0x114_008B5B70(); virtual void vfn_0x118_008B5B70(); virtual void vfn_0x11c_008B5B70(); virtual void vfn_0x120_008B5B70(); virtual void vfn_0x124_008B5B70(); virtual void vfn_0x128_008B5B70(); virtual void vfn_0x12c_008B5B70(); virtual void vfn_0x130_008B5B70(); virtual void vfn_0x134_008B5B70(); virtual void vfn_0x138_008B5B70(); virtual void vfn_0x13c_008B5B70(); virtual void vfn_0x140_008B5B70(); virtual void vfn_0x144_008B5B70();
	virtual int GetUpValueIndex(int n);     // +0x148
};
// The argument and result lists handed to the bound command.
struct cIGZCommandParameters_008B5B70
{
	virtual void vfn_0x00_008B5B70(); virtual uint32_t AddRef(); virtual uint32_t Release(); virtual void vfn_0x0c_008B5B70();
	virtual void Clear(int value);             // +0x10
	virtual void vfn_0x14_008B5B70();
	virtual cIGZVariant *GetValue(int key);    // +0x18
	virtual void SetValue(int key, const cRZVariant &value);   // +0x1c
	virtual void vfn_0x20_008B5B70(); virtual void vfn_0x24_008B5B70(); virtual void vfn_0x28_008B5B70(); virtual void vfn_0x2c_008B5B70(); virtual void vfn_0x30_008B5B70();
	virtual int GetFirstKey();                 // +0x34
	virtual int GetNextKey(int key);           // +0x38
};
struct cIGZCommandServer_008B5B70
{
	virtual void vfn_0x00_008B5B70(); virtual uint32_t AddRef(); virtual uint32_t Release(); virtual void vfn_0x0c_008B5B70(); virtual void vfn_0x10_008B5B70(); virtual void vfn_0x14_008B5B70(); virtual void vfn_0x18_008B5B70(); virtual void vfn_0x1c_008B5B70(); virtual void vfn_0x20_008B5B70(); virtual void vfn_0x24_008B5B70(); virtual void vfn_0x28_008B5B70(); virtual void vfn_0x2c_008B5B70(); virtual void vfn_0x30_008B5B70(); virtual void vfn_0x34_008B5B70(); virtual void vfn_0x38_008B5B70(); virtual void vfn_0x3c_008B5B70(); virtual void vfn_0x40_008B5B70(); virtual void vfn_0x44_008B5B70(); virtual void vfn_0x48_008B5B70(); virtual void vfn_0x4c_008B5B70();
	virtual int ExecuteCommand(int commandId, cIGZCommandParameters_008B5B70 *arguments, cIGZCommandParameters_008B5B70 *results);   // +0x50
};
struct sCommandEntry_008B5B70 { int commandId; cRZString name; char pad_0x18[0x14]; };
struct cGZLua5CommandGenerator_008B5B70
{
	char pad_0x00[0x10];
	cSCLua_008B5B70 *script;                            // +0x10
	std::vector<sCommandEntry_008B5B70> commands;       // +0x14
	char pad_0x20[0x18];
	cRZAutoRefCount<cIGZCommandParameters_008B5B70> arguments;   // +0x38
	cRZAutoRefCount<cIGZCommandParameters_008B5B70> results;     // +0x3c
	cRZAutoRefCount<cIGZCommandServer_008B5B70> server;          // +0x40
};
// Registered by 008B6A00, which passes the command index, this object and its script object as the three bound values.
// The script object is stored in the word in front of the interpreter state.
inline cSCLua_008B5B70 *GetScriptObject_008B5B70(lua_State_008B5B70 *state) { return reinterpret_cast<cSCLua_008B5B70 **>(state)[-1]; }

#pragma code_seg(".text$008B5B70")
int CallBoundCommand_008B5B70(lua_State_008B5B70 *state)
{
	cSCLua_008B5B70 *lua = GetScriptObject_008B5B70(state);
	cGZLua5CommandGenerator_008B5B70 *generator = static_cast<cGZLua5CommandGenerator_008B5B70 *>(lua->ToUserData(lua->GetUpValueIndex(2)));
	void *script = lua->ToUserData(lua->GetUpValueIndex(3));
	int resultCount = 0;
	if (generator && generator->server && script == generator->script)
	{
		int index = (int)lua->ToNumber(lua->GetUpValueIndex(1));
		if (index < (int)generator->commands.size() && index >= 0)
		{
			sCommandEntry_008B5B70 &command = generator->commands[index];
			generator->arguments->Clear(0);
			generator->results->Clear(0);
			int argumentCount = lua->GetTop();
			for (int i = 1; i <= argumentCount; ++i)
			{
				cRZVariant value;
				switch (lua->Type(i))
				{
				case 1:
					value.SetValBool(lua->ToBoolean(i));
					break;
				case 3:
					value.SetValFloat64(lua->ToNumber(i));
					break;
				case 4:
					value.SetValString(cRZString(lua->ToString(i)));
					break;
				default:
					value.SetValFloat64(0.0);
					break;
				}
				generator->arguments->SetValue(i - 1, value);
			}
			int commandResult = generator->server->ExecuteCommand(command.commandId, generator->arguments, generator->results);
			lua->PushNumber(commandResult);
			resultCount = 1;
			cRZString text;
			int key = generator->results->GetFirstKey();
			while (key != -1)
			{
				if (key != 0x2b999d2b)
				{
					cIGZVariant *result = generator->results->GetValue(key);
					if (result)
					{
						switch (result->GetType())
						{
						case 1:
							lua->PushBoolean(result->GetValBool());
							++resultCount;
							break;
						case 2: case 3: case 4: case 5: case 6: case 7: case 8:
						case 9: case 10: case 11: case 12: case 13: case 14:
							lua->PushNumber(result->GetAsFloat64());
							++resultCount;
							break;
						default:
							result->GetValString(text);
							lua->PushString(text.ToChar());
							++resultCount;
							break;
						}
					}
					else
					{
						lua->PushNil();
						++resultCount;
					}
				}
				key = generator->results->GetNextKey(key);
			}
		}
	}
	if (resultCount == 0)
	{
		lua->PushNumber(2.0);
		return 1;
	}
	return resultCount;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
