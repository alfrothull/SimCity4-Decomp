// flags: o1
// Small methods of a browser-side service class (vtable 0x00ACCE48; inferred).
#include <new>
#include <list>
#include <vector>
#include <algorithm>
#include "gzcom.h"
#include <string>
#include "cIGZString.h"
#include "cIGZWin.h"
#include "cRZString.h"
#include "cRZCriticalSection.h"

struct cBrowserString
{
	uint8_t data[0x14];
	void Construct();   // 0x00578390
	__forceinline cBrowserString() { Construct(); }
	void CopyFrom(const cBrowserString &o, uint32_t pos, uint32_t cnt);   // 0x00408BE0 (cRZString's copy constructor)
	__forceinline cBrowserString(const cBrowserString &o) { CopyFrom(o, 0, (uint32_t)-1); }
	~cBrowserString();  // 0x00414250 (cRZString's)
	cBrowserString &operator=(const cBrowserString &o);   // 0x00424380 (cRZString's)
};
struct cURL { char data[0xc0]; cURL(int a); ~cURL(); cRZString *Get(); };   // Get: 0x008216C0   // 0x00821C60, 0x008128A0
extern "C" const char *G_B1613C;
extern "C" const char *G_B16140;
// std::string whose copy constructor is the game-code copy (0x00408A20)
struct sStr30 : public std::string
{
	sStr30() {}
	sStr30(const sStr30 &o);
	sStr30 &operator=(const sStr30 &o);   // 0x00408C40
};
// element of the lists at +0x3c/+0x40 (0x50 bytes; names inferred)
struct sElem
{
	sElem();
	sElem(const sElem &o);
	~sElem();
	sElem &operator=(const sElem &o);
	uint32_t a;
	uint32_t kind;
	cBrowserString s8;
	int i1c, i20, i24, i28;
	char b2c;
	sStr30 s30;
	int k3c, i40, i44, i48, i4c;
};

class cHtmlCell;
typedef std::list<cHtmlCell *> L2;
struct cIfA
{
	virtual void v0();
	virtual void v1();
	virtual void v2();
	virtual void v3();
	virtual void v4();
	virtual int v5();
	virtual bool v6(cRZString *s);
	virtual void v7(cRZString *s);
	virtual void v8();
	virtual void v9();
	virtual void v10();
	virtual void v11();
	virtual bool v12(int a);
};
struct cObjB { char pad_0xad[0xe8]; cObjB(); void F819650(cRZString *s); void F8196B0(cRZString *s); void F81cc10(int a); virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); void F817a40(int a); };   // 0x00817A40
struct cObjC { void F813C50(cRZString *s); void F8120b0(int a); void F81cc10(int a); };   // 0x008120B0

class cA
{
public:
	virtual void s0();
	virtual void s1();
	virtual void s2();
	virtual bool s3();
	virtual bool s4();
	virtual bool s5();
	virtual void s6(cIfA *p);
	virtual void s7();
	virtual void s8();
	virtual void s9();
	virtual int s10();
	virtual bool s11(const cRZString &path);
	virtual void s12();
	virtual void s13();
	virtual void s14();
	virtual void s15();
	virtual int s16(cURL *u, int a, int b, int c, int d);
	virtual int s17(int a, int b, int c, int d, int e);
	virtual int s18(int x);
	virtual sElem *s19(int x);
	virtual int s20(int x);
	virtual int s21(int x);
	virtual bool s22(int id);
	virtual int s23();
	virtual void s24();
	virtual bool s25(cIGZWin *w);
	virtual void s26(cIGZWin *w);
	virtual void s27();

	bool Init3();
	bool Shutdown4();
	bool S5();
	void Set34(cIfA *p);
	int S10();
	void SetB44(bool b);
	bool GetB45();
	void SetB45(bool b);
	bool S24(int a);
	bool Cancel(int id);   // 0x008F7E76

	uint32_t pad4[0x20 / 4 - 1];  // +4 .. +0x1f
	bool flag20;
	char pad_0x21[0x2c - 0x21];
	cRZCriticalSection cs2c;
	cIfA *m34;
	char pad_0x38[0x3c - 0x38];
	std::list<sElem> l3c;
	std::list<sElem> l40;
	bool b44;
	bool b45;
	char pad_0x46[0x48 - 0x46];
	cIfA *m48;
	cObjB *m4c;
	cObjC *m50;
	cIfA *m54;
	L2 l58;
};

#pragma code_seg(".text$008F7E76")
bool cA::Cancel(int id)
{
	cRZCriticalSectionHolder lock(cs2c);
	std::list<sElem>::iterator it;
	for (it = l3c.begin(); it != l3c.end(); ++it)
	{
		if (it->a == id)
		{
			if (it->kind == 1 || it->kind == 2)
			{
				m4c->F81cc10(it->k3c);
				l3c.erase(it);
				return true;
			}
			if (it->kind == 3)
			{
				l3c.erase(it);
				return true;
			}
		}
	}
	for (it = l40.begin(); it != l40.end(); ++it)
	{
		if (it->a == id)
		{
			l40.erase(it);
			return true;
		}
	}
	return false;
}
#pragma code_seg()
