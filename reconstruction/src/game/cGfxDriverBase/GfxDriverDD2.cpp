// The DirectDraw graphics driver's window-side class (names inferred): the
// concrete cGfxDriverDD (vtables 0x00ADAB84, 0x00ADAB6C, 0x00ADAA58, 0x00ADA9F8,
// 0x00ADA9C8, 0x00ADA9B8, 0x00ADA9A8, 0x00ADA958, 0x00ADA93C) over the abstract
// cGfxDriverBase (constructor 0x0098FDC0), a cRZSystemService with five
// interfaces at +0x1C..+0x2C. Slot names are the slot numbers.
#include "gzcom.h"
#include <string.h>
#include "cRZUnknown.h"
#include "cRZTimer.h"
#include "cIGZSystemService.h"

class cRZSystemService : public cIGZSystemService, public cRZUnknown
{
public:
	cRZSystemService(uint32_t serviceId, int32_t servicePriority);   // 0x0091DE0F
	virtual ~cRZSystemService();

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual uint32_t GetServiceID();
	virtual void SetServiceID(uint32_t id);
	virtual int32_t GetServicePriority();
	virtual bool IsServiceRunning();
	virtual void SetServiceRunning(bool running);
	virtual bool Init();
	virtual bool Shutdown();
	virtual bool OnTick(uint32_t tickCount);
	virtual bool OnIdle(uint32_t unknown1);
	virtual int32_t GetServiceTickPriority();

protected:
	uint32_t serviceId;
	int32_t servicePriority;
	int32_t tickPriority;
	bool running;
};

#include <windows.h>

struct cGfxMode { int32_t width, height, bits; };
struct cGfxModeDesc { uint32_t d0, d1, d2, bits, r0, r1, r2, r3; uint8_t b20; uint8_t pad[0x2d - 0x21]; uint8_t b2d, b2e, b2f; uint32_t d30; };
// the driver has a member shaped like a cRZString at +0x88; only slot 13 of it is used
#include <string>
#include "cRZAutoRefCount.h"

struct cGfxRect
{
	cGfxRect() {}
	cGfxRect(int32_t l, int32_t t, int32_t r, int32_t b) : left(l), top(t), right(r), bottom(b) {}
	void Set(int32_t l, int32_t t, int32_t r, int32_t b) { left = l; top = t; right = r; bottom = b; }
	int32_t left, top, right, bottom;
};

extern "C" const GUID IID_GfxDD7;   // 0x00AED0C0
#include <map>
#include <vector>
void *RZSTLAlloc(uint32_t bytes);   // 0x0090CF54

class cRZCriticalSection
{
public:
	cRZCriticalSection();   // 0x00930B91
	virtual ~cRZCriticalSection();
	virtual uint32_t Lock();
	virtual uint32_t Unlock();
private:
	void *platformData;
};

class cGfxMsgInfo : public cIGZUnknown
{
public:
	virtual void s3() = 0; virtual void s4() = 0; virtual void s5() = 0; virtual void s6() = 0; virtual void s7() = 0; virtual void s8() = 0;
	virtual int Kind() = 0;   // slot 9
};
// (the message target embedded at +0x70; DoMessage is 0x0098EC80)
class cGfxMsgTarget
{
public:
	cGfxMsgTarget() : owner(0) {}
	virtual bool QueryInterface(uint32_t iid, void **outPtr);   // 0x0062C980
	virtual uint32_t AddRef();   // 0x008CD450
	virtual uint32_t Release();   // 0x008CD450
	virtual bool DoMessage(cGfxMsgInfo *msg);   // 0x0098EC80
	class cIGfxA *owner;
};

// (a cRZString whose default constructor was expanded inline)
struct cGfxStrEnd { cGfxStrEnd(char *p) : data(p) {} char *data; };
struct cGfxStrMember
{
	cGfxStrMember() : start(0), finish(0), eos(0)
	{
		start = (char *)RZSTLAlloc(8);
		finish = start;
		eos.data = start + 8;
		*start = 0;
		vptr = (void *)0x00A80810;
		refCount = 0;
	}
	void *vptr;
	char *start, *finish;
	cGfxStrEnd eos;
	uint32_t refCount;
};
class cIGfxMsgSrv : public cIGZUnknown
{
public:
	virtual void s3() = 0; virtual void s4() = 0; virtual void s5() = 0;
	virtual bool RemoveNotification(void *target, uint32_t type) = 0;   // slot 6
};
class cIGfxSvc68 : public cIGZUnknown
{
public:
	virtual void s3() = 0; virtual void s4() = 0; virtual void s5() = 0; virtual void s6() = 0; virtual void s7() = 0;
	virtual void Slot8(void *p) = 0;
	virtual void s9() = 0;
	virtual void Slot10(void *p) = 0;
};

