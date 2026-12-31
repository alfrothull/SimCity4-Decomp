// cSC4TimeDisplayMiniWindowWinProc::UpdateTimeDisplay
// The root interface has no vtable stores in this object (see gzcom.h).
#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <string>
#include "gzcom.h"

#include "cRZAutoRefCount.h"
#include "cRZString.h"
#include "cIGZLanguageManager.h"
#include "cIGZLanguageUtility.h"
#include "cIGZWinText.h"

extern unsigned int gTimeZoneOffset;                  // 0xB18BA8
// cRZTime: seconds since the epoch. Test_417730 is IsDaylightSavingTime; the inline members have out-of-line copies
// at 0x417840 (local time), 0x417870 (hour) and 0x4178B0 (minute).
struct d26Date_00417730
{
	uint32_t t;
	d26Date_00417730();                               // 0x470B50: the current time
	d26Date_00417730(uint32_t seconds) : t(seconds) {}
	long Test_417730();
	uint32_t GetLocal()
	{	// (its own block: the temporaries of GetHour and GetMinute reuse the stack slot of now)
		d26Date_00417730 local(t - gTimeZoneOffset);
		if (local.Test_417730())
			local.t += 3600;
		return local.t;
	}
	uint32_t GetHour() { return GetLocal() % 86400 / 3600; }
	uint32_t GetMinute() { return GetLocal() % 3600 / 60; }
};
typedef d26Date_00417730 cRZTime;
class cSC4TimeDisplayMiniWindowWinProc
{
public:
	char pad_0x00[0x10];                                       // TODO(layout): bases
	cRZAutoRefCount<cIGZWinText> mTextWindow;                  // +0x10
	cRZAutoRefCount<cIGZLanguageManager> mLanguageManager;     // +0x14
	char pad_0x18[0x18];                                       // TODO(layout): not used here
	cRZTime mShownTime;                                   // +0x30
	void UpdateTimeDisplay();
};
extern int g_d26_B18BAC_00417730;
uint32_t *__cdecl d26Date_417600_00417730(uint32_t *out, uint32_t year);
uint32_t *__cdecl d26Date_4176E0_00417730(uint32_t *out, uint32_t year);
struct Tm8_00417730 { int x, y; Tm8_00417730(uint32_t days, int z); uint32_t Year(); };
#pragma code_seg(".text$00417730")
long d26Date_00417730::Test_417730()
{
    if (!g_d26_B18BAC_00417730)
        return 0;
    uint32_t d = t / 86400;
    uint32_t y = Tm8_00417730(d, 0).Year();
    uint32_t a;
    if (t >= *d26Date_417600_00417730(&a, y)) {
        uint32_t b;
        if (t < *d26Date_4176E0_00417730(&b, y))
            return 1;
    }
    return 0;
}
#pragma code_seg()
#pragma code_seg(".text$0078C3F0")
void cSC4TimeDisplayMiniWindowWinProc::UpdateTimeDisplay()
{
	{	// (its own block: the temporaries of GetHour and GetMinute reuse the stack slot of now)
		cRZTime now;
		if (mShownTime.t == now.t)
			return;
		mShownTime = now;
	}
	cRZString text;
	mLanguageManager->GetLanguageUtility(0)->MakeTimeString(mShownTime.GetHour(), mShownTime.GetMinute(), -1, text);
	mTextWindow->SetCaption(text);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
// merge-into: src/game/_unsorted/SUB12101000_00417730_MU.cpp
// merge-vas: 0078C3F0
