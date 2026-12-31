#ifndef SC4_CIGZCANVASW32_H
#define SC4_CIGZCANVASW32_H
// cIGZCanvasW32 (IID 0xE46397DB): 7 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
#include "gzcom.h"

class cIGZCanvas;
class cIGZWinProcFilterW32;

class cIGZCanvasW32 : public cIGZUnknown
{
public:
	virtual cIGZCanvas *AsIGZCanvas() = 0;   // slot 3
	virtual void *Handle() = 0;
	virtual void *Class() = 0;
	virtual bool AddWinProcFilter(cIGZWinProcFilterW32 *, bool add) = 0;
};

#endif
