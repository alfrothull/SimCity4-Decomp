// flags: o1
// Icon lookup of a window object (names inferred).
#include <string.h>
#include <string>
#include "gzcom.h"
#include "cRZString.h"
#include "models/RZSysServPtr.h"
#include "cIGZCOM.h"

struct cBrowserString
{
	uint8_t data[0x14];
	void Construct();   // 0x00578390
	void Destroy() { reinterpret_cast<cRZString *>(this)->cRZString::~cRZString(); }
	std::string &Str() { return *reinterpret_cast<std::string *>(data + 4); }
};

template <int N> struct Idx {};
template <int N> struct Fill : Fill<N - 1> { virtual void f(Idx<N>) = 0; };
template <> struct Fill<0> {};

cIGZCOM *GZCOM();   // 0x0090DDF1
class cIGZService000005A4 : public Fill<0xc / 4> { public: virtual void *m0c() = 0; };
class cISegA : public Fill<0xc / 4>
{
public:
	virtual cIGZUnknown *m0c() = 0;
	virtual void s10(); virtual void s14(); virtual void s18();
	virtual void m1c(unsigned v);
};
class cISegB : public Fill<0x5c / 4> { public: virtual void m5c(); virtual void s60(); virtual void s64(); virtual void s68(); virtual void s6c();
	virtual void s70(); virtual void s74(); virtual void s78(); virtual void s7c(); virtual void s80(); virtual void s84(); virtual void s88();
	virtual void s8c(); virtual void s90(); virtual void s94(); virtual void s98(); virtual void s9c(); virtual void sa0(); virtual void sa4();
	virtual void sa8(); virtual void sac(); virtual void sb0(); virtual void sb4(); virtual void sb8(); virtual void sbc(); virtual void sc0();
	virtual void sc4(); virtual void sc8(); virtual void scc(); virtual void sd0(); virtual void sd4(); virtual void sd8(); virtual void sdc();
	virtual void me0(unsigned a, unsigned b); virtual void se4(); virtual void se8(); virtual void sec(); virtual void sf0(); virtual void sf4();
	virtual void sf8(); virtual void sfc(); virtual void s100(); virtual void s104(); virtual void s108(); virtual void s10c();
	virtual void m110(unsigned a, unsigned b); };
class cIHost : public Fill<0x38 / 4> { public: virtual void m38(void *seg); };
struct RefSeg
{
	cISegA *p;
	void **AsPPVoid874DA3();
	RefSeg &Assign94909A(cISegA *q);
};
struct cClass2AC45170 { cClass2AC45170(); char pad_0xad[0x2e8]; };   // 0x00994E01
struct cClass2AC45173 { cClass2AC45173(); char pad_0xad[0x154]; };   // 0x00994D12
class cIStrOut { public: virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void m14(cRZString *s); };
class cIGZService00673960 : public Fill<0x2c / 4> { public: virtual unsigned m2c(cRZString *s, unsigned a, unsigned b, unsigned c, unsigned d) = 0; };
class cIGZService22C2EB1F : public Fill<0x14 / 4> { public: virtual cIStrOut *m14(unsigned id) = 0; };

struct IconObj
{
	char pad_0xad0[0x38];
	unsigned f38, f3c;
	char pad_0x40[0x50 - 0x40];
	bool b50;
	char pad_0xad1b[3];
	RefSeg r54;
	unsigned f58;
	char b5c;
	char pad_0xad1c[3];
	RefSeg r60;
	unsigned f64;
	__declspec(noinline) void f99530B();
	void f9953C3();
	void f9954A6();
};

#pragma code_seg(".text$0099530B")
void IconObj::f99530B()
{
	if (f58 == 0 || f64 == 0)
	{
		cRZSysServPtrGame<cIGZService00673960, 0x00673960, 0x20673960> a;
		cRZSysServPtrGame<cIGZService22C2EB1F, 0x22C2EB1F, 0xC2C2EB0F> b;
		if ((cIGZService00673960 *)a && (cIGZService22C2EB1F *)b)
		{
			cIStrOut *x = ((cIGZService22C2EB1F *)b)->m14(0x68963c4c);
			cBrowserString str;
			str.Construct();
			if (x)
				x->m14((cRZString *)&str);
			if (f58 == 0)
				f58 = ((cIGZService00673960 *)a)->m2c((cRZString *)&str, 0, 0x12, 0, 1);
			if (f64 == 0)
				f64 = ((cIGZService00673960 *)a)->m2c((cRZString *)&str, 0, 0x12, 0, 1);
			str.Destroy();
		}
	}
}

#pragma code_seg(".text$009953C3")
void IconObj::f9953C3()
{
	if (b50)
	{
		if (r54.p == 0)
		{
			cRZSysServPtrGame<cIGZService000005A4, 0x000005A4, 0xA417445E> sp;
			cIHost *host = (cIHost *)((cIGZService000005A4 *)sp)->m0c();
			cIGZCOM *com = GZCOM();
			if (!com->GetClassObject(0x2ac45170, 0x2ac44a90, r54.AsPPVoid874DA3()))
				r54.Assign94909A((cISegA *)new cClass2AC45170);
			if (r54.p)
			{
				f99530B();
				r54.p->m1c(f58);
				cISegB *seg = (cISegB *)r54.p->m0c();
				host->m38(seg);
				seg->m5c();
				if (f38 != 0x7fffffff)
					seg->me0(f38, f3c);
				seg->m110(0x800, 0);
			}
		}
	}
}

#pragma code_seg(".text$009954A6")
void IconObj::f9954A6()
{
	if (b5c)
	{
		if (r60.p == 0)
		{
			cRZSysServPtrGame<cIGZService000005A4, 0x000005A4, 0xA417445E> sp;
			cIHost *host = (cIHost *)((cIGZService000005A4 *)sp)->m0c();
			cIGZCOM *com = GZCOM();
			if (!com->GetClassObject(0x2ac45173, 0x2ac44a93, r60.AsPPVoid874DA3()))
				r60.Assign94909A((cISegA *)new cClass2AC45173);
			if (r60.p)
			{
				f99530B();
				r60.p->m1c(f64);
				cISegB *seg = (cISegB *)r60.p->m0c();
				host->m38(seg);
				seg->m5c();
				seg->m110(0x800, 0);
			}
		}
	}
}
#pragma code_seg()
