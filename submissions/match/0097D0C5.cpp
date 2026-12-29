// flags: o1
#include "gzcom.h"

class cIGZString;
class cIGZVariant;

struct cGZPersistResourceKey
{
	uint32_t type;
	uint32_t group;
	uint32_t instance;
};

class cIGZPersistDBRecord;

// (each pair is declared value first; MSVC lays overload groups out in reverse)
class cIGZPersistDBSerialRecord : public cIGZUnknown
{
public:
	virtual cIGZPersistDBRecord *AsIGZPersistDBRecord() = 0;
	virtual bool GetFieldUint8(uint8_t &value) = 0;
	virtual bool GetFieldUint8(uint8_t *values, uint32_t count) = 0;
	virtual bool GetFieldSint8(int8_t &value) = 0;
	virtual bool GetFieldSint8(int8_t *values, uint32_t count) = 0;
	virtual bool GetFieldUint16(uint16_t &value) = 0;
	virtual bool GetFieldUint16(uint16_t *values, uint32_t count) = 0;
	virtual bool GetFieldSint16(int16_t &value) = 0;
	virtual bool GetFieldSint16(int16_t *values, uint32_t count) = 0;
	virtual bool GetFieldUint32(uint32_t &value) = 0;
	virtual bool GetFieldUint32(uint32_t *values, uint32_t count) = 0;
	virtual bool GetFieldSint32(int32_t &value) = 0;
	virtual bool GetFieldSint32(int32_t *values, uint32_t count) = 0;
	virtual bool GetFieldUint64(uint64_t &value) = 0;
	virtual bool GetFieldUint64(uint64_t *values, uint32_t count) = 0;
	virtual bool GetFieldSint64(int64_t &value) = 0;
	virtual bool GetFieldSint64(int64_t *values, uint32_t count) = 0;
	virtual bool GetFieldFloat32(float &value) = 0;
	virtual bool GetFieldFloat32(float *values, uint32_t count) = 0;
	virtual bool GetFieldFloat64(double &value) = 0;
	virtual bool GetFieldFloat64(double *values, uint32_t count) = 0;
	virtual bool GetFieldString(cIGZString &value) = 0;
	virtual bool GetFieldResKey(cGZPersistResourceKey &value) = 0;
	virtual bool GetFieldVariant(cIGZVariant **value) = 0;
	virtual bool GetFieldVoid(void *data, uint32_t size) = 0;
	virtual bool SetFieldUint8(uint8_t value) = 0;
	virtual bool SetFieldUint8(const uint8_t *values, uint32_t count) = 0;
	virtual bool SetFieldSint8(int8_t value) = 0;
	virtual bool SetFieldSint8(const int8_t *values, uint32_t count) = 0;
	virtual bool SetFieldUint16(uint16_t value) = 0;
	virtual bool SetFieldUint16(const uint16_t *values, uint32_t count) = 0;
	virtual bool SetFieldSint16(int16_t value) = 0;
	virtual bool SetFieldSint16(const int16_t *values, uint32_t count) = 0;
	virtual bool SetFieldUint32(uint32_t value) = 0;
	virtual bool SetFieldUint32(const uint32_t *values, uint32_t count) = 0;
	virtual bool SetFieldSint32(int32_t value) = 0;
	virtual bool SetFieldSint32(const int32_t *values, uint32_t count) = 0;
	virtual bool SetFieldUint64(uint64_t value) = 0;
	virtual bool SetFieldUint64(const uint64_t *values, uint32_t count) = 0;
	virtual bool SetFieldSint64(int64_t value) = 0;
	virtual bool SetFieldSint64(const int64_t *values, uint32_t count) = 0;
	virtual bool SetFieldFloat32(float value) = 0;
	virtual bool SetFieldFloat32(const float *values, uint32_t count) = 0;
	virtual bool SetFieldFloat64(double value) = 0;
	virtual bool SetFieldFloat64(const double *values, uint32_t count) = 0;
	virtual bool SetFieldString(const cIGZString &value) = 0;
	virtual bool SetFieldResKey(const cGZPersistResourceKey &value) = 0;
	virtual bool SetFieldVariant(const cIGZVariant *value) = 0;
	virtual bool SetFieldVoid(const void *data, uint32_t size) = 0;
	virtual uint32_t GetSize() = 0;
	virtual bool SetSize(uint32_t size) = 0;
	virtual uint32_t GetPosition() = 0;
	virtual bool SeekAbsolute(uint32_t position) = 0;
	virtual bool SeekRelative(int32_t offset) = 0;
};

