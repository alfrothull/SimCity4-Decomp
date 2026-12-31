#ifndef SC4_CIGZWINPROC_H
#define SC4_CIGZWINPROC_H
// cIGZWinProc (IID 0x22E85D8E): 5 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
#include "gzcom.h"

struct cGZMessage;
class cIGZWin;

class cIGZWinProc : public cIGZUnknown
{
public:
	virtual bool DoWinProcMessage(cIGZWin *pWin, cGZMessage &pMsg) = 0;   // slot 3
	virtual bool DoWinMsg(cIGZWin *pWin, uint32_t dwMessageID, uint32_t data1, uint32_t data2, uint32_t data3) = 0;
};

#endif
