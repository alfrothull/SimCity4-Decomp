// flags: o1
// Second image family converter (inferred name cGZImageConv2_0097CB63): turns a DIB or
// the game's compressed image blobs into a drawing buffer (class id C470D325,
// held at +0x1C) and back. Object layout: persist resource base (0x18 bytes),
// the converter interface at +0x18 (vtable 0x00AD9484) and the buffer at +0x1C.
#include <string.h>
#include "gzcom.h"
#include "cIGZPersistDBSerialRecord.h"

struct cGZPersistResourceKey
{
	uint32_t type;
	uint32_t group;
	uint32_t instance;
};

struct tFmt_0097CB63
{
	uint32_t a, b;
	tFmt_0097CB63(int v);          // 0x0044A490

};

// the drawing buffer (class C470D325, interface 20732180); slots by offset
class tBuf_0097CB63 : public cIGZUnknown
{
public:
	virtual bool SetSize(uint32_t w, uint32_t h, tFmt_0097CB63 f) = 0;   // +0x0C
	virtual void Reset() = 0;                                  // +0x10
	virtual void s5_0097CB63() = 0;
	virtual bool Lock(uint32_t flags) = 0;                     // +0x18
	virtual bool Unlock(uint32_t flags) = 0;                   // +0x1C
	virtual void s8_0097CB63() = 0;
	virtual uint32_t GetWidth() = 0;                           // +0x24
	virtual uint32_t GetHeight() = 0;                          // +0x28
	virtual void s11_0097CB63() = 0; virtual void s12_0097CB63() = 0; virtual void s13_0097CB63() = 0; virtual void s14_0097CB63() = 0;
	virtual tFmt_0097CB63 GetFormat_0097CB63() = 0;                              // +0x3C
	virtual int32_t GetBitsPerPixel() = 0;                     // +0x40
	virtual uint32_t GetBytesPerPixel_0097CB63() = 0;                   // +0x44
	virtual void s18_0097CB63() = 0; virtual void s19_0097CB63() = 0; virtual void s20_0097CB63() = 0; virtual void s21_0097CB63() = 0;
	virtual void PutPixel_0097CB63(uint32_t x, uint32_t y, uint32_t c) = 0;   // +0x58
	virtual void s23_0097CB63() = 0; virtual void s24_0097CB63() = 0; virtual void s25_0097CB63() = 0; virtual void s26_0097CB63() = 0;
	virtual void s27_0097CB63() = 0; virtual void s28_0097CB63() = 0; virtual void s29_0097CB63() = 0;
	virtual uint32_t MakeColor(uint8_t r, uint8_t g, uint8_t b) = 0;   // +0x78
	virtual void ColorToRGB(uint32_t c, uint8_t *r, uint8_t *g, uint8_t *b) = 0;   // +0x7C
	virtual void s32_0097CB63() = 0; virtual void s33_0097CB63() = 0;
	virtual uint8_t *Bits() = 0;                               // +0x88
	virtual int32_t Pitch() = 0;                               // +0x8C
};

struct tBih_0097CB63          // BITMAPINFOHEADER
{
	uint32_t size;
	uint32_t width;
	uint32_t height;
	uint16_t planes;
	uint16_t bitCount;
	uint32_t compression;
	uint32_t sizeImage;
	uint32_t xppm, yppm;
	uint32_t clrUsed;
	uint32_t clrImportant;
};

#pragma pack(push, 2)
struct tBfh_0097CB63          // BITMAPFILEHEADER
{
	uint16_t type;
	uint32_t size;
	uint16_t reserved1;
	uint16_t reserved2;
	uint32_t offBits;
};
#pragma pack(pop)

struct tHdr5_0097CB63         // the game's own 0x14 byte image header
{
	uint32_t type;
	uint32_t size;
	uint32_t width;
	uint32_t height;
	int32_t fmt;
};

struct tHdr3_0097CB63
{
	uint32_t type;
	uint32_t width;
	uint32_t height;
};

class cGZPersistResourceImpl_0097CB63 : public cIGZUnknown
{
public:
	cGZPersistResourceImpl_0097CB63();    // 0x00975633
	virtual bool QueryInterface(uint32_t iid, void **outPtr);   // 0x00975395
	virtual uint32_t AddRef();                                   // 0x009753B7
	virtual uint32_t Release();                                  // 0x009753C5
	virtual void GetKey_0097CB63(cGZPersistResourceKey *key);             // 0x009753EA
	virtual bool SetKey_0097CB63(const cGZPersistResourceKey &key);       // 0x00975402
	virtual bool Unused05();
	virtual bool Unused06();
	virtual bool Unused07();
	virtual bool Unused08();
	virtual bool Unused09();
	virtual bool SetInstance_0097CB63(uint32_t instance);                 // 0x0097541C
	virtual bool Unused11();
	virtual ~cGZPersistResourceImpl_0097CB63();   // 0x0097538E

	uint32_t refCount;      // +4
	uint32_t field8;                 // +8
	cGZPersistResourceKey key;       // +0xC
};

// the converter interface at +0x18 (all slots pure in the original vtable 0x00AD96EC)
class cIGZImgConv_0097CB63 : public cIGZUnknown
{
public:
	virtual bool SetBuffer_0097CB63(cIGZUnknown *b) = 0;                              // +0x0C
	virtual bool GetBuffer_0097CB63(void **out) = 0;                                  // +0x10
	virtual bool QueryBuffer_0097CB63(uint32_t iid, void **out) = 0;                  // +0x14
	virtual bool Load(cIGZPersistDBSerialRecord *rec, const tFmt_0097CB63 *fmt) = 0;  // +0x18
	virtual bool Save(cIGZPersistDBSerialRecord *rec, uint32_t type) = 0;    // +0x1C
};

