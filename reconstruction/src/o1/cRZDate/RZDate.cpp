// flags: o1
// cRZDate (a day number) and cGZDate, its cIGZDate implementation.
// Class layouts and the cIGZDate method order follow Scion; methods Scion's
// sources reproduce exactly are linked from Scion and only declared here.
#include "gzcom.h"
#include "cRZDate.h"

class cRZString;
class cIGZString;

// ---------------------------------------------------------------------------
// cRZDate helpers (a separate source file in the original: their callers do
// not see their register usage)

#pragma code_seg(".text$009126E0")
int cRZDate::ValidMonth(uint32_t month)
{
	return month >= 1 && month <= 12;
}

#pragma code_seg(".text$00912741")
int cRZDate::LeapYear(uint32_t year)
{
	return (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
}

#pragma code_seg(".text$0091288B")
uint32_t cRZDate::WeekDay() const
{
	return ((dateCode + 1) % 7 + 6) % 7 + 1;
}
