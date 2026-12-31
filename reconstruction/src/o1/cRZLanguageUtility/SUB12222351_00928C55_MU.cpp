// flags: o1
// cRZLanguageManager (vtables 0x00AD14A0 cIGZLanguageManager_00928C55, 0x00AD1468
// cIGZSystemService at +4, 0x00AD1450 cRZUnknown at +8) and
// cRZLanguageUtility_00928C55 (vtable 0x00AD1250). Names and slot order from the
// gzcom-dll cIGZLanguageManager_00928C55 / cIGZLanguageUtility headers; layout inferred.
#include <set>
#include "cRZUnknown.h"
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <string>
#include <locale.h>
#include <mbctype.h>
#include "cRZString.h"
#include "cIGZLanguageUtility.h"

class cRZLanguageUtility_00928C55 : public cIGZLanguageUtility
{
public:
	cRZLanguageUtility_00928C55();      // 0x0092847C
	virtual ~cRZLanguageUtility_00928C55();

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual bool Init();
	virtual bool Shutdown();
	virtual bool GetDayName(uint8_t dayOfWeek, cIGZString &outString);
	virtual bool GetAbbrDayName(uint8_t dayOfWeek, cIGZString &outString);
	virtual bool GetMonthName(uint8_t month, cIGZString &outString);
	virtual bool GetAbbrMonthName(uint8_t month, cIGZString &outString);
	virtual bool MakeTimeString(int32_t hour, int32_t minute, int32_t second, cIGZString &outString);
	virtual bool MakeDateString(int32_t month, int32_t day, uint32_t year, cIGZString &outString, uint32_t dateFormat);
	virtual bool GetCurrencySymbol(cIGZString &outString);
	virtual bool DoesCurrencySymbolPrecedeAmount();
	virtual bool IsSpaceBetweenCurrencySymbolAndAmount();
	virtual bool GetThousandSeparator(cIGZString &outString);
	virtual bool GetDecimalSeparator(cIGZString &outString);
	virtual bool MakeMoneyString(int64_t value, cIGZString &outString, const cIGZString *currencySymbol);
	virtual bool MakeFormattedMoneyString(double value, cIGZString& outString, cIGZString const& format, cIGZString const* currencySymbol);
	virtual bool MakeNumberString(int64_t value, cIGZString &outString);
	virtual bool MakeFormattedNumberString(double value, cIGZString &outString, const cIGZString &format);
	virtual bool ConvertToLowerCase(const cIGZString &source, cIGZString &dest);
	virtual bool ConvertToUpperCase(const cIGZString &source, cIGZString &dest);
	virtual int32_t CompareStrings(const cIGZString &s1, const cIGZString &s2, bool caseSensitive);
	virtual int32_t GetCharacterSetFromLanguage();
	virtual bool DoesLanguageUseCharacterSet(int32_t charSet);
	virtual uint8_t GetLanguageRoadDrivingSide();
	virtual uint8_t GetMeasurementSystem();
	virtual bool AreFirstAndLastNamesReversed();
	virtual bool DoesLanguageUseInputMethodEditing();
	virtual bool DoesLanguageUseMultiByteCharacters();
	virtual void SetLanguage_00928C55(uint32_t languageID);
	virtual void SetCountry_00928C55(uint32_t countryID);

protected:
	uint32_t refCount;      // +0x04
	uint32_t language;      // +0x08
	uint32_t country;       // +0x0C
	uint8_t initialized;    // +0x10
	cRZString currencySymbol;   // +0x14
};

extern "C" char *__cdecl strchr(const char *s, int c);

// Formats value with the first float conversion of format ("%f", "%e", ...;
// "%%" is a literal percent): the text before and after the conversion is
// copied around the locale's money string, whose digits are replaced by the
// formatted (unsigned, thousands-grouped) number.
#pragma code_seg(".text$00928C55")
bool cRZLanguageUtility_00928C55::MakeFormattedMoneyString(double value, cIGZString &outString, cIGZString const &format, cIGZString const *currencySymbol)
{
	outString.Erase(0, (uint32_t)-1);
	cRZString prefix;
	cRZString spec;
	cRZString suffix;
	uint32_t length = format.Strlen();
	uint32_t pos = format.Find("%", 0, true);
	while (pos != (uint32_t)-1 && pos < length - 2 && format.ToChar()[pos + 1] == '%')
		pos = format.Find("%", pos + 2, true);
	if (pos == (uint32_t)-1)
		return false;

	if (pos > 0)
		prefix.FromChar(format.ToChar(), pos);
	spec.FromChar(format.ToChar() + pos);
	uint32_t end = spec.find_first_of("fegEGcCdiouxXnpsSlLIh", 0);
	if (end == (uint32_t)-1)
		return false;
	if (!strchr("fegEG", spec.ToChar()[end]))
		return false;
	end++;
	suffix.FromChar(spec.ToChar() + end);
	spec.Erase(end, (uint32_t)-1);

	uint32_t percent = 0;
	while ((percent = prefix.Find("%%", percent + 1, true)) != (uint32_t)-1)
		prefix.Erase(percent, 1);
	percent = 0;
	while ((percent = suffix.Find("%%", percent + 1, true)) != (uint32_t)-1)
		suffix.Erase(percent, 1);

	cRZString number;
	number.Sprintf(spec.ToChar(), value > 0.0 ? value : -value);
	cRZString separator;
	GetThousandSeparator(separator);
	if (!separator.empty())
	{
		int digitsEnd = number.find_first_not_of("0123456789 ", 0);
		if (digitsEnd == -1)
			digitsEnd = number.Strlen();
		for (int at = digitsEnd - 3; at > 0; at -= 3)
		{
			if (number.ToChar()[at - 1] == ' ')
				break;
			number.Insert(at, separator);
		}
	}

	cRZString money;
	bool made;
	if (value < 0.0)
		made = MakeMoneyString(-1, money, currencySymbol);
	else
		made = MakeMoneyString(1, money, currencySymbol);
	if (!made)
		return false;
	outString.Append(prefix);
	uint32_t digit = money.Find("1", 0, true);
	money.Replace(digit, number.ToChar(), 1);
	outString.Append(money);
	outString.Append(suffix);
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