// (the 32-byte state block at +0xDC: its constructor sets the flag bits and four of the words)
struct cGfxState
{
	cGfxState()
	{
		// ctor unused here
		w1 = 0;
		w2 = 0;
		w3 = 0;
	}
	unsigned depth : 6; unsigned fa : 1; unsigned fb : 1; unsigned fc : 1; unsigned fpad : 23;
	uint32_t w0, w1, w2, w3, w4, w5, w6;
};

class cIGfxDevice : public cIGZUnknown
{
public:
	virtual void s3() = 0;
	virtual void Slot4() = 0;
};
class cGfxModeList : public cIGZUnknown
{
public:
	virtual void cGfxModeList_s3() = 0;
	virtual void cGfxModeList_s4() = 0;
	virtual void cGfxModeList_s5() = 0;
	virtual void cGfxModeList_s6() = 0;
	virtual void cGfxModeList_s7() = 0;
	virtual void cGfxModeList_s8() = 0;
	virtual void cGfxModeList_s9() = 0;
	virtual void cGfxModeList_s10() = 0;
	virtual void cGfxModeList_s11() = 0;
	virtual void cGfxModeList_s12() = 0;
	virtual void cGfxModeList_s13() = 0;
	virtual void cGfxModeList_s14() = 0;
	virtual void cGfxModeList_s15() = 0;
	virtual void cGfxModeList_s16() = 0;
	virtual void cGfxModeList_s17() = 0;
	virtual void cGfxModeList_s18() = 0;
	virtual void cGfxModeList_s19() = 0;
	virtual void cGfxModeList_s20() = 0;
	virtual void cGfxModeList_s21() = 0;
	virtual void cGfxModeList_s22() = 0;
	virtual void cGfxModeList_s23() = 0;
	virtual void cGfxModeList_s24() = 0;
	virtual void cGfxModeList_s25() = 0;
	virtual void cGfxModeList_s26() = 0;
	virtual void cGfxModeList_s27() = 0;
	virtual void cGfxModeList_s28() = 0;
	virtual void cGfxModeList_s29() = 0;
	virtual void cGfxModeList_s30() = 0;
	virtual void cGfxModeList_s31() = 0;
	virtual void cGfxModeList_s32() = 0;
	virtual void cGfxModeList_s33() = 0;
	virtual void cGfxModeList_s34() = 0;
	virtual void cGfxModeList_s35() = 0;
	virtual void cGfxModeList_s36() = 0;
	virtual void cGfxModeList_s37() = 0;
	virtual void cGfxModeList_s38() = 0;
	virtual void cGfxModeList_s39() = 0;
	virtual void cGfxModeList_s40() = 0;
	virtual void cGfxModeList_s41() = 0;
	virtual void cGfxModeList_s42() = 0;
	virtual void cGfxModeList_s43() = 0;
	virtual void cGfxModeList_s44() = 0;
	virtual void cGfxModeList_s45() = 0;
	virtual void cGfxModeList_s46() = 0;
	virtual void cGfxModeList_s47() = 0;
	virtual void cGfxModeList_s48() = 0;
	virtual void cGfxModeList_s49() = 0;
	virtual void cGfxModeList_s50() = 0;
	virtual void cGfxModeList_s51() = 0;
	virtual void cGfxModeList_s52() = 0;
	virtual void cGfxModeList_s53() = 0;
	virtual void cGfxModeList_s54() = 0;
	virtual void cGfxModeList_s55() = 0;
	virtual void cGfxModeList_s56() = 0;
	virtual void cGfxModeList_s57() = 0;
	virtual void cGfxModeList_s58() = 0;
	virtual void cGfxModeList_s59() = 0;
	virtual void cGfxModeList_s60() = 0;
	virtual void cGfxModeList_s61() = 0;
	virtual void cGfxModeList_s62() = 0;
	virtual uint32_t Count() = 0;   // slot 63
	virtual void GetCurrent(cGfxModeDesc *d) = 0;   // slot 64
	virtual void Get(uint32_t i, cGfxModeDesc *d) = 0;   // slot 65
	virtual void cGfxModeList_s66() = 0;
	virtual void cGfxModeList_s67() = 0;
	virtual void cGfxModeList_s68() = 0;
	virtual void cGfxModeList_s69() = 0;
	virtual void cGfxModeList_s70() = 0;
	virtual void cGfxModeList_s71() = 0;
	virtual void cGfxModeList_s72() = 0;
	virtual void cGfxModeList_s73() = 0;
	virtual void cGfxModeList_s74() = 0;
	virtual void cGfxModeList_s75() = 0;
	virtual void cGfxModeList_s76() = 0;
	virtual uint32_t Slot77() = 0;   // slot 77
	virtual void cGfxModeList_s78() = 0;
	virtual void cGfxModeList_s79() = 0;
	virtual void Slot80() = 0;   // slot 80
};
class cIGZStr : public cIGZUnknown
{
public:
	virtual void cIGZStr_s3() = 0;
	virtual void cIGZStr_s4() = 0;
	virtual void cIGZStr_s5() = 0;
	virtual const char * Data() = 0;   // slot 6
	virtual uint32_t Strlen() = 0;   // slot 7
};
class cIGfxX : public cIGZUnknown
{
public:
	virtual void cIGfxX_s3() = 0;
	virtual void cIGfxX_s4() = 0;
	virtual bool V5() = 0;   // slot 5
};
class cIGfxA : public cIGZUnknown
{
public:
	virtual void a03() = 0;
	virtual void a04() = 0;
	virtual void a05() = 0;
	virtual void a06() = 0;
	virtual void a07() = 0;
	virtual void a08() = 0;
	virtual void a09() = 0;
	virtual cGfxMode a10() = 0;
	virtual void a11() = 0;
	virtual void a12() = 0;
	virtual void a13() = 0;
	virtual cIGfxX * a14() = 0;
	virtual void a15() = 0;
	virtual void a16() = 0;
	virtual void a17() = 0;
	virtual void a18() = 0;
	virtual void a19() = 0;
	virtual void a20() = 0;
	virtual int a21(cIGZStr *msg, cIGZStr *caption) = 0;
	virtual void a22() = 0;
	virtual void a23() = 0;
	virtual uint32_t a24(bool wantFree, int unused) = 0;
	virtual void a25() = 0;
	virtual void a26() = 0;
	virtual void a27() = 0;
	virtual void a28() = 0;
	virtual void a29() = 0;
	virtual void a30() = 0;
	virtual void a31() = 0;
	virtual bool a32() = 0;
	virtual bool a33(int *x, int *y) = 0;
	virtual void a34() = 0;
	virtual void a35() = 0;
	virtual void a36() = 0;
	virtual void a37(uint8_t r, uint8_t g, uint8_t b, float *h, float *s, float *v) = 0;
	virtual void a38() = 0;
	virtual void a39() = 0;
	virtual void a40() = 0;
	virtual void a41() = 0;
	virtual void a42() = 0;
	virtual void a43() = 0;
	virtual void a44() = 0;
	virtual void a45() = 0;
	virtual void a46() = 0;
	virtual void a47() = 0;
	virtual void a48() = 0;
	virtual void a49() = 0;
	virtual void a50(float *out) = 0;
	virtual void a51() = 0;
	virtual void a52() = 0;
	virtual void a53() = 0;
	virtual void a54() = 0;
	virtual void a55() = 0;
	virtual void a56() = 0;
	virtual void a57() = 0;
	virtual void a58() = 0;
	virtual void a59() = 0;
	virtual void a60() = 0;
	virtual void a61() = 0;
	virtual void a62() = 0;
	virtual void a63() = 0;
	virtual void a64() = 0;
	virtual void a65() = 0;
	virtual void a66() = 0;
	virtual void a67() = 0;
	virtual void a68() = 0;
};
class cIGfxB : public cIGZUnknown
{
public:
	virtual cGfxModeList * b03() = 0;
	virtual void b04() = 0;
	virtual cGfxModeList * b05(uint32_t idx) = 0;
	virtual cGfxModeList *b06(uint32_t id) = 0;
	virtual void b07(cGfxModeList *l) = 0;
	virtual void b08(int v) = 0;
	virtual void b09() = 0;
	virtual void b10() = 0;
	virtual void b11() = 0;
	virtual void b12() = 0;
	virtual void b13() = 0;
	virtual void b14() = 0;
	virtual void b15() = 0;
	virtual void b16() = 0;
	virtual void b17() = 0;
	virtual void b18() = 0;
	virtual void b19() = 0;
	virtual void b20() = 0;
	virtual void b21() = 0;
	virtual void b22() = 0;
	virtual void b23() = 0;
};
class cIGfxC : public cIGZUnknown
{
public:
	virtual void c03() = 0;
	virtual void c04() = 0;
	virtual void c05() = 0;
	virtual void c06() = 0;
	virtual void c07() = 0;
	virtual void c08() = 0;
	virtual void c09() = 0;
	virtual void c10() = 0;
};
class cIGfxD : public cIGZUnknown
{
public:
	virtual void d03() = 0;
};
class cIGfxE : public cIGZUnknown
{
public:
	virtual void e03() = 0;
};
void RGBtoHSV98A070(uint8_t r, uint8_t g, uint8_t b, float *h, float *s, float *v);
class cGfxDriverBase : public cRZSystemService, public cIGfxA, public cIGfxB, public cIGfxC, public cIGfxD, public cIGfxE
{
public:
	cGfxDriverBase();   // 0x0098FDC0
	virtual ~cGfxDriverBase();   // 0x00990110
	virtual bool QueryInterface(uint32_t iid, void **outPtr);   // 0x0098DEF0
	virtual uint32_t AddRef();   // 0x005C1F80
	virtual uint32_t Release();   // 0x005C1F90
	virtual bool Init();   // 0x00990880
	virtual bool Shutdown();   // 0x0098FCE0
	virtual bool OnTick(uint32_t tickCount);   // 0x0098DF90
	virtual bool x13(bool v);   // 0x0098E790
	bool ReleaseAll();   // 0x0098FBE0
	bool Pick98E450(const cGfxMode *m, uint32_t id);   // (name inferred)
	virtual void a03();
	virtual void a04();
	virtual void a05();
	virtual void a06();
	virtual void a07();
	virtual void a08();
	virtual void a09();
	virtual void a11();
	virtual void a12();
	virtual void a13();
	virtual cIGfxX * a14();
	virtual void a15();
	virtual void a16();
	virtual void a17();
	virtual void a19();
	virtual void a20();
	virtual void a22();
	virtual void a23();
	virtual void a25();
	virtual void a26();
	virtual void a27();
	virtual void a28();
	virtual void a29();
	virtual void a30();
	virtual void a31();
	virtual bool a32();
	virtual void a34();
	virtual void a35();
	virtual void a36();
	virtual void a37(uint8_t r, uint8_t g, uint8_t b, float *h, float *s, float *v);
	virtual void a38();
	virtual void a39();
	virtual void a40();
	virtual void a41();
	virtual void a42();
	virtual void a43();
	virtual void a44();
	virtual void a45();
	virtual void a46();
	virtual void a47();
	virtual void a48();
	virtual void a49();
	virtual void a50(float *out);
	virtual void a51();
	virtual void a52();
	virtual void a53();
	virtual void a54();
	virtual void a55();
	virtual void a56();
	virtual void a57();
	virtual void a58();
	virtual void a59();
	virtual void a60();
	virtual void a61();
	virtual void a62();
	virtual void a63();
	virtual void a64();
	virtual void a65();
	virtual cGfxModeList * b03();
	virtual void b04();
	virtual cGfxModeList * b05(uint32_t idx);
	virtual cGfxModeList *b06(uint32_t id);
	virtual void b07(cGfxModeList *l);
	virtual void b08(int v);
	virtual void b09();
	virtual void b10();
	virtual void b11();
	virtual void b12();
	virtual void b13();
	virtual void b14();
	virtual void b15();
	virtual void b16();
	virtual void b17();
	virtual void b18();
	virtual void b19();
	virtual void b20();
	virtual void b21();
	virtual void b22();
	virtual void b23();
	virtual void c03();
	virtual void c04();
	virtual void c05();
	virtual void c06();
	virtual void c07();
	virtual void c08();
	virtual void c09();
	virtual void c10();
	virtual void d03();
	virtual void e03();
	bool m30;   // +0x30
	int32_t m34;   // +0x34
	cRZCriticalSection cs;   // +0x38
	bool m40;
	bool m41;
	bool m42;
	int32_t m44;
	int32_t m48;
	uint16_t m4c, m4e, m50, m52;
	cGfxRect rect54;   // +0x54
	int32_t m64;   // +0x64
	cIGfxSvc68 *m68;   // +0x68
	cIGfxMsgSrv *m6c;   // +0x6c
	cGfxMsgTarget msgTarget;   // +0x70
	std::map<uint32_t, cGfxModeList *> modes;   // +0x78
	int32_t m84;   // +0x84
	cGfxStrMember name88;   // +0x88
	cGfxModeList *m9c;
	uint8_t ma0, ma1;   // +0xa0
	bool ma2;   // +0xa2
	uint8_t pada3[0xdc - 0xa3];
	cGfxState state;   // +0xdc
	bool mfc;   // +0xfc
	bool mfd;
	uint8_t padfe[0x100 - 0xfe];
	cIGfxDevice *m100;   // +0x100
	cRZAutoRefCount<cIGZUnknown> m104;   // +0x104
	cIGZUnknown *m108;   // +0x108
	bool m10c;
	uint8_t pad10d[0x110 - 0x10d];
	int32_t m110;
	uint8_t pad114[0x118 - 0x114];
	cRZTimer timerA;   // +0x118
	cRZTimer timerB;   // +0x130
	int32_t m148, m14c, m150, m154;
	std::vector<float> v158;   // +0x158
	bool m164;
	int32_t m168;
	uint8_t pad16c[0x170 - 0x16c];

};

