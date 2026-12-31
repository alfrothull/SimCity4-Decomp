#ifndef SC4_CIGZISTREAM_H
#define SC4_CIGZISTREAM_H
// cIGZIStream: reads values from a database record or from nowhere, 21 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll),
// work/gx/classtables/interfaces.tsv; the Mac symbols of the methods of cSC4DBSegmentIStream (vtable 0x00AA2280) agree in name and arguments.
// The program differs from gzcom-dll in the results of slots 18 to 20, see there; GetError is const in the Mac symbols.
#include "gzcom.h"

class cIGZSerializable;
class cIGZString;
class cIGZVariant;

class cIGZIStream : public cIGZUnknown
{
public:
	virtual bool Skip(uint32_t size) = 0;   // slot 3
	virtual bool GetSint8(int8_t &value) = 0;
	virtual bool GetUint8(uint8_t &value) = 0;   // slot 5
	virtual bool GetSint16(int16_t &value) = 0;
	virtual bool GetUint16(uint16_t &value) = 0;
	virtual bool GetSint32(int32_t &value) = 0;
	virtual bool GetUint32(uint32_t &value) = 0;
	virtual bool GetSint64(int64_t &value) = 0;   // slot 10
	virtual bool GetUint64(uint64_t &value) = 0;
	virtual bool GetFloat32(float &value) = 0;
	virtual bool GetFloat64(double &value) = 0;
	virtual bool GetRZCharStr(char *str, uint32_t maxLength) = 0;   // slot 14; cRZIStream writes a 0 after at most maxLength characters (0x0092B8BC), cSC4DBSegmentIStream counts it in maxLength (0x005D2C70)
	virtual bool GetGZStr(cIGZString &str) = 0;   // slot 15
	virtual bool GetGZSerializable(cIGZSerializable &object) = 0;
	virtual bool GetVoid(void *data, uint32_t size) = 0;
	virtual bool GetError() const = 0;   // slot 18; bool: the methods set al only (0x0092B351; the records: 0x0096E80B) or a whole 0 or 1 (0x005D16B0)
	virtual void SetUserData(cIGZVariant *data) = 0;   // slot 19; void: 0x005D1B80 sets no result, 0x0092B9BB leaves that of the pointer assignment 0x005447B0
	virtual cIGZVariant *GetUserData() = 0;   // slot 20, the last; returns what SetUserData stored (0x0040CE60, 0x009CEDE1)
};

#endif
