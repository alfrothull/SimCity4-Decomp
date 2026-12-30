// flags: o1
// cGZImageFactory1::Slot5 (inferred class name; vtable 0x00AD8EE0, interface vtable 0x00AD8EBC at +0x10): loads a
// bitmap resource of the program into a new drawing buffer. The interface at +0x10 holds the image loading functions
// of the factory.
#include <windows.h>
#include "gzcom.h"

class cIGZPersistDBRecord;
class cIGZPersistResource;
class cIGZPersistDBSerialRecord;

class cRZCriticalSection
{
public:
	virtual uint32_t Release();
	virtual uint32_t Lock();
	virtual uint32_t Unlock();
private:
	void *data;
};

class cIGZPersistResourceFactory : public cIGZUnknown
{
public:
	virtual bool CreateInstance(uint32_t type, uint32_t iid, void **outPtr, uint32_t n3, cIGZUnknown *ptr2) = 0;
	virtual bool CreateInstance(cIGZPersistDBRecord &record, uint32_t iid, void **outPtr, int32_t n2, cIGZUnknown *ptr2) = 0;
	virtual bool Read(cIGZPersistResource &resource, cIGZPersistDBRecord &record) = 0;
	virtual bool Write(const cIGZPersistResource &resource, cIGZPersistDBRecord &record) = 0;
};

class cGZPersistResourceFactory : public cIGZPersistResourceFactory
{
public:
	cGZPersistResourceFactory();         // 0x0097564D
	virtual ~cGZPersistResourceFactory();   // 0x00975428

	virtual bool CreateInstance(cIGZPersistDBRecord &record, uint32_t iid, void **outPtr, int32_t n2, cIGZUnknown *ptr2);
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool CreateInstance(uint32_t type, uint32_t iid, void **outPtr, uint32_t n3, cIGZUnknown *ptr2);
	virtual bool Read(cIGZPersistResource &resource, cIGZPersistDBRecord &record);
	virtual bool Write(const cIGZPersistResource &resource, cIGZPersistDBRecord &record);

protected:
	virtual bool CreateInstance(uint32_t type, uint32_t iid, void **outPtr) = 0;
	virtual bool CreateInstance(cIGZPersistDBRecord &record, uint32_t iid, void **outPtr);
	virtual bool SerialRead(cIGZPersistResource &resource, cIGZPersistDBSerialRecord &record) = 0;
	virtual bool SerialWrite(cIGZPersistResource &resource, cIGZPersistDBSerialRecord &record) = 0;

	uint32_t refCount;                     // +0x04
	cRZCriticalSection criticalSection;    // +0x08
};

struct tFmt
{
	int32_t type;
	uint32_t bitsPerPixel;
	tFmt(int type);   // 0x0044A490
};

// a bitmap in memory (only the slot used here; not cIGZBuffer.h, whose colour type is copied by a call)
class cIGZBuffer : public cIGZUnknown
{
public:
	virtual bool Init(int32_t width, int32_t height, tFmt format) = 0;     // +0x0C
};

// the loader interface at +0x10 (pure vtable 0x00AD8E80)
class cIGZImageLoader1
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual bool LoadByName(const cIGZUnknown *name, void **out, uint32_t a, uint32_t b, uint32_t c, uint32_t d) = 0;   // +0x0C
	virtual bool Slot4(void *a, void *b) = 0;                          // +0x10
	virtual bool Slot5(uint16_t id, void **out, uint32_t a3, tFmt format, uint32_t a6) = 0;   // +0x14
	virtual bool Slot6(void *a, void *b, uint32_t c) = 0;              // +0x18
	virtual bool Slot7(void *a, void *b, uint32_t c) = 0;              // +0x1C
	virtual void SetSize(int32_t w, int32_t h) = 0;                    // +0x20
};

