typedef unsigned long uint32_t;
typedef long int32_t;

struct cRZRect { int32_t left, top, right, bottom; };

class cIGZBuffer
{
public:
	virtual void vfn_0x0_0066B1D0(); virtual void vfn_0x4_0066B1D0(); virtual void vfn_0x8_0066B1D0(); virtual void vfn_0xc_0066B1D0();
	virtual void vfn_0x10_0066B1D0(); virtual void vfn_0x14_0066B1D0();
	virtual bool Lock(uint32_t flags);      // +0x18
	virtual void Unlock(uint32_t flags);    // +0x1c
	virtual void vfn_0x20_0066B1D0(); virtual void vfn_0x24_0066B1D0(); virtual void vfn_0x28_0066B1D0(); virtual void vfn_0x2c_0066B1D0();
	virtual void vfn_0x30_0066B1D0(); virtual void vfn_0x34_0066B1D0(); virtual void vfn_0x38_0066B1D0(); virtual void vfn_0x3c_0066B1D0();
	virtual void vfn_0x40_0066B1D0(); virtual void vfn_0x44_0066B1D0(); virtual void vfn_0x48_0066B1D0(); virtual void vfn_0x4c_0066B1D0();
	virtual void Fill(uint32_t color, const cRZRect *rect, int32_t unknown);   // +0x50
};

class cGZWin
{
public:
	virtual void vfn_0x0_0066B1D0(); virtual void vfn_0x4_0066B1D0(); virtual void vfn_0x8_0066B1D0(); virtual void vfn_0xc_0066B1D0();
	virtual void vfn_0x10_0066B1D0(); virtual void vfn_0x14_0066B1D0(); virtual void vfn_0x18_0066B1D0(); virtual void vfn_0x1c_0066B1D0();
	virtual void vfn_0x20_0066B1D0(); virtual void vfn_0x24_0066B1D0(); virtual void vfn_0x28_0066B1D0(); virtual void vfn_0x2c_0066B1D0();
	virtual void vfn_0x30_0066B1D0(); virtual void vfn_0x34_0066B1D0(); virtual void vfn_0x38_0066B1D0(); virtual void vfn_0x3c_0066B1D0();
	virtual void vfn_0x40_0066B1D0(); virtual void vfn_0x44_0066B1D0(); virtual void vfn_0x48_0066B1D0(); virtual void vfn_0x4c_0066B1D0();
	virtual void vfn_0x50_0066B1D0(); virtual void vfn_0x54_0066B1D0(); virtual void vfn_0x58_0066B1D0(); virtual void vfn_0x5c_0066B1D0();
	virtual void vfn_0x60_0066B1D0(); virtual void vfn_0x64_0066B1D0(); virtual void vfn_0x68_0066B1D0(); virtual void vfn_0x6c_0066B1D0();
	virtual void vfn_0x70_0066B1D0(); virtual void vfn_0x74_0066B1D0(); virtual void vfn_0x78_0066B1D0(); virtual void vfn_0x7c_0066B1D0();
	virtual void vfn_0x80_0066B1D0(); virtual void vfn_0x84_0066B1D0(); virtual void vfn_0x88_0066B1D0(); virtual void vfn_0x8c_0066B1D0();
	virtual void vfn_0x90_0066B1D0(); virtual void vfn_0x94_0066B1D0(); virtual void vfn_0x98_0066B1D0(); virtual void vfn_0x9c_0066B1D0();
	virtual void vfn_0xa0_0066B1D0(); virtual void vfn_0xa4_0066B1D0(); virtual void vfn_0xa8_0066B1D0(); virtual void vfn_0xac_0066B1D0();
	virtual void vfn_0xb0_0066B1D0(); virtual void vfn_0xb4_0066B1D0(); virtual void vfn_0xb8_0066B1D0(); virtual void vfn_0xbc_0066B1D0();
	virtual void vfn_0xc0_0066B1D0(); virtual void vfn_0xc4_0066B1D0(); virtual void vfn_0xc8_0066B1D0(); virtual void vfn_0xcc_0066B1D0();
	virtual void vfn_0xd0_0066B1D0(); virtual void vfn_0xd4_0066B1D0(); virtual void vfn_0xd8_0066B1D0(); virtual void vfn_0xdc_0066B1D0();
	virtual void vfn_0xe0_0066B1D0(); virtual void vfn_0xe4_0066B1D0(); virtual void vfn_0xe8_0066B1D0(); virtual void vfn_0xec_0066B1D0();
	virtual void vfn_0xf0_0066B1D0(); virtual void vfn_0xf4_0066B1D0(); virtual void vfn_0xf8_0066B1D0(); virtual void vfn_0xfc_0066B1D0();
	virtual void vfn_0x100_0066B1D0(); virtual void vfn_0x104_0066B1D0(); virtual void vfn_0x108_0066B1D0(); virtual void vfn_0x10c_0066B1D0();
	virtual void vfn_0x110_0066B1D0(); virtual void vfn_0x114_0066B1D0(); virtual void vfn_0x118_0066B1D0(); virtual void vfn_0x11c_0066B1D0();
	virtual void vfn_0x120_0066B1D0(); virtual void vfn_0x124_0066B1D0(); virtual void vfn_0x128_0066B1D0(); virtual void vfn_0x12c_0066B1D0();
	virtual void vfn_0x130_0066B1D0(); virtual void vfn_0x134_0066B1D0(); virtual void vfn_0x138_0066B1D0(); virtual void vfn_0x13c_0066B1D0();
	virtual void vfn_0x140_0066B1D0(); virtual void vfn_0x144_0066B1D0(); virtual void vfn_0x148_0066B1D0(); virtual void vfn_0x14c_0066B1D0();
	virtual void vfn_0x150_0066B1D0(); virtual void vfn_0x154_0066B1D0(); virtual void vfn_0x158_0066B1D0(); virtual void vfn_0x15c_0066B1D0();
	virtual bool GZPaint();                 // slot 88
	virtual void vfn_0x164_0066B1D0(); virtual void vfn_0x168_0066B1D0(); virtual void vfn_0x16c_0066B1D0(); virtual void vfn_0x170_0066B1D0();
	virtual void vfn_0x174_0066B1D0(); virtual void vfn_0x178_0066B1D0(); virtual void vfn_0x17c_0066B1D0(); virtual void vfn_0x180_0066B1D0();
	virtual void vfn_0x184_0066B1D0(); virtual void vfn_0x188_0066B1D0(); virtual void vfn_0x18c_0066B1D0(); virtual void vfn_0x190_0066B1D0();
	virtual void vfn_0x194_0066B1D0(); virtual void vfn_0x198_0066B1D0();
	virtual uint32_t GetFillColor();  // slot 103

protected:
	char pad_0x04[0x20];
	cRZRect rect24;                         // +0x24, the window area in its own buffer
	char pad_0x34[0x34];
	cIGZBuffer *buffer;                     // +0x68
};

class cSCGeneralResponseCurveEntryView_0066B1D0 : public cGZWin
{
public:
	virtual bool GZPaint();
};

#pragma code_seg(".text$0066B1D0")
bool cSCGeneralResponseCurveEntryView_0066B1D0::GZPaint()
{
	if (buffer->Lock(0x8001))
	{
		buffer->Fill(GetFillColor(), &rect24, 0);
		buffer->Unlock(0x8001);
	}
	return cGZWin::GZPaint();
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
