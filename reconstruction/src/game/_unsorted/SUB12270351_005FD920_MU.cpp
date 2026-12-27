typedef unsigned long uint32_t;

class cIGZUnknown
{
public:
	virtual bool QueryInterface(uint32_t iid, void **out);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};

struct cGZPersistResourceKey { uint32_t type, group, instance; };

class cIGZPersistResourceManager_005FD920 : public cIGZUnknown
{
public:
	virtual bool GetResource(const cGZPersistResourceKey &key, uint32_t iid, void **out, uint32_t, void *);   // +0x0c
};
extern cIGZPersistResourceManager_005FD920 *DAT_00b43ca8_005FD920;

class cRZVariant
{
public:
	virtual void vfn_0x0_005FD920(); virtual void vfn_0x4_005FD920(); virtual void vfn_0x8_005FD920(); virtual void vfn_0xc_005FD920();
	virtual void vfn_0x10_005FD920(); virtual void vfn_0x14_005FD920(); virtual void vfn_0x18_005FD920(); virtual void vfn_0x1c_005FD920();
	virtual void vfn_0x20_005FD920(); virtual void vfn_0x24_005FD920(); virtual void vfn_0x28_005FD920(); virtual void vfn_0x2c_005FD920();
	virtual void vfn_0x30_005FD920(); virtual void vfn_0x34_005FD920(); virtual void vfn_0x38_005FD920(); virtual void vfn_0x3c_005FD920();
	virtual void vfn_0x40_005FD920(); virtual void vfn_0x44_005FD920(); virtual void vfn_0x48_005FD920(); virtual void vfn_0x4c_005FD920();
	virtual void vfn_0x50_005FD920(); virtual void vfn_0x54_005FD920(); virtual void vfn_0x58_005FD920(); virtual void vfn_0x5c_005FD920();
	virtual void vfn_0x60_005FD920(); virtual void vfn_0x64_005FD920(); virtual void vfn_0x68_005FD920(); virtual void vfn_0x6c_005FD920();
	virtual void vfn_0x70_005FD920(); virtual void vfn_0x74_005FD920(); virtual void vfn_0x78_005FD920(); virtual void vfn_0x7c_005FD920();
	virtual void vfn_0x80_005FD920(); virtual void vfn_0x84_005FD920(); virtual void vfn_0x88_005FD920(); virtual void vfn_0x8c_005FD920();
	virtual void vfn_0x90_005FD920(); virtual void vfn_0x94_005FD920(); virtual void vfn_0x98_005FD920(); virtual void vfn_0x9c_005FD920();
	virtual void vfn_0xa0_005FD920(); virtual void vfn_0xa4_005FD920(); virtual void vfn_0xa8_005FD920(); virtual void vfn_0xac_005FD920();
	virtual void vfn_0xb0_005FD920(); virtual void vfn_0xb4_005FD920(); virtual void vfn_0xb8_005FD920(); virtual void vfn_0xbc_005FD920();
	virtual void vfn_0xc0_005FD920(); virtual void vfn_0xc4_005FD920(); virtual void vfn_0xc8_005FD920(); virtual void vfn_0xcc_005FD920();
	virtual void vfn_0xd0_005FD920(); virtual void vfn_0xd4_005FD920(); virtual void vfn_0xd8_005FD920(); virtual void vfn_0xdc_005FD920();
	virtual void vfn_0xe0_005FD920(); virtual void vfn_0xe4_005FD920(); virtual void vfn_0xe8_005FD920(); virtual void vfn_0xec_005FD920();
	virtual void vfn_0xf0_005FD920();
	virtual void SetValUnknown(cIGZUnknown *value);    // +0xf4
	virtual void vfn_0xf8_005FD920(); virtual void vfn_0xfc_005FD920(); virtual void vfn_0x100_005FD920(); virtual void vfn_0x104_005FD920();
	virtual void vfn_0x108_005FD920(); virtual void vfn_0x10c_005FD920(); virtual void vfn_0x110_005FD920(); virtual void vfn_0x114_005FD920();
	virtual void vfn_0x118_005FD920(); virtual void vfn_0x11c_005FD920(); virtual void vfn_0x120_005FD920(); virtual void vfn_0x124_005FD920();
	virtual void vfn_0x128_005FD920(); virtual void vfn_0x12c_005FD920(); virtual void vfn_0x130_005FD920(); virtual void vfn_0x134_005FD920();
	virtual void vfn_0x138_005FD920(); virtual void vfn_0x13c_005FD920(); virtual void vfn_0x140_005FD920(); virtual void vfn_0x144_005FD920();
	virtual void vfn_0x148_005FD920(); virtual void vfn_0x14c_005FD920(); virtual void vfn_0x150_005FD920(); virtual void vfn_0x154_005FD920();
	virtual void vfn_0x158_005FD920(); virtual void vfn_0x15c_005FD920(); virtual void vfn_0x160_005FD920(); virtual void vfn_0x164_005FD920();
	virtual void vfn_0x168_005FD920(); virtual void vfn_0x16c_005FD920(); virtual void vfn_0x170_005FD920(); virtual void vfn_0x174_005FD920();
	virtual void vfn_0x178_005FD920(); virtual void vfn_0x17c_005FD920(); virtual void vfn_0x180_005FD920(); virtual void vfn_0x184_005FD920();
	virtual void vfn_0x188_005FD920(); virtual void vfn_0x18c_005FD920(); virtual void vfn_0x190_005FD920(); virtual void vfn_0x194_005FD920();
	virtual void vfn_0x198_005FD920(); virtual void vfn_0x19c_005FD920(); virtual void vfn_0x1a0_005FD920(); virtual void vfn_0x1a4_005FD920();
	virtual void vfn_0x1a8_005FD920(); virtual void vfn_0x1ac_005FD920(); virtual void vfn_0x1b0_005FD920(); virtual void vfn_0x1b4_005FD920();
	virtual void vfn_0x1b8_005FD920(); virtual void vfn_0x1bc_005FD920(); virtual void vfn_0x1c0_005FD920(); virtual void vfn_0x1c4_005FD920();
	virtual void vfn_0x1c8_005FD920(); virtual void vfn_0x1cc_005FD920(); virtual void vfn_0x1d0_005FD920(); virtual void vfn_0x1d4_005FD920();
	virtual void vfn_0x1d8_005FD920(); virtual void vfn_0x1dc_005FD920(); virtual void vfn_0x1e0_005FD920(); virtual void vfn_0x1e4_005FD920();
	virtual void vfn_0x1e8_005FD920(); virtual void vfn_0x1ec_005FD920(); virtual void vfn_0x1f0_005FD920(); virtual void vfn_0x1f4_005FD920();
	virtual cIGZUnknown *RefIGZUnknown() const;        // +0x1f8

private:
	char pad_0x04[0x10];
};

class cSCResProperty_005FD920 : public cIGZUnknown   // vtable 0x00AA6C10
{
public:
	virtual void vfn_0x0c_005FD920();
	virtual void vfn_0x10_005FD920(uint32_t);
	virtual cRZVariant &GetVariant();
	virtual cGZPersistResourceKey GetKey_005FD920();   // 0x005FD820

private:
	uint32_t refCount;
	cRZVariant variant;                       // +0x08, loaded on first use
};

#pragma code_seg(".text$005FD920")
cRZVariant &cSCResProperty_005FD920::GetVariant()
{
	if (variant.RefIGZUnknown() == 0)
	{
		cIGZPersistResourceManager_005FD920 *manager = DAT_00b43ca8_005FD920;
		cIGZUnknown *object;
		if (manager->GetResource(GetKey_005FD920(), 1, reinterpret_cast<void **>(&object), 0, 0))
		{
			variant.SetValUnknown(object);
			object->Release();
		}
	}
	return variant;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
