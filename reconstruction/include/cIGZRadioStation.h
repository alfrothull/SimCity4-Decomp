#ifndef SC4_CIGZRADIOSTATION_H
#define SC4_CIGZRADIOSTATION_H
// cIGZRadioStation (IID 0x4056574B): 15 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
#include <list>
#include "gzcom.h"

class cIGZRadio;
class cIGZString;
class cRZString;

class cIGZRadioStation : public cIGZUnknown
{
public:
	virtual bool Init() = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual bool OnIdle() = 0;
	virtual bool SetRadio(cIGZRadio *pRadio) = 0;
	virtual void SetStation() = 0;
	virtual void UnsetStation() = 0;
	virtual void GetStationCallSign(char *callsign) = 0;
	virtual void GetStationDescription(cIGZString *pDescription) = 0;   // slot 10
	virtual bool IsOnTheAir() = 0;
	virtual void SetPlaylistMode(int32_t mode) = 0;
	virtual void SetShuffleStrategy(int32_t strategy) = 0;
	virtual void SetModifierList(std::list<cRZString> *pModifierList) = 0;
};

#endif
