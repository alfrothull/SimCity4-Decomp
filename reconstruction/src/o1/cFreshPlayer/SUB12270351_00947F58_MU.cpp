// flags: o1
// Near misses of cClass3C1CF59E_00947F58 (see f138_leafld.cpp for the matching LoadPath_00947F58/LoadFile_00947F58).
// NEAR MISSES (not matching; kept for reference)
// cClass3C1CF59E_00947F58 (name not known; class ID 0x3C1CF59E, created by director
// 0xFD53FF17 and by cClassBDDA72DD::LoadChild, 0x4144 bytes, constructor
// 0x009489AE): the leaf implementation of interface 0xDC1CF595 (vtable
// 0x00AD4B48, 37 interface slots and 28 of its own) that cClassBDDA72DD
// manages. It owns a 64x64 grid of cell objects built from a 0x4048-byte
// data record (cClass5C1CF5A3_00947F58), a listener position and radius, a volume
// (0..0x400) with a fader thread object, and the same 3x3 grid settings as
// cClassBDDA72DD. Its +4 interface (vtable 0x00AD4B34) is the tick target it
// registers with the 0x23CECBA0 service while started. A static critical
// section (0x00B634AC) guards most methods. All names below are inferred.
#include <string.h>
#include <stdlib.h>
#include <list>
#include <string.h>
#include <string>
#include "cRZCriticalSection.h"
#include "cRZFile.h"
#include "cRZTimer.h"
#include "cRZRandom.h"

#pragma intrinsic(memset)

class cIDC1CF595_00947F58;

template <class T> class cRZAutoRefCountW3_00947F58
{
public:
	cRZAutoRefCountW3_00947F58() : p(0) {}
	~cRZAutoRefCountW3_00947F58()
	{
		if (p)
			p->Release();
	}
	cRZAutoRefCountW3_00947F58 &operator=(T *q)
	{
		T *old = p;
		if (q != old)
		{
			if (q)
				q->AddRef();
			p = q;
			if (old)
				old->Release();
		}
		return *this;
	}
	T *operator->() const { return p; }
	operator T *() const { return p; }
	T *p;
};

class cClass3C1CF59E_00947F58;
typedef void (*FaderCallback)(cClass3C1CF59E_00947F58 *owner);

// the fade thread object (constructor 0x00932C23, 0x28 bytes, vtable 0x00AD1F14)
class cBDDA72DDFader_00947F58
{
public:
	cBDDA72DDFader_00947F58();
	virtual ~cBDDA72DDFader_00947F58();
	virtual void SetInterval_00947F58(uint32_t ms);
	virtual void Unused02_00947F58();
	virtual void Unused03();
	virtual void Unused04();
	virtual void Start(int32_t steps, uint32_t);
	virtual void Unused06();
	virtual void Stop_00947F58();
	virtual void Unused08();
	virtual void Unused09();
	virtual void SetCallback_00947F58(FaderCallback callback, cClass3C1CF59E_00947F58 *owner);
private:
	uint8_t data[0x24];
};

struct cBDDA72DDPos_00947F58
{
	int32_t y;
	int32_t x;
};

// one entry of the data record's grid
struct cBDDA72DDCellData_00947F58
{
	uint8_t pad[0x40];
	int32_t chance;         // +0x40
	uint8_t pad44[0x18];
	int32_t type;           // +0x5C
	uint32_t pad60;
	std::list<cBDDA72DDPos_00947F58> linked;   // +0x64
};

// the data record (constructor 0x0094585F, 0x4048 bytes)

class cClass5C1CF5A3_00947F58 : public cIGZUnknown
{
public:
	cClass5C1CF5A3_00947F58();
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual cBDDA72DDCellData_00947F58 *GetCellData_00947F58(int32_t x, int32_t y, uint32_t);
	virtual ~cClass5C1CF5A3_00947F58();
	bool Read(cIGZFile &file);   // 0x00946A79
	bool Load(cRZString path);   // 0x00946B30
	uint32_t pad04;
	uint32_t volume;        // +0x08
	int32_t snap;           // +0x0C
	int32_t value10;        // +0x10
	int32_t value14;        // +0x14
	int32_t value18;        // +0x18
	int32_t value1C;        // +0x1C
	uint32_t radiusX;       // +0x20
	uint32_t radiusY;       // +0x24
	int32_t width;          // +0x28
	int32_t height;         // +0x2C
	uint32_t value30;       // +0x30
	int32_t value34;        // +0x34
	uint32_t pad38[2];
	uint32_t x;             // +0x40
	uint32_t y;             // +0x44
	cBDDA72DDCellData_00947F58 *cells[64][64];   // +0x48
};

