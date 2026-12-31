// The root interface has no vtable stores in this object (see gzcom.h).
#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <string>
#include "gzcom.h"
#include "cRZFile.h"
#include "cRZDate.h"
#include "cIGZLanguageManager.h"
#include "cIGZLanguageUtility.h"

class cRZTime_007B93C0;
class cIGZDate_007B93C0;
class cGZDate_007B93C0;

// cRZDate and cGZDate_007B93C0 as in GZDate.cpp

class cIGZDate_007B93C0 : public cIGZUnknown
{
public:
	virtual void Set(uint32_t day, uint32_t year) = 0;
	virtual void Set(uint32_t month, uint32_t day, uint32_t year) = 0;
	virtual void Set(const cRZTime_007B93C0 &time) = 0;
	virtual void Set(uint32_t dateCode_007B93C0) = 0;
	virtual void Set(const char *monthAbbr, uint32_t day, uint32_t year) = 0;
	virtual void Copy(const cIGZDate_007B93C0 &src) = 0;
	virtual void Clone_007B93C0(cIGZDate_007B93C0 **out) = 0;
	virtual bool Between_007B93C0(const cIGZDate_007B93C0 &lower, const cIGZDate_007B93C0 &upper) const = 0;
	virtual int CompareTo(const cIGZDate_007B93C0 &other) const = 0;
	virtual uint32_t WeekDay_007B93C0() const = 0;
	virtual uint32_t Year() const = 0;
	virtual uint32_t DayOfYear_007B93C0() const = 0;
	virtual uint32_t DayOfMonth() const = 0;
	virtual uint32_t FirstDayOfMonth_007B93C0() const = 0;
	virtual uint32_t FirstDayOfMonth_007B93C0(uint32_t month) const = 0;
	virtual uint32_t Hash() const = 0;
	virtual bool IsValid() const = 0;
	virtual int Leap_007B93C0() const = 0;
	virtual void MaxDate_007B93C0(const cIGZDate_007B93C0 &other, cIGZDate_007B93C0 &result) const = 0;
	virtual void MinDate_007B93C0(const cIGZDate_007B93C0 &other, cIGZDate_007B93C0 &result) const = 0;
	virtual uint32_t Month() const = 0;
	virtual void Previous_007B93C0(uint32_t dayOfWeek, cIGZDate_007B93C0 &result) const = 0;
	virtual uint32_t YearLastTwoDigits_007B93C0() const = 0;
	virtual uint32_t DayNumber_007B93C0() const = 0;
	virtual bool operator<(const cIGZDate_007B93C0 &other) const = 0;
	virtual bool operator<=(const cIGZDate_007B93C0 &other) const = 0;
	virtual bool operator>(const cIGZDate_007B93C0 &other) const = 0;
	virtual bool operator>=(const cIGZDate_007B93C0 &other) const = 0;
	virtual bool operator==(const cIGZDate_007B93C0 &other) const = 0;
	virtual bool operator!=(const cIGZDate_007B93C0 &other) const = 0;
	virtual int32_t operator-(const cIGZDate_007B93C0 &other) const = 0;
	virtual int32_t operator+(const cIGZDate_007B93C0 &other) const = 0;
	virtual int32_t operator-(int32_t days) const = 0;
	virtual int32_t operator+(int32_t days) const = 0;
	virtual cIGZDate_007B93C0 &operator++() = 0;
	virtual cIGZDate_007B93C0 &operator--() = 0;
	virtual cIGZDate_007B93C0 &operator+=(int32_t days) = 0;
	virtual cIGZDate_007B93C0 &operator-=(int32_t days) = 0;
	virtual void DateString_007B93C0(cIGZString &out, uint32_t format) const = 0;
	virtual bool DayWithinMonth_007B93C0(uint32_t month, uint32_t day, uint32_t year) = 0;
	virtual uint32_t DaysInYear_007B93C0(uint32_t year) = 0;
	virtual uint32_t Jday_007B93C0(uint32_t month, uint32_t day, uint32_t year) = 0;
	virtual int LeapYear_007B93C0(uint32_t year) = 0;
};