#pragma code_seg(".text$0098E400")
static int Score98E400(int a, int b)
{
	if (a == b)
		return 5;
	if ((a == 32 && b == 24) || (a == 24 && b == 32))
		return 4;
	if ((a == 32 && b == 16) || (a == 16 && b == 32))
		return 2;
	if ((a == 24 && b == 16) || (a == 16 && b == 24))
		return 1;
	return 0;
}

#pragma code_seg(".text$0098E450")
bool cGfxDriverBase::Pick98E450(const cGfxMode *m, uint32_t id)
{
	cGfxModeDesc d;
	int best = 0;
	int bestIdx = -1;
	cGfxModeList *l = m9c;
	if (id)
		l = b06(id);
	if (l)
	{
		for (uint32_t i = 0; i < m9c->Count(); i++)
		{
			m9c->Get(i, &d);
			if (d.b20 == (uint8_t)ma2 && d.d1 == m->width && d.d2 == m->height)
			{
				int sc = Score98E400(d.bits, m->bits);
				if (sc > 0 && sc > best)
				{
					best = sc;
					bestIdx = i;
				}
			}
		}
		if (bestIdx >= 0)
		{
			m9c->Get(bestIdx, &d);
			state.fc = (d.bits != 8);
			state.depth = d.bits;
			state.fa = (d.bits != 8);
			state.fb = d.r0 != 0;
			if (state.fc)
			{
				state.w0 = d.r0;
				state.w1 = d.r1;
				state.w2 = d.r2;
				state.w3 = d.r3;
			}
			return true;
		}
	}
	return false;
}

