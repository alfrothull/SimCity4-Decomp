// flags: o1
// Shutdown methods of two window classes that unregister from the message service (names inferred).
#include "gzcom.h"
#include "models/RZSysServPtr.h"

template <int N> struct Idx {};
template <int N> struct Fill : Fill<N - 1> { virtual void f(Idx<N>) = 0; };
template <> struct Fill<0> {};

class cISvcA : public Fill<0x14 / 4> { public: virtual void m14(void *who, unsigned id) = 0; virtual void m18(void *who, unsigned id) = 0; };

class cISvcAOwner : public Fill<0x94 / 4> { public: virtual void m94(void *p) = 0; };
struct RefH { cIGZUnknown *p; RefH &Assign5447B0(cIGZUnknown *q); };

struct SubObj
{
	bool IsInit99BC31();
	bool IsMouseCaptured99BE0A();
	void ReleaseMouse99BE1E();
	void BaseShutdown9BD003();
	void BaseShutdown99A804();
};
typedef cRZSysServPtrGame<cISvcA, 0xC1085722, 0x64063387> tSvcA;

struct WinX
{
	char pad_0xad[0xc];
	cISvcAOwner *owner;
	char pad_0x10[0x2bc - 0x10];
	RefH r2bc;
	RefH r2c0;
	void Shutdown();
};
struct WinY
{
	char pad_0xad[8];
	cISvcAOwner *owner;
	char pad_0xc[0x148 - 0xc];
	RefH r148;
	void Shutdown();
};

#pragma code_seg(".text$00994005")
void WinX::Shutdown()
{
	SubObj *sub = (SubObj *)((char *)this + 8);
	if (sub->IsInit99BC31())
	{
		if (sub->IsMouseCaptured99BE0A())
			sub->ReleaseMouse99BE1E();
		if (r2bc.p)
		{
			owner->m94(r2bc.p);
			r2bc.Assign5447B0(0);
		}
		r2c0.Assign5447B0(0);
		tSvcA sp;
		if ((cISvcA *)sp)
		{
			sp->m18(sub, 0x2ac44c14);
			sp->m18(sub, 0x2ac44c1a);
			sp->m18(sub, 0x2ac44c1b);
		}
	}
	sub->BaseShutdown9BD003();
}

#pragma code_seg(".text$0099490C")
void WinY::Shutdown()
{
	SubObj *sub = (SubObj *)((char *)this + 4);
	if (sub->IsInit99BC31())
	{
		if (sub->IsMouseCaptured99BE0A())
			sub->ReleaseMouse99BE1E();
		if (r148.p)
		{
			owner->m94(r148.p);
			r148.Assign5447B0(0);
		}
		tSvcA sp;
		if ((cISvcA *)sp)
		{
			sp->m18(sub, 0x2ac44ed8);
			sp->m18(sub, 0x2ac44ef0);
		}
	}
	sub->BaseShutdown99A804();
}

#pragma code_seg()
