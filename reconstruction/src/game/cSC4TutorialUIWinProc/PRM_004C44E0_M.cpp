#include "cRZUnknown.h"

class cInterfaceA_004C44E0
{
public:
	virtual void MethodA();
};

class cInterfaceB_004C44E0
{
public:
	virtual void MethodB();
};

class cSC4TutorialUIWinProc_004C44E0 : public cRZUnknown, public cInterfaceA_004C44E0, public cInterfaceB_004C44E0
{
public:
	bool QueryInterface(unsigned int interfaceId, void **object);
};

#pragma code_seg(".text$004C44E0")
bool cSC4TutorialUIWinProc_004C44E0::QueryInterface(unsigned int interfaceId, void **object)
{
	*object = 0;
	if (interfaceId == 0x22e85d8e)
		*object = static_cast<cInterfaceA_004C44E0 *>(this);
	else if (interfaceId == 0x452294aa)
		*object = static_cast<cInterfaceB_004C44E0 *>(this);
	if (*object)
	{
		AddRef();
		return true;
	}
	return cRZUnknown::QueryInterface(interfaceId, object);
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