// the cell object (constructor 0x009458D6, 0x5C bytes)
class cIBDDA72DDCell_00947F58 : public cIGZUnknown
{
public:
	virtual void Unused03() = 0;
	virtual void SetData(cBDDA72DDCellData_00947F58 *data) = 0;   // +0x10
	virtual void Start() = 0;                            // +0x14
	virtual void Update() = 0;                           // +0x18
	virtual void Stop_00947F58() = 0;                             // +0x1C
	virtual void Unused08() = 0;
	virtual void SetVolume_00947F58(uint32_t volume) = 0;         // +0x24
	virtual bool Check() = 0;                            // +0x28
	virtual bool IsPlaying_00947F58() = 0;                        // +0x2C
	virtual bool IsBlocked_00947F58() = 0;                        // +0x30
	virtual void Unused13() = 0;
	virtual void Unused14() = 0;
	virtual void SetFlag(bool flag) = 0;                 // +0x3C
	virtual void SetValues_00947F58(int32_t a, int32_t b, int32_t c) = 0;   // +0x40
	virtual void SetRange_00947F58(int32_t a, int32_t b) = 0;     // +0x44
	virtual void SetValue48(uint32_t value) = 0;         // +0x48
};

class cBDDA72DDCellSide_00947F58
{
public:
	virtual void Unused00();
	virtual void Unused01_00947F58();
	virtual void Unused02_00947F58();
	virtual void Unused03();
	virtual void Unused04();
	virtual void Unused05();
	virtual void Unused06();
	virtual ~cBDDA72DDCellSide_00947F58();
};

class cBDDA72DDCellObj_00947F58 : public cIBDDA72DDCell_00947F58, public cBDDA72DDCellSide_00947F58
{
public:
	cBDDA72DDCellObj_00947F58(cClass3C1CF59E_00947F58 *owner);
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void Unused03();
	virtual void SetData(cBDDA72DDCellData_00947F58 *data);
	virtual void Start();
	virtual void Update();
	virtual void Stop_00947F58();
	virtual void Unused08();
	virtual void SetVolume_00947F58(uint32_t volume);
	virtual bool Check();
	virtual bool IsPlaying_00947F58();
	virtual bool IsBlocked_00947F58();
	virtual void Unused13();
	virtual void Unused14();
	virtual void SetFlag(bool flag);                 // +0x3C
	virtual void SetValues_00947F58(int32_t a, int32_t b, int32_t c);   // +0x40
	virtual void SetRange_00947F58(int32_t a, int32_t b);     // +0x44
	virtual void SetValue48(uint32_t value);         // +0x48
	uint8_t pad08[0x1C];
	cBDDA72DDCellData_00947F58 *cellData;   // +0x24
	uint8_t pad28[5];
	bool flag2D;            // +0x2D
	uint8_t pad2E[0x2E];
};

struct cBDDA72DDTriple_00947F58
{
	cBDDA72DDTriple_00947F58() : a(0), b(0), c(0) {}
	cBDDA72DDTriple_00947F58 &operator=(const cBDDA72DDTriple_00947F58 &o)
	{
		a = o.a;
		b = o.b;
		c = o.c;
		return *this;
	}
	int32_t a, b, c;
};

