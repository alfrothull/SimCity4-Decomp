#ifndef SC4_CIGZPERSISTDBSERIALRECORD_H
#define SC4_CIGZPERSISTDBSERIALRECORD_H
// cIGZPersistDBSerialRecord (IID 0xC56B8F08): 57 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// cl puts all overloads of a name where the first one stands, the last one declared first: each group is written in reverse.
#include "gzcom.h"

struct cGZPersistResourceKey;
class cIGZPersistDBRecord;
class cIGZString;
class cIGZVariant;

class cIGZPersistDBSerialRecord : public cIGZUnknown
{
public:
	virtual cIGZPersistDBRecord *AsIGZPersistDBRecord() = 0;   // slot 3
	virtual bool GetFieldUint8(uint8_t &value) = 0;   // slot 5
	virtual bool GetFieldUint8(uint8_t *ptr, uint32_t count) = 0;   // slot 4
	virtual bool GetFieldSint8(int8_t &value) = 0;   // slot 7
	virtual bool GetFieldSint8(int8_t *ptr, uint32_t count) = 0;   // slot 6
	virtual bool GetFieldUint16(uint16_t &value) = 0;   // slot 9
	virtual bool GetFieldUint16(uint16_t *ptr, uint32_t count) = 0;   // slot 8
	virtual bool GetFieldSint16(int16_t &value) = 0;   // slot 11
	virtual bool GetFieldSint16(int16_t *ptr, uint32_t count) = 0;   // slot 10
	virtual bool GetFieldUint32(uint32_t &value) = 0;   // slot 13
	virtual bool GetFieldUint32(uint32_t *ptr, uint32_t count) = 0;   // slot 12
	virtual bool GetFieldSint32(int32_t &value) = 0;   // slot 15
	virtual bool GetFieldSint32(int32_t *ptr, uint32_t count) = 0;   // slot 14
	virtual bool GetFieldUint64(uint64_t &value) = 0;   // slot 17
	virtual bool GetFieldUint64(uint64_t *ptr, uint32_t count) = 0;   // slot 16
	virtual bool GetFieldSint64(int64_t &value) = 0;   // slot 19
	virtual bool GetFieldSint64(int64_t *ptr, uint32_t count) = 0;   // slot 18
	virtual bool GetFieldFloat32(float &value) = 0;   // slot 21
	virtual bool GetFieldFloat32(float *ptr, uint32_t count) = 0;   // slot 20
	virtual bool GetFieldFloat64(double &value) = 0;   // slot 23
	virtual bool GetFieldFloat64(double *ptr, uint32_t count) = 0;   // slot 22
	virtual bool GetFieldString(cIGZString &value) = 0;
	virtual bool GetFieldResKey(cGZPersistResourceKey &value) = 0;
	virtual bool GetFieldVariant(cIGZVariant **ppVariant) = 0;
	virtual bool GetFieldVoid(void *ptr, uint32_t count) = 0;
	virtual bool SetFieldUint8(uint8_t value) = 0;   // slot 29
	virtual bool SetFieldUint8(uint8_t *ptr, uint32_t count) = 0;   // slot 28
	virtual bool SetFieldSint8(int8_t value) = 0;   // slot 31
	virtual bool SetFieldSint8(int8_t *ptr, uint32_t count) = 0;   // slot 30
	virtual bool SetFieldUint16(uint16_t value) = 0;   // slot 33
	virtual bool SetFieldUint16(uint16_t *ptr, uint32_t count) = 0;   // slot 32
	virtual bool SetFieldSint16(short value) = 0;   // slot 35
	virtual bool SetFieldSint16(short *ptr, uint32_t count) = 0;   // slot 34
	virtual bool SetFieldUint32(uint32_t value) = 0;   // slot 37
	virtual bool SetFieldUint32(uint32_t *ptr, uint32_t count) = 0;   // slot 36
	virtual bool SetFieldSint32(int32_t value) = 0;   // slot 39
	virtual bool SetFieldSint32(int32_t *ptr, uint32_t count) = 0;   // slot 38
	virtual bool SetFieldUint64(uint64_t value) = 0;   // slot 41
	virtual bool SetFieldUint64(uint64_t *ptr, uint32_t count) = 0;   // slot 40
	virtual bool SetFieldSint64(int64_t value) = 0;   // slot 43
	virtual bool SetFieldSint64(int64_t *ptr, uint32_t count) = 0;   // slot 42
	virtual bool SetFieldFloat32(float value) = 0;   // slot 45
	virtual bool SetFieldFloat32(float *ptr, uint32_t count) = 0;   // slot 44
	virtual bool SetFieldFloat64(double value) = 0;   // slot 47
	virtual bool SetFieldFloat64(double *ptr, uint32_t count) = 0;   // slot 46
	virtual bool SetFieldString(const cIGZString &value) = 0;
	virtual bool SetFieldResKey(const cGZPersistResourceKey &value) = 0;
	virtual bool SetFieldVariant(const cIGZVariant *value) = 0;   // slot 50
	virtual bool SetFieldVoid(void *ptr, uint32_t count) = 0;
	virtual uint32_t GetSize() = 0;
	virtual bool SetSize(uint32_t size) = 0;
	virtual uint32_t GetPosition() = 0;
	virtual bool SeekAbsolute(uint32_t position) = 0;
	virtual bool SeekRelative(int32_t position) = 0;
};

#endif
