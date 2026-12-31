// flags: o1
// Third image family converter (inferred name cGZCursorConv_0097DDAB): builds a drawing
// surface or a Win32 cursor from an ICO/CUR file record. Layout as the second
// family: persist resource base (0x18 bytes), converter interface at +0x18
// (vtable 0x00AD97AC), buffer at +0x1C.
#include <string.h>
#include "gzcom.h"
#include "cIGZPersistDBSerialRecord.h"

struct cGZPersistResourceKey
{
	uint32_t type;
	uint32_t group;
	uint32_t instance;
};

struct tFmt_0097DDAB
{
	uint32_t a, b;
	tFmt_0097DDAB(int v);          // 0x0044A490
	tFmt_0097DDAB(const tFmt_0097DDAB &o) : a(o.a), b(o.b) {}
};

// the drawing surface; slots by offset
class tSurf_0097DDAB : public cIGZUnknown
{
public:
	virtual bool SetSize(uint32_t w, uint32_t h, tFmt_0097DDAB f) = 0;   // +0x0C
	virtual void s4_0097DDAB() = 0; virtual void s5_0097DDAB() = 0; virtual void s6_0097DDAB() = 0; virtual void s7_0097DDAB() = 0;
	virtual void s8_0097DDAB() = 0; virtual void s9_0097DDAB() = 0; virtual void s10_0097DDAB() = 0; virtual void s11_0097DDAB() = 0;
	virtual void s12_0097DDAB() = 0; virtual void s13_0097DDAB() = 0; virtual void s14_0097DDAB() = 0; virtual void s15_0097DDAB() = 0;
	virtual void s16_0097DDAB() = 0; virtual void s17_0097DDAB() = 0; virtual void s18_0097DDAB() = 0; virtual void s19_0097DDAB() = 0;
	virtual void s20_0097DDAB() = 0; virtual void s21_0097DDAB() = 0;
	virtual void PutPixel(uint32_t x, uint32_t y, uint32_t c) = 0;   // +0x58
	virtual void Clear(uint32_t c) = 0;                              // +0x5C
	virtual void s24_0097DDAB() = 0; virtual void s25_0097DDAB() = 0; virtual void s26_0097DDAB() = 0;
	virtual void s27_0097DDAB() = 0; virtual void s28_0097DDAB() = 0; virtual void s29_0097DDAB() = 0;
	virtual uint32_t MakeColor(uint8_t r, uint8_t g, uint8_t b) = 0;   // +0x78
};

// the converter's buffer object (class 286A98A8, interface 834C471E)
class tBuf3_0097DDAB : public cIGZUnknown
{
public:
	virtual void s3_0097DDAB() = 0; virtual void s4_0097DDAB() = 0; virtual void s5_0097DDAB() = 0; virtual void s6_0097DDAB() = 0;
	virtual void s7_0097DDAB() = 0; virtual void s8_0097DDAB() = 0; virtual void s9_0097DDAB() = 0;
	virtual void SetCursor(void *cursor) = 0;     // +0x28
	virtual void SetSurface(tSurf_0097DDAB *s) = 0;        // +0x2C
	virtual bool IsCursor() = 0;                  // +0x30
	virtual tSurf_0097DDAB *GetSurface() = 0;              // +0x34
};

class cGZPersistResourceImpl_0097DDAB : public cIGZUnknown
{
public:
	cGZPersistResourceImpl_0097DDAB();    // 0x00975633
	virtual bool QueryInterface(uint32_t iid, void **outPtr);   // 0x00975395
	virtual uint32_t AddRef();                                   // 0x009753B7
	virtual uint32_t Release();                                  // 0x009753C5
	virtual void GetKey_0097DDAB(cGZPersistResourceKey *key);             // 0x009753EA
	virtual bool SetKey_0097DDAB(const cGZPersistResourceKey &key);       // 0x00975402
	virtual bool Unused05();
	virtual bool Unused06();
	virtual bool Unused07();
	virtual bool Unused08();
	virtual bool Unused09();
	virtual bool SetInstance_0097DDAB(uint32_t instance);                 // 0x0097541C
	virtual bool Unused11();
	virtual ~cGZPersistResourceImpl_0097DDAB();   // 0x0097538E

