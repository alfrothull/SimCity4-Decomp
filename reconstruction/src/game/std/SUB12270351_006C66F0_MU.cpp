#include <deque>
#include "gzcom.h"
#include "cIGZMessageTarget2.h"
#include "cIGZOStream.h"
#include "cISC4LotDeveloper.h"

class cIGZIStream_006C66F0;
class cIGZSerializable_006C66F0 : public cIGZUnknown
{
public:
	virtual bool Write(cIGZOStream &stream) const = 0;
	virtual bool Read(cIGZIStream_006C66F0 &stream) = 0;
	virtual uint32_t GetGZCLSID() const = 0;
};
class cISC4Lot_006C66F0;
bool WriteObject_006C66F0(cIGZOStream &stream, const cISC4Lot_006C66F0 *lot);                  // 0x5D99A0
cIGZOStream &operator<<(cIGZOStream &stream, bool value);                    // 0x5D9FD0

class cSC4LotDeveloper_006C66F0 : public cISC4LotDeveloper, public cIGZMessageTarget2, public cIGZSerializable_006C66F0
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Write(cIGZOStream &stream) const;                           // 0x6C66F0
	virtual bool Read(cIGZIStream_006C66F0 &stream);
	virtual uint32_t GetGZCLSID() const;

	typedef std::deque<cISC4Lot_006C66F0 *> LotQueue_006C66F0;
	char pad_0x0c[0x34];
	int32_t field_0x40;                                                      // +0x40
	float field_0x44, field_0x48;                                            // +0x44
	char pad_0x4c[0x18];
	LotQueue_006C66F0 lots;                                                           // +0x64
	LotQueue_006C66F0::iterator currentLot;                                                      // +0x8c
	bool field_0x9c;                                                         // +0x9c
	char pad_0x9d[0xb];
	bool field_0xa8;                                                         // +0xa8
};
#pragma code_seg(".text$006C66F0")
bool cSC4LotDeveloper_006C66F0::Write(cIGZOStream &stream) const
{
	stream.SetUint16(1);
	stream.SetSint32(field_0x40);
	stream.SetFloat32(field_0x44);
	stream.SetFloat32(field_0x48);
	stream.SetUint32(lots.size());
	for (LotQueue_006C66F0::const_iterator it = lots.begin(), end = lots.end(); it != end; ++it)
		WriteObject_006C66F0(stream, *it);
	stream.SetUint32(LotQueue_006C66F0::const_iterator(currentLot) - lots.begin());
	stream.SetUint8(field_0x9c);
	stream << field_0xa8;
	return !stream.GetError();
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
