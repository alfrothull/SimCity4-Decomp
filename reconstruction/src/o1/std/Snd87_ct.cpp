// flags: o1
// Small methods of the sound stream/buffer class (service FDED7F31; names
// inferred). See dec/f19_snd1.cpp for the notation.
#include <stddef.h>
#include "gzcom.h"
#include <string>
#include "cRZString.h"
#include <string.h>
#include "cRZCriticalSection.h"

template <int N> struct SlotIdx {};
template <int N> struct Fill : Fill<N - 1> { virtual void f(SlotIdx<N>) = 0; };
template <> struct Fill<0> {};
#define IFACE(name, slot, ret, args) struct name : Fill<slot> { virtual ret m args = 0; }
#define FLD(T, off) (*(T *)((char *)this + (off)))

struct IComBase
{
	virtual long __stdcall QI(const void *, void **) = 0;
	virtual uint32_t __stdcall AddRef() = 0;
	virtual uint32_t __stdcall Release() = 0;
};
template <int N> struct CFill : CFill<N - 1> { virtual void f(SlotIdx<N>) = 0; };
template <> struct CFill<3> : IComBase {};
#define CIFACE(name, slot, ret, args) struct name : CFill<slot> { virtual ret __stdcall m args = 0; }
CIFACE(DSGetCurPos, 4, long, (uint32_t *, uint32_t *));
CIFACE(DSGetPan, 7, long, (long *));
CIFACE(DSGetFreq, 8, long, (uint32_t *));
CIFACE(DSGetStatus, 9, long, (uint32_t *));
CIFACE(DSSetCurPos, 13, long, (uint32_t));
CIFACE(DSSetVol, 15, long, (long));
CIFACE(DSSetPan, 16, long, (long));
CIFACE(DSSetFreq, 17, long, (uint32_t));
IFACE(S18b, 18, bool, ());
IFACE(S28i, 28, int, ());

IFACE(S4v, 4, void, ());
IFACE(S37d, 37, void, (int));
IFACE(S6r, 6, uint32_t, ());
IFACE(S7r, 7, uint32_t, ());
IFACE(S35v, 35, void, (uint32_t, uint32_t, uint32_t));

IFACE(S16b, 16, bool, ());
#include <set>
#include <utility>
#include <string.h>
extern cRZCriticalSection gSndCS;   // 0x00B54098
struct LessU91 { bool operator()(const uint32_t &a, const uint32_t &b) const { return a < b; } };
typedef std::set<uint32_t, LessU91> tSndBufSet91;
extern tSndBufSet91 gSndBufs;   // 0x00B5408C
typedef std::_Rb_tree<uint32_t, uint32_t, std::_Identity<uint32_t>, LessU91, std::allocator<uint32_t> > SetTreeU91;
#pragma code_seg(".text$0087707E")
template<> std::pair<SetTreeU91::iterator, bool> SetTreeU91::insert_unique(const SetTreeU91::value_type &v)
{
	_Link_type y = this->_M_header._M_data;
	_Link_type x = _M_root();
	bool comp = true;
	while (x != 0)
	{
		y = x;
		comp = _M_key_compare(std::_Identity<uint32_t>()(v), _S_key(x));
		x = comp ? _S_left(x) : _S_right(x);
	}
	iterator j = iterator(y);
	if (comp)
	{
		if (j == begin())
			return std::pair<iterator, bool>(_M_insert(x, y, v), true);
		else
			--j;
	}
	if (_M_key_compare(_S_key(j._M_node), std::_Identity<uint32_t>()(v)))
		return std::pair<iterator, bool>(_M_insert(x, y, v), true);
	return std::pair<iterator, bool>(j, false);
}
#pragma code_seg()
struct cLIText { void Ctor(); };   // 0x00578390 (cBrowserString)
template <class T, uint32_t iid, uint32_t srvid>
class cRZSysServPtrGameB
{
public:
	cRZSysServPtrGameB();
	~cRZSysServPtrGameB();
	T *srv;
};
class cIGZService106077D2 : public cIGZUnknown {};
struct cSndSvcPtr
{
	cSndSvcPtr();    // 0x007CE170
	~cSndSvcPtr();   // 0x007CE1A0
	void *p;
};
struct cSndLock { cSndLock(); ~cSndLock(); uint32_t data[2]; };   // 0x00930B91, 0x00930B02
struct IRelease91 { virtual void a0(); virtual void a1(); virtual void Release(); };
struct tSndRef { tSndRef() : object(0) {} ~tSndRef() { if (object) object->Release(); } IRelease91 *object; };
struct __declspec(novtable) cSndI0 { virtual void i0(); };
struct cSndI1 { virtual void i1(); };
struct cSndI2 { virtual void i2(); };
struct cSndI3 { virtual void i3(); };
struct cSndI4 { virtual void i4(); };
struct cSndI5 { virtual void i5(); };
struct SVct : cSndI0, cSndI1, cSndI2, cSndI3, cSndI4, cSndI5
{
	SVct();
	SVct(const cIGZString &name, int x);   // 0x008778A2
	~SVct();                         // 0x00877A12
	virtual void i0(); virtual void i1(); virtual void i2(); virtual void i3(); virtual void i4(); virtual void i5();
	bool M6990();                           // 0x00876990
	void M6A7B();                           // 0x00876A7B
	void M64B6();                           // 0x008764B6

