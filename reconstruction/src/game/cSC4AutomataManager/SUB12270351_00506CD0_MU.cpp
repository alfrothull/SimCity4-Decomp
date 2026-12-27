// flags: /O2 /G6
struct tRect_00506CD0_00506CD0
{
	float left, top, right, bottom;
	void Expand(float amount) { left -= amount; top -= amount; right += amount; bottom += amount; }
};
struct cViewer_00506CD0_00506CD0
{
	const tRect_00506CD0_00506CD0 &GetBounds() const { return bounds; }
	char pad_0x00[0x3ec];
	tRect_00506CD0_00506CD0 bounds;
};
extern cViewer_00506CD0_00506CD0 *DAT_00b43dd8_00506CD0;
class cSC4AutomataManager_00506CD0_00506CD0
{
public:
	virtual void vfn_0x00_00506CD0();
	virtual void vfn_0x04_00506CD0();
	virtual void vfn_0x08_00506CD0();
	virtual void vfn_0x0c_00506CD0();
	virtual void vfn_0x10_00506CD0();
	virtual void vfn_0x14_00506CD0();
	virtual void vfn_0x18_00506CD0();
	virtual void vfn_0x1c_00506CD0();
	virtual void vfn_0x20_00506CD0();
	virtual void vfn_0x24_00506CD0();
	virtual void vfn_0x28_00506CD0();
	virtual void vfn_0x2c_00506CD0();
	virtual void vfn_0x30_00506CD0();
	virtual void vfn_0x34_00506CD0();
	virtual void vfn_0x38_00506CD0();
	virtual void vfn_0x3c_00506CD0();
	virtual void vfn_0x40_00506CD0();
	virtual void vfn_0x44_00506CD0();
	virtual void vfn_0x48_00506CD0();
	virtual void vfn_0x4c_00506CD0();
	virtual void vfn_0x50_00506CD0();
	virtual void vfn_0x54_00506CD0();
	virtual void vfn_0x58_00506CD0();
	virtual void vfn_0x5c_00506CD0();
	virtual void vfn_0x60_00506CD0();
	virtual void vfn_0x64_00506CD0();
	virtual void vfn_0x68_00506CD0();
	virtual void vfn_0x6c_00506CD0();
	virtual void vfn_0x70_00506CD0();
	virtual void vfn_0x74_00506CD0();
	virtual void vfn_0x78_00506CD0();
	virtual void vfn_0x7c_00506CD0();
	virtual void vfn_0x80_00506CD0();
	virtual void vfn_0x84_00506CD0();
	virtual void vfn_0x88_00506CD0();
	virtual void vfn_0x8c_00506CD0();
	virtual void vfn_0x90_00506CD0();
	virtual void vfn_0x94_00506CD0();
	virtual void vfn_0x98_00506CD0();
	virtual void vfn_0x9c_00506CD0();
	virtual void vfn_0xa0_00506CD0();
	virtual void vfn_0xa4_00506CD0();
	virtual void vfn_0xa8_00506CD0();
	virtual void vfn_0xac_00506CD0();
	virtual void vfn_0xb0_00506CD0();
	virtual void vfn_0xb4_00506CD0();
	virtual void vfn_0xb8_00506CD0();
	virtual void vfn_0xbc_00506CD0();
	virtual void vfn_0xc0_00506CD0();
	virtual void vfn_0xc4_00506CD0();
	virtual void vfn_0xc8_00506CD0();
	virtual void vfn_0xcc_00506CD0();
	virtual void vfn_0xd0_00506CD0();
	virtual void vfn_0xd4_00506CD0();
	virtual void vfn_0xd8_00506CD0();
	virtual void vfn_0xdc_00506CD0();
	virtual void vfn_0xe0_00506CD0();
	virtual void vfn_0xe4_00506CD0();
	virtual void vfn_0xe8_00506CD0();
	virtual void vfn_0xec_00506CD0();
	virtual void UpdateZoomAndRotation_00506CD0(); // +0xf0
	bool HandleViewChanged();
	char pad_0x04[0x10];
	tRect_00506CD0_00506CD0 viewBounds;
	tRect_00506CD0_00506CD0 previousBounds;
};
#pragma code_seg(".text$00506CD0")
bool cSC4AutomataManager_00506CD0_00506CD0::HandleViewChanged()
{
	previousBounds = viewBounds;
	viewBounds = DAT_00b43dd8_00506CD0->GetBounds();
	viewBounds.Expand(64.0f);
	UpdateZoomAndRotation_00506CD0();
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