struct tFmt
{
	uint32_t format;
	uint32_t bitsPerPixel;
};

class cIGZBuffer : public cIGZUnknown
{
public:
	virtual bool Init(uint32_t w, uint32_t h, tFmt f) = 0;   // +0x0C
	virtual bool Shutdown() = 0;                                  // +0x10
	virtual bool Uninitialize() = 0;
	virtual bool Lock(uint32_t flags) = 0;                     // +0x18
	virtual bool Unlock(uint32_t flags) = 0;                   // +0x1C
	virtual void s8() = 0;
	virtual uint32_t Width() = 0;                           // +0x24
	virtual uint32_t Height() = 0;                          // +0x28
	virtual void s11() = 0; virtual void s12() = 0; virtual void s13() = 0; virtual void s14() = 0;
	virtual tFmt GetColorType() = 0;                              // +0x3C
	virtual int32_t GetBitsPerPixel() = 0;                     // +0x40
	virtual uint32_t GetBytesPerPixel() = 0;                   // +0x44
	virtual void s18() = 0; virtual void s19() = 0; virtual void s20() = 0; virtual void s21() = 0;
	virtual void SetPixel(uint32_t x, uint32_t y, uint32_t c) = 0;   // +0x58
	virtual void s23() = 0; virtual void s24() = 0; virtual void s25() = 0; virtual void s26() = 0;
	virtual void s27() = 0; virtual void s28() = 0; virtual void s29() = 0;
	virtual uint32_t ConvertRGBValueToNative(uint8_t r, uint8_t g, uint8_t b) = 0;   // +0x78
	virtual void ConvertNativeValueToRGB(uint32_t c, uint8_t *r, uint8_t *g, uint8_t *b) = 0;   // +0x7C
	virtual void s32() = 0; virtual void s33() = 0;
	virtual uint8_t *GetColorSurfaceBits() = 0;                               // +0x88
	virtual int32_t GetColorSurfaceStride() = 0;                               // +0x8C
};

struct tBih          // BITMAPINFOHEADER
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

struct tBmi          // BITMAPINFO with 256 colors
{
	tBih h;
	uint32_t pal[256];
};

class cGZPersistResourceImpl : public cIGZUnknown
{
public:
	cGZPersistResourceImpl();    // 0x00975633
	virtual bool QueryInterface(uint32_t iid, void **outPtr);   // 0x00975395
	virtual uint32_t AddRef();                                   // 0x009753B7
	virtual uint32_t Release();                                  // 0x009753C5
	virtual void GetKey(cGZPersistResourceKey *key);             // 0x009753EA
	virtual bool SetKey(const cGZPersistResourceKey &key);       // 0x00975402
	virtual bool Unused05();
	virtual bool Unused06();
	virtual bool Unused07();
	virtual bool Unused08();
	virtual bool Unused09();
	virtual bool SetInstance(uint32_t instance);                 // 0x0097541C
	virtual bool Unused11();
	virtual ~cGZPersistResourceImpl();   // 0x0097538E

	uint32_t refCount;      // +4
	uint32_t field8;                 // +8
	cGZPersistResourceKey key;       // +0xC
};

// the converter interface at +0x18 (all slots pure in the original vtable 0x00AD96EC)
class cIGZImgConv : public cIGZUnknown
{
public:
	virtual bool SetBuffer(cIGZUnknown *b) = 0;                              // +0x0C
	virtual bool GetBuffer(void **out) = 0;                                  // +0x10
	virtual bool QueryBuffer(uint32_t iid, void **out) = 0;                  // +0x14
	virtual bool Load(cIGZPersistDBSerialRecord *rec, const tFmt *fmt) = 0;  // +0x18
	virtual bool Save(cIGZPersistDBSerialRecord *rec, uint32_t type) = 0;    // +0x1C
};

