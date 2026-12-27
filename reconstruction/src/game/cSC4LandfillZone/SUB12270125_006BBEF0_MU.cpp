#include <vector>
#include "gzcom.h"
#include "cRZAutoRefCount.h"

class cIGZString;
class cIGZIStream_006BBEF0 : public cIGZUnknown
{
public:
	virtual bool Skip(uint32_t n) = 0;
	virtual bool GetSint8_006BBEF0(int8_t &v) = 0;
	virtual bool GetUint8(uint8_t &v) = 0;
	virtual bool GetSint16_006BBEF0(int16_t &v) = 0;
	virtual bool GetUint16(uint16_t &v) = 0;
	virtual bool GetSint32(int32_t &v) = 0;     // 0x20
	virtual bool GetUint32_006BBEF0(uint32_t &v) = 0;
	virtual bool GetSint64_006BBEF0(int64_t &v) = 0;
	virtual bool GetUint64_006BBEF0(uint64_t &v) = 0;
	virtual bool GetFloat32_006BBEF0(float &v) = 0;
	virtual bool GetFloat64_006BBEF0(double &v) = 0;
	virtual bool GetRZCharStr_006BBEF0(char *p, uint32_t max) = 0;
	virtual bool GetGZStr_006BBEF0(cIGZString &s) = 0;   // 0x3c
	virtual bool GetGZSerializable_006BBEF0(cIGZUnknown &s) = 0;
	virtual bool GetVoid_006BBEF0(void *p, uint32_t size) = 0;
	virtual bool GetError() = 0;                // 0x48
};
bool __cdecl ReadBool_006BBEF0(cIGZIStream_006BBEF0 &in, bool &value);                                           // 0x005D9FA0
bool __cdecl ReadGZSerializable_006BBEF0(cIGZIStream_006BBEF0 &in, uint32_t iid, void **object, int32_t flags);  // 0x005D9730

struct tCellRect_006BBEF0
{
	int32_t left, top, right, bottom;
};
class cRZCellMapBool_006BBEF0
{
public:
	cRZCellMapBool_006BBEF0(uint32_t width, uint32_t height, const bool &fill);   // 0x4422A0
	virtual ~cRZCellMapBool_006BBEF0();
	// SetValue and SetCell spelled as in 00733770 (merge)
	void Set(uint32_t x, uint32_t z, bool value)
	{
		uint32_t index = z >> 5;
		if (value)
			mData[x][index] |= 1 << (z & 31);
		else
			mData[x][index] &= ~(1 << (z & 31));
	}
private:
	uint32_t mWidth, mHeight, mWordsPerColumn;
	uint32_t **mData;
};
class cSC4CellRegion_006BBEF0
{
public:
	cSC4CellRegion_006BBEF0(const tCellRect_006BBEF0 &cells, bool fill)          // 0x442640, visible as in 005C5380 (not byte-verified here)
		: mBounds(cells), mCells_006BBEF0(cells.right - cells.left + 1, cells.bottom - cells.top + 1, fill)
	{
	}
	void SetCell(uint32_t x, uint32_t z, bool value)
	{
		uint32_t column = x - mBounds.left, row = z - mBounds.top;
		mCells_006BBEF0.Set(column, row, value);
	}
	tCellRect_006BBEF0 mBounds;
	cRZCellMapBool_006BBEF0 mCells_006BBEF0;
};
class cLandfillCell_006BBEF0   // the class name is inferred
{
public:
	cLandfillCell_006BBEF0() : field_0x0c(true), field_0x0d(false), field_0x10(0), field_0x14(0), field_0x18(0) {}
	cLandfillCell_006BBEF0(const cLandfillCell_006BBEF0 &other)   // as in 0x6BBC10
	{
		x = other.x;
		z = other.z;
		field_0x0c = other.field_0x0c;
		field_0x0d = other.field_0x0d;
		field_0x10 = other.field_0x10;
		field_0x14 = other.field_0x14;
		field_0x18 = other.field_0x18;
		field_0x1c = other.field_0x1c;
	}
	virtual ~cLandfillCell_006BBEF0() {}
	bool Read(cIGZIStream_006BBEF0 &stream);             // 0x6BA2A0

	int32_t x, z;
	bool field_0x0c, field_0x0d;
	int32_t field_0x10, field_0x14, field_0x18;
	int32_t field_0x1c;
};
class cSC4Landfill_006BBEF0   // the class name is inferred, as in 006BBD60
{
public:
	virtual bool QueryInterface(uint32_t iid, void **object);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Write(cIGZUnknown &stream);
	virtual bool Read(cIGZIStream_006BBEF0 &stream);

	int32_t refCount;
	bool field_0x08;
	cSC4CellRegion_006BBEF0 *region;             // +0x0c
	int32_t cellCount;                  // +0x10
	int32_t depth;                      // +0x14
	int32_t width;                      // +0x18
	std::vector<cLandfillCell_006BBEF0> cells;   // +0x1c
	bool field_0x28, field_0x29;
	int32_t field_0x2c;
	bool field_0x30;
	int32_t field_0x34, field_0x38, field_0x3c, field_0x40;
	cRZAutoRefCount<cIGZUnknown> field_0x44;
};
#pragma code_seg(".text$006BBEF0")
bool cSC4Landfill_006BBEF0::Read(cIGZIStream_006BBEF0 &stream)
{
	uint16_t version;
	stream.GetUint16(version);
	tCellRect_006BBEF0 bounds;
	stream.GetSint32(bounds.left);
	stream.GetSint32(bounds.top);
	stream.GetSint32(bounds.right);
	stream.GetSint32(bounds.bottom);
	region = new cSC4CellRegion_006BBEF0(bounds, true);
	for (uint32_t x = region->mBounds.left; x < region->mBounds.right; ++x)
	{
		for (uint32_t z = region->mBounds.top; z < region->mBounds.bottom; ++z)
		{
			uint8_t value;
			stream.GetUint8(value);
			region->SetCell(x, z, value != 0);
		}
	}
	stream.GetSint32(width);
	stream.GetSint32(depth);
	cellCount = depth * width;
	cLandfillCell_006BBEF0 cell;
	for (int32_t i = 0; i < cellCount; ++i)
	{
		cell.Read(stream);
		cell.field_0x1c = i;
		cells.push_back(cell);
	}
	if (version == 3)
	{
		uint8_t value;
		stream.GetUint8(value);
		field_0x29 = value != 0;
	}
	if (version >= 4)
	{
		ReadBool_006BBEF0(stream, field_0x29);
		ReadGZSerializable_006BBEF0(stream, 0x26bb767e, field_0x44.AsPPVoid(), 0);
	}
	return !stream.GetError();
}
#pragma code_seg()

// submitted: noratheexplora; model Claude Opus 5.6