	uint32_t refCount;      // +4
	uint32_t field8;                 // +8
	cGZPersistResourceKey key;       // +0xC
};

class cGZCOMFwk_0097DDAB
{
public:
	virtual bool v0_0097DDAB(); virtual bool v1_0097DDAB(); virtual bool v2_0097DDAB();
	virtual bool GetClassObject(uint32_t clsid, uint32_t iid, void **outPtr);
	virtual cIGZUnknown *GetApp();
};
cGZCOMFwk_0097DDAB *GZCOM();   // 0x0090DDF1

// the surface factory (0x00913C1A); slot 3 creates a surface
class tSurfFactory_0097DDAB
{
public:
	virtual void s0_0097DDAB(); virtual void s1(); virtual void s2();
	virtual void CreateSurface(tSurf_0097DDAB **out);   // +0x0C
};
tSurfFactory_0097DDAB *SurfFactory_0097DDAB();   // 0x00913C1A

// the app service that knows the module handle (interface 23EA70A1)
class tInstSvc_0097DDAB : public cIGZUnknown
{
public:
	virtual void s3_0097DDAB();
	virtual void *GetHInstance();   // +0x10
};

extern "C" __declspec(dllimport) void *__stdcall CreateCursor_0097DDAB(void *hInst, int xHot, int yHot, int w, int h, const void *andPlane, const void *xorPlane);

// the converter interface at +0x18 (all slots pure in the original vtable 0x00AD97FC)
class cIGZImgConv3_0097DDAB : public cIGZUnknown
{
public:
	inline cIGZImgConv3_0097DDAB() {}
	virtual bool SetBuffer_0097DDAB(cIGZUnknown *b) = 0;                     // +0x0C
	virtual uint32_t GetBuffer_0097DDAB(void **out) = 0;                     // +0x10
	virtual bool QueryBuffer_0097DDAB(uint32_t iid, void **out) = 0;         // +0x14
	virtual int Load(cIGZPersistDBSerialRecord *rec) = 0;          // +0x18
};

class cGZCursorConv_0097DDAB : public cGZPersistResourceImpl_0097DDAB, public cIGZImgConv3_0097DDAB
{
public:
	cGZCursorConv_0097DDAB();                  // 0x0097E1D5
	virtual ~cGZCursorConv_0097DDAB();         // 0x0097DC54

	virtual bool QueryInterface(uint32_t iid, void **outPtr);   // 0x0097DC7C
	virtual uint32_t AddRef();                                   // 0x00983E31
	virtual uint32_t Release();                                  // 0x00983E36

	virtual bool SetBuffer_0097DDAB(cIGZUnknown *b);                      // 0x0097DCCD
	virtual uint32_t GetBuffer_0097DDAB(void **out);                      // 0x0097DD91
	virtual bool QueryBuffer_0097DDAB(uint32_t iid, void **out);          // 0x0097D00B
	virtual int Load(cIGZPersistDBSerialRecord *rec);           // 0x0097DDAB

protected:
	tBuf3_0097DDAB *buf;        // +0x1C
};