class cIDC1CF595_00947F58 : public cIGZUnknown
{
public:
	virtual bool LoadFromId_00947F58(const cBDDA72DDTriple_00947F58 &key) = 0;
	virtual bool Init() = 0;
	virtual bool Load(const cIGZString &path, uint32_t key) = 0;
	virtual cClass5C1CF5A3_00947F58 *GetData_00947F58(uint32_t key) = 0;
	virtual bool Shutdown() = 0;
	virtual bool Start() = 0;
	virtual bool IsStarted_00947F58() = 0;
	virtual bool Stop_00947F58() = 0;
	virtual bool SetVolume_00947F58(uint32_t volume) = 0;
	virtual bool FadeTo_00947F58(uint32_t time, int32_t volume, bool stopAfter) = 0;
	virtual bool SetX_00947F58(uint32_t x) = 0;
	virtual bool SetY_00947F58(uint32_t y) = 0;
	virtual bool SetValue34_00947F58(uint32_t value) = 0;
	virtual bool SetValue4088_00947F58(uint32_t value) = 0;
	virtual bool SetValue24_00947F58(uint32_t value) = 0;
	virtual uint32_t GetX_00947F58() = 0;
	virtual uint32_t GetY_00947F58() = 0;
	virtual uint32_t GetValue34_00947F58() = 0;
	virtual bool SetFlag21_00947F58(bool flag) = 0;
	virtual int32_t GetFirstColumn_00947F58() = 0;
	virtual int32_t GetLastColumn_00947F58() = 0;
	virtual int32_t GetFirstRow_00947F58() = 0;
	virtual int32_t GetLastRow_00947F58() = 0;
	virtual cBDDA72DDCellObj_00947F58 *GetCell_00947F58(int32_t x, int32_t y, uint32_t) = 0;
	virtual bool SetSeed_00947F58(uint32_t seed) = 0;
	virtual bool SetFlag40BC_00947F58(bool flag) = 0;
	virtual bool SetValues40A4_00947F58(int32_t a, int32_t b) = 0;
	virtual bool SetMode40B4_00947F58(uint32_t mode) = 0;
	virtual bool SetMode40B8_00947F58(uint32_t mode) = 0;
	virtual bool SetGridFlag_00947F58(uint32_t row, uint32_t col, bool flag) = 0;
	virtual bool SetGridValues_00947F58(uint32_t row, uint32_t col, int32_t a, int32_t b, int32_t c) = 0;
	virtual void SetTriple_00947F58(const cBDDA72DDTriple_00947F58 &value) = 0;
	virtual const cBDDA72DDTriple_00947F58 &GetTriple_00947F58() = 0;
	virtual void SetObject4140_00947F58(cIGZUnknown *object) = 0;
};

class cIBDDA72DDTarget_00947F58 : public cIGZUnknown
{
public:
	virtual void OnTick(uint32_t) = 0;
};

class cClass3C1CF59E_00947F58 : public cIDC1CF595_00947F58, public cIBDDA72DDTarget_00947F58
{
public:
	cClass3C1CF59E_00947F58();

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual bool LoadFromId_00947F58(const cBDDA72DDTriple_00947F58 &key);
	virtual bool Init();
	virtual bool Load(const cIGZString &path, uint32_t key);
	virtual cClass5C1CF5A3_00947F58 *GetData_00947F58(uint32_t key);
	virtual bool Shutdown();
	virtual bool Start();
	virtual bool IsStarted_00947F58();
	virtual bool Stop_00947F58();
	virtual bool SetVolume_00947F58(uint32_t volume);
	virtual bool FadeTo_00947F58(uint32_t time, int32_t volume, bool stopAfter);
	virtual bool SetX_00947F58(uint32_t x);
	virtual bool SetY_00947F58(uint32_t y);
	virtual bool SetValue34_00947F58(uint32_t value);
	virtual bool SetValue4088_00947F58(uint32_t value);
	virtual bool SetValue24_00947F58(uint32_t value);
	virtual uint32_t GetX_00947F58();
	virtual uint32_t GetY_00947F58();
	virtual uint32_t GetValue34_00947F58();
	virtual bool SetFlag21_00947F58(bool flag);
	virtual int32_t GetFirstColumn_00947F58();
	virtual int32_t GetLastColumn_00947F58();
	virtual int32_t GetFirstRow_00947F58();
	virtual int32_t GetLastRow_00947F58();
	virtual cBDDA72DDCellObj_00947F58 *GetCell_00947F58(int32_t x, int32_t y, uint32_t);
	virtual bool SetSeed_00947F58(uint32_t seed);
	virtual bool SetFlag40BC_00947F58(bool flag);
	virtual bool SetValues40A4_00947F58(int32_t a, int32_t b);
	virtual bool SetMode40B4_00947F58(uint32_t mode);
	virtual bool SetMode40B8_00947F58(uint32_t mode);
	virtual bool SetGridFlag_00947F58(uint32_t row, uint32_t col, bool flag);
	virtual bool SetGridValues_00947F58(uint32_t row, uint32_t col, int32_t a, int32_t b, int32_t c);
	virtual void SetTriple_00947F58(const cBDDA72DDTriple_00947F58 &value);
	virtual const cBDDA72DDTriple_00947F58 &GetTriple_00947F58();
	virtual void SetObject4140_00947F58(cIGZUnknown *object);

