// flags: o1
// The "XA" ADPCM sound stream reader, vtable 0x00AD7B78. All names are inferred.
#include "gzcom.h"

class cISrcU;
class cIAuxU;

extern float gXAFiltA[4];
extern float gXAFiltB[4];
extern float gXATab[16][16];

class cStmXA
{
public:
	cStmXA(uint32_t a, uint32_t b, uint32_t c);   // 0x0096C5AA
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool v3(uint32_t);
	virtual bool v4(uint32_t);
	virtual bool SetTriple(const uint32_t *v);
	virtual bool GetTriple(uint32_t *v);
	virtual bool v7();
	virtual bool Free();
	virtual bool IsLoaded();
	virtual uint32_t GetSize();
	virtual bool Acquire(void **out, uint32_t *size);
	virtual bool Unlock();
	virtual bool IsLocked();
	virtual uint32_t Read(void *dst, uint32_t n);   // 0x0096CAAE
	virtual bool Forward();
	virtual void *GetName();
	virtual bool Ready();
	virtual bool SetReady(bool b);
	virtual uint32_t v19();
	virtual void v20(uint32_t);
	virtual ~cStmXA();

	bool DecodeBlock();   // 0x0096C7AF
	bool DecodeStereo();  // 0x0096C893
	uint32_t ReadSamples(void *dst, uint32_t n);   // 0x0096CA20
	bool FillBuffer();    // 0x0096C52C

	uint32_t refCount;                   // +4
	float s0, s1, s2, s3;                // +8..+0x14
	int pos18;                           // +0x18
	uint32_t x1c, x20;
	uint32_t x24, x28, x2c;
	cISrcU *src;                         // +0x30, counted reference
	cIAuxU *aux;                         // +0x34, counted reference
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

// 1.5 * 2^23: rounds, the integer ends up in the low bits of the float
inline short RoundToShort(float value)
{
	float t = value + 12582912.0f;
	return *(short *)&t;
}
#pragma code_seg(".text$0096C893")
bool cStmXA::DecodeStereo()
{
	if (pos18 >= 0xF00)
	{
		if (!FillBuffer())
			return false;
	}
	const uint8_t *p = buf + pos18;
	unsigned leftHead = p[0];
	float leftFiltA = gXAFiltA[leftHead >> 4];
	float leftFiltB = gXAFiltB[leftHead >> 4];
	unsigned rightHead = p[1];
	float rightFiltA = gXAFiltA[rightHead >> 4];
	float rightFiltB = gXAFiltB[rightHead >> 4];
	float left1 = s1;
	float left0 = s0;
	float right1 = s3;
	float right0 = s2;
	const float *leftTab = gXATab[leftHead & 0xF];
	const float *rightTab = gXATab[rightHead & 0xF];
	p += 2;
	short *o = (short *)out;
	for (int i = 0; i < 14; i++)
	{
		uint8_t l = p[0];
		uint8_t r = p[1];
		p += 2;
		// codegen-only: the brackets around the products; known only from the bytes
		left1 = (left0 * leftFiltB) + leftTab[l >> 4] + (left1 * leftFiltA);
		left0 = (left1 * leftFiltB) + leftTab[l & 0xF] + (left0 * leftFiltA);
		right1 = (right0 * rightFiltB) + rightTab[r >> 4] + (right1 * rightFiltA);
		right0 = (right1 * rightFiltB) + rightTab[r & 0xF] + (right0 * rightFiltA);
		o[0] = RoundToShort(left1);
		o[1] = RoundToShort(right1);
		o[2] = RoundToShort(left0);
		o[3] = RoundToShort(right0);
		o += 4;
	}
	pos18 += 0x1E;
	x1c = 0;
	s1 = left1;
	s0 = left0;
	x20 = 0x70;
	s3 = right1;
	s2 = right0;
	return true;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