#pragma code_seg(".text$0097DDAB")
int cGZCursorConv_0097DDAB::Load(cIGZPersistDBSerialRecord *rec)
{
    tSurf_0097DDAB *surf = buf->GetSurface();
    int y = 0;
    bool isCursor = buf->IsCursor();
    if (!isCursor)
    {
        SurfFactory_0097DDAB()->CreateSurface(&surf);
    }
    uint16_t reserved, type, count;
    rec->GetFieldUint16(&reserved, 1);
    rec->GetFieldUint16(&type, 1);
    rec->GetFieldUint16(&count, 1);
    if (reserved == 0 && (type == 2 || type == 1) && count >= 1)
    {
        uint8_t width, height, colors;
        rec->GetFieldUint8(&width, 1);
        rec->GetFieldUint8(&height, 1);
        rec->GetFieldUint8(&colors, 1);
        rec->SeekRelative(1);
        uint16_t hotX, hotY;
        if (type == 2)
        {
            rec->GetFieldUint16(&hotX, 1);
            rec->GetFieldUint16(&hotY, 1);
        }
        else
        {
            hotY = 0;
            hotX = 0;
        }
        uint32_t xHot = hotX;
        uint32_t yHot = hotY;
        if (xHot > width)
        {
            xHot = 0;
        }
        if (yHot > height)
        {
            yHot = 0;
        }
        uint32_t dataSize;
        rec->GetFieldUint32(&dataSize, 1);
        uint32_t skip = dataSize - (uint32_t)(height * width * 2) / 8;
        skip -= 8;
        uint32_t offset;
        rec->GetFieldUint32(&offset, 1);
        rec->SeekAbsolute(offset);
        uint32_t cols[3];
        if (!isCursor)
        {
            surf->SetSize(width, height, tFmt_0097DDAB(3));
            cols[2] = surf->MakeColor(0xFF, 0, 0xFF);
            surf->Clear(cols[2]);
        }
        if (colors <= 2 && width == 0x20 && height == 0x20)
        {
            rec->SeekRelative(skip);
            if (!isCursor)
            {
                int x;
                for (uint32_t i = 0; i < 2; i++)
                {
                    uint8_t r, g, b;
                    uint8_t a;
                    rec->GetFieldUint8(&b, 1);
                    rec->GetFieldUint8(&g, 1);
                    rec->GetFieldUint8(&r, 1);
                    rec->GetFieldUint8(&a, 1);
                    cols[i] = surf->MakeColor(r, g, b);
                }
                for (y = 31; y >= 0; y--)
                {
                    uint32_t mask;
                    rec->GetFieldUint32(&mask, 1);
                    mask = ((((mask & 0xFF0000) | (mask >> 16)) >> 8) | (((mask << 16) | (mask & 0xFF00)) << 8));
                    for (x = 31; x >= 0; x--)
                    {
                        surf->PutPixel(x, y, cols[mask & 1]);
                        mask >>= 1;
                    }
                }
                for (y = 31; y >= 0; y--)
                {
                    uint32_t mask;
                    rec->GetFieldUint32(&mask, 1);
                    mask = ((((mask & 0xFF0000) | (mask >> 16)) >> 8) | (((mask << 16) | (mask & 0xFF00)) << 8));
                    for (x = 31; x >= 0; x--)
                    {
                        if (mask & 1)
                        {
                            surf->PutPixel(x, y, cols[2]);
                        }
                        mask >>= 1;
                    }
                }
            }
            else
            {
                uint8_t planeB[0x80];
                uint8_t planeA[0x80];
                rec->SeekRelative(8);
                memset(planeA, 0, 0x80);
                memset(planeB, 0, 0x80);
                int r;
                for (r = 31; r >= 0; r--) { rec->GetFieldUint8(&planeA[r * 4], 1); rec->GetFieldUint8(&planeA[r * 4 + 1], 1); rec->GetFieldUint8(&planeA[r * 4 + 2], 1); rec->GetFieldUint8(&planeA[r * 4 + 3], 1); }
                for (r = 31; r >= 0; r--) { rec->GetFieldUint8(&planeB[r * 4], 1); rec->GetFieldUint8(&planeB[r * 4 + 1], 1); rec->GetFieldUint8(&planeB[r * 4 + 2], 1); rec->GetFieldUint8(&planeB[r * 4 + 3], 1); }
                tInstSvc_0097DDAB *inst = 0;
                if (GZCOM()->GetApp()->QueryInterface(0x23EA70A1, (void **)&inst))
                {
                    if (inst)
                    {
                        y = (int)CreateCursor_0097DDAB(inst->GetHInstance(), xHot, yHot, width, height, planeB, planeA);
                    }
                    inst->Release();
                    inst = 0;
                }
                buf->SetCursor((void *)y);
                return y != 0;
            }
        }
    }
    buf->SetSurface(surf);
    return surf != 0;
}
#pragma code_seg()

// submitted: noratheexplora; model Claude Opus 5.6
