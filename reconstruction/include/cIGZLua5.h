#ifndef SC4_CIGZLUA5_H
#define SC4_CIGZLUA5_H
// cIGZLua5 (IID 0x6B2811A6): 15 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// The result of slots 5, 7 is not the one of gzcom-dll: the program returns something else, or nothing.
#include "gzcom.h"

class cIGZLua5Thread;

class cIGZLua5 : public cIGZUnknown
{
public:
	typedef void (*ErrorReporterCallback)(cIGZLua5Thread *, int32_t, const char *);

	virtual cIGZLua5Thread *AsIGZLua5Thread() = 0;   // slot 3
	virtual bool Open(int32_t) = 0;
	virtual bool Close() = 0;
	virtual int32_t CreateThread(cIGZLua5Thread **, int32_t, uint32_t) = 0;
	virtual bool DestroyThread(int32_t) = 0;
	virtual bool ResumeThread(int32_t, int32_t, int32_t *) = 0;
	virtual cIGZLua5Thread *GetThread(int32_t) = 0;
	virtual int32_t GetGCCount() = 0;   // slot 10
	virtual int32_t GetGCThreshold() = 0;
	virtual void SetGCThreshold(int32_t) = 0;
	virtual void SetErrorReporter(ErrorReporterCallback, bool) = 0;
	virtual ErrorReporterCallback GetErrorReporter() = 0;
};

#endif
