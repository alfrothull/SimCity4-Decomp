// cGZLuaScriptServer_008B2540::ScriptArgSetupThreadArguments: builds the script's "arg" table
// (arg[0] = script name; each command-line word "-key:value" sets arg[key] = value
// or true, and arg[i] = word) and stores it in the globals under the thread.
#define GZ_UNKNOWN_NOVTABLE
#include <string>
#include <vector>
#include "gzcom.h"
#include "cRZString.h"
#include "cIGZCmdLine.h"
#include "cIGZLua5Thread.h"

class cRZCmdLine_008B2540 : public cIGZCmdLine
{
public:
	cRZCmdLine_008B2540(const char *cmdLine_008B2540);   // 0x00914E14
	virtual ~cRZCmdLine_008B2540();

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual uint32_t argc() const;
	virtual const char *const argv(int index) const;
	virtual bool GetCommandLineText(cIGZString &value) const;
	virtual int Find(const cIGZString &searchTerm, bool caseSensitive) const;
	virtual int32_t FindSubString(const cIGZString &value, bool caseSensitive) const;
	virtual bool IsSwitchPresent(char argument, cIGZString &value, bool escapeQuotedValues) const;
	virtual int32_t GetIndexOfSwitch(char argument, int32_t startIndex) const;
	virtual bool IsSwitchPresent(const cIGZString &argument) const;
	virtual bool IsSwitchPresent(const cIGZString &argument, cIGZString &value, bool escapeQuotedValues) const;
	virtual int32_t GetIndexOfSwitch(const cIGZString &argument, int32_t startIndex) const;
	virtual bool InsertArgument(const cIGZString &argument, int32_t index);
	virtual bool EraseArgument(int32_t index);
	virtual const cRZString &operator[](int index) const;

protected:
	uint32_t refCount;
	std::vector<cRZString> arguments;
	cRZString fullText;
	cRZString emptyStr;
};

struct LuaThreadData_008B2540
{
	cIGZLua5Thread *thread;
	char pad_0x4[0x14];   // TODO(layout)
	cRZString scriptName;
	cRZString commandLine;
};

class cGZLuaScriptServer_008B2540
{
public:
	bool ScriptArgSetupThreadArguments(LuaThreadData_008B2540 *data);
};

#pragma code_seg(".text$008B2540")
bool cGZLuaScriptServer_008B2540::ScriptArgSetupThreadArguments(LuaThreadData_008B2540 *data)
{
    cIGZLua5Thread *thread;
    if (data == 0 || (thread = data->thread) == 0)
    {
        return false;
    }
    thread->PushLightUserData(thread);
    thread->PushNewTable();
    thread->PushNumber(0.0f);
    thread->PushString(data->scriptName.ToChar());
    thread->RawSet(-3);
    int count = 1;
    cRZString &commandLine = data->commandLine;
    if (commandLine.size() != 0)
    {
        cRZCmdLine_008B2540 cmdLine_008B2540(commandLine.ToChar());
        int i = 0;
        int argCount = cmdLine_008B2540.argc();
        int e_30 = argCount;
        for (; i < e_30; i++)
        {
            cRZString word(cmdLine_008B2540.argv(i));
            int start = 0;
            int length = word.size();
            while (start < length && (word[start] == '-' || word[start] == '/'))
            {
                start++;
            }
            if (start < length)
            {
                int colon = start;
                while (colon < length && word[colon] != ':')
                {
                    colon++;
                }
                cRZString key(word.Mid(start, colon - start));
                cRZString value;
                if (colon < length)
                {
                    value = word.Mid(colon + 1, length - colon - 1);
                }
                thread->PushString(key.ToChar());
                if (value.size() == 0)
                {
                    if (colon < length)
                    {
                        thread->PushString("");
                    }
                    else
                    {
                        thread->PushBoolean(1);
                    }
                }
                else
                {
                    thread->PushString(value.ToChar());
                }
                thread->RawSet(-3);
                thread->PushNumber((double)count);
                count++;
                thread->PushString(word.ToChar());
                thread->RawSet(-3);
            }
        }
    }
    thread->PushString("count");
    thread->PushNumber((double)count);
    thread->RawSet(-3);
    thread->RawSet(-10000);
    return true;
}
#pragma code_seg()
// submitted: alfrothull
