#ifndef SC4_CISCLUA_H
#define SC4_CISCLUA_H
// cISCLua (IID 0xEA10C4A2): 78 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// The result of slots 4, 53, 54, 55, 70 is not the one of gzcom-dll: the program returns something else, or nothing.
#include "gzcom.h"
#include "cISC4GameDataRegistry.h"

class cIGZLua5;
struct lua_State;

class cISCLua : public cIGZUnknown
{
public:
	typedef int32_t(*lua_CFunction)(lua_State *);

	virtual bool Open(int32_t) = 0;   // slot 3
	virtual bool Close() = 0;
	virtual cIGZLua5 *AsIGZLua5() = 0;
	virtual int32_t GetTop() = 0;
	virtual void SetTop(int32_t) = 0;
	virtual void PushValue(int32_t) = 0;
	virtual void Remove(int32_t) = 0;
	virtual void Insert(int32_t) = 0;   // slot 10
	virtual void Pop(int32_t) = 0;
	virtual int32_t Type(int32_t) = 0;
	virtual const char *TypeName(int32_t) = 0;
	virtual bool IsNumber(int32_t) = 0;
	virtual bool IsString(int32_t) = 0;
	virtual bool IsCFunction(int32_t) = 0;
	virtual int32_t Tag(int32_t) = 0;
	virtual bool IsBoolean(int32_t) = 0;
	virtual bool Equal(int32_t, int32_t) = 0;
	virtual bool LessThan(int32_t, int32_t) = 0;   // slot 20
	virtual uint32_t ToUint32(int32_t) = 0;
	virtual int32_t ToSint32(int32_t) = 0;
	virtual double ToNumber(int32_t) = 0;
	virtual const char *ToString(int32_t) = 0;
	virtual size_t Strlen(int32_t) = 0;
	virtual lua_CFunction ToCFunction(int32_t) = 0;
	virtual void *ToUserData(int32_t) = 0;
	virtual int32_t ToUserTag(int32_t) = 0;
	virtual bool ToBoolean(int32_t) = 0;
	virtual void PushNil() = 0;   // slot 30
	virtual void PushNumber(double) = 0;
	virtual void PushLString(const char *, size_t) = 0;
	virtual void PushString(const char *) = 0;
	virtual void PushCClosure(lua_CFunction fn, int32_t nargs) = 0;
	virtual void PushUserTag(void *, int32_t) = 0;
	virtual void PushBoolean(bool) = 0;
	virtual void GetGlobal(const char *) = 0;
	virtual void GetTable(int32_t) = 0;
	virtual void RawGet(int32_t) = 0;
	virtual void RawGetI(int32_t, int32_t) = 0;   // slot 40
	virtual void GetGlobals() = 0;
	virtual void GetTagMethod(int32_t, const char *) = 0;
	virtual void GetRef(int32_t) = 0;
	virtual int32_t NewTable() = 0;
	virtual void SetGlobal(const char *) = 0;
	virtual void SetTable(int32_t) = 0;
	virtual void RawSet(int32_t) = 0;
	virtual void RawSetI(int32_t, int32_t) = 0;
	virtual void SetTagMethod(int32_t, const char *) = 0;
	virtual int32_t Ref(int32_t) = 0;   // slot 50
	virtual int32_t CallProtected(int32_t nargs, int32_t nresults) = 0;
	virtual void RawCall(int32_t nargs, int32_t nresults) = 0;
	virtual int32_t DoFile(const char *) = 0;
	virtual int32_t DoString(const char *) = 0;
	virtual int32_t DoBuffer(const char *, int32_t, const char *) = 0;
	virtual int32_t GetGCCount() = 0;
	virtual int32_t GetGCThreshold() = 0;
	virtual void SetGCThreshold(int32_t) = 0;
	virtual int32_t NewTag() = 0;
	virtual int32_t CopyTagMethods(int32_t, int32_t) = 0;   // slot 60
	virtual void SetTag(int32_t) = 0;
	virtual void Unref(int32_t) = 0;
	virtual int32_t Next(int32_t) = 0;
	virtual int32_t GetN(int32_t) = 0;
	virtual void Error(const char *) = 0;
	virtual void Concat(int32_t) = 0;
	virtual void *NewUserData(size_t) = 0;
	virtual void Register(lua_CFunction, const char *) = 0;
	virtual void PushUserData(void *, int32_t) = 0;
	virtual int32_t CloneTag(int32_t) = 0;   // slot 70
	virtual bool IsFunction(int32_t) = 0;
	virtual bool IsTable(int32_t) = 0;
	virtual bool IsUserData(int32_t) = 0;
	virtual bool IsNil(int32_t) = 0;
	virtual uint32_t ToDataRegistryEntryID(cISC4GameDataRegistry *, int32_t) = 0;
	virtual cISC4GameDataRegistry::cEntry *ToDataRegistryNode(cISC4GameDataRegistry *, int32_t) = 0;
	virtual cISC4GameDataRegistry::cEntry *ToDataRegistryValue(cISC4GameDataRegistry *, int32_t) = 0;
};

#endif
