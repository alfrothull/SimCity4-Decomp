#ifndef SC4_CIGZWINGEN_H
#define SC4_CIGZWINGEN_H
// cIGZWinGen (IID 0x5386D516): 32 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// The result of slot 7 is not the one of gzcom-dll: the program returns something else, or nothing.
// cl puts all overloads of a name where the first one stands, the last one declared first: each group is written in reverse.
#include "gzcom.h"

class cIGZBuffer;
class cIGZUnknown;
class cIGZWin;
class cIGZWinProc;
struct cRZRect;

class cIGZWinGen : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin() = 0;   // slot 3
	virtual uint32_t GetCLSID() = 0;
	virtual bool GetWinGenFlag(int32_t flag) const = 0;
	virtual bool SetWinGenFlag(int32_t flag, bool value) = 0;
	virtual bool SetWinProc(cIGZWinProc *proc) = 0;
	virtual cIGZWinProc *GetWinProc() = 0;
	virtual bool GetWinProcAs(uint32_t riid, void **ppvObj) = 0;
	virtual bool GetUserArea(cRZRect *unknown1) = 0;   // slot 10
	virtual bool SetUserArea(cRZRect *unknown1) = 0;
	virtual bool SetBackgroundBitmap(uint32_t blitType, cIGZBuffer *param_2) = 0;   // slot 13
	virtual bool GetBackgroundBitmap(uint32_t &blitType, cIGZBuffer **param_2) = 0;   // slot 15
	virtual bool SetBackgroundBitmap(cIGZBuffer *param_1) = 0;   // slot 12
	virtual bool GetBackgroundBitmap(cIGZBuffer **param_1) = 0;   // slot 14
	virtual bool SetBackgroundBlitType(uint32_t blitType) = 0;
	virtual bool GetBackgroundBlitType(uint32_t &blitType) = 0;
	virtual bool SetUserData(uint32_t key, uint32_t value) = 0;   // slot 20
	virtual bool GetUserData(uint32_t key, uint32_t &value) = 0;   // slot 23
	virtual bool SetUserData(uint32_t value) = 0;   // slot 19
	virtual uint32_t GetUserData() = 0;   // slot 22
	virtual bool SetUserData(uint32_t key, cIGZUnknown *unknown2) = 0;   // slot 18
	virtual bool GetUserData(uint32_t key, uint32_t riid, void **ppvObj) = 0;   // slot 21
	virtual bool RemoveUserData(uint32_t key) = 0;
	virtual bool SetGutters(uint8_t unknown1, uint8_t unknown2) = 0;   // slot 26
	virtual bool GetGutters(int32_t &unknown1, int32_t &unknown2) = 0;   // slot 28
	virtual bool SetGutters(int8_t unknown1, int8_t unknown2, int8_t unknown3, int8_t unknown4) = 0;   // slot 25
	virtual bool GetGutters(int32_t &unknown1, int32_t &unknown2, uint32_t &unknown3, uint32_t &unknown4) = 0;   // slot 27
	virtual bool AddColorBar(int32_t unknown1, int32_t unknown2, int32_t unknown3, const cRZRect &unknown4) = 0;
	virtual bool AddDividerH(int32_t unknown1, int32_t unknown2) = 0;   // slot 30
	virtual bool RemoveColorBar(int32_t unknown1) = 0;
};

#endif