class cGZCOMFwk
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08();
	virtual bool GetClassObject(uint32_t clsid, uint32_t iid, void **outPtr);   // +0x0C
};
cGZCOMFwk *GZCOM();   // 0x0090DDF1

class cGZImageFactory1 : public cGZPersistResourceFactory, public cIGZImageLoader1
{
public:
	cGZImageFactory1();                  // 0x0097806D

	virtual bool QueryInterface(uint32_t iid, void **outPtr);   // 0x00977215
	virtual uint32_t AddRef();                                   // 0x0097E894
	virtual uint32_t Release();                                  // 0x0097DD20

	virtual bool LoadByName(const cIGZUnknown *name, void **out, uint32_t a, uint32_t b, uint32_t c, uint32_t d);   // 0x009790ED
	virtual bool Slot4(void *a, void *b);                          // 0x0093877E
	virtual bool Slot5(uint16_t id, void **out, uint32_t a3, tFmt format, uint32_t a6);   // 0x00977A06
	bool ConvertBits(cIGZBuffer *buf, void *bits, int32_t w, int32_t h);   // 0x0097723F
	virtual bool Slot6(void *a, void *b, uint32_t c);              // 0x00977ADC
	virtual bool Slot7(void *a, void *b, uint32_t c);              // 0x00977E93
	virtual void SetSize(int32_t w, int32_t h);                    // 0x00978097

protected:
	virtual bool CreateInstance(uint32_t type, uint32_t iid, void **outPtr, uint32_t n3, cIGZUnknown *ptr2);   // 0x0090B9E7
	virtual bool CreateInstance(uint32_t type, uint32_t iid, void **outPtr);                   // 0x0090B2F6
	virtual bool SerialRead(cIGZPersistResource &resource, cIGZPersistDBSerialRecord &record);  // 0x009791B1
	virtual bool SerialWrite(cIGZPersistResource &resource, cIGZPersistDBSerialRecord &record); // 0x0093877E

	tFmt fmt;      // +0x14
};

// Deletes the bitmap at the end of its scope.
struct cBitmapHolder
{
	cBitmapHolder(HANDLE bitmap) : bitmap(bitmap) {}
	~cBitmapHolder() { DeleteObject(bitmap); }
	HANDLE bitmap;
};

#pragma code_seg(".text$00977A06")
// Loads a bitmap resource as a DIB section and converts it into a new drawing buffer. Only 24 bit bitmaps and 16 bit
// targets are supported. A bitmap that cannot be described counts as loaded, *out then stays as it is.
bool cGZImageFactory1::Slot5(uint16_t id, void **out, uint32_t a3, tFmt format, uint32_t a6)
{
	DIBSECTION dib;
	HANDLE bitmap = LoadImageA(GetModuleHandleA(0), MAKEINTRESOURCEA(id), IMAGE_BITMAP, 0, 0, LR_CREATEDIBSECTION | LR_DEFAULTSIZE);
	if (bitmap)
	{
		cBitmapHolder holder(bitmap);
		// codegen-only: a switch in place of if (!GetObjectA(..)); known only from the bytes
		switch (GetObjectA(bitmap, sizeof(dib), &dib))
		{
		case 0:
			return true;
		}

		int32_t width = dib.dsBm.bmWidth;
		int32_t height = dib.dsBm.bmHeight;
		if (dib.dsBm.bmBitsPixel == 24 && format.bitsPerPixel == 16)
		{
			cIGZBuffer **buffer = reinterpret_cast<cIGZBuffer **>(out);
			if (GZCOM()->GetClassObject(0xC470D325, 0x20732180, reinterpret_cast<void **>(buffer)))
			{
				(*buffer)->AddRef();
				if ((*buffer)->Init(width, height, format) && ConvertBits(*buffer, dib.dsBm.bmBits, width, height))
					return true;
				(*buffer)->Release();
			}
			else
				return false;   // codegen-only: the end of the function returns the same; known only from the bytes
		}
	}
	return false;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
