// flags: o1
// A window over the framework's base class cGZWin (cGZWin.h) and its interface cIGZWin.
#include <stddef.h>
#include <time.h>
#include <stdlib.h>
#include <list>
#include <map>
#include <string>
#include <algorithm>
#include <vector>
#include "cGZWinListBox.h"

#pragma warning(disable: 4716)

class cIObjCmp70
{
public:
	virtual void S0() = 0; virtual void S1() = 0; virtual void S2() = 0; virtual void S3() = 0;
	virtual void S4() = 0; virtual void S5() = 0; virtual void S6() = 0; virtual void S7() = 0;
	virtual void S8() = 0; virtual void S9() = 0; virtual void S10() = 0; virtual void S11() = 0;
	virtual void S12() = 0; virtual void S13() = 0; virtual void S14() = 0; virtual void S15() = 0;
	virtual void S16() = 0; virtual void S17() = 0; virtual void S18() = 0; virtual void S19() = 0;
	virtual void S20() = 0; virtual void S21() = 0;
	virtual int32_t Compare(const cLBItem &a, const cLBItem &b, bool cs) = 0;   // slot 22
};
class cISvc70
{
public:
	virtual void S0() = 0; virtual void S1() = 0; virtual void S2() = 0; virtual void S3() = 0;
	virtual void S4() = 0; virtual void S5() = 0; virtual void S6() = 0; virtual void S7() = 0;
	virtual void S8() = 0; virtual void S9() = 0; virtual void S10() = 0; virtual void S11() = 0;
	virtual void S12() = 0; virtual void S13() = 0; virtual void S14() = 0; virtual void S15() = 0;
	virtual void S16() = 0; virtual void S17() = 0; virtual void S18() = 0; virtual void S19() = 0;
	virtual void S20() = 0; virtual void S21() = 0; virtual void S22() = 0; virtual void S23() = 0;
	virtual void S24() = 0; virtual void S25() = 0; virtual void S26() = 0; virtual void S27() = 0;
	virtual void S28() = 0; virtual void S29() = 0; virtual void S30() = 0; virtual void S31() = 0;
	virtual void S32() = 0; virtual void S33() = 0; virtual void S34() = 0; virtual void S35() = 0;
	virtual void S36() = 0; virtual void S37() = 0;
	virtual cIObjCmp70 *GetObj(int32_t n) = 0;   // slot 38
};
cISvc70 *RZGetService913D7A70();   // 0x00913D7A

struct cLBCmp70
{
	cIObjCmp70 *p;
	bool operator()(const cLBItem &a, const cLBItem &b) const { return p->Compare(a, b, true) < 0; }
};

// ---- f184: the vector<cLBItem>(n) constructor at 0x009CAAB7 written out through a
// derived struct (the default-constructed fill element is a plain layout copy
// of cLBItem: its constructor is the string constructor 0x00578390 and the
// destructor stores no vptr).
void __cdecl RZSTLFree184(void *p);   // 0x0090CF63
struct cLBTmp184
{
	void *vt;
	char *s0, *s1, *s2;
	uint32_t rc;
	uint32_t value;
	cLBTmp184 &Init();   // 0x00578390
	~cLBTmp184() { if (s0) RZSTLFree184(s0); }
};
#define protected public
struct cLBVec184 : public std::_Vector_base<cLBItem, std::allocator<cLBItem> >
{
	cLBVec184(size_t n);
};

#pragma code_seg(".text$009CAAB7")
cLBVec184::cLBVec184(size_t n) : std::_Vector_base<cLBItem, std::allocator<cLBItem> >(n, std::allocator<cLBItem>())
{
	cLBTmp184 tmp;
	tmp.Init();
	tmp.value = 0;
	_M_finish = std::uninitialized_fill_n(_M_start, n, *(const cLBItem *)&tmp);
}

#pragma code_seg()
