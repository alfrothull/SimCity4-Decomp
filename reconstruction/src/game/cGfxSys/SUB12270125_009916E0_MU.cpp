// cGZBufferSimGLCache_009916E0 (class tables): the constructor. A tiled OpenGL cache of a software buffer
// (sibling methods: 00991440 InitCache_009916E0, 009913B0 ShutdownCache_009916E0, 00990FF0 Refresh_009916E0).
#include <deque>
#include <vector>
#include "gzcom.h"
#include "cRZRefCount.h"

// one tile (as in the integrated deque code, GfxSysDeque.cpp)
struct sEl_009916E0 { std::vector<int> v; unsigned a, b; };

class cIGZBufferGLCache_009916E0 : public cIGZUnknown   // vtable 0x00ADB26C
{
public:
	virtual bool Init(cIGZUnknown *buffer) = 0;
	virtual bool Shutdown() = 0;
	virtual bool InitCache_009916E0(uint32_t flags) = 0;
	virtual void ShutdownCache_009916E0() = 0;
	virtual bool IsDirty_009916E0() = 0;
	virtual void Invalidate() = 0;
	virtual bool IsAllocated_009916E0() = 0;
	virtual bool Refresh_009916E0(uint32_t flags) = 0;
	virtual void vfn_0x2c_009916E0() = 0;
};

class cIGZBufferClient_009916E0 : public cIGZUnknown   // vtable 0x00ADB29C (name inferred)
{
public:
	virtual void vfn_0x0c_009916E0() = 0;
	virtual void vfn_0x10_009916E0() = 0;
	virtual void vfn_0x14_009916E0() = 0;
};

class cGZBufferSimGLCache_009916E0 : public cIGZBufferGLCache_009916E0, public cIGZBufferClient_009916E0, public cRZRefCount
{
public:
	cGZBufferSimGLCache_009916E0();   // 0x009916E0

	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init(cIGZUnknown *buffer);
	virtual bool Shutdown();
	virtual bool InitCache_009916E0(uint32_t flags);
	virtual void ShutdownCache_009916E0();
	virtual bool IsDirty_009916E0();
	virtual void Invalidate();
	virtual bool IsAllocated_009916E0();
	virtual bool Refresh_009916E0(uint32_t flags);
	virtual void vfn_0x2c_009916E0();
	virtual void vfn_0x0c_009916E0();
	virtual void vfn_0x10_009916E0();
	virtual void vfn_0x14_009916E0();

private:
	cIGZUnknown *mpBuffer;             // +0x10 (set by Init)
	std::vector<uint32_t> mTextures;   // +0x14
	uint32_t mTextureFormat_009916E0;           // +0x20
	std::deque<sEl_009916E0> mTiles;            // +0x24
	uint32_t pad_0x4c[4];
	bool mbAllocated;                  // +0x5c
	uint32_t mField60;                 // +0x60
};

#pragma code_seg(".text$009916E0")
cGZBufferSimGLCache_009916E0::cGZBufferSimGLCache_009916E0()
	: mTextureFormat_009916E0(0)
{
	mbAllocated = false;
	mField60 = 0;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
