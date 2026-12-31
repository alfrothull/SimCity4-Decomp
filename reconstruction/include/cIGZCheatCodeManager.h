#ifndef SC4_CIGZCHEATCODEMANAGER_H
#define SC4_CIGZCHEATCODEMANAGER_H
// cIGZCheatCodeManager: 28 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// Open: the function in slot 9 may return nothing; the result here is the one of gzcom-dll.
#include "gzcom.h"

class cIGZMessageTarget;
class cIGZMessageTarget2;
class cIGZString;

class cIGZCheatCodeManager : public cIGZUnknown
{
public:
	virtual bool RegisterCheatCode(uint32_t clsid, const cIGZString &szCheatName) = 0;   // slot 3
	virtual bool UnregisterCheatCode(uint32_t clsid) = 0;
	virtual bool AddNotification(cIGZMessageTarget *pTarget, uint32_t dwCheatID) = 0;
	virtual bool RemoveNotification(cIGZMessageTarget *pTarget, uint32_t dwCheatID) = 0;
	virtual bool AddNotification2(cIGZMessageTarget2 *pTarget, uint32_t dwCheatID) = 0;
	virtual bool RemoveNotification2(cIGZMessageTarget2 *pTarget, uint32_t dwCheatID) = 0;
	virtual cIGZCheatCodeManager *EnableCheatCodeHistory(bool bEnable) = 0;
	virtual bool ClearCheatCodeHistory() = 0;   // slot 10
	virtual bool GetCheatCodeSaveData(void *, uint32_t &dwSize) = 0;
	virtual bool SetCheatCodeSaveData(const void *, uint32_t dwSize) = 0;
	virtual int32_t GetListOfAllCheatStrings(cIGZString **ppStringsOut, uint32_t &dwSize) = 0;
	virtual bool HasUserUsedCheat(uint32_t clsid) = 0;
	virtual bool GetCheatState(uint32_t clsid) = 0;
	virtual int32_t GetCheatsWithEnabledStates(uint32_t *pCLSIDsOut, uint32_t &dwCountOut) = 0;
	virtual bool SetCheatState(uint32_t clsid, bool bState) = 0;
	virtual bool SetStateShouldBeSaved(uint32_t clsid, bool bToggle) = 0;
	virtual bool ClearAllEnabledCheatStates() = 0;
	virtual bool SendCheatNotifications(const cIGZString &szCheatString, uint32_t dwCheatID) = 0;   // slot 20
	virtual bool DoesCheatCodeMatch(const cIGZString &szCheatName, uint32_t &dwCheatID) = 0;
	virtual bool DoDefaultCheatCodeProcessing(const cIGZString &szCheatLine, uint32_t &dwCheatID) = 0;
	virtual bool EnableCheatCodes(bool bEnable, const cIGZString &szCompressionKey) = 0;
	virtual bool GetCheatCodesEnabled() = 0;
	virtual bool GetCheatCodePassword(uint8_t *pszPassword, uint32_t &dwLen) = 0;
	virtual bool SetCheatCodePassword(uint8_t *pszPassword, uint32_t dwLen) = 0;
	virtual bool SetEnableDisableStrings(const cIGZString &, const cIGZString &) = 0;
};

#endif