class cGZImageConv2 : public cGZPersistResourceImpl, public cIGZImgConv
{
public:
	cGZImageConv2();                  // 0x0097D636
	virtual ~cGZImageConv2();         // 0x0097C67B

	virtual bool QueryInterface(uint32_t iid, void **outPtr);   // 0x0097C6A3
	virtual uint32_t AddRef();                                   // 0x00983E31
	virtual uint32_t Release();                                  // 0x00983E36

	virtual bool SetBuffer(cIGZUnknown *b);                              // 0x0097DCCD
	virtual bool GetBuffer(void **out);                                  // 0x0097CFF1
	virtual bool QueryBuffer(uint32_t iid, void **out);                  // 0x0097D00B
	virtual bool Load(cIGZPersistDBSerialRecord *rec, const tFmt *fmt);  // 0x0097D6D9
	virtual bool Save(cIGZPersistDBSerialRecord *rec, uint32_t type);    // 0x0097D675

	bool CheckBih(const tBih *h);                                       // 0x0097C6F4
	bool Conv4(const tBih *h, const uint8_t *src);                      // 0x0097C71A
	bool Conv8(const tBih *h, const uint8_t *src);                      // 0x0097C7CE
	bool Conv8b(const tBih *h, const uint8_t *src);                     // 0x0097C86A
	bool Conv24(const tBih *h, const uint8_t *src);                     // 0x0097C8D8
	bool Fill24(const tBih *h, const uint8_t *src);                     // 0x0097C995
	bool Fill32(const tBih *h, const uint8_t *src);                     // 0x0097CA19
	bool SaveBmp(cIGZPersistDBSerialRecord *rec);                       // 0x0097CB63
	bool ConvertRows(const tBih *h, const uint8_t *src);                // 0x0097D01C
	bool LoadBmp(cIGZPersistDBSerialRecord *rec, const tFmt *fmt);      // 0x0097D0C5
	bool SaveType2(cIGZPersistDBSerialRecord *rec);                     // 0x0097D4A8

protected:
	cIGZBuffer *buf;        // +0x1C
};

#pragma code_seg(".text$0097D0C5")
// Reads a DIB (header, palette, pixels) from the record into the drawing buffer. Bitmaps of up to 64 KB are read by way of the stack.
bool cGZImageConv2::LoadBmp(cIGZPersistDBSerialRecord *rec, const tFmt *fmt)
{
	tBmi bmi;
	uint8_t stackPixels[0x10000];
	tBih &header = bmi.h;

	bool valid = rec->GetFieldVoid(&header, sizeof(header));
	if (valid)
		valid = CheckBih(&header);
	if (!valid)
		return false;

	buf->Shutdown();
	if (!buf->Init(header.width, header.height, *fmt))
		return false;
	if (!buf->Lock(0x8080))
		return false;

	uint8_t *heapPixels = 0;
	uint32_t size = (((header.bitCount * header.width - 1) | 7) + 1) >> 3;   // bytes in a row
	size = (((size - 1) | 3) + 1) * header.height;                           // rows are padded to 4 bytes
	bool result = false;
	uint8_t *pixels;
	if (size > sizeof(stackPixels))
		heapPixels = pixels = new uint8_t[size];
	else
		pixels = stackPixels;

	switch (header.bitCount)
	{
	case 4:
		if (rec->GetFieldVoid(bmi.pal, header.clrUsed ? header.clrUsed * 4 : 16 * 4) && pixels && rec->GetFieldVoid(pixels, size))
			result = ConvertRows(&header, pixels);
		break;
	case 8:
		if (rec->GetFieldVoid(bmi.pal, header.clrUsed ? header.clrUsed * 4 : 256 * 4) && pixels && rec->GetFieldVoid(pixels, size))
			result = ConvertRows(&header, pixels);
		break;
	case 24:
		if (pixels && rec->GetFieldVoid(pixels, size))
			result = ConvertRows(&header, pixels);
		break;
	}

	delete[] heapPixels;
	buf->Unlock(0x8080);
	return result;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
