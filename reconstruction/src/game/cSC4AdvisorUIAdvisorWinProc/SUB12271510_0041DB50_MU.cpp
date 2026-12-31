//@@block 0041DB50
#include <list>
#include <map>
#include "gzcom.h"
#include "cIGZWinProc.h"

class cGZMessage;
class cIGZMessage2_0041DB50;
class cIGZWin;

// smart pointer with one constructor that covers "empty" too: the array members show it, because cl clears them
// through a register of their own only when the constructor tests its (default) argument
template <class T> class cAutoRefCount_0041DB50_0041DB50
{
public:
	cAutoRefCount_0041DB50_0041DB50(T *object = 0) : mpObject_0041DB50(object)
	{
		if (mpObject_0041DB50)
			mpObject_0041DB50->AddRef();
	}
	~cAutoRefCount_0041DB50_0041DB50()
	{
		if (mpObject_0041DB50)
			mpObject_0041DB50->Release();
	}
	T *mpObject_0041DB50;
};

// vtable 0x00A81174, in the object 0x00A83538
class cIGZMessageTarget_0041DB50_0041DB50
{
public:
	virtual bool QueryInterface(uint32_t iid, void **out);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool DoMessage(cIGZMessage2_0041DB50 *message);                                                              // +0x0c
};

// vtable 0x00A83548 (as cIGZWinProc)
class cSC4AdvisorUIAdvisorWinProc_0041DB50 : public cIGZWinProc, public cIGZMessageTarget_0041DB50_0041DB50
{
public:
	cSC4AdvisorUIAdvisorWinProc_0041DB50();
	virtual bool QueryInterface(uint32_t iid, void **out);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool DoWinProcMessage(cIGZWin *pWin, cGZMessage &pMsg);
	virtual bool DoWinMsg(cIGZWin *pWin, uint32_t dwMessageID, uint32_t data1, uint32_t data2, uint32_t data3);
	virtual void vfn_0x14_0041DB50(int value);
	virtual bool DoMessage(cIGZMessage2_0041DB50 *message);

	uint32_t mRefCount_0041DB50;                                                                // +0x08
	cAutoRefCount_0041DB50_0041DB50<cIGZUnknown> field_0x0c;
	int field_0x10_0041DB50;
	int field_0x14_0041DB50;
	cAutoRefCount_0041DB50_0041DB50<cIGZUnknown> mMainWindow;                                   // +0x18
	cAutoRefCount_0041DB50_0041DB50<cIGZUnknown> field_0x1c[7];                                 // one per advisor
	cAutoRefCount_0041DB50_0041DB50<cIGZUnknown> mPanes[7];                                     // +0x38, one per advisor
	bool field_0x54_0041DB50;
	bool field_0x55_0041DB50;
	bool field_0x56_0041DB50;
	int field_0x58_0041DB50;
	cAutoRefCount_0041DB50_0041DB50<cIGZUnknown> field_0x5c;
	std::list<cAutoRefCount_0041DB50_0041DB50<cIGZUnknown> > field_0x60;
	std::map<uint32_t, uint32_t> field_0x64;
};

#pragma code_seg(".text$0041DB50")
cSC4AdvisorUIAdvisorWinProc_0041DB50::cSC4AdvisorUIAdvisorWinProc_0041DB50()
	: mRefCount_0041DB50(0),
	  field_0x10_0041DB50(-1),
	  field_0x14_0041DB50(-1),
	  field_0x54_0041DB50(false),
	  field_0x55_0041DB50(false),
	  field_0x56_0041DB50(false),
	  field_0x58_0041DB50(0)
{
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
