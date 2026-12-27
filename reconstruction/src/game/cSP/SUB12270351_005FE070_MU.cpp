typedef unsigned int uint32_t;
#include "cRZAutoRefCount.h"

struct cIGZUnknown
{
	virtual bool QueryInterface(uint32_t iid, void **object);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};
struct cGZPersistResourceKey
{
	uint32_t type, group, instance;
	cGZPersistResourceKey() : type(0), group(0), instance(0) {}
};
// 0x28 bytes, constructor at 0x0067E360; the meaning of the two calls is inferred
struct cResourceFactory_005FE070 : cIGZUnknown
{
	virtual void vfn_0x0c_005FE070(); virtual void vfn_0x10_005FE070(); virtual void vfn_0x14_005FE070(); virtual void vfn_0x18_005FE070(); virtual void vfn_0x1c_005FE070();
	virtual void vfn_0x20_005FE070(); virtual void vfn_0x24_005FE070(); virtual void vfn_0x28_005FE070();
	virtual void Write(cIGZUnknown *object, cIGZUnknown *record);   // 0x2c
	virtual void Init(int mode);                                    // 0x30
	cResourceFactory_005FE070();
	char pad_0x04[0x24];
};
struct cIGZOStream_005FE070
{
	virtual void vfn_0x00_005FE070(); virtual void vfn_0x04_005FE070(); virtual void vfn_0x08_005FE070(); virtual void vfn_0x0c_005FE070(); virtual void vfn_0x10_005FE070(); virtual void vfn_0x14_005FE070(); virtual void vfn_0x18_005FE070();
	virtual void SetUint16(int version);   // 0x1c
	virtual void vfn_0x20_005FE070();
	virtual void SetUint32(uint32_t value); // 0x24
	virtual void vfn_0x28_005FE070(); virtual void vfn_0x2c_005FE070(); virtual void vfn_0x30_005FE070(); virtual void vfn_0x34_005FE070(); virtual void vfn_0x38_005FE070(); virtual void vfn_0x3c_005FE070(); virtual void vfn_0x40_005FE070(); virtual void vfn_0x44_005FE070();
	virtual bool GetError();                // 0x48
};
struct cIGZPersistDBSegment_005FE070
{
	virtual void vfn_0x00_005FE070(); virtual void vfn_0x04_005FE070(); virtual void vfn_0x08_005FE070(); virtual void vfn_0x0c_005FE070(); virtual void vfn_0x10_005FE070(); virtual void vfn_0x14_005FE070(); virtual void vfn_0x18_005FE070(); virtual void vfn_0x1c_005FE070();
	virtual void vfn_0x20_005FE070(); virtual void vfn_0x24_005FE070(); virtual void vfn_0x28_005FE070(); virtual void vfn_0x2c_005FE070(); virtual void vfn_0x30_005FE070(); virtual void vfn_0x34_005FE070(); virtual void vfn_0x38_005FE070(); virtual void vfn_0x3c_005FE070();
	virtual void vfn_0x40_005FE070(); virtual void vfn_0x44_005FE070(); virtual void vfn_0x48_005FE070(); virtual void vfn_0x4c_005FE070(); virtual void vfn_0x50_005FE070();
	virtual bool OpenRecord(const cGZPersistResourceKey &key, cIGZUnknown **record, int mode); // 0x54
	virtual void vfn_0x58_005FE070(); virtual void vfn_0x5c_005FE070();
	virtual void CloseRecord(cIGZUnknown *record);                                             // 0x60
};
struct cISCPropertyHolder_005FE070
{
	virtual void vfn_0x00_005FE070(); virtual void vfn_0x04_005FE070(); virtual void vfn_0x08_005FE070(); virtual void vfn_0x0c_005FE070(); virtual void vfn_0x10_005FE070(); virtual void vfn_0x14_005FE070(); virtual void vfn_0x18_005FE070(); virtual void vfn_0x1c_005FE070();
	virtual bool GetProperty(uint32_t id, uint32_t *value); // 0x20
};
struct cISCResExemplar_005FE070
{
	virtual bool QueryInterface(uint32_t iid, void **object);
	virtual uint32_t AddRef(); virtual uint32_t Release(); virtual void vfn_0x0c_005FE070(); virtual void vfn_0x10_005FE070(); virtual void vfn_0x14_005FE070(); virtual void vfn_0x18_005FE070();
	virtual cISCPropertyHolder_005FE070 *AsISCPropertyHolder();         // 0x1c
	virtual void vfn_0x20_005FE070(); virtual void vfn_0x24_005FE070(); virtual void vfn_0x28_005FE070();
	virtual void GetKey(cGZPersistResourceKey &key);        // 0x2c
};
cIGZPersistDBSegment_005FE070 *GetSegment_005FE070(cIGZOStream_005FE070 *stream);      // 0x0045BAC0

struct cExemplarOwner_005FE070
{
	char pad_0x00[0x18];
	cRZAutoRefCount<cISCResExemplar_005FE070> exemplar;               // +0x18
	bool WriteProperties_005FE070(cIGZOStream_005FE070 *stream);              // 0x005FD990
	int Write(cIGZOStream_005FE070 *stream);
};

#pragma code_seg(".text$005FE070")
int cExemplarOwner_005FE070::Write(cIGZOStream_005FE070 *stream)
{
	stream->SetUint16(2);
	bool ok = WriteProperties_005FE070(stream);
	if (ok)
	{
		cGZPersistResourceKey key;
		if (exemplar)
		{
			exemplar->GetKey(key);
			uint32_t count;
			if (exemplar->AsISCPropertyHolder()->GetProperty(0x6a871b82, &count) && count > 0)
			{
				cRZAutoRefCount<cIGZUnknown> object;
				if (exemplar->QueryInterface(0x456b8f1d, object.AsPPVoid()))
				{
					cIGZPersistDBSegment_005FE070 *segment = GetSegment_005FE070(stream);
					if (segment)
					{
						cIGZUnknown *record;
						if (segment->OpenRecord(key, &record, 2))
						{
							cRZAutoRefCount<cIGZUnknown> target;
							if (record->QueryInterface(0xc56b8f08, target.AsPPVoid()))
							{
								cResourceFactory_005FE070 *factory = new cResourceFactory_005FE070;
								factory->AddRef();
								factory->Init(0);
								factory->Write(object, target);
								factory->Release();
							}
							segment->CloseRecord(record);
						}
					}
				}
			}
		}
		stream->SetUint32(key.group);
		stream->SetUint32(key.type);
		stream->SetUint32(key.instance);
	}
	return ok && !stream->GetError();
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