class cGZImageConv2_0097CB63 : public cGZPersistResourceImpl_0097CB63, public cIGZImgConv_0097CB63
{
public:
	cGZImageConv2_0097CB63();                  // 0x0097D636
	virtual ~cGZImageConv2_0097CB63();         // 0x0097C67B

	virtual bool QueryInterface(uint32_t iid, void **outPtr);   // 0x0097C6A3
	virtual uint32_t AddRef();                                   // 0x00983E31
	virtual uint32_t Release();                                  // 0x00983E36

	virtual bool SetBuffer_0097CB63(cIGZUnknown *b);                              // 0x0097DCCD
	virtual bool GetBuffer_0097CB63(void **out);                                  // 0x0097CFF1
	virtual bool QueryBuffer_0097CB63(uint32_t iid, void **out);                  // 0x0097D00B
	virtual bool Load(cIGZPersistDBSerialRecord *rec, const tFmt_0097CB63 *fmt);  // 0x0097D6D9
	virtual bool Save(cIGZPersistDBSerialRecord *rec, uint32_t type);    // 0x0097D675

	bool CheckBih_0097CB63(const tBih_0097CB63 *h);                                       // 0x0097C6F4
	bool Conv4_0097CB63(const tBih_0097CB63 *h, const uint8_t *src);                      // 0x0097C71A
	bool Conv8_0097CB63(const tBih_0097CB63 *h, const uint8_t *src);                      // 0x0097C7CE
	bool Conv8b_0097CB63(const tBih_0097CB63 *h, const uint8_t *src);                     // 0x0097C86A
	bool Conv24_0097CB63(const tBih_0097CB63 *h, const uint8_t *src);                     // 0x0097C8D8
	bool Fill24_0097CB63(const tBih_0097CB63 *h, const uint8_t *src);                     // 0x0097C995
	bool Fill32_0097CB63(const tBih_0097CB63 *h, const uint8_t *src);                     // 0x0097CA19
	bool LoadRaw32_0097CB63(cIGZPersistDBSerialRecord *rec, const tHdr3_0097CB63 *h, const tFmt_0097CB63 *fmt);   // 0x0097CA88
	bool SaveBmp(cIGZPersistDBSerialRecord *rec);                       // 0x0097CB63
	bool ConvertRows_0097CB63(const tBih_0097CB63 *h, const uint8_t *src);                // 0x0097D01C
	bool LoadBmp_0097CB63(cIGZPersistDBSerialRecord *rec, const tFmt_0097CB63 *fmt);      // 0x0097D0C5
	bool LoadType1_0097CB63(cIGZPersistDBSerialRecord *rec, const tHdr5_0097CB63 *h, const tFmt_0097CB63 *fmt);   // 0x0097D21F
	bool LoadType2_0097CB63(cIGZPersistDBSerialRecord *rec, const tHdr5_0097CB63 *h, const tFmt_0097CB63 *fmt);   // 0x0097D345
	bool SaveType2_0097CB63(cIGZPersistDBSerialRecord *rec);                     // 0x0097D4A8

protected:
	tBuf_0097CB63 *buf;        // +0x1C
};

#pragma code_seg(".text$0097CB63")
bool cGZImageConv2_0097CB63::SaveBmp(cIGZPersistDBSerialRecord *rec)
{
	if (buf->GetBitsPerPixel() != 16)
		return false;
	uint32_t w = buf->GetWidth();
	uint32_t h = buf->GetHeight();
	uint32_t pitch16 = (uint32_t)buf->Pitch() >> 1;
	uint32_t stride = (((w * 3 - 1) | 3) + 1);
	uint32_t total = stride * h;
	tBfh_0097CB63 bfh;
	bfh.type = 0x4D42;
	bfh.size = total + 0x36;
	bfh.reserved1 = 0;
	bfh.reserved2 = 0;
	bfh.offBits = 0x36;
	tBih_0097CB63 bih;
	bih.size = 0x28;
	bih.width = w;
	bih.height = h;
	bih.planes = 1;
	bih.bitCount = 0x18;
	bih.compression = 0;
	bih.sizeImage = total;
	bih.xppm = 0;
	bih.yppm = 0;
	bih.clrUsed = 0;
	bih.clrImportant = 0;
	uint8_t stackbuf[0x10000];
	uint8_t *heap = 0;
	uint8_t *out;
	uint8_t *row;
	if (total > 0x10000)
	{
		out = new uint8_t[total];
		heap = out;
		row = out + (h - 1) * stride;
	}
	else
	{
		row = stackbuf + (h - 1) * stride;
		out = stackbuf;
	}
	uint16_t *src = (uint16_t *)buf->Bits();
	for (uint32_t y = h; y != 0; y--)
	{
		uint8_t *p = row;
		for (uint32_t x = 0; x < w; x++)
		{
			buf->ColorToRGB(src[x], p + 2, p + 1, p);
			p += 3;
		}
		row -= stride;
		src += pitch16;
	}
	rec->SetFieldVoid(&bfh, 0xE);
	rec->SetFieldVoid(&bih, 0x28);
	rec->SetFieldVoid(out, total);
	operator delete(heap);
	return true;
}
#pragma code_seg()
// submitted: noratheexplora