class cGZDate_007B93C0 : public cRZDate, public cIGZDate_007B93C0
{
public:
	cGZDate_007B93C0();
	cGZDate_007B93C0(const cIGZDate_007B93C0 &d);
	cGZDate_007B93C0(const cGZDate_007B93C0 &d);
	cGZDate_007B93C0(const cRZDate &d);
	cGZDate_007B93C0(uint32_t month, uint32_t day, uint32_t year);
	cGZDate_007B93C0(uint32_t dateCode_007B93C0);
	virtual ~cGZDate_007B93C0();   // 0x9128BF

	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual void Set(uint32_t day, uint32_t year);
	virtual void Set(uint32_t month, uint32_t day, uint32_t year);
	virtual void Set(const cRZTime_007B93C0 &time);
	virtual void Set(uint32_t dateCode_007B93C0);
	virtual void Set(const char *monthAbbr, uint32_t day, uint32_t year);
	virtual void Copy(const cIGZDate_007B93C0 &src);
	virtual void Clone_007B93C0(cIGZDate_007B93C0 **out);
	virtual bool Between_007B93C0(const cIGZDate_007B93C0 &lower, const cIGZDate_007B93C0 &upper) const;
	virtual int CompareTo(const cIGZDate_007B93C0 &other) const;
	virtual uint32_t WeekDay_007B93C0() const;
	virtual uint32_t Year() const;
	virtual uint32_t DayOfYear_007B93C0() const;
	virtual uint32_t DayOfMonth() const;
	virtual uint32_t FirstDayOfMonth_007B93C0() const;
	virtual uint32_t FirstDayOfMonth_007B93C0(uint32_t month) const;
	virtual uint32_t Hash() const;
	virtual bool IsValid() const;
	virtual int Leap_007B93C0() const;
	virtual void MaxDate_007B93C0(const cIGZDate_007B93C0 &other, cIGZDate_007B93C0 &result) const;
	virtual void MinDate_007B93C0(const cIGZDate_007B93C0 &other, cIGZDate_007B93C0 &result) const;
	virtual uint32_t Month() const;
	virtual void Previous_007B93C0(uint32_t dayOfWeek, cIGZDate_007B93C0 &result) const;
	virtual uint32_t YearLastTwoDigits_007B93C0() const;
	virtual uint32_t DayNumber_007B93C0() const;
	virtual bool operator<(const cIGZDate_007B93C0 &other) const;
	virtual bool operator<=(const cIGZDate_007B93C0 &other) const;
	virtual bool operator>(const cIGZDate_007B93C0 &other) const;
	virtual bool operator>=(const cIGZDate_007B93C0 &other) const;
	virtual bool operator==(const cIGZDate_007B93C0 &other) const;
	virtual bool operator!=(const cIGZDate_007B93C0 &other) const;
	virtual int32_t operator-(const cIGZDate_007B93C0 &other) const;
	virtual int32_t operator+(const cIGZDate_007B93C0 &other) const;
	virtual int32_t operator-(int32_t days) const;
	virtual int32_t operator+(int32_t days) const;
	virtual cIGZDate_007B93C0 &operator++();
	virtual cIGZDate_007B93C0 &operator--();
	virtual cIGZDate_007B93C0 &operator+=(int32_t days);
	virtual cIGZDate_007B93C0 &operator-=(int32_t days);
	virtual void DateString_007B93C0(cIGZString &out, uint32_t format) const;
	virtual bool DayWithinMonth_007B93C0(uint32_t month, uint32_t day, uint32_t year);
	virtual uint32_t DaysInYear_007B93C0(uint32_t year);
	virtual uint32_t Jday_007B93C0(uint32_t month, uint32_t day, uint32_t year);
	virtual int LeapYear_007B93C0(uint32_t year);

	virtual cGZDate_007B93C0 operator++(int);
	virtual cGZDate_007B93C0 operator--(int);

protected:
	uint32_t refCount;
};

