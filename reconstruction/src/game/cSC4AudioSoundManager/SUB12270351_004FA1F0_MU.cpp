// flags: /O2 /G6
#include "gzcom.h"
#include "cRZAutoRefCount.h"

class cISC4ItemA_004FA1F0_004FA1F0 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_004FA1F0() = 0;
	virtual void vfn_0x10_004FA1F0() = 0;
	virtual void vfn_0x14_004FA1F0() = 0;
	virtual void vfn_0x18() = 0;
	virtual void vfn_0x1c_004FA1F0() = 0;
	virtual void vfn_0x20_004FA1F0() = 0;
	virtual uint32_t vfn_0x24(uint32_t value) = 0;
	virtual void vfn_0x28_004FA1F0() = 0;
	virtual void vfn_0x2c_004FA1F0() = 0;
	virtual void vfn_0x30_004FA1F0() = 0;
	virtual void vfn_0x34_004FA1F0() = 0;
	virtual uint32_t vfn_0x38(uint32_t value) = 0;
	virtual void vfn_0x3c_004FA1F0() = 0;
	virtual void vfn_0x40_004FA1F0() = 0;
	virtual void vfn_0x44_004FA1F0() = 0;
	virtual bool vfn_0x48() = 0;
	virtual uint32_t vfn_0x4c() = 0;
};

class cISC4ItemB_004FA1F0_004FA1F0 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_004FA1F0() = 0;
	virtual void vfn_0x10_004FA1F0() = 0;
	virtual void vfn_0x14_004FA1F0() = 0;
	virtual cISC4ItemA_004FA1F0_004FA1F0 *vfn_0x18() = 0;
};

class cOwner_004FA1F0_004FA1F0
{
public:
	void Start_004F9D70_004FA1F0(uint32_t id);
	bool Handle(cISC4ItemB_004FA1F0_004FA1F0 *source);
};
typedef cRZAutoRefCount<cISC4ItemA_004FA1F0_004FA1F0> tItemPtr_004FA1F0;
#pragma code_seg(".text$004FA1F0")
bool cOwner_004FA1F0_004FA1F0::Handle(cISC4ItemB_004FA1F0_004FA1F0 *source)
{
	if (!source)
		return false;
	tItemPtr_004FA1F0 item(source->vfn_0x18());
	if (!item)
		return false;
	uint32_t value = 0;
	if (item->vfn_0x48())
		value = item->vfn_0x4c();
	uint32_t key = item->vfn_0x38(value);
	Start_004F9D70_004FA1F0(item->vfn_0x24(key));
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
