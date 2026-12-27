#include "cRZAutoRefCount.h"

class cIGZUnknown
{
public:
	virtual bool QueryInterface(unsigned long riid, void **out);
	virtual unsigned long AddRef();
	virtual unsigned long Release();
};
class cGZPersistResourceKey;

class cIGZPersistDBSegment_005D22F0;
class cISC4DBSegment_005D22F0 : public cIGZUnknown
{
public:
	virtual cIGZPersistDBSegment_005D22F0 *AsIGZPersistDBSegment();    // +0x0C
};
class cIGZPersistDBSegment_005D22F0 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_005D22F0();
	virtual void vfn_0x10_005D22F0(); virtual void vfn_0x14_005D22F0(); virtual void vfn_0x18_005D22F0(); virtual void vfn_0x1c_005D22F0();
	virtual void vfn_0x20_005D22F0(); virtual void vfn_0x24_005D22F0(); virtual void vfn_0x28_005D22F0(); virtual void vfn_0x2c_005D22F0();
	virtual void vfn_0x30_005D22F0(); virtual void vfn_0x34_005D22F0(); virtual void vfn_0x38_005D22F0(); virtual void vfn_0x3c_005D22F0();
	virtual void vfn_0x40_005D22F0(); virtual void vfn_0x44_005D22F0(); virtual void vfn_0x48_005D22F0(); virtual void vfn_0x4c_005D22F0();
	virtual void vfn_0x50_005D22F0();
	virtual bool OpenRecord(const cGZPersistResourceKey &key, cIGZUnknown **record, unsigned long mode);  // +0x54
	virtual void vfn_0x58_005D22F0(); virtual void vfn_0x5c_005D22F0();
	virtual bool CloseRecord(cIGZUnknown *record);            // +0x60
};

// reads one record of a segment (vtable 0x00AA2280)
class cSC4DBSegmentIStream_005D22F0
{
public:
	virtual void vfn_0x00_005D22F0(); virtual void vfn_0x04_005D22F0(); virtual void vfn_0x08_005D22F0(); virtual void vfn_0x0c_005D22F0();
	virtual void vfn_0x10_005D22F0(); virtual void vfn_0x14_005D22F0(); virtual void vfn_0x18_005D22F0(); virtual void vfn_0x1c_005D22F0();
	virtual void vfn_0x20_005D22F0(); virtual void vfn_0x24_005D22F0(); virtual void vfn_0x28_005D22F0(); virtual void vfn_0x2c_005D22F0();
	virtual void vfn_0x30_005D22F0(); virtual void vfn_0x34_005D22F0(); virtual void vfn_0x38_005D22F0(); virtual void vfn_0x3c_005D22F0();
	virtual void vfn_0x40_005D22F0(); virtual void vfn_0x44_005D22F0(); virtual void vfn_0x48_005D22F0(); virtual void vfn_0x4c_005D22F0();
	virtual void vfn_0x50_005D22F0();
	virtual bool Open(cISC4DBSegment_005D22F0 *segment, const cGZPersistResourceKey &key);   // +0x54
	virtual bool Close();                                     // +0x58
private:
	bool mIsOpen;                                             // +0x04
	cRZAutoRefCount<cIGZUnknown> mStream;                     // +0x08
	cRZAutoRefCount<cISC4DBSegment_005D22F0> mSegment;           // +0x0C
};

#pragma code_seg(".text$005D22F0")
bool cSC4DBSegmentIStream_005D22F0::Open(cISC4DBSegment_005D22F0 *segment, const cGZPersistResourceKey &key)
{
	if (!Close())
		return false;
	if (segment)
	{
		mSegment = segment;
		cIGZPersistDBSegment_005D22F0 *database = mSegment->AsIGZPersistDBSegment();
		cRZAutoRefCount<cIGZUnknown> record;
		if (database->OpenRecord(key, &record.p, 1))
		{
			if (!record->QueryInterface(0xc56b8f08, mStream.AsPPVoid()))
				database->CloseRecord(record);
		}
	}
	mIsOpen = mStream.p != 0;
	return mIsOpen;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
