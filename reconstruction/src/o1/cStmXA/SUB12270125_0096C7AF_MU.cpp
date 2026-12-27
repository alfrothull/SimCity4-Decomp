// flags: o1
// A sound stream reader of the family behind vtable 0x00AD7B78 (the "XA"
// ADPCM file reader; called cStmD / cStmC in the f16 / integrated files). All
// names are inferred.
#include <string.h>
#include "gzcom.h"

class cISrcU_0096C7AF : public cIGZUnknown
{
public:
	virtual void u3_0096C7AF(); virtual void u4_0096C7AF(); virtual void u5_0096C7AF(); virtual void u6_0096C7AF(); virtual void u7_0096C7AF(); virtual void u8_0096C7AF();
	virtual void u9_0096C7AF(); virtual void u10_0096C7AF(); virtual void u11_0096C7AF();
	virtual bool ReadU32_0096C7AF(uint32_t *out, uint32_t n);   // +0x30
	virtual void u13_0096C7AF(); virtual void u14_0096C7AF();
	virtual void u15_0096C7AF(); virtual void u16_0096C7AF(); virtual void u17_0096C7AF(); virtual void u18_0096C7AF(); virtual void u19_0096C7AF(); virtual void u20_0096C7AF();
	virtual void u21_0096C7AF(); virtual void u22_0096C7AF(); virtual void u23_0096C7AF(); virtual void u24_0096C7AF(); virtual void u25_0096C7AF(); virtual void u26_0096C7AF();
	virtual bool Read(void *dst, uint32_t n);   // +0x6C
	virtual void u28_0096C7AF(); virtual void u29_0096C7AF(); virtual void u30_0096C7AF(); virtual void u31_0096C7AF(); virtual void u32_0096C7AF();
	virtual void u33_0096C7AF(); virtual void u34_0096C7AF(); virtual void u35_0096C7AF(); virtual void u36_0096C7AF(); virtual void u37_0096C7AF();
	virtual void u38_0096C7AF(); virtual void u39_0096C7AF(); virtual void u40_0096C7AF(); virtual void u41_0096C7AF(); virtual void u42_0096C7AF();
	virtual void u43_0096C7AF(); virtual void u44_0096C7AF(); virtual void u45_0096C7AF(); virtual void u46_0096C7AF(); virtual void u47_0096C7AF();
	virtual void u48_0096C7AF(); virtual void u49_0096C7AF(); virtual void u50_0096C7AF(); virtual void u51_0096C7AF();
	virtual uint32_t GetSize_0096C7AF();   // +0xD0
};
class cIAuxU_0096C7AF : public cIGZUnknown
{
public:
	virtual void u3_0096C7AF(); virtual void u4_0096C7AF();
	virtual void Sig5_0096C7AF();    // +0x14
};

template <class T> struct cRefHand_0096C7AF
{
	cRefHand_0096C7AF() {}
	~cRefHand_0096C7AF()
	{
		if (p)
			p->Release();
	}
	cRefHand_0096C7AF &Assign(T *q);   // 0x005447B0
	void **AsPPVoid();        // 0x004F20A0
	T *operator->() const { return p; }
	T *p;
};
template <class T> struct cRefHand2_0096C7AF
{
	cRefHand2_0096C7AF() {}
	~cRefHand2_0096C7AF()
	{
		if (p)
			p->Release();
	}
	cRefHand2_0096C7AF &Assign(T *q);   // 0x0094909A
	void **AsPPVoid();         // 0x004F20A0
	T *operator->() const { return p; }
	T *p;
};

class cIResManU_0096C7AF : public cIGZUnknown
{
public:
	virtual void u3_0096C7AF(); virtual void u4_0096C7AF(); virtual void u5_0096C7AF(); virtual void u6_0096C7AF(); virtual void u7_0096C7AF(); virtual void u8_0096C7AF();
	virtual void u9_0096C7AF(); virtual void u10_0096C7AF(); virtual void u11_0096C7AF(); virtual void u12_0096C7AF(); virtual void u13_0096C7AF(); virtual void u14_0096C7AF();
	virtual void u15_0096C7AF(); virtual void u16_0096C7AF(); virtual void u17_0096C7AF(); virtual void u18_0096C7AF(); virtual void u19_0096C7AF(); virtual void u20_0096C7AF();
	virtual void u21_0096C7AF(); virtual void u22_0096C7AF(); virtual void u23_0096C7AF(); virtual void u24_0096C7AF(); virtual void u25_0096C7AF(); virtual void u26_0096C7AF();
	virtual void u27_0096C7AF(); virtual void u28_0096C7AF(); virtual void u29_0096C7AF(); virtual void u30_0096C7AF(); virtual void u31_0096C7AF(); virtual void u32_0096C7AF();
	virtual void u33_0096C7AF(); virtual void u34_0096C7AF(); virtual void u35_0096C7AF(); virtual void u36_0096C7AF();
	virtual bool OpenStream_0096C7AF(const void *key, void **out, uint32_t flags);   // +0x94
};
struct cResPtrU_0096C7AF
{
	cResPtrU_0096C7AF();    // 0x004496C0
	~cResPtrU_0096C7AF();   // 0x004495C0
	cIResManU_0096C7AF *operator->() const { return p; }
	cIResManU_0096C7AF *p;
};

