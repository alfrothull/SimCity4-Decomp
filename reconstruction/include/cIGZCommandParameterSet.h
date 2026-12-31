#ifndef SC4_CIGZCOMMANDPARAMETERSET_H
#define SC4_CIGZCOMMANDPARAMETERSET_H
// cIGZCommandParameterSet: 15 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
#include "gzcom.h"

class cIGZVariant;

class cIGZCommandParameterSet : public cIGZUnknown
{
public:
	virtual uint32_t GetParameterCount() const = 0;   // slot 3
	virtual void SetParameterCount(uint32_t count) = 0;
	virtual cIGZVariant *operator[](uint32_t id) = 0;
	virtual cIGZVariant *GetParameter(uint32_t id) = 0;
	virtual void SetParameter(uint32_t id, const cIGZVariant &variant) = 0;
	virtual void AppendParameter(const cIGZVariant &variant) = 0;
	virtual void RemoveParameter(uint32_t id) = 0;
	virtual void SetStatusParameterValue(int32_t status) = 0;   // slot 10
	virtual bool CompareParameterString(uint32_t id, const char *other, bool caseSensitive) = 0;
	virtual bool ValidateParameter(uint32_t unknown1, uint32_t unknown2) = 0;
	virtual uint32_t GetFirstParameterID() const = 0;
	virtual uint32_t GetNextParameterID(uint32_t previousID) const = 0;
};

#endif
