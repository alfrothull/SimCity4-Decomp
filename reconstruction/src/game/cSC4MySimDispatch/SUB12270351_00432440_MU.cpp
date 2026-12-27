#include <deque>
#include <map>
#include "gzcom.h"

class cIGZOStream_00432440 : public cIGZUnknown
{
public:
	virtual void Flush() = 0;
	virtual bool SetSint8_00432440(int8_t value) = 0;
	virtual bool SetUint8(uint8_t value) = 0;            // +0x14
	virtual bool SetSint16_00432440(int16_t value) = 0;
	virtual bool SetUint16_00432440(uint16_t value) = 0;
	virtual bool SetSint32(int32_t value) = 0;           // +0x20
	virtual bool SetUint32_00432440(uint32_t value) = 0;
	virtual bool SetSint64_00432440(int64_t value) = 0;
	virtual bool SetUint64_00432440(uint64_t value) = 0;
	virtual bool SetFloat32_00432440(float value) = 0;
	virtual bool SetFloat64_00432440(double value) = 0;
	virtual bool SetRZCharStr_00432440(const char *str) = 0;
	virtual bool SetGZStr(const void *str) = 0;          // +0x3c
	virtual bool SetGZSerializable_00432440(const cIGZUnknown &data) = 0;
	virtual bool SetVoid_00432440(const void *buffer, uint32_t size) = 0;
	virtual bool GetError() = 0;                         // +0x48
};

struct tCellPosition_00432440
{
	uint32_t x, y, z;
};

cIGZOStream_00432440 *WriteBool_00432440(cIGZOStream_00432440 *stream, bool value);                        // 0x005D9FD0
cIGZOStream_00432440 *WriteObjectRef_00432440(cIGZOStream_00432440 *stream, const void *object);           // 0x005D99A0
cIGZOStream_00432440 *WritePosition_00432440(cIGZOStream_00432440 *stream, const tCellPosition_00432440 *position); // 0x005DA0A0

struct tSwitchPathSegment_00432440                            // 0x28 bytes
{
	bool Write(cIGZOStream_00432440 *stream);                 // 0x004314F0

	uint32_t fields_0x00[7];
	uint8_t field_0x1c, field_0x1d;
	uint32_t field_0x20, field_0x24;
};

struct tByteTriple_00432440
{
	uint8_t a, b, c;
};

struct tDispatchEntry_00432440
{
	tCellPosition_00432440 position;
	int count;
};

struct tOccupantPart_00432440
{
	char pad_0x00[0xb8];
};
struct tSerializablePart_00432440
{
	char pad_0x00[4];
};
struct cSC4Occupant_00432440 : public tOccupantPart_00432440, public tSerializablePart_00432440
{
};

class cSC4MySimDispatch_00432440
{
public:
	virtual void vfn_0x00_00432440() = 0;
	bool Write(cIGZOStream_00432440 *stream);

	bool active;                                     // +0x04
	int fields_0x08[18];                             // +0x08
	tSwitchPathSegment_00432440 segments[4];                  // +0x50
	void *object_0xf0;                               // +0xf0
	int field_0xf4;                                  // +0xf4
	char name[0x14];                                 // +0xf8, a cRZString
	void *object_0x10c;                              // +0x10c
	cSC4Occupant_00432440 *occupant;                          // +0x110
	void *object_0x114;                              // +0x114
	uint32_t field_0x118;
	std::deque<tByteTriple_00432440> cells;                   // +0x11c
	std::map<uint32_t, tDispatchEntry_00432440> entries;      // +0x144
	int field_0x150;                                 // +0x150
	std::deque<tSwitchPathSegment_00432440> path;             // +0x154
};

#pragma code_seg(".text$00432440")
bool cSC4MySimDispatch_00432440::Write(cIGZOStream_00432440 *stream)
{
	stream->SetSint32(1);                            // version
	WriteBool_00432440(stream, active);
	stream->SetSint32(fields_0x08[0]);
	stream->SetSint32(fields_0x08[1]);
	stream->SetSint32(fields_0x08[2]);
	stream->SetSint32(fields_0x08[3]);
	stream->SetSint32(fields_0x08[4]);
	stream->SetSint32(fields_0x08[5]);
	stream->SetSint32(fields_0x08[6]);
	stream->SetSint32(fields_0x08[7]);
	stream->SetSint32(fields_0x08[8]);
	stream->SetSint32(fields_0x08[9]);
	stream->SetSint32(fields_0x08[10]);
	stream->SetSint32(fields_0x08[11]);
	stream->SetSint32(fields_0x08[12]);
	stream->SetSint32(fields_0x08[13]);
	stream->SetSint32(fields_0x08[14]);
	stream->SetSint32(fields_0x08[15]);
	stream->SetSint32(fields_0x08[16]);
	stream->SetSint32(fields_0x08[17]);
	segments[0].Write(stream);
	segments[1].Write(stream);
	segments[2].Write(stream);
	segments[3].Write(stream);
	WriteObjectRef_00432440(stream, object_0xf0);
	stream->SetSint32(field_0xf4);
	stream->SetGZStr(name);
	WriteObjectRef_00432440(stream, object_0x10c);
	WriteObjectRef_00432440(stream, static_cast<tSerializablePart_00432440 *>(occupant));
	WriteObjectRef_00432440(stream, object_0x114);

	std::deque<tByteTriple_00432440>::iterator cell = cells.begin();
	std::deque<tByteTriple_00432440>::iterator lastCell = cells.end();
	stream->SetSint32(cells.size());
	while (cell != lastCell)
	{
		const tByteTriple_00432440 &value = *cell++;
		stream->SetUint8(value.a);
		stream->SetUint8(value.b);
		stream->SetUint8(value.c);
	}

	std::map<uint32_t, tDispatchEntry_00432440>::iterator entry = entries.begin();
	std::map<uint32_t, tDispatchEntry_00432440>::iterator lastEntry = entries.end();
	stream->SetSint32(entries.size());
	while (entry != lastEntry)
	{
		const std::pair<const uint32_t, tDispatchEntry_00432440> &value = *entry++;
		stream->SetSint32(value.first);
		WritePosition_00432440(stream, &value.second.position);
		stream->SetSint32(value.second.count);
	}

	stream->SetSint32(field_0x150);
	std::deque<tSwitchPathSegment_00432440>::iterator segment = path.begin();
	std::deque<tSwitchPathSegment_00432440>::iterator lastSegment = path.end();
	stream->SetSint32(path.size());
	while (segment != lastSegment)
		(*segment++).Write(stream);

	return !stream->GetError();
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
