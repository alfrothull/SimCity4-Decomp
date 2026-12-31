#include "cIGZFramework.h"
#define FLD(t, o) (*(t *)((char *)this + (o)))

template <int N> struct Idx {};
template <int N> struct Fill : Fill<N - 1> { virtual void f(Idx<N>) = 0; };
template <> struct Fill<0> {};

struct lua_State { char pad_0xad0[0x10]; void *l_G; char pad_0x14[0x2e - 0x14]; unsigned short nCcalls; };
typedef int (*lua_CFunction)(lua_State *L);

struct sDbgCtx { char pad_0xad[0x49]; char flag; char pad_0xad2[2]; int line; };

// cSCLua slots (see LuaThreads.cpp)
class cSCLua : public Fill<4>
{
public:
	virtual lua_State *GetContext() = 0;      // 4
	virtual sDbgCtx *GetUserContext() = 0;          // 5
	virtual void s6() = 0; virtual void s7() = 0; virtual void s8() = 0; virtual void s9() = 0;
	virtual int V10() = 0;
	virtual void s11() = 0; virtual void s12() = 0; virtual void s13() = 0;
	virtual int GetTop() = 0;               // 14
	virtual void SetTop(int idx) = 0;       // 15
	virtual void PushValue(int idx) = 0;    // 16
	virtual void Remove(int idx) = 0;       // 17
	virtual void Insert(int idx) = 0;       // 18
	virtual void Pop(int n) = 0;            // 19
	virtual void s20() = 0; virtual void s21() = 0; virtual void s22() = 0;
	virtual int Type(int idx) = 0;          // 23
	virtual void s24() = 0; virtual void s25() = 0; virtual void s26() = 0; virtual void s27() = 0;
	virtual void s28() = 0; virtual void s29() = 0; virtual void s30() = 0; virtual void s31() = 0;
	virtual void s32() = 0; virtual void s33() = 0; virtual void s34() = 0; virtual void s35() = 0;
	virtual void s36() = 0; virtual void s37() = 0; virtual void s38() = 0; virtual void s39() = 0;
	virtual void s40() = 0; virtual void s41() = 0; virtual void s42() = 0; virtual void s43() = 0;
	virtual void s44() = 0; virtual void s45() = 0; virtual void s46() = 0; virtual void s47() = 0;
	virtual void PushNil() = 0; virtual void s49() = 0; virtual void s50() = 0;
	virtual void PushString(const char *s) = 0;                    // 51
	virtual void PushCClosure(lua_CFunction fn, int n) = 0;        // 52
	virtual void s53() = 0;
	virtual void PushLightUserData(void *p) = 0;                   // 54
	virtual void *NewUserData(unsigned sz) = 0;                    // 55
	virtual void PushNewTable() = 0;                                   // 56
	virtual void s57() = 0;
	virtual void RawGet(int idx) = 0;                              // 58
	virtual void s59() = 0; virtual void s60() = 0; virtual void s61() = 0; virtual void s62() = 0;
	virtual void s63() = 0; virtual void s64() = 0;
	virtual void RawSet(int idx) = 0;                              // 65
	virtual void s66() = 0; virtual void s67() = 0;
	virtual void SetMetaTable(int idx) = 0;                        // 68
};

inline cSCLua *LuaHostOf(lua_State *L) { return ((cSCLua **)L)[-1]; }

cIGZFramework *RZGetFramework();

#include "cRZAutoRefCount.h"

struct cIFw2 : Fill<10> { virtual void s10(void *) = 0; };
struct cNodeK { int p0, p1; cNodeK *left; cNodeK *right; int key; };
struct cP38b : Fill<4> { virtual void s4() = 0; };
struct cP38 : Fill<3> { virtual cP38b *s3() = 0; };
struct cP34 : Fill<5> { virtual void s5() = 0; };
struct cIRel { virtual bool qi(uint32_t, void **); virtual uint32_t AddRef(); virtual uint32_t Release(); };

struct Obj12 : Fill<8>
{
	virtual void s8(int key) = 0;
	bool Shutdown();
	Obj12 *Body8B0320();
	Obj12 *fn8B0840(uint32_t f);
};

#pragma code_seg(".text$008B01C0")
bool Obj12::Shutdown()
{
	if (FLD(char, 0x24))
	{
		FLD(char, 0x24) = 0;
		cIGZFramework *f = RZGetFramework();
		if (f)
			((cIFw2 *)f)->s10((char *)this + 4);
		while (FLD(uint32_t, 0x40))
			s8(FLD(cNodeK *, 0x3c)->left->key);
		if (FLD(cP38 *, 0x38))
		{
			FLD(cP38 *, 0x38)->s3()->s4();
			FLD(cRZAutoRefCount<cIRel>, 0x38) = 0;
		}
		if (FLD(cP34 *, 0x34))
		{
			FLD(cP34 *, 0x34)->s5();
			FLD(cRZAutoRefCount<cIRel>, 0x34) = 0;
		}
	}
	return true;
}

#pragma code_seg(".text$008B0840")
Obj12 *Obj12::fn8B0840(uint32_t f)
{
	Body8B0320();
	if (f & 1)
		delete this;
	return this;
}
#pragma code_seg()