#pragma code_seg(".text$0098EC80")
bool cGfxMsgTarget::DoMessage(cGfxMsgInfo *m)
{
	if (owner && m->QueryInterface(0xDA1062FA, (void **)&m))
	{
		switch (m->Kind())
		{
		case 0:
			owner->a66();
			break;
		case 1:
			{
				cIGfxA *o = owner;
				o->a67();
			}
			break;
		case 7:
			owner->a68();
			break;
		}
		m->Release();
	}
	return true;
}

#pragma code_seg(".text$0098EF50")
void cGfxDriverBase::a50(float *out)
{
	*out = 0;
	if (m164)
	{
		uint32_t i = 0;
		int n = v158.size();
		if (n >= 4)
		{
			do
			{
				*out = v158[i] + *out;
				*out = v158[i + 1] + *out;
				*out = v158[i + 2] + *out;
				*out = v158[i + 3] + *out;
				i += 4;
			} while (i < (uint32_t)(n - 3));
		}
		for (; i < (uint32_t)n; ++i)
			*out = v158[i] + *out;
		if (*out != 0)
			*out = (float)(v158.size() * 1000) / *out;
	}
}

#pragma code_seg(".text$0098A040")
void cGfxDriverBase::a37(uint8_t r, uint8_t g, uint8_t b, float *h, float *s, float *v)
{
	RGBtoHSV98A070(r, g, b, h, s, v);
}

#pragma code_seg()
