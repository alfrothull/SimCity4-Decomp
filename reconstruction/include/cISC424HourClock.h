#ifndef SC4_CISC424HOURCLOCK_H
#define SC4_CISC424HOURCLOCK_H
// cISC424HourClock: 30 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// The result of slot 21 is not the one of gzcom-dll: the program returns something else, or nothing.
// Open: the function in slots 20, 22 may return nothing; the result here is the one of gzcom-dll.
#include "gzcom.h"

class cISC424HourClock : public cIGZUnknown
{
public:
	virtual bool Init() = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual void SetVisualTimeMode(int32_t nTimeMode) = 0;
	virtual int32_t GetVisualTimeMode() const = 0;
	virtual void GetTimePercentage(float &fPercentageOut) const = 0;
	virtual void SetTimePercentage(const float &fPercentage) = 0;
	virtual void GetVisualTimePercentage(float &fPercentageOut) const = 0;
	virtual uint32_t GetHour() const = 0;   // slot 10
	virtual uint32_t SetHour(uint32_t dwHour) = 0;
	virtual uint32_t GetVisualHour() const = 0;
	virtual uint32_t GetMinute() const = 0;
	virtual void SetMinute(uint32_t dwMinute) = 0;
	virtual uint32_t GetVisualMinute() const = 0;
	virtual uint32_t GetSeconds() const = 0;
	virtual void SetSeconds(uint32_t dwSeconds) = 0;
	virtual uint32_t GetVisualSeconds() const = 0;
	virtual uint32_t GetEventHour(int32_t eventHour) const = 0;
	virtual uint32_t GetTimeMagnification(float &fMagnificationOut) const = 0;   // slot 20
	virtual bool SetTimeMagnification(float fMagnification) = 0;
	virtual uint32_t GetTimeMagnificationMinMax(float &fMinOut, float &fMaxOut) const = 0;
	virtual bool SetTimeMagnificationMinMax(float fMin, float fMax) = 0;
	virtual bool Pause(bool bUnknown) = 0;
	virtual bool IsPaused() const = 0;
	virtual bool HiddenPause(bool bUnknown) = 0;
	virtual bool IsHiddenPaused() const = 0;
	virtual bool IsNight() const = 0;
	virtual void EnableDayNightTransitionNotifications(bool bToggle) = 0;
};

#endif
