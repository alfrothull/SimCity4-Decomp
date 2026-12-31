#ifndef SC4_CIGZLANGUAGEUTILITY_H
#define SC4_CIGZLANGUAGEUTILITY_H
// cIGZLanguageUtility: 30 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// The result of slots 25, 26 is not the one of gzcom-dll: the program returns something else, or nothing.
#include "gzcom.h"

class cIGZString;

class cIGZLanguageUtility : public cIGZUnknown
{
public:
	virtual bool Init() = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual bool GetDayName(uint8_t dayOfWeek, cIGZString &outString) = 0;
	virtual bool GetAbbrDayName(uint8_t dayOfWeek, cIGZString &outString) = 0;
	virtual bool GetMonthName(uint8_t month, cIGZString &outString) = 0;
	virtual bool GetAbbrMonthName(uint8_t month, cIGZString &outString) = 0;
	virtual bool MakeTimeString(int32_t hour, int32_t minute, int32_t second, cIGZString &outString) = 0;
	virtual bool MakeDateString(int32_t month, int32_t day, uint32_t year, cIGZString &outString, uint32_t dateFormat) = 0;   // slot 10
	virtual bool GetCurrencySymbol(cIGZString &outString) = 0;
	virtual bool DoesCurrencySymbolPrecedeAmount() = 0;
	virtual bool IsSpaceBetweenCurrencySymbolAndAmount() = 0;
	virtual bool GetThousandSeparator(cIGZString &outString) = 0;
	virtual bool GetDecimalSeparator(cIGZString &outString) = 0;
	virtual bool MakeMoneyString(int64_t value, cIGZString &outString, const cIGZString *currencySymbol) = 0;
	virtual bool MakeFormattedMoneyString(double value, cIGZString &outString, const cIGZString &format, const cIGZString *currencySymbol) = 0;
	virtual bool MakeNumberString(int64_t value, cIGZString &outString) = 0;
	virtual bool MakeFormattedNumberString(double value, cIGZString &outString, const cIGZString &format) = 0;
	virtual bool ConvertToLowerCase(const cIGZString &source, cIGZString &dest) = 0;   // slot 20
	virtual bool ConvertToUpperCase(const cIGZString &source, cIGZString &dest) = 0;
	virtual int32_t CompareStrings(const cIGZString &s1, const cIGZString &s2, bool caseSensitive) = 0;
	virtual int32_t GetCharacterSetFromLanguage() = 0;
	virtual bool DoesLanguageUseCharacterSet(int32_t charSet) = 0;
	virtual uint8_t GetLanguageRoadDrivingSide() = 0;
	virtual uint8_t GetMeasurementSystem() = 0;
	virtual bool AreFirstAndLastNamesReversed() = 0;
	virtual bool DoesLanguageUseInputMethodEditing() = 0;
	virtual bool DoesLanguageUseMultiByteCharacters() = 0;
};

#endif
