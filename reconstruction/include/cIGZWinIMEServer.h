#ifndef SC4_CIGZWINIMESERVER_H
#define SC4_CIGZWINIMESERVER_H
// cIGZWinIMEServer (IID 0x2AC44AE7): 18 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
#include "gzcom.h"

class cIGZWinIMEServer : public cIGZUnknown
{
public:
	virtual bool Init() = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual bool IsIMEAvailable() const = 0;
	virtual bool GetEnabled() const = 0;
	virtual void SetEnabled(bool enabled) = 0;
	virtual bool GetCompositionEnabled() const = 0;
	virtual bool SetCompositionEnabled(bool enabled) = 0;
	virtual bool GetCompositionActive() const = 0;   // slot 10
	virtual bool SetCompositionActive(bool active) const = 0;
	virtual void *GetCompositionStringData() = 0;
	virtual bool SetCompositionString(uint16_t *text, uint32_t length) = 0;
	virtual bool GetCandidateListActive() const = 0;
	virtual bool SetCandidateListActive(bool active) const = 0;
	virtual void *GetCandidateListData() = 0;
	virtual bool SetCandidateListSelection(uint32_t index) = 0;
};

#endif