	virtual void OnTick(uint32_t);

	// introduced here (slots 37-64)
	virtual ~cClass3C1CF59E_00947F58();
	virtual bool LoadPath_00947F58(const cIGZString &path);
	virtual bool LoadFile_00947F58(const cRZString &directory, const cRZString &name);
	virtual bool SetDataAndName_00947F58(cClass5C1CF5A3_00947F58 *data, const cRZString &name);
	virtual bool StartWithVolume_00947F58(uint32_t volume);
	virtual void StopFade_00947F58();
	virtual bool SetVolumeUnlocked_00947F58(uint32_t volume);
	virtual bool Unknown44_00947F58(uint32_t);
	virtual uint32_t GetValue30_00947F58();
	virtual bool GetName_00947F58(cRZString &name);
	virtual bool SetRadius_00947F58(uint32_t x, uint32_t y);
	virtual bool GetRadius_00947F58(uint32_t &x, uint32_t &y);
	virtual void SetValue408C_00947F58(uint32_t value);
	virtual void SetFlag4090_00947F58(bool flag);
	virtual void SetValues6C_00947F58(uint32_t a, uint32_t b);
	virtual bool IsInRange_00947F58(int32_t x, int32_t y);
	virtual bool StopUnlocked_00947F58();
	virtual bool FindBestCell_00947F58(int32_t &outX, int32_t &outY, int32_t type);
	virtual bool PickFreeCell_00947F58(int32_t &outX, int32_t &outY);
	virtual void StopCell_00947F58(int32_t x, int32_t y);
	virtual bool StartCell_00947F58(int32_t x, int32_t y);
	virtual int32_t RateCell_00947F58(int32_t cellX, int32_t cellY, int32_t type);
	virtual int32_t CountPlaying_00947F58();
	virtual int32_t CountFlagged_00947F58();
	virtual int32_t CountChecked_00947F58();
	virtual bool Recount_00947F58();
	virtual int32_t Unknown63_00947F58();
	virtual int32_t Unknown64_00947F58();

	static void FadeCallback_00947F58(cClass3C1CF59E_00947F58 *owner);   // 0x00948321

protected:
	int32_t FadeTime_00947F58(int32_t value);        // 0x009475FB
	void FadeStep_00947F58();                        // 0x0094761C
	void UpdateCounts_00947F58();                    // 0x009476C3
	bool CanStart_00947F58(cBDDA72DDCellObj_00947F58 *cell);  // 0x00947AD9

	static cRZCriticalSection sLock;        // 0x00B634AC

	bool loaded;                            // +0x08
	int32_t refCount;                       // +0x0C
	cRZRandom *random;                      // +0x10
	uint32_t volume;                        // +0x14
	cRZTimer *timer;                        // +0x18
	cClass5C1CF5A3_00947F58 *data;                   // +0x1C
	bool started;                           // +0x20
	bool flag21;                            // +0x21
	uint32_t value24;                       // +0x24
	int32_t y;                              // +0x28
	int32_t x;                              // +0x2C
	uint32_t value30;                       // +0x30
	uint32_t value34;                       // +0x34
	int32_t cellCount;                      // +0x38
	int32_t value3C;                        // +0x3C
	int32_t value40;                        // +0x40
	int32_t value44;                        // +0x44
	uint32_t value48;                       // +0x48
	uint32_t value4C;                       // +0x4C
	int32_t typeCount;                      // +0x50
	int32_t radiusY;                        // +0x54
	int32_t radiusX;                        // +0x58
	int32_t value5C;                        // +0x5C
	int32_t value60;                        // +0x60
	int32_t value64;                        // +0x64
	int32_t value68;                        // +0x68
	uint32_t value6C;                       // +0x6C
	uint32_t value70;                       // +0x70
	cBDDA72DDCellObj_00947F58 *cells[64][64];        // +0x74
	cRZString name;                         // +0x4074
	int32_t value4088;                      // +0x4088
	uint32_t value408C;                     // +0x408C
	bool flag4090;                          // +0x4090
	bool fading;                            // +0x4091
	cBDDA72DDFader_00947F58 *fader;                  // +0x4094
	int32_t fadeStep;                       // +0x4098
	int32_t fadeTarget;                     // +0x409C
	bool stopAfterFade;                     // +0x40A0
	int32_t value40A4;                      // +0x40A4
	int32_t value40A8;                      // +0x40A8
	uint32_t lastRow;                       // +0x40AC
	uint32_t lastColumn;                    // +0x40B0
	uint32_t mode40B4;                      // +0x40B4
	uint32_t mode40B8;                      // +0x40B8
	bool flag40BC;                          // +0x40BC
	bool gridFlags[3][3];                   // +0x40BD
	int32_t gridA[3][3];                    // +0x40C8
	int32_t gridB[3][3];                    // +0x40EC
	int32_t gridC[3][3];                    // +0x4110
	cBDDA72DDTriple_00947F58 triple;                 // +0x4134
	cRZAutoRefCountW3_00947F58<cIGZUnknown> object4140;   // +0x4140
};