	tSndRef f18;
	cRZString f1c;
	uint32_t f30;
	cRZString f34;
	bool f48, f49, f4a, f4b, f4c, f4d, f4e, f4f;
	uint32_t f50;
	bool f54;
	uint32_t f58, f5c, f60;
	cSndLock lock;            // +0x64
	bool f6c;
	uint32_t f70, f74;
	void *f78;
	int f7c;
	void *buffers[8];         // +0x80
	uint32_t fa0;
	char fa4[0x14];
	void *fb8;
	bool fbc;
	uint32_t fc0, fc4, fc8;
	bool fcc;
	void *fd0, *fd4;
};
#pragma code_seg(".text$00877672")
SVct::SVct()
	: f30(0), f48(false), f49(false), f4a(false), f4b(false), f4c(false), f4d(false), f4e(false), f4f(false), f50(0x400), f54(false), f58(0), f5c(2), f60(0x40), f6c(false), f78(0), f7c(0), fa0(0), fb8(0), fbc(false), fc0(1), fc4(0x100E0), fc8(0), fcc(false), fd0(0), fd4(0)
{
	for (int i = 0; i < 8; i++)
		buffers[i] = 0;
	memset(fa4, 0, 0x14);
	cRZSysServPtrGameB<cIGZService106077D2, 0x106077D2, 0x23CECBA0> a;
	fd0 = a.srv;
	cSndSvcPtr b;
	fd4 = b.p;
	{
		cRZCriticalSectionHolder guard(gSndCS);
		gSndBufs.insert((uint32_t)this);
	}
}
#pragma code_seg(".text$008778A2")
SVct::SVct(const cIGZString &name, int x)
	: f30(0), f34(name), f48(false), f49(false), f4a(false), f4b(false), f4c(false), f4d(false), f4e(false), f4f(false), f50(0x400), f54(false), f58(0), f5c(1), f60(0x40), f6c(false), f78(0), f7c(x), fa0(0), fb8(0), fbc(false), fc0(1), fc4(0x100E0), fc8(0), fd0(0), fd4(0)
{
	for (int i = 0; i < 8; i++)
		buffers[i] = 0;
	memset(fa4, 0, 0x14);
	cRZSysServPtrGameB<cIGZService106077D2, 0x106077D2, 0x23CECBA0> a;
	fd0 = a.srv;
	cSndSvcPtr b;
	fd4 = b.p;
	{
		cRZCriticalSectionHolder guard(gSndCS);
		gSndBufs.insert((uint32_t)this);
	}
}
#pragma code_seg(".text$00877A12")
SVct::~SVct()
{
	{
		cRZCriticalSectionHolder guard(gSndCS);
	}
	if (M6990())
		M6A7B();
	{
		cRZCriticalSectionHolder guard(gSndCS);
		tSndBufSet91::iterator it = gSndBufs.find((uint32_t)this);
		if (it != gSndBufs.end())
			gSndBufs.erase(it);
	}
	M64B6();
}

#pragma code_seg()

template class std::set<uint32_t, LessU91>;
// submitted: 68656c6c; model claude-opus-5-6
