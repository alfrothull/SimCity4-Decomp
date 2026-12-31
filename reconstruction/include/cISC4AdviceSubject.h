#ifndef SC4_CISC4ADVICESUBJECT_H
#define SC4_CISC4ADVICESUBJECT_H
// cISC4AdviceSubject: 13 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// The result of slots 10, 12 is not the one of gzcom-dll: the program returns something else, or nothing.
#include "gzcom.h"

class cIGZUnknown;

class cISC4AdviceSubject : public cIGZUnknown
{
public:
	virtual bool SetLocation(float x, float z) = 0;   // slot 3
	virtual float GetLocationX() = 0;
	virtual float GetLocationZ() = 0;
	virtual bool HasLocation() = 0;
	virtual bool SetObject(cIGZUnknown *pObject) = 0;
	virtual cIGZUnknown *GetObjectA() = 0;
	virtual uint32_t GetData1() = 0;
	virtual void SetData1(uint32_t dwData) = 0;   // slot 10
	virtual uint32_t GetData2() = 0;
	virtual void SetData2(uint32_t dwData) = 0;
};

#endif