#pragma code_seg(".text$00947F58")
void cClass3C1CF59E_00947F58::OnTick(uint32_t)
{
	static int32_t gTickA8;        // 0x00B634A8
	static uint32_t gTickNow;      // 0x00B634B4
	static int32_t gTickB8;        // 0x00B634B8
	static int32_t gTickBC;        // 0x00B634BC
	static int32_t gTickC0;        // 0x00B634C0
	static int32_t gTickCC;        // 0x00B634CC
	int32_t limitA = Unknown63_00947F58();
	int32_t limitB = Unknown64_00947F58();
	int32_t type = 0;
	if (loaded && started && !flag4090)
	{
		cRZCriticalSectionHolder lock(sLock);
		gTickCC++;
		static uint32_t gTickT0 = timer->GetElapsedTime();
		if ((int32_t)(timer->GetElapsedTime() - gTickT0) > 10000)
		{
			gTickCC = 0;
			gTickC0 = 0;
			gTickBC = 0;
			gTickA8 = 0;
			gTickB8 = 0;
			gTickT0 = timer->GetElapsedTime();
		}
		uint32_t now = timer->GetElapsedTime();
		gTickNow = now;
		int32_t px, py;
		while (now >= (uint32_t)FadeTime_00947F58(value40))
		{
			if (now > 0x5265C00)
			{
				value40 = value3C = value44 = data->value34;
				timer->Restart();
				timer->GetElapsedTime();
				break;
			}
			gTickC0++;
			int32_t chance = 0;
			bool ok = false;
			if (value3C == data->value34 - 1 || value3C == data->value34 - 6)
			{
				if (CountChecked_00947F58() >= limitA)
					ok = true;
				if (flag21)
					ok = false;
				if (data->snap == 0)
					ok = false;
				if (ok && PickFreeCell_00947F58(px, py))
				{
					cells[px][py]->flag2D = true;
					type = cells[px][py]->cellData->type;
					if (type)
						chance = cells[px][py]->cellData->chance;
				}
			}
			int32_t diff = CountPlaying_00947F58() - CountFlagged_00947F58();
			if (value3C == data->value34 - 1 || value3C == data->value34 - 6)
			{
				ok = true;
				if (value4088 == 0)
					ok = false;
				if (diff >= limitB)
					ok = false;
				if (flag21)
					ok = false;
				if (fading)
					ok = false;
				if (ok && diff < limitB)
				{
					ok = FindBestCell_00947F58(px, py, type);
					gTickBC++;
					if (!ok && type && chance == 0x13)
						ok = FindBestCell_00947F58(px, py, type);
					if (!ok && type && chance == 0x13)
						ok = FindBestCell_00947F58(px, py, type);
					if (!ok && diff < limitA)
					{
						ok = FindBestCell_00947F58(px, py, type);
						gTickBC++;
					}
					if (ok)
					{
						cBDDA72DDCellObj_00947F58 *cell = cells[px][py];
						if (CanStart_00947F58(cell))
						{
							gTickA8++;
							cell->SetData(data->cells[px][py]);
							cell->SetValue48((uint32_t)object4140.p);
							cell->Start();
							value64 = px;
							value68 = py;
						}
					}
				}
			}
			for (px = 0; px < data->width; px++)
			{
				for (py = 0; py < data->height; py++)
				{
					if (cells[px][py])
						cells[px][py]->Update();
				}
			}
			value3C++;
			if (value3C > data->value34)
				value3C = 1;
			value40++;
		}
	}
}

#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
