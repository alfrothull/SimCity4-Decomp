#include <string.h>
#include <string>
#include <vector>
#include "cIGZLua5Thread.h"
#include "cRZAutoRefCount.h"
#include "cIGZCommandParameterSet.h"
#include "cIGZCommandServer.h"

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
// The argument and result lists handed to the bound command.
struct sCommandEntry_008B5B70 { int commandId; cRZString name; char pad_0x18[0x14]; };
struct cGZLua5CommandGenerator_008B5B70
{
	char pad_0x00[0x10];
	cIGZLua5Thread *script;                            // +0x10
	std::vector<sCommandEntry_008B5B70> commands;       // +0x14
	char pad_0x20[0x18];
	cRZAutoRefCount<cIGZCommandParameterSet> arguments;   // +0x38
	cRZAutoRefCount<cIGZCommandParameterSet> results;     // +0x3c
	cRZAutoRefCount<cIGZCommandServer> server;          // +0x40
};
// Registered by 008B6A00, which passes the command index, this object and its script object as the three bound values.
// The script object is stored in the word in front of the interpreter state.
inline cIGZLua5Thread *GetScriptObject_008B5B70(lua_State *state) { return reinterpret_cast<cIGZLua5Thread **>(state)[-1]; }

#pragma code_seg(".text$008B5B70")
int CallBoundCommand_008B5B70(lua_State *state)
{
	cIGZLua5Thread *lua = GetScriptObject_008B5B70(state);
	cGZLua5CommandGenerator_008B5B70 *generator = static_cast<cGZLua5CommandGenerator_008B5B70 *>(lua->ToUserData(lua->GetUpValueIndex(2)));
	void *script = lua->ToUserData(lua->GetUpValueIndex(3));
	int resultCount = 0;
	if (generator && generator->server && script == generator->script)
	{
		int index = (int)lua->ToNumber(lua->GetUpValueIndex(1));
		if (index < (int)generator->commands.size() && index >= 0)
		{
			sCommandEntry_008B5B70 &command = generator->commands[index];
			generator->arguments->SetParameterCount(0);
			generator->results->SetParameterCount(0);
			int argumentCount = lua->GetTop();
			for (int i = 1; i <= argumentCount; ++i)
			{
				cRZVariant value;
				switch (lua->Type(i))
				{
				case cIGZLua5Thread::LuaTypeBoolean:
					value.SetValBool(lua->ToBoolean(i));
					break;
				case cIGZLua5Thread::LuaTypeNumber:
					value.SetValFloat64(lua->ToNumber(i));
					break;
				case cIGZLua5Thread::LuaTypeString:
					value.SetValString(cRZString(lua->ToString(i)));
					break;
				default:
					value.SetValFloat64(0.0);
					break;
				}
				generator->arguments->SetParameter(i - 1, reinterpret_cast<const cIGZVariant &>(value));
			}
			int commandResult = generator->server->ExecuteCommand(command.commandId, generator->arguments, generator->results);
			lua->PushNumber(commandResult);
			resultCount = 1;
			cRZString text;
			int key = generator->results->GetFirstParameterID();
			while (key != -1)
			{
				if (key != 0x2b999d2b)
				{
					cIGZVariant *result = generator->results->GetParameter(key);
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
				key = generator->results->GetNextParameterID(key);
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