extern "C" void *__cdecl memcpy(void *, const void *, unsigned int);


extern float gXAFiltA_0096C7AF[4];
extern float gXAFiltB_0096C7AF[4];
extern float gXATab[16][16];

class cStmXA_0096C7AF
{
public:
	cStmXA_0096C7AF(uint32_t a, uint32_t b, uint32_t c);   // 0x0096C5AA
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool v3(uint32_t);
	virtual bool v4(uint32_t);
	virtual bool SetTriple_0096C7AF(const uint32_t *v);
	virtual bool GetTriple_0096C7AF(uint32_t *v);
	virtual bool v7_0096C7AF();
	virtual bool Free();
	virtual bool IsLoaded();
	virtual uint32_t GetSize_0096C7AF();
	virtual bool Acquire(void **out, uint32_t *size);
	virtual bool Unlock();
	virtual bool IsLocked();
	virtual uint32_t Read(void *dst, uint32_t n);   // 0x0096CAAE
	virtual bool Forward();
	virtual void *GetName_0096C7AF();
	virtual bool Ready_0096C7AF();
	virtual bool SetReady_0096C7AF(bool b);
	virtual uint32_t v19_0096C7AF();
	virtual void v20_0096C7AF(uint32_t);
	virtual ~cStmXA_0096C7AF();


	bool DecodeBlock();   // 0x0096C7AF
	bool Decode16_0096C7AF();      // 0x0096C893
	uint32_t ReadSamples_0096C7AF(void *dst, uint32_t n);   // 0x0096CA20
	bool FillBuffer_0096C7AF();    // 0x0096C52C

	uint32_t refCount;                   // +4
	float s0, s1, s2, s3;                // +8..+0x14
	int pos18;                           // +0x18
	uint32_t x1c, x20;
	uint32_t x24, x28, x2c;
	cRefHand_0096C7AF<cISrcU_0096C7AF> src;                // +0x30
	cRefHand2_0096C7AF<cIAuxU_0096C7AF> aux;               // +0x34
	uint8_t hdr[0x14];                   // +0x38
	bool f4c;
	uint32_t x50, x54, x58;
	bool f5c, f5d;
	uint32_t x60, x64, x68;
	uint8_t magic[4];                    // +0x6C
	uint32_t x70;                        // +0x70
	uint32_t x74;                        // +0x74
	int x78;
	uint8_t out[0x70];                   // +0x7C
	uint8_t buf[0xF00];                  // +0xEC
};


#pragma code_seg(".text$0096C7AF")
bool cStmXA_0096C7AF::DecodeBlock()
{
	if (pos18 >= 0xF00)
	{
		if (!FillBuffer_0096C7AF())
			return false;
	}
	const uint8_t *p = buf + pos18;
	unsigned c = *p;
	float fb = gXAFiltA_0096C7AF[c >> 4];
	float fa = gXAFiltB_0096C7AF[c >> 4];
	float sb = s1;
	float sa = s0;
	const float *tab = gXATab[c & 0xF];
	p++;
	short *o = (short *)out;
	for (int i = 0; i < 14; i++)
	{
		unsigned d = p[i];
		sb = sa * fa + tab[d >> 4] + sb * fb;
		sa = sb * fa + tab[d & 0xF] + sa * fb;
		// 1.5 * 2^23: rounds, the integer ends up in the low bits of the float
		float t = sb + 12582912.0f;
		o[0] = *(short *)&t;
		float u = sa + 12582912.0f;
		o[1] = *(short *)&u;
		o += 2;
	}
	pos18 += 0xF;
	x1c = 0;
	s1 = sb;
	x20 = 0x38;
	s0 = sa;
	return true;
}

#pragma code_seg()

// submitted: noratheexplora; model Claude Opus 5.6
