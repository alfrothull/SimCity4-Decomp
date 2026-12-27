// Vertex buffer entry of the Direct3D 7 driver: (re)creates the buffer; count 0 only releases it.
#pragma optimize("a", on)   // must come before the types; some neighbouring functions match only without it
typedef unsigned int uint32_t;

namespace nSGLDX7
{
uint32_t VertexFormatToFVF(uint32_t format);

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
class IDDraw7 : public Fill<26> { public: virtual long __stdcall TestCooperativeLevel() = 0; };
class ID3D7 : public Fill<5> { public: virtual long __stdcall CreateVertexBuffer(void *desc, IUnk7 **vb, uint32_t flags) = 0; };

class cSurfPtr   // reference-counted interface pointer
{
public:
	void Reset()
	{
		if (p)
		{
			IUnk7 *t = p;
			p = 0;
			t->Release();
		}
	}
	IUnk7 *p;
};

struct sTexEntry   // one vertex buffer, 0x30 bytes
{
	long Create(int count);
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

#pragma code_seg(".text$008896B0")
long sTexEntry::Create(int count)
{
	capacity = count;
	cursor = 0;
	lockPtr = 0;
	discard = false;
	vb.Reset();
	if (count != 0)
	{
		if (dd->TestCooperativeLevel() < 0)
			return 0x80004005;
		struct { uint32_t size, caps, fvf, count; } desc;
		desc.size = 0x10;
		desc.caps = caps;
		desc.fvf = VertexFormatToFVF(fmt);
		desc.count = capacity;
		vb.Reset();
		long hr = d3d->CreateVertexBuffer(&desc, &vb.p, 0);
		if (hr < 0)
		{
			capacity = 0;
			vb.Reset();
			return hr;
		}
	}
	return 0;
}

#pragma code_seg()
}
// submitted: alfrothull; model claude-opus-5-6
