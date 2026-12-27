// Device state of the Direct3D 7 driver: draws and clears the queued primitives.
#pragma optimize("a", on)   // must come before the types; some neighbouring functions match only without it
#include <vector>
#include "cRZRefCount.h"
typedef unsigned int uint32_t;
typedef unsigned short uint16_t;

namespace nSGLDX7
{
template <int N> struct Idx {};
template <int N> struct Fill : Fill<N - 1> { virtual void f(Idx<N>) = 0; };
template <> struct Fill<0> {};

class IUnk7
{
public:
	virtual long __stdcall QueryInterface(const void *, void **) = 0;
	virtual uint32_t __stdcall AddRef() = 0;
	virtual uint32_t __stdcall Release() = 0;
};
class IDDraw7;
class ID3D7;
class ID3DDev7 : public Fill<31>
{
public:
	virtual long __stdcall DrawPrimitiveVB(uint32_t type, void *vb, uint32_t start, uint32_t count, uint32_t flags) = 0;
	virtual long __stdcall DrawIndexedPrimitiveVB(uint32_t type, void *vb, uint32_t start, uint32_t count, uint16_t *idx, uint32_t idxCount, uint32_t flags) = 0;
};

class cSurfPtr   // reference-counted interface pointer
{
public:
	IUnk7 *p;
};

struct sTexEntry   // one vertex buffer, 0x30 bytes
{
	sTexEntry(const sTexEntry &o);               // 0x008895B0
	sTexEntry &operator=(const sTexEntry &o);    // 0x00889620
	IDDraw7 *dd;           // +0x00
	ID3D7 *d3d;            // +0x04
	cSurfPtr vb;           // +0x08
	int capacity;          // +0x0C
	uint32_t fmt;          // +0x10
	uint32_t caps;         // +0x14
	void *lockPtr;         // +0x18
	int cursor;            // +0x1C
	int start;             // +0x20
	int batchStart;        // +0x24
	uint32_t stride;       // +0x28
	bool discard;          // +0x2C
	bool locked;           // +0x2D
};

struct sDraw
{
	uint32_t prim, start, count;
	uint16_t *idx;
	uint32_t idxCount;
};

class cDrawList : public std::vector<sDraw>
{
public:
	void ClearAll();   // 0x00889B00
};

class cDrvView;

class cIDevState
{
public:
	virtual bool QueryInterfaceDS(uint32_t iid, void **out) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual uint32_t V3(uint32_t) = 0;
	virtual uint32_t GetField10(uint32_t index) = 0;
	virtual uint32_t GetField0C(uint32_t index) = 0;
	virtual void *Lock(uint32_t index, uint32_t count) = 0;
	virtual void *Alloc(uint32_t index, uint32_t count) = 0;
	virtual void Unlock(uint32_t index) = 0;
	virtual void Draw(uint32_t index, uint32_t prim) = 0;
	virtual void DrawIndexed(uint32_t index, uint32_t prim, uint32_t idxCount, uint16_t *idx) = 0;
	virtual void RecreateAll() = 0;
};

class cDevState : public cIDevState, public cRZRefCount
{
public:
	cDevState();                                         // 0x00889D80
	virtual ~cDevState();                                // deleting destructor 0x0088A140
	virtual bool QueryInterfaceDS(uint32_t iid, void **out);   // 0x00889220
	virtual uint32_t AddRef() { return cRZRefCount::AddRef(); }
	virtual uint32_t Release() { return cRZRefCount::Release(); }
	virtual uint32_t V3(uint32_t) { return 0; }
	virtual uint32_t GetField10(uint32_t index);         // 0x00889780
	virtual uint32_t GetField0C(uint32_t index);         // 0x008897A0
	virtual void *Lock(uint32_t index, uint32_t count);   // 0x0088A1F0
	virtual void *Alloc(uint32_t index, uint32_t count); // 0x008897C0
	virtual void Unlock(uint32_t index);                 // 0x00889AC0
	virtual void Draw(uint32_t index, uint32_t prim);    // 0x00889820
	virtual void DrawIndexed(uint32_t index, uint32_t prim, uint32_t idxCount, uint16_t *idx);   // 0x00889870
	virtual void RecreateAll();                          // 0x008898D0
	long Update();                                       // 0x00889BF0
private:
	cDrvView *owner;                  // +0x0C
	ID3D7 *d3d;                       // +0x10
	ID3DDev7 *dev;                    // +0x14
	cDrawList draws;         // +0x18
	std::vector<uint16_t> indices;    // +0x24
	uint32_t indexUsed;               // +0x30
	std::vector<sTexEntry> buffers;   // +0x34
};

#pragma code_seg(".text$00889BF0")
long cDevState::Update()
{
	long hr = 0;
	if (!draws.empty())
	{
		if (!d3d)
			return 0x80004005;
		sDraw *it = draws.begin();
		sDraw *end = draws.end();
		sTexEntry *buffer = buffers.begin();
		if (it != end)
		{
			ID3DDev7 *d = dev;
			do
			{
				long r;
				if (it->idx)
					r = d->DrawIndexedPrimitiveVB(it->prim, buffer->vb.p, it->start, it->count, it->idx, it->idxCount, 0);
				else
					r = d->DrawPrimitiveVB(it->prim, buffer->vb.p, it->start, it->count, 0);
				hr = r;
			} while (++it != end);
		}
		draws.ClearAll();
	}
	return hr;
}
#pragma code_seg()
}
// submitted: alfrothull; model claude-opus-5-6
