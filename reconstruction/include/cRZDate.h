#ifndef SC4_CRZDATE_H
#define SC4_CRZDATE_H
// cRZDate: a date as a day number (a Julian day). The class layout follows Scion.
typedef unsigned int uint32_t;   // as in gzcom.h, which some sources with declarations of their own cannot include

class cRZString;
class cRZTime;
class cIGZDate;
class cGZDate;

class cRZDate
{
public:
	cRZDate();
	cRZDate(const cIGZDate &d);
	cRZDate(const cGZDate &d);
	cRZDate(const cRZDate &d) : dateCode(d.dateCode) {}
	cRZDate(uint32_t dateCode) : dateCode(dateCode) {}
	cRZDate(uint32_t day, uint32_t year);
	cRZDate(uint32_t month, uint32_t day, uint32_t year);

	int Compare(const cRZDate &d) const;
	bool Between(const cRZDate &a, const cRZDate &b) const;
	cRZDate Max(const cRZDate &d) const;
	cRZDate Min(const cRZDate &d) const;
	cRZDate Previous(uint32_t dayOfWeek) const;
	uint32_t WeekDay() const;
	uint32_t DayOfYear() const;
	uint32_t DayOfMonth() const;
	uint32_t FirstDayOfMonth(uint32_t month) const;
	uint32_t Month() const;
	uint32_t Year() const;

	void Set(uint32_t day, uint32_t year);
	void Set(uint32_t month, uint32_t day, uint32_t year);   // 0x00913113
	void Set(const char *monthAbbr, uint32_t day, uint32_t year);
	void Set(const cRZTime &time);

	static int ValidMonth(uint32_t month);
	static int LeapYear(uint32_t year);
	static uint32_t DaysInYear(uint32_t year);
	static int DayWithinMonth(uint32_t month, uint32_t day, uint32_t year);
	static uint32_t Jday(uint32_t month, uint32_t day, uint32_t year);

	virtual void NameOfDayString(cRZString &out, uint32_t format) const;
	virtual void NameOfMonthString(cRZString &out, uint32_t format) const;
	virtual void DateString(cRZString &out, uint32_t format) const;

protected:
	uint32_t dateCode;
	friend class cGZDate;
};

#endif