extern "C" int __cdecl atoi(const char *text);
cIGZLanguageManager *RZGetLanguageManager_007B93C0();                                               // 0x913D7A
bool RZPathStem_007B93C0(const cIGZString &path, cIGZString &out, bool withExtension);              // 0x91A93D
bool UnObfuscateData_007B93C0(const cRZString &in, cRZString &out);                                 // 0x7B7F20
bool SC4LoadString_007B93C0(cIGZString &out, uint32_t group, uint32_t instance, const char *fallback);   // 0x603040
void SC4MakeMoneyString_007B93C0(__int64 amount, cIGZString &out);                                  // 0x5F9AB0
void GetSimStartDate_007B93C0(cIGZDate_007B93C0 &date);                                                      // 0x7020C0
extern const char *gInformationFileVersion_00B0DBF8_007B93C0;

class cSC4WinSnapshotAlbum_007B93C0
{
public:
	bool GetInformationOfStandardFile(const cRZString &path, cRZString &information);
	void GetInformationPath_007B93C0(const cRZString &path, cRZString &informationPath);            // 0x7B9140
};

#pragma code_seg(".text$007B93C0")
bool cSC4WinSnapshotAlbum_007B93C0::GetInformationOfStandardFile(const cRZString &path, cRZString &information)
{
	cRZString informationPath;
	bool found = false;
	GetInformationPath_007B93C0(path, informationPath);
	information.clear();
	cRZFile file(informationPath);
	if (file.Open(1, 2, 1))
	{
		uint32_t byteCount = 0x200;
		cRZString data;
		char buffer[0x200];
		while (file.ReadWithCount(buffer, byteCount) && byteCount != 0)
		{
			data.append(buffer, byteCount);
			byteCount = 0x200;
		}
		file.Close();
		UnObfuscateData_007B93C0(data, data);

		cRZString version, line2, cityName, mayorName, dateNumber, line6, population, funds, line9, line10, line11;
		version = data.SplitToken("\n");
		line2 = data.SplitToken("\n");
		cityName = data.SplitToken("\n");
		mayorName = data.SplitToken("\n");
		dateNumber = data.SplitToken("\n");
		line6 = data.SplitToken("\n");
		population = data.SplitToken("\n");
		funds = data.SplitToken("\n");
		line9 = data.SplitToken("\n");
		line10 = data.SplitToken("\n");
		line11 = data.SplitToken("\n");
		if (version.compare(gInformationFileVersion_00B0DBF8_007B93C0) == 0)
		{
			cIGZLanguageUtility *language = RZGetLanguageManager_007B93C0()->GetLanguageUtility(0);
			cRZString line;
			cRZString format;
			SC4LoadString_007B93C0(format, 0x6A231EAA, 0xEA946EFE, 0);
			line.Sprintf(format.c_str(), cityName.c_str());
			information.append(line);
			information.push_back('\n');

			SC4LoadString_007B93C0(format, 0x6A231EAA, 0xEA946EFD, 0);
			line.Sprintf(format.c_str(), mayorName.c_str());
			information.append(line);
			information.push_back('\n');

			SC4LoadString_007B93C0(format, 0x6A231EAA, 0xEA946EFC, 0);
			cRZDate date(atoi(dateNumber.c_str()));
			cGZDate_007B93C0 startDate;
			cRZString dateText;
			GetSimStartDate_007B93C0(startDate);
			int years = date.Year() - startDate.Year();
			while (years > 10000)
				years -= 10000;
			language->MakeDateString(date.Month(), date.DayOfMonth(), years, dateText, 0);
			line.Sprintf(format.c_str(), dateText.c_str());
			information.append(line);
			information.push_back('\n');

			SC4LoadString_007B93C0(format, 0x6A231EAA, 0xEA946EFB, 0);
			line.Sprintf(format.c_str(), population.c_str());
			information.append(line);
			information.push_back('\n');

			SC4LoadString_007B93C0(format, 0x6A231EAA, 0xEA946EFA, 0);
			int amount = atoi(funds.c_str());   // read before the output argument is pushed
			SC4MakeMoneyString_007B93C0(amount, funds);
			line.Sprintf(format.c_str(), funds.c_str());
			information.append(line);
			information.push_back('\n');
		}
		found = true;
	}

	cRZString fileName;
	RZPathStem_007B93C0(path, fileName, true);
	information.push_back('\n');
	information.append(fileName);
	information.push_back('\n');
	return found;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
