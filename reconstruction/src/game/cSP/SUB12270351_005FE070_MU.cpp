#include "cISCProperty.h"
#include "cIGZOStream.h"
#include "cIGZPersistDBSegment.h"
#include "cISCPropertyHolder.h"
#include "cISCResExemplar.h"
#include "gzcom.h"
#include "cRZAutoRefCount.h"

struct cGZPersistResourceKey
{
	uint32_t type, group, instance;
	cGZPersistResourceKey() : type(0), group(0), instance(0) {}
};
// 0x28 bytes, constructor at 0x0067E360; the meaning of the two calls is inferred
struct cResourceFactory_005FE070 : cIGZUnknown
{
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void vfn_0x0c_005FE070(); virtual void vfn_0x10_005FE070(); virtual void vfn_0x14_005FE070(); virtual void vfn_0x18_005FE070(); virtual void vfn_0x1c_005FE070();
	virtual void vfn_0x20_005FE070(); virtual void vfn_0x24_005FE070(); virtual void vfn_0x28_005FE070();
	virtual void Write(cIGZUnknown *object, cIGZUnknown *record);   // 0x2c
	virtual void Init(int mode);                                    // 0x30
	cResourceFactory_005FE070();
	char pad_0x04[0x24];
};
cIGZPersistDBSegment *GetSegment_005FE070(cIGZOStream *stream);      // 0x0045BAC0

struct cExemplarOwner_005FE070
{
	char pad_0x00[0x18];
	cRZAutoRefCount<cISCResExemplar> exemplar;               // +0x18
	bool WriteProperties_005FE070(cIGZOStream *stream);              // 0x005FD990
	int Write(cIGZOStream *stream);
};

#pragma code_seg(".text$005FE070")
int cExemplarOwner_005FE070::Write(cIGZOStream *stream)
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
			if (exemplar->AsISCPropertyHolder()->GetProperty(0x6a871b82, count) && count > 0)
			{
				cRZAutoRefCount<cIGZUnknown> object;
				if (exemplar->QueryInterface(0x456b8f1d, object.AsPPVoid()))
				{
					cIGZPersistDBSegment *segment = GetSegment_005FE070(stream);
					if (segment)
					{
						cIGZUnknown *record;
						if (segment->OpenRecord(key, reinterpret_cast<cIGZPersistDBRecord **>(&record), 2))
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
							segment->CloseRecord(reinterpret_cast<cIGZPersistDBRecord *>(record));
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
